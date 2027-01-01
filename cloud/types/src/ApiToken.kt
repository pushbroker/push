package push.types

import kotlinx.serialization.Serializable
import push.Bounds
import kotlin.random.Random

@JvmInline
@Serializable
value class ApiToken(
    val value: ByteArray,
) {
    companion {
        fun generate(): ApiToken =
            ApiToken(
                Random.nextBytes(Bounds.API_TOKEN_SIZE),
            )
    }

    init {
        require(value.size == Bounds.API_TOKEN_SIZE)
    }
}