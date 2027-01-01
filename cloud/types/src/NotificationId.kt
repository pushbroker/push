package push.types

import kotlinx.serialization.Serializable
import kotlin.uuid.Uuid

@JvmInline
@Serializable
value class NotificationId(
    val value: Uuid,
)