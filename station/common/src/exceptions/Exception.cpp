module push.common;

namespace push::exceptions {
Exception::Exception(std::string message) :
    _message(std::move(message)) {
}

[[nodiscard]]
const char *Exception::what() const noexcept {
    return _message.c_str();
}
}