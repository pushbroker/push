export module push.client:notifications.Notification;

import std;

namespace push::client::notifications {
export struct Notification {
    std::string id;
    std::string content;

  protected:
    Notification(
        std::string id,
        std::string content
    );

  public:
    Notification(const Notification &other);

    Notification(Notification &&other) noexcept;

    Notification &operator=(const Notification &other);

    Notification &operator=(Notification &&other) noexcept;

    virtual ~Notification();
};
}