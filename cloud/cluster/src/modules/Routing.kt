package push.cluster.modules

import io.ktor.server.application.*
import io.ktor.server.routing.*
import io.ktor.server.websocket.*
import io.ktor.websocket.*
import kotlinx.coroutines.CancellationException
import kotlinx.coroutines.Dispatchers
import kotlinx.coroutines.flow.SharedFlow
import kotlinx.coroutines.launch
import kotlinx.io.files.Path
import kotlinx.serialization.protobuf.ProtoBuf
import org.slf4j.Logger
import push.cluster.AppConfig
import push.cluster.SessionLink
import push.cluster.handlers.Handler
import push.cluster.handlers.client.MqMessageHandler
import push.cluster.handlers.client.MqNotificationMessageHandler
import push.cluster.handlers.server.*
import push.crypto.Io
import push.crypto.KeyAgreement
import push.infrastructure.LoggerMdc
import push.ktor.server.WebSocketMonitor
import push.messages.cluster.ClusterClientMessage
import push.messages.cluster.ClusterServerMessage
import push.messages.cluster.serialization.ClusterClientMessageSerializer
import push.messages.cluster.serialization.ClusterServerMessageSerializer
import push.messages.mq.MqMessage
import push.types.SessionLinkId
import kotlin.uuid.Uuid

context(logger: Logger)
internal fun Application.routing(
    mqMessageFlow: SharedFlow<MqMessage>,
    webSocketMonitor: WebSocketMonitor,
    appConfig: AppConfig,
) {
    val keyAgreement = KeyAgreement(
        Io().readPrivateKey(
            Path(appConfig.privateKeyPath),
        ),
    )
    val clientMessageSerializer = ClusterClientMessageSerializer()
    val serverMessageSerializer = ClusterServerMessageSerializer()
    routing {
        webSocketRaw {
            val sessions: MutableMap<SessionLinkId, SessionLink> = mutableMapOf()
            val sendMessage: suspend (ClusterServerMessage) -> Unit =
                { serverMessage: ClusterServerMessage ->
                    send(
                        content = ProtoBuf.encodeToByteArray(
                            serializer = serverMessageSerializer,
                            value = serverMessage,
                        ),
                    )
                }
            val socketId: Uuid = Uuid.generateV7()
            LoggerMdc.contextParameters(
                {
                    setSocket(socketId)
                },
            ) {
                call.launch(Dispatchers.IO) {
                    val mqMessageHandler: Handler<MqMessage> =
                        createMqMessageHandler(sessions, sendMessage)
                    mqMessageFlow.collect { mqMessage: MqMessage ->
                        logger.info("MQ message received")
                        mqMessageHandler.handle(mqMessage)
                    }
                }
                logger.info("Websocket session started")
                try {
                    val clientMessageHandler: Handler<ClusterClientMessage> =
                        createClientMessageHandler(keyAgreement, sessions, appConfig, sendMessage)
                    collectWebSocket(
                        socketId,
                        webSocketMonitor,
                        clientMessageHandler,
                        clientMessageSerializer,
                    )
                } catch (cause: Throwable) {
                    if (cause !is CancellationException)
                        logger.error("Websocket session exception", cause)
                    throw cause
                }
                logger.info("Websocket session ends")
            }
        }
    }
}

private fun createClientMessageHandler(
    keyAgreement: KeyAgreement,
    sessions: MutableMap<SessionLinkId, SessionLink>,
    appConfig: AppConfig,
    sendMessage: suspend (ClusterServerMessage) -> Unit,
): Handler<ClusterClientMessage> =
    ClientMessageHandler(
        sessionLinkMessageHandler = ClusterClientSessionLinkMessageHandler(
            sessions = sessions,
            addApplicationRequestHandler = SessionClientAddApplicationRequestHandler(),
            removeApplicationRequestHandler = SessionClientRemoveApplicationRequestHandler(),
        ),
        createSessionLinkRequestHandler = SessionClientCreateSessionLinkRequestHandler(
            keyAgreement = keyAgreement,
            sessions = sessions,
            appConfig = appConfig,
            sendMessage = sendMessage,
        ),
        removeSessionLinkRequestHandler = ClusterClientRemoveSessionLinkRequestHandler(
            sessions = sessions,
        ),
    )

private fun createMqMessageHandler(
    sessions: MutableMap<SessionLinkId, SessionLink>,
    sendMessage: suspend (ClusterServerMessage) -> Unit,
): Handler<MqMessage> =
    MqMessageHandler(
        mqNotificationMessageHandler = MqNotificationMessageHandler(
            sessions = sessions,
            sendMessage = sendMessage,
        ),
    )

context(logger: Logger)
private suspend fun WebSocketServerSession.collectWebSocket(
    socketId: Uuid,
    webSocketMonitor: WebSocketMonitor,
    clientMessageHandler: Handler<ClusterClientMessage>,
    clientMessageSerializer: ClusterClientMessageSerializer,
) {
    webSocketMonitor.watch(
        setLoggerMdc = {
            setSocket(socketId)
        },
    ) { activity: WebSocketMonitor.Activity ->
        for (frame in incoming) {
            activity.frameReceived(frame)
            when (frame) {
                is Frame.Binary ->
                    clientMessageHandler.handle(
                        input = ProtoBuf.decodeFromByteArray(
                            deserializer = clientMessageSerializer,
                            bytes = frame.data,
                        ),
                    )

                is Frame.Text -> {}
                is Frame.Ping -> send(Frame.Pong(frame.data))
                is Frame.Pong -> {}
                is Frame.Close -> send(Frame.Close())
            }
        }
    }
}