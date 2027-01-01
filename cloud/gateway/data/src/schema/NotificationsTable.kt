package push.gateway.data.schema

import org.jetbrains.exposed.v1.core.Column
import org.jetbrains.exposed.v1.core.dao.id.UuidTable
import push.Bounds
import kotlin.uuid.Uuid

internal object NotificationsTable : UuidTable("notifications") {
    val applicationId: Column<Uuid> = uuid("application_id")
    val sessionId: Column<Uuid?> = uuid("session_id").nullable()
    val instance: Column<String?> = char("instance", Bounds.INSTANCE_NAME_LENGTH.last).nullable()
    val content: Column<String> = text("content")
}