package push.cluster

import io.ktor.server.cio.*
import io.ktor.server.engine.*
import kotlinx.coroutines.launch
import org.slf4j.LoggerFactory
import push.application.Configuration
import push.cluster.modules.routing
import push.cluster.modules.webSockets
import push.ktor.server.WebSocketMonitor
import push.mq.MqSubscriber

fun main() {
    context(LoggerFactory.getLogger((object {})::class.java.packageName)) {
        val appConfig: AppConfig = Configuration.load()
        MqSubscriber(
            appConfig.mq,
            appConfig.mq.subscription,
        ).use { mqSubscriber: MqSubscriber ->
            val webSocketMonitor = WebSocketMonitor(
                appConfig.server.websocket.pingInterval,
                appConfig.server.websocket.pongTimeout,
            )
            val server: EmbeddedServer<*, *> =
                embeddedServer(
                    factory = CIO,
                    port = appConfig.server.port,
                ) {
                    webSockets()
                    routing(mqSubscriber.messagesFlow, webSocketMonitor, appConfig)
                }
            server.application.launch {
                webSocketMonitor.start()
            }
            server.start(wait = true)
        }
    }
}
