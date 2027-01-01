module;
#include <dbus/dbus.h>
export module push.dbus:messages.DBusMethodReturnMessage;
import :messages.DBusMethodCallMessage;

namespace push::dbus::messages {
export class DBusMethodReturnMessage : public DBusMessageBase {
  public:
    explicit DBusMethodReturnMessage(DBusMessage *message);

    DBusMethodReturnMessage(
        const DBusMethodCallMessage &message,
        const std::initializer_list<DBusMessageArgumentVariant> &arguments
    );
};
}