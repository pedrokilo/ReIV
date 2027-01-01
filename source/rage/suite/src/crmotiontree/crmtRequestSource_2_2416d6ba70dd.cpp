#include "crmtRequestSource_2_2416d6ba70dd.h"

namespace reiv { namespace rage {
using namespace abi;

namespace {
void AddReference(void* node) { Write16(node, 4, static_cast<std::uint16_t>(Read16(node, 4) + 1)); }
}  // namespace

void crmtRequestSource2::AddChild(void* child, void* parent, std::uint32_t append,
                                  const crmtRequestSource2Dependencies& deps) {
    AddReference(child);
    deps.call00510CC0(child);
    std::uint32_t last = Read32(parent, 0x1C);
    if (last && static_cast<std::uint8_t>(append)) {
        while (const std::uint32_t next = Read32(Pointer(last), 0x10)) last = next;
        Write32(Pointer(last), 0x10, Address(child));
    } else {
        if (last) Write32(child, 0x10, last);
        Write32(parent, 0x1C, Address(child));
    }
    Write32(child, 0x0C, Address(parent));
}

void crmtRequestSource2::GenerateSources(void* self, void* tree, void* oldNode, void* node,
                                         const crmtRequestSource2Dependencies& deps) {
    const auto generate = [&](std::uint32_t source) {
        return crmtRequest::GenerateNode(nullptr, tree, Pointer(source), deps.request);
    };
    const std::uint32_t first = Read32(self, 0x14);
    if (first && Read32(self, 0x18)) {
        void* const a = generate(first);
        void* const b = generate(Read32(self, 0x18));
        AddChild(a, node, 1, deps);
        AddChild(b, node, 1, deps);
        if (oldNode) deps.call00510D50(oldNode, node, 1);
        return;
    }
    const std::uint32_t second = Read32(self, 0x18);
    const std::uint32_t source = second ? second : first;
    if (!source) return;
    void* const child = generate(source);
    AddReference(oldNode);
    deps.call00510D50(oldNode, node, 0);
    // El nodo anterior ocupa la posición del origen que falta.
    AddChild(second ? oldNode : child, node, 1, deps);
    AddChild(second ? child : oldNode, node, 1, deps);
    deps.call0050CB00(oldNode);
}
} }
