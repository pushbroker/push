export module push.client:SubscriptionCallbackState;
import :DBusCallGuard;
import :Subscription;
import :handlers.GetStatusReplyMessageHandler;
import :handlers.SubscribeReplyMessageHandler;

import push.contract;

namespace push {
using contract::dbus::broker::BrokerService;

namespace client {
struct SubscriptionCallbackState {
    std::shared_ptr<Subscription> subscription;
    BrokerService brokerService;
    std::shared_ptr<DBusCallGuard> dbusCallGuard;
    std::shared_ptr<handlers::SubscribeReplyMessageHandler> subscribeReplyMessageHandler;
    std::shared_ptr<handlers::GetStatusReplyMessageHandler> getStatusReplyMessageHandler;
    Logger logger;

    SubscriptionCallbackState(
        std::shared_ptr<Subscription> subscription,
        BrokerService brokerService,
        std::shared_ptr<DBusCallGuard> dbusCallGuard,
        std::shared_ptr<handlers::SubscribeReplyMessageHandler> subscribeReplyMessageHandler,
        std::shared_ptr<handlers::GetStatusReplyMessageHandler> getStatusReplyMessageHandler,
        Logger logger
    );
};
}
}