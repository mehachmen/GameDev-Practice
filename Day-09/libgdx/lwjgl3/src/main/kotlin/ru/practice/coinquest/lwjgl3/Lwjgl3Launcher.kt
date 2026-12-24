package ru.practice.coinquest.lwjgl3

import com.badlogic.gdx.backends.lwjgl3.Lwjgl3Application
import com.badlogic.gdx.backends.lwjgl3.Lwjgl3ApplicationConfiguration
import ru.practice.coinquest.CoinQuest
import ru.practice.coinquest.net.LaunchConfig
import ru.practice.coinquest.net.Role
import java.io.PrintStream
import java.nio.charset.StandardCharsets

fun main(args: Array<String>) {
    System.setOut(PrintStream(System.out, true, StandardCharsets.UTF_8))
    System.setErr(PrintStream(System.err, true, StandardCharsets.UTF_8))

    val launch = LaunchConfig.parse(args)
    val title = when (launch.role) {
        Role.SERVER -> "CoinQuest server"
        Role.CLIENT -> "CoinQuest client"
        Role.LOCAL -> "CoinQuest"
    }
    val config = Lwjgl3ApplicationConfiguration().apply {
        setTitle(title)
        setWindowedMode(1280, 720)
        useVsync(true)
        setForegroundFPS(60)
        setResizable(true)
    }
    Lwjgl3Application(CoinQuest(launch), config)
}
