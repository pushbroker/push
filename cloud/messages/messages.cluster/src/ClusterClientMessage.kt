package push.messages.cluster

import kotlinx.serialization.Serializable
import push.messages.cluster.serialization.ClusterClientMessageSerializer
import push.types.Track

@Serializable(ClusterClientMessageSerializer::class)
sealed class ClusterClientMessage(
    val track: Track,
)