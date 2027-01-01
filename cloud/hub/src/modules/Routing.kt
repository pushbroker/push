package push.hub.modules

import io.ktor.server.application.*
import io.ktor.server.routing.*
import io.ktor.server.websocket.*
import io.ktor.websocket.*
import kotlinx.coroutines.CancellationException
import kotlinx.coroutines.Dispatchers
import kotlinx.coroutines.flow.SharedFlow
import kotlinx.coroutines.flow.first
import kotlinx.coroutines.launch
import kotlinx.coroutines.withTimeoutOrNull
import kotlinx.serialization.protobuf.ProtoBuf
import org.slf4j.Logger
import push.infrastructure.LoggerMdc
import push.ktor.server.WebSocketMonitor
import push.messages.Cryptogram
import push.messages.cluster.*
import push.messages.hub.*
import push.messages.hub.seralization.HubClientMessageSerializer
import push.messages.hub.seralization.HubServerMessageSerializer
import push.types.SessionLinkId
import push.types.Track
import kotlin.time.Duration.Companion.seconds
import kotlin.uuid.Uuid

context(logger: Logger)
internal fun Application.routing(
    messagesFlow: SharedFlow<ClusterServerMessage>,
    webSocketMonitor: WebSocketMonitor,
    sendClusterMessage: suspend (ClusterClientMessage) -> Unit,
) {
    routing {
        webSocketRaw {
            val sessionLinkId: SessionLinkId? =
                createSessionLink(messagesFlow, sendClusterMessage)
            if (sessionLinkId != null) {
                LoggerMdc.contextParameters(
                    {
                        setSessionLink(sessionLinkId)
                    },
                ) {
                    startSession(
                        sessionLinkId,
                        messagesFlow,
                        webSocketMonitor,
                        sendClusterMessage,
                    )
                }
            }
        }
    }
}

suspend fun WebSocketSession.createSessionLink(
    messagesFlow: SharedFlow<ClusterServerMessage>,
    sendClusterMessage: suspend (ClusterClientMessage) -> Unit,
): SessionLinkId? {
    val createSessionLinkResponse: ClusterServerCreateSessionLinkResponse =
        withTimeoutOrNull(5.seconds) {
            createUpstreamSessionLink(messagesFlow, sendClusterMessage)
        } ?: return null
    val sendResponse: suspend (Cryptogram) -> Unit = { cryptogram: Cryptogram ->
        send(
            content = ProtoBuf.encodeToByteArray(
                serializer = HubServerMessageSerializer(),
                value = HubServerCreateSessionLinkResponse(createSessionLinkResponse.track, cryptogram),
            ),
        )
    }
    return when (val result = createSessionLinkResponse.result) {
        is ClusterServerCreateSessionLinkResponse.Success -> {
            sendResponse(result.cryptogram)
            result.sessionLinkId
        }

        is ClusterServerCreateSessionLinkResponse.Error -> {
            sendResponse(result.cryptogram)
            null
        }
    }
}

suspend fun WebSocketSession.createUpstreamSessionLink(
    messagesFlow: SharedFlow<ClusterServerMessage>,
    sendClusterMessage: suspend (ClusterClientMessage) -> Unit,
): ClusterServerCreateSessionLinkResponse {
    val frame: Frame = incoming.receive()
    check(frame is Frame.Binary)
    val message: HubClientMessage =
        ProtoBuf.decodeFromByteArray(
            deserializer = HubClientMessageSerializer(),
            bytes = frame.data,
        )
    check(message is HubClientCreateSessionLinkRequest)
    val requestId: Uuid = Uuid.random()
    sendClusterMessage(
        ClusterClientCreateSessionLinkRequest(
            message.track,
            requestId,
            message.ephemeralKey,
            message.cryptogram,
        ),
    )
    var createSessionLinkResponse: ClusterServerCreateSessionLinkResponse?
    do {
        createSessionLinkResponse = messagesFlow.first() as? ClusterServerCreateSessionLinkResponse
    } while (createSessionLinkResponse?.requestId != requestId)
    return createSessionLinkResponse
}

context(logger: Logger)
internal suspend fun WebSocketServerSession.startSession(
    sessionLinkId: SessionLinkId,
    messagesFlow: SharedFlow<ClusterServerMessage>,
    webSocketMonitor: WebSocketMonitor,
    sendClusterMessage: suspend (ClusterClientMessage) -> Unit,
) {
    call.launch(Dispatchers.IO) {
        messagesFlow.consumeMessages(sessionLinkId)
    }
    logger.info("Websocket session started")
    try {
        webSocketMonitor.watch(
            {
                setSessionLink(sessionLinkId)
            },
        ) { activity: WebSocketMonitor.Activity ->
            val clientMessageSerializer = HubClientMessageSerializer()
            for (frame in incoming) {
                activity.frameReceived(frame)
                when (frame) {
                    is Frame.Binary -> {
                        val message: HubClientMessage =
                            ProtoBuf.decodeFromByteArray(
                                deserializer = clientMessageSerializer,
                                bytes = frame.data,
                            )
                        LoggerMdc.contextParameters(
                            {
                                setTrack(message.track)
                            },
                        ) {
                            when (message) {
                                is HubClientSessionLinkMessage -> {
                                    logger.info("Forwarding message to upstream")
                                    sendClusterMessage(
                                        ClusterClientSessionLinkMessage(
                                            track = message.track,
                                            sessionLinkId = sessionLinkId,
                                            cryptogram = message.cryptogram,
                                        ),
                                    )
                                }

                                is HubClientCreateSessionLinkRequest -> {}
                            }
                        }
                    }

                    is Frame.Text -> {}
                    is Frame.Pong -> {}
                    is Frame.Ping -> send(Frame.Pong(frame.data))
                    is Frame.Close -> send(Frame.Close())
                }
            }
        }
    } catch (cause: Throwable) {
        if (cause !is CancellationException)
            logger.error("Websocket session exception", cause)
        throw cause
    } finally {
        sendClusterMessage(
            ClusterClientRemoveSessionLinkRequest(Track.generate(), sessionLinkId),
        )
    }
    logger.info("Websocket session ends")
}

context(websocketSession: WebSocketServerSession, logger: Logger)
private suspend fun SharedFlow<ClusterServerMessage>.consumeMessages(
    sessionLinkId: SessionLinkId,
): Nothing {
    val serverMessageSerializer = HubServerMessageSerializer()
    val sendMessage: suspend (HubServerMessage) -> Unit =
        { serverMessage: HubServerMessage ->
            websocketSession.send(
                content = ProtoBuf.encodeToByteArray(
                    serializer = serverMessageSerializer,
                    value = serverMessage,
                ),
            )
        }
    collect { message: ClusterServerMessage ->
        when (message) {
            is ClusterServerSessionLinkMessage ->
                if (message.sessionLinkId == sessionLinkId) {
                    LoggerMdc.contextParameters(
                        {
                            setTrack(message.track)
                        },
                    ) {
                        logger.info("Forwarding message to downstream")
                        sendMessage(
                            HubServerSessionLinkMessage(
                                message.track,
                                message.cryptogram,
                            ),
                        )
                    }
                }

            is ClusterServerCreateSessionLinkResponse -> {}
        }
    }
}