export module push.common:exceptions.InvalidOperationException;
import :exceptions.Exception;

namespace push::exceptions {
export class InvalidOperationException : public Exception {
  public:
    explicit InvalidOperationException(std::string message);

    template <typename... TArgs>
    explicit InvalidOperationException(
        const std::format_string<TArgs...> &message,
        TArgs &&...args
    ) :
        Exception(message, std::forward<TArgs>(args)...) {
    }
};
}