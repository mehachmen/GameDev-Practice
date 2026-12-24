package ru.practice.coinquest.net

object PacketType {
    const val HELLO = 1
    const val WELCOME = 2
    const val COLLECT = 3
    const val STATE = 4
    const val REJECT = 5
    const val DELAY = 6
    const val DELAY_OK = 7

    fun isKnown(type: Int): Boolean = type in HELLO..DELAY_OK

    fun name(type: Int): String = when (type) {
        HELLO -> "HELLO"
        WELCOME -> "WELCOME"
        COLLECT -> "COLLECT"
        STATE -> "STATE"
        REJECT -> "REJECT"
        DELAY -> "DELAY"
        DELAY_OK -> "DELAY_OK"
        else -> "UNKNOWN($type)"
    }
}

data class Packet(
    val type: Int,
    val payload: ByteArray = ByteArray(0)
) {
    override fun equals(other: Any?): Boolean {
        if (this === other) return true
        if (other !is Packet) return false
        return type == other.type && payload.contentEquals(other.payload)
    }

    override fun hashCode(): Int = 31 * type + payload.contentHashCode()
}

class ProtocolException(message: String) : Exception(message)
