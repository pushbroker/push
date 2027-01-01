package push.gateway.data

import org.jetbrains.exposed.v1.r2dbc.insert
import push.gateway.data.schema.DeliveriesTable
import push.types.NotificationId
import push.types.SessionId

class DeliveriesRepository {
    suspend fun insert(
        notificationId: NotificationId,
        sessionId: SessionId,
        status: UByte,
    ) {
        DeliveriesTable.insert {
            it[DeliveriesTable.notificationId] = notificationId.value
            it[DeliveriesTable.sessionId] = sessionId.value
            it[DeliveriesTable.status] = status
        }
    }
}