module push.client;

namespace push::client {
NotificationCallbackState::NotificationCallbackState(
    std::shared_ptr<Subscription> subscription,
    std::shared_ptr<DBusCallGuard> dbusCallGuard,
    Logger logger
) :
    subscription(std::move(subscription)),
    dbusCallGuard(std::move(dbusCallGuard)),
    logger(std::move(logger)) {
}
}