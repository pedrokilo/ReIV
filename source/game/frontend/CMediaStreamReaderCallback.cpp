#include "CMediaStreamReaderCallback.h"

namespace reiv { namespace game {
using namespace abi;

void* CMediaStreamReaderCallback::Construct(void* self, const CMediaStreamReaderCallbackDependencies& deps) {
    Write32(self, 0, deps.vtable00DA8D3C);
    Write32(self, 4, 0);
    Write32(self, 8, 0);
    return self;
}

void CMediaStreamReaderCallback::Destruct(void* self, const CMediaStreamReaderCallbackDependencies& deps) {
    Write32(self, 0, deps.vtable00DA8D3C);
}

std::uint32_t CMediaStreamReaderCallback::QueryInterface(void* self, const void* riid, void** object,
                                                         const CMediaStreamReaderCallbackDependencies& deps) {
    if (deps.call00404CE0(deps.context, riid, deps.address00E9E5B0)) {
        reinterpret_cast<std::uint32_t(__stdcall*)(void*)>(Slot(self, 1))(self);
        *object = self;
        return 0;
    }
    *object = nullptr;
    return 0x80004002u;  // E_NOINTERFACE
}

std::uint32_t CMediaStreamReaderCallback::AddRef(void* self, const CMediaStreamReaderCallbackDependencies& deps) {
    return static_cast<std::uint32_t>((*deps.interlockedIncrement)(
        reinterpret_cast<long*>(static_cast<unsigned char*>(self) + 8)));
}

std::uint32_t CMediaStreamReaderCallback::Release(void* self, const CMediaStreamReaderCallbackDependencies& deps) {
    long* const references = reinterpret_cast<long*>(static_cast<unsigned char*>(self) + 8);
    if ((*deps.interlockedDecrement)(references) == 0) {
        if (self) {
            Destruct(self, deps);
            deps.call005B1C10(deps.context, self);
        }
        return 0;
    }
    return static_cast<std::uint32_t>(*references);
}

std::uint32_t CMediaStreamReaderCallback::OnStatus(void* self, std::uint32_t status, std::int32_t result,
                                                   std::uint32_t, const void*, void* reader,
                                                   const CMediaStreamReaderCallbackDependencies& deps) {
    switch (status) {
    case 1:
    case 13:
        Write32(self, 4, static_cast<std::uint32_t>(result));
        // 1 marca field_99 y guarda "sin error"; 13 guarda "error".
        if (status == 1) Write8(reader, 0x99, 1);
        Write8(reader, 0x98, status == 1 ? result >= 0 : result < 0);
        (*deps.setEvent)(Pointer(Read32(reader, 0x88)));
        break;
    case 4:
        Write32(self, 4, static_cast<std::uint32_t>(result));
        deps.call00B4D3B0(deps.context, reader, 0);
        break;
    }
    return 0;
}

std::uint32_t CMediaStreamReaderCallback::OnSample(void*, const std::uint32_t (&arguments)[7], void* reader,
                                                   const CMediaStreamReaderCallbackDependencies& deps) {
    void* const* const slots = deps.threadSlots(deps.context);
    void* const data = slots[*deps.g017237B0];
    if (Read32(data, 8) == 0) {
        Write32(data, 8, Read32(reader, 0xD8));
        Write32(data, 0x18, Read32(reader, 0xD8));
    }
    deps.call00B4E290(deps.context, reader, arguments);
    return 0;
}
} }
