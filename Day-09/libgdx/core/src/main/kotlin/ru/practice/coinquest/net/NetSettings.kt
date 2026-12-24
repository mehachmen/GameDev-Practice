package ru.practice.coinquest.net

object NetSettings {
    const val PORT = 7109
    const val PROTOCOL_VERSION = 1
    const val MAGIC_0: Byte = 0x43 // 'C'
    const val MAGIC_1: Byte = 0x51 // 'Q'
    const val HEADER_SIZE = 6
    const val MAX_PAYLOAD = 64
    const val CONNECT_TIMEOUT_MS = 3000
    const val SOCKET_TIMEOUT_MS = 400
    const val ACCEPT_TIMEOUT_MS = 1000
    const val PACKET_READ_TIMEOUT_MS = 4000
    const val REPLY_TIMEOUT_MS = 2500
    const val MAX_DELAY_MS = 10000
}
