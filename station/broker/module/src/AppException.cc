export module push.broker:AppException;

import std;
import push.common;

namespace push {
using exceptions::Exception;

namespace broker {
export class AppException : public Exception {
  public:
    explicit AppException(std::string message) :
        Exception(std::move(message)) {
    }

    template <typename... TArgs>
    explicit AppException(
        const std::format_string<TArgs...> &message,
        TArgs &&...args
    ) :
        Exception(message, std::forward<TArgs>(args)...) {
    }
};
}
}