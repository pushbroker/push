package push.messages.serialization

import kotlinx.serialization.KSerializer
import kotlinx.serialization.descriptors.SerialDescriptor
import kotlinx.serialization.encoding.Decoder
import kotlinx.serialization.encoding.Encoder

interface MappingSerializer<TEntity, TSerializable> : KSerializer<TEntity> {
    val serializer: KSerializer<TSerializable>

    override val descriptor: SerialDescriptor
        get() = serializer.descriptor

    fun fromSerializable(value: TSerializable): TEntity

    fun toSerializable(value: TEntity): TSerializable

    override fun serialize(
        encoder: Encoder,
        value: TEntity,
    ) =
        serializer.serialize(encoder, toSerializable(value))

    override fun deserialize(decoder: Decoder): TEntity =
        fromSerializable(serializer.deserialize(decoder))
}