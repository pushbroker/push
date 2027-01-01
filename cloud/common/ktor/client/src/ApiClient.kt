package push.ktor.client

import io.ktor.client.*
import io.ktor.client.call.*
import io.ktor.client.engine.cio.*
import io.ktor.client.plugins.*
import io.ktor.client.plugins.contentnegotiation.*
import io.ktor.client.plugins.logging.*
import io.ktor.client.request.*
import io.ktor.client.statement.*
import io.ktor.http.*
import io.ktor.serialization.*
import push.ktor.HttpStatusException
import push.ktor.route.Segment

abstract class ApiClient(
    baseUrl: String,
    contentType: ContentType,
    contentNegotiation: Configuration.() -> Unit,
    installPlugins: HttpClientConfig<*>.() -> Unit = {},
) : AutoCloseable {
    protected val httpClient: HttpClient =
        HttpClient(CIO) {
            installPlugins()
            install(ContentNegotiation) {
                contentNegotiation()
            }
            install(Logging)
            defaultRequest {
                contentType(contentType)
                url(baseUrl)
            }
        }

    protected suspend inline fun <reified R> get(
        segment: Segment,
    ): R =
        httpClient.get(segment.path)
            .let { httpResponse: HttpResponse ->
                when (httpResponse.status) {
                    HttpStatusCode.OK -> httpResponse.body()
                    else -> throw HttpStatusException(httpResponse.status)
                }
            }

    protected suspend inline fun <reified T, reified R> post(
        segment: Segment,
        request: T,
    ): R =
        httpClient.post(segment.path) {
            setBody(request)
        }
            .let { httpResponse: HttpResponse ->
                when (httpResponse.status) {
                    HttpStatusCode.Created -> httpResponse.body()
                    else -> throw HttpStatusException(httpResponse.status)
                }
            }

    override fun close() {
        httpClient.close()
    }
}