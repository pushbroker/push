package push.gateway.data.schema

import org.jetbrains.exposed.v1.core.Column
import org.jetbrains.exposed.v1.core.dao.id.UuidTable
import push.Bounds

internal object ProjectsTable : UuidTable("projects") {
    val name: Column<String> = varchar("name", Bounds.PROJECT_NAME_LENGTH.last)
}