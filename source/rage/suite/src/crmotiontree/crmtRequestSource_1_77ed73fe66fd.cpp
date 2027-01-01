#include "crmtRequestSource_1_77ed73fe66fd.h"

namespace reiv { namespace rage {
using namespace abi;

namespace {
void AddReference(void* node) { Write16(node, 4, static_cast<std::uint16_t>(Read16(node, 4) + 1)); }
// Añade `child` al final de la lista de hijos de `node` (+0x1C, hermanos en +0x10).
void Append(void* node, void* child) {
    std::uint32_t last = Read32(node, 0x1C);
    if (!last) {
        Write32(node, 0x1C, Address(child));
    } else {
        while (const std::uint32_t next = Read32(Pointer(last), 0x10)) last = next;
        Write32(Pointer(last), 0x10, Address(child));
    }
    Write32(child, 0x0C, Address(node));
}
}  // namespace

void crmtRequestSource1::GenerateSource(void* self, void* tree, void* oldNode, void* node,
                                        const crmtRequestSource1Dependencies& deps) {
    if (const std::uint32_t source = Read32(self, 0x14)) {
        void* const child = crmtRequest::GenerateNode(nullptr, tree, Pointer(source), deps.request);
        AddReference(child);
        deps.call00510CC0(child);
        Append(node, child);
        if (oldNode) deps.call00510D50(oldNode, node, 1);
    } else {
        AddReference(oldNode);
        deps.call00510D50(oldNode, node, 0);
        AddReference(oldNode);
        deps.call00510CC0(oldNode);
        Append(node, oldNode);
        deps.call0050CB00(oldNode);
    }
}
} }
