package push.types

import kotlinx.serialization.Serializable
import push.Bounds

@JvmInline
@Serializable
value class InstanceName(
    val value: String,
) {
    init {
        require(value.length in Bounds.INSTANCE_NAME_LENGTH)
    }
}