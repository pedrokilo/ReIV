#pragma once
#include <windows.h>

namespace reiv::hooks {
// Lee ReIV.hooks.ini junto a module e instala lo que pida. Sin archivo no hace nada.
// Llamar solo tras validar el ejecutable (reiv::original::Initialize).
void StartReplacements(HMODULE module);
// Vuelca los contadores al registro como mucho cada diez segundos (o ya, si force).
void DumpReplacements(bool force);
}
