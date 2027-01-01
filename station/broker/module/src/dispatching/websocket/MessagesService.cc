export module push.broker:dispatching.websocket.MessagesService;
import :dispatching.websocket.handlers.DataNotificationMessageHandler;
import :dispatching.websocket.handlers.SessionServerMessageHandler;
import :dispatching.websocket.handlers.SessionServerNotificationMessageHandler;
import :dispatching.websocket.handlers.ToastNotificationMessageHandler;
import :system.PollUnit;
import :system.TickUnit;
import :upstream.PeerClient;

namespace push {
using cppism::stc::Stc;

namespace broker {
using system::PollUnit;
using system::TickUnit;
using upstream::PeerClient;

namespace dispatching::websocket {
export class MessagesService {
    std::shared_ptr<PeerClient> _peerClient;
    Logger _logger;
    std::unique_ptr<handlers::Handler<SessionServerMessage>> _messageHandler;

  public:
    MessagesService(
        std::shared_ptr<PeerClient> peerClient,
        const std::shared_ptr<DBusIo> &dbusIo,
        std::shared_ptr<Storage> storage,
        std::shared_ptr<AppConfig> appConfig,
        Logger logger
    ) :
        _peerClient(std::move(peerClient)),
        _logger(std::move(logger)),
        _messageHandler(
            std::make_unique<handlers::SessionServerMessageHandler>(
                std::make_unique<handlers::SessionServerNotificationMessageHandler>(
                    std::make_unique<handlers::DataNotificationMessageHandler>(
                        dbusIo, storage->getSubscriptionsStorage()
                    ),
                    std::make_unique<handlers::ToastNotificationMessageHandler>(dbusIo, storage, _logger), storage,
                    appConfig
                )
            )
        ) {
    }

    [[nodiscard]]
    Task<> dispatch() const {
        const std::shared_ptr<PollUnit> pollUnit(co_await Stc::unit<PollUnit>());
        const std::shared_ptr<TickUnit> tickUnit = co_await Stc::unit<TickUnit>();
        while (true) {
            if (const std::optional<int> socketDescriptor(_peerClient->getSocketDescriptor());
                socketDescriptor.has_value()) {
                const int _(co_await pollUnit->await(socketDescriptor.value()));
                if (_peerClient->isConnected()) {
                    std::shared_ptr<SessionServerMessage> message(nullptr);
                    while ((message = _peerClient->receive(_logger)) != nullptr) {
                        if (!co_await _messageHandler->handleAsync(message, _logger))
                            _logger.error("Message not supported");
                    }
                }
            } else if (!co_await tickUnit->await()) {
                break;
            }
        }
    }
};
}
}
}