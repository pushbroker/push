export module push.messages:NotificationMessage;

import std;
import push.common;

namespace push::messages {
export struct NotificationMessage {
    struct Scope {
        std::string project;
        std::string application;
        std::optional<std::string> instance;

        Scope(
            std::string project,
            std::string application,
            std::optional<std::string> instance
        ) :
            project(std::move(project)),
            application(std::move(application)),
            instance(std::move(instance)) {
        }
    };

    Uuid id;
    Scope scope;
    std::string content;

    NotificationMessage(
        Uuid id,
        Scope scope,
        std::string content
    ) :
        id(std::move(id)),
        scope(std::move(scope)),
        content(std::move(content)) {
    }

    virtual ~NotificationMessage() = default;
};
}