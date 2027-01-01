package push.mq

import com.google.cloud.pubsub.v1.AckReplyConsumer
import com.google.cloud.pubsub.v1.MessageReceiver
import com.google.pubsub.v1.PubsubMessage
import kotlinx.coroutines.Dispatchers
import kotlinx.coroutines.runBlocking
import kotlinx.serialization.decodeFromByteArray
import kotlinx.serialization.protobuf.ProtoBuf
import push.messages.mq.MqMessage

internal class MqMessageReceiver(
    private val onMessage: suspend (message: MqMessage) -> Unit,
) : MessageReceiver {
    override fun receiveMessage(
        message: PubsubMessage,
        consumer: AckReplyConsumer,
    ) {
        try {
            val mqMessage: MqMessage =
                ProtoBuf.decodeFromByteArray(
                    message.data.toByteArray(),
                )
            runBlocking(Dispatchers.IO) {
                onMessage(mqMessage)
            }
            consumer.ack()
        } catch (cause: Throwable) {
            consumer.nack()
            throw cause
        }
    }
}