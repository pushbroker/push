export module push.messages:MessageEncoder;
import :InvalidDataException;

import push.common;

using push::exceptions::Exception;

namespace push::messages {
struct MessageEncoder {
    MessageEncoder() = delete;

  protected:
    static Buffer serialize(const auto &message) {
        const std::size_t size(message.ByteSizeLong());
        Buffer buffer(size);
        if (size > 0 && !message.SerializeToArray(buffer.data(), buffer.size())) {
            throw Exception("Failed to serialize protobuf message");
        }
        return buffer;
    }

    template <typename T>
    static T deserialize(const Buffer &buffer) {
        T message;
        if (!message.ParseFromArray(buffer.data(), Cast::ULong::toInt(buffer.size())))
            throw InvalidDataException::parsingError<T>();
        return message;
    }
};
}