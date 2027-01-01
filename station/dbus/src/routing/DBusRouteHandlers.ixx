module;
#include <dbus/dbus.h>
export module push.dbus:routing.DBusRouteHandlers;
import :routing.DBusRouteObject;

namespace push::dbus {
using messages::DBusMethodCallMessage;
using messages::DBusSignalMessage;
using routing::DBusRouteObject;

namespace routing {
class DBusRouteHandlers {
  public:
    DBusRouteHandlers() = delete;

    static DBusHandlerResult onObjectPath(
        DBusConnection *connection,
        DBusMessage *message,
        void *data
    );

    static DBusHandlerResult onFallback(
        DBusConnection *,
        DBusMessage *message,
        void *data
    );

  private:
    static bool processMethodCall(
        const DBusMethodCallMessage &methodCallMessage,
        const DBusRouteObject *routeObject,
        const DBusIo &dbusIo
    );

    static bool processSignal(
        const DBusSignalMessage &signalMessage,
        const DBusRouteObject *routeObject,
        const DBusIo &dbusIo
    );
};
}
}