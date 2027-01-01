package push.gateway

import com.auth0.jwk.Jwk
import com.auth0.jwk.JwksHttpClient
import com.auth0.jwk.JwksHttpResponse
import com.auth0.jwk.UrlJwkProvider
import com.auth0.jwt.algorithms.Algorithm
import io.ktor.client.*
import io.ktor.client.request.*
import io.ktor.client.statement.*
import io.ktor.http.*
import kotlinx.coroutines.delay
import kotlinx.coroutines.runBlocking
import kotlinx.coroutines.sync.Mutex
import kotlinx.coroutines.sync.withLock
import org.slf4j.Logger
import push.infrastructure.LoggerMdc
import java.net.URI
import java.net.URL
import java.net.URLEncoder
import java.nio.charset.StandardCharsets
import java.security.interfaces.RSAPublicKey
import kotlin.time.Clock
import kotlin.time.Duration
import kotlin.time.Duration.Companion.hours
import kotlin.time.Duration.Companion.seconds
import kotlin.time.Instant

internal class JwkKeysCache {
    private data class AlgorithmContext(
        val algorithm: Algorithm?,
        val expiredAt: Instant,
    )

    private class JwkKeysClient : JwksHttpClient {
        companion {
            private val defaultMaxAge: Duration = 1.hours
        }

        var maxAge: Duration = defaultMaxAge

        override fun fetch(url: URL): JwksHttpResponse? =
            runBlocking {
                val response: HttpResponse =
                    HttpClient().use { httpClient: HttpClient ->
                        httpClient.get(url)
                    }
                if (response.status != HttpStatusCode.OK)
                    return@runBlocking null

                response.headers.getMaxAge()
                    ?.let { value: Long ->
                        maxAge = value.seconds
                    }
                JwksHttpResponse(response.bodyAsText())
            }

        private fun Headers.getMaxAge(): Long? =
            get("Cache-Control")
                ?.split(',')
                ?.map(String::trim)
                ?.singleOrNull {
                    it.startsWith("max-age=")
                }
                ?.substringAfter('=')
                ?.toLongOrNull()
    }

    companion {
        private val jwksBaseUri: URI =
            URI("https://www.googleapis.com/service_accounts/v1/jwk/")
    }

    private val cache = mutableMapOf<String, MutableMap<String, AlgorithmContext>>()
    private val cacheMutex = Mutex()
    private val requestMutex = Mutex()

    context(logger: Logger)
    suspend fun watch(): Nothing {
        while (true) {
            val now: Instant = Clock.System.now()
            var minExpirationTime: Instant = now + 1.hours
            cacheMutex.withLock {
                cache.entries.removeIf { [issuer, issuerKeys] ->
                    issuerKeys.entries.removeIf { [keyId, algorithmInfo] ->
                        LoggerMdc.contextParametersBlocking(
                            {
                                set("jwk-issuer", issuer)
                                set("jwk-key-id", keyId)
                            },
                        ) {
                            if (algorithmInfo.expiredAt < now) {
                                logger.debug("Jwk key expired")
                                true
                            } else {
                                logger.trace("Jwk key still active")
                                minExpirationTime = minOf(minExpirationTime, algorithmInfo.expiredAt)
                                false
                            }
                        }
                    }
                    issuerKeys.isEmpty()
                }
            }
            delay(minExpirationTime - now)
        }
    }

    context(logger: Logger)
    suspend fun find(
        issuer: String,
        keyId: String,
    ): Algorithm? {
        var algorithmContext: AlgorithmContext? = cache[issuer]?.get(keyId)
        if (algorithmContext != null)
            return algorithmContext.algorithm

        return requestMutex.withLock {
            algorithmContext = cache[issuer]?.get(keyId)
            if (algorithmContext == null) {
                val newAlgorithmContext: AlgorithmContext =
                    getAlgorithmContext(issuer, keyId)
                cacheMutex.withLock {
                    cache.getOrPut(issuer, ::mutableMapOf)
                        .put(keyId, newAlgorithmContext)
                }
                newAlgorithmContext.algorithm
            } else {
                algorithmContext.algorithm
            }
        }
    }

    context(logger: Logger)
    private fun getAlgorithmContext(
        issuer: String,
        keyId: String,
    ): AlgorithmContext {
        val keysUrl: URL =
            jwksBaseUri.resolve(
                URLEncoder.encode(issuer, StandardCharsets.UTF_8),
            )
                .toURL()
        val jwkKeysClient = JwkKeysClient()
        val jwk: Jwk? =
            UrlJwkProvider(keysUrl, jwkKeysClient)
                .get(keyId)
        return AlgorithmContext(
            algorithm = when (jwk?.algorithm) {
                null -> null
                "RS256" -> Algorithm.RSA256(jwk.publicKey as RSAPublicKey, null)
                else -> {
                    logger.error("JWK algorithm ${jwk.algorithm} not supported")
                    null
                }
            },
            expiredAt = Clock.System.now() + jwkKeysClient.maxAge,
        )
    }
}