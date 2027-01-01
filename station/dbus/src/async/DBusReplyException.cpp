module push.dbus;

namespace push::dbus {
using messages::arguments::DBusStringArgument;

namespace async {
DBusReplyException::DBusReplyException(std::string message) :
    DBusException(std::move(message)) {
}

DBusReplyException::DBusReplyException(const DBusErrorMessage &message) :
    DBusException(getErrorMessage(message)) {
}

std::string DBusReplyException::getErrorMessage(const DBusErrorMessage &message) {
    const std::string errorName(message.getErrorName());
    std::shared_ptr<DBusStringArgument> stringArgument(nullptr);
    for (const std::shared_ptr<DBusMessageArgument> &argument : message.getArguments()) {
        stringArgument = std::dynamic_pointer_cast<DBusStringArgument>(argument);
        break;
    }
    return stringArgument == nullptr ? errorName : std::format("{}: {}", errorName, stringArgument->value);
}
}
}