// Puentes de registros. Solo mueven registros y pila; toda la lógica está en C++.
#include "Bridge.h"
#include "../core/Hooks.h"

namespace reiv::hooks {
namespace {
enum : int {
    SiteDetour = offsetof(Site, detour), SiteKeep = offsetof(Site, keep), SiteRegs = offsetof(Site, regs),
    FrameEdi = offsetof(Frame, edi), FrameEdx = offsetof(Frame, edx), FrameEcx = offsetof(Frame, ecx),
    FrameEax = offsetof(Frame, eax),
    RegsEcx = offsetof(Regs, ecx), RegsEdx = offsetof(Regs, edx), RegsEbx = offsetof(Regs, ebx),
    RegsEsi = offsetof(Regs, esi), RegsEdi = offsetof(Regs, edi), RegsXmm = offsetof(Regs, xmm),
    MaskEax = KeepEax, MaskEdx = KeepEdx, MaskUpper = KeepEaxUpper
};
static_assert(FrameEdi == 128 && offsetof(Frame, args) == 164, "Frame no coincide con lo que apila ReIVBridge");
}  // namespace

__declspec(naked) void __cdecl RegCall(Regs&, const void*, const std::uint32_t*, std::uint32_t, float*) {
    __asm {
        push ebp                    // [ebp+8] r, +12 target, +16 args, +20 count, +24 st0
        mov ebp, esp
        push ebx
        push esi
        push edi
        mov ecx, [ebp+20]
        mov edx, [ebp+16]
        test ecx, ecx
        jz loaded
    next:
        push dword ptr [edx+ecx*4-4]
        dec ecx
        jnz next
    loaded:
        mov eax, [ebp+8]
        movups xmm0, [eax+RegsXmm+0]
        movups xmm1, [eax+RegsXmm+16]
        movups xmm2, [eax+RegsXmm+32]
        movups xmm3, [eax+RegsXmm+48]
        movups xmm4, [eax+RegsXmm+64]
        movups xmm5, [eax+RegsXmm+80]
        movups xmm6, [eax+RegsXmm+96]
        movups xmm7, [eax+RegsXmm+112]
        mov ecx, [eax+RegsEcx]
        mov edx, [eax+RegsEdx]
        mov ebx, [eax+RegsEbx]
        mov esi, [eax+RegsEsi]
        mov edi, [eax+RegsEdi]
        mov eax, [eax]
        call dword ptr [ebp+12]
        push eax
        mov eax, [ebp+8]
        mov [eax+RegsEcx], ecx
        mov [eax+RegsEdx], edx
        mov [eax+RegsEbx], ebx
        mov [eax+RegsEsi], esi
        mov [eax+RegsEdi], edi
        movups [eax+RegsXmm+0], xmm0
        movups [eax+RegsXmm+16], xmm1
        movups [eax+RegsXmm+32], xmm2
        movups [eax+RegsXmm+48], xmm3
        movups [eax+RegsXmm+64], xmm4
        movups [eax+RegsXmm+80], xmm5
        movups [eax+RegsXmm+96], xmm6
        movups [eax+RegsXmm+112], xmm7
        pop dword ptr [eax]
        mov eax, [ebp+24]
        test eax, eax
        jz done
        fstp dword ptr [eax]
    done:
        lea esp, [ebp-12]
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

}  // namespace reiv::hooks

using namespace reiv::hooks;

// Ni una instrucción x87: un detour que devuelve float deja el resultado en ST0.
extern "C" __declspec(naked) void ReIVBridge() {
    __asm {
        push ebp
        mov ebp, esp                // [ebp+4] sitio, [ebp+8] retorno, [ebp+12] argumentos
        push eax
        push ecx
        push edx
        push ebx
        push esi
        push edi
        sub esp, 128
        movups [esp], xmm0
        movups [esp+16], xmm1
        movups [esp+32], xmm2
        movups [esp+48], xmm3
        movups [esp+64], xmm4
        movups [esp+80], xmm5
        movups [esp+96], xmm6
        movups [esp+112], xmm7
        mov eax, [ebp+4]
        cmp byte ptr [eax+SiteRegs], 0
        jne registers

        mov edi, esp                // Frame
        mov ecx, 16                 // copia de los argumentos del llamador
    copy:
        push dword ptr [ebp+8+ecx*4]
        dec ecx
        jnz copy
        mov esi, esp
        mov ecx, [edi+FrameEcx]
        mov edx, [edi+FrameEdx]
        call dword ptr [eax+SiteDetour]
        mov ebx, esp
        sub ebx, esi                // bytes que quitó el detour: su RET n
        mov ecx, [ebp+4]
        mov ecx, [ecx+SiteKeep]
        test ecx, MaskEax
        jnz edxResult
        test ecx, MaskUpper
        jz fullEax
        mov [edi+FrameEax], al
        jmp edxResult
    fullEax:
        mov [edi+FrameEax], eax
    edxResult:
        test ecx, MaskEdx
        jnz restore
        mov [edi+FrameEdx], edx
    restore:
        mov esp, edi
        jmp leaveBridge

    registers:
        push esp
        call dword ptr [eax+SiteDetour]
        add esp, 4
        mov ebx, eax                // bytes de RET n

    leaveBridge:
        mov eax, [ebp+8]            // el retorno sube encima de los argumentos que se quitan
        mov [ebp+ebx+8], eax
        lea eax, [ebp+ebx+8]
        mov [ebp+4], eax
        movups xmm0, [esp]
        movups xmm1, [esp+16]
        movups xmm2, [esp+32]
        movups xmm3, [esp+48]
        movups xmm4, [esp+64]
        movups xmm5, [esp+80]
        movups xmm6, [esp+96]
        movups xmm7, [esp+112]
        add esp, 128
        pop edi
        pop esi
        pop ebx
        pop edx
        pop ecx
        pop eax
        pop ebp
        pop esp
        ret
    }
}
