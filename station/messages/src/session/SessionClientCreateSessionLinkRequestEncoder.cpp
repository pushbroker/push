module;
#include "session.pb.h"
module push.messages;

namespace push::messages::session {
static void encodeApplications(
    auto *entity,
    const std::map<std::string, std::list<std::string>> &value
) {
    for (const auto &[projectName, applications] : value) {
        schema::SessionClientCreateSessionLinkRequest_ApplicationsCollection applicationsList;
        for (const std::string &applicationName : applications)
            applicationsList.add_applications(applicationName);
        entity->emplace(projectName, applicationsList);
    }
}

Buffer SessionClientCreateSessionLinkRequestEncoder::encode(const SessionClientCreateSessionLinkRequest &value) {
    schema::SessionClientCreateSessionLinkRequest request;

    UuidEncoder::encode(request.mutable_session_id(), value.sessionId);
    request.set_version(value.version);
    encodeApplications(request.mutable_projects(), value.applications);

    return serialize(request);
}
}