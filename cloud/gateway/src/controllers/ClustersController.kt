package push.gateway.controllers

import kotlinx.coroutines.flow.groupBy
import kotlinx.coroutines.flow.map
import kotlinx.coroutines.flow.toList
import org.jetbrains.exposed.v1.r2dbc.R2dbcDatabase
import org.jetbrains.exposed.v1.r2dbc.transactions.suspendTransaction
import push.gateway.data.ClustersRepository
import push.gateway.data.HubsRepository
import push.messages.gateway.GetClustersResponse
import push.types.ClusterId

internal class ClustersController(
    private val clustersRepository: ClustersRepository,
    private val hubsRepository: HubsRepository,
    private val database: R2dbcDatabase,
) {
    suspend fun get(): GetClustersResponse {
        return GetClustersResponse(
            clusters = suspendTransaction(database) {
                val hubs: Map<ClusterId, List<HubsRepository.GetRow>> = hubsRepository.get()
                    .groupBy { it.clusterId }
                clustersRepository.get()
                    .map { cluster: ClustersRepository.GetRow ->
                        GetClustersResponse.Cluster(
                            publicKey = cluster.publicKey,
                            hubs = hubs.getValue(cluster.id)
                                .map { hub: HubsRepository.GetRow ->
                                    GetClustersResponse.Hub(
                                        ipAddress = hub.ipAddress,
                                        wsPort = hub.wsPort,
                                    )
                                },
                        )
                    }
                    .toList()
            },
        )
    }
}