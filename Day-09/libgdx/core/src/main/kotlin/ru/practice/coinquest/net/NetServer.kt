package ru.practice.coinquest.net

import com.badlogic.gdx.Gdx
import com.badlogic.gdx.Net
import com.badlogic.gdx.net.ServerSocket
import com.badlogic.gdx.net.Socket
import ru.practice.coinquest.Constants
import java.net.SocketTimeoutException
import java.util.concurrent.ConcurrentHashMap
import java.util.concurrent.atomic.AtomicBoolean
import java.util.concurrent.atomic.AtomicInteger

class NetServer(
    private val port: Int,
    private val delayMs: Int,
    private val inbox: MessageQueue
) {
    private val running = AtomicBoolean(false)
    private val nextPlayerId = AtomicInteger(1)
    private val clients = ConcurrentHashMap<Int, ClientSession>()
    private val stateLock = Any()
    private var remainingMask = (1 shl Constants.TOTAL_COINS) - 1
    private var score = 0
    private var serverSocket: ServerSocket? = null
    private var acceptThread: Thread? = null

    fun start() {
        if (!running.compareAndSet(false, true)) return
        acceptThread = Thread({ acceptLoop() }, "coinquest-server-accept").also {
            it.isDaemon = true
            it.start()
        }
    }

    fun collectOnServer(coinId: Int): Boolean {
        val accepted = synchronized(stateLock) {
            if (!isCoinPresent(coinId)) {
                false
            } else {
                remainingMask = remainingMask and (1 shl coinId).inv()
                score += 1
                true
            }
        }
        if (accepted) {
            log("сервер принял COLLECT артефакта $coinId, маска $remainingMask, счёт $score")
            broadcastState()
        } else {
            log("сервер отклонил COLLECT артефакта $coinId")
        }
        return accepted
    }

    fun currentMask(): Int = synchronized(stateLock) { remainingMask }

    fun currentScore(): Int = synchronized(stateLock) { score }

    fun close() {
        running.set(false)
        try {
            serverSocket?.dispose()
        } catch (_: Exception) {
        }
        serverSocket = null
        clients.values.forEach { it.close() }
        clients.clear()
        acceptThread?.join(1500)
        acceptThread = null
    }

    private fun acceptLoop() {
        try {
            val socket = Gdx.net.newServerSocket(Net.Protocol.TCP, port, SocketHintsFactory.server())
            serverSocket = socket
            log("сервер слушает порт $port, задержка ответа ${delayMs} мс")
            publishState()

            while (running.get()) {
                val client = try {
                    socket.accept(SocketHintsFactory.client())
                } catch (error: Exception) {
                    if (!running.get()) break
                    if (isTimeout(error)) continue
                    log("accept: ${error.message}")
                    continue
                }
                val playerId = nextPlayerId.getAndIncrement()
                val session = ClientSession(playerId, client)
                clients[playerId] = session
                session.start()
                inbox.offer(NetEvent.ClientCount(clients.size))
                log("клиент $playerId подключился: ${client.remoteAddress}")
            }
        } catch (error: Exception) {
            if (running.get()) {
                inbox.offer(NetEvent.Disconnected("сервер остановился: ${error.message}"))
            }
        }
    }

    private inner class ClientSession(
        val playerId: Int,
        val socket: Socket
    ) {
        private val sessionRunning = AtomicBoolean(true)
        private var thread: Thread? = null

        fun start() {
            thread = Thread({ readLoop() }, "coinquest-server-client-$playerId").also {
                it.isDaemon = true
                it.start()
            }
        }

        fun close() {
            sessionRunning.set(false)
            try {
                socket.dispose()
            } catch (_: Exception) {
            }
            thread?.join(1000)
        }

        private fun readLoop() {
            try {
                while (running.get() && sessionRunning.get() && socket.isConnected) {
                    val packet = try {
                        PacketCodec.read(socket.inputStream) { running.get() && sessionRunning.get() }
                    } catch (error: Exception) {
                        if (!running.get() || !sessionRunning.get()) break
                        if (isTimeout(error)) continue
                        throw error
                    }
                    handle(packet)
                }
            } catch (error: Exception) {
                if (running.get() && sessionRunning.get()) {
                    log("клиент $playerId отключён: ${error.message}")
                }
            } finally {
                sessionRunning.set(false)
                clients.remove(playerId)
                inbox.offer(NetEvent.ClientCount(clients.size))
                try {
                    socket.dispose()
                } catch (_: Exception) {
                }
            }
        }

        private fun handle(packet: Packet) {
            when (packet.type) {
                PacketType.HELLO -> {
                    send(Packet(PacketType.WELCOME, PacketCodec.intPayload(playerId)))
                    sendState()
                    log("HELLO от клиента $playerId, версия ${NetSettings.PROTOCOL_VERSION}")
                }
                PacketType.COLLECT -> {
                    val coinId = PacketCodec.readInt(packet.payload)
                    inbox.offer(NetEvent.CollectRequest(coinId))
                    if (!collectOnServer(coinId)) {
                        send(Packet(PacketType.REJECT, PacketCodec.textPayload("артефакт $coinId уже взят или его нет")))
                    }
                }
                PacketType.DELAY -> applyDelay()
                else -> {
                    send(Packet(PacketType.REJECT, PacketCodec.textPayload("этот тип клиент слать не должен")))
                    log("отклонён пакет ${PacketType.name(packet.type)} от $playerId")
                }
            }
        }

        private fun applyDelay() {
            log("DELAY от $playerId: рабочий поток сервера ждёт ${delayMs} мс")
            if (delayMs > 0) {
                try {
                    Thread.sleep(delayMs.toLong())
                } catch (_: InterruptedException) {
                    Thread.currentThread().interrupt()
                    return
                }
            }
            send(Packet(PacketType.DELAY_OK, PacketCodec.intPayload(delayMs)))
            log("DELAY_OK отправлен клиенту $playerId")
        }

        private fun sendState() {
            val snapshot = synchronized(stateLock) { remainingMask to score }
            send(Packet(PacketType.STATE, PacketCodec.statePayload(snapshot.first, snapshot.second)))
        }

        private fun send(packet: Packet) {
            synchronized(socket) {
                PacketCodec.write(socket.outputStream, packet)
            }
        }
    }

    private fun isCoinPresent(coinId: Int): Boolean {
        if (coinId < 0 || coinId >= Constants.TOTAL_COINS) return false
        return remainingMask and (1 shl coinId) != 0
    }

    private fun broadcastState() {
        val snapshot = synchronized(stateLock) { remainingMask to score }
        inbox.offer(NetEvent.State(snapshot.first, snapshot.second))
        clients.values.forEach { session ->
            try {
                synchronized(session.socket) {
                    PacketCodec.write(
                        session.socket.outputStream,
                        Packet(PacketType.STATE, PacketCodec.statePayload(snapshot.first, snapshot.second))
                    )
                }
            } catch (error: Exception) {
                log("не удалось отправить STATE клиенту ${session.playerId}: ${error.message}")
            }
        }
    }

    private fun publishState() {
        val snapshot = synchronized(stateLock) { remainingMask to score }
        inbox.offer(NetEvent.State(snapshot.first, snapshot.second))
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
