package push.crypto.aes

import push.crypto.Constants

class Aes256Key(
    content: ByteArray,
) : AesKey(content, KEY_SIZE) {
    companion {
        const val KEY_SIZE = Constants.AES256_KEY_SIZE
    }
}