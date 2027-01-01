package push.messages.convertors

import push.messages.serialization.MappingSerializer

internal class SerializableConvertor<T, TSerializable>(
    private val serializer: MappingSerializer<T, TSerializable>,
) : Convertor<T, TSerializable> {
    override fun optionalFrom(value: TSerializable?): T? =
        value?.let(serializer::fromSerializable)

    override fun optionalTo(value: T?): TSerializable? =
        value?.let(serializer::toSerializable)
}