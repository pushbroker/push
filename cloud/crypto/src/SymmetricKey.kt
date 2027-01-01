package push.crypto

abstract class SymmetricKey internal constructor(
    internal val content: ByteArray,
    expectedKeyLength: Int,
) {
    init {
        require(content.size == expectedKeyLength) {
            "Key size was expected to be $expectedKeyLength bytes but ${content.size}"
        }
    }

    override fun equals(other: Any?): Boolean {
        if (this === other)
            return true
        if (javaClass != other?.javaClass)
            return false

        other as SymmetricKey
        return content.contentEquals(other.content)
    }

    override fun hashCode(): Int =
        content.contentHashCode()
}