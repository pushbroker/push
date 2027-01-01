export module push.broker:storage.updates.StorageUpdate;

import std;

namespace push::broker::storage::updates {
struct StorageUpdate {
    std::string project;
    std::string application;

    StorageUpdate(
        std::string project,
        std::string application
    ) :
        project(std::move(project)),
        application(std::move(application)) {
    }

    virtual ~StorageUpdate() = default;
};
}