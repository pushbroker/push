package push.messages.gateway

import kotlinx.serialization.Serializable
import push.messages.gateway.serialization.CreateSessionResponseSerializer
import push.types.SessionId

@Serializable(CreateSessionResponseSerializer::class)
class CreateSessionResponse(
    val sessionId: SessionId,
)