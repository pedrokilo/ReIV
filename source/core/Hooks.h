#pragma once
// Sustituciones por función, al estilo del RH_ScopedInstall de ReSA. Cada sitio es
// una función reconstruida con tres estados: Off (no se toca el juego), Shadow (se
// ejecutan la original y la nuestra, el juego usa el resultado de la original) y
// Replace (se ejecuta la nuestra). Nada se activa sin configuración. Uso: docs/Hooks.md.
#include <windows.h>
#include <immintrin.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <type_traits>
#include <vector>

namespace reiv::hooks {

enum class Mode : std::uint8_t { Off, Shadow, Replace };

// Qué registros, además de ECX, XMM0-7, EBX, ESI, EDI y EBP (siempre), devuelve el puente
// al llamador tal como llegaron. Sale del tipo de retorno del detour: el compilador de la
// original pudo dejar vivo en un llamador cualquier registro que ella no toca.
enum : std::uint32_t { KeepEax = 1, KeepEdx = 2, KeepEaxUpper = 4 };
template <class R>
constexpr std::uint32_t KeepFor() {
    if constexpr (std::is_void_v<R> || std::is_floating_point_v<R>) return KeepEax | KeepEdx;
    else if constexpr (sizeof(R) == 1) return KeepEaxUpper | KeepEdx;
    else if constexpr (sizeof(R) <= 4) return KeepEdx;
    else return 0;
}
template <class R, class... A> constexpr std::uint32_t KeepMask(R(__fastcall*)(A...)) { return KeepFor<R>(); }
template <class R, class... A> constexpr std::uint32_t KeepMask(R(__cdecl*)(A...)) { return KeepFor<R>(); }
template <class R, class... A> constexpr std::uint32_t KeepMask(R(__stdcall*)(A...)) { return KeepFor<R>(); }

struct Site {
    const char* owner;        // grupo de configuración (clase)
    const char* name;
    std::uint32_t va;         // dirección original, base 0x400000
    std::uint8_t length;      // bytes de prólogo que se mueven al trampolín (>= 5)
    std::uint8_t bytes[16];   // bytes esperados, sin reubicar
    std::int8_t rel;          // posición de un rel32 de CALL/JMP dentro del prólogo, o -1
    std::int8_t reloc;        // posición de una dirección absoluta reubicable, o -1
    bool shadow;              // admite Shadow
    const char* blocked;      // motivo por el que no se puede instalar, o nullptr
    void* detour;
    std::uint32_t keep;       // KeepMask del detour
    bool regs;                // detour es un RegHandler (hooks/Bridge.h)
    // Estado en ejecución.
    Mode requested;
    Mode mode;
    std::uint8_t* target;
    std::uint8_t* trampoline;
    std::uint8_t saved[16];
    std::uint8_t* entry;      // destino del salto: carga el sitio y entra en ReIVBridge
    volatile long calls, comparisons, mismatches;
};

// Todos los sitios registrados (definidos en hooks/ReplacementDetours.cpp).
const std::vector<Site*>& Sites();

// Aplica el texto de configuración: fija Site::requested. Las líneas que no se
// reconocen se devuelven en errors.
void Configure(const char* text, std::vector<std::string>& errors);
// Instala el sitio en target según requested. relocationDelta = base del módulo - 0x400000.
// Devuelve nullptr o el motivo por el que queda en Off.
const char* Install(Site& site, void* target, std::uint32_t relocationDelta);
// Restaura los bytes originales. Falla si otro código reescribió la entrada.
bool Remove(Site& site);

void OpenLog(const wchar_t* path);
void LogLine(const char* format, ...);
// Escribe los contadores de los sitios instalados si han cambiado.
void Dump();
void ReportMismatch(Site& site, const void* mine, const void* theirs, std::size_t size);

// ---- ayudas de los detours --------------------------------------------------
inline bool Count(Site& site) {
    InterlockedIncrement(&site.calls);
    return site.mode == Mode::Shadow;
}

inline void Compare(Site& site, const void* mine, const void* theirs, std::size_t size) {
    InterlockedIncrement(&site.comparisons);
    if (std::memcmp(mine, theirs, size) != 0) ReportMismatch(site, mine, theirs, size);
}

// Conserva la pila x87, sus banderas y MXCSR alrededor de nuestra ejecución en Shadow,
// para que la original vea el mismo estado que sin hook.
struct FloatState {
    __declspec(align(16)) unsigned char area[512];
    void Save() { _fxsave(area); }
    void Restore() const { _fxrstor(area); }
};

// Sombra de una función que solo lee: ambas se ejecutan sobre el estado real.
template <class R, class Ours, class Original>
R ShadowRead(Site& site, Ours ours, Original original) {
    FloatState state;
    state.Save();
    const R mine = ours();
    state.Restore();
    const R theirs = original();
    Compare(site, &mine, &theirs, sizeof(R));
    return theirs;
}

// Sombra de una función que solo escribe dentro de [object, object + Window) y no
// llama a nada: la nuestra trabaja sobre una copia y después se comparan las dos.
template <std::size_t Window, class Ours, class Original>
void ShadowWrite(Site& site, void* object, Ours ours, Original original) {
    __declspec(align(16)) unsigned char copy[Window];
    std::memcpy(copy, object, Window);
    FloatState state;
    state.Save();
    ours(static_cast<void*>(copy));
    state.Restore();
    original();
    Compare(site, copy, object, Window);
}

}  // namespace reiv::hooks
