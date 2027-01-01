package push.cluster

import kotlinx.serialization.Serializable
import push.mq.MqClientConfig
import kotlin.time.Duration

@Serializable
internal class AppConfig(
    val server: Server,
    val mq: Mq,
    val gateway: GatewayApi,
    val privateKeyPath: String,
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

    @Serializable
    internal class GatewayApi(
        val url: String,
        val token: String,
    )

    @Serializable
    internal class Mq(
        override val project: String,
        val subscription: String,
        override val endpoint: String?,
        override val shutdownDuration: Duration,
    ) : MqClientConfig
}