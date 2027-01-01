export module push.client:handlers.GetStatusReplyMessageHandler;
import :handlers.SubscribeReplyMessageHandler;

import cppism.logging;
import push.contract;

namespace push {
using cppism::logging::Logger;

using contract::dbus::broker::BrokerService;

namespace client::handlers {
class GetStatusReplyMessageHandler : public SessionReplyMessageHandler {
    std::shared_ptr<Subscription> _subscription;
    BrokerService _brokerService;
    std::shared_ptr<DBusClient> _dbusClient;
    std::shared_ptr<SubscribeReplyMessageHandler> _subscribeReplyMessageHandler;
    Logger _logger;

  public:
    GetStatusReplyMessageHandler(
        std::shared_ptr<Subscription> subscription,
        BrokerService brokerService,
        std::shared_ptr<DBusClient> dbusClient,
        std::shared_ptr<SubscribeReplyMessageHandler> subscribeReplyMessageHandler,
        Logger logger
    );

    void onReturn(const DBusMethodReturnMessage &message) override;
};
}
}