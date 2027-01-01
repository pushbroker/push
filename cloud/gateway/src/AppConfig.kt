package push.gateway

import kotlinx.serialization.Serializable
import push.gateway.data.DatabaseConfig
import push.mq.MqClientConfig
import kotlin.time.Duration

@Serializable
internal class AppConfig(
    val server: Server,
    val database: Database,
    val mq: Mq,
) {
    @Serializable
    internal class Server(
        val port: Int,
    )

    @Serializable
    class Database(
        override val driver: String,
        override val host: String,
        override val name: String,
        override val username: String,
        override val password: String,
        override val initPoolSize: Int,
        override val maxPoolSize: Int,
        override val maxIdleTime: Duration,
        override val maxAcquireTime: Duration,
    ) : DatabaseConfig

    @Serializable
    class Mq(
        override val project: String,
        val topic: String,
        override val endpoint: String?,
        override val shutdownDuration: Duration,
    ) : MqClientConfig
}