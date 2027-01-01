package push.gateway.data.schema

import org.jetbrains.exposed.v1.core.Column
import org.jetbrains.exposed.v1.core.Table
import kotlin.uuid.Uuid

internal object ToastNotificationsTable : Table("toast_notifications") {
    val notificationId: Column<Uuid> = uuid("notification_id")
    val title: Column<String> = text("title")
    val body: Column<String> = text("body")
}