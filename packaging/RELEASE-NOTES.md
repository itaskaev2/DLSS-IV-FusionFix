DLSS, DLAA, FSR and XeSS for **GTA IV: The Complete Edition**, as an add-on to **FusionFix**. The mod takes real motion vectors from the engine, so wires, fences and foliage lose their jaggies.

This is a fork of [DLSS-IV by ChunkLeChuck](https://github.com/ChunkLeChuck/DLSSIV) (Apache-2.0), built by GitHub Actions from this repository and packaged to drop in over FusionFix.

### New in 1.2.0

- **Status line in the game's menus.** While the front end, the pause menu or FusionFix's settings are open, the bottom left shows that DLSS-IV is loaded and what runs: `DLSS-IV 1.2.0 · DLSS 310.9.16 · DLAA · model K` / `running`. It also tells you when FusionFix's own anti-aliasing should be set to Off.
- **Settings for FusionFix's menu.** DLSS-IV now describes its settings in the ASI Settings format: upscaler, mode, DLSS model (K by default), sharpness, FSR version, HDR. FusionFix builds with the plugin menu (5.1.3 and later) show them in the game; FusionFixHub can edit them outside it. The texts are in English and Russian.
- **One settings file.** `plugins\DLSS-IV.cfg` is now written in the same format the menu and the editor write. A missing file is created with the defaults.
- **Live sharpness.** Sharpness now changes while you play, even from 0, and so do the HDR brightness settings.

**Known issue:** the current FusionFix development builds (5.1.3, December 2026) crash with DLSS-IV within half a minute. The original 1.1 does the same, so this release does not cause it. Play with **FusionFix 5.1.2**, the latest release, until it is solved. Everything above works there except the rows in FusionFix's menu.

### Install

1. GTA IV 1.2.0.59 with **FusionFix 5.1.2**.
2. Unpack `DLSS-IV-1.2.0-FusionFix.zip` into the folder with `GTAIV.exe`, merging `plugins`. Coming from 1.1.1: the zip replaces `plugins\DLSS-IV.cfg`. Set your mode again (`quality = 0` is DLAA).
3. FusionFix graphics menu: **Graphics API = Vulkan**, **Antialiasing = Off**.
4. Play.

To remove the mod, run `DLSSIV\uninstall.cmd`. The vendor files (NVIDIA DLSS 310.9.16, AMD FSR SDK 2.4.0, Intel XeSS 3.0.2) are unmodified and checked by hash and signature. Their licences are in `DLSSIV\licenses\`. Not affiliated with Rockstar Games, Take-Two, the FusionFix team, NVIDIA, AMD or Intel.
