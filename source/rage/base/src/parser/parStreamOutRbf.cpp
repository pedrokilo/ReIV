#include "rage/base/src/parser/parStreamOutRbf.h"

#include <cstring>

namespace reiv { namespace rage {
namespace {

using Deps = parStreamOutRbfDependencies;
using abi::Read8;
using abi::Read16;
using abi::Read32;

void* Stream(const void* self) { return abi::Pointer(Read32(self, 4)); }

// Siempre relee el flujo de +0x04.
void Write(const void* self, const void* data, std::uint32_t size, const Deps& deps) {
    deps.write005B5180(Stream(self), nullptr, data, static_cast<int>(size));
}

const char* Text(const void* base, std::size_t offset) {
    return static_cast<const char*>(abi::Pointer(Read32(base, offset)));
}

// fiStream: vacía el buffer y mueve la posición (+0x00 dispositivo, +0x04 manejador,
// +0x0C posición del buffer); ranura 9 del dispositivo = mover.
void Seek(void* stream, std::uint32_t position, const Deps& deps) {
    if (deps.flush005B52F0(stream, nullptr) < 0) return;
    void* const device = abi::Pointer(Read32(stream, 0));
    const std::uint32_t handle = Read32(stream, 4);
    abi::Write32(stream, 0x0C, position);
    reinterpret_cast<int(__fastcall*)(void*, void*, std::uint32_t, std::uint32_t, int)>(
        abi::Slot(device, 9))(device, nullptr, handle, position, 0);
}

void VirtualNodeCall(void* self, unsigned slot, const void* node) {
    reinterpret_cast<void(__fastcall*)(void*, void*, const void*)>(abi::Slot(self, slot))(self, nullptr, node);
}

}  // namespace

void* parStreamOutRbf::Create(void* stream, const Deps& deps) {
    void* const self = abi::Allocate(deps.threadSlots(deps.context), 0x28, 0x10, 0);
    if (!self) return nullptr;
    abi::Write32(self, 0x0C, 0);
    abi::Write32(self, 0x10, 0);
    abi::Write8(self, 0x14, 0);
    abi::Write32(self, 0x18, 0);
    abi::Write32(self, 4, abi::Address(stream));
    abi::Write32(self, 0, deps.vtable00EBA3D8);
    abi::Write16(self, 0x22, 0);
    abi::Write16(self, 0x20, 0);
    abi::Write32(self, 0x1C, 0);
    abi::Write8(self, 0x27, 0);
    return self;
}

void* parStreamOutRbf::ScalarDeletingDestructor(void* self, std::uint32_t flags, const Deps& deps) {
    abi::Write32(self, 0, deps.vtable00EBA3D8);
    deps.destroyMap0051F8B0(static_cast<std::uint8_t*>(self) + 0x1C);
    abi::Write32(self, 0, deps.vtable00EB9EA4);
    if (flags & 1) abi::Free(deps.threadSlots(deps.context), self);
    return self;
}

void parStreamOutRbf::WriteHeader(void* self, const Deps& deps) {
    Write(self, "RBF0", 4, deps);
}

void parStreamOutRbf::WriteComment(void* self, const char* text, const Deps& deps) {
    FlushData(self, deps);
    const std::uint32_t length = static_cast<std::uint32_t>(std::strlen(text));
    const std::uint16_t marker = 0xFFFC;
    Write(self, &marker, 2, deps);
    Write(self, &length, 4, deps);
    Write(self, text, length, deps);
}

void parStreamOutRbf::FlushData(void* self, const Deps& deps) {
    if (!Read8(self, 0x14)) return;
    const std::uint32_t position = Read32(self, 0x10);
    void* stream = Stream(self);
    const std::uint32_t end = Read32(stream, 0x10) + Read32(stream, 0x0C);
    Seek(stream, position, deps);
    Write(self, static_cast<std::uint8_t*>(self) + 0x18, 4, deps);
    Seek(Stream(self), end, deps);
    abi::Write8(self, 0x14, 0);
}

void parStreamOutRbf::WriteEncoded(void* self, const void* data, std::uint32_t size,
                                   std::uint32_t encoding, const Deps& deps) {
    if (!data) return;
    switch (encoding) {
    case 0: case 1: case 3: case 4: case 6: Write(self, data, size, deps); break;
    case 2: case 7: Write(self, data, size & ~1u, deps); break;
    // 0x00588280 y 0x005882C0: escriben size/4 palabras de 4 bytes.
    case 5: case 8: case 9: case 10: case 11: Write(self, data, size & ~3u, deps); break;
    default: break;
    }
}

void parStreamOutRbf::WriteData(void* self, const void* data, std::int32_t size, bool complete,
                                std::uint32_t encoding, const Deps& deps) {
    if (!encoding) encoding = Read32(self, 0x0C);
    if (size < 0) {
        if (encoding == 1) {
            if (data) size = static_cast<std::int32_t>(std::strlen(static_cast<const char*>(data)));
        } else if (encoding == 2) {
            if (data) {
                std::uint32_t units = 0;
                while (Read16(data, units * 2)) ++units;
                size = static_cast<std::int32_t>(units * 2);
            }
        } else {
            deps.report005A8CB0("STBF10", 0, 0);
        }
    }
    if (!data) size = 0;
    const std::uint32_t bytes = static_cast<std::uint32_t>(size);
    const std::uint16_t marker = 0xFFFD;
    if (!Read8(self, 0x14)) {
        if (complete) {
            Write(self, &marker, 2, deps);
            Write(self, &bytes, 4, deps);
            WriteEncoded(self, data, bytes, encoding, deps);
            return;
        }
        Write(self, &marker, 2, deps);
        const void* const stream = Stream(self);
        abi::Write32(self, 0x10, Read32(stream, 0x10) + Read32(stream, 0x0C));
        const std::uint32_t placeholder = 0xCDCDCDCD;
        deps.write005B5180(const_cast<void*>(stream), nullptr, &placeholder, 4);
        abi::Write8(self, 0x14, 1);
        abi::Write32(self, 0x18, 0);
    }
    WriteEncoded(self, data, bytes, encoding, deps);
    abi::Write32(self, 0x18, Read32(self, 0x18) + bytes);
}

void parStreamOutRbf::WriteTag(void* self, std::uint32_t type, const char* name, const Deps& deps) {
    void* const map = static_cast<std::uint8_t*>(self) + 0x1C;
    const char* const key = name;
    const char* added = nullptr;
    std::uint32_t length = 0;
    std::uint32_t index;
    if (const std::uint32_t* const found = deps.mapFind005CF940(map, &key)) {
        index = *found;
    } else {
        index = Read16(self, 0x22);
        added = name;
        length = static_cast<std::uint16_t>(std::strlen(name));
        *deps.mapInsert005CF9C0(map, &key) = index;
    }
    if (index < 0x2000) {
        const std::uint16_t packed = static_cast<std::uint16_t>((type << 12) | index);
        Write(self, &packed, 2, deps);
    } else {
        const std::uint16_t marker = 0xFFFE;
        const std::uint32_t packed = (static_cast<std::uint32_t>(static_cast<std::uint16_t>(type)) << 28) | index;
        Write(self, &marker, 2, deps);
        Write(self, &packed, 4, deps);
    }
    if (added) {
        Write(self, &length, 2, deps);
        Write(self, added, length, deps);
    }
}

void parStreamOutRbf::BeginElement(void* self, const void* node, const Deps& deps) {
    FlushData(self, deps);
    abi::Write32(self, 0x0C, 0);
    WriteTag(self, 0, Text(node, 0), deps);
    const std::uint32_t high = (Read32(node, 0x10) >> 6) & 0x3FF;
    const std::uint32_t low = Read16(node, 0x12);
    Write(self, &high, 2, deps);
    Write(self, &low, 2, deps);
    const std::uint32_t count = Read16(node, 0x0C);
    Write(self, &count, 2, deps);
    if (!Read16(node, 0x0C)) return;
    std::int32_t i = 0;
    do {
        const auto* const attribute = static_cast<const std::uint8_t*>(abi::Pointer(Read32(node, 8))) + i * 12;
        switch (Read8(attribute, 8)) {
        case 0: {
            WriteTag(self, 6, Text(attribute, 0), deps);
            const char* const value = Text(attribute, 4);
            const std::uint32_t length = value ? static_cast<std::uint16_t>(std::strlen(value)) : 0;
            Write(self, &length, 2, deps);
            if (length) Write(self, Text(attribute, 4), length, deps);
            if (!std::strcmp(Text(attribute, 0), "content"))
                abi::Write32(self, 0x0C, deps.encodingFromName005B95E0(Text(attribute, 4)));
            break;
        }
        case 1:
        case 2: {
            WriteTag(self, Read8(attribute, 8) == 1 ? 1 : 4, Text(attribute, 0), deps);
            const std::uint32_t value = Read32(attribute, 4);
            Write(self, &value, 4, deps);
            break;
        }
        case 3:
            WriteTag(self, Read8(attribute, 4) ? 2 : 3, Text(attribute, 0), deps);
            break;
        default: break;
        }
    } while (++i < static_cast<std::int32_t>(Read16(node, 0x0C)));
}

void parStreamOutRbf::EndElement(void* self, const Deps& deps) {
    FlushData(self, deps);
    const std::uint16_t marker = 0xFFFF;
    Write(self, &marker, 2, deps);
    abi::Write32(self, 0x0C, 0);
}

void parStreamOutRbf::LeafElement(void* self, const void* node, const Deps& deps) {
    FlushData(self, deps);
    abi::Write32(self, 0x0C, 0);
    const std::uint16_t count = Read16(node, 0x0C);
    const auto find = [&](const char* name) { return deps.findAttribute005B35B0(node, nullptr, name); };
    if (count == 1) {
        if (const void* const attribute = find("value")) {
            const std::uint8_t type = Read8(attribute, 8);
            if (type == 1 || type == 2) {
                WriteTag(self, type == 1 ? 1 : 4, Text(node, 0), deps);
                const std::uint32_t value = Read32(attribute, 4);
                Write(self, &value, 4, deps);
                return;
            }
            if (type == 3) {
                WriteTag(self, Read8(attribute, 4) ? 2 : 3, Text(node, 0), deps);
                return;
            }
        }
    } else if (count == 3) {
        const void* const x = find("x");
        const void* const y = x ? find("y") : nullptr;
        const void* const z = y ? find("z") : nullptr;
        if (z && Read8(x, 8) == 2 && Read8(y, 8) == 2 && Read8(z, 8) == 2) {
            const std::uint32_t values[3] = { Read32(x, 4), Read32(y, 4), Read32(z, 4) };
            WriteTag(self, 5, Text(node, 0), deps);
            Write(self, values, 12, deps);
            return;
        }
    }
    VirtualNodeCall(self, 3, node);
    VirtualNodeCall(self, 6, node);
}

} }
