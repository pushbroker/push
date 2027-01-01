export module push.client:DBusHandlers;
import :DBusCallGuard;
import :Subscription;
import :SubscriptionCallbackState;

import cppism.logging;
import push.contract;
import push.dbus;

namespace push {
using cppism::logging::Logger;

using contract::dbus::core::CoreService;
using dbus::DBusClient;
using dbus::DBusIo;
using dbus::messages::DBusMethodCallMessage;
using dbus::messages::DBusReplyMessageVariant;
using dbus::messages::DBusSignalMessage;

namespace client {
class DBusHandlers {
  public:
    DBusHandlers() = delete;

    static void init(
        const BrokerService &brokerService,
        const std::shared_ptr<DBusClient> &dbusClient,
        const std::shared_ptr<Subscription> &subscription,
        const Logger &logger
    );

  private:
    static std::shared_ptr<DBusCallGuard> initDBusCallGuard(
        const DBusClient &dbusClient,
        const CoreService &coreService,
        const BrokerService &brokerService,
        Logger logger
    );

    static DBusReplyMessageVariant onDataNotificationMessage(
        const DBusMethodCallMessage &message,
        const std::shared_ptr<void> &state
    );

    static DBusReplyMessageVariant onToastNotificationMessage(
        const DBusMethodCallMessage &message,
        const std::shared_ptr<void> &state
    );

    static DBusReplyMessageVariant onNotificationActionMessage(
        const DBusMethodCallMessage &message,
        const std::shared_ptr<void> &state
    );

    static void onNameAcquired(
        const DBusIo &dbusIo,
        const DBusSignalMessage &message,
        const std::shared_ptr<void> &state
    );

    static void onNameOwnerChanged(
        const DBusIo &dbusIo,
        const DBusSignalMessage &message,
        const std::shared_ptr<void> &state
    );

    static void onServiceOnline(
        const DBusIo &dbusIo,
        const DBusSignalMessage &message,
        const std::shared_ptr<void> &state
    );

    static void onDisconnected(
        const DBusIo &dbusIo,
        const DBusSignalMessage &message,
        const std::shared_ptr<void> &state
    );
};
}
}