package push.mq

import com.google.cloud.pubsub.v1.Subscriber
import com.google.pubsub.v1.ProjectSubscriptionName
import kotlinx.coroutines.flow.MutableSharedFlow
import kotlinx.coroutines.flow.SharedFlow
import push.messages.mq.MqMessage
import java.io.Closeable

class MqSubscriber(
    config: MqClientConfig,
    subscription: String,
) : MqClient(), Closeable {
    val messagesFlow: SharedFlow<MqMessage>
        field = MutableSharedFlow<MqMessage>()

    private val subscriber: Subscriber =
        Subscriber
            .newBuilder(
                ProjectSubscriptionName.of(config.project, subscription),
                MqMessageReceiver(messagesFlow::emit),
            )
            .setProviders(
                config,
                Subscriber.Builder::setChannelProvider,
                Subscriber.Builder::setCredentialsProvider,
            )
            .build()

    init {
        subscriber.startAsync().awaitRunning()
    }

    override fun close() {
        subscriber.stopAsync().awaitTerminated()
    }
}