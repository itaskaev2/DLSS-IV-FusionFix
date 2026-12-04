// The status line and the in-game panel (DLSS-IV for FusionFix, 1.2.0 and 1.3.0): while one of the game's menus is up (the
// pause menu, the front end, FusionFix's settings), a box at the bottom left says that DLSS-IV is loaded and what runs,
//     DLSS-IV 1.3.0  -  DLSS 310.9.16  -  running
// and lists its settings with the keys that change them (F5 upscaler, F6 mode, F7 DLSS model, F8/F9 sharpness). When
// FusionFix's own anti-aliasing is on as well, a line asks to set it Off. Drawn with the notice's own picture and pass
// (notice.h, transport/notice_pass.h), only when no notice shows; the picture is made again only when the text changes.
// Included at the end of DLSS-IV.cpp, after notice.h. The text goes in as \u escapes: this file is compiled without /utf-8.

#include "version.h"                              // DLSSIV_VER_STR
extern "C" int DlssivFusionFixAntialiasing();   // source/settings/settings_glue.cpp

static IDirect3DTexture9* stbTex = nullptr;
static IDirect3DDevice9*  stbDev = nullptr;
static unsigned           stbBw = 0, stbBh = 0, stbScreenW = 0, stbScreenH = 0;
static bool               stbFailed = false;
static ULONGLONG          stbCheckedAt = 0;
static int                stbFfAa = -1;
static wchar_t            stbDlssVer[32] = {};
static bool               stbDlssVerRead = false;
static bool               stbRussian = false, stbLangRead = false;

// NVIDIA's DLL version, once, from DLSSIV\nvngx_dlss.dll next to the game exe ("310.9.16"); empty when it is not there.
static void StbReadDlssVersion()
{
    stbDlssVerRead = true;
    char dir[MAX_PATH] = {}, path[MAX_PATH] = {};
    IvtGameDir(dir, MAX_PATH);
    _snprintf_s(path, MAX_PATH, _TRUNCATE, "%s" DLSSIV_HOST_DIR "\\nvngx_dlss.dll", dir);
    DWORD h = 0; const DWORD n = GetFileVersionInfoSizeA(path, &h);
    if (!n || n > 65536) return;
    void* buf = malloc(n);
    if (!buf) return;
    VS_FIXEDFILEINFO* ffi = nullptr; UINT len = 0;
    if (GetFileVersionInfoA(path, 0, n, buf) && VerQueryValueA(buf, "\\", (void**)&ffi, &len) && ffi && len >= sizeof(*ffi))
        _snwprintf_s(stbDlssVer, _countof(stbDlssVer), _TRUNCATE, L"%u.%u.%u",
                     HIWORD(ffi->dwFileVersionMS), LOWORD(ffi->dwFileVersionMS), HIWORD(ffi->dwFileVersionLS));
    free(buf);
}

// FusionFix's anti-aliasing: through its AsiSettings_GetApi where it has one (5.1.3 and later), else from its .cfg
// ([MISC] Antialiasing, beside its .asi). -1 when neither says.
static int StbFusionFixAa()
{
    int v = DlssivFusionFixAntialiasing();
    if (v >= 0) return v;
    HMODULE ff = GetModuleHandleA("GTAIV.EFLC.FusionFix.asi");
    char path[MAX_PATH] = {};
    if (!ff || !GetModuleFileNameA(ff, path, MAX_PATH)) return -1;
    char* s = strrchr(path, '\\');
    if (!s) return -1;
    strcpy_s(s + 1, MAX_PATH - (s + 1 - path), "GTAIV.EFLC.FusionFix.cfg");
    return (int)GetPrivateProfileIntA("MISC", "Antialiasing", -1, path);
}

// ---- THE IN-GAME PANEL (1.3.0) ----
// While one of the game's menus is up, the box shows DLSS-IV's settings with their keys, and the keys change them:
//     F5 upscaler, F6 mode, F7 DLSS model, F8 / F9 sharpness down / up.
// A change goes through ASI Settings (settings_glue.cpp) into DLSS-IV.cfg, as FusionFix's menu would write it. Sharpness
// then applies live (cfg_live); upscaler, mode and model are marked as waiting for a restart. The keys are read only while
// a menu is up and the game's window is in front; without ASI Settings the box only shows the status.
extern "C" int DlssivSettingsGet(const char* id, char* out, unsigned cap);
extern "C" int DlssivSettingsSet(const char* id, const char* value);

