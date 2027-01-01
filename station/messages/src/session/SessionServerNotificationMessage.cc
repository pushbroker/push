export module push.messages:session.SessionServerNotificationMessage;
import :NotificationMessage;
import :session.SessionServerMessage;

namespace push::messages::session {
export struct SessionServerNotificationMessage : public SessionServerMessage {
    std::shared_ptr<NotificationMessage> notification;

    explicit SessionServerNotificationMessage(std::shared_ptr<NotificationMessage> notification) :
        SessionServerMessage(),
        notification(std::move(notification)) {
    }
};
}