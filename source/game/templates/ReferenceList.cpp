#include "ReferenceList.h"

namespace reiv {
namespace {
ReferenceNode** Head(void* self) { return reinterpret_cast<ReferenceNode**>(static_cast<unsigned char*>(self) + 0x30); }
}

void ReferenceList::Enter009E6480(const ReferenceListDependencies& deps) { ++*deps.global0163955C; }
void ReferenceList::Leave009E6490(const ReferenceListDependencies& deps) { --*deps.global0163955C; }

ReferenceNode* ReferenceList::Add(void* self, std::uint32_t value, const ReferenceListDependencies& deps) {
    Enter009E6480(deps);
    ReferenceNode* const node = *deps.global01639550;
    if (node) {  // sin nodos libres no se hace nada
        *deps.global01639550 = node->field_0;
        node->field_0 = *Head(self);
        *Head(self) = node;
        node->field_4 = value;
    }
    Leave009E6490(deps);
    return node;
}

ReferenceNode* ReferenceList::Remove(void* self, std::uint32_t value, const ReferenceListDependencies& deps) {
    Enter009E6480(deps);
    ReferenceNode** link = Head(self);
    ReferenceNode* node = *link;
    while (node && node->field_4 != value) {
        link = &node->field_0;
        node = node->field_0;
    }
    if (node) {  // solo la primera coincidencia
        *link = node->field_0;
        node->field_0 = *deps.global01639550;
        *deps.global01639550 = node;
        node->field_4 = 0;
    }
    Leave009E6490(deps);
    return node;
}
}
