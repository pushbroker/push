export module push.client:notifications.ToastNotification;
import :notifications.Notification;

namespace push::client::notifications {
export struct ToastNotification : public Notification {
    ToastNotification(
        std::string id,
        std::string content
    );
};
}