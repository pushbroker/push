export module push.common:Buffer;

import std;

namespace push {
export class Buffer {
    std::vector<std::byte> _inner;

  public:
    Buffer();

    explicit Buffer(std::size_t size);

    Buffer(const Buffer &other);

    Buffer(
        const Buffer &other,
        std::size_t offset
    );

    Buffer(Buffer &&other) noexcept;

    explicit Buffer(std::vector<std::byte> buffer);

    explicit Buffer(std::string_view buffer);

    explicit Buffer(const std::span<const std::byte> &buffer);

    template <typename T>
        requires(sizeof(T) == sizeof(std::byte))
    Buffer(std::initializer_list<T> content) :
        _inner(
            content |
            std::views::transform([](T t) -> std::byte {
                return static_cast<std::byte>(t);
            }) |
            std::ranges::to<std::vector>()
        ) {
    }

    Buffer &operator=(const Buffer &other);

    Buffer &operator=(Buffer &&other) noexcept;

    [[nodiscard]]
    bool operator==(const Buffer &) const;

    virtual ~Buffer();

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
    std::string_view asStringView() const;

    [[nodiscard]]
    std::size_t size() const;

    void resize(std::size_t size);
};
}