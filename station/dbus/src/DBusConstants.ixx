export module push.dbus:DBusConstants;

import std;

namespace push::dbus {
export struct DBusConstants {
    DBusConstants() = delete;

    static const std::chrono::milliseconds defaultTimeout;
};
}