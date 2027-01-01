export module push.dbus:async.DBusReplyException;
import :DBusException;
import :messages.DBusErrorMessage;

namespace push::dbus {
using messages::DBusErrorMessage;

namespace async {
export class DBusReplyException : public DBusException {
  public:
    explicit DBusReplyException(std::string message);

    explicit DBusReplyException(const DBusErrorMessage &message);

    [[nodiscard]]
    static std::string getErrorMessage(const DBusErrorMessage &message);
};
}
}