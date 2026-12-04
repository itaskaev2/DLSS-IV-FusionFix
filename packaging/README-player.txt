DLSS-IV for FusionFix
=====================

DLSS, DLAA, FSR and XeSS for Grand Theft Auto IV: The Complete Edition, as an add-on to FusionFix.
The mod reads the game's real motion vectors, so the image is anti-aliased like in a modern game:
no stair-stepping on wires, fences and foliage.

This is a fork of DLSS-IV by ChunkLeChuck (https://github.com/ChunkLeChuck/DLSSIV, Apache-2.0),
packaged so that it installs over FusionFix and has everything it needs.
Fork, releases and bug reports: https://github.com/itaskaev2/DLSSIV

-------------------------------------------------------------------------------
REQUIREMENTS
-------------------------------------------------------------------------------
- GTA IV: The Complete Edition (1.2.0.59), Steam or Rockstar Launcher.
- FusionFix 5.1 or newer, installed and working.
- In the game: Settings > Graphics > Graphics API = Vulkan (FusionFix menu).
  FusionFix then renders through its bundled DXVK 3.1.x; the mod needs it.
- DLSS / DLAA: an NVIDIA RTX card (20 series or newer).
  Other cards get FSR (AMD) or XeSS (Intel) automatically.
- Windows 10 or 11.

-------------------------------------------------------------------------------
INSTALL
-------------------------------------------------------------------------------
1. Unpack this zip into the folder that holds GTAIV.exe (the same folder where
   FusionFix's plugins\ folder is). Allow it to merge the plugins folder.
   You get:
       plugins\DLSS-IV.asi
       plugins\DLSS-IV.cfg
       DLSSIV\  (the helper and the NVIDIA, AMD and Intel files)
2. Start the game. In FusionFix's graphics menu set:
       Graphics API  = Vulkan
       Antialiasing  = Off   (the mod does the anti-aliasing)
3. Play. DLSS-IV.log appears next to GTAIV.exe and says what runs.

If you used the old Nexus version: delete DLSS-IV.asi and DLSS-IV.cfg from the
game folder itself (not plugins\) first, or two copies will load.

-------------------------------------------------------------------------------
SETTINGS (plugins\DLSS-IV.cfg)
-------------------------------------------------------------------------------
quality=0   DLAA: native resolution, the best image (about a quarter of the
            frame rate when the GPU is the limit)
quality=1   Quality (default): renders at 67 % and upscales; usually faster
            than the game without the mod
quality=2/3/4   Balanced / Performance / Ultra Performance
sharpness=0.3   if the image looks soft (0 = off)
hdr=1       HDR output (Windows HDR on, game in Borderless)
The file explains every setting.

This build has no frame generation. A 60 Hz screen does not need it; play with
vsync and FusionFix's FPS limiter at your refresh rate.

-------------------------------------------------------------------------------
REMOVE
-------------------------------------------------------------------------------
Close the game and run DLSSIV\uninstall.cmd, or delete plugins\DLSS-IV.asi,
plugins\DLSS-IV.cfg and the DLSSIV folder. FusionFix itself is not touched.

-------------------------------------------------------------------------------
IF IT DOES NOT START
-------------------------------------------------------------------------------
Look next to GTAIV.exe for DLSS-IV-DID-NOT-START.txt or DLSS-IV-WARNINGS.txt:
they say why in one line. The usual causes: Graphics API is DirectX 9 (switch
to Vulkan), the DLSSIV folder is missing or from another version, or a second
DLSS-IV.asi is in the game folder.

-------------------------------------------------------------------------------
LICENCES
-------------------------------------------------------------------------------
DLSS-IV: Apache License 2.0, (c) 2026 Chunk; fork changes (c) 2026 itaskaev2.
NVIDIA DLSS, AMD FidelityFX FSR, Intel XeSS: the vendors' own files, unmodified,
under their licences in DLSSIV\licenses\. NVIDIA, DLSS, AMD, FSR, Intel and XeSS
are trademarks of their owners. Not affiliated with Rockstar Games, Take-Two,
the FusionFix team, NVIDIA, AMD or Intel.


===============================================================================
ПО-РУССКИ
===============================================================================
DLSS, DLAA, FSR и XeSS для GTA IV: The Complete Edition, дополнение к FusionFix.
Мод берёт настоящие векторы движения из движка, поэтому сглаживание как в
современных играх: без лесенок на проводах, заборах и листве.

Это форк DLSS-IV от ChunkLeChuck (https://github.com/ChunkLeChuck/DLSSIV,
Apache-2.0), собранный так, чтобы ставиться поверх FusionFix со всем нужным.

ТРЕБОВАНИЯ
- GTA IV: The Complete Edition (1.2.0.59).
- FusionFix 5.1 или новее.
- В меню FusionFix: Graphics API = Vulkan.
- DLSS/DLAA: видеокарта NVIDIA RTX. На других картах сам включится FSR или XeSS.

УСТАНОВКА
1. Распакуйте архив в папку с GTAIV.exe (туда же, где папка plugins от
   FusionFix), согласитесь на слияние папки plugins.
2. В графическом меню FusionFix: Graphics API = Vulkan, Antialiasing = Off.
3. Играйте. Рядом с GTAIV.exe появится DLSS-IV.log с отчётом.

Если стояла старая версия с Nexus: сначала удалите DLSS-IV.asi и DLSS-IV.cfg
из самой папки игры (не из plugins), иначе загрузятся две копии.

НАСТРОЙКИ (plugins\DLSS-IV.cfg)
quality=0 - DLAA, лучшая картинка в родном разрешении;
quality=1 - Quality (по умолчанию), рендер 67 %, обычно быстрее игры без мода;
sharpness=0.3 - если картинка мягкая; hdr=1 - вывод в HDR.
Генерации кадров в этой сборке нет.

УДАЛЕНИЕ
Закройте игру и запустите DLSSIV\uninstall.cmd (или удалите plugins\DLSS-IV.asi,
plugins\DLSS-IV.cfg и папку DLSSIV). FusionFix не затрагивается.

ЕСЛИ НЕ ЗАПУСКАЕТСЯ
Рядом с GTAIV.exe будет DLSS-IV-DID-NOT-START.txt или DLSS-IV-WARNINGS.txt с
причиной. Чаще всего: Graphics API стоит DirectX 9, нет папки DLSSIV или она от
другой версии, либо в папке игры лежит вторая копия DLSS-IV.asi.
