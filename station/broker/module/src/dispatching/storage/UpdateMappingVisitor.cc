export module push.broker:dispatching.storage.UpdateMappingVisitor;
import :storage.updates.UpdateVariant;

import push.messages;

namespace push {
using messages::session::SessionClientAddApplicationRequest;
using messages::session::SessionClientMessage;
using messages::session::SessionClientRemoveApplicationRequest;

namespace broker {
using storage::updates::ApplicationAddedUpdate;
using storage::updates::ApplicationRemovedUpdate;

namespace dispatching::storage {
struct UpdateMappingVisitor {
    static std::shared_ptr<SessionClientMessage> operator()(const ApplicationAddedUpdate &update) {
        return std::make_shared<SessionClientAddApplicationRequest>(update.project, update.application);
    }

    static std::shared_ptr<SessionClientMessage> operator()(const ApplicationRemovedUpdate &update) {
        return std::make_shared<SessionClientRemoveApplicationRequest>(update.project, update.application);
    }
};
}
}
}