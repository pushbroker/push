module push.client;

namespace push::client::notifications {
DataNotification::DataNotification(
    std::string id,
    std::string content
) :
    Notification(std::move(id), std::move(content)) {
}
}