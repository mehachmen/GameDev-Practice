package ru.practice.coinquest.net

import java.util.concurrent.ConcurrentLinkedQueue

class MessageQueue {
    private val events = ConcurrentLinkedQueue<NetEvent>()

    fun offer(event: NetEvent) {
        events.offer(event)
    }

    fun poll(): NetEvent? = events.poll()
}
