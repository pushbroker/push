module;
#include "session.pb.h"
module push.messages;

namespace push::messages::session {
std::shared_ptr<SessionServerCreateSessionLinkResponse>
SessionServerCreateSessionLinkResponseEncoder::decode(const Buffer &buffer) {
    const schema::SessionServerCreateSessionLinkResponse entity(
        deserialize<schema::SessionServerCreateSessionLinkResponse>(buffer)
    );

    switch (entity.result_case()) {
        case schema::SessionServerCreateSessionLinkResponse::ResultCase::kSuccess: {
            const schema::SessionServerCreateSessionLinkResponse_Success &success(entity.success());
            const Buffer apiToken(success.api_token());
            return std::make_shared<SessionServerCreateSessionLinkSuccessResponse>(apiToken);
        }

        case schema::SessionServerCreateSessionLinkResponse::ResultCase::kError: {
            const schema::SessionServerCreateSessionLinkResponse_Error &error(entity.error());
            SessionServerCreateSessionLinkErrorResponse::Code code(
                SessionServerCreateSessionLinkErrorResponse::Code::Unspecified
            );
            switch (error.code()) {
                case schema::SessionServerCreateSessionLinkResponse_Error_Code::
                    SessionServerCreateSessionLinkResponse_Error_Code_TRY_AGAIN:
                    code = SessionServerCreateSessionLinkErrorResponse::Code::TryAgain;
                    break;
                case schema::SessionServerCreateSessionLinkResponse_Error_Code::
                    SessionServerCreateSessionLinkResponse_Error_Code_INVALID_SESSION:
                    code = SessionServerCreateSessionLinkErrorResponse::Code::InvalidSession;
                    break;
                default:
                    break;
            }
            return std::make_shared<SessionServerCreateSessionLinkErrorResponse>(code);
        }

        case schema::SessionServerCreateSessionLinkResponse::ResultCase::RESULT_NOT_SET:
            throw InvalidDataException::caseNotSet<schema::SessionServerCreateSessionLinkResponse::ResultCase>();
    }
    throw InvalidDataException::unexpectedCase<schema::SessionServerCreateSessionLinkResponse::ResultCase>(
        entity.result_case()
    );
}
}