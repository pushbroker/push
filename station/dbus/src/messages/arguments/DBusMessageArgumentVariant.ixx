export module push.dbus:messages.arguments.DBusMessageArgumentVariant;
import :messages.arguments.DBusBooleanArgument;
import :messages.arguments.DBusInt32Argument;
import :messages.arguments.DBusStringArgument;
import :messages.arguments.DBusUInt32Argument;

namespace push::dbus::messages::arguments {
export struct DBusArrayArgument;
export struct DBusDictionaryArgument;
export struct DBusVariantArgument;

export using DBusMessageArgumentVariant = std::variant<
    std::shared_ptr<DBusArrayArgument>, DBusBooleanArgument, std::shared_ptr<DBusDictionaryArgument>, DBusInt32Argument,
    DBusStringArgument, DBusUInt32Argument, std::shared_ptr<DBusVariantArgument>
>;
}