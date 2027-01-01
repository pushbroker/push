module push.common;

namespace push {
using exceptions::Exception;

Uuid::Uuid(
    const std::uint64_t mostSignificantBits,
    const std::uint64_t leastSignificantBits
) :
    mostSignificantBits(mostSignificantBits),
    leastSignificantBits(leastSignificantBits) {
}

Uuid::Uuid(const Uuid &other) = default;

Uuid::Uuid(Uuid &&other) noexcept = default;

Uuid &Uuid::operator=(const Uuid &other) = default;

Uuid &Uuid::operator=(Uuid &&other) noexcept = default;

bool Uuid::operator==(const Uuid &other) const = default;

Uuid::~Uuid() = default;

Uuid Uuid::nil() {
    return Uuid(0UL, 0UL);
}

Uuid Uuid::generateV7() {
    static std::random_device randomDevice;
    static std::mt19937_64 generator(randomDevice());
    static std::uniform_int_distribution<std::uint64_t> distribution;

    const std::chrono::milliseconds sinceEpoch(
        std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch())
    );
    std::uint64_t mostSignificantBits(
        (sinceEpoch.count() << 16) | (0x7000 | ((distribution(generator) >> 48) & 0x0FFF))
    );
    std::uint64_t leastSignificantBits(0x8000000000000000ULL | (distribution(generator) & 0x3FFFFFFFFFFFFFFFULL));
    return Uuid(mostSignificantBits, leastSignificantBits);
}

Uuid Uuid::parse(const std::string_view string) {
    std::uint64_t mostSignificantBits(0);
    std::uint64_t leastSignificantBits(0);
    std::size_t pos(0);
    for (const char c : string) {
        if (c == '-')
            continue;
        const std::uint64_t current(hexToDec(c) << (60 - pos * 4));
        if (pos < 16)
            mostSignificantBits |= current;
        else if (pos < 32)
            leastSignificantBits |= current;
        pos++;
    }
    if (pos != 32)
        throw Exception("Invalid UUID length");
    return Uuid(mostSignificantBits, leastSignificantBits);
}

std::uint64_t Uuid::hexToDec(const char hex) {
    if (hex >= '0' && hex <= '9')
        return hex - '0';
    if (hex >= 'A' && hex <= 'F')
        return hex - 'A' + 10;
    if (hex >= 'a' && hex <= 'f')
        return hex - 'a' + 10;
    throw Exception("Invalid UUID symbol");
}
}