package push.crypto

import org.bouncycastle.crypto.params.X25519PublicKeyParameters

abstract class PublicKey(
    internal val inner: X25519PublicKeyParameters,
)