module push.client;

namespace push::client {
Subscription::Subscription(
    std::string project,
    std::string application
) :
    _project(std::move(project)),
    _application(std::move(application)) {
}

Subscription::Subscription(const Subscription &other) = default;

Subscription::Subscription(Subscription &&other) noexcept = default;

Subscription &Subscription::operator=(const Subscription & /*other*/) = default;

Subscription &Subscription::operator=(Subscription && /*other*/) noexcept = default;

Subscription::~Subscription() = default;

std::string Subscription::getProject() const {
    return _project;
}

std::string Subscription::getApplication() const {
    return _application;
}
}