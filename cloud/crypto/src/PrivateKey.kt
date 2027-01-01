package push.crypto

import org.bouncycastle.crypto.params.X25519PrivateKeyParameters

abstract class PrivateKey(
    internal val inner: X25519PrivateKeyParameters,
)