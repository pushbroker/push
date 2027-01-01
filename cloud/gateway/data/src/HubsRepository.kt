package push.gateway.data

import kotlinx.coroutines.flow.Flow
import kotlinx.coroutines.flow.map
import org.jetbrains.exposed.v1.r2dbc.select
import push.gateway.data.schema.HubsTable
import push.types.ClusterId
import java.net.InetAddress

class HubsRepository {
    class GetRow(
        val clusterId: ClusterId,
        val ipAddress: InetAddress,
        val wsPort: Int,
    )

    fun get(): Flow<GetRow> =
        HubsTable.select(
            HubsTable.clusterId,
            HubsTable.ipAddress,
            HubsTable.wsPort,
        )
            .map {
                GetRow(
                    clusterId = ClusterId(it[HubsTable.clusterId]),
                    ipAddress = it[HubsTable.ipAddress],
                    wsPort = it[HubsTable.wsPort],
                )
            }
}