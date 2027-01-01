#include "rage/base/src/parser/parStreamInXml.h"

#include <cstring>

namespace reiv { namespace rage {
namespace {
using u8 = std::uint8_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;

template <class T> T& Field(void* self, u32 offset) {
    return *reinterpret_cast<T*>(static_cast<u8*>(self) + offset);
}

// Apila un byte en la pila de devolución (+0x48, cuenta en +0x448).
void Unget(void* self, i32 value) {
    const i32 count = Field<i32>(self, 0x448);
    Field<i32>(self, 0x448) = count + 1;
    static_cast<u8*>(self)[0x48 + count] = static_cast<u8>(value);
}

bool IsSpace(i32 c) { return c == ' ' || c == '\t' || c == '\r' || c == '\f' || c == '\n'; }

bool IsNameChar(i32 c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == ':' ||
           c == '_' || c == '.' || c == '-';
}

void ResetState(void* self) {
    Field<u8>(self, 0x44C) = 0;
    Field<u8>(self, 0x44E) = 0;
    Field<u8>(self, 0x44D) = 0;
    Field<u8>(self, 0x44F) = 0;
    Field<u32>(self, 0x454) = 0;
    Field<u8>(self, 0x450) = 0;
}
}

void* parStreamInXml::Construct(void* self, void* stream, const Deps& deps) {
    Field<void*>(self, 0x04) = stream;
    for (u32 offset = 0x0C; offset <= 0x34; offset += 8) Field<u32>(self, offset) = 0;
    Field<u32>(self, 0x3C) = 0x400;
    Field<u32>(self, 0x40) = 0;
    Field<u32>(self, 0x00) = deps.vtable00EB9EAC;
    Field<u32>(self, 0x448) = 0;
    for (u32 offset = 0x44C; offset <= 0x450; ++offset) Field<u8>(self, offset) = 0;
    for (u32 offset = 0x454; offset <= 0x460; offset += 4) Field<u32>(self, offset) = 0;
    Field<u8>(self, 0x464) = 1;
    return self;
}

std::int32_t parStreamInXml::GetChar(void* self, const Deps& deps) {
    const i32 count = Field<i32>(self, 0x448);
    if (count > 0) {
        Field<i32>(self, 0x448) = count - 1;
        return static_cast<u8*>(self)[0x48 + Field<i32>(self, 0x448)];
    }
    void* const stream = Field<void*>(self, 0x04);
    const i32 position = Field<i32>(stream, 0x10);
    if (position < Field<i32>(stream, 0x14)) {
        const u8 value = Field<u8*>(stream, 0x08)[position];
        Field<i32>(stream, 0x10) = position + 1;
        return value;
    }
    u8 value = 0;
    return deps.read005B5080(stream, nullptr, &value, 1) == 1 ? value : -1;
}

void parStreamInXml::PushBack(std::int32_t length, const char* text, void* self) {
    if (length < 0) length = static_cast<i32>(std::strlen(text));
    for (i32 i = length - 1; i >= 0; --i) Unget(self, static_cast<u8>(text[i]));
}

bool parStreamInXml::Match(const char* text, void* self, bool consume, const Deps& deps) {
    i32 matched = 0;
    while (text[matched]) {
        const i32 c = GetChar(self, deps);
        if (c != static_cast<signed char>(text[matched])) {
            Unget(self, c);
            PushBack(matched, text, self);
            return false;
        }
        ++matched;
    }
    if (!consume) PushBack(matched, text, self);
    return true;
}

bool parStreamInXml::Expect(const char* format, void* self, char* name, const Deps& deps) {
    for (; *format; ++format) {
        if (*format == 's') SkipWhitespace(self, deps);
        else if (*format == 'S') ReadText(-1, self, nullptr, deps);
        else if (*format == 'w') ReadName(self, name, deps);
        else GetChar(self, deps);
    }
    return true;
}

std::int32_t parStreamInXml::ReadName(void* self, char* buffer, const Deps& deps) {
    i32 c = GetChar(self, deps);
    i32 length = 0;
    while (IsNameChar(c)) {
        buffer[length++] = static_cast<char>(c);
        c = GetChar(self, deps);
    }
    buffer[length] = 0;
    if (c >= 0) Unget(self, c);
    return length;
}

void parStreamInXml::SkipUntil(const char* text, void* self, const Deps& deps) {
    const i32 first = static_cast<signed char>(text[0]);
    do {
        while (GetChar(self, deps) != first) {}
    } while (!Match(text + 1, self, true, deps));
}

void parStreamInXml::SkipWhitespace(void* self, const Deps& deps) {
    i32 c;
    do c = GetChar(self, deps);
    while (IsSpace(c));
    Unget(self, c);
}

std::int32_t parStreamInXml::ReadText(std::int32_t size, void* self, char* buffer, const Deps& deps) {
    // Sin buffer la cuenta no avanza: queda en size - 2, siempre menor que el límite.
    i32 length = buffer ? 0 : static_cast<i32>(static_cast<u32>(size) - 2u);
    const i32 limit = static_cast<i32>(static_cast<u32>(size) - 1u);
    while (length < limit) {
        i32 c = GetChar(self, deps);
        if (c == '<') {
            c = GetChar(self, deps);
            if (c == '!' || c == '?') {
                Unget(self, c);
                if (Match("!--", self, true, deps)) {
                    SkipUntil("-->", self, deps);
                    continue;
                }
                c = GetChar(self, deps);
                if (c == '!') {
                    i32 depth = 1;
                    do {
                        c = GetChar(self, deps);
                        if (c == '<') ++depth;
                        else if (c == '>') --depth;
                    } while (depth > 0);
                    continue;
                }
                Unget(self, c);
                c = GetChar(self, deps);
                if (c == '?') {
                    SkipUntil("?>", self, deps);
                    continue;
                }
            }
            Unget(self, c);
            Unget(self, '<');
            break;
        }
        if (IsSpace(c)) {
            if (buffer) buffer[length++] = static_cast<char>(c);
            continue;
        }
        if (c != -1) Unget(self, c);
        break;
    }
    if (buffer) buffer[length++] = 0;
    return length;
}

std::int32_t parStreamInXml::ReadDecodedChar(void* self, const Deps& deps) {
    const i32 c = GetChar(self, deps);
    if (c != '&') return c;
    char name[8];
    i32 length = 0;
    for (;;) {
        const i32 next = GetChar(self, deps);
        if (next < 'a' || next > 'z') break;
        if (length < 7) name[length++] = static_cast<char>(next);
    }
    name[length] = 0;
    // El carácter que termina la entidad se consume. Códigos: carácter + 0x100.
    if (!std::strcmp(name, "lt")) return 0x13C;
    if (!std::strcmp(name, "gt")) return 0x13E;
    if (!std::strcmp(name, "apos")) return 0x127;
    if (!std::strcmp(name, "quot")) return 0x122;
    return std::strcmp(name, "amp") ? 0x13F : 0x126;
}

void parStreamInXml::PushBackDecoded(void* self, std::int32_t code) {
    switch (code) {
    case 0x122: PushBack(6, "&quot;", self); break;
    case 0x126: PushBack(5, "&amp;", self); break;
    case 0x127: PushBack(6, "&apos;", self); break;
    case 0x13C: PushBack(4, "&lt;", self); break;
    case 0x13E: PushBack(4, "&gt;", self); break;
    default: Unget(self, code); break;
    }
}

void parStreamInXml::SkipProlog(void* self, const Deps& deps) {
    const i32 c = GetChar(self, deps);
    if (c == 0xEF) {
        char name[0x40];
        Expect("\xBB\xBF", self, name, deps);
    } else {
        Unget(self, c);
    }
    ReadText(-1, self, nullptr, deps);
}

void parStreamInXml::PushBackWord(void* self, std::uint32_t value) {
    for (i32 shift = 24; shift >= 0; shift -= 8) Unget(self, static_cast<i32>(value >> shift));
}

bool parStreamInXml::ReadBeginElement(void* self, void* node, const Deps& deps) {
    if (!Field<u32>(self, 0x460)) SkipProlog(self, deps);
    const bool closed = deps.parseElement005B6B20(self, node);
    Field<u8>(self, 0x44C) = closed;
    Field<u8>(self, 0x44D) = 1;
    Field<u8>(self, 0x44E) = 0;
    Field<u8>(self, 0x44F) = 0;
    return closed;
}

std::uint32_t parStreamInXml::ReadEndElement(void* self, void* node, const Deps& deps) {
    if (!deps.parseElement005B6B20(self, node)) {
        char name[0x40];
        Expect("S</sws>", self, name, deps);
    }
    ResetState(self);
    return 0;
}

std::int32_t parStreamInXml::ReadData(void* self, void* data, std::int32_t size,
                                      std::int32_t type, const Deps& deps) {
    if (Field<u8>(self, 0x44C) ||
        (!Field<u8>(self, 0x44D) && (!Field<u8>(self, 0x44E) || !Field<u8>(self, 0x44F))))
        return 0;
    if (!type) type = Field<i32>(self, 0x454);
    const i32 result = deps.readData005B6990(type, size, self, data);
    Field<u8>(self, 0x44C) = 0;
    Field<u8>(self, 0x44E) = 1;
    Field<u8>(self, 0x44D) = 0;
    Field<u8>(self, 0x450) = 0;
    return result;
}

void parStreamInXml::Slot6(void* self) {
    // Llama a la ranura 9 con un buffer local de 64 bytes.
    using Slot = void(__fastcall*)(void* self, void* unused, char* name);
    char name[0x40];
    (*reinterpret_cast<Slot**>(self))[9](self, nullptr, name);
}

void parStreamInXml::SkipElement(void* self, const Deps& deps) {
    const bool closed = Field<u8>(self, 0x44C) != 0;
    Field<u8>(self, 0x44E) = 0;
    Field<u8>(self, 0x44D) = 0;
    Field<u8>(self, 0x44F) = 0;
    Field<u32>(self, 0x454) = 0;
    Field<u8>(self, 0x450) = 0;
    if (closed) {
        Field<u8>(self, 0x44C) = 0;
        return;
    }
    i32 depth = 1;
    do {
        SkipUntil("<", self, deps);
        i32 c = GetChar(self, deps);
        if (c == '/') {
            SkipUntil(">", self, deps);
            --depth;
        } else {
            Unget(self, c);
            i32 previous;
            c = ' ';
            do {
                previous = c;
                c = GetChar(self, deps);
            } while (c != '>');
            if (previous != '/') ++depth;
        }
    } while (depth > 0);
}

std::uint8_t parStreamInXml::Get_field_44F(const void* self) {
    return static_cast<const u8*>(self)[0x44F];
}

void parStreamInXml::Slot9(void* self, char* name, const Deps& deps) {
    if (!Field<u8>(self, 0x44C)) Expect("S</sws>", self, name, deps);
    ResetState(self);
}
} }
