#include "Hooks.h"
#include "../hooks/Bridge.h"
#include <cstdarg>
#include <cstdio>
#include <share.h>

namespace reiv::hooks {
namespace {

FILE* logFile = nullptr;
SRWLOCK logLock = SRWLOCK_INIT;
long dumpedTotal = -1;
constexpr long MismatchLines = 5;  // líneas de detalle por sitio

std::string Trim(const std::string& text) {
    const auto first = text.find_first_not_of(" \t\r");
    if (first == std::string::npos) return std::string();
    return text.substr(first, text.find_last_not_of(" \t\r") - first + 1);
}

bool Parse(const std::string& value, Mode& mode) {
    if (_stricmp(value.c_str(), "off") == 0) mode = Mode::Off;
    else if (_stricmp(value.c_str(), "shadow") == 0) mode = Mode::Shadow;
    else if (_stricmp(value.c_str(), "replace") == 0) mode = Mode::Replace;
    else return false;
    return true;
}

bool Patch(std::uint8_t* at, const std::uint8_t* bytes, std::size_t size) {
    DWORD previous;
    if (!VirtualProtect(at, size, PAGE_EXECUTE_READWRITE, &previous)) return false;
    // Otros hilos pueden estar entrando en la función (asignador, pools): si el parche cabe
    // en 8 bytes alineados se escribe de una vez y nadie ve un salto a medias.
    const auto address = reinterpret_cast<std::uintptr_t>(at);
    if ((address & 7) + size <= 8) {
        auto* const word = reinterpret_cast<volatile LONG64*>(address & ~std::uintptr_t(7));
        LONG64 old, seen = *word;
        do {
            old = seen;
            LONG64 value = old;
            std::memcpy(reinterpret_cast<std::uint8_t*>(&value) + (address & 7), bytes, size);
            seen = InterlockedCompareExchange64(word, value, old);
        } while (seen != old);
    } else {
        std::memcpy(at, bytes, size);
    }
    DWORD ignored;
    VirtualProtect(at, size, previous, &ignored);
    FlushInstructionCache(GetCurrentProcess(), at, size);
    return true;
}

void Jump(std::uint8_t* out, const std::uint8_t* from, const void* to) {
    const std::uint32_t displacement = static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(to) - (reinterpret_cast<std::uintptr_t>(from) + 5));
    out[0] = 0xE9;
    std::memcpy(out + 1, &displacement, 4);
}

}  // namespace

// Primero las líneas de grupo y después las individuales, en cualquier orden del archivo.
void Configure(const char* text, std::vector<std::string>& errors) {
    struct Entry { std::string key; Mode mode; };
    std::vector<Entry> groups, singles;
    const std::string all(text ? text : "");
    for (std::size_t start = 0; start < all.size();) {
        std::size_t end = all.find('\n', start);
        if (end == std::string::npos) end = all.size();
        std::string line = all.substr(start, end - start);
        start = end + 1;
        const auto comment = line.find_first_of(";#");
        if (comment != std::string::npos) line.erase(comment);
        line = Trim(line);
        if (line.compare(0, 3, "\xEF\xBB\xBF") == 0) line = Trim(line.substr(3));
        if (line.empty()) continue;
        const auto equals = line.find('=');
        Mode mode;
        if (equals == std::string::npos || !Parse(Trim(line.substr(equals + 1)), mode)) {
            errors.push_back(line);
            continue;
        }
        const Entry entry{ Trim(line.substr(0, equals)), mode };
        (entry.key.find('.') == std::string::npos ? groups : singles).push_back(entry);
    }
    for (Site* site : Sites()) site->requested = Mode::Off;
    for (const auto* list : { &groups, &singles }) {
        for (const auto& entry : *list) {
            bool found = false;
            for (Site* each : Sites()) {
                Site& site = *each;
                const std::string key = list == &groups ? std::string(site.owner)
                                                        : std::string(site.owner) + "." + site.name;
                if (_stricmp(key.c_str(), entry.key.c_str()) != 0) continue;
                site.requested = entry.mode;
                found = true;
            }
            if (!found) errors.push_back(entry.key);
        }
    }
}

