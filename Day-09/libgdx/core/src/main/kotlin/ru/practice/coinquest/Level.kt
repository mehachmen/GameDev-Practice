package ru.practice.coinquest

import com.badlogic.gdx.graphics.Color
import com.badlogic.gdx.graphics.OrthographicCamera
import com.badlogic.gdx.graphics.Texture
import com.badlogic.gdx.graphics.g2d.Sprite
import com.badlogic.gdx.graphics.g2d.SpriteBatch
import com.badlogic.gdx.graphics.g2d.TextureAtlas
import com.badlogic.gdx.math.MathUtils
import com.badlogic.gdx.math.Vector2
import com.badlogic.gdx.physics.box2d.*
import com.badlogic.gdx.utils.Array
import com.badlogic.gdx.utils.Disposable

class Level(
    private val atlas: TextureAtlas,
    private val background: Texture,
    private val camera: OrthographicCamera
) : Disposable {
    val world = World(Vector2(0f, -10f), true)
    val player = Player(world, atlas, Vector2(2f, 1.7f))
    private val debug = Box2DDebugRenderer()
    private val coins = Array<Coin>()
    private val pending = Array<Coin>()
    private val platforms = Array<Platform>()
    private val enemy = Enemy(world, atlas, 16f, 1.7f)
    private var accumulator = 0f

    var state: GameState = GameState.Playing
    var health = Constants.MAX_HEALTH
    var coinsLeft = Constants.TOTAL_COINS
    var onStatsChanged: (() -> Unit)? = null
    var requestCollectOnly = false
    var onCollectRequest: ((Int) -> Unit)? = null
    private val requestedCoins = HashSet<Int>()

    init {
        buildGround()
        buildPlatforms()
        buildCoins()
        setupContacts()
    }

    private fun buildGround() {
        val def = BodyDef().apply {
            type = BodyDef.BodyType.StaticBody
            position.set(20f, 0.5f)
        }
        val body = world.createBody(def)
        val shape = PolygonShape().apply { setAsBox(20f, 0.5f) }
        body.createFixture(shape, 0f).apply {
            friction = 0.4f
            userData = "ground"
        }
        body.userData = "ground"
        shape.dispose()
        platforms.add(Platform(0f, 0f, 40f, 1f, ground = true))
    }

    private fun buildPlatforms() {
        platform(6f, 2.4f, 2.5f)
        platform(12f, 3.6f, 2f)
        platform(18f, 2.8f, 3f)
    }

    private fun platform(x: Float, y: Float, halfWidth: Float) {
        val def = BodyDef().apply {
            type = BodyDef.BodyType.StaticBody
            position.set(x, y)
        }
        val body = world.createBody(def)
        val shape = PolygonShape().apply { setAsBox(halfWidth, 0.25f) }
        body.createFixture(shape, 0f).apply {
            friction = 0.4f
            userData = "ground"
        }
        body.userData = "ground"
        shape.dispose()
        platforms.add(Platform(x - halfWidth, y - 0.25f, halfWidth * 2f, 0.5f, ground = false))
    }

    private fun buildCoins() {
        val points = listOf(
            Vector2(6f, 3.2f), Vector2(9f, 2f),
            Vector2(12f, 4.6f), Vector2(16f, 2f),
            Vector2(18f, 3.8f)
        )
        for ((index, p) in points.withIndex()) {
            val def = BodyDef().apply {
                type = BodyDef.BodyType.StaticBody
                position.set(p)
            }
            val body = world.createBody(def)
            val shape = CircleShape().apply { radius = 0.35f }
            body.createFixture(shape, 0f).isSensor = true
            shape.dispose()
            val sprite = atlas.createSprite("coin") ?: error("Нет региона coin")
            sprite.setSize(0.62f, 0.62f)
            val coin = Coin(index, body, sprite)
            body.userData = coin
            coins.add(coin)
        }
    }

    private fun setupContacts() {
        world.setContactListener(object : ContactListener {
            override fun beginContact(contact: Contact?) {
                val c = contact ?: return
                val a = c.fixtureA
                val b = c.fixtureB
                val coin = (a.body.userData as? Coin) ?: (b.body.userData as? Coin)
                val isPlayer = a.body.userData == player || b.body.userData == player
                val hitEnemy = (a.body.userData as? Enemy) ?: (b.body.userData as? Enemy)
                if (isFootOnGround(a, b)) player.beginFootContact()
                if (coin != null && isPlayer) pending.add(coin)
                if (hitEnemy != null && isPlayer && health > 0 && player.hit()) {
                    health--
                    onStatsChanged?.invoke()
                }
            }
            override fun endContact(contact: Contact?) {
                val c = contact ?: return
                if (isFootOnGround(c.fixtureA, c.fixtureB)) player.endFootContact()
            }
            override fun preSolve(contact: Contact?, oldManifold: Manifold?) {}
            override fun postSolve(contact: Contact?, impulse: ContactImpulse?) {}
        })
    }

    private fun isFootOnGround(a: Fixture, b: Fixture): Boolean {
        val foot = when {
            a.userData == "foot" -> a
            b.userData == "foot" -> b
            else -> return false
        }
        val other = if (foot == a) b else a
        return other.userData == "ground" || other.body.userData == "ground"
    }

    fun update(delta: Float) {
        if (state != GameState.Playing) return
        accumulator += delta.coerceAtMost(0.25f)
        while (accumulator >= Constants.TIME_STEP) {
            world.step(Constants.TIME_STEP, Constants.VELOCITY_ITERATIONS, Constants.POSITION_ITERATIONS)
            accumulator -= Constants.TIME_STEP
        }
        for (i in 0 until pending.size) {
            val coin = pending[i]
            if (requestCollectOnly) {
                if (requestedCoins.add(coin.id)) {
                    onCollectRequest?.invoke(coin.id)
                }
            } else {
                takeCoin(coin)
            }
        }
        pending.clear()
        player.syncSprite()
        enemy.update()
        enemy.syncSprite()
        camera.position.x = MathUtils.lerp(camera.position.x, player.body.position.x, 0.08f)
            .coerceIn(Constants.WORLD_WIDTH / 2f, Constants.LEVEL_WIDTH - Constants.WORLD_WIDTH / 2f)
        camera.position.y = Constants.WORLD_HEIGHT / 2f
        camera.update()
        val before = state
        if (coinsLeft == 0) state = GameState.Won
        if (health <= 0) state = GameState.Lost
        if (state != before) onStatsChanged?.invoke()
    }

    fun drawBackground(batch: SpriteBatch) {
        val drawW = Constants.WORLD_WIDTH * 1.35f
        val drawH = drawW * background.height / background.width.toFloat()
        val surfaceFromBottom = drawH * (background.height - 468f) / background.height
        val drawY = 1f - surfaceFromBottom
        val parallax = (camera.position.x - Constants.WORLD_WIDTH / 2f) * 0.22f
        val drawX = camera.position.x - drawW / 2f - parallax
        batch.color = Color.WHITE
        batch.draw(background, drawX, drawY, drawW, drawH)
    }

    fun draw(batch: SpriteBatch) {
        for (i in 0 until platforms.size) {
            val p = platforms[i]
            if (p.ground) {
                val ground = atlas.findRegion("ground")
                val tileW = p.height * ground.regionWidth / ground.regionHeight.toFloat()
                var x = p.x
                var tile = 0
                while (x < p.x + p.width) {
                    val w = minOf(tileW, p.x + p.width - x)
                    if (tile % 2 == 0) {
                        batch.draw(ground, x, p.y, w, p.height)
                    } else {
                        batch.draw(ground, x + w, p.y, -w, p.height)
                    }
                    x += tileW
                    tile++
                }
            } else {
                val regionName = when {
                    p.width <= 4.5f -> "platform_small"
                    p.width <= 5.5f -> "platform_medium"
                    else -> "platform_large"
                }
                val region = atlas.findRegion(regionName)
                val drawH = p.width * region.regionHeight / region.regionWidth.toFloat()
                batch.draw(region, p.x, p.y + p.height - drawH, p.width, drawH)
            }
        }
        batch.color = Color.WHITE
        for (i in 0 until coins.size) {
            val c = coins[i]
            c.sprite.setPosition(c.body.position.x - c.sprite.width / 2f, c.body.position.y - c.sprite.height / 2f)
            c.sprite.draw(batch)
        }
        enemy.draw(batch)
        player.draw(batch)
    }

    fun drawDebug() = debug.render(world, camera.combined)

    fun remainingMask(): Int {
        var mask = 0
        for (i in 0 until coins.size) {
            mask = mask or (1 shl coins[i].id)
        }
        return mask
    }

    fun applyRemainingMask(mask: Int) {
        val toRemove = Array<Coin>()
        for (i in 0 until coins.size) {
            val coin = coins[i]
            if (mask and (1 shl coin.id) == 0) {
                toRemove.add(coin)
            }
        }
        for (i in 0 until toRemove.size) {
            takeCoin(toRemove[i])
        }
        requestedCoins.clear()
        coinsLeft = coins.size
        if (coinsLeft == 0 && state == GameState.Playing) {
            state = GameState.Won
        }
        onStatsChanged?.invoke()
    }

    fun takeCoinById(coinId: Int): Boolean {
        for (i in 0 until coins.size) {
            val coin = coins[i]
            if (coin.id == coinId) {
                takeCoin(coin)
                return true
            }
        }
        return false
    }

    private fun takeCoin(coin: Coin) {
        if (!coins.contains(coin, true)) return
        world.destroyBody(coin.body)
        coins.removeValue(coin, true)
        coinsLeft = coins.size
        requestedCoins.remove(coin.id)
        onStatsChanged?.invoke()
    }

    override fun dispose() {
        debug.dispose()
        world.dispose()
    }

    class Coin(val id: Int, val body: Body, val sprite: Sprite)
    class Platform(val x: Float, val y: Float, val width: Float, val height: Float, val ground: Boolean)
}
