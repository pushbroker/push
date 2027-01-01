module push.client;

namespace push::client::notifications {
ToastNotification::ToastNotification(
    std::string id,
    std::string content
) :
    Notification(std::move(id), std::move(content)) {
}
}