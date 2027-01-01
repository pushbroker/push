export module push.broker:settings.session.SessionConfig;

import std;
import push.common;

namespace push::broker::settings::session {
struct SessionConfig {
    std::optional<Uuid> sessionId;

    explicit SessionConfig(std::optional<Uuid> sessionId) :
        sessionId(std::move(sessionId)) {
    }

    SessionConfig() :
        SessionConfig(std::nullopt) {
    }
};
}