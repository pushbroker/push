export module push.broker:settings.units.UnitConfig;

import std;

namespace push::broker::settings::units {
struct UnitConfig {
    struct Application {
        struct Action {
            struct Arguments {
                std::optional<std::string> id;
                std::optional<std::string> content;
                std::optional<std::string> activationToken;

                Arguments(
                    std::optional<std::string> id,
                    std::optional<std::string> content,
                    std::optional<std::string> activationToken
                ) :
                    id(std::move(id)),
                    content(std::move(content)),
                    activationToken(std::move(activationToken)) {
                }
            };

            std::string command;
            Arguments arguments;

            Action(
                std::string command,
                Arguments arguments
            ) :
                command(std::move(command)),
                arguments(std::move(arguments)) {
            }
        };

        std::string name;
        std::optional<Action> action;

        Application(
            std::string name,
            std::optional<Action> action
        ) :
            name(std::move(name)),
            action(std::move(action)) {
        }
    };

    std::optional<Application> application;

    explicit UnitConfig(std::optional<Application> application) :
        application(std::move(application)) {
    }
};
}