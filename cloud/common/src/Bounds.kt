package push

object Bounds {
    const val API_TOKEN_SIZE = 21
    const val MQ_SUBSCRIPTION_LENGTH = 3
    const val PUBLIC_KEY_SIZE = 32
    const val VERSION_STRING_MAX_LENGTH = 10

    val PROJECT_NAME_LENGTH = 1..32
    val APPLICATION_NAME_LENGTH = 1..32
    val INSTANCE_NAME_LENGTH = 1..32

    object Notification {
        val CONTENT_LENGTH = 1..64

        object Toast {
            val TITLE_LENGTH = 1..64
            val BODY_MAX_LENGTH = 512
        }
    }
}