module;
#include "configs.pb.h"
#include <google/protobuf/io/zero_copy_stream_impl.h>
#include <google/protobuf/text_format.h>
module push.broker;

namespace push::broker::settings::units {
UnitConfig UnitConfigSerializer::decode(std::ifstream &stream) {
    google::protobuf::io::IstreamInputStream inputStream(&stream);
    configs::schema::ModuleConfig moduleConfig;
    if (!google::protobuf::TextFormat::Parse(&inputStream, &moduleConfig))
        throw AppException("Failed to parse module config");

    return UnitConfig(decodeApplication(moduleConfig.application()));
}

std::optional<UnitConfig::Application> UnitConfigSerializer::decodeApplication(const auto &value) {
    return value.has_action()
        ? std::make_optional<UnitConfig::Application>(std::string(value.name()), decodeAction(value.action()))
        : std::nullopt;
}

std::optional<UnitConfig::Application::Action> UnitConfigSerializer::decodeAction(const auto &value) {
    return value.has_arguments() ? std::make_optional<UnitConfig::Application::Action>(
                                       std::string(value.command()), decodeArguments(value.arguments())
                                   )
                                 : std::nullopt;
}

UnitConfig::Application::Action::Arguments UnitConfigSerializer::decodeArguments(const auto &value) {
    return UnitConfig::Application::Action::Arguments(
        value.has_id() ? std::make_optional<std::string>(value.id()) : std::nullopt,
        value.has_content() ? std::make_optional<std::string>(value.content()) : std::nullopt,
        value.has_activation_token() ? std::make_optional<std::string>(value.activation_token()) : std::nullopt
    );
}
}