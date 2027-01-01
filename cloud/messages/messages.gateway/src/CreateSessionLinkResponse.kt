package push.messages.gateway

import kotlinx.serialization.Serializable
import push.messages.gateway.serialization.CreateSessionLinkResponseSerializer
import push.types.ApiToken
import push.types.PublicKey
import push.types.SessionLinkId

@Serializable(CreateSessionLinkResponseSerializer::class)
class CreateSessionLinkResponse(
    val sessionLinkId: SessionLinkId,
    val sessionPublicKey: PublicKey,
    val apiToken: ApiToken,
)