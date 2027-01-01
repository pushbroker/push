export module push.common:Cast;

import std;

namespace push {
export struct Cast {
    Cast() = delete;

    struct Int {
        Int() = delete;

        static std::uint64_t toULong(std::same_as<std::int32_t> auto value) {
            if (value < 0)
                throw std::bad_cast();
            return static_cast<std::uint64_t>(value);
        }
    };

    struct Long {
        Long() = delete;

        static std::uint16_t toUShort(std::same_as<std::int64_t> auto value) {
            if (value < 0 || value > std::numeric_limits<std::uint16_t>::max())
                throw std::bad_cast();
            return static_cast<std::uint16_t>(value);
        }

        static std::int32_t toInt(std::same_as<std::int64_t> auto value) {
            if (value < std::numeric_limits<std::int32_t>::min() || value > std::numeric_limits<std::int32_t>::max())
                throw std::bad_cast();
            return static_cast<std::int32_t>(value);
        }

        static std::uint64_t toULong(std::same_as<std::int64_t> auto value) {
            if (value < 0)
                throw std::bad_cast();
            return static_cast<std::uint64_t>(value);
        }
    };

    struct ULong {
        ULong() = delete;

        static std::int32_t toInt(std::same_as<std::uint64_t> auto value) {
            if (value > std::numeric_limits<std::int32_t>::max())
                throw std::bad_cast();
            return static_cast<std::int32_t>(value);
        }

        static std::int64_t toLong(std::same_as<std::uint64_t> auto value) {
            if (value > std::numeric_limits<std::int64_t>::max())
                throw std::bad_cast();
            return static_cast<std::int64_t>(value);
        }
    };

    template <typename T>
        requires std::is_enum_v<T>
    static std::optional<T> toEnum(std::underlying_type_t<T> value) {
        constexpr static std::span<const std::meta::info> members =
            std::define_static_array(std::meta::enumerators_of(^^T));
        template for (constexpr const std::meta::info &member : members) {
            if (value == std::to_underlying([:member:])) {
                return [:member:];
            }
        }
        return std::nullopt;
    }
};
}