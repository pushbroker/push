package push.gateway.data

import kotlinx.coroutines.flow.map
import kotlinx.coroutines.flow.singleOrNull
import org.jetbrains.exposed.v1.core.dao.id.EntityID
import org.jetbrains.exposed.v1.core.eq
import org.jetbrains.exposed.v1.r2dbc.insertAndGetId
import org.jetbrains.exposed.v1.r2dbc.select
import push.gateway.data.schema.SessionsLinksTable
import push.types.ApiToken
import push.types.ClusterId
import push.types.SessionId
import push.types.SessionLinkId
import kotlin.uuid.Uuid

class SessionsLinksRepository {
    suspend fun insert(
        sessionId: SessionId,
        clusterId: ClusterId,
        apiToken: ApiToken,
        version: String,
    ): SessionLinkId =
        SessionsLinksTable.insertAndGetId {
            it[SessionsLinksTable.sessionId] = sessionId.value
            it[SessionsLinksTable.clusterId] = clusterId.value
            it[SessionsLinksTable.apiToken] = apiToken.value
            it[SessionsLinksTable.version] = version
        }
            .let { id: EntityID<Uuid> ->
                SessionLinkId(id.value)
            }

    suspend fun findSessionIdByApiToken(
        apiToken: ApiToken,
    ): SessionId? =
        SessionsLinksTable.select(
            SessionsLinksTable.sessionId,
        )
            .where(SessionsLinksTable.apiToken eq apiToken.value)
            .map {
                SessionId(it[SessionsLinksTable.sessionId])
            }
            .singleOrNull()
}