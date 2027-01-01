package push.gateway.data.schema

import org.jetbrains.exposed.v1.core.Column
import org.jetbrains.exposed.v1.core.dao.id.UuidTable
import push.Bounds

internal object ClustersTable : UuidTable("clusters") {
    val mqSubscription: Column<String> = varchar("mq_subscription", Bounds.MQ_SUBSCRIPTION_LENGTH)
    val publicKey: Column<ByteArray> = binary("public_key", Bounds.PUBLIC_KEY_SIZE)
    val apiToken: Column<ByteArray> = binary("api_token", Bounds.API_TOKEN_SIZE)
}