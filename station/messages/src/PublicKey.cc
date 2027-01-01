module;
#include "primitives.pb.h"
export module push.messages:PublicKey;
import :InvalidDataException;

namespace push::messages {
export struct PublicKey {
    static constexpr std::size_t KeySize = 32;

    ArrayBuffer<KeySize> content;

    explicit PublicKey(ArrayBuffer<KeySize> content) :
        content(std::move(content)) {
    }

    explicit PublicKey(std::string_view view) :
        content() {
        if (view.size() != KeySize)
            throw std::invalid_argument(std::format("Expected key size {} but {}", KeySize, view.size()));
        std::ranges::copy(view, content.data<char>());
    }
};
}