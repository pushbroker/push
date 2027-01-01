export module push.dbus:messages.arguments.DBusUInt32Argument;
import :messages.arguments.DBusMessageArgument;

namespace push::dbus::messages::arguments {
export struct DBusUInt32Argument : public DBusMessageArgument {
    static const std::string_view signature;

    std::uint32_t value;

    explicit DBusUInt32Argument(std::uint32_t value);
};
}