package push.gateway

import io.ktor.server.engine.*
import io.ktor.server.netty.*
import kotlinx.coroutines.launch
import org.koin.ktor.ext.get
import org.slf4j.Logger
import org.slf4j.LoggerFactory
import push.application.Configuration
import push.gateway.data.ClustersRepository
import push.gateway.data.ProjectsRepository
import push.gateway.data.SessionsLinksRepository
import push.gateway.modules.*
import push.mq.MqPublisher

fun main() {
    context(LoggerFactory.getLogger((object {})::class.java.packageName)) {
        val appConfig: AppConfig =
            Configuration.load()
        MqPublisher(
            config = appConfig.mq,
            topic = appConfig.mq.topic,
        ).use { mqPublisher: MqPublisher ->
            val jwkKeysCache = JwkKeysCache()
            val server: EmbeddedServer<*, *> =
                createServer(mqPublisher, jwkKeysCache, appConfig)
            server.application.launch {
                jwkKeysCache.watch()
            }
            server.start(wait = true)
        }
    }
}

context(logger: Logger)
private fun createServer(
    mqPublisher: MqPublisher,
    jwkKeysCache: JwkKeysCache,
    appConfig: AppConfig,
): EmbeddedServer<*, *> =
    embeddedServer(
        factory = Netty,
        port = appConfig.server.port,
    ) {
        dependencyInjection(appConfig)
        authentication(
            projectsRepository = get<ProjectsRepository>(),
            clustersRepository = get<ClustersRepository>(),
            sessionsLinksRepository = get<SessionsLinksRepository>(),
            jwkKeysCache,
        )
        contentNegotiation()
        routing(mqPublisher)
        callLogging()
    }