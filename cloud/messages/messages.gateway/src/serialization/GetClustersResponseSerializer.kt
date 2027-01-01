package push.messages.gateway.serialization

import kotlinx.serialization.KSerializer
import push.messages.Convert
import push.messages.gateway.GetClustersResponse
import push.messages.serialization.MappingSerializer
import java.net.InetAddress

class GetClustersResponseSerializer :
    MappingSerializer<GetClustersResponse, push.messages.gateway.schema.GetClustersResponse> {
    override val serializer: KSerializer<push.messages.gateway.schema.GetClustersResponse>
        get() = push.messages.gateway.schema.GetClustersResponse.serializer()

    override fun fromSerializable(value: push.messages.gateway.schema.GetClustersResponse): GetClustersResponse =
        GetClustersResponse(
            clusters = Convert.from(value.clusters) { cluster: push.messages.gateway.schema.GetClustersResponse.Cluster ->
                GetClustersResponse.Cluster(
                    publicKey = Convert.publicKey.from(cluster.publicKey),
                    hubs = Convert.from(cluster.hubs) { hub: push.messages.gateway.schema.GetClustersResponse.Cluster.Hub ->
                        val ipAddress: InetAddress = InetAddress.getByAddress(Convert.from(hub.ipAddress))
                        GetClustersResponse.Hub(
                            ipAddress = ipAddress,
                            wsPort = Convert.int.from(hub.wsPort),
                        )
                    },
                )
            },
        )

    override fun toSerializable(value: GetClustersResponse): push.messages.gateway.schema.GetClustersResponse =
        push.messages.gateway.schema.GetClustersResponse(
            clusters = value.clusters.map { cluster: GetClustersResponse.Cluster ->
                push.messages.gateway.schema.GetClustersResponse.Cluster(
                    publicKey = Convert.publicKey.to(cluster.publicKey),
                    hubs = cluster.hubs.map { hub: GetClustersResponse.Hub ->
                        push.messages.gateway.schema.GetClustersResponse.Cluster.Hub(
                            ipAddress = hub.ipAddress.address,
                            wsPort = hub.wsPort,
                        )
                    },
                )
            },
        )
}