// The status line (DLSS-IV for FusionFix, 2026-12-04): while one of the game's menus is up (the pause menu, the front end, FusionFix's
// settings), a small box at the bottom left says that DLSS-IV is loaded and what runs:
//     DLSS-IV 1.2.0  -  DLSS 310.9.16  -  DLAA  -  model K
//     running        (or: waiting for the game's world / not running: why is in DLSS-IV-DID-NOT-START.txt)
// and, when FusionFix's own anti-aliasing is on as well, a third line asking to set it Off. Drawn with the notice's own
// picture and pass (notice.h, transport/notice_pass.h), only when no notice shows; the picture is made again only when the
// text changes. Included at the end of DLSS-IV.cpp, after notice.h. status=0 in the cfg is not a key: there is no switch;
// the box is small and only up in menus.

#include "version.h"                              // DLSSIV_VER_STR
extern "C" int DlssivFusionFixAntialiasing();   // source/settings/settings_glue.cpp

static IDirect3DTexture9* stbTex = nullptr;
static IDirect3DDevice9*  stbDev = nullptr;
static unsigned           stbBw = 0, stbBh = 0, stbScreenW = 0, stbScreenH = 0;
static wchar_t            stbText[3][160] = {};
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

// The three lines for now. Russian when Windows' interface is Russian, English otherwise (escaped: this file is compiled
// without /utf-8).
static void StbCompose(wchar_t out[3][160])
{
    if (!stbLangRead) { stbLangRead = true; stbRussian = PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_RUSSIAN; }
    if (!stbDlssVerRead) StbReadDlssVersion();
    const bool fsr = ivtBackendIsFsr, xess = !fsr && ivtBackendId == 2;
    const wchar_t* backend = ivtInjections > 0 ? (fsr ? L"FSR" : xess ? L"XeSS" : L"DLSS")
                           : ivtCfg.backend == 1 ? L"FSR" : ivtCfg.backend == 2 ? L"XeSS" : L"DLSS";
    static const wchar_t* const modesEn[5] = { L"DLAA", L"Quality", L"Balanced", L"Performance", L"Ultra Performance" };
    static const wchar_t* const modesRu[5] = { L"DLAA", L"\u041a\u0430\u0447\u0435\u0441\u0442\u0432\u043e", L"\u0411\u0430\u043b\u0430\u043d\u0441",
        L"\u041f\u0440\u043e\u0438\u0437\u0432\u043e\u0434\u0438\u0442\u0435\u043b\u044c\u043d\u043e\u0441\u0442\u044c",
        L"\u0423\u043b\u044c\u0442\u0440\u0430-\u043f\u0440\u043e\u0438\u0437\u0432\u043e\u0434\u0438\u0442\u0435\u043b\u044c\u043d\u043e\u0441\u0442\u044c" };
    const int q = ivtCfg.quality < 0 ? 0 : ivtCfg.quality > 4 ? 4 : ivtCfg.quality;
    wchar_t mode[64] = {};
    if (ivtCfg.custom > 0) _snwprintf_s(mode, _countof(mode), _TRUNCATE, L"%d%%", ivtCfg.custom);
    else wcscpy_s(mode, (stbRussian ? modesRu : modesEn)[q]);
    if (!fsr && !xess && q == 0 && ivtCfg.custom == 0 && wcscmp(backend, L"DLSS") != 0) wcscpy_s(mode, L"Native AA");
    wchar_t model[48] = {};
    if (!fsr && !xess)
    {
        const int p = ivtCfg.preset;
        const wchar_t letter = p == 10 ? L'J' : p == 11 ? L'K' : p == 12 ? L'L' : p == 13 ? L'M' : 0;
        if (letter) _snwprintf_s(model, _countof(model), _TRUNCATE, stbRussian ? L"  \u00b7  \u043c\u043e\u0434\u0435\u043b\u044c %c" : L"  \u00b7  model %c", letter);
        else wcscpy_s(model, stbRussian ? L"  \u00b7  \u043c\u043e\u0434\u0435\u043b\u044c \u043f\u043e \u0434\u0440\u0430\u0439\u0432\u0435\u0440\u0443" : L"  \u00b7  model by driver");
    }
    wchar_t sharp[48] = {};
    if (ivtCfg.sharpness > 0.0f)
        _snwprintf_s(sharp, _countof(sharp), _TRUNCATE, stbRussian ? L"  \u00b7  \u0440\u0435\u0437\u043a\u043e\u0441\u0442\u044c %.2f" : L"  \u00b7  sharpness %.2f", (double)ivtCfg.sharpness);
    wchar_t ver[48] = {};
    if (!fsr && !xess && stbDlssVer[0]) _snwprintf_s(ver, _countof(ver), _TRUNCATE, L" %s", stbDlssVer);
    _snwprintf_s(out[0], 160, _TRUNCATE, L"DLSS-IV " DLSSIV_VER_STR L"  \u00b7  %s%s  \u00b7  %s%s%s", backend, ver, mode, model, sharp);

    if (ivtFailed || dead)
        wcscpy_s(out[1], 160, stbRussian ? L"\u043d\u0435 \u0440\u0430\u0431\u043e\u0442\u0430\u0435\u0442: \u043f\u0440\u0438\u0447\u0438\u043d\u0430 \u0432 DLSS-IV-DID-NOT-START.txt \u0440\u044f\u0434\u043e\u043c \u0441 GTAIV.exe"
                                         : L"not running: the reason is in DLSS-IV-DID-NOT-START.txt next to GTAIV.exe");
    else if (ivtInjections > 0)
        wcscpy_s(out[1], 160, stbRussian ? L"\u0440\u0430\u0431\u043e\u0442\u0430\u0435\u0442" : L"running");
    else
        wcscpy_s(out[1], 160, stbRussian ? L"\u0432\u043a\u043b\u044e\u0447\u0438\u0442\u0441\u044f, \u043a\u043e\u0433\u0434\u0430 \u0438\u0433\u0440\u0430 \u043f\u043e\u043a\u0430\u0436\u0435\u0442 \u0433\u043e\u0440\u043e\u0434"
                                         : L"starts when the game shows the city");
    out[2][0] = 0;
    if (stbFfAa >= 3 && stbFfAa <= 5)
        wcscpy_s(out[2], 160, stbRussian ? L"FusionFix: \u0441\u0432\u043e\u0451 \u0441\u0433\u043b\u0430\u0436\u0438\u0432\u0430\u043d\u0438\u0435 \u0442\u043e\u0436\u0435 \u0432\u043a\u043b\u044e\u0447\u0435\u043d\u043e, \u043f\u043e\u0441\u0442\u0430\u0432\u044c\u0442\u0435 Antialiasing = Off"
                                         : L"FusionFix's own temporal anti-aliasing is on too: set its Antialiasing to Off");
    else if (stbFfAa == 1 || stbFfAa == 2)
        wcscpy_s(out[2], 160, stbRussian ? L"\u0421\u043e\u0432\u0435\u0442: \u0432 FusionFix \u043f\u043e\u0441\u0442\u0430\u0432\u044c\u0442\u0435 Antialiasing = Off, \u0441\u0433\u043b\u0430\u0436\u0438\u0432\u0430\u0435\u0442 DLSS-IV"
                                         : L"Tip: set FusionFix's Antialiasing to Off, DLSS-IV does the anti-aliasing");
}

