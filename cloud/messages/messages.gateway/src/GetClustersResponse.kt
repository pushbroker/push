package push.messages.gateway

import kotlinx.serialization.Serializable
import push.messages.gateway.serialization.GetClustersResponseSerializer
import push.types.PublicKey
import java.net.InetAddress

@Serializable(GetClustersResponseSerializer::class)
class GetClustersResponse(
    val clusters: List<Cluster>,
) {
    class Hub(
        val ipAddress: InetAddress,
        val wsPort: Int,
    )

    class Cluster(
        val publicKey: PublicKey,
        val hubs: List<Hub>,
    )
}