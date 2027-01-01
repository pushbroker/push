package push.gateway.data.schema

import org.jetbrains.exposed.v1.core.Column
import org.jetbrains.exposed.v1.core.dao.id.UuidTable
import push.Bounds

internal object SessionsTable : UuidTable("sessions") {
    val publicKey: Column<ByteArray> = binary("public_key", Bounds.PUBLIC_KEY_SIZE)
}