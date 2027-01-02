#include "datBitStream.h"

namespace reiv::rage {
namespace {

struct Stream {
    std::uint8_t* data;
    std::uint32_t base;
    std::int32_t maxBits;
    std::int32_t cursor;
    std::int32_t written;
    std::int32_t read;
    std::uint8_t flags;
};

// El original suma en 32 bits y compara con signo: la suma puede dar la vuelta.
std::int32_t Add(std::int32_t a, std::int32_t b) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(a) + static_cast<std::uint32_t>(b));
}

}  // namespace

bool datBitStream::Write(void* self, std::uint32_t value, std::int32_t numBits) {
    Stream& s = *static_cast<Stream*>(self);
    if (s.flags & 1) return false;
    const std::int32_t cursor = s.cursor;
    if (Add(cursor, numBits) > s.maxBits) return false;
    CopyBitsIn(s.data, value, numBits, Add(static_cast<std::int32_t>(s.base), cursor));
    s.cursor = Add(s.cursor, numBits);
    if (s.cursor > s.written) s.written = s.cursor;
    return true;
}

bool datBitStream::Read(void* self, std::uint32_t* out, std::int32_t numBits) {
    Stream& s = *static_cast<Stream*>(self);
    const std::int32_t limit = s.flags & 1 ? s.maxBits : s.written;
    const std::int32_t cursor = s.cursor;
    if (Add(cursor, numBits) > limit) {
        *out = 0;
        return false;
    }
    std::uint32_t value;
    ExtractBits(s.data, &value, numBits, Add(static_cast<std::int32_t>(s.base), cursor));
    *out = value;
    s.cursor = Add(s.cursor, numBits);
    if (s.cursor > s.read) s.read = s.cursor;
    return true;
}

void datBitStream::CopyBitsIn(std::uint8_t* data, std::uint32_t value, std::int32_t numBits, std::int32_t bitOffset) {
    const std::uint32_t shift = static_cast<std::uint32_t>(bitOffset) & 7;
    // x86 solo usa los 5 bits bajos del desplazamiento.
    const std::uint32_t align = (32u - static_cast<std::uint32_t>(numBits)) & 31;
    std::uint32_t mask = 0xFFFFFFFFu << align;
    value <<= align;
    std::uint8_t* at = data + (bitOffset >> 3);
    *at = static_cast<std::uint8_t>((*at & ~((mask >> 24) >> shift)) | ((value >> 24) >> shift));
    ++at;
    const std::int32_t first = static_cast<std::int32_t>(8 - shift);
    value <<= first;
    mask <<= first;
    if (first >= numBits) return;
    std::uint32_t count = (static_cast<std::uint32_t>(numBits - first - 1) >> 3) + 1;
    do {
        *at = static_cast<std::uint8_t>((*at & ~(mask >> 24)) | (value >> 24));
        ++at;
        value <<= 8;
        mask <<= 8;
    } while (--count);
}

void datBitStream::ExtractBits(const std::uint8_t* data, std::uint32_t* out, std::int32_t numBits,
    std::int32_t bitOffset) {
    const std::uint8_t* at = data + (bitOffset >> 3);
    const std::uint32_t shift = static_cast<std::uint32_t>(bitOffset) & 7;
    std::uint32_t bits = static_cast<std::uint8_t>(*at++ << shift);
    if (numBits > 8) {
        std::uint32_t count = (static_cast<std::uint32_t>(numBits - 9) >> 3) + 1;
        do {
            bits = (bits << 8) | (static_cast<std::uint32_t>(*at++) << shift);
        } while (--count);
    }
    const std::uint32_t last = static_cast<std::uint32_t>(*at) >> (8 - shift);
    const std::uint32_t width = static_cast<std::uint32_t>(numBits);
    *out = (last | bits) >> (((width + 7) & ~7u) - width);
}

}  // namespace reiv::rage
