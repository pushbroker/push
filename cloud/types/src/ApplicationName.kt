package push.types

import kotlinx.serialization.Serializable
import push.Bounds

@JvmInline
@Serializable
value class ApplicationName(
    val value: String,
) {
    init {
        require(value.length in Bounds.APPLICATION_NAME_LENGTH)
    }
}