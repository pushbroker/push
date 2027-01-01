module;
#include <dbus/dbus.h>
export module push.dbus:DBusIo;
import :DBusConstants;
import :async.DBusReplyMessageHandler;
import :messages.DBusMethodCallMessage;
import :messages.DBusMethodReturnMessage;

import cppism.stc;

namespace push {
using cppism::stc::Task;

namespace dbus {
using async::DBusReplyMessageHandler;
using messages::DBusMessageBase;
using messages::DBusMethodCallMessage;
using messages::DBusMethodReturnMessage;

export class DBusIo {
    DBusConnection *_connection;

  public:
    explicit DBusIo(DBusConnection *connection);

    DBusIo(const DBusIo &other) = delete;

    DBusIo(const DBusIo &&other) noexcept = delete;

    DBusIo &operator=(const DBusIo &other) = delete;

    DBusIo &operator=(const DBusIo &&other) noexcept = delete;

    virtual ~DBusIo();

    void send(const DBusMessageBase &message) const;

    void send(
        const DBusMethodCallMessage &methodCallMessage,
        const std::shared_ptr<DBusReplyMessageHandler> &replyMessageHandler,
        std::chrono::milliseconds timeout = DBusConstants::defaultTimeout
    ) const;

    [[nodiscard]]
    Task<DBusMethodReturnMessage> sendAsync(
        DBusMethodCallMessage methodCallMessage,
        std::chrono::milliseconds timeout = DBusConstants::defaultTimeout
    ) const;

  private:
    static void onPendingCallCompleted(
        DBusPendingCall *pendingCall,
        void *data
    );

    static void freePtr(void *data);
};
}
}