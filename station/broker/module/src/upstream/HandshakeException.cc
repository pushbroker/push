export module push.broker:upstream.HandshakeException;

import std;
import push.common;

namespace push {
using exceptions::Exception;

namespace broker::upstream {
class HandshakeException : public Exception {
  public:
    enum class Reason : std::uint8_t {
        Timeout,
        TryAgain,
        InvalidSession,
        InvalidErrorCode,
        InvalidResponse,
    };

  private:
    Reason _reason;

  public:
    explicit HandshakeException(const Reason reason) :
        Exception(std::string(getMessage(reason))),
        _reason(reason) {
    }

    [[nodiscard]]
    Reason getReason() const {
        return _reason;
    }

  private:
    [[nodiscard]]
    static constexpr std::string_view getMessage(Reason reason) {
        switch (reason) {
            case Reason::Timeout:
                return "Timeout";
            case Reason::TryAgain:
                return "TryAgain";
            case Reason::InvalidSession:
                return "InvalidSession";
            case Reason::InvalidErrorCode:
                return "InvalidErrorCode";
            case Reason::InvalidResponse:
                return "InvalidResponseMessage";
        }
        return "Unknown";
    }
};
}
}