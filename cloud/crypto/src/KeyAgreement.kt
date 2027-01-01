package push.crypto

import org.bouncycastle.crypto.agreement.XDHBasicAgreement

class KeyAgreement(
    private val hostKey: PrivateKey,
) {
    fun calculate(
        peerKey: PublicKey,
    ): ByteArray {
        val secret: ByteArray =
            XDHBasicAgreement()
                .apply { init(hostKey.inner) }
                .calculateAgreement(peerKey.inner)
                .toByteArray()
        return if (secret.size % 8 == 1 && secret[0] == 0u.toByte())
            secret.copyOfRange(fromIndex = 1, toIndex = secret.size)
        else secret
    }
}