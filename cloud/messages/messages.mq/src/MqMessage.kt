package push.messages.mq

import kotlinx.serialization.Serializable
import push.messages.mq.serialization.MqMessageSerializer

@Serializable(MqMessageSerializer::class)
sealed interface MqMessage