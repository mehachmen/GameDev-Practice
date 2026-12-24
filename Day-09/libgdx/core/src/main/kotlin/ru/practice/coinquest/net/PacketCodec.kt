package ru.practice.coinquest.net

import java.io.EOFException
import java.io.InputStream
import java.io.OutputStream
import java.net.SocketTimeoutException
import java.nio.ByteBuffer
import java.nio.ByteOrder
import java.nio.charset.StandardCharsets

object PacketCodec {
    fun write(output: OutputStream, packet: Packet) {
        output.write(encode(packet))
        output.flush()
    }

    fun read(input: InputStream, running: () -> Boolean): Packet {
        return read(input, running, allowIdle = false)
            ?: throw ProtocolException("пакет не пришёл")
    }

    fun tryRead(input: InputStream, running: () -> Boolean): Packet? {
        return read(input, running, allowIdle = true)
    }

    private fun read(input: InputStream, running: () -> Boolean, allowIdle: Boolean): Packet? {
        val header = ByteArray(NetSettings.HEADER_SIZE)
        if (!readFully(input, header, running, allowIdle)) {
            return null
        }
        val buffer = ByteBuffer.wrap(header).order(ByteOrder.BIG_ENDIAN)

        val magic0 = buffer.get()
        val magic1 = buffer.get()
        if (magic0 != NetSettings.MAGIC_0 || magic1 != NetSettings.MAGIC_1) {
            throw ProtocolException("чужой magic в заголовке")
        }

        val version = buffer.get().toInt() and 0xFF
        if (version != NetSettings.PROTOCOL_VERSION) {
            throw ProtocolException("версия протокола $version, ждали ${NetSettings.PROTOCOL_VERSION}")
        }

        val type = buffer.get().toInt() and 0xFF
        if (!PacketType.isKnown(type)) {
            throw ProtocolException("неизвестный тип пакета $type")
        }

        val size = buffer.short.toInt() and 0xFFFF
        if (size > NetSettings.MAX_PAYLOAD) {
            throw ProtocolException("размер пакета $size больше ${NetSettings.MAX_PAYLOAD}")
        }

        val payload = ByteArray(size)
        if (size > 0) {
            readFully(input, payload, running, allowIdle = false)
        }
        checkPayloadShape(type, payload)
        return Packet(type, payload)
    }

    fun intPayload(value: Int): ByteArray =
        ByteBuffer.allocate(4).order(ByteOrder.BIG_ENDIAN).putInt(value).array()

    fun statePayload(remainingMask: Int, score: Int): ByteArray =
        ByteBuffer.allocate(8).order(ByteOrder.BIG_ENDIAN).putInt(remainingMask).putInt(score).array()

    fun readInt(payload: ByteArray): Int =
        ByteBuffer.wrap(payload).order(ByteOrder.BIG_ENDIAN).int

    fun readState(payload: ByteArray): Pair<Int, Int> {
        val buffer = ByteBuffer.wrap(payload).order(ByteOrder.BIG_ENDIAN)
        return buffer.int to buffer.int
    }

    fun textPayload(text: String): ByteArray {
        val bytes = text.toByteArray(StandardCharsets.UTF_8)
        if (bytes.isEmpty() || bytes.size > NetSettings.MAX_PAYLOAD) {
            throw ProtocolException("текст отказа пустой или длиннее ${NetSettings.MAX_PAYLOAD}")
        }
        return bytes
    }

    fun readText(payload: ByteArray): String = String(payload, StandardCharsets.UTF_8)

    private fun encode(packet: Packet): ByteArray {
        if (!PacketType.isKnown(packet.type)) {
            throw ProtocolException("неизвестный тип пакета ${packet.type}")
        }
        if (packet.payload.size > NetSettings.MAX_PAYLOAD) {
            throw ProtocolException("пакет слишком большой: ${packet.payload.size}")
        }
        checkPayloadShape(packet.type, packet.payload)

        val buffer = ByteBuffer.allocate(NetSettings.HEADER_SIZE + packet.payload.size)
            .order(ByteOrder.BIG_ENDIAN)
        buffer.put(NetSettings.MAGIC_0)
        buffer.put(NetSettings.MAGIC_1)
        buffer.put(NetSettings.PROTOCOL_VERSION.toByte())
        buffer.put(packet.type.toByte())
        buffer.putShort(packet.payload.size.toShort())
        buffer.put(packet.payload)
        return buffer.array()
    }

    private fun checkPayloadShape(type: Int, payload: ByteArray) {
        val expected = when (type) {
            PacketType.HELLO, PacketType.DELAY -> 0
            PacketType.WELCOME, PacketType.COLLECT, PacketType.DELAY_OK -> 4
            PacketType.STATE -> 8
            PacketType.REJECT -> payload.size
            else -> -1
        }
        if (type == PacketType.REJECT) {
            if (payload.isEmpty()) throw ProtocolException("REJECT без текста")
            return
        }
        if (payload.size != expected) {
            throw ProtocolException("тип ${PacketType.name(type)} ждёт $expected байт, пришло ${payload.size}")
        }
    }

    private fun readFully(
        input: InputStream,
        target: ByteArray,
        running: () -> Boolean,
        allowIdle: Boolean
    ): Boolean {
        var deadline = 0L
        var offset = 0
        while (offset < target.size) {
            if (!running()) throw ProtocolException("чтение остановлено")
            if (offset > 0 && deadline > 0L && System.currentTimeMillis() > deadline) {
                throw ProtocolException("таймаут чтения пакета")
            }
            try {
                val read = input.read(target, offset, target.size - offset)
                if (read < 0) throw EOFException("сокет закрыт")
                if (read > 0 && deadline == 0L) {
                    deadline = System.currentTimeMillis() + NetSettings.PACKET_READ_TIMEOUT_MS
                }
                offset += read
            } catch (_: SocketTimeoutException) {
                // Пока пакет не начался, клиент должен вернуться в цикл и отправить очередь.
                if (allowIdle && offset == 0) {
                    return false
                }
            }
        }
        return true
    }
}
