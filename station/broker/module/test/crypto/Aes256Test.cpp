#include <gtest/gtest.h>

import std;
import push.broker;
import push.common;
import push.messages;

using push::ArrayBuffer;
using push::Buffer;
using push::broker::crypto::aes::Aes256;
using push::broker::crypto::aes::Aes256Key;
using push::messages::Cryptogram;

namespace {
class Aes256Test : public testing::Test {
  public:
    Buffer original = [] -> Buffer {
        constexpr std::string_view text("The quick brown fox jumps over the lazy dog");
        return Buffer(text);
    }();

    Buffer encrypted = [] -> Buffer {
        constexpr std::string_view hexString(
            "136ab33bb490ab78e661f5f9de9e164de5b9ff149a0e320c4b478af3781"
            "b20c669758e90cebb6bb810cb189ea9850d553fd2485ad3e6a6742dd65c"
        );
        std::vector<std::byte> bytes;
        for (unsigned int i = 0; i < hexString.size(); i += 2) {
            const std::string byteString = std::string(hexString.substr(i, 2));
            const std::byte byte(static_cast<std::byte>(std::strtol(byteString.c_str(), nullptr, 16)));
            bytes.push_back(byte);
        }
        return Buffer(bytes);
    }();

    Aes256 aes256 = [] -> Aes256 {
        ArrayBuffer<Aes256Key::keySize> aes256KeyContent{};
        std::ranges::transform(
            std::views::iota(0U, aes256KeyContent.size()), aes256KeyContent.data(), [](int i) -> std::byte {
                return static_cast<std::byte>(i);
            }
        );
        const Aes256Key aes256Key(aes256KeyContent);
        return Aes256(aes256Key);
    }();

    Buffer iv = [] -> Buffer {
        Buffer iv(12);
        std::ranges::transform(std::views::iota(0U, iv.size()), iv.data(), [](int i) -> std::byte {
            return static_cast<std::byte>(i);
        });
        return iv;
    }();

    Cryptogram cryptogram = Cryptogram(encrypted, iv);
};
}

TEST_F(
    Aes256Test,
    Encrypt
) {
    ASSERT_EQ(aes256.encrypt(original, iv).payload, encrypted);
}

TEST_F(
    Aes256Test,
    Decrypt
) {
    ASSERT_EQ(aes256.decrypt(cryptogram), original);
}

TEST_F(
    Aes256Test,
    Reuse
) {
    ASSERT_EQ(aes256.encrypt(original, iv), aes256.encrypt(original, iv));
    ASSERT_EQ(aes256.decrypt(cryptogram), aes256.decrypt(cryptogram));
}