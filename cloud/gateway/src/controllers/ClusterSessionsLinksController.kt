package push.gateway.controllers

import io.ktor.http.*
import org.jetbrains.exposed.v1.r2dbc.R2dbcDatabase
import org.jetbrains.exposed.v1.r2dbc.transactions.suspendTransaction
import push.gateway.data.SessionsLinksRepository
import push.gateway.data.SessionsRepository
import push.ktor.HttpStatusException
import push.messages.gateway.CreateSessionLinkRequest
import push.messages.gateway.CreateSessionLinkResponse
import push.types.ApiToken
import push.types.ClusterId
import push.types.PublicKey
import push.types.SessionLinkId

internal class ClusterSessionsLinksController(
    private val sessionsRepository: SessionsRepository,
    private val sessionsLinksRepository: SessionsLinksRepository,
    private val database: R2dbcDatabase,
) {
    suspend fun create(
        clusterId: ClusterId,
        request: CreateSessionLinkRequest,
    ): CreateSessionLinkResponse {
        val apiToken: ApiToken = ApiToken.generate()
        return suspendTransaction(database) {
            val publicKey: PublicKey =
                sessionsRepository.findPublicKeyById(request.sessionId)
                    ?: throw HttpStatusException(HttpStatusCode.NotFound)
            val sessionLinkId: SessionLinkId =
                sessionsLinksRepository.insert(
                    sessionId = request.sessionId,
                    clusterId = clusterId,
                    apiToken = apiToken,
                    version = request.version,
                )
            CreateSessionLinkResponse(
                sessionLinkId = sessionLinkId,
                sessionPublicKey = publicKey,
                apiToken = apiToken,
            )
        }
    }
}