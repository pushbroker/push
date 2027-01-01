package push.gateway.data.types

import org.jetbrains.exposed.v1.core.Column
import org.jetbrains.exposed.v1.core.ColumnType
import org.jetbrains.exposed.v1.core.Table
import java.net.InetAddress

internal class InetColumnType : ColumnType<InetAddress>() {
    override fun sqlType(): String =
        "INET"

    override fun nonNullValueToString(value: InetAddress): String =
        "'${value.hostAddress}'"

    override fun valueFromDB(value: Any): InetAddress =
        when (value) {
            is InetAddress -> value
            else -> error("Unexpected DB value type for INET: ${value::class.simpleName}")
        }
}

internal fun Table.inet(name: String): Column<InetAddress> =
    registerColumn(name, InetColumnType())