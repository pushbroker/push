package push.types

import kotlinx.serialization.Serializable
import push.Bounds

@JvmInline
@Serializable
value class ProjectName(
    val value: String,
) {
    init {
        require(value.length in Bounds.PROJECT_NAME_LENGTH)
    }
}