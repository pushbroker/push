module;
#include <dbus/dbus.h>
export module push.dbus:messages.DBusMethodCallMessage;
import :messages.DBusMessageBase;

import push.contract;

namespace push {
using contract::dbus::DBusMethodCall;
using contract::dbus::DBusService;

namespace dbus::messages {
export class DBusMethodCallMessage : public DBusMessageBase {
  public:
    explicit DBusMethodCallMessage(DBusMessage *message);

    DBusMethodCallMessage(
        const DBusService &service,
        const DBusMethodCall &methodCall,
        const std::initializer_list<DBusMessageArgumentVariant> &arguments
    );

    [[nodiscard]]
    bool isReplyExpected() const;
};
}
}