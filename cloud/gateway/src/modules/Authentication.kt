package push.gateway.modules

import com.auth0.jwt.JWT
import com.auth0.jwt.algorithms.Algorithm
import com.auth0.jwt.interfaces.DecodedJWT
import com.auth0.jwt.interfaces.Payload
import io.ktor.http.auth.*
import io.ktor.server.application.*
import io.ktor.server.auth.*
import io.ktor.server.auth.jwt.*
import org.jetbrains.exposed.v1.r2dbc.R2dbcDatabase
import org.jetbrains.exposed.v1.r2dbc.transactions.suspendTransaction
import org.koin.ktor.plugin.koin
import org.slf4j.Logger
import push.gateway.AuthenticationName
import push.gateway.JwkKeysCache
import push.gateway.data.ClustersRepository
import push.gateway.data.ProjectsRepository
import push.gateway.data.SessionsLinksRepository
import push.gateway.principals.ClusterTokenPrincipal
import push.gateway.principals.JwtPrincipal
import push.gateway.principals.SessionTokenPrincipal
import push.types.ApiToken
import push.types.ProjectName
import kotlin.io.encoding.Base64

context(logger: Logger)
internal fun Application.authentication(
    projectsRepository: ProjectsRepository,
    clustersRepository: ClustersRepository,
    sessionsLinksRepository: SessionsLinksRepository,
    jwkKeysCache: JwkKeysCache,
) {
    val audience = "push.broker"

    authentication {
        jwt(AuthenticationName.JWT.value) {
            verifier { authHeader: HttpAuthHeader ->
                if (authHeader !is HttpAuthHeader.Single)
                    return@verifier null
                val unverifiedJwt: DecodedJWT =
                    JWT.decode(authHeader.blob)
                        ?: return@verifier null
                val issuer: String = unverifiedJwt.issuer
                    ?: return@verifier null
                val algorithm: Algorithm =
                    jwkKeysCache.find(issuer, unverifiedJwt.keyId)
                        ?: return@verifier null
                JWT.require(algorithm)
                    .withIssuer(issuer)
                    .withAudience(audience)
                    .build()
            }

            validate { credential: JWTCredential ->
                val projectName: ProjectName =
                    credential.payload.getProjectName()
                suspendTransaction(application.koin().get<R2dbcDatabase>()) {
                    projectsRepository.findByName(projectName)
                }
                    ?.let { project: ProjectsRepository.FindByNameRow ->
                        JwtPrincipal(project.id, project.name)
                    }
            }
        }
        bearer(AuthenticationName.ClusterToken.value) {
            authenticate { credential: BearerTokenCredential ->
                getPrincipal(
                    credential = credential,
                    findIdByToken = clustersRepository::findIdByApiToken,
                    transform = ::ClusterTokenPrincipal,
                )
            }
        }
        bearer(AuthenticationName.SessionToken.value) {
            authenticate { credential: BearerTokenCredential ->
                getPrincipal(
                    credential = credential,
                    findIdByToken = sessionsLinksRepository::findSessionIdByApiToken,
                    transform = ::SessionTokenPrincipal,
                )
            }
        }
    }
}

private suspend fun <TId, TPrincipal> ApplicationCall.getPrincipal(
    credential: BearerTokenCredential,
    findIdByToken: suspend (ApiToken) -> TId?,
    transform: (TId) -> TPrincipal,
): TPrincipal? {
    val apiToken = ApiToken(
        Base64.decode(credential.token),
    )
    return suspendTransaction(application.koin().get<R2dbcDatabase>()) {
        findIdByToken(apiToken)
            ?.let(transform)
    }
}

private fun Payload.getProjectName(): ProjectName {
    val startIndex: Int = issuer.indexOf('@')
    val endIndex: Int = issuer.indexOf('.', startIndex)
    return ProjectName(issuer.substring(startIndex + 1, endIndex))
}