// Every frame, at its end, when no notice shows (NoticeFrame). Two loads and out while no menu is up.
static __declspec(noinline) void StatusFrame(IDirect3DDevice9* dev)
{
    if (!GameMenuUp() || ntcOff || ivtWine || stbFailed) return;
    if (dev != stbDev) { stbDev = dev; stbTex = nullptr; }      // what was made on another device went with it
    IDirect3DSurface9* bb = nullptr; D3DSURFACE_DESC d = {};
    if (FAILED(dev->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &bb)) || !bb) return;
    if (FAILED(bb->GetDesc(&d)) || d.Width < 640 || d.Height < 360) { bb->Release(); return; }
    const ULONGLONG now = GetTickCount64();
    if (now - stbCheckedAt >= 1000) { stbCheckedAt = now; stbFfAa = StbFusionFixAa(); }    // FusionFix's setting may change in the menu
    wchar_t text[3][160] = {};
    StbCompose(text);
    const bool changed = memcmp(text, stbText, sizeof(text)) != 0 || d.Width != stbScreenW || d.Height != stbScreenH;
    if (changed || !stbTex)
    {
        if (stbTex) { stbTex->Release(); stbTex = nullptr; }
        memcpy(stbText, text, sizeof(text)); stbScreenW = d.Width; stbScreenH = d.Height;
        wchar_t second[330] = {};
        _snwprintf_s(second, _countof(second), _TRUNCATE, text[2][0] ? L"%s\n%s" : L"%s", text[1], text[2]);
        NoticeBitmap bm = {};
                // Smaller than a notice: the raster's font follows the height it is given.
        const bool ok = NoticeRaster(text[0], second, d.Width, d.Height * 7 / 10, &bm) && bm.bgra;
        RsOwnCreateCall mine;
        if (!ok || (!ntcPS && (FAILED(dev->CreatePixelShader((const DWORD*)kIvtNoticePS, &ntcPS)) || !ntcPS)) ||
            !IvtEnsureFsQuad(dev) || FAILED(NoticeUpload(dev, &bm, &stbTex)) || !stbTex)
        {
            stbTex = nullptr; stbFailed = true;
            LogRecord("  status line: its picture could not be made; it stays off this session");
        }
        else
        {
            // UTF-8 for the log: %ls stops at the first character the ANSI code page lacks (the middle dot)
            char u[3][480] = {};
            for (int i = 0; i < 3; i++) WideCharToMultiByte(CP_UTF8, 0, text[i], -1, u[i], (int)sizeof(u[i]), nullptr, nullptr);
            LogRecord("  status line: %s | %s%s%s", u[0], u[1], u[2][0] ? " | " : "", u[2]);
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
        { stbFailed = true; LogRecord("  status line: its draw was refused; it stays off this session"); }
        dev->SetSamplerState(0, D3DSAMP_SRGBTEXTURE, oldSrgb);
        ivtInOwnDraw = false;
        IvtRestoreState(dev, &o);
    }
    bb->Release();
}
