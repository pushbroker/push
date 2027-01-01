package push.crypto.x25519

import org.bouncycastle.crypto.params.X25519PublicKeyParameters
import push.crypto.PublicKey

class X25519PublicKey internal constructor(
    inner: X25519PublicKeyParameters,
) : PublicKey(inner) {
    constructor(
        content: ByteArray,
    ) : this(
        X25519PublicKeyParameters(content),
    )

    fun getContent(): ByteArray =
        inner.encoded
}