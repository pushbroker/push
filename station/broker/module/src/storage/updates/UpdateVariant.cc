export module push.broker:storage.updates.UpdateVariant;
import :storage.updates.ApplicationAddedUpdate;
import :storage.updates.ApplicationRemovedUpdate;

namespace push::broker::storage::updates {
using UpdateVariant = std::variant<ApplicationAddedUpdate, ApplicationRemovedUpdate>;
}