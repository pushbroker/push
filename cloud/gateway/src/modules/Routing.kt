package push.gateway.modules

import io.ktor.http.*
import io.ktor.server.application.*
import io.ktor.server.auth.*
import io.ktor.server.plugins.swagger.*
import io.ktor.server.response.*
import io.ktor.server.routing.*
import org.koin.ktor.ext.getKoin
import org.slf4j.Logger
import push.gateway.AuthenticationName
import push.gateway.api.routing.*
import push.gateway.controllers.*
import push.gateway.models.CreateApplicationRequest
import push.gateway.models.CreateNotificationRequest
import push.gateway.principals.ClusterTokenPrincipal
import push.gateway.principals.JwtPrincipal
import push.gateway.principals.SessionTokenPrincipal
import push.ktor.HttpStatusException
import push.ktor.route.Segment
import push.messages.gateway.CreateDeliveryRequest
import push.messages.gateway.CreateSessionLinkRequest
import push.messages.gateway.CreateSessionRequest
import push.mq.MqPublisher

context(logger: Logger)
internal fun Application.routing(
    mqPublisher: MqPublisher,
) {
    routing {
        swaggerUI(path = "swagger", swaggerFile = "openapi.yaml")
        route(ApiPath.clusters) { clustersSegment: ClustersSegment ->
            onGet { clustersController: ClustersController ->
                clustersController.get()
            }
            clusterAuth(
                clustersSegment::withIdByAuth,
            ) { clusterIdSegment: ClusterIdSegment, getPrincipal: RoutingContext.() -> ClusterTokenPrincipal ->
                route(clusterIdSegment.sessions) { clusterSessionsSegment: ClusterSessionsSegment ->
                    route(clusterSessionsSegment.links) {
                        onPost { clusterSessionsLinksController: ClusterSessionsLinksController, request: CreateSessionLinkRequest ->
                            clusterSessionsLinksController.create(getPrincipal().id, request)
                        }
                    }
                }
            }
        }
        route(ApiPath.sessions) { sessionsSegment: SessionsSegment ->
            onPost { sessionsController: SessionsController, request: CreateSessionRequest ->
                sessionsController.create(request)
            }
            sessionAuth(
                sessionsSegment::withIdByAuth,
            ) { sessionIdSegment: SessionIdSegment, getPrincipal: RoutingContext.() -> SessionTokenPrincipal ->
                route(sessionIdSegment.deliveries) { _: DeliveriesSegment ->
                    onPost { deliveriesController: DeliveriesController, request: CreateDeliveryRequest ->
                        deliveriesController.create(getPrincipal().id, request)
                    }
                }
            }
        }
        externalAuth { getJwtPrincipal: RoutingContext.() -> JwtPrincipal ->
            route(ApiPath.applications) {
                onPost { applicationsController: ApplicationsController, request: CreateApplicationRequest ->
                    applicationsController.create(getJwtPrincipal(), request)
                }
            }
            route(ApiPath.notifications) {
                onPost { notificationsController: NotificationsController, request: CreateNotificationRequest ->
                    notificationsController.create(getJwtPrincipal(), request, mqPublisher)
                }
            }
        }
    }
}

private fun Route.externalAuth(
    block: Route.(RoutingContext.() -> JwtPrincipal) -> Unit,
) {
    authenticate(AuthenticationName.JWT.value) {
        block {
            call.principal<JwtPrincipal>()
                ?: throw HttpStatusException(HttpStatusCode.Unauthorized)
        }
    }
}

private fun <TSegment> Route.clusterAuth(
    createSegment: () -> TSegment,
    block: Route.(TSegment, RoutingContext.() -> ClusterTokenPrincipal) -> Unit,
) {
    internalAuth(AuthenticationName.ClusterToken, createSegment, block)
}

private fun <TSegment> Route.sessionAuth(
    createSegment: () -> TSegment,
    block: Route.(TSegment, RoutingContext.() -> SessionTokenPrincipal) -> Unit,
) {
    internalAuth(AuthenticationName.SessionToken, createSegment, block)
}

private inline fun <TSegment, reified TPrincipal : Any> Route.internalAuth(
    authenticationName: AuthenticationName,
    crossinline createSegment: () -> TSegment,
    crossinline block: Route.(TSegment, RoutingContext.() -> TPrincipal) -> Unit,
) {
    authenticate(authenticationName.value) {
        block(createSegment()) {
            call.principal<TPrincipal>()
                ?: throw HttpStatusException(HttpStatusCode.Unauthorized)
        }
    }
}

private fun <T : Segment> Route.route(
    segment: T,
    block: Route.(T) -> Unit,
) {
    route(segment.name) {
        block(segment)
    }
}

private inline fun <reified TService : Any, reified R : Any> Route.onGet(
    crossinline block: suspend RoutingContext.(TService) -> R,
) {
    get {
        onRequest(HttpStatusCode.OK, block)
    }
}

private inline fun <reified TService : Any, reified TRequest, reified R : Any> Route.onPost(
    crossinline block: suspend RoutingContext.(TService, TRequest) -> R,
) {
    post { request: TRequest ->
        onRequest(HttpStatusCode.Created) { service: TService ->
            block(service, request)
        }
    }
}

private inline fun <reified TService : Any, reified TRequest, reified TResponse : Any> Route.onPut(
    crossinline block: suspend RoutingContext.(TService, TRequest) -> TResponse,
) {
    put { request: TRequest ->
        onRequest(HttpStatusCode.NoContent) { service: TService ->
            block(service, request)
        }
    }
}

private suspend inline fun <reified TService : Any, reified TResponse : Any> RoutingContext.onRequest(
    httpStatusCode: HttpStatusCode,
    crossinline block: suspend RoutingContext.(TService) -> TResponse,
) {
    val service: TService =
        call.getKoin().get<TService>()
    try {
        call.respond(
            status = httpStatusCode,
            message = block(service),
        )
    } catch (cause: HttpStatusException) {
        call.response.status(cause.statusCode)
    }
}