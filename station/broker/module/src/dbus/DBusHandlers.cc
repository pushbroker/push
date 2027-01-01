export module push.broker:dbus.DBusHandlers;
import :storage.Storage;

import push.contract;
import push.dbus;

namespace push {
using contract::dbus::broker::BrokerService;
using contract::dbus::broker::SubscriptionsObject;
using contract::dbus::core::CoreService;
using contract::dbus::core::LocalObject;
using contract::dbus::notifications::NotificationsService;
using dbus::DBusClient;
using dbus::DBusIo;
using dbus::messages::DBusMethodCallMessage;
using dbus::messages::DBusMethodReturnMessage;
using dbus::messages::DBusReplyMessageVariant;
using dbus::messages::DBusSignalMessage;
using dbus::messages::arguments::DBusMessageArgumentVariant;
using dbus::messages::arguments::DBusStringArgument;
using dbus::messages::arguments::DBusUInt32Argument;

namespace broker {
using storage::Storage;

namespace dbus {
export class DBusHandlers {
    struct RouteState {
        std::shared_ptr<Storage> storage;
        Logger logger;

        RouteState(
            std::shared_ptr<Storage> storage,
            Logger logger
        ) :
            storage(std::move(storage)),
            logger(std::move(logger)) {
        }
    };

  public:
    DBusHandlers() = delete;

    static void init(
        const std::shared_ptr<DBusClient> &dbusClient,
        const std::shared_ptr<Storage> &storage,
        const BrokerService &brokerService,
        const Logger &logger
    ) {
        const std::shared_ptr<RouteState> state(std::make_shared<RouteState>(storage, logger));

        const CoreService coreService;
        dbusClient->addSignalMatch(coreService, coreService.getNameOwnerChangedSignal());
        dbusClient->addHandlers(
            coreService,
            {},
            {
                {coreService.getNameAcquiredSignal(), onNameAcquired},
                {coreService.getNameOwnerChangedSignal(), onNameOwnerChanged},
            },
            state
        );
        const LocalObject coreLocalObject(coreService.getLocalObject());
        dbusClient->addHandlers(
            coreLocalObject,
            {},
            {
                {coreLocalObject.getDisconnectedSignal(), onDisconnected},
            }
        );

        const NotificationsService notificationsService;
        dbusClient->addSignalMatch(notificationsService);
        dbusClient->addHandlers(
            notificationsService,
            {},
            {
                {notificationsService.getActionInvokedSignal(), onActionInvoked},
                {notificationsService.getActivationTokenSignal(), onActivationToken},
                {notificationsService.getNotificationClosedSignal(), onNotificationClosed},
            },
            state
        );

        dbusClient->addHandlers(
            brokerService,
            {
                {brokerService.getStatusMethodCall(), onGetStatus},
            },
            {},
            state
        );
        const SubscriptionsObject subscriptionsObject(brokerService.getSubscriptionsObject());
        dbusClient->addHandlers(
            subscriptionsObject,
            {
                {subscriptionsObject.getSubscribeMethodCall(), onInstanceSubscribe},
            },
            {},
            state
        );
    }

  private:
    static DBusReplyMessageVariant onGetStatus(
        const DBusMethodCallMessage &message,
        const std::shared_ptr<void> &state
    ) {
        const std::shared_ptr<RouteState> routeState(std::static_pointer_cast<RouteState>(state));
        return DBusMethodReturnMessage(
            message,
            std::initializer_list<DBusMessageArgumentVariant>{
                DBusStringArgument(std::format("{}", routeState->storage->getSessionId())),
            }
        );
    }

    static DBusReplyMessageVariant onInstanceSubscribe(
        const DBusMethodCallMessage &message,
        const std::shared_ptr<void> &state
    ) {
        const std::shared_ptr<RouteState> routeState(std::static_pointer_cast<RouteState>(state));
        const std::string sender(message.getSender());
        std::shared_ptr<DBusStringArgument> projectArgument(nullptr);
        std::shared_ptr<DBusStringArgument> applicationArgument(nullptr);
        message.getArguments(routeState->logger, projectArgument, applicationArgument);
        routeState->logger.info(
            "New subscription request: address='{}', project='{}', application='{}'",
            sender,
            projectArgument->value,
            applicationArgument->value
        );
        const std::string instance(routeState->storage->getSubscriptionsStorage()->addSubscription(
            projectArgument->value, applicationArgument->value, sender
        ));
        return DBusMethodReturnMessage(
            message,
            std::initializer_list<DBusMessageArgumentVariant>{
                DBusStringArgument(instance),
            }
        );
    }

