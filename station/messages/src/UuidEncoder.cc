export module push.messages:UuidEncoder;

import push.common;

namespace push::messages {
class UuidEncoder {
  public:
    UuidEncoder() = delete;

    static void encode(
        const auto &message,
        const Uuid &value
    ) {
        message->set_most_significant_bits(value.mostSignificantBits);
        message->set_least_significant_bits(value.leastSignificantBits);
    }

    [[nodiscard]]
    static Uuid decode(const auto &message) {
        return Uuid(message.most_significant_bits(), message.least_significant_bits());
    }
};
}