package push.messages.gateway

import kotlinx.serialization.Serializable
import push.messages.gateway.serialization.CreateSessionLinkRequestSerializer
import push.types.SessionId

@Serializable(CreateSessionLinkRequestSerializer::class)
class CreateSessionLinkRequest(
    val sessionId: SessionId,
    val version: String,
)