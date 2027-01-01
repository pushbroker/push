module;
#include <dbus/dbus.h>
module push.dbus;

using push::dbus::routing::DBusRouteHandlers;
using push::dbus::routing::DBusRouteObject;

namespace push::dbus {
DBusClient::DBusClient(
    DBusConnection *connection,
    Logger logger
) :
    DBusIo(connection),
    _connection(connection),
    _logger(std::move(logger)) {
    if (_connection == nullptr)
        throw std::invalid_argument("DBusConnection is null");

    DBusObjectPathVTable fallbackPath;
    fallbackPath.unregister_function = deleteLoggerPointer;
    fallbackPath.message_function = DBusRouteHandlers::onFallback;
    Logger *loggerPtr(new Logger(_logger));
    if (dbus_connection_register_fallback(connection, "/", &fallbackPath, loggerPtr) == FALSE) {
        delete loggerPtr;
        throw DBusException("DBus fallback path registration failed");
    }
}

DBusClient::DBusClient(Logger logger) :
    DBusClient(
        DBusCall::check<DBusConnection *>([](DBusError *dbusError) -> DBusConnection * {
            return dbus_bus_get_private(DBUS_BUS_SESSION, dbusError);
        }),
        std::move(logger)
    ) {
    dbus_connection_set_exit_on_disconnect(_connection, FALSE);
}

DBusClient::DBusClient(
    const std::string &busName,
    Logger logger
) :
    DBusClient(std::move(logger)) {
    const int result(DBusCall::check<int>([&](DBusError *dbusError) -> int {
        return dbus_bus_request_name(_connection, busName.c_str(), DBUS_NAME_FLAG_DO_NOT_QUEUE, dbusError);
    }));
    if (result != DBUS_REQUEST_NAME_REPLY_PRIMARY_OWNER)
        throw DBusException("DBus name request failed");
}

DBusClient::~DBusClient() {
    dbus_connection_unref(_connection);
}

bool DBusClient::isConnected() const {
    return dbus_connection_get_is_connected(_connection) == TRUE;
}

void DBusClient::close() {
    _logger.debug("DBus connection close requested");
    dbus_connection_close(_connection);
}

bool DBusClient::dispatch(const std::chrono::milliseconds &timeout) const {
    return dbus_connection_read_write_dispatch(_connection, static_cast<int>(timeout.count()));
}

void DBusClient::addSignalMatch(const DBusService &service) const {
    addSignalMatch(
        std::format("type='signal',sender='{}',path={},interface={}", service.busName, service.path, service.interface)
    );
}

void DBusClient::addSignalMatch(
    const DBusService &service,
    const DBusSignal &signal
) const {
    addSignalMatch(
        std::format(
            "type='signal',sender='{}',path={},interface={},member={}",
            service.busName,
            signal.path,
            signal.interface,
            signal.name
        )
    );
}

void DBusClient::addSignalMatch(const std::string &rule) const {
    DBusCall::check([&](DBusError *dbusError) -> void {
        dbus_bus_add_match(_connection, rule.c_str(), dbusError);
    });
}

void DBusClient::addHandlers(
    const DBusObject &object,
    const std::map<DBusMethodCall, routing::DBusMethodCallMessageHandler> &methodCallHandlers,
    const std::map<DBusSignal, routing::DBusSignalMessageHandler> &signalHandlers,
    const std::shared_ptr<void> &state
) const {
    DBusObjectPathVTable objectPath;
    objectPath.unregister_function = deleteRouteObjectPointer;
    objectPath.message_function = DBusRouteHandlers::onObjectPath;
    DBusRouteObject *routeObjectPtr(new DBusRouteObject(methodCallHandlers, signalHandlers, state));
    if (dbus_connection_register_object_path(_connection, object.path.c_str(), &objectPath, routeObjectPtr) == FALSE) {
        delete routeObjectPtr;
        throw DBusException("DBus object path {} registration failed", object.path);
    }
}

void DBusClient::deleteLoggerPointer(
    DBusConnection * /*connection*/,
    void *data
) {
    delete static_cast<Logger *>(data);
}

void DBusClient::deleteRouteObjectPointer(
    DBusConnection * /*connection*/,
    void *data
) {
    delete static_cast<DBusRouteObject *>(data);
}
}