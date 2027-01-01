package push.crypto

import kotlinx.io.RawSource
import kotlinx.io.Source
import kotlinx.io.asInputStream
import kotlinx.io.buffered
import kotlinx.io.files.Path
import kotlinx.io.files.SystemFileSystem
import org.bouncycastle.asn1.*
import org.bouncycastle.crypto.params.X25519PrivateKeyParameters
import push.crypto.x25519.X25519PrivateKey
import java.io.InputStream

class Io {
    companion {
        private const val X25519_ALGORITHM_ID = "1.3.101.110"
    }

    fun readPrivateKey(
        path: Path,
    ): X25519PrivateKey =
        X25519PrivateKey(
            SystemFileSystem.source(path).use { rawSource: RawSource ->
                rawSource.buffered().use { source: Source ->
                    source.asInputStream().use { stream: InputStream ->
                        readAsn1(stream) { sequence: ASN1Sequence ->
                            check(sequence.size() == 3)
                            check(
                                sequence.get<ASN1Integer>(0)
                                    .hasValue(0),
                            )
                            val algorithmSequence: ASN1Sequence = sequence.get(1)
                            check(algorithmSequence.size() == 1)
                            val algorithm: String =
                                algorithmSequence.get<ASN1ObjectIdentifier>(0).id
                            check(algorithm == X25519_ALGORITHM_ID)

                            readAsn1(
                                sequence.get<DEROctetString>(2).octetStream,
                            ) { keyOctetString: DEROctetString ->
                                check(keyOctetString.octetsLength == X25519PrivateKeyParameters.KEY_SIZE)
                                keyOctetString.octets
                            }
                        }
                    }
                }
            },
        )

    @Suppress("UNCHECKED_CAST")
    private fun <T : ASN1Primitive> readAsn1(
        stream: InputStream,
        block: (T) -> ByteArray,
    ): ByteArray =
        ASN1InputStream(stream).use { asn1Stream: ASN1InputStream ->
            block(
                asn1Stream.readObject() as T,
            )
        }

    @Suppress("UNCHECKED_CAST")
    private fun <R : ASN1Primitive> ASN1Sequence.get(
        index: Int,
    ): R =
        getObjectAt(index) as R
}