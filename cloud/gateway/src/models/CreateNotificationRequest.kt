package push.gateway.models

import kotlinx.serialization.Serializable
import push.types.ApplicationName
import push.types.InstanceName
import push.types.SessionId

@Serializable
data class CreateNotificationRequest(
    val scope: Scope,
    val content: String,
    val toast: Toast? = null,
) {
    @Serializable
    data class Scope(
        val application: ApplicationName,
        val session: SessionId? = null,
        val instance: InstanceName? = null,
    )

    @Serializable
    data class Toast(
        val title: String,
        val body: String = "",
    )
}