struct StbText { wchar_t title[200]; wchar_t body[900]; };
static bool stbKeyWas[5] = {};

static int StbWantedInt(const char* id, int running)
{
    char v[32] = {};
    return DlssivSettingsGet(id, v, sizeof(v)) ? atoi(v) : running;
}
static float StbWantedFloat(const char* id, float running)
{
    char v[32] = {};
    return DlssivSettingsGet(id, v, sizeof(v)) ? (float)atof(v) : running;
}
static void StbSetInt(const char* id, int value)
{
    char v[16] = {};
    _snprintf_s(v, sizeof(v), _TRUNCATE, "%d", value);
    const int ok = DlssivSettingsSet(id, v);
    LogRecord("  panel: %s = %s%s", id, v, ok ? "" : " REFUSED");
}
static void StbCycle(const char* id, const int* order, int n, int current)
{
    int i = 0;
    while (i < n && order[i] != current) i++;
    StbSetInt(id, order[i < n ? (i + 1) % n : 0]);
}

// The keys, once a frame while a menu is up: an action on the key's press, not while it is held.
static void StbKeys()
{
    if (!dlssivSettingsLoaded) return;
    DWORD pid = 0;
    const HWND fg = GetForegroundWindow();
    if (!fg || !GetWindowThreadProcessId(fg, &pid) || pid != GetCurrentProcessId()) { memset(stbKeyWas, 0, sizeof(stbKeyWas)); return; }
    static const int vk[5] = { VK_F5, VK_F6, VK_F7, VK_F8, VK_F9 };
    for (int k = 0; k < 5; k++)
    {
        const bool down = (GetAsyncKeyState(vk[k]) & 0x8000) != 0;
        const bool pressed = down && !stbKeyWas[k];
        stbKeyWas[k] = down;
        if (!pressed) continue;
        if (k == 0) { static const int o[4] = { -1, 0, 1, 2 };       StbCycle("UPSCALING.upscaler", o, 4, StbWantedInt("UPSCALING.upscaler", ivtCfg.backend)); }
        if (k == 1) { static const int o[5] = { 0, 1, 2, 3, 4 };     StbCycle("UPSCALING.quality", o, 5, StbWantedInt("UPSCALING.quality", ivtCfg.quality)); }
        if (k == 2) { static const int o[5] = { 11, 13, 12, 10, 0 }; StbCycle("UPSCALING.preset", o, 5, StbWantedInt("UPSCALING.preset", ivtCfg.preset)); }
        if (k == 3 || k == 4)
        {
            float s = StbWantedFloat("UPSCALING.sharpness", ivtCfg.sharpness) + (k == 4 ? 0.05f : -0.05f);
            s = s < 0.0f ? 0.0f : s > 1.0f ? 1.0f : s;
            s = floorf(s * 20.0f + 0.5f) / 20.0f;
            char v[16] = {};
            _snprintf_s(v, sizeof(v), _TRUNCATE, "%.2f", (double)s);
            const int ok = DlssivSettingsSet("UPSCALING.sharpness", v);
            LogRecord("  panel: UPSCALING.sharpness = %s%s", v, ok ? "" : " REFUSED");
        }
    }
}

