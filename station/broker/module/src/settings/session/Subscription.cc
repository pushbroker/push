export module push.broker:settings.session.Subscription;

import std;

namespace push::broker::settings::session {
struct Subscription {
    std::string instance;
    std::string busName;

    Subscription(
        std::string instance,
        std::string busName
    ) :
        instance(std::move(instance)),
        busName(std::move(busName)) {
    }
};
}