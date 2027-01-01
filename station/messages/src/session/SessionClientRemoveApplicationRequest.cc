export module push.messages:session.SessionClientRemoveApplicationRequest;
import :session.SessionClientMessage;

namespace push::messages::session {
export struct SessionClientRemoveApplicationRequest : public SessionClientMessage {
    std::string project;
    std::string application;

    SessionClientRemoveApplicationRequest(
        std::string project,
        std::string application
    ) :
        SessionClientMessage(),
        project(std::move(project)),
        application(std::move(application)) {
    }
};
}