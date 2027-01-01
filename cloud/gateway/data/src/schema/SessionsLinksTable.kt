package push.gateway.data.schema

import org.jetbrains.exposed.v1.core.Column
import org.jetbrains.exposed.v1.core.dao.id.UuidTable
import push.Bounds
import kotlin.uuid.Uuid

internal object SessionsLinksTable : UuidTable("sessions_links") {
    val sessionId: Column<Uuid> = uuid("session_id")
    val clusterId: Column<Uuid> = uuid("cluster_id")
    val apiToken: Column<ByteArray> = binary("api_token", Bounds.API_TOKEN_SIZE)
    val version: Column<String> = varchar("version", Bounds.VERSION_STRING_MAX_LENGTH)
}