export module push.broker:net.HttpStatusCode;

import std;

namespace push::broker::net {
enum class HttpStatusCode : std::uint16_t {
    Ok = 200,
    Created = 201,
    NoContent = 204,
    Conflict = 409,
    IamTeapot = 418,
};
}

template <>
struct std::formatter<push::broker::net::HttpStatusCode, char> {
    [[nodiscard]]
    constexpr static auto parse(const std::format_parse_context &ctx) {
        return ctx.begin();
    }

    [[nodiscard]]
    auto format(
        const push::broker::net::HttpStatusCode &value,
        auto &ctx
    ) const {
        std::string_view name;
        switch (value) {
            case push::broker::net::HttpStatusCode::Ok:
                name = "OK";
                break;
            case push::broker::net::HttpStatusCode::Created:
                name = "Created";
                break;
            case push::broker::net::HttpStatusCode::NoContent:
                name = "No content";
                break;
            case push::broker::net::HttpStatusCode::Conflict:
                name = "Conflict";
                break;
            case push::broker::net::HttpStatusCode::IamTeapot:
                name = "I'm a teapot";
                break;
        }
        return std::format_to(ctx.out(), "{} ({})", name, std::to_underlying(value));
    }
};