export module push.messages:InvalidDataException;

import std;
import push.common;

using push::exceptions::Exception;

namespace push::messages {
export class InvalidDataException : public Exception {
  public:
    explicit InvalidDataException(std::string message) :
        Exception(std::move(message)) {
    }

    template <typename... TArgs>
    explicit InvalidDataException(
        const std::format_string<TArgs...> &message,
        TArgs &&...args
    ) :
        Exception(message, std::forward<TArgs>(args)...) {
    }

    template <typename T>
    static InvalidDataException parsingError() {
        return InvalidDataException("Invalid {} message", typeid(T).name());
    }

    template <typename T>
        requires std::is_enum_v<T>
    static InvalidDataException caseNotSet() {
        return InvalidDataException("{} is not set", typeid(T).name());
    }

    template <typename T>
        requires std::is_enum_v<T>
    static InvalidDataException unexpectedCase(const T value) {
        return InvalidDataException(
            "Unknown {} value {}", typeid(T).name(), static_cast<std::underlying_type_t<T>>(value)
        );
    }
};
}