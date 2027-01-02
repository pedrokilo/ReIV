#include "fragDrawable.h"

// GTA IV PC 1.0.7.0, x86. Banco: reversing/Classes/fragDrawable.

namespace reiv { namespace rage {
namespace {
// `add [self+offset], GetFixup([self+offset])`: el campo se relee tras la llamada.
void Relocate(void* self, std::size_t offset, const void* resource, const datResourceDependencies& deps) {
    const std::uint32_t pointer = abi::Read32(self, offset);
    if (!pointer) return;
    const std::uint32_t fixup = datResource::GetFixup(resource, pointer, deps);
    abi::Write32(self, offset, abi::Read32(self, offset) + fixup);
}
void* Field(void* self, std::size_t offset) { return static_cast<unsigned char*>(self) + offset; }
}  // namespace

void* fragDrawable::DeletingDestructor(void* self, std::uint32_t flags, const fragDrawableDependencies& deps) {
    deps.destructor00552230(deps.context, self);
    if ((flags & 1u) && self) abi::Free(deps.resource.threadSlots(deps.resource.context), self);
    return self;
}

std::uint32_t fragDrawable::FindByName(void* self, std::uint32_t name, const fragDrawableDependencies& deps) {
    const std::uint32_t key = name;
    return deps.find00553560(deps.context, Field(self, 0xD4), &key);
}

std::uint32_t fragDrawable::Load(void* self, std::uint32_t a, std::uint32_t b, std::uint32_t c,
                                 const fragDrawableDependencies& deps) {
    return deps.load00635500(self, nullptr, a, b, c);
}

void* fragDrawable::ResourceConstructor(void* self, std::uint32_t argument, const void* resource,
                                        const fragDrawableDependencies& deps) {
    deps.baseConstructor006361C0(deps.context, self, argument);
    abi::Write32(self, 0, deps.vtable00EB813C);
    deps.fixup005535D0(Field(self, 0xC0));
    deps.fixup00552FE0(Field(self, 0xC4), nullptr, resource, 1);
    deps.fixup00553350(deps.context, Field(self, 0xD4));
    Relocate(self, 0xE0, resource, deps.resource);
    deps.fixup00553660(deps.context, Field(self, 0xE4));
    Relocate(self, 0xE8, resource, deps.resource);
    Relocate(self, 0xCC, resource, deps.resource);
    return self;
}
} }
