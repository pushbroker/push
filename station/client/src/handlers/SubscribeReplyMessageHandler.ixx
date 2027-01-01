export module push.client:handlers.SubscribeReplyMessageHandler;
import :handlers.SessionReplyMessageHandler;

import cppism.logging;

namespace push {
using cppism::logging::Logger;

using dbus::messages::DBusMethodReturnMessage;

namespace client::handlers {
class SubscribeReplyMessageHandler : public SessionReplyMessageHandler {
    std::shared_ptr<Subscription> _subscription;
    Logger _logger;

  public:
    SubscribeReplyMessageHandler(
        std::shared_ptr<Subscription> subscription,
        std::shared_ptr<DBusClient> dbusClient,
        Logger logger
    );

    void onReturn(const DBusMethodReturnMessage &message) override;
};
}
}