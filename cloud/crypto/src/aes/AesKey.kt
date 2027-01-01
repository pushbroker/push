package push.crypto.aes

import push.crypto.SymmetricKey

abstract class AesKey(
    content: ByteArray,
    expectedKeyLength: Int,
) : SymmetricKey(content, expectedKeyLength)