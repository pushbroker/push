module push.dbus;

namespace push::dbus {
DBusException::DBusException(std::string message) :
    Exception(std::move(message)) {
}
}