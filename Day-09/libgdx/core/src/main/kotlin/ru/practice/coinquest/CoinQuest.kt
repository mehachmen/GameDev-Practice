package ru.practice.coinquest

import com.badlogic.gdx.ApplicationListener
import com.badlogic.gdx.Gdx
import com.badlogic.gdx.Input
import com.badlogic.gdx.InputAdapter
import com.badlogic.gdx.InputMultiplexer
import com.badlogic.gdx.graphics.OrthographicCamera
import com.badlogic.gdx.graphics.g2d.SpriteBatch
import com.badlogic.gdx.math.Vector2
import com.badlogic.gdx.physics.box2d.Box2D
import com.badlogic.gdx.scenes.scene2d.Stage
import com.badlogic.gdx.utils.ScreenUtils
import com.badlogic.gdx.utils.viewport.FitViewport
import ru.practice.coinquest.net.LaunchConfig
import ru.practice.coinquest.net.MessageQueue
import ru.practice.coinquest.net.NetClient
import ru.practice.coinquest.net.NetEvent
import ru.practice.coinquest.net.NetServer
import ru.practice.coinquest.net.NetSettings
import ru.practice.coinquest.net.Role

class CoinQuest(
    private val config: LaunchConfig = LaunchConfig(Role.LOCAL)
) : ApplicationListener {
    private lateinit var batch: SpriteBatch
    private lateinit var camera: OrthographicCamera
    private lateinit var viewport: FitViewport
    private lateinit var hudViewport: FitViewport
    private lateinit var assets: Assets
    private lateinit var level: Level
    private lateinit var stage: Stage
    private lateinit var hud: Hud

    private val move = Vector2()
    private var jumpRequested = false
    private var paused = false

    private val inbox = MessageQueue()
    private var server: NetServer? = null
    private var client: NetClient? = null
    private var frames = 0L
    private var netStatus = "Сеть: локально"
    private var waitingReply = false
    private var waitStartedAt = 0L
    private var framesAtWaitStart = 0L
    private var maxDeltaDuringWait = 0f
    private var lastDelayReport = ""
    private var waitLimitMs = NetSettings.REPLY_TIMEOUT_MS

    override fun create() {
        batch = SpriteBatch()
        camera = OrthographicCamera()
        viewport = FitViewport(Constants.WORLD_WIDTH, Constants.WORLD_HEIGHT, camera)
        camera.position.set(Constants.WORLD_WIDTH / 2f, Constants.WORLD_HEIGHT / 2f, 0f)
        camera.update()
        assets = Assets().apply { load() }
        hudViewport = FitViewport(1280f, 720f)
        stage = Stage(hudViewport)
        Box2D.init()
        level = Level(assets.atlas, assets.background, camera)
        hud = Hud(assets.skin, stage).apply {
            setHealth(level.health, Constants.MAX_HEALTH)
            setCoins(0, Constants.TOTAL_COINS)
            onRestart = { restartLevel() }
            onPauseToggle = { togglePause() }
        }
        bindLevel()
        startNetwork()
        Gdx.input.inputProcessor = InputMultiplexer(stage, input)
        Gdx.app.log("CoinQuest", "окно открыто, роль ${config.role}")
    }

    private fun bindLevel() {
        level.onStatsChanged = {
            hud.setHealth(level.health, Constants.MAX_HEALTH)
            hud.setCoins(Constants.TOTAL_COINS - level.coinsLeft, Constants.TOTAL_COINS)
            if (level.state != GameState.Playing) {
                hud.showResult(level.state == GameState.Won)
            }
        }
        level.requestCollectOnly = config.role == Role.CLIENT
        level.onCollectRequest = { coinId ->
            client?.sendCollect(coinId)
            beginWait("ждём STATE после COLLECT $coinId", NetSettings.REPLY_TIMEOUT_MS)
        }
    }

    private fun startNetwork() {
        when (config.role) {
            Role.SERVER -> {
                netStatus = "Сеть: сервер, порт ${config.port}, задержка ${config.delayMs} мс"
                server = NetServer(config.port, config.delayMs, inbox).also { it.start() }
            }
            Role.CLIENT -> {
                netStatus = "Сеть: клиент, ждём WELCOME"
                client = NetClient(config.host, config.port, inbox).also { it.start() }
                beginWait("подключение", NetSettings.CONNECT_TIMEOUT_MS + NetSettings.REPLY_TIMEOUT_MS)
            }
            Role.LOCAL -> netStatus = "Сеть: локально, без сокета"
        }
        hud.setNetStatus(netStatus)
    }

    private val input = object : InputAdapter() {
        override fun keyDown(keycode: Int): Boolean {
            if (keycode == Input.Keys.ESCAPE) { togglePause(); return true }
            if (keycode == Input.Keys.SPACE || keycode == Input.Keys.W || keycode == Input.Keys.UP) {
                jumpRequested = true
                return true
            }
            if (keycode == Input.Keys.F && config.role == Role.CLIENT) {
                maxDeltaDuringWait = 0f
                framesAtWaitStart = frames
                client?.sendDelay()
                beginWait("ждём DELAY_OK, окно должно жить", NetSettings.MAX_DELAY_MS + NetSettings.REPLY_TIMEOUT_MS)
                return true
            }
            return false
        }
    }

    private fun togglePause() {
        if (level.state != GameState.Playing) return
        paused = !paused
        hud.setPaused(paused)
    }

    override fun render() {
        val rawDelta = Gdx.graphics.deltaTime
        val delta = rawDelta.coerceAtMost(0.05f)
        frames += 1
        drainInbox()
        checkReplyTimeout()
        if (waitingReply && rawDelta > maxDeltaDuringWait) {
            maxDeltaDuringWait = rawDelta
        }
        if (!paused && level.state == GameState.Playing) {
            readMovement()
            level.player.update(delta, move, jumpRequested)
            jumpRequested = false
            level.update(delta)
            collectOnServerIfNeeded()
        }
        ScreenUtils.clear(0.03f, 0.05f, 0.09f, 1f)
        viewport.apply()
        camera.update()
        batch.projectionMatrix = camera.combined
        batch.begin()
        level.drawBackground(batch)
        level.draw(batch)
        batch.end()
        stage.viewport.apply()
        stage.act(delta)
        stage.draw()
        hud.setNetStatus("$netStatus    кадры: $frames    FPS: ${Gdx.graphics.framesPerSecond}$lastDelayReport")
    }

    private fun collectOnServerIfNeeded() {
        val host = server ?: return
        if (config.role != Role.SERVER) return
        val localMask = level.remainingMask()
        val serverMask = host.currentMask()
        if (localMask != serverMask) {
            for (coinId in 0 until Constants.TOTAL_COINS) {
                val wasPresent = serverMask and (1 shl coinId) != 0
                val stillPresent = localMask and (1 shl coinId) != 0
                if (wasPresent && !stillPresent) {
                    host.collectOnServer(coinId)
                }
            }
        }
    }

    private fun drainInbox() {
        while (true) {
            val event = inbox.poll() ?: break
            when (event) {
                is NetEvent.Log -> Gdx.app.log("CoinQuest", event.text)
                is NetEvent.Connected -> {
                    netStatus = "Сеть: клиент ${event.playerId} на связи"
                    waitingReply = false
                }
                is NetEvent.CollectRequest -> {
                    // Сервер уже проверил COLLECT в сетевом потоке. Здесь только лог для окна.
                }
                is NetEvent.State -> {
                    level.applyRemainingMask(event.remainingMask)
                    netStatus = "Сеть: STATE, счёт сервера ${event.score}"
                    waitingReply = false
                }
                is NetEvent.Rejected -> {
                    netStatus = "Сеть: отказ, ${event.reason}"
                    waitingReply = false
                }
                is NetEvent.DelayOk -> {
                    val framesDuringWait = frames - framesAtWaitStart
                    lastDelayReport =
                        "    ответ ${event.waitedMs} мс, кадров $framesDuringWait, max delta ${"%.3f".format(maxDeltaDuringWait)} с"
                    netStatus = "Сеть: задержка проверена"
                    waitingReply = false
                    Gdx.app.log("CoinQuest", lastDelayReport.trim())
                }
                is NetEvent.Disconnected -> {
                    netStatus = "Сеть: ${event.reason}"
                    waitingReply = false
                }
                is NetEvent.ClientCount -> {
                    if (config.role == Role.SERVER) {
                        netStatus = "Сеть: сервер, клиентов ${event.count}, порт ${config.port}"
                    }
                }
            }
        }
    }

    private fun checkReplyTimeout() {
        if (!waitingReply) return
        if (System.currentTimeMillis() - waitStartedAt > waitLimitMs) {
            netStatus = "Сеть: таймаут ответа, кадры $frames"
            waitingReply = false
            Gdx.app.log("CoinQuest", "таймаут: render продолжал идти, кадров $frames")
        }
    }

    private fun beginWait(text: String, limitMs: Int) {
        waitingReply = true
        waitStartedAt = System.currentTimeMillis()
        waitLimitMs = limitMs
        netStatus = "Сеть: $text"
    }

    private fun readMovement() {
        move.set(0f, 0f)
        if (Gdx.input.isKeyPressed(Input.Keys.A) || Gdx.input.isKeyPressed(Input.Keys.LEFT)) move.x -= 1f
        if (Gdx.input.isKeyPressed(Input.Keys.D) || Gdx.input.isKeyPressed(Input.Keys.RIGHT)) move.x += 1f
        if (move.len2() > 1f) move.nor()
    }

    private fun restartLevel() {
        level.dispose()
        level = Level(assets.atlas, assets.background, camera)
        bindLevel()
        hud.setHealth(level.health, Constants.MAX_HEALTH)
        hud.setCoins(0, Constants.TOTAL_COINS)
        hud.hideOverlay()
        paused = false
        jumpRequested = false
        hud.setPaused(false)
        if (config.role != Role.LOCAL) {
            level.applyRemainingMask(server?.currentMask() ?: level.remainingMask())
        }
    }

    override fun resize(width: Int, height: Int) {
        viewport.update(width, height, false)
        hudViewport.update(width, height, true)
        camera.position.y = Constants.WORLD_HEIGHT / 2f
        camera.update()
    }

    override fun pause() {
    }

    override fun resume() {
    }

    override fun dispose() {
        client?.close()
        server?.close()
        client = null
        server = null
        level.dispose()
        hud.dispose()
        stage.dispose()
        assets.dispose()
        batch.dispose()
        Gdx.app.log("CoinQuest", "dispose: сокеты и потоки закрыты")
    }
}
