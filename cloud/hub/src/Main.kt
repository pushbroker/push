package push.hub

import io.ktor.client.plugins.websocket.*
import io.ktor.server.cio.*
import io.ktor.server.engine.*
import io.ktor.websocket.*
import kotlinx.coroutines.Dispatchers
import kotlinx.coroutines.coroutineScope
import kotlinx.coroutines.flow.MutableSharedFlow
import kotlinx.coroutines.flow.asSharedFlow
import kotlinx.coroutines.launch
import kotlinx.serialization.protobuf.ProtoBuf
import org.slf4j.LoggerFactory
import push.application.Configuration
import push.hub.modules.routing
import push.hub.modules.webSockets
import push.ktor.server.WebSocketMonitor
import push.messages.cluster.ClusterClientMessage
import push.messages.cluster.ClusterServerMessage
import push.messages.cluster.serialization.ClusterClientMessageSerializer
import push.messages.cluster.serialization.ClusterServerMessageSerializer

suspend fun main() {
    context(LoggerFactory.getLogger((object {})::class.java.packageName)) {
        val appConfig: AppConfig = Configuration.load()
        val messagesFlow = MutableSharedFlow<ClusterServerMessage>()
        ClusterClient(
            appConfig.clusterUrl,
        ).use { clusterClient: ClusterClient ->
            clusterClient.webSocket { clusterClientSession: DefaultClientWebSocketSession ->
                val clusterClientMessageSerializer = ClusterClientMessageSerializer()
                val sendClusterMessage: suspend (ClusterClientMessage) -> Unit =
                    { message: ClusterClientMessage ->
                        clusterClientSession.send(
                            content = ProtoBuf.encodeToByteArray(
                                serializer = clusterClientMessageSerializer,
                                value = message,
                            ),
                        )
                    }
                coroutineScope {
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
                            routing(messagesFlow.asSharedFlow(), webSocketMonitor, sendClusterMessage)
                        }
                    server.application.launch {
                        launch(Dispatchers.IO) {
                            val serializer = ClusterServerMessageSerializer()
                            for (frame in clusterClientSession.incoming) {
                                check(frame is Frame.Binary)
                                messagesFlow.emit(
                                    ProtoBuf.decodeFromByteArray(
                                        deserializer = serializer,
                                        bytes = frame.data,
                                    ),
                                )
                            }
                        }
                        webSocketMonitor.start()
                    }
                    server.start()
                }
            }
        }
    }
}