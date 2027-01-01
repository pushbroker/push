export module push.common:exceptions.Exception;

import std;

namespace push::exceptions {
export class Exception : public std::exception {
    std::string _message;

  public:
    explicit Exception(std::string message);

    template <typename... TArgs>
    explicit Exception(
        const std::format_string<TArgs...> &message,
        TArgs &&...args
    ) :
        _message(std::format(message, std::forward<TArgs>(args)...)) {
    }

    [[nodiscard]]
    const char *what() const noexcept override;
};
}