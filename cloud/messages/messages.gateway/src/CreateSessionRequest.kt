package push.messages.gateway

import kotlinx.serialization.Serializable
import push.messages.gateway.serialization.CreateSessionRequestSerializer
import push.types.PublicKey

@Serializable(CreateSessionRequestSerializer::class)
class CreateSessionRequest(
    val publicKey: PublicKey,
)