export module push.messages:ToastNotificationMessage;
import :NotificationMessage;

namespace push::messages {
export struct ToastNotificationMessage : public NotificationMessage {
    std::string title;
    std::string body;

    ToastNotificationMessage(
        Uuid id,
        Scope scope,
        std::string content,
        std::string title,
        std::string body
    ) :
        NotificationMessage(std::move(id), std::move(scope), std::move(content)),
        title(std::move(title)),
        body(std::move(body)) {
    }
};
}