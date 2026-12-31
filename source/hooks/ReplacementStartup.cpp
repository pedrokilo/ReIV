#include "ReplacementStartup.h"
#include <cstdio>
#include <string>
#include <vector>
#include "Replacements.h"

namespace reiv::hooks {
namespace {

std::uintptr_t gameBase = 0;
bool active = false;

void* GameAddress(std::uint32_t va) { return reinterpret_cast<void*>(gameBase + (va - 0x400000u)); }

bool ReadText(const std::wstring& path, std::string& text) {
    FILE* file = nullptr;
    if (_wfopen_s(&file, path.c_str(), L"rb") != 0 || !file) return false;
    char buffer[4096];
    for (std::size_t count; (count = std::fread(buffer, 1, sizeof buffer, file)) != 0;) text.append(buffer, count);
    std::fclose(file);
    return true;
}

}  // namespace

void StartReplacements(HMODULE module) {
    wchar_t path[MAX_PATH]{};
    const DWORD length = GetModuleFileNameW(module, path, MAX_PATH);
    if (!length || length >= MAX_PATH) return;
    std::wstring folder(path, length);
    folder.erase(folder.find_last_of(L"\\/") + 1);
    std::string config;
    if (!ReadText(folder + L"ReIV.hooks.ini", config)) return;

    OpenLog((folder + L"ReIV.hooks.log").c_str());
    gameBase = reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
    Map = GameAddress;
    std::vector<std::string> errors;
    Configure(config.c_str(), errors);
    for (const auto& error : errors) LogLine("configuración ignorada: %s", error.c_str());

    unsigned installed = 0;
    for (Site* site : Sites()) {
        if (site->requested == Mode::Off) continue;
        const char* reason = Install(*site, GameAddress(site->va),
                                     static_cast<std::uint32_t>(gameBase - 0x400000u));
        if (reason) {
            LogLine("%s.%s sin instalar: %s", site->owner, site->name, reason);
            continue;
        }
        ++installed;
        LogLine("%s.%s instalado en %s (VA %08X)", site->owner, site->name,
                site->mode == Mode::Shadow ? "shadow" : "replace", site->va);
    }
    LogLine("%u de %u sitios instalados", installed, static_cast<unsigned>(Sites().size()));
    active = installed != 0;
}

void DumpReplacements(bool force) {
    static ULONGLONG last = 0;
    if (!active) return;
    const ULONGLONG now = GetTickCount64();
    if (!force && now - last < 10000) return;
    last = now;
    Dump();
}

}  // namespace reiv::hooks
