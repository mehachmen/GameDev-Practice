package ru.practice.coinquest.net

enum class Role {
    LOCAL,
    SERVER,
    CLIENT
}

data class LaunchConfig(
    val role: Role,
    val host: String = "127.0.0.1",
    val port: Int = NetSettings.PORT,
    val delayMs: Int = 0
) {
    companion object {
        fun parse(args: Array<String>): LaunchConfig {
            var role = Role.LOCAL
            var host = "127.0.0.1"
            var port = NetSettings.PORT
            var delayMs = 0

            for (arg in args) {
                when {
                    arg == "--server" -> role = Role.SERVER
                    arg.startsWith("--join=") -> {
                        role = Role.CLIENT
                        host = arg.removePrefix("--join=").ifBlank { "127.0.0.1" }
                    }
                    arg.startsWith("--port=") -> {
                        port = arg.removePrefix("--port=").toIntOrNull() ?: NetSettings.PORT
                    }
                    arg.startsWith("--delay-ms=") -> {
                        delayMs = arg.removePrefix("--delay-ms=").toIntOrNull() ?: 0
                    }
                }
            }

            return LaunchConfig(role, host, port, delayMs.coerceIn(0, NetSettings.MAX_DELAY_MS))
        }
    }
}
