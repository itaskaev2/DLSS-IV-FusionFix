DLSS, DLAA, FSR and XeSS for **GTA IV: The Complete Edition**, as an add-on to **FusionFix**. The mod takes real motion vectors from the engine, so the anti-aliasing works like in a modern game: wires, fences and foliage lose their jaggies. HDR output is included.

This is a fork of [DLSS-IV by ChunkLeChuck](https://github.com/ChunkLeChuck/DLSSIV) (Apache-2.0). This package is the original 1.1 source, built by GitHub Actions from this repository and packaged to drop in over FusionFix.

### Install

1. Requires GTA IV 1.2.0.59 with **FusionFix 5.1 or newer**.
2. Unpack `DLSS-IV-1.1.1-FusionFix.zip` into the folder with `GTAIV.exe`, merging `plugins`.
3. In FusionFix's graphics menu: **Graphics API = Vulkan**, **Antialiasing = Off**.
4. Play. `DLSS-IV.log` appears next to `GTAIV.exe`.

Settings are in `plugins\DLSS-IV.cfg`: `quality=0` is DLAA, and the default `quality=1` is DLSS Quality. To remove the mod, run `DLSSIV\uninstall.cmd`. If an older version put `DLSS-IV.asi` in the game folder itself, delete it first.

### What is inside

- `plugins\DLSS-IV.asi` and `DLSS-IV.cfg`: DLSS-IV 1.1 (plain release, no frame generation).
- `DLSSIV\`: the helper, plus these vendor files:
  - NVIDIA DLSS 310.9.16;
  - AMD FSR SDK 2.4.0 (FSR 4.1.2);
  - Intel XeSS 3.0.2.

  These are the vendors' signed files, unmodified, each checked by hash and signature. All licences are in `DLSSIV\licenses\`.
- No DXVK and no FusionFix file. FusionFix with Vulkan already ships DXVK 3.1.1, the version the mod needs.

DLSS and DLAA need an NVIDIA RTX card; AMD and Intel cards get FSR or XeSS on their own. Tested on an RTX 4080 SUPER with FusionFix 5.1.2: DLAA at 4K, locked 60 fps.

Not affiliated with Rockstar Games, Take-Two, the FusionFix team, NVIDIA, AMD or Intel.

`SHA256SUMS.txt` lists the hash of every file in the zip.
