module;
#include "configs.pb.h"
#include <google/protobuf/io/zero_copy_stream_impl.h>
#include <google/protobuf/text_format.h>
module push.broker;

namespace push::broker::settings::session {
void SessionConfigSerializer::encode(
    const SessionConfig &value,
    std::ofstream &stream
) {
    configs::schema::SessionConfig sessionConfig;
    if (value.sessionId.has_value())
        sessionConfig.set_session_id(std::format("{}", value.sessionId.value()));
    google::protobuf::io::OstreamOutputStream outputStream(&stream);
    if (!google::protobuf::TextFormat::Print(sessionConfig, &outputStream))
        throw AppException("Failed to write session config");
}

SessionConfig SessionConfigSerializer::decode(std::ifstream &stream) {
    google::protobuf::io::IstreamInputStream inputStream(&stream);
    configs::schema::SessionConfig sessionConfig;
    if (!google::protobuf::TextFormat::Parse(&inputStream, &sessionConfig))
        throw AppException("Failed to parse session config");

    std::optional<Uuid> sessionId(std::nullopt);
    if (sessionConfig.has_session_id())
        sessionId.emplace(Uuid::parse(sessionConfig.session_id()));

    return SessionConfig(sessionId);
}
}