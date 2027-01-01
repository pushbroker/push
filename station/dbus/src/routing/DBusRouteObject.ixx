export module push.dbus:routing.DBusRouteObject;
import :DBusIo;
import :messages.DBusMethodCallMessage;
import :messages.DBusReplyMessageVariant;
import :messages.DBusSignalMessage;

namespace push::dbus {
using messages::DBusMethodCallMessage;
using messages::DBusReplyMessageVariant;
using messages::DBusSignalMessage;

namespace routing {
using DBusMethodCallMessageHandler =
    std::function<DBusReplyMessageVariant(const DBusMethodCallMessage &, const std::shared_ptr<void> &)>;

using DBusSignalMessageHandler =
    std::function<void(const DBusIo &dbusIo, const DBusSignalMessage &, const std::shared_ptr<void> &)>;

class DBusRouteObject {
    const std::map<std::string, DBusMethodCallMessageHandler> _methodCallHandlers;
    const std::map<std::string, DBusSignalMessageHandler> _signalHandlers;
    const std::shared_ptr<void> _state;

  public:
    DBusRouteObject(
        const std::map<DBusMethodCall, DBusMethodCallMessageHandler> &methodCallHandlers,
        const std::map<DBusSignal, DBusSignalMessageHandler> &signalHandlers,
        std::shared_ptr<void> state
    );

    [[nodiscard]]
    std::shared_ptr<void> getState() const;

    [[nodiscard]]
    std::optional<DBusMethodCallMessageHandler> findMethodCallHandler(const std::string &name) const;

    [[nodiscard]]
    std::optional<DBusSignalMessageHandler> findSignalHandler(const std::string &name) const;

  private:
    template <typename TKey, typename THandler>
    [[nodiscard]]
    static std::map<std::string, THandler> transform(const std::map<TKey, THandler> &handlers);

    template <typename T>
    [[nodiscard]]
    static std::optional<T> findHandler(
        const std::string &name,
        const std::map<std::string, T> &handlers
    );
};
}
}