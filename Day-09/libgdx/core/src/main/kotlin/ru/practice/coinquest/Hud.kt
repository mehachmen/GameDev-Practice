package ru.practice.coinquest

import com.badlogic.gdx.graphics.Color
import com.badlogic.gdx.graphics.Pixmap
import com.badlogic.gdx.graphics.Texture
import com.badlogic.gdx.graphics.g2d.TextureRegion
import com.badlogic.gdx.scenes.scene2d.Actor
import com.badlogic.gdx.scenes.scene2d.Stage
import com.badlogic.gdx.scenes.scene2d.ui.*
import com.badlogic.gdx.scenes.scene2d.utils.ChangeListener
import com.badlogic.gdx.scenes.scene2d.utils.TextureRegionDrawable
import com.badlogic.gdx.utils.Align
import com.badlogic.gdx.utils.Disposable

class Hud(private val skin: Skin, private val stage: Stage) : Table(), Disposable {
    private val barBackground = solidTexture(Color(0.12f, 0.16f, 0.22f, 0.92f))
    private val barFill = solidTexture(Color(0.35f, 0.82f, 0.48f, 1f))
    private val panel = solidTexture(Color(0.08f, 0.11f, 0.16f, 0.88f))
    private val overlayDim = solidTexture(Color(0.02f, 0.04f, 0.07f, 0.72f))
    private val health = ProgressBar(0f, 1f, 0.01f, false, ProgressBar.ProgressBarStyle().apply {
        background = TextureRegionDrawable(TextureRegion(barBackground)).apply {
            minHeight = 18f
        }
        knobBefore = TextureRegionDrawable(TextureRegion(barFill)).apply {
            minHeight = 18f
            minWidth = 8f
        }
    })
    private val healthLabel = Label("Здоровье", skin)
    private val coins = Label("Артефакты: 0 / 5", skin)
    private val netStatus = Label("Сеть: локально", skin)
    private val overlay = Table()
    private val pause = TextButton("Пауза", skin)

    var onRestart: () -> Unit = {}
    var onPauseToggle: () -> Unit = {}

    init {
        setFillParent(true)
        top()
        pad(18f)
        defaults().pad(4f)

        val topBar = Table()
        topBar.background = TextureRegionDrawable(TextureRegion(panel))
        topBar.pad(10f, 14f, 10f, 14f)
        healthLabel.setAlignment(Align.left)
        coins.setAlignment(Align.right)
        topBar.add(healthLabel).left().padRight(10f)
        topBar.add(health).width(220f).height(18f).left()
        topBar.add(coins).expandX().right().padLeft(16f)
        add(topBar).growX().colspan(2)
        row()

        pause.addListener(object : ChangeListener() {
            override fun changed(event: ChangeEvent?, actor: Actor?) = onPauseToggle()
        })
        pause.pad(8f, 16f, 8f, 16f)
        add(pause).colspan(2).left().padTop(10f).width(180f).height(48f)
        row()
        netStatus.setAlignment(Align.left)
        add(netStatus).colspan(2).left().padTop(6f)
        stage.addActor(this)

        overlay.setFillParent(true)
        overlay.isVisible = false
        overlay.background = TextureRegionDrawable(TextureRegion(overlayDim))
        stage.addActor(overlay)
    }

    fun setHealth(current: Int, max: Int) {
        health.value = current.toFloat() / max
        healthLabel.setText("Здоровье: $current / $max")
    }

    fun setCoins(current: Int, total: Int) {
        coins.setText("Артефакты: $current / $total")
    }

    fun setNetStatus(text: String) {
        netStatus.setText(text)
    }

    fun setPaused(paused: Boolean) {
        pause.setText(if (paused) "Продолжить" else "Пауза")
        if (paused) {
            showOverlay("Пауза", "Продолжить") {
                onPauseToggle()
            }
        } else if (overlay.isVisible && overlay.children.size > 0) {
            overlay.isVisible = false
        }
    }

    fun showResult(won: Boolean) {
        showOverlay(if (won) "Победа!" else "Поражение", "ОПЯТЬ!!") {
            overlay.isVisible = false
            onRestart()
        }
    }

    fun hideOverlay() {
        overlay.isVisible = false
        overlay.clear()
    }

    private fun showOverlay(title: String, buttonText: String, action: () -> Unit) {
        overlay.clear()
        overlay.setFillParent(true)
        overlay.center()
        val titleLabel = Label(title, skin)
        titleLabel.setAlignment(Align.center)
        titleLabel.setFontScale(1.4f)
        overlay.add(titleLabel).padBottom(16f)
        overlay.row()
        val button = TextButton(buttonText, skin)
        button.addListener(object : ChangeListener() {
            override fun changed(event: ChangeEvent?, actor: Actor?) = action()
        })
        overlay.add(button).width(180f).height(46f)
        overlay.isVisible = true
    }

    private fun solidTexture(color: Color): Texture {
        val pixmap = Pixmap(8, 8, Pixmap.Format.RGBA8888)
        pixmap.setColor(color)
        pixmap.fill()
        val texture = Texture(pixmap)
        pixmap.dispose()
        return texture
    }

    override fun dispose() {
        barBackground.dispose()
        barFill.dispose()
        panel.dispose()
        overlayDim.dispose()
    }
}
