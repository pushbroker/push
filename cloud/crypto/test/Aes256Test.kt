package push.crypto.tests

import push.crypto.aes.Aes256
import push.crypto.aes.Aes256Key
import push.messages.Cryptogram
import kotlin.test.Test
import kotlin.test.assertContentEquals
import kotlin.test.assertEquals
import kotlin.test.assertFalse

class Aes256Test {
    private val aeS256 = Aes256(
        Aes256Key(
            ByteArray(size = Aes256Key.KEY_SIZE, Int::toByte),
        ),
    )

    private val iv = ByteArray(12, Int::toByte)

    private val original: ByteArray =
        "The quick brown fox jumps over the lazy dog"
            .encodeToByteArray()

    private val cryptogram = Cryptogram(
        payload = "136ab33bb490ab78e661f5f9de9e164de5b9ff149a0e320c4b478af3781b20c669758e90cebb6bb810cb189ea9850d553fd2485ad3e6a6742dd65c"
            .hexToByteArray(),
        iv = iv,
    )

    @Test
    fun encrypt() {
        assertContentEquals(
            cryptogram.payload,
            aeS256.encrypt(original, iv),
        )
    }

    @Test
    fun encryptGeneratesNewIv() {
        val one = aeS256.encrypt(original)
        val two = aeS256.encrypt(original)
        assertFalse(one.iv.contentEquals(two.iv))
        assertFalse(one.payload.contentEquals(two.payload))
        assertEquals(iv.size, one.iv.size)
    }

    @Test
    fun decrypt() {
        assertContentEquals(
            original,
            aeS256.decrypt(cryptogram),
        )
    }

    @Test
    fun canBeReused() {
        assertContentEquals(
            aeS256.encrypt(original, iv),
            aeS256.encrypt(original, iv),
        )
        assertContentEquals(
            aeS256.decrypt(cryptogram),
            aeS256.decrypt(cryptogram),
        )
    }
}