package ru.practice.coinquest

import com.badlogic.gdx.graphics.g2d.Sprite
import com.badlogic.gdx.graphics.g2d.SpriteBatch
import com.badlogic.gdx.graphics.g2d.TextureAtlas
import com.badlogic.gdx.math.Vector2
import com.badlogic.gdx.physics.box2d.Body
import com.badlogic.gdx.physics.box2d.BodyDef
import com.badlogic.gdx.physics.box2d.Fixture
import com.badlogic.gdx.physics.box2d.PolygonShape
import com.badlogic.gdx.physics.box2d.World

class Player(world: World, atlas: TextureAtlas, start: Vector2) {
    val body: Body
    val foot: Fixture
    private val sprite: Sprite =
        atlas.createSprite("player_idle") ?: error("Нет региона player_idle")

    var grounded = false
    private var footContacts = 0
    private var coyote = 0f
    private var jumpBuffer = 0f
    private var invulnerable = 0f

    init {
        val def = BodyDef().apply {
            type = BodyDef.BodyType.DynamicBody
            position.set(start)
            fixedRotation = true
        }
        body = world.createBody(def)
        val shape = PolygonShape().apply { setAsBox(0.36f, 0.52f, Vector2(0f, 0.08f), 0f) }
        body.createFixture(shape, 1f).apply {
            friction = 0f
            restitution = 0f
        }
        shape.dispose()

        val footShape = PolygonShape().apply { setAsBox(0.28f, 0.08f, Vector2(0f, -0.52f), 0f) }
        foot = body.createFixture(footShape, 0f).apply {
            isSensor = true
            userData = "foot"
        }
        footShape.dispose()

        body.userData = this
        sprite.setSize(1.2f, 1.2f)
        sprite.setOriginCenter()
    }

    fun update(delta: Float, move: Vector2, jump: Boolean) {
        invulnerable = (invulnerable - delta).coerceAtLeast(0f)
        grounded = footContacts > 0
        coyote = if (grounded) Constants.COYOTE_TIME else (coyote - delta).coerceAtLeast(0f)
        jumpBuffer = if (jump) Constants.JUMP_BUFFER else (jumpBuffer - delta).coerceAtLeast(0f)

        body.setLinearVelocity(move.x * Constants.PLAYER_SPEED, body.linearVelocity.y)
        if (jumpBuffer > 0f && coyote > 0f) {
            jump()
        }
        if (move.x > 0f) sprite.setFlip(false, false)
        else if (move.x < 0f) sprite.setFlip(true, false)
    }

    fun jump() {
        if (coyote <= 0f && !grounded) return
        body.setLinearVelocity(body.linearVelocity.x, Constants.JUMP_SPEED)
        grounded = false
        coyote = 0f
        jumpBuffer = 0f
        footContacts = 0
    }

    fun beginFootContact() {
        footContacts++
        grounded = true
    }

    fun endFootContact() {
        footContacts = (footContacts - 1).coerceAtLeast(0)
        grounded = footContacts > 0
    }

    fun hit(): Boolean {
        if (invulnerable > 0f) return false
        invulnerable = 1f
        return true
    }

    fun syncSprite() {
        sprite.setPosition(body.position.x - sprite.width / 2f, body.position.y - 0.58f)
    }

    fun draw(batch: SpriteBatch) = sprite.draw(batch)

    fun reset(position: Vector2) {
        body.setTransform(position, 0f)
        body.setLinearVelocity(Vector2.Zero)
        invulnerable = 0f
        footContacts = 0
        grounded = false
        coyote = 0f
        jumpBuffer = 0f
    }
}
