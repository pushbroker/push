export module push.messages:DataNotificationMessage;
import :NotificationMessage;

namespace push::messages {
export struct DataNotificationMessage : public NotificationMessage {
    DataNotificationMessage(
        Uuid id,
        Scope scope,
        std::string content
    ) :
        NotificationMessage(std::move(id), std::move(scope), std::move(content)) {
    }
};
}