export module push.dbus:async.DBusReplyMessageHandler;
import :messages.DBusErrorMessage;
import :messages.DBusMethodReturnMessage;

namespace push::dbus {
using messages::DBusErrorMessage;
using messages::DBusMethodReturnMessage;

namespace async {
export class DBusReplyMessageHandler {
  public:
    DBusReplyMessageHandler();

    DBusReplyMessageHandler(const DBusReplyMessageHandler &other) = delete;

    DBusReplyMessageHandler(DBusReplyMessageHandler &&other) noexcept = delete;

    DBusReplyMessageHandler &operator=(const DBusReplyMessageHandler &other) = delete;

    DBusReplyMessageHandler &operator=(DBusReplyMessageHandler &&other) noexcept = delete;

    virtual ~DBusReplyMessageHandler();

    virtual void onReturn(const DBusMethodReturnMessage &message) = 0;

    virtual void onError(const DBusErrorMessage &message) = 0;

    virtual void onTimeout() = 0;
};
}
}