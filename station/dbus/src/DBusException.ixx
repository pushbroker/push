export module push.dbus:DBusException;

import std;
import push.common;

namespace push {
using exceptions::Exception;

namespace dbus {
export class DBusException : public Exception {
  public:
    explicit DBusException(std::string message);

    template <typename... TArgs>
    explicit DBusException(
        const std::format_string<TArgs...> &message,
        TArgs &&...args
    ) :
        Exception(message, std::forward<TArgs>(args)...) {
    }
};
}
}