static const wchar_t* StbUpscalerName(int v, bool ru)
{
    return v == 0 ? L"DLSS" : v == 1 ? L"FSR" : v == 2 ? L"XeSS" : (ru ? L"\u0410\u0432\u0442\u043e" : L"Automatic");
}
static const wchar_t* StbModeName(int q, bool ru)
{
    static const wchar_t* const en[5] = { L"DLAA (native)", L"Quality (67%)", L"Balanced (58%)", L"Performance (50%)", L"Ultra Performance (33%)" };
    static const wchar_t* const rus[5] = { L"DLAA (\u0440\u043e\u0434\u043d\u043e\u0435)", L"\u041a\u0430\u0447\u0435\u0441\u0442\u0432\u043e (67%)", L"\u0411\u0430\u043b\u0430\u043d\u0441 (58%)", L"\u041f\u0440\u043e\u0438\u0437\u0432\u043e\u0434\u0438\u0442\u0435\u043b\u044c\u043d\u043e\u0441\u0442\u044c (50%)", L"\u0423\u043b\u044c\u0442\u0440\u0430-\u043f\u0440\u043e\u0438\u0437\u0432\u043e\u0434\u0438\u0442\u0435\u043b\u044c\u043d\u043e\u0441\u0442\u044c (33%)" };
    q = q < 0 ? 0 : q > 4 ? 4 : q;
    return (ru ? rus : en)[q];
}
static void StbModelName(int p, bool ru, wchar_t* out, size_t cap)
{
    const wchar_t letter = p == 10 ? L'J' : p == 11 ? L'K' : p == 12 ? L'L' : p == 13 ? L'M' : 0;
    if (letter) _snwprintf_s(out, cap, _TRUNCATE, p == 11 ? (ru ? L"%c (\u0440\u0435\u043a\u043e\u043c\u0435\u043d\u0434\u0443\u0435\u0442\u0441\u044f)" : L"%c (recommended)") : L"%c", letter);
    else wcscpy_s(out, cap, ru ? L"\u043d\u0430 \u0432\u044b\u0431\u043e\u0440 \u0434\u0440\u0430\u0439\u0432\u0435\u0440\u0430" : L"driver decides");
}

// One row: the key, the name, the value in effect and, when the file asks for another one, the value after a restart.
static void StbRow(wchar_t* body, size_t cap, const wchar_t* key, const wchar_t* name, const wchar_t* now, const wchar_t* next)
{
    wchar_t row[200] = {};
    if (next && wcscmp(now, next) != 0) _snwprintf_s(row, _countof(row), _TRUNCATE, L"\n%-8s%s:  %s  \u2192  %s *", key, name, now, next);
    else _snwprintf_s(row, _countof(row), _TRUNCATE, L"\n%-8s%s:  %s", key, name, now);
    wcscat_s(body, cap, row);
}

