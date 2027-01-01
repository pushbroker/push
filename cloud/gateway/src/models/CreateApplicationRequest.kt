package push.gateway.models

import kotlinx.serialization.Serializable
import push.types.ApplicationName

@Serializable
data class CreateApplicationRequest(
    val name: ApplicationName,
)