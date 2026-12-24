package ru.practice.coinquest.net

import com.badlogic.gdx.Gdx
import com.badlogic.gdx.Net
import com.badlogic.gdx.net.Socket
import java.net.SocketTimeoutException
import java.util.concurrent.ConcurrentLinkedQueue
import java.util.concurrent.atomic.AtomicBoolean

class NetClient(
    private val host: String,
    private val port: Int,
    private val inbox: MessageQueue
) {
    private val running = AtomicBoolean(false)
    private val outbound = ConcurrentLinkedQueue<Packet>()
    private var socket: Socket? = null
    private var thread: Thread? = null
    @Volatile private var delayStartedAt = 0L

    fun start() {
        if (!running.compareAndSet(false, true)) return
        thread = Thread({ networkLoop() }, "coinquest-client").also {
            it.isDaemon = true
            it.start()
        }
    }

    fun sendCollect(coinId: Int) {
        outbound.offer(Packet(PacketType.COLLECT, PacketCodec.intPayload(coinId)))
    }

    fun sendDelay() {
        delayStartedAt = System.currentTimeMillis()
        outbound.offer(Packet(PacketType.DELAY))
    }

    fun close() {
        running.set(false)
        try {
            socket?.dispose()
        } catch (_: Exception) {
        }
        socket = null
        thread?.join(1500)
        thread = null
    }

    private fun networkLoop() {
        try {
            log("клиент подключается к $host:$port")
            val connected = Gdx.net.newClientSocket(
                Net.Protocol.TCP,
                host,
                port,
                SocketHintsFactory.client()
            )
            socket = connected
            PacketCodec.write(connected.outputStream, Packet(PacketType.HELLO))
            log("HELLO отправлен, версия ${NetSettings.PROTOCOL_VERSION}")

            while (running.get() && connected.isConnected) {
                flushOutbound(connected)
                val packet = try {
                    PacketCodec.tryRead(connected.inputStream) { running.get() }
                } catch (error: Exception) {
                    if (!running.get()) break
                    if (isTimeout(error)) continue
                    throw error
                } ?: continue
                handle(packet)
            }
        } catch (error: Exception) {
            if (running.get()) {
                inbox.offer(NetEvent.Disconnected(error.message ?: "соединение закрыто"))
                log("клиент остановился: ${error.message}")
            }
        } finally {
            try {
                socket?.dispose()
            } catch (_: Exception) {
            }
        }
    }

    private fun flushOutbound(connected: Socket) {
        while (true) {
            val packet = outbound.poll() ?: return
            PacketCodec.write(connected.outputStream, packet)
            log("отправлен ${PacketType.name(packet.type)}")
        }
    }

    private fun handle(packet: Packet) {
        when (packet.type) {
            PacketType.WELCOME -> {
                val playerId = PacketCodec.readInt(packet.payload)
                inbox.offer(NetEvent.Connected(playerId))
                log("WELCOME, номер игрока $playerId")
            }
            PacketType.STATE -> {
                val (mask, score) = PacketCodec.readState(packet.payload)
                inbox.offer(NetEvent.State(mask, score))
                log("STATE: маска $mask, счёт $score")
            }
            PacketType.REJECT -> {
                val reason = PacketCodec.readText(packet.payload)
                inbox.offer(NetEvent.Rejected(reason))
                log("REJECT: $reason")
            }
            PacketType.DELAY_OK -> {
                val delayMs = PacketCodec.readInt(packet.payload)
                val waited = if (delayStartedAt == 0L) 0L else System.currentTimeMillis() - delayStartedAt
                inbox.offer(NetEvent.DelayOk(delayMs, waited))
                log("DELAY_OK через $waited мс, сервер держал $delayMs мс")
            }
            else -> inbox.offer(NetEvent.Rejected("сервер прислал неожиданный ${PacketType.name(packet.type)}"))
        }
    }

    private fun log(text: String) {
        inbox.offer(NetEvent.Log(text))
    }

    private fun isTimeout(error: Exception): Boolean {
        if (error is SocketTimeoutException) return true
        val cause = error.cause
        return cause is SocketTimeoutException || (error.message?.contains("timed out", ignoreCase = true) == true)
    }
}
