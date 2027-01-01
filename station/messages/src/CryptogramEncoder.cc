export module push.messages:CryptogramEncoder;
import :Cryptogram;

namespace push::messages {
class CryptogramEncoder {
  public:
    CryptogramEncoder() = delete;

    static void encode(
        const auto &message,
        const Cryptogram &value
    ) {
        message->set_payload(value.payload.asStringView());
        message->set_iv(value.iv.asStringView());
    }

    [[nodiscard]]
    static Cryptogram decode(const auto &message) {
        return Cryptogram(Buffer(message.payload()), Buffer(message.iv()));
    }
};
}