package push.crypto.aes

import org.bouncycastle.jce.provider.BouncyCastleProvider
import push.messages.Cryptogram
import javax.crypto.Cipher
import javax.crypto.spec.IvParameterSpec
import javax.crypto.spec.SecretKeySpec

class Aes256(
    key: Aes256Key,
) : Aes {
    companion {
        private val bcProvider = BouncyCastleProvider()

        private fun createCipher(): Cipher =
            Cipher.getInstance("AES/GCM/NoPadding", bcProvider)

        private fun process(
            input: ByteArray,
            cipher: Cipher,
        ): ByteArray {
            val buffer = ByteArray(
                cipher.getOutputSize(input.size),
            )
            val bytesProcessed: Int =
                cipher.doFinal(input, 0, input.size, buffer, 0)
            check(bytesProcessed == buffer.size)
            return buffer
        }
    }

    val keySpec: SecretKeySpec =
        SecretKeySpec(key.content, "AES")

    override fun encrypt(
        input: ByteArray,
    ): Cryptogram {
        val cipher: Cipher = createCipher()
        cipher.init(Cipher.ENCRYPT_MODE, keySpec)
        return Cryptogram(
            payload = process(input, cipher),
            iv = cipher.iv,
        )
    }

    internal fun encrypt(
        input: ByteArray,
        iv: ByteArray,
    ): ByteArray {
        val cipher: Cipher = createCipher()
        cipher.init(Cipher.ENCRYPT_MODE, keySpec, IvParameterSpec(iv))
        return process(input, cipher)
    }

    override fun decrypt(
        cryptogram: Cryptogram,
    ): ByteArray {
        val cipher: Cipher = createCipher()
        cipher.init(Cipher.DECRYPT_MODE, keySpec, IvParameterSpec(cryptogram.iv))
        return process(cryptogram.payload, cipher)
    }
}