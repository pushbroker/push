package push.gateway.data.schema

import org.jetbrains.exposed.v1.core.Column
import org.jetbrains.exposed.v1.core.dao.id.UuidTable
import push.Bounds
import kotlin.uuid.Uuid

internal object ApplicationsTable : UuidTable("applications") {
    val projectId: Column<Uuid> = uuid("project_id")
    val name: Column<String> = varchar("name", Bounds.APPLICATION_NAME_LENGTH.last)
}