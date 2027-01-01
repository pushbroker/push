package push.crypto.aes

import push.messages.Cryptogram

interface Aes {
    fun encrypt(
        input: ByteArray,
    ): Cryptogram

    fun decrypt(
        cryptogram: Cryptogram,
    ): ByteArray
}