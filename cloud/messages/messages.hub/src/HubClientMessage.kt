package push.messages.hub

import kotlinx.serialization.Serializable
import push.messages.hub.seralization.HubClientMessageSerializer
import push.types.Track

@Serializable(HubClientMessageSerializer::class)
sealed class HubClientMessage(
    val track: Track,
)