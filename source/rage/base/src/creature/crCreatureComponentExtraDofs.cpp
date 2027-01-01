#include "crCreatureComponentExtraDofs.h"

namespace reiv { namespace rage { namespace crCreatureComponentExtraDofsTypes {
using namespace abi;

namespace {
using Class = crCreatureComponentExtraDofs;

// Destructor virtual (ranura 0, flags = 1) de field_C y field_10.
std::uint32_t DeleteMember(void* self, std::size_t offset, std::uint32_t result) {
    void* const member = Pointer(Read32(self, offset));
    if (!member) return result;
    result = reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*, std::uint32_t)>(Slot(member, 0))(member, nullptr, 1);
    Write32(self, offset, 0);
    return result;
}

void* NewBlock(const ExtraDofsDependencies& deps) {
    return Allocate(deps.threadSlots(deps.context), 0x14, 0x10, 0);
}

void* NewFrame(const ExtraDofsDependencies& deps) {
    void* const frame = NewBlock(deps);
    if (!frame) return nullptr;
    Write32(frame, 0x00, deps.vtable00EB94D4);
    Write32(frame, 0x04, 0);
    Write32(frame, 0x08, 0);
    Write32(frame, 0x0C, 0);
    Write16(frame, 0x10, 0);
    Write16(frame, 0x12, 0);
    return frame;
}

std::uint32_t Copy(void* destination, void* source, const ExtraDofsDependencies& deps) {
    void* holder = destination;
    const std::uint32_t signature = Read32(destination, 8);
    if (signature != 0 && signature == Read32(source, 8)) return deps.call00592200(&holder, source);
    return deps.call005922D0(source, &holder);
}
}  // namespace

void* Class::ScalarDeletingDestructor(void* self, std::uint32_t flags, const ExtraDofsDependencies& deps) {
    Write32(self, 0, deps.vtable00EB9550);
    DeleteMember(self, 0x0C, 0);
    DeleteMember(self, 0x10, 0);
    Write32(self, 4, 0);
    Write32(self, 8, 0);
    Write32(self, 0, deps.vtable00EB94EC);
    if (flags & 1u) Free(deps.threadSlots(deps.context), self);
    return self;
}

void* Class::Create(const ExtraDofsDependencies& deps) {
    void* const self = NewBlock(deps);
    if (!self) return nullptr;
    Write32(self, 8, 0);
    Write32(self, 4, 4);
    Write32(self, 0, deps.vtable00EB9550);
    deps.call00524C80(static_cast<unsigned char*>(self) + 0x0C);
    deps.call00524C80(static_cast<unsigned char*>(self) + 0x10);
    return self;
}

std::uint32_t Class::PlacementConstruct(void* memory, const ExtraDofsDependencies& deps) {
    if (!memory) return 0;
    Write32(memory, 8, 0);
    Write32(memory, 4, 0);
    Write32(memory, 0, deps.vtable00EB9550);
    deps.call00524C80(static_cast<unsigned char*>(memory) + 0x0C);
    return deps.call00524C80(static_cast<unsigned char*>(memory) + 0x10);
}

void* Class::Clone(const void* self, const ExtraDofsDependencies& deps) {
    void* const copy = NewBlock(deps);
    if (!copy) return nullptr;
    Write32(copy, 0, deps.vtable00EB94EC);
    Write32(copy, 4, Read32(self, 4));
    Write32(copy, 8, Read32(self, 8));
    Write32(copy, 0, deps.vtable00EB9550);
    Write32(copy, 0x0C, Read32(self, 0x0C));
    Write32(copy, 0x10, Read32(self, 0x10));
    return copy;
}

std::uint32_t Class::Slot10(const ExtraDofsDependencies& deps) { return deps.descriptor01089FBC; }

std::uint32_t Class::Initialize(void* self, std::uint32_t argument, void* source, const ExtraDofsDependencies& deps) {
    reinterpret_cast<void(__fastcall*)(void*, void*, std::uint32_t)>(Slot(self, 1))(self, nullptr, argument);
    Write32(self, 0x0C, Address(NewFrame(deps)));
    void* const second = NewFrame(deps);
    Write32(self, 0x10, Address(second));
    if (!source) return Address(second);

    deps.call0058CAB0(Pointer(Read32(self, 0x0C)), source, 1, 0);
    Copy(Pointer(Read32(self, 0x0C)), source, deps);
    deps.call0058CAB0(Pointer(Read32(self, 0x10)), source, 1, 0);
    return Copy(Pointer(Read32(self, 0x10)), source, deps);
}

std::uint32_t Class::Release(void* self) {
    std::uint32_t result = DeleteMember(self, 0x0C, 0);
    result = DeleteMember(self, 0x10, result);
    Write32(self, 4, 0);
    Write32(self, 8, 0);
    return result;
}

std::uint32_t Class::Slot4(void* self, void* argument0, void* argument1, const ExtraDofsDependencies& deps) {
    void* holder = Pointer(Read32(self, 0x10));
    return deps.call0058E1F0(&holder, argument0, argument1);
}

std::uint32_t Class::Slot5(void* self, void* argument0, void* argument1, const ExtraDofsDependencies& deps) {
    return deps.call0058E1F0(&argument0, Pointer(Read32(self, 0x10)), argument1);
}

std::uint32_t Class::Slot6(void* self, void* argument0, std::uint32_t argument1, const ExtraDofsDependencies& deps) {
    return deps.call0058CAB0(argument0, Pointer(Read32(self, 0x0C)), 0, argument1);
}

std::uint32_t Class::Slot7(void* self, void* argument0, void* argument1, const ExtraDofsDependencies& deps) {
    return deps.call0058E1F0(&argument0, Pointer(Read32(self, 0x0C)), argument1);
}

std::uint32_t Class::Slot8(void* self, const ExtraDofsDependencies& deps) {
    void* const source = Pointer(Read32(self, 0x0C));
    return Copy(Pointer(Read32(self, 0x10)), source, deps);
}

} } }
