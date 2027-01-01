package push.gateway.modules

import io.ktor.server.application.*
import org.koin.ktor.plugin.Koin
import push.gateway.AppConfig

internal fun Application.dependencyInjection(
    appConfig: AppConfig,
) {
    install(Koin) {
        modules(
            push.gateway.createDiModule(),
            push.gateway.data.createDiModule(appConfig.database),
        )
    }
}