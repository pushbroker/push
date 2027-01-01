export module push.client:handlers.SessionReplyMessageHandler;
import :Subscription;

import push.dbus;

namespace push {
using dbus::DBusClient;
using dbus::async::DBusReplyMessageHandler;
using dbus::messages::DBusErrorMessage;

namespace client::handlers {
class SessionReplyMessageHandler : public DBusReplyMessageHandler {
    std::shared_ptr<Subscription> _subscription;
    std::shared_ptr<DBusClient> _dbusClient;

  public:
    SessionReplyMessageHandler(
        std::shared_ptr<Subscription> subscription,
        std::shared_ptr<DBusClient> dbusClient
    );

    void onError(const DBusErrorMessage &message) override;

    void onTimeout() override;
};
}
}