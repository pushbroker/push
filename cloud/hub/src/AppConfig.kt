package push.hub

import kotlinx.serialization.Serializable
import kotlin.time.Duration

@Serializable
internal class AppConfig(
    val server: Server,
    val clusterUrl: String,
) {
    @Serializable
    internal class Server(
        val port: Int,
        val websocket: WebSocket,
    ) {
        @Serializable
        internal class WebSocket(
            val pingInterval: Duration,
            val pongTimeout: Duration,
        )
    }
}