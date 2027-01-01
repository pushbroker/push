module;
#include <poll.h>
export module push.broker:system.PollUnitEngine;
import :system.PollUnit;
import :system.SystemException;

import cppism.stc;

namespace push {
using cppism::stc::CancellationException;
using cppism::stc::Task;
using cppism::stc::awaitables::SuspendedAwaitable;
using cppism::stc::misc::CallbackHandle;
using cppism::stc::units::UnitEngine;

namespace broker::system {
export class PollUnitEngine : public UnitEngine, public PollUnit {
    std::map<int, std::shared_ptr<CallbackHandle<int>>> _handles;
    std::chrono::milliseconds _timeout;

  public:
    explicit PollUnitEngine(const std::chrono::milliseconds timeout) :
        _handles(),
        _timeout(timeout) {
    }

    [[nodiscard]]
    bool tick() override {
        if (_handles.empty())
            return false;
        std::vector<pollfd> descriptors;
        descriptors.reserve(_handles.size());
        std::ranges::transform(_handles, std::back_inserter(descriptors), [](const auto &pair) -> pollfd {
            return pollfd(pair.first, POLLIN, 0);
        });
        const int pollResult(poll(descriptors.data(), descriptors.size(), Cast::Long::toInt(_timeout.count())));
        if (pollResult == 0)
            return false;
        if (pollResult < 0) {
            try {
                throw SystemException();
            } catch (const SystemException &e) {
                if (e.getCode() == std::errc::interrupted)
                    return true;
                throw;
            }
        }
        for (const pollfd &pollDescriptor : descriptors) {
            if (pollDescriptor.revents != 0) {
                const auto node(_handles.extract(pollDescriptor.fd));
                node.mapped()->resume(pollDescriptor.revents);
            }
        }
        return true;
    }

    void close() override {
        UnitEngine::close();
        for (const auto &callbackHandle : _handles | std::views::values)
            callbackHandle->resumeWithError(std::make_exception_ptr(CancellationException()));
    }

    [[nodiscard]]
    Task<int> await(int descriptor) override {
        ensureActive();
        const std::shared_ptr<CallbackHandle<int>> handle(std::make_shared<CallbackHandle<int>>());
        _handles.emplace(descriptor, handle);
        co_return co_await SuspendedAwaitable<int>(handle);
    }
};
}
}