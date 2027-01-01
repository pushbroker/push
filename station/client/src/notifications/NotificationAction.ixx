export module push.client:notifications.NotificationAction;
import :notifications.Notification;

namespace push::client::notifications {
export struct NotificationAction : public Notification {
    std::string action;
    std::optional<std::string> activationToken;

    NotificationAction(
        std::string id,
        std::string content,
        std::string action,
        std::optional<std::string> activationToken
    );
};
}