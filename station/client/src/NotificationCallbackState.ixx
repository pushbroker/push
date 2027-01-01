export module push.client:NotificationCallbackState;
import :DBusCallGuard;
import :Subscription;

namespace push::client {
struct NotificationCallbackState {
    std::shared_ptr<Subscription> subscription;
    std::shared_ptr<DBusCallGuard> dbusCallGuard;
    Logger logger;

    NotificationCallbackState(
        std::shared_ptr<Subscription> subscription,
        std::shared_ptr<DBusCallGuard> dbusCallGuard,
        Logger logger
    );
};
}