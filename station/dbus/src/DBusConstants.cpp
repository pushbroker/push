module;
#include <dbus/dbus.h>
module push.dbus;

namespace push::dbus {
constexpr std::chrono::milliseconds DBusConstants::defaultTimeout(std::chrono::milliseconds(DBUS_TIMEOUT_USE_DEFAULT));
}