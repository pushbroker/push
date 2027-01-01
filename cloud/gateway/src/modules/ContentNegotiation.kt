package push.gateway.modules

import io.ktor.serialization.kotlinx.json.*
import io.ktor.serialization.kotlinx.protobuf.*
import io.ktor.server.application.*
import io.ktor.server.plugins.contentnegotiation.*

internal fun Application.contentNegotiation() {
    install(ContentNegotiation) {
        json()
        protobuf()
    }
}