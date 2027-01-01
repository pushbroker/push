package push.messages.serialization

import kotlinx.serialization.KSerializer
import push.messages.Convert
import push.messages.Cryptogram

class CryptogramSerializer : MappingSerializer<Cryptogram, push.messages.schema.Cryptogram> {
    override val serializer: KSerializer<push.messages.schema.Cryptogram>
        get() = push.messages.schema.Cryptogram.serializer()

    override fun fromSerializable(
        value: push.messages.schema.Cryptogram,
    ): Cryptogram =
        Cryptogram(
            payload = Convert.byteArray.from(value.payload),
            iv = Convert.byteArray.from(value.iv),
        )

    override fun toSerializable(
        value: Cryptogram,
    ): push.messages.schema.Cryptogram =
        push.messages.schema.Cryptogram(
            payload = Convert.byteArray.to(value.payload),
            iv = Convert.byteArray.to(value.iv),
        )
}