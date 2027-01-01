export module push.client:notifications.NotificationVariant;
import :notifications.DataNotification;
import :notifications.NotificationAction;
import :notifications.ToastNotification;

namespace push::client::notifications {
export using NotificationVariant = std::variant<DataNotification, NotificationAction, ToastNotification>;
}