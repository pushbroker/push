package push.messages.cluster

import kotlinx.serialization.Serializable
import push.messages.cluster.serialization.ClusterServerMessageSerializer
import push.types.Track

@Serializable(ClusterServerMessageSerializer::class)
sealed class ClusterServerMessage(
    val track: Track,
)