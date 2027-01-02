#include "rage/base/src/file/fiStream.h"
#include <cstring>
#include "core/GameAbi.h"

namespace reiv { namespace rage {
namespace {
using TransferFunction = std::int32_t(__thiscall*)(void*, void*, void*, std::int32_t);
using SeekFunction = std::int32_t(__thiscall*)(void*, void*, std::uint32_t, std::uint32_t);
using FlushFunction = std::int32_t(__thiscall*)(void*, void*);
constexpr unsigned kRead = 0x14 / 4, kWrite = 0x20 / 4, kSeek = 0x24 / 4, kFlush = 0x34 / 4;

void* Device(const void* self) { return abi::Pointer(abi::Read32(self, 0x00)); }
void* Handle(const void* self) { return abi::Pointer(abi::Read32(self, 0x04)); }
std::uint8_t* Buffer(const void* self, std::uint32_t offset) {
    return static_cast<std::uint8_t*>(abi::Pointer(abi::Read32(self, 0x08) + offset));
}
std::uint32_t Position(const void* self) { return abi::Read32(self, 0x0C); }
std::uint32_t Cursor(const void* self) { return abi::Read32(self, 0x10); }
std::uint32_t Length(const void* self) { return abi::Read32(self, 0x14); }
std::uint32_t Capacity(const void* self) { return abi::Read32(self, 0x18); }
void Advance(void* self, std::uint32_t bytes) { abi::Write32(self, 0x0C, Position(self) + bytes); }
void Discard(void* self) {
    abi::Write32(self, 0x10, 0);
    abi::Write32(self, 0x14, 0);
}
}  // namespace

std::int32_t fiStream::Read(void* self, void* destination, std::int32_t size) {
    std::uint8_t* out = static_cast<std::uint8_t*>(destination);
    std::int32_t copied = 0;
    if (!Length(self) && Cursor(self) && Flush(self) < 0) return -1;
    if (size > static_cast<std::int32_t>(Length(self) - Cursor(self))) {
        if (Length(self) != Cursor(self)) {
            // Lo que queda en el búfer.
            std::memcpy(out, Buffer(self, Cursor(self)), Length(self) - Cursor(self));
            const std::uint32_t length = Length(self);
            const std::uint32_t rest = length - Cursor(self);
            copied = static_cast<std::int32_t>(rest);
            out += copied;
            size = static_cast<std::int32_t>(static_cast<std::uint32_t>(size) - rest);
            abi::Write32(self, 0x10, length);
        }
        Advance(self, Cursor(self));
        void* const device = Device(self);
        const std::int32_t capacity = static_cast<std::int32_t>(Capacity(self));
        const auto read = reinterpret_cast<TransferFunction>(abi::Slot(device, kRead));
        if (size >= capacity) {
            const std::int32_t result = read(device, Handle(self), out, size);
            Discard(self);
            if (result < 0) return -1;
            Advance(self, static_cast<std::uint32_t>(result));
            return result + copied;
        }
        const std::int32_t result = read(device, Handle(self), Buffer(self, 0), capacity);
        abi::Write32(self, 0x14, static_cast<std::uint32_t>(result));
        abi::Write32(self, 0x10, 0);
        if (result < 0) {
            Discard(self);
            return -1;
        }
    }
    const std::int32_t available = static_cast<std::int32_t>(Length(self) - Cursor(self));
    if (size > available) size = available;
    std::memcpy(out, Buffer(self, Cursor(self)), static_cast<std::size_t>(size));
    abi::Write32(self, 0x10, Cursor(self) + static_cast<std::uint32_t>(size));
    return copied + size;
}

std::int32_t fiStream::Write(void* self, const void* source, std::int32_t size) {
    const std::int32_t requested = size;
    const std::uint8_t* in = static_cast<const std::uint8_t*>(source);
    if (Length(self) && Flush(self) < 0) return -1;
    if (size >= static_cast<std::int32_t>(Capacity(self))) {
        // No cabe en el búfer: se vacía y se escribe directamente. El cursor no cambia.
        if (Flush(self) < 0) return -1;
        void* const device = Device(self);
        const auto write = reinterpret_cast<TransferFunction>(abi::Slot(device, kWrite));
        const std::int32_t result = write(device, Handle(self), const_cast<void*>(source), size);
        if (result < 0) return -1;
        Advance(self, static_cast<std::uint32_t>(result));
        return result;
    }
    const std::int32_t room = static_cast<std::int32_t>(Capacity(self) - Cursor(self));
    if (size >= room) {
        std::memcpy(Buffer(self, Cursor(self)), in, static_cast<std::size_t>(room));
        const std::uint32_t capacity = Capacity(self);
        const std::uint32_t taken = capacity - Cursor(self);
        abi::Write32(self, 0x10, capacity);
        in += static_cast<std::int32_t>(taken);
        size = static_cast<std::int32_t>(static_cast<std::uint32_t>(size) - taken);
        if (Flush(self) < 0) return -1;
    }
    std::memcpy(Buffer(self, Cursor(self)), in, static_cast<std::size_t>(size));
    abi::Write32(self, 0x10, Cursor(self) + static_cast<std::uint32_t>(size));
    return requested;
}

std::int32_t fiStream::Flush(void* self) {
    if (Length(self)) {
        if (Length(self) != Cursor(self)) {
            void* const device = Device(self);
            const auto seek = reinterpret_cast<SeekFunction>(abi::Slot(device, kSeek));
            seek(device, Handle(self), Position(self) + Cursor(self), 0);
        }
    } else if (Cursor(self)) {
        WriteAll(Device(self), Handle(self), Buffer(self, 0), static_cast<std::int32_t>(Cursor(self)));
    }
    Advance(self, Cursor(self));
    void* const device = Device(self);
    void* const handle = Handle(self);
    Discard(self);
    return reinterpret_cast<FlushFunction>(abi::Slot(device, kFlush))(device, handle);
}

bool fiStream::WriteAll(void* device, void* handle, const void* buffer, std::int32_t length) {
    std::uint8_t* const bytes = static_cast<std::uint8_t*>(const_cast<void*>(buffer));
    std::int32_t done = 0;
    if (length > 0) {
        do {
            const auto write = reinterpret_cast<TransferFunction>(abi::Slot(device, kWrite));
            const std::int32_t result = write(device, handle, bytes + done, length - done);
            if (result < 0) return false;
            done += result;
        } while (done < length);
    }
    return true;
}
} }
