module;
#include "configs.pb.h"
#include <google/protobuf/io/zero_copy_stream_impl.h>
#include <google/protobuf/text_format.h>
module push.broker;

namespace push::broker::settings {
AppConfig AppConfigSerializer::decode(std::ifstream &stream) {
    google::protobuf::io::IstreamInputStream inputStream(&stream);
    configs::schema::AppConfig appConfig;
    if (!google::protobuf::TextFormat::Parse(&inputStream, &appConfig))
        throw AppException("Failed to parse application configuration");

    std::optional<std::string> dbusServiceNameSuffix(std::nullopt);
    if (appConfig.has_dbus_service_name_suffix())
        dbusServiceNameSuffix.emplace(appConfig.dbus_service_name_suffix());

    return AppConfig(
        std::string(appConfig.server_url()),
        dbusServiceNameSuffix,
        parseDuration(appConfig.cache_timeout()),
        parseDuration(appConfig.retry_timeout()),
        appConfig.instance_name_length()
    );
}

std::chrono::seconds AppConfigSerializer::parseDuration(const std::string_view value) {
    std::chrono::seconds result;
    std::ispanstream stream(value);
    std::chrono::from_stream(stream, "%T", result);
    return result;
}
}