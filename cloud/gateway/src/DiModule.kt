package push.gateway

import org.koin.core.module.Module
import org.koin.core.module.dsl.singleOf
import org.koin.dsl.module
import push.gateway.controllers.*

internal fun createDiModule(): Module =
    module {
        registerControllers()
    }

private fun Module.registerControllers() {
    singleOf(::ApplicationsController)
    singleOf(::ClustersController)
    singleOf(::ClusterSessionsLinksController)
    singleOf(::DeliveriesController)
    singleOf(::NotificationsController)
    singleOf(::SessionsController)
}