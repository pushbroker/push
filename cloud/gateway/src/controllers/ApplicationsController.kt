package push.gateway.controllers

import org.jetbrains.exposed.v1.r2dbc.R2dbcDatabase
import org.jetbrains.exposed.v1.r2dbc.transactions.suspendTransaction
import push.gateway.data.ApplicationsRepository
import push.gateway.models.CreateApplicationRequest
import push.gateway.principals.JwtPrincipal

internal class ApplicationsController(
    private val applicationsRepository: ApplicationsRepository,
    private val database: R2dbcDatabase,
) {
    suspend fun create(
        jwtPrincipal: JwtPrincipal,
        request: CreateApplicationRequest,
    ) {
        suspendTransaction(database) {
            applicationsRepository.insert(
                jwtPrincipal.projectId,
                request.name,
            )
        }
    }
}