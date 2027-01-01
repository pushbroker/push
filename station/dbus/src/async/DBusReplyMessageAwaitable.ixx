export module push.dbus:async.DBusReplyMessageAwaitable;
import :async.DBusReplyMessageHandler;

namespace push::dbus::async {
class DBusReplyMessageAwaitable : public DBusReplyMessageHandler {
    std::coroutine_handle<> _handle;
    std::expected<DBusMethodReturnMessage, std::optional<DBusErrorMessage>> _result;

  public:
    DBusReplyMessageAwaitable();

    static bool await_ready();

    void await_suspend(std::coroutine_handle<> handle);

    [[nodiscard]]
    DBusMethodReturnMessage await_resume();

    void onReturn(const DBusMethodReturnMessage &message) override;

    void onError(const DBusErrorMessage &message) override;

    void onTimeout() override;
};
}