// The panel's text for now. Russian when Windows' interface is Russian, English otherwise.
static void StbCompose(StbText* t)
{
    if (!stbLangRead) { stbLangRead = true; stbRussian = PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_RUSSIAN; }
    if (!stbDlssVerRead) StbReadDlssVersion();
    const bool ru = stbRussian;
    const bool fsr = ivtBackendIsFsr, xess = !fsr && ivtBackendId == 2;
    const wchar_t* backend = ivtInjections > 0 ? (fsr ? L"FSR" : xess ? L"XeSS" : L"DLSS")
                           : ivtCfg.backend == 1 ? L"FSR" : ivtCfg.backend == 2 ? L"XeSS" : L"DLSS";
    wchar_t ver[48] = {};
    if (!fsr && !xess && stbDlssVer[0]) _snwprintf_s(ver, _countof(ver), _TRUNCATE, L" %s", stbDlssVer);
    const wchar_t* state = (ivtFailed || dead) ? (ru ? L"\u043d\u0435 \u0440\u0430\u0431\u043e\u0442\u0430\u0435\u0442: \u043f\u0440\u0438\u0447\u0438\u043d\u0430 \u0432 DLSS-IV-DID-NOT-START.txt" : L"not running: the reason is in DLSS-IV-DID-NOT-START.txt")
                         : ivtInjections > 0 ? (ru ? L"\u0440\u0430\u0431\u043e\u0442\u0430\u0435\u0442" : L"running")
                         : (ru ? L"\u0432\u043a\u043b\u044e\u0447\u0438\u0442\u0441\u044f, \u043a\u043e\u0433\u0434\u0430 \u0438\u0433\u0440\u0430 \u043f\u043e\u043a\u0430\u0436\u0435\u0442 \u0433\u043e\u0440\u043e\u0434" : L"starts when the game shows the city");
    _snwprintf_s(t->title, _countof(t->title), _TRUNCATE, L"DLSS-IV " DLSSIV_VER_STR L"  \u00b7  %s%s  \u00b7  %s", backend, ver, state);

    t->body[0] = 0;
    bool waits = false;
    if (dlssivSettingsLoaded)
    {
        const int wantUp = StbWantedInt("UPSCALING.upscaler", ivtCfg.backend);
        const int wantQ = StbWantedInt("UPSCALING.quality", ivtCfg.quality);
        const int wantP = StbWantedInt("UPSCALING.preset", ivtCfg.preset);
        const float wantS = StbWantedFloat("UPSCALING.sharpness", ivtCfg.sharpness);
        waits = wantUp != ivtCfg.backend || wantQ != ivtCfg.quality || wantP != ivtCfg.preset;
        StbRow(t->body, _countof(t->body), L"F5", ru ? L"\u0410\u043f\u0441\u043a\u0435\u0439\u043b\u0435\u0440" : L"Upscaler", StbUpscalerName(ivtCfg.backend, ru), StbUpscalerName(wantUp, ru));
        StbRow(t->body, _countof(t->body), L"F6", ru ? L"\u0420\u0435\u0436\u0438\u043c" : L"Mode",
               ivtCfg.custom > 0 ? (ru ? L"\u0441\u0432\u043e\u0439 \u043c\u0430\u0441\u0448\u0442\u0430\u0431" : L"custom size") : StbModeName(ivtCfg.quality, ru), StbModeName(wantQ, ru));
        wchar_t mNow[48] = {}, mNext[48] = {};
        StbModelName(ivtCfg.preset, ru, mNow, _countof(mNow)); StbModelName(wantP, ru, mNext, _countof(mNext));
        StbRow(t->body, _countof(t->body), L"F7", ru ? L"\u041c\u043e\u0434\u0435\u043b\u044c DLSS" : L"DLSS model", mNow, mNext);
        wchar_t sNow[16] = {};
        if (wantS > 0.0f) _snwprintf_s(sNow, _countof(sNow), _TRUNCATE, L"%.2f", (double)wantS);
        else wcscpy_s(sNow, ru ? L"\u0432\u044b\u043a\u043b" : L"off");
        StbRow(t->body, _countof(t->body), L"F8/F9", ru ? L"\u0420\u0435\u0437\u043a\u043e\u0441\u0442\u044c" : L"Sharpness", sNow, nullptr);
        if (waits) wcscat_s(t->body, _countof(t->body), ru ? L"\n* \u043f\u0440\u0438\u043c\u0435\u043d\u0438\u0442\u0441\u044f \u043f\u043e\u0441\u043b\u0435 \u043f\u0435\u0440\u0435\u0437\u0430\u043f\u0443\u0441\u043a\u0430 \u0438\u0433\u0440\u044b" : L"\n* takes effect after the game restarts");
    }
    if (stbFfAa >= 3 && stbFfAa <= 5)
        wcscat_s(t->body, _countof(t->body), ru ? L"\nFusionFix: \u0441\u0432\u043e\u0451 \u0441\u0433\u043b\u0430\u0436\u0438\u0432\u0430\u043d\u0438\u0435 \u0442\u043e\u0436\u0435 \u0432\u043a\u043b\u044e\u0447\u0435\u043d\u043e, \u043f\u043e\u0441\u0442\u0430\u0432\u044c\u0442\u0435 Antialiasing = Off"
                                                 : L"\nFusionFix's own temporal anti-aliasing is on too: set its Antialiasing to Off");
    else if (stbFfAa == 1 || stbFfAa == 2)
        wcscat_s(t->body, _countof(t->body), ru ? L"\n\u0421\u043e\u0432\u0435\u0442: \u0432 FusionFix \u043f\u043e\u0441\u0442\u0430\u0432\u044c\u0442\u0435 Antialiasing = Off, \u0441\u0433\u043b\u0430\u0436\u0438\u0432\u0430\u0435\u0442 DLSS-IV"
                                                 : L"\nTip: set FusionFix's Antialiasing to Off, DLSS-IV does the anti-aliasing");
    if (t->body[0] == L'\n') memmove(t->body, t->body + 1, (wcslen(t->body)) * sizeof(wchar_t));
}

