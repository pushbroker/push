package push.hub

import io.ktor.client.plugins.websocket.*
import io.ktor.http.*
import push.ktor.client.ApiClient

internal class ClusterClient(
    clusterUrl: String,
) : ApiClient(
    clusterUrl,
    ContentType.Application.ProtoBuf,
    {},
    {
        install(WebSockets)
    },
) {
    suspend fun webSocket(
        block: suspend (DefaultClientWebSocketSession) -> Unit,
    ): Unit =
        httpClient.webSocket(block = block)
}