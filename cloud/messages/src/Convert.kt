package push.messages

import push.messages.convertors.*
import push.messages.serialization.CryptogramSerializer
import push.messages.serialization.NotificationMessageSerializer
import push.types.*
import kotlin.uuid.Uuid

object Convert {
    val byteArray: Convertor<ByteArray, ByteArray> =
        DirectConvertor()

    val int: Convertor<Int, Int> =
        DirectConvertor()

    val string: Convertor<String, String> =
        DirectConvertor()

    val uuid: Convertor<Uuid, push.messages.schema.Uuid> =
        UuidConvertor()

    val publicKey: Convertor<PublicKey, push.messages.schema.PublicKey> =
        PublicKeyConvertor(byteArray)

    val apiToken: Convertor<ApiToken, ByteArray> =
        ValueConvertor(ApiToken::value, ::ApiToken, byteArray)

    val applicationName: Convertor<ApplicationName, String> =
        ValueConvertor(ApplicationName::value, ::ApplicationName, string)

    val instanceName: Convertor<InstanceName, String> =
        ValueConvertor(InstanceName::value, ::InstanceName, string)

    val notificationId: Convertor<NotificationId, push.messages.schema.Uuid> =
        ValueConvertor(NotificationId::value, ::NotificationId, uuid)

    val projectName: Convertor<ProjectName, String> =
        ValueConvertor(ProjectName::value, ::ProjectName, string)

    val sessionId: Convertor<SessionId, push.messages.schema.Uuid> =
        ValueConvertor(SessionId::value, ::SessionId, uuid)

    val sessionLinkId: Convertor<SessionLinkId, push.messages.schema.Uuid> =
        ValueConvertor(SessionLinkId::value, ::SessionLinkId, uuid)

    val track: Convertor<Track, push.messages.schema.Uuid> =
        ValueConvertor(Track::value, ::Track, uuid)

    val cryptogram: Convertor<Cryptogram, push.messages.schema.Cryptogram> =
        SerializableConvertor(CryptogramSerializer())

    val notificationMessage: Convertor<NotificationMessage, push.messages.schema.NotificationMessage> =
        SerializableConvertor(NotificationMessageSerializer())

    fun <T> from(value: T?): T =
        DirectConvertor<T>().from(value)

    fun <T, R> from(value: T?, block: T.() -> R): R =
        block(from(value))

    fun <T, R> from(value: List<T>?, block: (T) -> R): List<R> =
        from(value).map(block)
}