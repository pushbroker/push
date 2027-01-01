module push.common;

namespace push::exceptions {
NotImplementedException::NotImplementedException(std::string message) :
    Exception(std::move(message)) {
}
}