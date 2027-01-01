package push.mq

import kotlin.time.Duration

interface MqClientConfig {
    val project: String
    val endpoint: String?
    val shutdownDuration: Duration
}