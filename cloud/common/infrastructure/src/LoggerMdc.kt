package push.infrastructure

import kotlinx.coroutines.CoroutineScope
import kotlinx.coroutines.slf4j.MDCContext
import kotlinx.coroutines.withContext
import org.slf4j.MDC
import push.types.*
import kotlin.uuid.Uuid

object LoggerMdc {
    object Parameters {
        fun set(key: String, value: String) =
            MDC.put(key, value)

        fun setProject(value: ProjectName) =
            MDC.put("project", value.value)

        fun setApplication(value: ApplicationName) =
            MDC.put("application", value.value)

        fun setSession(value: SessionId) =
            MDC.put("session", value.value.toString())

        fun setSessionLink(value: SessionLinkId) =
            MDC.put("session-link", value.value.toString())

        fun setSocket(value: Uuid) =
            MDC.put("socket", value.toString())

        fun setNotification(value: NotificationId) =
            MDC.put("notification", value.value.toString())

        fun setTrack(value: Track) =
            MDC.put("track", value.value.toString())
    }

    suspend fun <T> contextParameters(
        apply: Parameters.() -> Unit,
        block: suspend CoroutineScope.() -> T,
    ): T {
        Parameters.apply()
        return withContext(MDCContext(), block)
    }

    fun <T> contextParametersBlocking(
        apply: Parameters.() -> Unit,
        block: () -> T,
    ): T {
        val contextMap: Map<String?, String?>? = MDC.getCopyOfContextMap()
        Parameters.apply()
        return try {
            block()
        } finally {
            MDC.setContextMap(contextMap)
        }
    }
}