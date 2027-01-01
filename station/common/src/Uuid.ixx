export module push.common:Uuid;

import std;

namespace push {
export struct Uuid {
    std::uint64_t mostSignificantBits;
    std::uint64_t leastSignificantBits;

    Uuid(
        std::uint64_t mostSignificantBits,
        std::uint64_t leastSignificantBits
    );

    Uuid(const Uuid &other);

    Uuid(Uuid &&other) noexcept;

    Uuid &operator=(const Uuid &other);

    Uuid &operator=(Uuid &&other) noexcept;

    bool operator==(const Uuid &other) const;

    ~Uuid();

    static Uuid nil();

    static Uuid generateV7();

    static Uuid parse(std::string_view string);

  private:
    static std::uint64_t hexToDec(char hex);
};
}

template <>
struct std::formatter<push::Uuid, char> {
    [[nodiscard]]
    constexpr auto parse(const std::format_parse_context &ctx) {
        return ctx.begin();
    }

    [[nodiscard]]
    auto format(
        const push::Uuid &value,
        auto &ctx
    ) const {
        return std::format_to(
            ctx.out(),
            "{:08x}-{:04x}-{:04x}-{:04x}-{:012x}",
            (value.mostSignificantBits >> 32) & 0xFFFFFFFF,
            (value.mostSignificantBits >> 16) & 0xFFFF,
            value.mostSignificantBits & 0xFFFF,
            (value.leastSignificantBits >> 48) & 0xFFFF,
            value.leastSignificantBits & 0xFFFFFFFFFFFFULL
        );
    }
};