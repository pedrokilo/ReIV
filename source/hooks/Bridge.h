#pragma once
// Puentes de registros de las sustituciones (docs/Hooks.md, "Puentes"). Es el único sitio
// del proyecto, junto con Bridge.cpp, donde se permite ensamblador.
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace reiv::hooks {

// Estado de la entrada de un sitio: registros del llamador y su pila. Un manejador de
// registros lee de aquí sus argumentos y solo escribe las salidas de la original; el resto
// vuelve al llamador tal como llegó.
struct Frame {
    std::uint32_t xmm[8][4];
    std::uint32_t edi, esi, ebx, edx, ecx, eax, ebp;
    const void* site;
    std::uint32_t ret;
    std::uint32_t args[1];  // args[i] = [esp + 4 + 4*i] a la entrada
};
// Manejador de un sitio cuya original recibe o devuelve por registro. Devuelve los bytes
// que la original quita de la pila con RET n (0 si limpia el llamador).
using RegHandler = std::uint32_t(__cdecl*)(Frame&);

// Llamada de la reconstrucción a una original con convención por registro.
struct Regs {
    std::uint32_t eax, ecx, edx, ebx, esi, edi;
    std::uint32_t xmm[8][4];
};
// Carga r, apila args[0..count) (args[0] queda en [esp]), llama a target y deja en r los
// registros a la vuelta. Vale con RET n y con limpieza del llamador. Si st0 no es nulo,
// retira el resultado x87 y lo guarda ahí.
void __cdecl RegCall(Regs& r, const void* target, const std::uint32_t* args, std::uint32_t count, float* st0);

inline void Call(Regs& r, const void* target) { RegCall(r, target, nullptr, 0, nullptr); }
template <std::size_t N>
inline void Call(Regs& r, const void* target, const std::uint32_t (&args)[N]) {
    RegCall(r, target, args, static_cast<std::uint32_t>(N), nullptr);
}

inline std::uint32_t U32(const void* p) { return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(p)); }
template <class T = void>
inline T* Ptr(std::uint32_t value) { return reinterpret_cast<T*>(static_cast<std::uintptr_t>(value)); }
inline float AsFloat(std::uint32_t value) {
    float f;
    std::memcpy(&f, &value, 4);
    return f;
}

}  // namespace reiv::hooks

// Entrada común de todos los sitios instalados: [esp] = Site*, [esp+4] = retorno.
extern "C" void ReIVBridge();
