package push.messages.convertors

import push.types.PublicKey

internal class PublicKeyConvertor(
    private val valueConvertor: Convertor<ByteArray, ByteArray>
) : Convertor<PublicKey, push.messages.schema.PublicKey> {
    override fun optionalFrom(value: push.messages.schema.PublicKey?): PublicKey? =
        value?.content
            ?.let(valueConvertor::from)
            ?.let(::PublicKey)

    override fun optionalTo(value: PublicKey?): push.messages.schema.PublicKey? =
        value?.value
            ?.let(valueConvertor::to)
            ?.let { push.messages.schema.PublicKey(it) }
}