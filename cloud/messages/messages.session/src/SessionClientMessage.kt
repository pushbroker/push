package push.messages.session

import kotlinx.serialization.Serializable
import push.messages.session.serialization.SessionClientMessageSerializer

@Serializable(SessionClientMessageSerializer::class)
sealed interface SessionClientMessage