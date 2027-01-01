export module push.dbus:messages.DBusReplyMessageVariant;
import :messages.DBusErrorMessage;
import :messages.DBusMethodReturnMessage;

namespace push::dbus::messages {
export using DBusReplyMessageVariant = std::variant<DBusMethodReturnMessage, DBusErrorMessage>;
}