export module push.messages:session.SessionClientAddApplicationRequest;
import :session.SessionClientMessage;

namespace push::messages::session {
export struct SessionClientAddApplicationRequest : public SessionClientMessage {
    std::string project;
    std::string application;

    SessionClientAddApplicationRequest(
        std::string project,
        std::string application
    ) :
        SessionClientMessage(),
        project(std::move(project)),
        application(std::move(application)) {
    }
};
}