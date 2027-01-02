#pragma once
// Instala un sitio en Replace sobre una copia de su prólogo original y devuelve esa
// entrada. El banco define BankMap antes de la primera llamada.
#include <cstdio>
#include <cstdlib>
#include <utility>
#include "../../source/hooks/Replacements.h"

static void* BankMap(std::uint32_t va);

namespace reiv::hooks {
// Mutación del banco: REIV_MUTATE=va:otra (hex) hace que la dependencia va apunte a la
// otra; la comparación debe fallar. Al salir se listan los sitios que se ejecutaron.
inline void* TestMap(std::uint32_t va) {
    static std::uint32_t from = 0, to = 0;
    static const bool read = [] {
        char* text = nullptr;
        std::size_t size = 0;
        if (!_dupenv_s(&text, &size, "REIV_MUTATE") && text) {
            char* end = nullptr;
            from = std::strtoul(text, &end, 16);
            if (end && *end == ':') to = std::strtoul(end + 1, nullptr, 16);
            std::free(text);
        }
        return true;
    }();
    (void)read;
    return BankMap(va == from ? to : va);
}

inline void ListUsed() {
    for (const Site* site : Sites())
        if (site->calls) std::printf("USED %s.%s\n", site->owner, site->name);
}

inline void* HookedCopy(const char* owner, const char* name) {
    Map = TestMap;
    Sites();  // construida antes de atexit: se destruye después de ListUsed
    static const int registered = std::atexit(ListUsed);
    (void)registered;
    for (Site* site : Sites()) {
        if (std::strcmp(site->owner, owner) != 0 || std::strcmp(site->name, name) != 0) continue;
        auto* copy = static_cast<unsigned char*>(VirtualAlloc(nullptr, 64, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
        std::memset(copy, 0xCC, 64);
        std::memcpy(copy, site->bytes, site->length);
        site->requested = Mode::Replace;
        if (const char* reason = Install(*site, copy, 0)) {
            std::printf("hook %s.%s: %s\n", owner, name, reason);
            std::exit(9);
        }
        // Mutación de registros: REIV_MUTATE=regs entrega a los sitios con manejador los
        // registros cambiados (EAX<->ECX, ESI<->EDI); la comparación debe fallar.
        char* text = nullptr;
        std::size_t size = 0;
        const bool swap = !_dupenv_s(&text, &size, "REIV_MUTATE") && text && !std::strcmp(text, "regs") && site->regs;
        std::free(text);
        if (swap) {
            const unsigned char code[] = { 0x91, 0x87, 0xF7, 0xE9, 0, 0, 0, 0 };
            std::memcpy(copy + 32, code, sizeof code);
            const std::uint32_t rel = static_cast<std::uint32_t>(copy - (copy + 40));
            std::memcpy(copy + 36, &rel, 4);
            return copy + 32;
        }
        return copy;
    }
    std::printf("hook %s.%s no registrado\n", owner, name);
    std::exit(9);
}
// Entrada con hook del sitio de esa dirección (se instala una vez); nullptr si el sitio
// no existe o está bloqueado, y el banco llama entonces a la reconstrucción directa.
inline void* HookedByVa(std::uint32_t va) {
    Map = TestMap;
    static std::vector<std::pair<std::uint32_t, void*>> copies;
    for (const auto& copy : copies)
        if (copy.first == va) return copy.second;
    void* entry = nullptr;
    for (const Site* site : Sites())
        if (site->va == va && !site->blocked) entry = HookedCopy(site->owner, site->name);
    copies.push_back({ va, entry });
    return entry;
}
}  // namespace reiv::hooks
