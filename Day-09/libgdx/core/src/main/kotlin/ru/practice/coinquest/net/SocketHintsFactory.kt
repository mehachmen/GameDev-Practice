package ru.practice.coinquest.net

import com.badlogic.gdx.net.ServerSocketHints
import com.badlogic.gdx.net.SocketHints

object SocketHintsFactory {
    fun client(): SocketHints = SocketHints().apply {
        connectTimeout = NetSettings.CONNECT_TIMEOUT_MS
        socketTimeout = NetSettings.SOCKET_TIMEOUT_MS
        tcpNoDelay = true
        keepAlive = true
    }

    fun server(): ServerSocketHints = ServerSocketHints().apply {
        acceptTimeout = NetSettings.ACCEPT_TIMEOUT_MS
        reuseAddress = true
    }
}
