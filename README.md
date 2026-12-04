# DLSS-IV for FusionFix

[![Download](https://img.shields.io/github/v/release/itaskaev2/DLSS-IV-FusionFix?label=download&color=76b900)](https://github.com/itaskaev2/DLSS-IV-FusionFix/releases/latest)
[![Downloads](https://img.shields.io/github/downloads/itaskaev2/DLSS-IV-FusionFix/total?color=76b900)](https://github.com/itaskaev2/DLSS-IV-FusionFix/releases)
[![Build](https://github.com/itaskaev2/DLSS-IV-FusionFix/actions/workflows/build.yml/badge.svg)](https://github.com/itaskaev2/DLSS-IV-FusionFix/actions/workflows/build.yml)
![Tested with FusionFix 5.1.2](https://img.shields.io/badge/tested%20with-FusionFix%205.1.2%20(latest%20stable)-5319e7)
![GTA IV 1.2.0.59](https://img.shields.io/badge/GTA%20IV-1.2.0.59-orange)
[![License: Apache-2.0](https://img.shields.io/badge/license-Apache--2.0-blue)](LICENSE)

Real **DLSS, DLAA, FSR and XeSS** for Grand Theft Auto IV and Episodes from Liberty City, as an add-on to
[FusionFix](https://github.com/ThirteenAG/GTAIV.EFLC.FusionFix). The mod reads the game's own motion vectors, so the
anti-aliasing works like in a modern game: no stair-stepping on wires, fences, glass and foliage.

**[Download the latest release](https://github.com/itaskaev2/DLSS-IV-FusionFix/releases/latest)**

![DLAA at 4K](docs/images/dlaa-4k.jpg)

## Features

- **DLSS and DLAA** on NVIDIA RTX cards, with NVIDIA's DLSS 310.9.16 runtime and model K by default; **FSR 4 / 3.1** on AMD and **XeSS** on Intel, picked automatically.
- **Made for FusionFix:** drops into `plugins\` next to FusionFix's own `.asi`, uses FusionFix's Vulkan (DXVK) and changes no FusionFix file.
- **In-game settings panel:** open the pause menu and change DLSS-IV right there with **F5** (upscaler), **F6** (mode), **F7** (DLSS model) and **F8/F9** (sharpness). The panel also shows what runs: `DLSS-IV 1.3.0 · DLSS 310.9.16 · running`. English and Russian.
- **Ready for FusionFix's plugin menu:** the same settings are described in FusionFix's ASI Settings format, so FusionFix builds with a plugin menu show them too. Everything is also in `plugins\DLSS-IV.cfg`.
- **Live changes:** sharpness and the HDR brightness settings change while you play.
- **HDR output** and a faster render thread from the original mod.
- **One zip with everything:** NVIDIA, AMD and Intel runtimes included. Each file is checked by hash and signature, and GitHub Actions builds the zip from this repository.

## DLAA against FusionFix's FXAA

Crops of the same 4K frame, shown at 2x:

![Kitchen: FXAA against DLAA](docs/images/compare-kitchen.jpg)
![Lamp and ceiling: FXAA against DLAA](docs/images/compare-door.jpg)

## Install

1. GTA IV: The Complete Edition (1.2.0.59) with **FusionFix 5.1.2**.
2. Unpack `DLSS-IV-<version>-FusionFix.zip` into the folder that holds `GTAIV.exe`, merging `plugins`.
3. In FusionFix's graphics menu set **Graphics API = Vulkan** and **Antialiasing = Off**.
4. Play.

Change the settings in the pause menu with F5-F9, or in `plugins\DLSS-IV.cfg` (`quality = 0` is DLAA; the default
`quality = 1` is DLSS Quality). To remove the mod, run
`DLSSIV\uninstall.cmd` with the game closed. If the mod can't start, `DLSS-IV-DID-NOT-START.txt` next to `GTAIV.exe`
says why.

**Known issue:** FusionFix's 5.1.3 development builds do not work with DLSS-IV yet. Play with FusionFix 5.1.2, the
latest stable release. The settings rows in FusionFix's menu will appear with a FusionFix release that has the plugin menu.

Build it yourself: [docs/BUILDING.md](docs/BUILDING.md). Bug reports: [issues](https://github.com/itaskaev2/DLSS-IV-FusionFix/issues).

---

### Credits

- **[DLSS-IV](https://github.com/ChunkLeChuck/DLSSIV) by ChunkLeChuck (Chunk).** The mod itself: motion vectors from GTA IV's engine, the DLSS/FSR/XeSS helper, HDR and the threaded renderer. This project is built on its source under the Apache License 2.0. The original author's documentation is in [docs/ORIGINAL-README.md](docs/ORIGINAL-README.md) and [docs/CONFIG.md](docs/CONFIG.md).
- **[FusionFix](https://github.com/ThirteenAG/GTAIV.EFLC.FusionFix) by ThirteenAG and contributors**, and its [ASI Settings](https://github.com/ThirteenAG/FusionFixUtils/tree/master/asi_settings) format.
- **NVIDIA DLSS, AMD FidelityFX FSR, Intel XeSS:** the vendors' SDKs and runtimes, under their own licences.

Licensed under the Apache License 2.0: see [LICENSE](LICENSE) and [NOTICE](NOTICE). Not affiliated with Rockstar
Games, Take-Two Interactive, the FusionFix team, NVIDIA, AMD or Intel.
