#include "CPool.h"

namespace reiv {
namespace {
std::uint32_t U(const void* p) { return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(p)); }
void* P(std::uint32_t a) { return reinterpret_cast<void*>(static_cast<std::uintptr_t>(a)); }
}

void* CPool::New() {
    const std::int32_t count = m_nCount;
    std::int32_t slot = m_nTop;
    bool wrapped = false;
    do {
        slot = static_cast<std::int32_t>(static_cast<std::uint32_t>(slot) + 1u);
        if (slot == count) {
            slot = 0;
            if (wrapped) return nullptr;  // lleno: no se escribe nada
            wrapped = true;
        }
    } while (!(m_pFlags[slot] & 0x80));
    m_pFlags[slot] &= 0x7F;
    Sub0041F180(slot, (m_pFlags[slot] & 0x7Fu) + 1u);
    const std::uint32_t size = static_cast<std::uint32_t>(m_nEntrySize);
    m_nUsed = static_cast<std::int32_t>(static_cast<std::uint32_t>(m_nUsed) + 1u);
    const std::uint32_t object = U(m_pObjects) + size * static_cast<std::uint32_t>(slot);
    m_nTop = slot;
    return P(object);
}

std::uint32_t CPool::Sub0041F180(std::int32_t slot, std::uint32_t generation) {
    // La generación 0 se salta: 0, 1 y los que valgan eso en 7 bits quedan en 1.
    const std::uint32_t value = (generation & 0x7F) <= 1 ? 1u : generation & 0x7F;
    std::uint8_t* const flag = static_cast<std::uint8_t*>(P(U(m_pFlags) + static_cast<std::uint32_t>(slot)));
    *flag = static_cast<std::uint8_t>((*flag & 0x80) | value);
    return value;
}

void* CPool::GetAt(std::int32_t handle) const {
    const std::int32_t slot = handle >> 8;
    if (*static_cast<const std::uint8_t*>(P(U(m_pFlags) + static_cast<std::uint32_t>(slot)))
        != static_cast<std::uint8_t>(handle)) return nullptr;
    return P(U(m_pObjects) + static_cast<std::uint32_t>(m_nEntrySize) * static_cast<std::uint32_t>(slot));
}

std::int32_t CPool::GetIndex(const void* object) const {
    return static_cast<std::int32_t>(U(object) - U(m_pObjects)) / m_nEntrySize;
}

std::int32_t CPool::Thunk00B25790(const void* object) const { return GetIndex(object); }

std::int32_t CPool::Delete00448300(const void* object) {
    const std::int32_t slot = GetIndex(object);  // el original lo calcula en línea
    *static_cast<std::uint8_t*>(P(U(m_pFlags) + static_cast<std::uint32_t>(slot))) |= 0x80;
    m_nUsed = static_cast<std::int32_t>(static_cast<std::uint32_t>(m_nUsed) - 1u);
    if (slot < m_nTop) m_nTop = slot;
    return slot;
}

std::int32_t CPool::Delete00C79660(const void* object) {
    const std::int32_t slot = Thunk00B25790(object);
    *static_cast<std::uint8_t*>(P(U(m_pFlags) + static_cast<std::uint32_t>(slot))) |= 0x80;
    m_nUsed = static_cast<std::int32_t>(static_cast<std::uint32_t>(m_nUsed) - 1u);
    if (slot < m_nTop) m_nTop = slot;
    return slot;
}
}
