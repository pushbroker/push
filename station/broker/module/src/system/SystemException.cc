module;
#include <cerrno>
export module push.broker:system.SystemException;

import std;
import push.common;

namespace push {
using exceptions::Exception;

namespace broker::system {
class SystemException : public Exception {
    std::errc _code;
    std::string _message;

  public:
    explicit SystemException(const std::error_code &errorCode) :
        Exception(errorCode.message()),
        _code(static_cast<std::errc>(errorCode.value())) {
    }

    SystemException() :
        SystemException(std::error_code(errno, std::generic_category())) {
    }

    [[nodiscard]]
    std::errc getCode() const {
        return _code;
    }
};
}
}