package push.types

import kotlinx.serialization.Serializable
import kotlin.uuid.Uuid

@JvmInline
@Serializable
value class Track(
    val value: Uuid,
) {
    companion {
        fun generate(): Track =
            Track(
                value = Uuid.generateV7(),
            )
    }
}