static StbText stbShown = {};

// Every frame, at its end, when no notice shows (NoticeFrame). Two loads and out while no menu is up.
static __declspec(noinline) void StatusFrame(IDirect3DDevice9* dev)
{
    if (!GameMenuUp()) { memset(stbKeyWas, 0, sizeof(stbKeyWas)); return; }
    if (ntcOff || ivtWine || stbFailed) return;
    if (dev != stbDev) { stbDev = dev; stbTex = nullptr; }      // what was made on another device went with it
    IDirect3DSurface9* bb = nullptr; D3DSURFACE_DESC d = {};
    if (FAILED(dev->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &bb)) || !bb) return;
    if (FAILED(bb->GetDesc(&d)) || d.Width < 640 || d.Height < 360) { bb->Release(); return; }
    const ULONGLONG now = GetTickCount64();
    if (now - stbCheckedAt >= 1000) { stbCheckedAt = now; stbFfAa = StbFusionFixAa(); }    // FusionFix's setting may change in the menu
    StbKeys();
    StbText text = {};
    StbCompose(&text);
    const bool changed = memcmp(&text, &stbShown, sizeof(text)) != 0 || d.Width != stbScreenW || d.Height != stbScreenH;
    if (changed || !stbTex)
    {
        if (stbTex) { stbTex->Release(); stbTex = nullptr; }
        stbShown = text; stbScreenW = d.Width; stbScreenH = d.Height;
        NoticeBitmap bm = {};
                // Smaller than a notice: the raster's font follows the height it is given. Left-aligned: a list of settings.
        const bool ok = NoticeRaster(text.title, text.body[0] ? text.body : nullptr, d.Width, d.Height * 7 / 10, &bm, true) && bm.bgra;
        RsOwnCreateCall mine;
        if (!ok || (!ntcPS && (FAILED(dev->CreatePixelShader((const DWORD*)kIvtNoticePS, &ntcPS)) || !ntcPS)) ||
            !IvtEnsureFsQuad(dev) || FAILED(NoticeUpload(dev, &bm, &stbTex)) || !stbTex)
        {
            stbTex = nullptr; stbFailed = true;
            LogRecord("  panel: its picture could not be made; it stays off this session");
        }
        else
        {
            // UTF-8 for the log: %ls stops at the first character the ANSI code page lacks
            char u[2][1200] = {};
            WideCharToMultiByte(CP_UTF8, 0, text.title, -1, u[0], (int)sizeof(u[0]), nullptr, nullptr);
            WideCharToMultiByte(CP_UTF8, 0, text.body, -1, u[1], (int)sizeof(u[1]), nullptr, nullptr);
            for (char* p = u[1]; *p; p++) if (*p == '\n') *p = '|';
            LogDetail("  panel: %s | %s", u[0], u[1]);
        }
        stbBw = bm.w; stbBh = bm.h;
        free(bm.bgra);
        if (!stbTex) { bb->Release(); return; }
    }
    {
        RsOwnCall rsOwnGuard;
        IvtSavedState o;
        IvtSaveState(dev, &o);
        const float c[9][4] = {};
        ivtInOwnDraw = true;
        IvtSetupPass(dev, &o, c);
        DWORD oldSrgb = 0;
        dev->GetSamplerState(0, D3DSAMP_SRGBTEXTURE, &oldSrgb);
        dev->SetSamplerState(0, D3DSAMP_SRGBTEXTURE, FALSE);
        const unsigned margin = d.Height * 3 / 100;
        const unsigned x0 = margin, y0 = d.Height > stbBh + margin ? d.Height - stbBh - margin : 0;
        if (FAILED(NoticeDrawAt(dev, bb, stbTex, ntcPS, d.Width, d.Height, x0, y0, stbBw, stbBh, 1.0f)))
        { stbFailed = true; LogRecord("  panel: its draw was refused; it stays off this session"); }
        dev->SetSamplerState(0, D3DSAMP_SRGBTEXTURE, oldSrgb);
        ivtInOwnDraw = false;
        IvtRestoreState(dev, &o);
    }
    bb->Release();
}
