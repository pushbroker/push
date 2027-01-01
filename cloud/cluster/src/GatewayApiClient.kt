package push.cluster

import io.ktor.client.plugins.auth.*
import io.ktor.client.plugins.auth.providers.*
import io.ktor.http.*
import io.ktor.serialization.kotlinx.*
import kotlinx.serialization.protobuf.ProtoBuf
import push.gateway.api.routing.ApiPath
import push.ktor.client.ApiClient
import push.messages.gateway.CreateSessionLinkRequest
import push.messages.gateway.CreateSessionLinkResponse

internal class GatewayApiClient(
    apiConfig: AppConfig.GatewayApi,
) : ApiClient(
    apiConfig.url,
    ContentType.Application.ProtoBuf,
    {
        serialization(ContentType.Application.ProtoBuf, ProtoBuf)
    },
    {
        install(Auth) {
            bearer {
                loadTokens {
                    BearerTokens(
                        accessToken = apiConfig.token,
                        refreshToken = null,
                    )
                }
            }
        }
    },
) {
    suspend fun createClusterSessionLink(
        request: CreateSessionLinkRequest,
    ): CreateSessionLinkResponse =
        post(
            ApiPath.clusters.withIdByAuth().sessions.links,
            request,
        )
}