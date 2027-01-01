module;
#include <dbus/dbus.h>
export module push.dbus:DBusCall;

import std;

namespace push::dbus {
class DBusCall {
    using DBusErrorPtr = std::unique_ptr<DBusError, void (*)(DBusError *)>;

  public:
    DBusCall() = delete;

    static void check(const std::function<void(DBusError *)> &block);

    template <typename R>
    static R check(const std::function<R(DBusError *)> &block) {
        const DBusErrorPtr dbusError(createDBusError());
        const R result(block(dbusError.get()));
        throwIfError(dbusError);
        return result;
    }

  private:
    static DBusErrorPtr createDBusError();

    static void deleteDBusError(DBusError *dbusError);

    static void throwIfError(const DBusErrorPtr &dbusError);
};
}