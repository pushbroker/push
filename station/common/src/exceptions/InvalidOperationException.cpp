module push.common;

namespace push::exceptions {
InvalidOperationException::InvalidOperationException(std::string message) :
    Exception(std::move(message)) {
}
}