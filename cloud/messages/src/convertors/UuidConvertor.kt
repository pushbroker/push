package push.messages.convertors

import kotlin.uuid.Uuid

internal class UuidConvertor : Convertor<Uuid, push.messages.schema.Uuid> {
    override fun optionalFrom(value: push.messages.schema.Uuid?): Uuid? =
        if (value === null || value.mostSignificantBits === null || value.leastSignificantBits === null)
            null
        else
            Uuid.fromULongs(
                mostSignificantBits = value.mostSignificantBits,
                leastSignificantBits = value.leastSignificantBits,
            )

    override fun optionalTo(value: Uuid?): push.messages.schema.Uuid? =
        value?.toULongs { mostSignificantBits, leastSignificantBits ->
            push.messages.schema.Uuid(mostSignificantBits, leastSignificantBits)
        }
}