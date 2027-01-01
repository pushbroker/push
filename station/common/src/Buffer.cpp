module push.common;

namespace push {
Buffer::Buffer() :
    _inner() {
}

Buffer::Buffer(const std::size_t size) :
    _inner(size) {
}

Buffer::Buffer(const Buffer &other) = default;

Buffer::Buffer(
    const Buffer &buffer,
    const std::size_t offset
) :
    _inner(buffer._inner.begin() + Cast::ULong::toLong(offset), buffer._inner.end()) {
}

Buffer::Buffer(Buffer &&other) noexcept = default;

Buffer::Buffer(std::vector<std::byte> buffer) :
    _inner(std::move(buffer)) {
}

Buffer::Buffer(const std::string_view buffer) :
    Buffer(std::as_bytes(std::span(buffer))) {
}

Buffer::Buffer(const std::span<const std::byte> &buffer) :
    _inner(buffer.begin(), buffer.end()) {
}

Buffer &Buffer::operator=(Buffer &&other) noexcept = default;

Buffer &Buffer::operator=(const Buffer &other) = default;

bool Buffer::operator==(const Buffer &) const = default;

Buffer::~Buffer() = default;

std::string_view Buffer::asStringView() const {
    return std::string_view(data<const char>(), _inner.size());
}

std::size_t Buffer::size() const {
    return _inner.size();
}

void Buffer::resize(const std::size_t size) {
    _inner.resize(size);
}
}