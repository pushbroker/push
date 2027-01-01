export module push.client:handlers.GetNameOwnerReplyMessageHandler;
import :DBusCallGuard;

import push.dbus;

namespace push {
using dbus::async::DBusReplyMessageHandler;
using dbus::messages::DBusErrorMessage;
using dbus::messages::DBusMethodReturnMessage;

namespace client::handlers {
class GetNameOwnerReplyMessageHandler : public DBusReplyMessageHandler {
    std::shared_ptr<DBusCallGuard> _dbusCallGuard;
    Logger _logger;

  public:
    GetNameOwnerReplyMessageHandler(
        std::shared_ptr<DBusCallGuard> dbusCallGuard,
        Logger logger
    );

    void onReturn(const DBusMethodReturnMessage &message) override;

    void onError(const DBusErrorMessage &message) override;

    void onTimeout() override;
};
}
}