export module push.broker:dispatching.websocket.handlers.ToastNotificationMessageHandler;
import :dispatching.websocket.handlers.NotificationMessageHandler;
import :storage.Storage;

namespace push {
using contract::dbus::notifications::NotificationsService;
using dbus::messages::DBusMethodReturnMessage;
using dbus::messages::arguments::DBusArrayArgument;
using dbus::messages::arguments::DBusDictionaryArgument;
using dbus::messages::arguments::DBusInt32Argument;
using dbus::messages::arguments::DBusStringArgument;
using dbus::messages::arguments::DBusUInt32Argument;
using dbus::messages::arguments::DBusVariantArgument;
using messages::ToastNotificationMessage;

namespace broker {
using settings::units::UnitConfig;
using storage::Storage;

namespace dispatching::websocket::handlers {
class ToastNotificationMessageHandler : public NotificationMessageHandler<ToastNotificationMessage> {
    std::shared_ptr<DBusIo> _dbusIo;
    std::shared_ptr<Storage> _storage;
    Logger _logger;

  public:
    ToastNotificationMessageHandler(
        std::shared_ptr<DBusIo> dbusIo,
        std::shared_ptr<Storage> storage,
        Logger logger
    ) :
        NotificationMessageHandler(dbusIo, storage->getSubscriptionsStorage()),
        _dbusIo(std::move(dbusIo)),
        _storage(std::move(storage)),
        _logger(std::move(logger)) {
    }

    [[nodiscard]]
    Task<bool> handleAsync(
        const std::shared_ptr<ToastNotificationMessage> message,
        const Logger logger
    ) override {
        const std::uint32_t desktopNotificationId(co_await sendDesktopNotificationAsync(message, logger));
        _storage->getToastNotificationsStorage()->add(desktopNotificationId, message);
        sendSubscriptionsNotification(
            message->scope,
            {
                DBusStringArgument(std::format("{}", message->id)),
                DBusStringArgument(message->content),
            }
        );
        co_return true;
    }

  protected:
    [[nodiscard]]
    DBusMethodCall getClientMethodCall(const ClientService &clientService) const override {
        return clientService.getNotificationsObject().getToastMethodCall();
    }

  private:
    [[nodiscard]]
    Task<std::uint32_t> sendDesktopNotificationAsync(
        const std::shared_ptr<ToastNotificationMessage> message,
        const Logger logger
    ) const {
        const UnitConfig unitConfig(
            _storage->getUnitsStorage()->getUnit(message->scope.project, message->scope.application)
        );
        if (!unitConfig.application.has_value())
            co_return 0;
        const UnitConfig::Application &application(unitConfig.application.value());

        const NotificationsService notificationsService;
        const DBusMethodCallMessage methodCall(
            notificationsService,
            notificationsService.getNotifyMethodCall(),
            {
                DBusStringArgument(application.name),
                DBusUInt32Argument(0U),
                DBusStringArgument(""),
                DBusStringArgument(message->title),
                DBusStringArgument(message->body),
                std::make_shared<DBusArrayArgument>(std::initializer_list<DBusStringArgument>{
                    DBusStringArgument("default"),
                    DBusStringArgument("default"),
                }),
                std::make_shared<DBusDictionaryArgument>(
                    std::initializer_list<std::pair<DBusStringArgument, std::shared_ptr<DBusVariantArgument>>>{}
                ),
                DBusInt32Argument(-1),
            }
        );
        const DBusMethodReturnMessage dbusMethodReturnMessage(co_await _dbusIo->sendAsync(methodCall));
        std::shared_ptr<DBusUInt32Argument> idArgument(nullptr);
        dbusMethodReturnMessage.getArguments(_logger, idArgument);
        logger.info("Toast notification sent (id: {})", idArgument->value);
        co_return idArgument->value;
    }
};
}
}
}