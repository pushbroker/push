package push.crypto.x25519

import org.bouncycastle.crypto.AsymmetricCipherKeyPair
import org.bouncycastle.crypto.KeyGenerationParameters
import org.bouncycastle.crypto.generators.X25519KeyPairGenerator
import org.bouncycastle.crypto.params.X25519PrivateKeyParameters
import org.bouncycastle.crypto.params.X25519PublicKeyParameters
import java.security.SecureRandom

class X25519KeyPair internal constructor(
    private val inner: AsymmetricCipherKeyPair,
) {
    companion {
        private val keyGenerationParameters =
            KeyGenerationParameters(
                SecureRandom(),
                0,
            )

        fun generate(): X25519KeyPair =
            X25519KeyPair(
                X25519KeyPairGenerator()
                    .apply { init(keyGenerationParameters) }
                    .generateKeyPair(),
            )
    }

    val privateKey: X25519PrivateKey
        get() =
            X25519PrivateKey(
                inner.private as X25519PrivateKeyParameters,
            )

    val publicKey: X25519PublicKey
        get() =
            X25519PublicKey(
                inner.public as X25519PublicKeyParameters,
            )
}