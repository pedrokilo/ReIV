#include "audVariableCurveSound.h"

namespace reiv { namespace rage {
using namespace abi;

namespace {
constexpr std::size_t kBank = 0x40, kChild = 0x48, kMetadata = 0x94, kVariableIn = 0xB0, kVariableOut = 0xB4,
                      kCurve = 0xB8, kCurveFlag = 0xDE;
constexpr std::uint32_t kNoChild = 0xFF, kBankStride = 0x6F40, kBankPool = 0x6F10;

void* Curve(void* self) { return Pointer(Address(self) + kCurve); }
// La ranura 4 de la vtable se relee del objeto en cada llamada, como en la original.
std::uint32_t FindVariable(void* self, std::uint32_t name) {
    return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*, std::uint32_t)>(Slot(self, 4))(self, nullptr, name);
}
}  // namespace

void* audVariableCurveSound::Construct(void* self, const audVariableCurveSoundDependencies& deps) {
    deps.audSoundConstruct(self, nullptr);
    Write32(self, 0, deps.vtable00DDF3A4);
    deps.curveConstruct(Curve(self), nullptr);
    return self;
}

bool audVariableCurveSound::Slot7(void* self, std::uint32_t argument1, std::uint32_t argument2,
                                  std::uint32_t argument3, const audVariableCurveSoundDependencies& deps) {
    if (!deps.audSoundInit(self, nullptr, argument1, argument2, argument3)) return false;
    const void* const metadata = Pointer(Read32(self, kMetadata));
    const std::uint32_t child = Read32(metadata, 0);
    if (child)
        deps.setChild(self, nullptr, 0,
                      deps.create00CEF2F0(deps.object01716F18, nullptr, child, self, argument2, argument3));
    deps.curveInit(Curve(self), nullptr, Read32(metadata, 0xC));
    if (!Read8(self, kCurveFlag)) return false;
    Write32(self, kVariableIn, FindVariable(self, Read32(metadata, 4)));
    const std::uint32_t out = FindVariable(self, Read32(metadata, 8));
    Write32(self, kVariableOut, out);
    return out && Read32(self, kVariableIn);
}

void* audVariableCurveSound::DeletingDestructor(void* self, std::uint32_t flags,
                                                const audVariableCurveSoundDependencies& deps) {
    const std::uint32_t child = Read8(self, kChild);
    Write32(self, 0, deps.vtable00DDF3A4);
    if (child != kNoChild) {
        const std::uint32_t entry = *deps.global01719060 + Read8(self, kBank) * kBankStride + kBankPool;
        // La original solo comprueba que la dirección de la ranura no sea cero.
        if (Read32(Pointer(entry), 0) + *deps.global0171903C * child) deps.deleteChild(self, nullptr, 0);
    }
    deps.audSoundDestruct(self, nullptr);
    if (flags & 1) deps.release00CFA900(deps.object01718F78, nullptr, self, Read8(self, kBank));
    return self;
}

} }
