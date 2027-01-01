package push.messages

import kotlinx.serialization.Serializable
import push.messages.serialization.CryptogramSerializer

@Serializable(CryptogramSerializer::class)
data class Cryptogram(
    val payload: ByteArray,
    val iv: ByteArray,
) {
    override fun equals(other: Any?): Boolean {
        if (this === other)
            return true
        if (javaClass != other?.javaClass)
            return false
        other as Cryptogram
        return payload.contentEquals(other.payload) &&
                iv.contentEquals(other.iv)
    }

    override fun hashCode(): Int {
        var result = payload.contentHashCode()
        result = 31 * result + iv.contentHashCode()
        return result
    }
}
