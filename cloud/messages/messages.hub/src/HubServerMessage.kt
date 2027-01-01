package push.messages.hub

import kotlinx.serialization.Serializable
import push.messages.hub.seralization.HubServerMessageSerializer
import push.types.Track

@Serializable(HubServerMessageSerializer::class)
sealed class HubServerMessage(
    val track: Track,
)