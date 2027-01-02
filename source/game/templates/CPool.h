#pragma once
#include <cstdint>

// GTA IV PC 1.0.7.0, x86. Pool genérico (docs/MemoryMap/EngineBase.md, P2).
// Nombre de clase y de campos: IV-SDK (CPool.h). No tiene vtable ni RTTI.
namespace reiv {
class CPool {
public:
    std::uint8_t* m_pObjects;    // +0x00
    std::uint8_t* m_pFlags;      // +0x04: bit 7 = hueco libre, bits 0-6 = generación
    std::int32_t m_nCount;       // +0x08
    std::int32_t m_nEntrySize;   // +0x0C
    std::int32_t m_nTop;         // +0x10: cursor de búsqueda
    std::int32_t m_nUsed;        // +0x14
    std::uint8_t m_bAllocated;   // +0x18
    std::uint8_t pad[3];

    void* New();                                                // 0x00439CB0
    // Devuelve el EAX que deja el original (la generación escrita).
    std::uint32_t Sub0041F180(std::int32_t slot, std::uint32_t generation);  // 0x0041F180
    void* GetAt(std::int32_t handle) const;                     // 0x00426700
    // Las dos Delete devuelven el índice, que es lo que queda en EAX.
    std::int32_t Delete00448300(const void* object);            // 0x00448300
    std::int32_t Delete00C79660(const void* object);            // 0x00C79660
    std::int32_t Thunk00B25790(const void* object) const;       // 0x00B25790 (jmp a GetIndex)
    std::int32_t GetIndex(const void* object) const;            // 0x0096C730
};
static_assert(sizeof(void*) != 4 || sizeof(CPool) == 0x1C, "CPool layout");
}
