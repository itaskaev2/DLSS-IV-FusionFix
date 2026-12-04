DLSS, DLAA, FSR and XeSS for **GTA IV: The Complete Edition**, as an add-on to **FusionFix**. The mod takes real motion vectors from the engine, so wires, fences and foliage lose their jaggies.

Built on [DLSS-IV by ChunkLeChuck](https://github.com/ChunkLeChuck/DLSSIV) (Apache-2.0). GitHub Actions builds the package from this repository; it drops in over FusionFix.

### New in 1.3.0

- **In-game settings panel.** Open the pause menu. The panel at the bottom left shows what runs and lets you change DLSS-IV with these keys:
  - **F5**: upscaler (Automatic / DLSS / FSR / XeSS);
  - **F6**: mode (DLAA / Quality / Balanced / Performance / Ultra Performance);
  - **F7**: DLSS model (K recommended / M / L / J / driver);
  - **F8 / F9**: sharpness down / up.

  Sharpness applies at once. Upscaler, mode and model apply after a restart, and until then the panel shows the new value with a star. Changes go into `plugins\DLSS-IV.cfg`. The keys work only while the game's menu is open. English and Russian.
- **Status text fixed.** The status line no longer shows garbled characters (`Â·` and broken Russian).

### Since 1.2.0

- Settings described for FusionFix's plugin menu (ASI Settings), one settings file shared with it, live sharpness.
- A fix for the Present hook loop with overlays that re-hook (Steam's).

**Tested with FusionFix 5.1.2, the latest stable release.** FusionFix's 5.1.3 development builds do not work with DLSS-IV yet.

### Install

1. GTA IV 1.2.0.59 with **FusionFix 5.1.2**.
2. Unpack `DLSS-IV-1.3.0-FusionFix.zip` into the folder with `GTAIV.exe`, merging `plugins`. The zip replaces `plugins\DLSS-IV.cfg`: pick your mode again with F6 in the pause menu.
3. FusionFix graphics menu: **Graphics API = Vulkan**, **Antialiasing = Off**.
4. Play.

To remove the mod, run `DLSSIV\uninstall.cmd`. The vendor files are unmodified, and each is checked by hash and signature:
- NVIDIA DLSS 310.9.16;
- AMD FSR SDK 2.4.0;
- Intel XeSS 3.0.2.

Their licences are in `DLSSIV\licenses\`. Not affiliated with Rockstar Games, Take-Two, the FusionFix team, NVIDIA, AMD or Intel.
