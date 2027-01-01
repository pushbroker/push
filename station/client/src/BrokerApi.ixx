export module push.client:BrokerApi;
import :Subscription;
import :handlers.GetStatusReplyMessageHandler;
import :handlers.SubscribeReplyMessageHandler;

namespace push {
using dbus::DBusIo;

namespace client {
class BrokerApi {
    BrokerService _brokerService;

  public:
    explicit BrokerApi(BrokerService brokerService);

    void sendGetStatusMethodCall(
        const DBusIo &dbusIo,
        std::shared_ptr<handlers::GetStatusReplyMessageHandler> replyMessageHandler
    ) const;

    void sendSubscribeMethodCall(
        const DBusIo &dbusIo,
        const Subscription &subscription,
        std::shared_ptr<handlers::SubscribeReplyMessageHandler> replyMessageHandler
    ) const;
};
}
}