export module push.dbus:messages.arguments.DBusBooleanArgument;
import :messages.arguments.DBusMessageArgument;

namespace push::dbus::messages::arguments {
export struct DBusBooleanArgument : public DBusMessageArgument {
    static const std::string_view signature;

    bool value;

    explicit DBusBooleanArgument(bool value);
};
}