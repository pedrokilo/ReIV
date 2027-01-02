// Enlaces de las dependencias de la base del motor a las direcciones del juego (hooks::Map). Los externos
// que reciben argumentos en registro pasan por RegCall (Bridge.h).
#include "Replacements.h"
#include "ReplacementsBatch9.h"
#include "Bridge.h"

namespace reiv::hooks {
namespace {
using u32 = std::uint32_t;
u32 Address(u32 va) { return abi::Address(Map(va)); }
u32* Global(u32 va) { return static_cast<u32*>(Map(va)); }
void* const* Slots(void*) { return ThreadSlotsBinding(nullptr); }

// 0x004503C0: clave en EAX, mapa en ECX y puntero al valor en la pila (ret 4).
void Insert004503C0(void*, void* map, void* key, const u32* value) {
    Regs r = {}; r.eax = U32(key); r.ecx = U32(map);
    const u32 a[] = { U32(value) }; Call(r, Map(0x4503C0), a);
}
void* Create005C9D10(void*, const void* item) {
    return reinterpret_cast<void*(__cdecl*)(const void*)>(Map(0x5C9D10))(item);
}
}  // namespace

rage::engineMemoryDependencies MakeengineMemoryDependencies() { return { nullptr, Slots, Address(0xD52950) }; }
ReferenceListDependencies MakeReferenceListDependencies() {
    return { static_cast<ReferenceNode**>(Map(0x1639550)), static_cast<std::int32_t*>(Map(0x163955C)) };
}
rage::cStringDependencies MakecStringDependencies() { return { nullptr, Slots }; }
rage::atStringBufferDependencies MakeatStringBufferDependencies() { return { nullptr, Slots }; }
rage::atStringMapDependencies MakeatStringMapDependencies() { return { nullptr, Slots, Insert004503C0 }; }
rage::atHashTableDependencies MakeatHashTableDependencies() {
    return { nullptr, Slots, Global(0x1983328), Global(0x198332C), Global(0x1983330), Global(0x1983334) };
}
rage::atStringArrayDependencies MakeatStringArrayDependencies() { return { nullptr, Slots, Create005C9D10 }; }
rage::datResourceDependencies MakedatResourceDependencies() {
    return { nullptr, Slots, reinterpret_cast<void(__cdecl*)(const void*, u32, u32)>(Map(0x5A8CB0)), Map(0xE9EC6C) };
}
rage::pgBaseDependencies MakepgBaseDependencies() {
    return { MakedatResourceDependencies(), Address(0xDB43E8), Address(0xD52950) };
}

}  // namespace reiv::hooks
