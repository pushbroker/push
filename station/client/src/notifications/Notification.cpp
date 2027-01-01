module push.client;

namespace push::client::notifications {
Notification::Notification(
    std::string id,
    std::string content
) :
    id(std::move(id)),
    content(std::move(content)) {
}

Notification::Notification(const Notification &other) = default;

Notification::Notification(Notification &&other) noexcept = default;

Notification &Notification::operator=(const Notification & /*other*/) = default;

Notification &Notification::operator=(Notification && /*other*/) noexcept = default;

Notification::~Notification() = default;
}