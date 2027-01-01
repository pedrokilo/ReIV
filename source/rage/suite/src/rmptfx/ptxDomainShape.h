#pragma once
#include <cstdint>
#include <xmmintrin.h>

// Código común de rage::ptxDomainVortex y rage::ptxDomainSphere (hijas de rage::ptxDomain).
// La aritmética del original es SSE escalar: se usan intrínsecos para conservar el orden de los
// operandos (importa con NaN).
namespace reiv { namespace rage {

struct ptxDomainChildDependencies {
    void* context;
    std::uint32_t vtable00EB85C0;                   // rage::ptxDomainVortex
    std::uint32_t vtable00EB8600;                   // rage::ptxDomainSphere
    const float* global00E93650;                    // 1.0f
    const float* global00EBE440;                    // 2^-22
    const float* global00EBE274;                    // 2^-23
    const float* global00EBE128;                    // pi/180
    std::uint32_t* global0108BCB0;                  // 2 palabras: estado del generador aleatorio
    const std::uint32_t* global018A848C;
    const std::uint32_t* global018A8490;
    void* const* (*threadSlots)(void* context);
    // this en ESI, stdcall(argumento, forma).
    void (*call00557300)(void* context, void* self, std::uint32_t argument, std::uint32_t shape);
    // rage::ptxDomain::Slot1, ya reconstruida.
    void (*call00557F80)(void* context, void* self);
    // thiscall(): normaliza 3 floats.
    void (*call0042F5D0)(void* context, float* vector);
    // EDX = fila, EDI = índice, 4 argumentos en pila (conjunto, salida de 4 floats, tiempo, miembro).
    std::uint32_t (*call00557230)(void* context, std::uint32_t set, float* out, float time, void* member,
        std::uint32_t row, std::uint32_t index);
    // thiscall(eje, ángulo): construye 3 filas de 4 floats.
    void (*call00528550)(void* context, float* matrix, const float* axis, float angle);
    // thiscall(matriz); EAX = la matriz pasada.
    std::uint32_t (*call00424CA0)(void* context, void* self, const float* matrix);
    std::uint32_t (*call00513430)(void* context, void* self, const void* matrix);
};

namespace ptx_domain_shape {
inline unsigned char* At(void* base, unsigned offset) { return static_cast<unsigned char*>(base) + offset; }
inline float* F(void* base, unsigned offset) { return reinterpret_cast<float*>(At(base, offset)); }
inline __m128 Ld(const void* p) { return _mm_load_ss(static_cast<const float*>(p)); }
inline __m128 Add(__m128 a, __m128 b) { return _mm_add_ss(a, b); }
inline __m128 Sub(__m128 a, __m128 b) { return _mm_sub_ss(a, b); }
inline __m128 Mul(__m128 a, __m128 b) { return _mm_mul_ss(a, b); }
inline void St(void* p, __m128 v) { _mm_store_ss(static_cast<float*>(p), v); }

// Constructor común: 0x00558CC0 y 0x005592B0.
void* Construct(void* self, std::uint32_t argument, std::uint32_t shape, std::uint32_t vtable,
    const ptxDomainChildDependencies& deps);
// Busca el tramo de un keyframe (datos en +0x18, cuenta en +0x1C) y evalúa valor + pendiente * dt.
// `deltaFirst` reproduce el orden dt * pendiente de la componente x.
void Evaluate(const unsigned char* keyframe, float time, float* out, bool deltaFirst);
// Evaluación de los dos keyframes, copias a +0xF0/+0x130, escala y matriz identidad en +0xB0.
std::uint32_t Prepare(void* self, float time, unsigned second, bool sphere,
    const ptxDomainChildDependencies& deps);
// Traslación/transformación final con la matriz del llamante.
std::uint32_t Finish(void* self, const void* matrix, std::uint32_t eax, bool vortex,
    const ptxDomainChildDependencies& deps);
}
} }
