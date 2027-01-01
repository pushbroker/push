export module push.broker:storage.updates.ApplicationAddedUpdate;
import :storage.updates.StorageUpdate;

namespace push::broker::storage::updates {
struct ApplicationAddedUpdate : public StorageUpdate {
    ApplicationAddedUpdate(
        std::string project,
        std::string application
    ) :
        StorageUpdate(std::move(project), std::move(application)) {
    }
};
}