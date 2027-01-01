module push.dbus;

namespace push::dbus::routing {
DBusRouteObject::DBusRouteObject(
    const std::map<DBusMethodCall, DBusMethodCallMessageHandler> &methodCallHandlers,
    const std::map<DBusSignal, DBusSignalMessageHandler> &signalHandlers,
    std::shared_ptr<void> state
) :
    _methodCallHandlers(transform(methodCallHandlers)),
    _signalHandlers(transform(signalHandlers)),
    _state(std::move(state)) {
}

std::shared_ptr<void> DBusRouteObject::getState() const {
    return _state;
}

std::optional<DBusMethodCallMessageHandler> DBusRouteObject::findMethodCallHandler(const std::string &name) const {
    return findHandler(name, _methodCallHandlers);
}

std::optional<DBusSignalMessageHandler> DBusRouteObject::findSignalHandler(const std::string &name) const {
    return findHandler(name, _signalHandlers);
}

template <typename TKey, typename THandler>
[[nodiscard]]
std::map<std::string, THandler> DBusRouteObject::transform(const std::map<TKey, THandler> &handlers) {
    std::map<std::string, THandler> result;
    for (const auto &[member, handler] : handlers) {
        result[member.name] = handler;
    }
    return result;
}

template <typename T>
[[nodiscard]]
std::optional<T> DBusRouteObject::findHandler(
    const std::string &name,
    const std::map<std::string, T> &handlers
) {
    const auto item(handlers.find(name));
    return item == handlers.end() ? std::nullopt : std::make_optional(item->second);
}
}