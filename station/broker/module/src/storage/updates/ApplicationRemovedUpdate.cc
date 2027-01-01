export module push.broker:storage.updates.ApplicationRemovedUpdate;
import :storage.updates.StorageUpdate;

namespace push::broker::storage::updates {
struct ApplicationRemovedUpdate : public StorageUpdate {
    ApplicationRemovedUpdate(
        std::string project,
        std::string application
    ) :
        StorageUpdate(std::move(project), std::move(application)) {
    }
};
}