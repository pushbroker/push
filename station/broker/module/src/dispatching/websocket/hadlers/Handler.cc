export module push.broker:dispatching.websocket.handlers.Handler;

import std;
import cppism.logging;
import cppism.stc;

namespace push {
using cppism::logging::Logger;
using cppism::stc::Task;

namespace broker::dispatching::websocket::handlers {
template <typename T>
class Handler {
  public:
    Handler() = default;

    Handler(const Handler &other) = default;

    Handler(Handler &&other) noexcept = default;

    Handler &operator=(const Handler &other) = default;

    Handler &operator=(Handler &&other) noexcept = default;

    virtual ~Handler() = default;

    [[nodiscard]]
    virtual Task<bool> handleAsync(
        std::shared_ptr<T> message,
        Logger logger
    ) = 0;
};
}
}