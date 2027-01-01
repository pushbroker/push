package push.crypto.x25519

import org.bouncycastle.crypto.params.X25519PrivateKeyParameters
import push.crypto.PrivateKey

class X25519PrivateKey internal constructor(
    inner: X25519PrivateKeyParameters,
) : PrivateKey(inner) {
    constructor(
        content: ByteArray,
    ) : this(
        X25519PrivateKeyParameters(content),
    )
}