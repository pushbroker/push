export module push.broker:system.TickUnitEngine;
import :system.TickUnit;

import cppism.stc;

namespace push {
using cppism::stc::awaitables::SuspendedAwaitable;
using cppism::stc::misc::CallbackHandle;
using cppism::stc::units::UnitEngine;

namespace broker::system {
export class TickUnitEngine : public UnitEngine, public TickUnit {
    std::queue<std::shared_ptr<CallbackHandle<bool>>> _handles;

  public:
    TickUnitEngine() :
        _handles() {
    }

    [[nodiscard]]
    bool tick() override {
        std::queue<std::shared_ptr<CallbackHandle<bool>>> generation{};
        generation.swap(_handles);
        while (!generation.empty()) {
            generation.front()->resume(isActive());
            generation.pop();
        }
        return false;
    }

    [[nodiscard]]
    Task<bool> await() override {
        ensureActive();
        const std::shared_ptr<CallbackHandle<bool>> &callbackHandle(
            _handles.emplace(std::make_shared<CallbackHandle<bool>>())
        );
        co_return co_await SuspendedAwaitable<bool>(callbackHandle);
    }
};
}
}