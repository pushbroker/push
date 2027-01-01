package push.gateway.data

import kotlin.time.Duration

interface DatabaseConfig {
    val driver: String
    val host: String
    val name: String
    val username: String
    val password: String
    val initPoolSize: Int
    val maxPoolSize: Int
    val maxIdleTime: Duration
    val maxAcquireTime: Duration
}