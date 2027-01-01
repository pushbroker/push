module;
#include "session.pb.h"
export module push.messages:session.SessionClientMessageEncoder;
import :MessageEncoder;
import :session.SessionClientAddApplicationRequest;
import :session.SessionClientRemoveApplicationRequest;
import :session.SessionClientMessage;

import push.common;

namespace push {
using exceptions::NotImplementedException;

namespace messages::session {
export struct SessionClientMessageEncoder : public MessageEncoder {
    SessionClientMessageEncoder() = delete;

    [[nodiscard]]
    static Buffer encode(const std::shared_ptr<SessionClientMessage> &value) {
        schema::SessionClientMessage message;

        if (const std::shared_ptr<SessionClientAddApplicationRequest> addApplicationRequest(
                std::dynamic_pointer_cast<SessionClientAddApplicationRequest>(value)
            );
            addApplicationRequest != nullptr) {
            schema::SessionClientMessage_AddApplicationRequest *request(message.mutable_add_application_request());
            request->set_project(addApplicationRequest->project);
            request->set_application(addApplicationRequest->application);
        } else if (
            const std::shared_ptr<SessionClientRemoveApplicationRequest> removeApplicationRequest(
                std::dynamic_pointer_cast<SessionClientRemoveApplicationRequest>(value)
            );
            removeApplicationRequest != nullptr
        ) {
            schema::SessionClientMessage_RemoveApplicationRequest *request(
                message.mutable_remove_application_request()
            );
            request->set_project(removeApplicationRequest->project);
            request->set_application(removeApplicationRequest->application);
        } else {
            throw NotImplementedException("Encoding of {} is not implemented", typeid(*value).name());
        }

        return serialize(message);
    }
};
}
}