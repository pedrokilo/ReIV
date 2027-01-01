#include "rage/base/src/parser/parStreamOutXml.h"

#include <cstring>
#include <initializer_list>

namespace reiv { namespace rage {
namespace {

using Deps = parStreamOutXmlDependencies;

void* Stream(const void* self) { return abi::Pointer(abi::Read32(self, 4)); }
std::int32_t Depth(const void* self) { return static_cast<std::int32_t>(abi::Read32(self, 0x0C)); }
const std::uint8_t* Bytes(const void* data) { return static_cast<const std::uint8_t*>(data); }

// Escritura de un byte: al buffer del flujo si cabe (+0x08 buffer, +0x10 posición,
// +0x14 lectura pendiente, +0x18 capacidad); si no, por 0x005B5180.
void Put(void* stream, std::uint8_t value, const Deps& deps) {
    if (!abi::Read32(stream, 0x14)) {
        const auto at = static_cast<std::int32_t>(abi::Read32(stream, 0x10));
        if (at < static_cast<std::int32_t>(abi::Read32(stream, 0x18))) {
            abi::Write8(abi::Pointer(abi::Read32(stream, 8)), static_cast<std::size_t>(at), value);
            abi::Write32(stream, 0x10, abi::Read32(stream, 0x10) + 1);
            return;
        }
    }
    deps.write005B5180(stream, nullptr, &value, 1);
}

void NewLine(const void* self, const Deps& deps) {
    Put(Stream(self), '\r', deps);
    Put(Stream(self), '\n', deps);
}

void PutBase64(const void* self, unsigned shift, const Deps& deps) {
    void* const stream = Stream(self);
    Put(stream, static_cast<std::uint8_t>(
        deps.base64Alphabet00FE7738[(abi::Read32(self, 0x14) >> shift) & 0x3F]), deps);
}

// Cuerpo común de los siete escritores de arrays: una línea por elemento.
template<typename Element>
void Lines(void* stream, std::int32_t depth, std::int32_t count, const Deps& deps, Element element) {
    Put(stream, '\r', deps);
    Put(stream, '\n', deps);
    parStreamOutXml::Indent(stream, depth - 1, deps);
    for (std::int32_t i = 0; i < count; ++i) {
        Put(stream, '\t', deps);
        element(i);
        parStreamOutXml::Indent(stream, depth - 1, deps);
    }
}

double Float(const void* data, std::size_t offset) {
    float value;
    std::memcpy(&value, Bytes(data) + offset, sizeof value);
    return value;
}

}  // namespace

void* parStreamOutXml::ParentScalarDeletingDestructor(void* self, std::uint32_t flags, const Deps& deps) {
    abi::Write32(self, 0, deps.vtable00EB9EA4);
    if (flags & 1) abi::Free(deps.threadSlots(deps.context), self);
    return self;
}

void* parStreamOutXml::Create(void* stream, const Deps& deps) {
    void* const self = abi::Allocate(deps.threadSlots(deps.context), 0x30, 0x10, 0);
    if (self) {
        abi::Write32(self, 4, abi::Address(stream));
        abi::Write32(self, 0, deps.vtable00EB9ED8);
        abi::Write32(self, 0x0C, 0);
        abi::Write8(self, 0x10, 0);
        abi::Write32(self, 0x14, 0);
        abi::Write32(self, 0x18, 0);
        abi::Write32(self, 0x1C, 0);
        abi::Write32(self, 0x20, 0);
        abi::Write8(self, 0x24, 1);
        abi::Write32(self, 0x28, 4);
    }
    // Como el original, no comprueba que la reserva haya funcionado.
    const void* const settings = *deps.settings019AB8DC;
    abi::Write8(self, 0x24, abi::Read8(settings, 0x28) & 1);
    abi::Write32(self, 0x28, abi::Read32(settings, 0x24));
    abi::Write8(self, 8, (abi::Read32(settings, 0x28) >> 1) & 1);
    return self;
}

void parStreamOutXml::WriteHeader(void* self, const Deps& deps) {
    if (abi::Read8(self, 0x24))
        deps.print005B5360(Stream(self), "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\r\n");
}

void parStreamOutXml::WriteComment(void* self, const char* text, const Deps& deps) {
    deps.print005B5360(Stream(self), "\r\n<!-- %s -->\r\n", text);
}

void parStreamOutXml::Slot3(void* self, const void* node, const Deps& deps) {
    BeginElement(self, node, false, deps);
}

void parStreamOutXml::Slot4(void* self, const void* node, const Deps& deps) {
    BeginElement(self, node, true, deps);
    abi::Write32(self, 0x20, 0);
}

void parStreamOutXml::WriteData(void* self, const void* data, std::uint32_t size,
                                std::uint32_t encoding, const Deps& deps) {
    if (!data) return;
    if (!encoding) encoding = abi::Read32(self, 0x20);
    const auto count = [size](unsigned shift) { return static_cast<std::int32_t>(size >> shift); };
    switch (encoding) {
    case 0:
    case 1: WriteString(count(0), self, static_cast<const char*>(data), false, deps); break;
    case 2: WriteWideString(count(1), self, data, deps); break;
    case 3: WriteBase64(self, data, count(0), deps); break;
    case 5: WriteInts(Stream(self), Depth(self), data, count(2), deps); break;
    case 6: WriteChars(Stream(self), Depth(self), data, count(0), deps); break;
    case 7: WriteShorts(Stream(self), Depth(self), data, count(1), deps); break;
    case 8: WriteFloats(Stream(self), Depth(self), data, count(2), deps); break;
    case 9: WriteVector2s(Stream(self), Depth(self), data, count(3), deps); break;
    case 10: WriteVector3s(Stream(self), Depth(self), data, count(4), deps); break;
    case 11: WriteVector4s(Stream(self), Depth(self), data, count(4), deps); break;
    default: break;  // 4 y desconocidos: solo se marca
    }
    abi::Write8(self, 0x10, 1);
}

void parStreamOutXml::EndElement(void* self, const void* node, const Deps& deps) {
    abi::Write32(self, 0x0C, abi::Read32(self, 0x0C) - 1);
    if (abi::Read8(self, 0x10)) {
        if (abi::Read32(self, 0x20) == 3) FlushBase64(self, deps);
    } else {
        NewLine(self, deps);
        Indent(Stream(self), Depth(self), deps);
    }
    deps.print005B5360(Stream(self), "</%s>", abi::Pointer(abi::Read32(node, 0)));
    abi::Write8(self, 0x10, 0);
    abi::Write32(self, 0x20, 0);
}

void parStreamOutXml::EscapeChar(char value, void* self, bool quotes, const Deps& deps) {
    const char* entity = nullptr;
    switch (value) {
    case '<': entity = "&lt;"; break;
    case '>': entity = "&gt;"; break;
    case '&': entity = "&amp;"; break;
    case '\'': if (quotes) entity = "&apos;"; break;
    case '"': if (quotes) entity = "&quot;"; break;
    default: break;
    }
    if (entity)
        deps.write005B5180(Stream(self), nullptr, entity, static_cast<int>(std::strlen(entity)));
    else
        Put(Stream(self), static_cast<std::uint8_t>(value), deps);
}

void parStreamOutXml::WriteString(std::int32_t length, void* self, const char* text,
                                  bool quotes, const Deps& deps) {
    if (!text) return;
    const std::uint32_t limit = length < 0 ? 0xFFFFFFFFu : static_cast<std::uint32_t>(length);
    for (std::uint32_t i = 0; i < limit && text[i]; ++i) EscapeChar(text[i], self, quotes, deps);
}

void parStreamOutXml::WriteWideString(std::int32_t length, void* self, const void* text, const Deps& deps) {
    const std::uint32_t limit = length < 0 ? 0xFFFFFFFFu : static_cast<std::uint32_t>(length);
    for (std::uint32_t i = 0; i < limit; ++i) {
        const std::uint32_t c = abi::Read16(text, i * 2);
        if (!c) break;
        if (c <= 0x7F) {
            EscapeChar(static_cast<char>(c), self, false, deps);
        } else if (c <= 0x7FF) {
            Put(Stream(self), static_cast<std::uint8_t>((c >> 6) - 0x40), deps);
            Put(Stream(self), static_cast<std::uint8_t>((c & 0x3F) + 0x80), deps);
        } else {
            Put(Stream(self), static_cast<std::uint8_t>((c >> 12) - 0x20), deps);
            Put(Stream(self), static_cast<std::uint8_t>(((c >> 6) & 0x3F) + 0x80), deps);
            Put(Stream(self), static_cast<std::uint8_t>((c & 0x3F) + 0x80), deps);
        }
    }
}

void parStreamOutXml::WriteFloats(void* stream, std::int32_t depth, const void* data,
                                  std::int32_t count, const Deps& deps) {
    Lines(stream, depth, count, deps, [&](std::int32_t i) {
        deps.print005B5360(stream, "%f\r\n", Float(data, i * 4u));
    });
}

void parStreamOutXml::WriteVector2s(void* stream, std::int32_t depth, const void* data,
                                    std::int32_t count, const Deps& deps) {
    Lines(stream, depth, count, deps, [&](std::int32_t i) {
        const std::size_t at = i * 8u;
        deps.print005B5360(stream, "%f\t%f\r\n", Float(data, at), Float(data, at + 4));
    });
}

void parStreamOutXml::WriteVector3s(void* stream, std::int32_t depth, const void* data,
                                    std::int32_t count, const Deps& deps) {
    Lines(stream, depth, count, deps, [&](std::int32_t i) {
        const std::size_t at = i * 16u;
        deps.print005B5360(stream, "%f\t%f\t%f\r\n", Float(data, at), Float(data, at + 4), Float(data, at + 8));
    });
}

void parStreamOutXml::WriteVector4s(void* stream, std::int32_t depth, const void* data,
                                    std::int32_t count, const Deps& deps) {
    Lines(stream, depth, count, deps, [&](std::int32_t i) {
        const std::size_t at = i * 16u;
        deps.print005B5360(stream, "%f\t%f\t%f\t%f\r\n", Float(data, at), Float(data, at + 4),
                           Float(data, at + 8), Float(data, at + 12));
    });
}

void parStreamOutXml::WriteBase64(void* self, const void* data, std::int32_t size, const Deps& deps) {
    if (!abi::Read8(self, 0x10)) NewLine(self, deps);
    for (std::int32_t i = 0; i < size; ++i) {
        abi::Write32(self, 0x14, abi::Read32(self, 0x14) << 8);
        const std::uint32_t byte = Bytes(data)[i];
        const std::uint32_t value = abi::Read32(self, 0x14) | byte;
        abi::Write32(self, 0x18, abi::Read32(self, 0x18) + 1);
        const std::uint32_t held = abi::Read32(self, 0x18);
        abi::Write32(self, 0x14, value);
        if (held != 3) continue;
        for (unsigned shift : { 18u, 12u, 6u, 0u }) PutBase64(self, shift, deps);
        abi::Write32(self, 0x1C, abi::Read32(self, 0x1C) + 4);
        const bool full = abi::Read32(self, 0x1C) == 0x40;
        abi::Write32(self, 0x18, 0);
        abi::Write32(self, 0x14, 0);
        if (full) {
            NewLine(self, deps);
            abi::Write32(self, 0x1C, 0);
        }
    }
}

void parStreamOutXml::FlushBase64(void* self, const Deps& deps) {
    const std::uint32_t held = abi::Read32(self, 0x18);
    if (!held) return;
    if (held == 1) {
        abi::Write32(self, 0x14, abi::Read32(self, 0x14) << 16);
        PutBase64(self, 18, deps);
        PutBase64(self, 12, deps);
        Put(Stream(self), '=', deps);
        Put(Stream(self), '=', deps);
    } else if (held == 2) {
        abi::Write32(self, 0x14, abi::Read32(self, 0x14) << 8);
        PutBase64(self, 18, deps);
        PutBase64(self, 12, deps);
        PutBase64(self, 6, deps);
        Put(Stream(self), '=', deps);
    }
    NewLine(self, deps);
    abi::Write32(self, 0x14, 0);
    abi::Write32(self, 0x18, 0);
    abi::Write32(self, 0x1C, 0);
}

void parStreamOutXml::Indent(void* stream, std::int32_t count, const Deps& deps) {
    for (; count > 0; --count) Put(stream, '\t', deps);
}

void parStreamOutXml::BeginElement(void* self, const void* node, bool closed, const Deps& deps) {
    NewLine(self, deps);
    Indent(Stream(self), Depth(self), deps);
    deps.print005B5360(Stream(self), "<%s", abi::Pointer(abi::Read32(node, 0)));
    abi::Write32(self, 0x20, 0);
    if ((abi::Read32(node, 0x10) & 0xFFC0) || abi::Read16(node, 0x12))
        deps.print005B5360(Stream(self), " v=\"%d.%d\"", (abi::Read32(node, 0x10) >> 6) & 0x3FF,
                           static_cast<std::uint32_t>(abi::Read16(node, 0x12)));
    const bool split = static_cast<std::int32_t>(abi::Read16(node, 0x0C)) >
                       static_cast<std::int32_t>(abi::Read32(self, 0x28));
    char buffer[64];
    for (std::uint32_t i = 0; i < abi::Read16(node, 0x0C); ++i) {
        const void* const attribute = abi::Pointer(abi::Read32(node, 8) + i * 12);
        void* const stream = Stream(self);
        if (split) {
            Put(stream, '\r', deps);
            Put(Stream(self), '\n', deps);
            Indent(Stream(self), Depth(self) + 1, deps);
            deps.print005B5360(Stream(self), "%s=\"", abi::Pointer(abi::Read32(attribute, 0)));
        } else {
            deps.print005B5360(stream, " %s=\"", abi::Pointer(abi::Read32(attribute, 0)));
        }
        if (const char* const value = deps.formatValue005B8C50(attribute, buffer))
            for (std::uint32_t at = 0; value[at] && at < 0xFFFFFFFFu; ++at)
                EscapeChar(value[at], self, true, deps);
        deps.print005B5360(Stream(self), "\"");
        if (!std::strcmp(static_cast<const char*>(abi::Pointer(abi::Read32(attribute, 0))), "content"))
            abi::Write32(self, 0x20, deps.encodingFromName005B95E0(
                static_cast<const char*>(abi::Pointer(abi::Read32(attribute, 4)))));
    }
    if (split && abi::Read16(node, 0x0C)) {
        NewLine(self, deps);
        Indent(Stream(self), Depth(self), deps);
    }
    if (closed) {
        deps.print005B5360(Stream(self), "/>");
    } else {
        Put(Stream(self), '>', deps);
        abi::Write32(self, 0x0C, abi::Read32(self, 0x0C) + 1);
    }
    abi::Write8(self, 0x10, 0);
    abi::Write32(self, 0x14, 0);
    abi::Write32(self, 0x18, 0);
    abi::Write32(self, 0x1C, 0);
}

void parStreamOutXml::WriteInts(void* stream, std::int32_t depth, const void* data,
                                std::int32_t count, const Deps& deps) {
    Lines(stream, depth, count, deps, [&](std::int32_t i) {
        deps.print005B5360(stream, "%d\r\n", abi::Read32(data, i * 4u));
    });
}

void parStreamOutXml::WriteChars(void* stream, std::int32_t depth, const void* data,
                                 std::int32_t count, const Deps& deps) {
    Lines(stream, depth, count, deps, [&](std::int32_t i) {
        deps.print005B5360(stream, "%d\r\n", static_cast<std::int32_t>(static_cast<std::int8_t>(Bytes(data)[i])));
    });
}

void parStreamOutXml::WriteShorts(void* stream, std::int32_t depth, const void* data,
                                  std::int32_t count, const Deps& deps) {
    Lines(stream, depth, count, deps, [&](std::int32_t i) {
        deps.print005B5360(stream, "%d\r\n", static_cast<std::int32_t>(static_cast<std::int16_t>(abi::Read16(data, i * 2u))));
    });
}

} }  // namespace reiv::rage
