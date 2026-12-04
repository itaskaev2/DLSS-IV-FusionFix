// default-cfg: writes the settings file a fresh install starts with, from the description built into DLSS-IV.asi, with
// ASI Settings' reference writer (the same text FusionFix's menu and FusionFixHub write). package.ps1 builds and runs it.
//     default-cfg.exe <DLSS-IV.asi> <out.cfg>
#include "../../source/settings/asi/asi_settings.hpp"
#include <cstdio>
#include <fstream>

int wmain(int argc, wchar_t** argv)
{
    if (argc != 3) { fprintf(stderr, "usage: default-cfg <plugin.asi> <out.cfg>\n"); return 2; }
    asi_settings::DescribedFile file;
    std::string error;
    if (!asi_settings::ReadPluginFile(argv[1], file, &error)) { fprintf(stderr, "cannot read the description: %s\n", error.c_str()); return 1; }
    std::vector<asi_settings::Slot> slots;
    for (auto& s : file.description.settings)
    {
        asi_settings::Slot slot;
        slot.setting = &s;
        asi_settings::SetDefault(slot);
        slots.push_back(std::move(slot));
    }
    asi_settings::Texts english = file.texts;
    english.Select("en");
    const std::string text = asi_settings::WriteCfg(file.description, english.Resolve(file.description.name), english, slots, nullptr);
    std::ofstream out(argv[2], std::ios::binary);
    out.write(text.data(), (std::streamsize)text.size());
    if (!out) { fprintf(stderr, "cannot write the file\n"); return 1; }
    printf("wrote %zu bytes, %zu settings\n", text.size(), slots.size());
    return 0;
}
