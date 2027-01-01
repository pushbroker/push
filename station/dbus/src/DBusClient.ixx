module;
#include <dbus/dbus.h>
export module push.dbus:DBusClient;
import :routing.DBusRouteHandlers;

import cppism.logging;
import push.contract;

namespace push {
using cppism::logging::Logger;

using contract::dbus::DBusObject;
using contract::dbus::DBusService;
using contract::dbus::DBusSignal;

namespace dbus {
export class DBusClient : public DBusIo {
    DBusConnection *_connection;
    const Logger _logger;

    DBusClient(
        DBusConnection *connection,
        Logger logger
    );

  public:
    explicit DBusClient(Logger logger);

    DBusClient(
        const std::string &busName,
        Logger logger
    );

    DBusClient(const DBusClient &other) = delete;

    DBusClient(const DBusClient &&other) noexcept = delete;

    DBusClient &operator=(const DBusClient &other) = delete;

    DBusClient &operator=(const DBusClient &&other) noexcept = delete;

    ~DBusClient() override;

    [[nodiscard]]
    bool isConnected() const;

    void close();

    [[nodiscard]]
    bool dispatch(const std::chrono::milliseconds &timeout) const;

    void addSignalMatch(const DBusService &service) const;

    void addSignalMatch(
        const DBusService &service,
        const DBusSignal &signal
    ) const;

  private:
    void addSignalMatch(const std::string &rule) const;

  public:
    void addHandlers(
        const DBusObject &object,
        const std::map<DBusMethodCall, routing::DBusMethodCallMessageHandler> &methodCallHandlers,
        const std::map<DBusSignal, routing::DBusSignalMessageHandler> &signalHandlers,
        const std::shared_ptr<void> &state = nullptr
    ) const;

  private:
    static void deleteLoggerPointer(
        DBusConnection *connection,
        void *data
    );

    static void deleteRouteObjectPointer(
        DBusConnection *connection,
        void *data
    );
};
}
}