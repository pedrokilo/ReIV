#pragma once
#include <cstdint>

// GTA IV PC 1.0.7.0, x86. Lista de referencias en this+0x30 (docs/MemoryMap/EngineBase.md, P2).
// Nombre de clase y de funciones descriptivos: no hay símbolo ni RTTI que confirme el dueño.
namespace reiv {
struct ReferenceNode {
    ReferenceNode* field_0;      // siguiente
    std::uint32_t field_4;       // valor guardado (puntero del que referencia)
};
struct ReferenceListDependencies {
    ReferenceNode** global01639550;  // cabeza de la lista de nodos libres
    std::int32_t* global0163955C;    // contador que sube al entrar y baja al salir
};
class ReferenceList {
public:
    static void Enter009E6480(const ReferenceListDependencies& deps);  // 0x009E6480
    static void Leave009E6490(const ReferenceListDependencies& deps);  // 0x009E6490
    // Ambas devuelven lo que queda en EAX: el nodo movido o 0.
    static ReferenceNode* Add(void* self, std::uint32_t value, const ReferenceListDependencies& deps);     // 0x009E6550
    static ReferenceNode* Remove(void* self, std::uint32_t value, const ReferenceListDependencies& deps);  // 0x009E6580
};
}
