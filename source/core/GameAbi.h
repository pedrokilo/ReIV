#pragma once
#include <cstddef>
#include <cstdint>

// Accesos crudos y convenciones de llamada del juego (x86) que comparten las clases
// reconstruidas. Los campos no tienen nombre: se accede por desplazamiento.
namespace reiv::abi {

std::uint32_t Address(const void* pointer);
void* Pointer(std::uint32_t address);
std::uint8_t Read8(const void* base, std::size_t offset);
std::uint16_t Read16(const void* base, std::size_t offset);
std::uint32_t Read32(const void* base, std::size_t offset);
void Write8(void* base, std::size_t offset, std::uint8_t value);
void Write16(void* base, std::size_t offset, std::uint16_t value);
void Write32(void* base, std::size_t offset, std::uint32_t value);
// Puntero a la entrada `slot` de la vtable de un objeto.
void* Slot(const void* object, unsigned slot);

// El juego guarda en fs:[0x2C] la tabla TLS del hilo; la entrada 0 apunta a un bloque
// cuyo campo 8 es el asignador. El asignador no está reconstruido.
using ThreadSlots = void* const* (*)(void* context);
void* const* CurrentThreadSlots(void* context);
void* ThreadAllocator(void* const* slots);
// Ranura 3 (liberar) y ranura 2 (reservar) de ese asignador.
void Free(void* const* slots, void* memory);
void* Allocate(void* const* slots, std::uint32_t size, std::uint32_t alignment, std::uint32_t extra);

}  // namespace reiv::abi
