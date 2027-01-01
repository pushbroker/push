package push.ktor

import io.ktor.http.*

class HttpStatusException(
    val statusCode: HttpStatusCode,
) : Exception(statusCode.description)