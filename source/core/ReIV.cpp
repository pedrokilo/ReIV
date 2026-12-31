#include <cstdio>
#include "DebugLog.h"
#define DllMain SdkDllMain
#include "../../contrib/IV SDK/IV-SDK-main/include/IVSDK.cpp"
#undef DllMain
#include "../hooks/AtStringHashProbe.h"
#include "OriginalCall.h"
#include "../game/scene/CDynamicEntity.h"
#include "../hooks/GetBoneMatrixProbe.h"
#include "../hooks/NMutilsProbe.h"
#include "../hooks/GameStubsProbe.h"
#include "../hooks/AudioFixtureProbe.h"
#include "../hooks/AnimationFixtureProbe.h"
#include "../hooks/ExtraStubsProbe.h"
#include "../hooks/RageStubsProbe.h"
#include "../hooks/RageFixtureProbe.h"
#include "../hooks/RageWriteProbe.h"
#include "../hooks/ARTStubsProbe.h"
#include "../hooks/ARTFixtureProbe.h"
#include "../hooks/ARTExtraProbe.h"
#include "../hooks/GamePendingProbe.h"
#include "../hooks/PendingScalarProbe.h"
#include "../hooks/GameComplexProbe.h"
#include "../hooks/ARTComplexProbe.h"
#include "../hooks/DestructorModeProbe.h"
#include "../hooks/RageComplexProbe.h"
#include "../hooks/PlayerPedProbe.h"
#include "../hooks/PlayerPedNativeProbe.h"
#include "../hooks/ReplacementStartup.h"
// Fuentes que dependen del IV-SDK: se compilan en esta unidad.
#include "../hooks/AtStringHashProbe.cpp"
#include "../hooks/GetBoneMatrixProbe.cpp"
#include "../hooks/PlayerPedNativeProbe.cpp"
#include "../hooks/PlayerPedProbe.cpp"

namespace {
#define Log(message) REIV_INFO("%s", message)
void TickReplacements() { reiv::hooks::DumpReplacements(false); }
void OnGameLoad() {
    Log("SDK gameLoadEvent received");
    hashprobe::gameLoaded = true;
    hashprobe::Report("game_loaded");
}
void OnIngameStartup() {
    Log("SDK ingameStartupEvent received");
    hashprobe::ingameStarted = true;
    hashprobe::Report("ingame_started");
}
}

void plugin::gameStartupEvent() {
    reiv::debug::Initialize();
    Log(gameVer == VERSION_1070 ? "ReIV bootstrap loaded | GTA IV 1.0.7.0 | x86"
                               : "ReIV bootstrap loaded | GTA IV 1.0.8.0 | x86");
    if (!reiv::original::Initialize()) {
        Log(reiv::original::LastError());
    } else {
        const bool available = reiv::game::CDynamicEntity::OriginalAvailable();
        reiv::debug::Observe("GetBoneMatrix", available, false);
        Log(available
            ? "CDynamicEntity::GetBoneMatrix original binding available | RVA 0x005C7710 | root-bone historical test passed"
            : "CDynamicEntity::GetBoneMatrix original binding rejected: entry bytes or executable memory differ");
    }
    gameLoadEvent::Add(OnGameLoad);
    ingameStartupEvent::Add(OnIngameStartup);
    processScriptsEvent::Add(hashprobe::Tick);
    boneprobe::Initialize();
    processScriptsEvent::Add(boneprobe::Tick);
    nmprobe::Initialize();
    processScriptsEvent::Add(nmprobe::Tick);
    gamestubs::Initialize();
    processScriptsEvent::Add(gamestubs::Tick);
    audiofixtures::Initialize();
    processScriptsEvent::Add(audiofixtures::Tick);
    animationfixtures::Initialize();
    processScriptsEvent::Add(animationfixtures::Tick);
    extrastubs::Initialize();
    processScriptsEvent::Add(extrastubs::Tick);
    ragestubs::Initialize();
    processScriptsEvent::Add(ragestubs::Tick);
    ragefixtures::Initialize();
    processScriptsEvent::Add(ragefixtures::Tick);
    ragewrites::Initialize();
    processScriptsEvent::Add(ragewrites::Tick);
    artstubs::Initialize();
    processScriptsEvent::Add(artstubs::Tick);
    artfixtures::Initialize();
    processScriptsEvent::Add(artfixtures::Tick);
    artextras::Initialize();
    processScriptsEvent::Add(artextras::Tick);
    gamepending::Initialize();
    processScriptsEvent::Add(gamepending::Tick);
    pendingscalar::Initialize();
    processScriptsEvent::Add(pendingscalar::Tick);
    gamecomplex::Initialize();
    processScriptsEvent::Add(gamecomplex::Tick);
    artcomplex::Initialize();
    processScriptsEvent::Add(artcomplex::Tick);
    destructormode::Initialize();
    processScriptsEvent::Add(destructormode::Tick);
    playerprobe::Initialize();
    processScriptsEvent::Add(playerprobe::Tick);
    playernativeprobe::Initialize();
    processScriptsEvent::Add(playernativeprobe::Tick);
    ragecomplex::Initialize();
    processScriptsEvent::Add(ragecomplex::Tick);
    Log(hashprobe::Install() ? "atStringHash bank passed; replacement installed"
                            : "atStringHash validation or signature failed; inspect report");
    reiv::debug::Observe("atStringHash", hashprobe::original != nullptr, hashprobe::hooked);
    // Sustituciones: solo si existe ReIV.hooks.ini (docs/Hooks.md). Van después de las
    // sondas, así una entrada que otra ya haya escrito se rechaza por sus bytes.
    if (reiv::original::Initialize()) {
        HMODULE self = nullptr;
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           reinterpret_cast<LPCWSTR>(&TickReplacements), &self);
        reiv::hooks::StartReplacements(self);
        processScriptsEvent::Add(TickReplacements);
    }
    REIV_DEBUG("Runtime catalog exported to ReIV-runtime-hooks.csv");
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID reserved) {
    if (reason == DLL_PROCESS_DETACH) {
        if (playernativeprobe::installed) playernativeprobe::Restore();
        hashprobe::Report("process_detach");
        reiv::hooks::DumpReplacements(true);
        Log("ReIV process detach");
    }
    return SdkDllMain(module, reason, reserved);
}
