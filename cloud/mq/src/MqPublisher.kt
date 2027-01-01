package push.mq

import com.google.cloud.pubsub.v1.Publisher
import com.google.protobuf.ByteString
import com.google.pubsub.v1.PubsubMessage
import com.google.pubsub.v1.TopicName
import kotlinx.serialization.encodeToByteArray
import kotlinx.serialization.protobuf.ProtoBuf
import push.messages.mq.MqMessage
import java.io.Closeable
import java.util.concurrent.TimeUnit

class MqPublisher(
    private val config: MqClientConfig,
    topic: String,
) : MqClient(), Closeable {
    companion {
        private const val SUBSCRIPTION_KEY = "sub"
    }

    private val publisher: Publisher =
        Publisher
            .newBuilder(
                TopicName.of(
                    config.project,
                    topic,
                ),
            )
            .setProviders(
                config,
                Publisher.Builder::setChannelProvider,
                Publisher.Builder::setCredentialsProvider,
            )
            .build()

    suspend fun publish(
        message: MqMessage,
        subscription: String?,
    ) {
        val messageBuilder: PubsubMessage.Builder =
            PubsubMessage.newBuilder()
                .setData(
                    ByteString.copyFrom(
                        ProtoBuf.encodeToByteArray(message),
                    ),
                )
        if (subscription != null)
            messageBuilder.putAttributes(SUBSCRIPTION_KEY, subscription)
        publisher.publish(
            messageBuilder.build(),
        )
            .await()
    }

    override fun close() {
        publisher.shutdown()
        require(
            publisher.awaitTermination(
                config.shutdownDuration.inWholeSeconds,
                TimeUnit.SECONDS,
            ),
        )
    }
}
