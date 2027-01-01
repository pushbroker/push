export module push.common:exceptions.NotImplementedException;
import :exceptions.Exception;

namespace push::exceptions {
export class NotImplementedException : public Exception {
  public:
    explicit NotImplementedException(std::string message);

    template <typename... TArgs>
    explicit NotImplementedException(
        const std::format_string<TArgs...> &message,
        TArgs &&...args
    ) :
        Exception(message, std::forward<TArgs>(args)...) {
    }
};
}