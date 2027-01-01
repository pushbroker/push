module;
#include <dbus/dbus.h>
export module push.dbus:messages.DBusSignalMessage;
import :messages.DBusMessageBase;

import push.contract;

namespace push {
using contract::dbus::DBusSignal;

namespace dbus::messages {
export class DBusSignalMessage : public DBusMessageBase {
  public:
    explicit DBusSignalMessage(DBusMessage *message);

    explicit DBusSignalMessage(
        const DBusSignal &signal,
        const std::initializer_list<DBusMessageArgumentVariant> &arguments
    );
};
}
}