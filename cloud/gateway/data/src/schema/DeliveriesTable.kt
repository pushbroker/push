package push.gateway.data.schema

import org.jetbrains.exposed.v1.core.Column
import org.jetbrains.exposed.v1.core.Table
import kotlin.uuid.Uuid

internal object DeliveriesTable : Table("deliveries") {
    val notificationId: Column<Uuid> = uuid("notification_id")
    val sessionId: Column<Uuid> = uuid("session_id")
    val status: Column<UByte> = ubyte("status")
}