export module push.dbus:messages.arguments.DBusMessageArgument;

import std;
import push.common;

namespace push {
using concepts::is_smart_pointer_v;

namespace dbus::messages::arguments {
export struct DBusMessageArgument {
    DBusMessageArgument();

    DBusMessageArgument(const DBusMessageArgument &other) = default;

    DBusMessageArgument(DBusMessageArgument &&other) noexcept = default;

    DBusMessageArgument &operator=(const DBusMessageArgument &other) = default;

    DBusMessageArgument &operator=(DBusMessageArgument &&other) noexcept = default;

    virtual ~DBusMessageArgument();

  protected:
    template <typename T>
        requires(!is_smart_pointer_v<T>)
    static std::string_view getArgumentSignature() {
        return T::signature;
    }

    template <typename T>
        requires(is_smart_pointer_v<T>)
    static std::string_view getArgumentSignature() {
        return T::element_type::signature;
    }
};
}
}