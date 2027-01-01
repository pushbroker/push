package push.gateway.modules

import io.ktor.server.application.*
import io.ktor.server.plugins.calllogging.*
import org.slf4j.event.Level

fun Application.callLogging() {
    install(CallLogging) {
        level = Level.DEBUG
    }
}