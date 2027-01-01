module;
#include <dbus/dbus.h>
module push.dbus;

namespace push::dbus::messages {
DBusErrorMessage::DBusErrorMessage(DBusMessage *message) :
    DBusMessageBase(message) {
}

DBusErrorMessage::DBusErrorMessage(
    const DBusMethodCallMessage &message,
    const DBusError &error
) :
    DBusMessageBase(dbus_message_new_error(message.getPtr(), getErrorName(error).data(), nullptr), {}) {
}

std::string DBusErrorMessage::getErrorName() const {
    return dbus_message_get_error_name(getPtr());
}

constexpr std::string_view DBusErrorMessage::getErrorName(const DBusError error) {
    switch (error) {
        case DBusError::AccessDenied:
            return DBUS_ERROR_ACCESS_DENIED;
    }
    return DBUS_ERROR_FAILED;
}
}