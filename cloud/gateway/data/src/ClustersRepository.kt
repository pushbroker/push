package push.gateway.data

import kotlinx.coroutines.flow.Flow
import kotlinx.coroutines.flow.map
import kotlinx.coroutines.flow.singleOrNull
import org.jetbrains.exposed.v1.core.JoinType
import org.jetbrains.exposed.v1.core.eq
import org.jetbrains.exposed.v1.r2dbc.select
import push.gateway.data.schema.ClustersTable
import push.gateway.data.schema.SessionsLinksTable
import push.types.ApiToken
import push.types.ClusterId
import push.types.PublicKey
import push.types.SessionId

class ClustersRepository {
    class GetRow(
        val id: ClusterId,
        val publicKey: PublicKey,
    )

    fun get(): Flow<GetRow> =
        ClustersTable.select(
            ClustersTable.id,
            ClustersTable.publicKey,
        )
            .map {
                GetRow(
                    id = ClusterId(it[ClustersTable.id].value),
                    publicKey = PublicKey(it[ClustersTable.publicKey]),
                )
            }

    suspend fun findIdByApiToken(
        apiToken: ApiToken,
    ): ClusterId? =
        ClustersTable.select(
            ClustersTable.id,
        )
            .where(ClustersTable.apiToken eq apiToken.value)
            .map {
                ClusterId(it[ClustersTable.id].value)
            }
            .singleOrNull()

    fun getMqSubscriptionsBySessionId(
        sessionId: SessionId,
    ): Flow<String> =
        SessionsLinksTable.join(
            ClustersTable,
            JoinType.INNER,
            SessionsLinksTable.clusterId,
            ClustersTable.id,
        )
            .select(ClustersTable.mqSubscription)
            .where(SessionsLinksTable.sessionId eq sessionId.value)
            .withDistinct()
            .map {
                it[ClustersTable.mqSubscription]
            }
}