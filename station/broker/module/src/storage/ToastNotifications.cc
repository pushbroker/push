export module push.broker:storage.ToastNotificationsStorage;
import :system.Command;
import :storage.SubscriptionsStorage;
import :storage.UnitsStorage;

import push.contract;
import push.dbus;
import push.messages;

namespace push {
using contract::dbus::client::ClientService;
using dbus::DBusIo;
using dbus::messages::DBusMethodCallMessage;
using dbus::messages::arguments::DBusStringArgument;
using messages::NotificationMessage;
using messages::ToastNotificationMessage;

namespace broker {
using system::Command;

namespace storage {
class ToastNotificationsStorage {
    struct Item {
        std::shared_ptr<ToastNotificationMessage> message;
        std::optional<std::string> activationToken;

        explicit Item(std::shared_ptr<ToastNotificationMessage> message) :
            message(std::move(message)),
            activationToken() {
        }
    };

    std::shared_ptr<UnitsStorage> _unitsStorage;
    std::shared_ptr<SubscriptionsStorage> _subscriptionsStorage;
    std::map<std::uint32_t, Item> _notifications;

  public:
    ToastNotificationsStorage(
        std::shared_ptr<UnitsStorage> unitsStorage,
        std::shared_ptr<SubscriptionsStorage> subscriptionsStorage
    ) :
        _unitsStorage(std::move(unitsStorage)),
        _subscriptionsStorage(std::move(subscriptionsStorage)),
        _notifications() {
    }

    void
    add(const std::uint32_t id,
        std::shared_ptr<ToastNotificationMessage> message) {
        _notifications.emplace(id, Item(std::move(message)));
    }

    [[nodiscard]]
    bool remove(const std::uint32_t id) {
        return _notifications.erase(id) > 0;
    }

    bool setActivationToken(
        const std::uint32_t id,
        const std::string &activationToken
    ) {
        const auto iterator(_notifications.find(id));
        if (iterator == _notifications.end())
            return false;
        iterator->second.activationToken = activationToken;
        return true;
    }

    void runAction(
        const std::uint32_t id,
        const std::string &actionName,
        const DBusIo &dbusIo,
        const Logger &logger
    ) {
        const auto iterator(_notifications.find(id));
        if (iterator == _notifications.end()) {
            logger.error("Notification does not found");
            return;
        }
        const Item item(iterator->second);
        const NotificationMessage::Scope &scope(item.message->scope);
        const UnitConfig unitConfig(_unitsStorage->getUnit(scope.project, scope.application));
        if (!unitConfig.application.has_value()) {
            logger.error("Unit's application configuration missed");
            return;
        }
        const UnitConfig::Application application(unitConfig.application.value());

        if (scope.instance.has_value()) {
            sendActionNotification(actionName, item, dbusIo, logger);
        } else {
            runCommand(item, application, logger);
        }
    }

  private:
    void sendActionNotification(
        const std::string &actionName,
        const Item &item,
        const DBusIo &dbusIo,
        const Logger &logger
    ) const {
        const NotificationMessage::Scope &scope(item.message->scope);
        const std::list<Subscription> subscriptions(
            _subscriptionsStorage->findSubscriptions(scope.project, scope.application, scope.instance)
        );
        if (subscriptions.empty()) {
            logger.info("Toast action instance {} not found", scope.instance.value());
        } else {
            const Subscription &subscription(subscriptions.front());
            const ClientService clientService(subscription.busName);
            sendMessage(dbusIo, clientService, item, actionName);
            logger.info("Toast action sent to instance {}", subscription.instance);
        }
    }

    static void runCommand(
        const Item &item,
        const UnitConfig::Application &application,
        const Logger &logger
    ) {
        if (!application.action.has_value()) {
            logger.warn("Unit's application action configuration missed");
            return;
        }
        const UnitConfig::Application::Action action(application.action.value());
        std::string command(action.command);
        if (action.arguments.id.has_value())
            command.append(std::format(" {}{}", action.arguments.id.value(), item.message->id));
        if (action.arguments.content.has_value())
            command.append(" ").append(action.arguments.content.value()).append(item.message->content);
        if (action.arguments.activationToken.has_value() && item.activationToken.has_value())
            command.append(" ").append(action.arguments.activationToken.value()).append(item.activationToken.value());
        Command(command).launch(logger);
    }

  public:
    static void sendMessage(
        const DBusIo &dbusIo,
        const ClientService &clientService,
        const Item &item,
        const std::string &actionName
    ) {
        const DBusMethodCallMessage methodCallMessage(
            clientService,
            clientService.getNotificationsObject().getActionMethodCall(),
            {
                DBusStringArgument(std::format("{}", item.message->id)),
                DBusStringArgument(item.message->content),
                DBusStringArgument(actionName),
                DBusStringArgument(item.activationToken.value_or("")),
            }
        );
        dbusIo.send(methodCallMessage);
    }
};
}
}
}