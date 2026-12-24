package ru.practice.coinquest.net

sealed class NetEvent {
    data class Log(val text: String) : NetEvent()
    data class Connected(val playerId: Int) : NetEvent()
    data class CollectRequest(val coinId: Int) : NetEvent()
    data class State(val remainingMask: Int, val score: Int) : NetEvent()
    data class Rejected(val reason: String) : NetEvent()
    data class DelayOk(val delayMs: Int, val waitedMs: Long) : NetEvent()
    data class Disconnected(val reason: String) : NetEvent()
    data class ClientCount(val count: Int) : NetEvent()
}
