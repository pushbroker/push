package push.messages.convertors

internal class DirectConvertor<T> : Convertor<T, T> {
    override fun optionalFrom(value: T?): T? =
        value

    override fun optionalTo(value: T?): T? =
        value
}