package push.types

import push.Bounds

@JvmInline
value class PublicKey(
    val value: ByteArray,
) {
    init {
        require(value.size == Bounds.PUBLIC_KEY_SIZE)
    }
}