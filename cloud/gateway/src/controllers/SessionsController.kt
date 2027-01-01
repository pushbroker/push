package push.gateway.controllers

import org.jetbrains.exposed.v1.r2dbc.R2dbcDatabase
import org.jetbrains.exposed.v1.r2dbc.transactions.suspendTransaction
import push.gateway.data.SessionsRepository
import push.messages.gateway.CreateSessionRequest
import push.messages.gateway.CreateSessionResponse
import push.types.SessionId

internal class SessionsController(
    private val sessionsRepository: SessionsRepository,
    private val database: R2dbcDatabase,
) {
    suspend fun create(
        request: CreateSessionRequest,
    ): CreateSessionResponse {
        val sessionId: SessionId =
            suspendTransaction(database) {
                sessionsRepository.insert(
                    request.publicKey,
                )
            }
        return CreateSessionResponse(sessionId)
    }
}