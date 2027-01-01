package push.gateway.data.types

import io.r2dbc.postgresql.codec.PostgresqlObjectId
import io.r2dbc.spi.Parameters
import io.r2dbc.spi.Row
import io.r2dbc.spi.Statement
import org.jetbrains.exposed.v1.core.IColumnType
import org.jetbrains.exposed.v1.core.vendors.DatabaseDialect
import org.jetbrains.exposed.v1.core.vendors.PostgreSQLDialect
import org.jetbrains.exposed.v1.r2dbc.mappers.PresentValueContainer
import org.jetbrains.exposed.v1.r2dbc.mappers.R2dbcTypeMapping
import org.jetbrains.exposed.v1.r2dbc.mappers.TypeMapper
import org.jetbrains.exposed.v1.r2dbc.mappers.ValueContainer
import java.net.InetAddress

internal class CustomTypeMapper : TypeMapper {
    override val dialects = listOf(PostgreSQLDialect::class)

    override val columnTypes = listOf(
        InetColumnType::class,
    )

    override fun <T> getValue(
        row: Row,
        type: Class<T>?,
        index: Int,
        dialect: DatabaseDialect,
        columnType: IColumnType<*>
    ): ValueContainer<T?> =
        when (columnType) {
            is InetColumnType -> {
                val targetType = type ?: InetAddress::class.java
                val value = row.get(index - 1, targetType)
                @Suppress("UNCHECKED_CAST")
                PresentValueContainer(value as T?)
            }

            else ->
                super.getValue(row, type, index, dialect, columnType)
        }

    override fun setValue(
        statement: Statement,
        dialect: DatabaseDialect,
        typeMapping: R2dbcTypeMapping,
        columnType: IColumnType<*>,
        value: Any?,
        index: Int
    ): Boolean =
        when (columnType) {
            is InetColumnType -> {
                statement.bind(
                    index - 1,
                    Parameters.`in`(
                        PostgresqlObjectId.INET, value ?: InetAddress::class.java,
                    ),
                )
                true
            }

            else ->
                super.setValue(statement, dialect, typeMapping, columnType, value, index)
        }
}