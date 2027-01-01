export module push.messages:session.SessionClientCreateSessionLinkRequest;

import std;
import push.common;

namespace push::messages::session {
export struct SessionClientCreateSessionLinkRequest {
    Uuid sessionId;
    std::map<std::string, std::list<std::string>> applications;
    std::string version;

    SessionClientCreateSessionLinkRequest(
        Uuid sessionId,
        std::map<std::string, std::list<std::string>> applications,
        std::string version
    ) :
        sessionId(std::move(sessionId)),
        applications(std::move(applications)),
        version(std::move(version)) {
    }
};
}