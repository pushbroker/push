module;
#include "session.pb.h"
module push.messages;

namespace push::messages::session {
static NotificationMessage::Scope
decodeNotificationMessageScope(const messages::schema::NotificationMessage::Scope &entity) {
    const std::string project(entity.project());
    const std::string application(entity.application());
    const std::optional<std::string> instance(
        entity.instance().empty() ? std::nullopt : std::optional<std::string>(entity.instance())
    );
    return NotificationMessage::Scope(project, application, instance);
}

static std::shared_ptr<NotificationMessage>
decodeNotificationMessage(const messages::schema::NotificationMessage &entity) {
    const Uuid id(UuidEncoder::decode(entity.id()));
    const NotificationMessage::Scope scope(decodeNotificationMessageScope(entity.scope()));
    switch (entity.notification_case()) {
        case messages::schema::NotificationMessage::NotificationCase::kData:
            return std::make_shared<DataNotificationMessage>(id, scope, std::string(entity.data().content()));
        case messages::schema::NotificationMessage::NotificationCase::kToast:
            return std::make_shared<ToastNotificationMessage>(
                id,
                scope,
                std::string(entity.toast().content()),
                std::string(entity.toast().title()),
                std::string(entity.toast().body())
            );
        case messages::schema::NotificationMessage::NotificationCase::NOTIFICATION_NOT_SET:
            throw InvalidDataException::caseNotSet<messages::schema::NotificationMessage::NotificationCase>();
    }
    throw InvalidDataException::unexpectedCase<messages::schema::NotificationMessage::NotificationCase>(
        entity.notification_case()
    );
}

std::shared_ptr<SessionServerMessage> SessionServerMessageEncoder::decode(const Buffer &buffer) {
    const schema::SessionServerMessage message(deserialize<schema::SessionServerMessage>(buffer));

    switch (message.message_case()) {
        case schema::SessionServerMessage::kNotification:
            return std::make_shared<SessionServerNotificationMessage>(
                decodeNotificationMessage(message.notification())
            );
        case schema::SessionServerMessage::MESSAGE_NOT_SET:
            throw InvalidDataException::caseNotSet<schema::SessionServerMessage::MessageCase>();
    }
    throw InvalidDataException::unexpectedCase<schema::SessionServerMessage::MessageCase>(message.message_case());
}
}