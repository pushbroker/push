package push.messages.convertors

internal class ValueConvertor<T, TValue, TSerializable>(
    private val getValue: (T) -> TValue,
    private val setValue: (TValue) -> T,
    private val convertor: Convertor<TValue, TSerializable>,
) : Convertor<T, TSerializable> {
    override fun optionalFrom(value: TSerializable?): T? =
        value?.let(convertor::optionalFrom)
            ?.let(setValue)

    override fun optionalTo(value: T?): TSerializable? =
        convertor.optionalTo(
            value?.let(getValue),
        )
}