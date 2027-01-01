module push.client;

import push.contract;

namespace push {
using contract::dbus::broker::BrokerService;
using contract::dbus::client::ClientService;
using contract::dbus::client::NotificationsObject;
using contract::dbus::core::CoreService;
using contract::dbus::core::LocalObject;
using dbus::messages::arguments::DBusMessageArgumentVariant;
using dbus::messages::arguments::DBusStringArgument;

namespace client {
using notifications::DataNotification;
using notifications::NotificationAction;
using notifications::ToastNotification;

void DBusHandlers::init(
    const BrokerService &brokerService,
    const std::shared_ptr<DBusClient> &dbusClient,
    const std::shared_ptr<Subscription> &subscription,
    const Logger &logger
) {
    const CoreService coreService;
    const std::shared_ptr<DBusCallGuard> dbusCallGuard(
        initDBusCallGuard(*dbusClient, coreService, brokerService, logger)
    );
    const std::shared_ptr<handlers::SubscribeReplyMessageHandler> subscribeReplyMessageHandler(
        std::make_shared<handlers::SubscribeReplyMessageHandler>(subscription, dbusClient, logger)
    );
    const std::shared_ptr<handlers::GetStatusReplyMessageHandler> getStatusReplyMessageHandler(
        std::make_shared<handlers::GetStatusReplyMessageHandler>(
            subscription, brokerService, dbusClient, subscribeReplyMessageHandler, logger
        )
    );
    const std::shared_ptr<SubscriptionCallbackState> subscriptionCallbackState(
        std::make_shared<SubscriptionCallbackState>(
            subscription,
            brokerService,
            dbusCallGuard,
            subscribeReplyMessageHandler,
            getStatusReplyMessageHandler,
            logger
        )
    );
    dbusClient->addSignalMatch(coreService, coreService.getNameOwnerChangedSignal());
    dbusClient->addHandlers(
        coreService,
        {},
        {
            {coreService.getNameAcquiredSignal(), onNameAcquired},
            {coreService.getNameOwnerChangedSignal(), onNameOwnerChanged},
        },
        subscriptionCallbackState
    );
    const LocalObject coreLocalObject(coreService.getLocalObject());
    dbusClient->addHandlers(
        coreLocalObject,
        {},
        {
            {coreLocalObject.getDisconnectedSignal(), onDisconnected},
        },
        subscriptionCallbackState
    );

    dbusClient->addSignalMatch(brokerService);
    dbusClient->addHandlers(
        brokerService,
        {},
        {
            {brokerService.getOnlineSignal(), onServiceOnline},
        },
        subscriptionCallbackState
    );

    const ClientService clientService("");
    const NotificationsObject notificationsObject(clientService.getNotificationsObject());
    const std::shared_ptr<NotificationCallbackState> notificationCallbackState(
        std::make_shared<NotificationCallbackState>(subscription, dbusCallGuard, logger)
    );
    dbusClient->addHandlers(
        notificationsObject,
        {
            {notificationsObject.getDataMethodCall(), onDataNotificationMessage},
            {notificationsObject.getToastMethodCall(), onToastNotificationMessage},
            {notificationsObject.getActionMethodCall(), onNotificationActionMessage},
        },
        {},
        notificationCallbackState
    );
}

std::shared_ptr<DBusCallGuard> DBusHandlers::initDBusCallGuard(
    const DBusClient &dbusClient,
    const CoreService &coreService,
    const BrokerService &brokerService,
    Logger logger
) {
    std::shared_ptr<DBusCallGuard> dbusCallGuard(
        std::make_shared<DBusCallGuard>(brokerService.busName, std::move(logger))
    );
    dbusClient.send(
        DBusMethodCallMessage(
            coreService,
            coreService.getNameOwnerMethodCall(),
            {
                DBusStringArgument(brokerService.busName),
            }
        ),
        std::make_shared<handlers::GetNameOwnerReplyMessageHandler>(dbusCallGuard, logger)
    );
    return dbusCallGuard;
}

DBusReplyMessageVariant DBusHandlers::onDataNotificationMessage(
    const DBusMethodCallMessage &message,
    const std::shared_ptr<void> &state
) {
    const std::shared_ptr<NotificationCallbackState> notificationCallbackState(
        std::static_pointer_cast<NotificationCallbackState>(state)
    );
    if (!notificationCallbackState->dbusCallGuard->isFromBroker(message))
        return DBusErrorMessage(message, DBusErrorMessage::DBusError::AccessDenied);
    std::shared_ptr<DBusStringArgument> id(nullptr);
    std::shared_ptr<DBusStringArgument> content(nullptr);
    message.getArguments(notificationCallbackState->logger, id, content);
    notificationCallbackState->subscription->onDataNotification(DataNotification(id->value, content->value));
    return DBusMethodReturnMessage(message, std::initializer_list<DBusMessageArgumentVariant>{});
}

DBusReplyMessageVariant DBusHandlers::onToastNotificationMessage(
    const DBusMethodCallMessage &message,
    const std::shared_ptr<void> &state
) {
    const std::shared_ptr<NotificationCallbackState> notificationCallbackState(
        std::static_pointer_cast<NotificationCallbackState>(state)
    );
    if (!notificationCallbackState->dbusCallGuard->isFromBroker(message))
        return DBusErrorMessage(message, DBusErrorMessage::DBusError::AccessDenied);
    std::shared_ptr<DBusStringArgument> id(nullptr);
    std::shared_ptr<DBusStringArgument> content(nullptr);
    message.getArguments(notificationCallbackState->logger, id, content);
    notificationCallbackState->subscription->onToastNotification(ToastNotification(id->value, content->value));
    return DBusMethodReturnMessage(message, std::initializer_list<DBusMessageArgumentVariant>{});
}

DBusReplyMessageVariant DBusHandlers::onNotificationActionMessage(
    const DBusMethodCallMessage &message,
    const std::shared_ptr<void> &state
) {
    const std::shared_ptr<NotificationCallbackState> notificationCallbackState(
        std::static_pointer_cast<NotificationCallbackState>(state)
    );
    if (!notificationCallbackState->dbusCallGuard->isFromBroker(message))
        return DBusErrorMessage(message, DBusErrorMessage::DBusError::AccessDenied);
    std::shared_ptr<DBusStringArgument> id(nullptr);
    std::shared_ptr<DBusStringArgument> content(nullptr);
    std::shared_ptr<DBusStringArgument> action(nullptr);
    std::shared_ptr<DBusStringArgument> activationToken(nullptr);
    message.getArguments(notificationCallbackState->logger, id, content, action, activationToken);
    const std::string activationTokenValue(activationToken->value);
    const std::optional<std::string> activationTokenOptional(
        activationTokenValue.empty() ? std::nullopt : std::optional<std::string>(activationTokenValue)
    );
    notificationCallbackState->subscription->onNotificationAction(
        NotificationAction(id->value, content->value, action->value, activationTokenOptional)
    );
    return DBusMethodReturnMessage(message, std::initializer_list<DBusMessageArgumentVariant>{});
}

void DBusHandlers::onNameAcquired(
    const DBusIo &dbusIo,
    const DBusSignalMessage & /*message*/,
    const std::shared_ptr<void> &state
) {
    const std::shared_ptr<SubscriptionCallbackState> callbackState(
        std::static_pointer_cast<SubscriptionCallbackState>(state)
    );
    const DBusMethodCallMessage getStatusMethodCallMessage(
        callbackState->brokerService, callbackState->brokerService.getStatusMethodCall(), {}
    );
    dbusIo.send(getStatusMethodCallMessage, callbackState->getStatusReplyMessageHandler);
}

void DBusHandlers::onNameOwnerChanged(
    const DBusIo & /*dbusIo*/,
    const DBusSignalMessage &message,
    const std::shared_ptr<void> &state
) {
    const std::shared_ptr<SubscriptionCallbackState> callbackState(
        std::static_pointer_cast<SubscriptionCallbackState>(state)
    );
    std::shared_ptr<DBusStringArgument> nameArgument(nullptr);
    std::shared_ptr<DBusStringArgument> oldOwnerArgument(nullptr);
    std::shared_ptr<DBusStringArgument> newOwnerArgument(nullptr);
    message.getArguments(callbackState->logger, nameArgument, oldOwnerArgument, newOwnerArgument);
    if (!oldOwnerArgument->value.empty())
        callbackState->dbusCallGuard->onNameLost(nameArgument->value);
    if (!newOwnerArgument->value.empty())
        callbackState->dbusCallGuard->onNameAcquired(nameArgument->value, newOwnerArgument->value);
}

void DBusHandlers::onServiceOnline(
    const DBusIo &dbusIo,
    const DBusSignalMessage &message,
    const std::shared_ptr<void> &state
) {
    const std::shared_ptr<SubscriptionCallbackState> callbackState(
        std::static_pointer_cast<SubscriptionCallbackState>(state)
    );
    if (!callbackState->dbusCallGuard->isFromBroker(message))
        return;
    std::shared_ptr<DBusStringArgument> session(nullptr);
    message.getArguments(callbackState->logger, session);
    callbackState->subscription->onOnline(session->value);
    BrokerApi(callbackState->brokerService)
        .sendSubscribeMethodCall(dbusIo, *callbackState->subscription, callbackState->subscribeReplyMessageHandler);
}

void DBusHandlers::onDisconnected(
    const DBusIo & /*dbusIo*/,
    const DBusSignalMessage & /*message*/,
    const std::shared_ptr<void> &state
) {
    std::static_pointer_cast<SubscriptionCallbackState>(state)->subscription->onDisconnected();
}
}
}