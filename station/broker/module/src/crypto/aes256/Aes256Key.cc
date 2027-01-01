export module push.broker:crypto.aes.Aes256Key;

import std;
import push.common;

namespace push::broker::crypto::aes {
export class Aes256Key {
  public:
    static constexpr std::size_t keySize = 32;

    const ArrayBuffer<keySize> content;

    explicit Aes256Key(const ArrayBuffer<keySize> &content) :
        content(content) {
    }
};
}