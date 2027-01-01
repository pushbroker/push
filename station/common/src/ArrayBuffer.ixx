export module push.common:ArrayBuffer;

import std;

namespace push {
export template <std::size_t Size>
class ArrayBuffer {
    std::array<std::byte, Size> _inner;

  public:
    ArrayBuffer() :
        _inner() {
    }

    ArrayBuffer(const ArrayBuffer &other) = default;

    ArrayBuffer(ArrayBuffer &&other) noexcept = default;

    ArrayBuffer &operator=(const ArrayBuffer &other) = default;

    ArrayBuffer &operator=(ArrayBuffer &&other) noexcept = default;

    virtual ~ArrayBuffer() = default;

    template <typename T = std::byte>
        requires(sizeof(T) == sizeof(std::byte))
    [[nodiscard]]
    T *data() {
        return reinterpret_cast<T *>(_inner.data());
    }

    template <typename T = std::byte>
        requires(sizeof(T) == sizeof(std::byte))
    [[nodiscard]]
    const T *data() const {
        return reinterpret_cast<const T *>(_inner.data());
    }

    template <typename T = std::byte>
    [[nodiscard]]
    T *data(const std::size_t offset) {
        return data<T>() + offset;
    }

    template <typename T = std::byte>
    [[nodiscard]]
    const T *data(const std::size_t offset) const {
        return data<T>() + offset;
    }

    [[nodiscard]]
    std::string_view asStringView() const {
        return std::string_view(data<const char>(), size());
    }

    [[nodiscard]]
    std::size_t size() const {
        return _inner.size();
    }
};
}