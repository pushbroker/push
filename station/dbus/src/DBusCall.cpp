module;
#include <dbus/dbus.h>
module push.dbus;

namespace push::dbus {
void DBusCall::check(const std::function<void(DBusError *)> &block) {
    const DBusErrorPtr dbusError(createDBusError());
    block(dbusError.get());
    throwIfError(dbusError);
}

DBusCall::DBusErrorPtr DBusCall::createDBusError() {
    std::unique_ptr<DBusError, decltype(&deleteDBusError)> dbusError(new DBusError(), &deleteDBusError);
    dbus_error_init(dbusError.get());
    return dbusError;
}

void DBusCall::deleteDBusError(DBusError *dbusError) {
    dbus_error_free(dbusError);
    delete dbusError;
}

void DBusCall::throwIfError(const DBusErrorPtr &dbusError) {
    if (dbus_error_is_set(dbusError.get()) == TRUE)
        throw DBusException(dbusError->message);
}
}