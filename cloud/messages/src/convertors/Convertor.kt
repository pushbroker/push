package push.messages.convertors

interface Convertor<T, TSerializable> {
    fun from(value: TSerializable?): T =
        checkNotNull(optionalFrom(value))

    fun optionalFrom(value: TSerializable?): T?

    fun to(value: T?): TSerializable =
        checkNotNull(optionalTo(value))

    fun optionalTo(value: T?): TSerializable?
}