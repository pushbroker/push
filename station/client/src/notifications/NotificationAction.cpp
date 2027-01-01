module push.client;

namespace push::client::notifications {
NotificationAction::NotificationAction(
    std::string id,
    std::string content,
    std::string action,
    std::optional<std::string> activationToken
) :
    Notification(std::move(id), std::move(content)),
    action(std::move(action)),
    activationToken(std::move(activationToken)) {
}
}