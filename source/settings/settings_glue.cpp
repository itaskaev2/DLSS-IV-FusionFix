// The ASI Settings side of DLSS-IV (DLSS-IV for FusionFix, 2026-12-04): the description in the module's resources, the AsiSettings_GetApi
// export that menu hosts such as FusionFix call, and the settings file in the format every ASI Settings program writes.
// Compiled on its own with /std:c++20 (asi_settings.hpp needs it); DLSS-IV.cpp stays C++17 and calls the plain C functions
// below. The mod keeps reading the same file with its own parser (DlssIvTransport.h), which skips the [SECTION] lines and
// reads `key = value`; the keys of the description are the mod's own key names, so both agree on every value.
#include "asi/asi_settings.hpp"

namespace
{
    asi_settings::Plugin settings;
    bool loaded = false;

    void CopyOut(const std::string& s, char* out, unsigned cap)
    {
        if (!out || !cap) return;
        strncpy_s(out, cap, s.c_str(), _TRUNCATE);
    }
}

ASI_SETTINGS_EXPORT(settings)

// Reads the description and the settings file, writing the file in full when it is missing or incomplete (an older flat
// DLSS-IV.cfg keeps its keys: the ones the description knows are read as missing and get their defaults, the others are
// kept where they are). Then watches the file, so a hand edit or an editor reaches menus as a change. Not from DllMain.
extern "C" int DlssivSettingsLoad(HMODULE self)
{
    if (loaded) return 1;
    try
    {
        loaded = settings.Load(self);
        if (loaded) settings.WatchFile();
    }
    catch (...) { loaded = false; }
    return loaded ? 1 : 0;
}

// The settings file in effect (next to the .asi, or the fallback under %LOCALAPPDATA% when the folder can't be written),
// in the ANSI code page the mod's parser opens files with. Empty when not loaded or not representable.
extern "C" void DlssivSettingsCfgPath(char* out, unsigned cap)
{
    if (!out || !cap) return;
    out[0] = 0;
    if (!loaded) return;
    const std::wstring w = settings.CfgPath().wstring();
    BOOL lossy = FALSE;
    const int n = WideCharToMultiByte(CP_ACP, WC_NO_BEST_FIT_CHARS, w.c_str(), -1, out, (int)cap, nullptr, &lossy);
    if (n <= 0 || lossy) out[0] = 0;
}

extern "C" void DlssivSettingsError(char* out, unsigned cap)
{
    CopyOut(loaded ? std::string() : settings.Error(), out, cap);
}

// FusionFix's own anti-aliasing (MISC.Antialiasing), read through FusionFix's AsiSettings_GetApi: 0 off, 1 FXAA, 2 SMAA,
// 3 TAA, 4 DLAA, 5 FSR on the builds that have the temporal ones. -1 when FusionFix is not loaded or has no such setting
// (5.1.x reads its .cfg itself: the mod falls back to that file).
extern "C" int DlssivFusionFixAntialiasing()
{
    HMODULE ff = GetModuleHandleW(L"GTAIV.EFLC.FusionFix.asi");
    if (!ff) return -1;
    auto getApi = reinterpret_cast<AsiSettingsGetApi>(GetProcAddress(ff, ASI_SETTINGS_EXPORT_NAME));
    if (!getApi) return -1;
    const AsiSettingsApi* api = nullptr;
    try { api = getApi(ASI_SETTINGS_VERSION); } catch (...) { return -1; }
    if (!ASI_SETTINGS_API_COMPATIBLE(api)) return -1;
    char v[32] = {};
    if (api->Get("MISC.Antialiasing", v, sizeof(v)) < 0) return -1;
    return atoi(v);
}

// The in-game panel (status_badge.h, 1.3.0): a setting's value as the settings file has it (the player's choice, which
// may still wait for a restart), and a change written the way a menu host writes one. 1 when it worked.
extern "C" int DlssivSettingsGet(const char* id, char* out, unsigned cap)
{
    if (!out || !cap) return 0;
    out[0] = 0;
    if (!loaded || !id) return 0;
    try { CopyOut(settings.Wanted(id), out, cap); } catch (...) { return 0; }
    return out[0] != 0;
}

extern "C" int DlssivSettingsSet(const char* id, const char* value)
{
    if (!loaded || !id || !value) return 0;
    try { return settings.Set(id, value, true) >= 0 ? 1 : 0; } catch (...) { return 0; }
}
