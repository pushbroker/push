export module push.client:Subscription;
import :notifications.DataNotification;
import :notifications.NotificationAction;
import :notifications.ToastNotification;

namespace push {
using client::notifications::DataNotification;
using client::notifications::NotificationAction;
using client::notifications::ToastNotification;

namespace client {
export class Subscription {
    std::string _project;
    std::string _application;

  public:
    Subscription(
        std::string project,
        std::string application
    );

    Subscription(const Subscription &other);

    Subscription(Subscription &&other) noexcept;

    Subscription &operator=(const Subscription &other);

    Subscription &operator=(Subscription &&other) noexcept;

    virtual ~Subscription();

    [[nodiscard]]
    std::string getProject() const;

    [[nodiscard]]
    std::string getApplication() const;

    virtual void onOnline(std::string_view session) = 0;

    virtual void onConnected(std::string_view instance) = 0;

    virtual void onConnectionError(std::string_view message) = 0;

    virtual void onConnectionTimeout() = 0;

    virtual void onDisconnected() = 0;

    virtual void onDataNotification(const DataNotification &notification) = 0;

    virtual void onToastNotification(const ToastNotification &notification) = 0;

    virtual void onNotificationAction(const NotificationAction &notification) = 0;
};
}
}