const char* Install(Site& site, void* target, std::uint32_t relocationDelta) {
    if (site.mode != Mode::Off) return "ya instalado";
    if (site.requested == Mode::Off) return nullptr;
    if (site.blocked) return site.blocked;
    if (site.requested == Mode::Shadow && !site.shadow) return "no admite shadow; queda en off";
    if (!target || !site.detour) return "sin dirección";
    std::uint8_t expected[16];
    std::memcpy(expected, site.bytes, sizeof expected);
    if (site.reloc >= 0) {
        std::uint32_t address;
        std::memcpy(&address, expected + site.reloc, 4);
        address += relocationDelta;
        std::memcpy(expected + site.reloc, &address, 4);
    }
    auto* at = static_cast<std::uint8_t*>(target);
    MEMORY_BASIC_INFORMATION memory{};
    if (!VirtualQuery(at, &memory, sizeof memory) || memory.State != MEM_COMMIT) return "dirección no confirmada";
    if (std::memcmp(at, expected, site.length) != 0) return "los bytes de entrada no coinciden";

    auto* trampoline = static_cast<std::uint8_t*>(
        VirtualAlloc(nullptr, 48, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    if (!trampoline) return "sin memoria";
    std::memcpy(trampoline, at, site.length);
    if (site.rel >= 0) {
        std::uint32_t displacement;
        std::memcpy(&displacement, at + site.rel, 4);
        displacement += static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(at) - reinterpret_cast<std::uintptr_t>(trampoline));
        std::memcpy(trampoline + site.rel, &displacement, 4);
    }
    Jump(trampoline + site.length, trampoline + site.length, at + site.length);
    // Entrada al puente: push <sitio>; jmp ReIVBridge.
    std::uint8_t* const entry = trampoline + 32;
    const std::uint32_t self = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&site));
    entry[0] = 0x68;
    std::memcpy(entry + 1, &self, 4);
    Jump(entry + 5, entry + 5, reinterpret_cast<const void*>(&ReIVBridge));
    DWORD previous;
    if (!VirtualProtect(trampoline, 48, PAGE_EXECUTE_READ, &previous)) {
        VirtualFree(trampoline, 0, MEM_RELEASE);
        return "no se pudo proteger el trampolín";
    }
    FlushInstructionCache(GetCurrentProcess(), trampoline, 48);

    std::memcpy(site.saved, at, site.length);
    site.target = at;
    site.trampoline = trampoline;
    site.entry = entry;
    site.mode = site.requested;  // visible antes de que el salto exista
    std::uint8_t jump[5];
    Jump(jump, at, site.entry);
    if (!Patch(at, jump, sizeof jump)) {
        site.mode = Mode::Off;
        VirtualFree(trampoline, 0, MEM_RELEASE);
        site.trampoline = nullptr;
        return "no se pudo escribir la entrada";
    }
    return nullptr;
}

bool Remove(Site& site) {
    if (site.mode == Mode::Off) return true;
    std::uint8_t jump[5];
    Jump(jump, site.target, site.entry);
    if (std::memcmp(site.target, jump, sizeof jump) != 0) return false;
    if (!Patch(site.target, site.saved, 5)) return false;
    site.mode = Mode::Off;
    VirtualFree(site.trampoline, 0, MEM_RELEASE);
    site.trampoline = nullptr;
    return true;
}

void OpenLog(const wchar_t* path) {
    // Compartido para lectura: se puede abrir con el juego en marcha.
    if (!logFile) logFile = _wfsopen(path, L"w", _SH_DENYWR);
}

void LogLine(const char* format, ...) {
    if (!logFile) return;
    AcquireSRWLockExclusive(&logLock);
    SYSTEMTIME now;
    GetLocalTime(&now);
    std::fprintf(logFile, "%02u:%02u:%02u.%03u ", now.wHour, now.wMinute, now.wSecond, now.wMilliseconds);
    va_list arguments;
    va_start(arguments, format);
    std::vfprintf(logFile, format, arguments);
    va_end(arguments);
    std::fputc('\n', logFile);
    std::fflush(logFile);
    ReleaseSRWLockExclusive(&logLock);
}

void Dump() {
    long total = 0;
    for (const Site* site : Sites()) total += site->calls + site->mismatches;
    if (total == dumpedTotal) return;
    dumpedTotal = total;
    LogLine("---- contadores");
    for (const Site* each : Sites()) {
        const Site& site = *each;
        if (site.mode == Mode::Off) continue;
        LogLine("%s.%s modo=%s llamadas=%ld comparaciones=%ld diferencias=%ld", site.owner, site.name,
                site.mode == Mode::Shadow ? "shadow" : "replace", site.calls, site.comparisons, site.mismatches);
    }
}

void ReportMismatch(Site& site, const void* mine, const void* theirs, std::size_t size) {
    if (InterlockedIncrement(&site.mismatches) > MismatchLines) return;
    const auto* a = static_cast<const std::uint8_t*>(mine);
    const auto* b = static_cast<const std::uint8_t*>(theirs);
    std::size_t at = 0;
    while (at < size && a[at] == b[at]) ++at;
    std::uint32_t left = 0, right = 0;
    const std::size_t count = size - at < 4 ? size - at : 4;
    std::memcpy(&left, a + at, count);
    std::memcpy(&right, b + at, count);
    LogLine("DIFERENCIA %s.%s byte=+0x%X nuestra=%08X original=%08X", site.owner, site.name,
            static_cast<unsigned>(at), left, right);
}

}  // namespace reiv::hooks
