#include "crCreatureComponentBlendShapes.h"
#include <cstring>
#include "core/X87.h"

namespace reiv { namespace rage { namespace crCreatureComponentBlendShapesTypes {
using namespace abi;

namespace {
using Class = crCreatureComponentBlendShapes;

unsigned char* At(std::uint32_t address) { return static_cast<unsigned char*>(Pointer(address)); }
float ReadFloat(const void* base, std::size_t offset) {
    float value;
    std::memcpy(&value, static_cast<const unsigned char*>(base) + offset, 4);
    return value;
}
// FLD + FSTP: la copia x87 convierte un NaN señalizador en silencioso.
void CopyX87(const void* source, void* destination) {
    const float value = core::x87::Load(*static_cast<const float*>(source));
    std::memcpy(destination, &value, 4);
}

// Ranura 3 del asignador; devuelve su EAX.
std::uint32_t FreeMemory(void* memory, const BlendShapesDependencies& deps) {
    void* const allocator = ThreadAllocator(deps.threadSlots(deps.context));
    return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*, void*)>(Slot(allocator, 3))(allocator, nullptr, memory);
}
// Recurso en carga del hilo: campo 4 del bloque TLS.
void* CurrentResource(const BlendShapesDependencies& deps) {
    return Pointer(Read32(deps.threadSlots(deps.context)[0], 4));
}
// Reubica un puntero cargado desde un recurso; si su dirección no pertenece a él, lo anula.
void Relocate(void* self, std::size_t offset, const BlendShapesDependencies& deps) {
    void* const resource = CurrentResource(deps);
    void* const field = static_cast<unsigned char*>(self) + offset;
    if (resource && deps.call0043B4C0(Pointer(Read32(resource, 0)), nullptr, field) != 0xFFFFFFFFu) {
        const std::uint32_t value = Read32(field, 0);
        if (value) {
            const std::uint32_t delta = deps.call0043B540(resource, nullptr, value);
            Write32(field, 0, Read32(field, 0) + delta);
        }
        return;
    }
    Write32(field, 0, 0);
}
void Reset(void* self, const BlendShapesDependencies& deps) {
    Write32(self, 8, 0);
    Write32(self, 4, 3);
    Write32(self, 0, deps.vtable00EB951C);
    Write32(self, 0x0C, 0);
    Write16(self, 0x10, 0);
    Write16(self, 0x12, 0);
    Relocate(self, 0x14, deps);
    Relocate(self, 0x18, deps);
}
constexpr std::uint32_t kField20Default = 0x3C23D70Au;  // 0.01f

// Recorre field_14->meshes (puntero en +4, cuenta u16 en +8).
void ForEachMesh(const void* self, void (*call)(void*)) {
    const unsigned char* const model = At(Read32(self, 0x14));
    for (std::uint32_t i = 0; i < Read16(model, 8); ++i) call(Pointer(Read32(At(Read32(model, 4)), i * 4)));
}
void* FirstNode(const void* map, std::uint32_t& bucket) {
    const std::uint32_t count = Read16(map, 4);
    for (; bucket < count; ++bucket) {
        void* const node = Pointer(Read32(At(Read32(map, 0)), bucket * 4));
        if (node) return node;
    }
    return nullptr;
}
// Siguiente nodo; al agotar la cadena pasa a la cubeta siguiente (bucket queda en la final).
void* NextNode(const void* node, const void* map, std::uint32_t& bucket, std::uint32_t& end) {
    void* next = Pointer(Read32(node, 8));
    if (next) return next;
    const std::uint32_t count = Read16(map, 4);
    for (end = bucket + 1; end < count; ++end) {
        next = Pointer(Read32(At(Read32(map, 0)), bucket * 4 + 4));
        ++bucket;
        if (next) break;
    }
    return next;
}
// Copia de una entrada en el orden original: 8, 8 y 4 bytes.
void CopyEntry(void* destination, const void* source) {
    std::uint64_t half;
    std::memcpy(&half, source, 8);
    std::memcpy(destination, &half, 8);
    std::memcpy(&half, static_cast<const unsigned char*>(source) + 8, 8);
    std::memcpy(static_cast<unsigned char*>(destination) + 8, &half, 8);
    Write32(destination, 0x10, Read32(source, 0x10));
}
// Busca en los dofs del frame el de cada entrada (tipo 0x15).
template <class Body>
std::uint32_t ForEachDof(void* self, void* frame, const BlendShapesDependencies& deps, Body body) {
    std::uint32_t result = 0;
    for (std::uint32_t i = 0; i < Read16(self, 0x10); ++i) {
        unsigned char* const entry = At(Read32(self, 0x0C)) + i * 0x14;
        void* const dof = deps.call0058D7C0(frame, Read16(entry, 0), 0x15);
        result = Address(dof);
        if (dof) body(entry, dof);
    }
    return result;
}
}  // namespace

void Class::DefaultConstruct(void* self, const BlendShapesDependencies& deps) {
    Reset(self, deps);
    Write32(self, 0x1C, 0);
    Write32(self, 0x28, 0);
    Write32(self, 0x2C, 0);
    Write32(self, 0x20, kField20Default);
    Write32(self, 0x24, 100);
}

void* Class::ScalarDeletingDestructor(void* self, std::uint32_t flags, const BlendShapesDependencies& deps) {
    Write32(self, 0, deps.vtable00EB951C);
    Release(self, deps);
    if (Read16(self, 0x12) != 0 && Read32(self, 0x0C)) FreeMemory(Pointer(Read32(self, 0x0C)), deps);
    Write32(self, 0, deps.vtable00EB94EC);
    if (flags & 1u) FreeMemory(self, deps);
    return self;
}

void* Class::Construct(void* self, std::uint32_t argument0, std::uint32_t argument1, void* source,
                       const BlendShapesDependencies& deps) {
    Reset(self, deps);
    Write32(self, 0x1C, 0);
    Write32(self, 0x20, kField20Default);
    Write32(self, 0x24, 100);
    Write32(self, 0x28, 0);
    Write32(self, 0x2C, 0);
    Initialize(self, argument0, argument1, source, deps);
    return self;
}

void* Class::BaseResourceConstruct(void* self, const BlendShapesDependencies& deps) {
    Write32(self, 0, deps.vtable00EB94EC);
    Relocate(self, 8, deps);
    return self;
}

void* Class::ResourceConstruct(void* self, void* resource, const BlendShapesDependencies& deps) {
    BaseResourceConstruct(self, deps);
    Write32(self, 0, deps.vtable00EB951C);
    const std::uint32_t entries = Read32(self, 0x0C);
    if (entries) {
        const std::uint32_t delta = deps.call0043B540(resource, nullptr, entries);
        Write32(self, 0x0C, Read32(self, 0x0C) + delta);
    }
    Relocate(self, 0x14, deps);
    Relocate(self, 0x18, deps);
    return self;
}

void* Class::Create(const BlendShapesDependencies& deps) {
    void* const self = Allocate(deps.threadSlots(deps.context), 0x30, 0x10, 0);
    if (self) DefaultConstruct(self, deps);
    return self;
}

void* Class::PlacementConstruct(void* resource, void* memory, const BlendShapesDependencies& deps) {
    if (memory) return ResourceConstruct(memory, resource, deps);
    return nullptr;
}

void* Class::Clone(const void* self, const BlendShapesDependencies& deps) {
    void* const copy = Allocate(deps.threadSlots(deps.context), 0x30, 0x10, 0);
    if (copy) CopyConstruct(copy, self, deps);
    return copy;
}

void* Class::CopyConstruct(void* self, const void* source, const BlendShapesDependencies& deps) {
    const unsigned char* const from = static_cast<const unsigned char*>(source);
    unsigned char* const to = static_cast<unsigned char*>(self);
    Write32(to, 0, deps.vtable00EB94EC);
    Write32(to, 4, Read32(from, 4));
    Write32(to, 8, Read32(from, 8));
    Write32(to, 0, deps.vtable00EB951C);
    Write32(to, 0x0C, 0);
    Write16(to, 0x10, 0);
    Write16(to, 0x12, 0);
    CopyEntries(to + 0x0C, from + 0x0C, deps);
    Write32(to, 0x14, Read32(from, 0x14));
    Write32(to, 0x18, Read32(from, 0x18));
    Write32(to, 0x1C, Read32(from, 0x1C));
    CopyX87(from + 0x20, to + 0x20);
    for (std::size_t offset = 0x24; offset <= 0x2C; offset += 4) Write32(to, offset, Read32(from, offset));
    return self;
}

std::uint32_t Class::Slot10(const BlendShapesDependencies& deps) { return deps.descriptor01089FAC; }

std::uint32_t Class::Initialize(void* self, std::uint32_t argument, std::uint32_t field18, void* field14,
                                const BlendShapesDependencies& deps) {
    reinterpret_cast<void(__fastcall*)(void*, void*, std::uint32_t)>(Slot(self, 1))(self, nullptr, argument);
    Write32(self, 0x18, field18);
    Write32(self, 0x14, Address(field14));
    const std::uint16_t capacity = Read16(field14, 0x12);
    void* const entries = capacity ? AllocateEntries(capacity, deps) : nullptr;
    Write32(self, 0x0C, Address(entries));
    Write16(self, 0x12, capacity);

    BucketIterator iterator{ 0, nullptr, At(Read32(self, 0x14)) + 0x0C };
    deps.call0044EF60(&iterator);
    std::uint32_t bucket = iterator.bucket, end = 0;
    for (void* node = iterator.node; node; node = NextNode(node, iterator.map, bucket, end)) {
        const std::uint16_t key = Read16(node, 0);
        std::uint32_t index = 0;
        unsigned char* slot = nullptr;
        if (Read16(self, 0x10) != 0) {
            const unsigned char* walk = At(Read32(self, 0x0C));
            bool greater = false;
            do {
                if (Read16(walk, 0) > key) { greater = true; break; }
                ++index;
                walk += 0x14;
            } while (index < Read16(self, 0x10));
            if (greater) {
                // Inserta en orden: desplaza una posición las entradas desde index.
                for (std::uint32_t k = Read16(self, 0x10); k > index; --k) {
                    unsigned char* const to = At(Read32(self, 0x0C)) + k * 0x14;
                    CopyEntry(to, to - 0x14);
                }
                Write16(self, 0x10, static_cast<std::uint16_t>(Read16(self, 0x10) + 1));
                slot = At(Read32(self, 0x0C) + index * 0x14);
            }
        }
        if (!slot) {
            const std::uint16_t used = Read16(self, 0x10);
            slot = At(Read32(self, 0x0C) + used * 0x14u);
            Write16(self, 0x10, static_cast<std::uint16_t>(used + 1));
        }
        Write16(slot, 0, key);
    }
    Write32(self, 0x2C, 7);
    return end;
}

std::uint32_t Class::Release(void* self, const BlendShapesDependencies& deps) {
    deps.call00635C50(Read32(self, 0x18), Read32(self, 0x14));
    Write32(self, 0x18, 0);
    Write32(self, 0x14, 0);
    std::uint32_t result = Read32(self, 0x0C);
    if (result) result = FreeMemory(Pointer(result), deps);
    Write32(self, 0x0C, 0);
    Write16(self, 0x10, 0);
    Write16(self, 0x12, 0);
    Write32(self, 4, 0);
    Write32(self, 8, 0);
    return result;
}

std::uint32_t Class::Slot3(void* self, const BlendShapesDependencies& deps) {
    const std::uint32_t period = Read32(self, 0x24);
    if (period) {
        Write32(self, 0x28, Read32(self, 0x28) + 1);
        if (Read32(self, 0x28) >= period) {
            Write32(self, 0x2C, 7);
            Write32(self, 0x28, 0);
        }
    }
    if (Read32(self, 0x2C) & (1u << (Read32(self, 0x1C) & 31u))) {
        ForEachMesh(self, deps.call00659830);
        const std::uint32_t used = Read16(self, 0x10);
        for (std::uint32_t i = 0; i < used; ++i)
            Write32(At(Read32(self, 0x0C) + (Read32(self, 0x1C) + i * 5) * 4), 8, 0);
        Write32(self, 0x2C, Read32(self, 0x2C) & ~(1u << (Read32(self, 0x1C) & 31u)));
    }
    ForEachMesh(self, deps.call006597B0);

    const unsigned char* const map = At(Read32(self, 0x14)) + 0x0C;
    std::uint32_t bucket = 0, end = 0;
    for (void* node = FirstNode(map, bucket); node; node = NextNode(node, map, bucket, end)) {
        // Búsqueda binaria por id; si no está, index = -1 (la entrada anterior a la primera).
        std::int32_t low = 0, high = static_cast<std::int32_t>(Read16(self, 0x10)) - 1, index = -1;
        while (low <= high) {
            const std::int32_t middle = (low + high) >> 1;
            const std::uint16_t id = Read16(At(Read32(self, 0x0C)), static_cast<std::size_t>(middle) * 0x14);
            const std::uint16_t key = Read16(node, 0);
            if (key == id) { index = middle; break; }
            if (key < id) high = middle - 1; else low = middle + 1;
        }
        const std::uint32_t base = Read32(self, 0x0C);
        const std::uint32_t entry = static_cast<std::uint32_t>(index) * 0x14u;
        void* const value = At(base + entry + 4);
        void* const previous = At(base + entry + Read32(self, 0x1C) * 4 + 8);
        const float current = ReadFloat(value, 0), stored = ReadFloat(previous, 0);
        const float difference = current - stored;
        const float distance = 0.0f > difference ? -0.0f - difference : difference;
        const float storedSize = 0.0f > stored ? -0.0f - stored : stored;
        float size = 0.0f > current ? -0.0f - current : current;
        if (1.0f > size) size = 1.0f;
        if (!(size > storedSize)) size = storedSize;
        const float tolerance = size * ReadFloat(self, 0x20);
        // Sin orden (NaN) también actualiza.
        if (!(tolerance >= distance)) {
            deps.call006461B0(Pointer(Read32(node, 4)), difference);
            CopyX87(value, previous);
        }
    }

    ForEachMesh(self, deps.call006597F0);
    deps.call00635B80(Read32(self, 0x18), Read32(self, 0x14));
    ForEachMesh(self, deps.call00659880);
    const std::uint32_t next = Read32(self, 0x1C) + 1;
    Write32(self, 0x1C, next % 3u);
    return next / 3u;
}

std::uint32_t Class::Slot4(void* self, void* frame, const BlendShapesDependencies& deps) {
    return ForEachDof(self, frame, deps, [](unsigned char* entry, void* dof) {
        if (!(Read8(dof, 4) & 0x10)) Write32(entry, 4, Read32(dof, 0x10));
    });
}

std::uint32_t Class::Slot5(void* self, void* frame, const BlendShapesDependencies& deps) {
    return ForEachDof(self, frame, deps, [](unsigned char* entry, void* dof) {
        const float value = core::x87::Load(*reinterpret_cast<const float*>(entry + 4));
        Write8(dof, 4, static_cast<std::uint8_t>(Read8(dof, 4) & 0xEF));
        std::memcpy(static_cast<unsigned char*>(dof) + 0x10, &value, 4);
    });
}

std::uint32_t Class::Slot6(void* self, void* frame, const BlendShapesDependencies& deps) {
    std::uint32_t i = 0;
    if (Read16(self, 0x10) == 0) return 0;
    do {
        const std::uint16_t id = Read16(At(Read32(self, 0x0C)), i * 0x14);
        void* const dof = reinterpret_cast<void*(__fastcall*)(void*, void*, std::uint32_t)>(Slot(frame, 1))(frame, nullptr, 2);
        Write8(dof, 5, 0x15);
        Write16(dof, 6, id);
        if (deps.call0058D6C0(frame, dof)) {
            const std::uint32_t signature = deps.call0058E020(frame);
            Write32(frame, 8, signature);
        } else {
            reinterpret_cast<void(__fastcall*)(void*, void*, void*)>(Slot(frame, 2))(frame, nullptr, dof);
        }
    } while (++i < Read16(self, 0x10));
    return i;
}

std::uint32_t Class::Slot7(void* self, void* frame, const BlendShapesDependencies& deps) {
    return ForEachDof(self, frame, deps, [](unsigned char*, void* dof) {
        Write8(dof, 4, static_cast<std::uint8_t>(Read8(dof, 4) & 0xEF));
        Write32(dof, 0x10, 0);
    });
}

std::uint32_t Class::Slot8(void* self) {
    std::uint32_t i = 0;
    for (; i < Read16(self, 0x10); ++i) Write32(At(Read32(self, 0x0C) + i * 0x14), 4, 0);
    return i;
}

void* Class::AllocateEntries(std::uint32_t count, const BlendShapesDependencies& deps) {
    void* const memory = Allocate(deps.threadSlots(deps.context), count * 0x14u, 0x10, 0);
    std::uint32_t address = Address(memory);
    for (std::int32_t left = static_cast<std::int32_t>(count); left > 0; --left, address += 0x14) {
        if (!address) continue;
        void* const entry = Pointer(address);
        Write16(entry, 0, 0);
        Write32(entry, 4, 0);
        Write32(entry, 8, 0);
        Write32(entry, 0x0C, 0);
        Write32(entry, 0x10, 0);
    }
    return memory;
}

// destination y source: array { entradas, u16 usadas, u16 reservadas }.
std::uint32_t Class::CopyEntries(void* destination, const void* source, const BlendShapesDependencies& deps) {
    const std::uint16_t count = Read16(source, 4);
    std::uint32_t result = count;
    if (Read16(destination, 4) != count) {
        Write16(destination, 4, count);
        Write16(destination, 6, count);
        if (count) {
            result = Address(AllocateEntries(count, deps));
            Write32(destination, 0, result);
        } else {
            Write32(destination, 0, 0);
        }
    }
    for (std::uint16_t i = 0; i < Read16(destination, 4); ++i) {
        const unsigned char* const from = At(Read32(source, 0)) + i * 0x14u;
        CopyEntry(At(Read32(destination, 0)) + i * 0x14u, from);
        result = Read32(from, 0x10);
    }
    return result;
}

} } }
