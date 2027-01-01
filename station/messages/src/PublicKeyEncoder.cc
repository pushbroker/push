export module push.messages:PublicKeyEncoder;
import :PublicKey;

namespace push::messages {
class PublicKeyEncoder {
  public:
    PublicKeyEncoder() = delete;

    static void encode(
        const auto &message,
        const PublicKey &value
    ) {
        message->set_content(value.content.asStringView());
    }
};
}