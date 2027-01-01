package push.gateway.data.schema

import org.jetbrains.exposed.v1.core.Column
import org.jetbrains.exposed.v1.core.Table
import push.gateway.data.types.inet
import java.net.InetAddress
import kotlin.uuid.Uuid

internal object HubsTable : Table("hubs") {
    val clusterId: Column<Uuid> = uuid("cluster_id")
    val ipAddress: Column<InetAddress> = inet("ip_address")
    val wsPort: Column<Int> = integer("ws_port")
}