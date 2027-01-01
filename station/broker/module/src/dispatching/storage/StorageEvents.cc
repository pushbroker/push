export module push.broker:dispatching.storage.StorageEvents;
import :dispatching.storage.UpdateMappingVisitor;
import :storage.Storage;
import :system.PollUnit;
import :upstream.PeerClient;

import cppism.stc;

namespace push {
using cppism::stc::Stc;
using cppism::stc::Task;

namespace broker {
using system::PollUnit;
using upstream::PeerClient;

namespace dispatching::storage {
export class StorageEvents {
    std::shared_ptr<PeerClient> _peerClient;
    std::shared_ptr<Storage> _storage;

  public:
    StorageEvents(
        std::shared_ptr<PeerClient> peerClient,
        std::shared_ptr<Storage> storage
    ) :
        _peerClient(std::move(peerClient)),
        _storage(std::move(storage)) {
    }

    [[nodiscard]]
    Task<> dispatch() const {
        const std::shared_ptr<PollUnit> pollUnit(co_await Stc::unit<PollUnit>());
        const int inotifyDescriptor(_storage->getInotifyDescriptor());
        while (true) {
            const int _(co_await pollUnit->await(inotifyDescriptor));
            for (const UpdateVariant &update : _storage->getUpdates()) {
                static constexpr UpdateMappingVisitor visitor{};
                const std::shared_ptr<SessionClientMessage> sessionClientMessage(std::visit(visitor, update));
                if (sessionClientMessage != nullptr)
                    _peerClient->send(sessionClientMessage);
            }
        }
    }
};
}
}
}