package push.messages.session

import kotlinx.serialization.Serializable
import push.messages.session.serialization.SessionServerMessageSerializer

@Serializable(SessionServerMessageSerializer::class)
sealed interface SessionServerMessage