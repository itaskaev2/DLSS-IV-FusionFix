# DLSS-IV for FusionFix

[![Latest release](https://img.shields.io/github/v/release/itaskaev2/DLSSIV?label=download&color=76b900)](https://github.com/itaskaev2/DLSSIV/releases/latest)
[![Downloads](https://img.shields.io/github/downloads/itaskaev2/DLSSIV/total?color=76b900)](https://github.com/itaskaev2/DLSSIV/releases)
[![Build](https://github.com/itaskaev2/DLSSIV/actions/workflows/build.yml/badge.svg)](https://github.com/itaskaev2/DLSSIV/actions/workflows/build.yml)
[![License: Apache-2.0](https://img.shields.io/badge/license-Apache--2.0-blue)](LICENSE)
![GTA IV 1.2.0.59](https://img.shields.io/badge/GTA%20IV-1.2.0.59-orange)
![FusionFix 5.1+](https://img.shields.io/badge/FusionFix-5.1%2B-orange)
![DLSS | DLAA | FSR | XeSS](https://img.shields.io/badge/DLSS%20%7C%20DLAA%20%7C%20FSR%20%7C%20XeSS-supported-76b900)

**[Download the latest release](https://github.com/itaskaev2/DLSSIV/releases/latest)**

DLSS-IV adds DLSS, DLAA, FSR and XeSS to Grand Theft Auto IV and Episodes from Liberty City. It reads real motion
vectors out of the game's engine, so the game gets modern temporal anti-aliasing: no stair-stepping on wires, fences
and foliage. It also adds HDR output.

**This is a fork of [ChunkLeChuck/DLSSIV](https://github.com/ChunkLeChuck/DLSSIV)**, the original mod by Chunk
(Apache-2.0). This fork packages the
mod as an add-on to [FusionFix](https://github.com/ThirteenAG/GTAIV.EFLC.FusionFix): one zip that unpacks over a
FusionFix install and carries everything it needs. GitHub Actions builds it from this repository. The mod itself is
the original 1.1 source. The changes are build fixes and packaging, listed in `NOTICE`.

## Download and install

Get `DLSS-IV-<version>-FusionFix.zip` from [Releases](https://github.com/itaskaev2/DLSSIV/releases).

1. You need GTA IV: The Complete Edition (1.2.0.59) with **FusionFix 5.1 or newer**.
2. Unpack the zip into the folder that holds `GTAIV.exe`, merging its `plugins` folder with FusionFix's.
3. In FusionFix's graphics menu set **Graphics API = Vulkan** and **Antialiasing = Off**.
4. Play. `DLSS-IV.log` next to `GTAIV.exe` says what runs.

DLSS and DLAA need an NVIDIA RTX card. Other cards get FSR (AMD) or XeSS (Intel) on their own. Settings live in
`plugins\DLSS-IV.cfg` (and in FusionFix's menu, see below): `quality=0` is DLAA, and the default `quality=1` renders at 67 % and upscales. To remove the
mod, run `DLSSIV\uninstall.cmd` with the game closed. `DLSS-IV-README.txt` in the zip has the details in English and
Russian.

This build has no frame generation: the original's frame generation library has to match a recorded hash byte
for byte, and only its author's toolchain produces it.

Bug reports for this package: [issues](https://github.com/itaskaev2/DLSSIV/issues).

## Settings in the game

- **Status line.** While one of the game's menus is open (the front end, the pause menu, FusionFix's settings), a small box at the bottom left says that DLSS-IV is loaded and what runs, for example `DLSS-IV 1.2.0 · DLSS 310.9.16 · DLAA · model K` / `running`. It also says so when FusionFix's own anti-aliasing should be turned off.
- **FusionFix's menu.** DLSS-IV describes its settings in the [ASI Settings](https://github.com/ThirteenAG/FusionFixUtils/tree/master/asi_settings) format: upscaler, mode, DLSS model, sharpness, FSR version, HDR. FusionFix builds that host other plugins' settings (5.1.3 and later) show them in the game's own menu, and FusionFixHub can edit them outside the game. `plugins\DLSS-IV.cfg` is written in the same format, so the menu, the editor and the mod all read and write one file.
- **Live changes.** Sharpness and the HDR brightness settings apply while you play, from the menu or the file. Mode, model and upscaler apply after a restart.

**Known issue:** the current FusionFix development builds (5.1.3, December 2026) crash together with DLSS-IV within half a minute. The original 1.1 does the same, so the crash is not caused by this release. Those builds hook the Direct3D device themselves for FusionFix's own TAA/DLAA. Until that is solved, play with **FusionFix 5.1.2**, the latest release, where everything above except the in-menu rows works.

## What is in the package

| Path in the zip | What |
|---|---|
| `plugins/DLSS-IV.asi`, `plugins/DLSS-IV.cfg` | the mod and its settings, beside FusionFix's own .asi |
| `DLSSIV/dlssiv-helper.exe` | the 64-bit helper that runs the upscalers |
| `DLSSIV/nvngx_dlss.dll` | NVIDIA DLSS 310.9.16, from [NVIDIA/DLSS](https://github.com/NVIDIA/DLSS) |
| `DLSSIV/amd_fidelityfx_*.dll`, `amd_ags_x64.dll` | AMD FSR SDK 2.4.0 (FSR 4.1.2), from [FidelityFX-SDK](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK) |
| `DLSSIV/libxess.dll` | Intel XeSS 3.0.2, from [intel/xess](https://github.com/intel/xess) |
| `DLSSIV/licenses/` | this project's licence and NOTICE, and every vendor licence |

The vendor files are the vendors' own signed files, unmodified. `tools/fetch-runtime.ps1` and
`tools/fetch-xess.ps1` check each one's hash and signature. The package carries no DXVK and changes no FusionFix
file: FusionFix with Graphics API = Vulkan already brings DXVK 3.1.1, the version the mod is built against.

## Build the package yourself

```
.\tools\fetch-ngx.ps1
.\tools\fetch-xess.ps1 -Runtime
.\tools\fetch-runtime.ps1
.\build.ps1 -Release
.\build-host.ps1 -Release
.\package.ps1
```

`dist\` then holds the zip and `SHA256SUMS.txt`. You need the build tools listed below. `.github/workflows/build.yml`
runs the same steps for every release.

## Original documentation

The sections below are the original author's.

### How it is put together

- `DLSS-IV.asi` (32-bit, `source/`) runs inside the game. It reads the engine's matrices and depth, draws the motion
  vectors, and hands the frame to the helper through DXVK's Vulkan interop.
- `dlssiv-helper.exe` (64-bit, `host/`) runs the upscalers: NVIDIA DLSS through NGX, AMD FSR through the FidelityFX
  API, and Intel XeSS. They are 64-bit only, which is why the helper is a separate program.
- `dlssiv-fg.dll` (64-bit, `ffx-own/`) is the frame generation library. It is built from AMD's FidelityFX SDK source in
  `external/ffx`, with this project's own changes.

The game needs FusionFix with its Graphics API option set to Vulkan, and DXVK. The release zip on this repository's
[Releases](https://github.com/itaskaev2/DLSSIV/releases) page has everything else a player needs.

### What you need to build

- Windows 10 or 11.
- Visual Studio 2022, or its Build Tools, with the C++ x86 and x64 tools and a Windows SDK. The build scripts find it
  with `vswhere`. To use a different install, set `DLSSIV_VSROOT` to its folder.
- Windows PowerShell 5.1, which comes with Windows.
- Python 3 on `PATH`. `build.ps1` runs `tools/check-cfg.py`, and the checks and test harnesses in `tools/` are Python.
  Without Python, `build.ps1` skips that check and says so.
- git, optionally. The build id in the log and the date in the binaries' headers come from the current commit. Without
  git the id is `unknown-source`.

### Get the NVIDIA and Intel files

The NVIDIA DLSS SDK and Intel XeSS licences do not allow their files in this repository, so two scripts fetch them:

```
.\tools\fetch-ngx.ps1
.\tools\fetch-xess.ps1
```

`fetch-ngx.ps1` downloads six headers, the import library and NVIDIA's licence from
https://github.com/NVIDIA/DLSS. `fetch-xess.ps1` downloads Intel's XeSS SDK 3.0.2 zip (about 77 MB) from
https://github.com/intel/xess and takes the headers and the licence out of it. Both check every file against a
recorded hash and refuse anything else. If you already have the files, pass `-FromLocal` with a folder (for XeSS, the
zip itself works too) and nothing is downloaded. Git ignores everything the two scripts write.

### Build

In PowerShell, from the repository's root folder:

```
.\build.ps1 -Ship
```

This builds both programs the way a release ships them: `DLSS-IV.asi` in the root folder and
`host\dlssiv-helper.exe`. The other builds:

| Command | What it builds |
|---|---|
| `.\build.ps1` | the development `.asi`, with the extra logging |
| `.\build.ps1 -Release` | the release `.asi` without frame generation |
| `.\build-host.ps1` | the development helper |
| `.\build-host.ps1 -Release -Fg` | the release helper with frame generation (`-Ship` runs this one) |
| `.\build-ffx-own.ps1 -Target dlssiv-fg` | `dlssiv-fg.dll`, into `obj\dlssiv-fg` |

The `.asi` and the helper are a pair. They check each other's protocol version when they connect, so always use two
files built from the same source.

The release helper loads only a `dlssiv-fg.dll` whose size and SHA-256 match `tools/ffx-own/RECORD-dlssiv-fg-cut.txt`.
A build of the library matches that record byte for byte only with the compiler, linker and Windows SDK the record
names.

The compiled shader headers next to each `.hlsl` in `source/shaders` are committed. After you change a shader, run
`.\tools\compile-shaders.ps1` (it uses `fxc` from the Windows SDK). `build.ps1` stops when a shader is newer than its
header.

### Try a build in the game

Install the release zip from [Releases](https://github.com/itaskaev2/DLSSIV/releases) first. Then copy your
`DLSS-IV.asi` over `plugins\DLSS-IV.asi` (`-Deploy` below writes to the game folder itself instead, so keep one copy), and your
`dlssiv-helper.exe` over the one in its `DLSSIV` folder. `build.ps1 -Deploy <folder>` and
`build-host.ps1 -Deploy <folder>` do the copy, with the environment variable `GTAIV_ROOT` set to the folder that holds
your game folder.

### Checks and tests

`tools/` holds the checks and test harnesses for changes. Each one explains itself at the top of its file. Some to
start with:

```
python tools\check-source-bytes.py
python tools\check-cfg.py
python tools\check-fg-fence.py
.\tools\compile-shaders.ps1 -Verify
python tools\prove-ffx-own.py
```

Some harnesses need the graphics card. Harnesses that stage AMD's FidelityFX DLLs or Intel's `libxess.dll` read them
from `external/ffx` and `external/xess`: put AMD's files from the FidelityFX SDK 2.3.0 release there yourself, and run
`.\tools\fetch-xess.ps1 -Runtime` for Intel's.

### Licence

DLSS-IV is licensed under the Apache License 2.0: see `LICENSE`. `NOTICE` lists the third-party work in this repository
and its licences. AMD's FidelityFX SDK code, the Khronos Vulkan headers, the DLSS5-Feeder files and DXVK's interface
declarations keep their own licences, which are next to them.