    static void onActionInvoked(
        const DBusIo &dbusIo,
        const DBusSignalMessage &message,
        const std::shared_ptr<void> &state
    ) {
        const std::shared_ptr<RouteState> routeState(std::static_pointer_cast<RouteState>(state));
        std::shared_ptr<DBusUInt32Argument> idArgument(nullptr);
        std::shared_ptr<DBusStringArgument> actionArgument(nullptr);
        message.getArguments(routeState->logger, idArgument, actionArgument);
        routeState->logger.info(
            "Toast notification action (id: {}, trigger: '{}')", idArgument->value, actionArgument->value
        );
        routeState->storage->getToastNotificationsStorage()->runAction(
            idArgument->value, actionArgument->value, dbusIo, routeState->logger
        );
    }

    static void onActivationToken(
        const DBusIo & /*dbusIo*/,
        const DBusSignalMessage &message,
        const std::shared_ptr<void> &state
    ) {
        const std::shared_ptr<RouteState> routeState(std::static_pointer_cast<RouteState>(state));
        std::shared_ptr<DBusUInt32Argument> idArgument(nullptr);
        std::shared_ptr<DBusStringArgument> activationTokenArgument(nullptr);
        message.getArguments(routeState->logger, idArgument, activationTokenArgument);
        if (routeState->storage->getToastNotificationsStorage()->setActivationToken(
                idArgument->value, activationTokenArgument->value
            )) {
            routeState->logger.info(
                "Toast notification activation token: (id: {}, value: '{}')",
                idArgument->value,
                activationTokenArgument->value
            );
        }
    }

    static void onNotificationClosed(
        const DBusIo & /*dbusIo*/,
        const DBusSignalMessage &message,
        const std::shared_ptr<void> &state
    ) {
        const std::shared_ptr<RouteState> routeState(std::static_pointer_cast<RouteState>(state));
        std::shared_ptr<DBusUInt32Argument> idArgument(nullptr);
        std::shared_ptr<DBusUInt32Argument> reasonArgument(nullptr);
        message.getArguments(routeState->logger, idArgument, reasonArgument);
        if (routeState->storage->getToastNotificationsStorage()->remove(idArgument->value))
            routeState->logger.info("Toast notification closed (id: {})", idArgument->value);
    }

    static void onNameOwnerChanged(
        const DBusIo & /*dbusIo*/,
        const DBusSignalMessage &message,
        const std::shared_ptr<void> &state
    ) {
        const std::shared_ptr<RouteState> routeState(std::static_pointer_cast<RouteState>(state));
        std::shared_ptr<DBusStringArgument> nameArgument(nullptr);
        std::shared_ptr<DBusStringArgument> oldOwnerArgument(nullptr);
        std::shared_ptr<DBusStringArgument> newOwnerArgument(nullptr);
        message.getArguments(routeState->logger, nameArgument, oldOwnerArgument, newOwnerArgument);
        if (oldOwnerArgument->value.empty() ||
            !newOwnerArgument->value.empty() ||
            nameArgument->value != oldOwnerArgument->value)
            return;
        if (const std::optional<Subscription> subscription(
                routeState->storage->getSubscriptionsStorage()->removeSubscription(nameArgument->value)
            );
            subscription) {
            routeState->logger.info(
                "Subscription removed: '{}' with address {}", subscription->instance, nameArgument->value
            );
        }
    }

    static void onNameAcquired(
        const DBusIo & /*dbusIo*/,
        const DBusSignalMessage &message,
        const std::shared_ptr<void> &state
    ) {
        const std::shared_ptr<RouteState> routeState(std::static_pointer_cast<RouteState>(state));
        std::shared_ptr<DBusStringArgument> nameArgument(nullptr);
        message.getArguments(routeState->logger, nameArgument);
        routeState->logger.info("DBus name {} acquired", nameArgument->value);
    }

    static void onDisconnected(
        const DBusIo & /*dbusIo*/,
        const DBusSignalMessage & /*message*/,
        const std::shared_ptr<void> & /*state*/
    ) {
    }
};
}
}
}