module;
#include <dbus/dbus.h>
export module push.dbus:messages.DBusErrorMessage;
import :messages.DBusMethodCallMessage;

namespace push::dbus::messages {
export class DBusErrorMessage : public DBusMessageBase {
  public:
    enum class DBusError {
        AccessDenied,
    };

    explicit DBusErrorMessage(DBusMessage *message);

    DBusErrorMessage(
        const DBusMethodCallMessage &message,
        const DBusError &error
    );

    [[nodiscard]]
    std::string getErrorName() const;

  private:
    static constexpr std::string_view getErrorName(DBusError error);
};
}