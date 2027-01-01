export module push.client:notifications.DataNotification;
import :notifications.Notification;

namespace push::client::notifications {
export struct DataNotification : public Notification {
    DataNotification(
        std::string id,
        std::string content
    );
};
}