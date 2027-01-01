package push.gateway.controllers

import org.jetbrains.exposed.v1.r2dbc.R2dbcDatabase
import org.jetbrains.exposed.v1.r2dbc.transactions.suspendTransaction
import push.gateway.data.DeliveriesRepository
import push.messages.gateway.CreateDeliveryRequest
import push.messages.gateway.CreateDeliveryResponse
import push.types.SessionId

internal class DeliveriesController(
    private val database: R2dbcDatabase,
    private val deliveriesRepository: DeliveriesRepository,
) {
    suspend fun create(
        sessionId: SessionId,
        request: CreateDeliveryRequest,
    ): CreateDeliveryResponse {
        suspendTransaction(database) {
            deliveriesRepository.insert(
                notificationId = request.notificationId,
                sessionId = sessionId,
                status = request.status.value,
            )
        }
        return CreateDeliveryResponse()
    }
}