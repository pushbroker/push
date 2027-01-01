package push.gateway.data

import kotlinx.coroutines.flow.map
import kotlinx.coroutines.flow.singleOrNull
import org.jetbrains.exposed.v1.core.eq
import org.jetbrains.exposed.v1.r2dbc.insertAndGetId
import org.jetbrains.exposed.v1.r2dbc.select
import push.gateway.data.schema.SessionsTable
import push.types.PublicKey
import push.types.SessionId

class SessionsRepository {
    suspend fun insert(
        publicKey: PublicKey,
    ): SessionId =
        SessionId(
            SessionsTable.insertAndGetId {
                it[SessionsTable.publicKey] = publicKey.value
            }.value,
        )

    suspend fun findPublicKeyById(
        id: SessionId,
    ): PublicKey? =
        SessionsTable.select(
            SessionsTable.publicKey,
        )
            .where(SessionsTable.id eq id.value)
            .map {
                PublicKey(it[SessionsTable.publicKey])
            }
            .singleOrNull()
}