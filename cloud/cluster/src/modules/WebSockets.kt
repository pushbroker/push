package push.cluster.modules

import io.ktor.server.application.*
import io.ktor.server.websocket.*

internal fun Application.webSockets() {
    install(WebSockets)
}