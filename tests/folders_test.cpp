// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of recomp-common: https://github.com/tmcleroy/recomp-common
//
// Where the player's things are (src/folders.h): the folder a download was unpacked to, and portable mode.
#include "folders.h"

#include <cstdio>
#include <fstream>
#include <iterator>
#include <vector>

namespace fs = std::filesystem;

static int failures = 0;
#define CHECK(x)                                                         \
    do {                                                                 \
        if (!(x)) {                                                      \
            std::fprintf(stderr, "%s:%d: FAILED: %s\n", __FILE__, __LINE__, #x); \
            failures++;                                                  \
        }                                                                \
    } while (0)

static void unset_appimage() {
#ifdef _WIN32
    _putenv_s("APPIMAGE", "");
#else
    unsetenv("APPIMAGE");
#endif
}

int main() {
    unset_appimage();
    const fs::path root = fs::temp_directory_path() / "recomp-folders-test";
    fs::remove_all(root);
    // The folder the download was unpacked to
    CHECK(recomp::InstallFolder(root / "Game") == root / "Game");
    CHECK(recomp::InstallFolder((root / "Game").string() + "/") == root / "Game");
    CHECK(recomp::InstallFolder(root / "Games" / "My Game.app" / "Contents" / "MacOS") == root / "Games");
    CHECK(recomp::InstallFolder(root / "Games" / "My Game.app" / "Contents" / "Resources") == root / "Games");
    CHECK(recomp::InstallFolder(root / "Contents" / "MacOS") == root / "Contents" / "MacOS");  // (not in an app)
    CHECK(recomp::InstallFolder(root / "x.app") == root / "x.app");  // (a folder that only looks like one)
    const fs::path image = root / "Drive" / "Game.AppImage";
#ifdef _WIN32
    _putenv_s("APPIMAGE", image.string().c_str());
#else
    setenv("APPIMAGE", image.string().c_str(), 1);
#endif
    CHECK(recomp::InstallFolder("/tmp/.mount_Game123/usr/bin") == root / "Drive");
    unset_appimage();

    // Portable mode: only with portable.txt, a file, where the download was unpacked
    fs::create_directories(root / "Game");
    CHECK(recomp::PortableFolder(root / "Game").empty());
    std::ofstream(root / "Game" / "portable.txt") << "";
    CHECK(recomp::PortableFolder(root / "Game") == root / "Game" / "user");
    fs::create_directories(root / "Mac" / "My Game.app" / "Contents" / "MacOS");
    std::ofstream(root / "Mac" / "My Game.app" / "Contents" / "MacOS" / "portable.txt") << "";  // (in the app: not it)
    CHECK(recomp::PortableFolder(root / "Mac" / "My Game.app" / "Contents" / "MacOS").empty());
    std::ofstream(root / "Mac" / "portable.txt") << "";
    CHECK(recomp::PortableFolder(root / "Mac" / "My Game.app" / "Contents" / "MacOS") == root / "Mac" / "user");
    fs::create_directories(root / "Folder" / "portable.txt");  // (a folder of that name is not the marker)
    CHECK(recomp::PortableFolder(root / "Folder").empty());

    // A folder's name: kept, but for what Windows refuses in one
    CHECK(recomp::FolderName("X-Men: Children of the Atom", false) == "X-Men: Children of the Atom");
    CHECK(recomp::FolderName("X-Men: Children of the Atom", true) == "X-Men - Children of the Atom");
    CHECK(recomp::FolderName("Marvel vs. Capcom", true) == "Marvel vs. Capcom");
    CHECK(recomp::FolderName("A <b> \"c\" d/e\\f|g?h*", true) == "A b c defgh");
    CHECK(recomp::FolderName("Trailing. ", true) == "Trailing");
    CHECK(recomp::FolderName("??", true) == "_");

    // The folders in a chosen one, for the sets sorted into folders: it first, then a level at a time, by name
    {
        const fs::path roms = root / "ROMs";
        for (const char *one : {"CPS2 HACKS", "CPS1", "CPS2", "CPS2/More", ".hidden", "Tool.app/Contents", "A/B/C/D"}) {
            fs::create_directories(roms / one);
        }
        std::ofstream(roms / "sfa2u.zip") << "";  // (files are not folders)
        const std::vector<fs::path> got = recomp::FoldersWithin(roms);
        const std::vector<fs::path> want = {roms,           roms / "A",          roms / "CPS1",     roms / "CPS2",
                                            roms / "CPS2 HACKS", roms / "A" / "B", roms / "CPS2" / "More", roms / "A" / "B" / "C"};
        CHECK(got == want);  // (A/B/C/D: four levels down, past the three looked in)
        CHECK(recomp::FoldersWithin(roms, 3, 2).size() == 2);
        CHECK(recomp::FoldersWithin(roms / "sfa2u.zip").empty());
        CHECK(recomp::FoldersWithin(roms / "missing").empty());
#ifndef _WIN32
        fs::create_directory_symlink(roms, roms / "CPS1" / "back");  // (a link back up: not listed again)
        CHECK(recomp::FoldersWithin(roms).size() == want.size());
#endif
    }

    // A collection's games' folders, and the ones from before they were in the collection's
    {
        const fs::path all = root / "Support", mine = all / "Collection";
        const auto put = [](const fs::path &file, const char *text) {
            fs::create_directories(file.parent_path());
            std::ofstream(file) << text;
        };
        const auto text = [](const fs::path &file) {
            std::ifstream in(file);
            return std::string(std::istreambuf_iterator<char>(in), {});
        };
        const std::string slash = mine.string() + "/";  // (as SDL_GetPrefPath gives it)
        fs::create_directories(mine);
        CHECK(recomp::NoEndSlash(slash) == mine && recomp::NoEndSlash(mine) == mine && recomp::NoEndSlash("/") == "/");
        CHECK(recomp::CollectionGameFolder(slash, "None") == mine / "Games" / "None" && !fs::exists(mine / "Games"));
        CHECK(recomp::CollectionGameFolder(slash, "Collection") == mine / "Games" / "Collection" && fs::exists(mine));
        // (moved in whole)
        put(all / "Old" / "settings.ini", "old");
        put(all / "Old" / "saves" / "state1.bin", "one");
        CHECK(recomp::CollectionGameFolder(slash, "Old") == mine / "Games" / "Old");
        CHECK(!fs::exists(all / "Old") && text(mine / "Games" / "Old" / "saves" / "state1.bin") == "one");
        // (only set up since: the earlier one's settings back, the new ones kept aside)
        put(all / "Set" / "settings.ini", "old");
        put(all / "Set" / "saves" / "sram.bin", "records");
        put(mine / "Games" / "Set" / "settings.ini", "new");
        for (int twice = 0; twice < 2; twice++) {
            CHECK(recomp::CollectionGameFolder(slash, "Set") == mine / "Games" / "Set" && !fs::exists(all / "Set"));
            CHECK(text(mine / "Games" / "Set" / "settings.ini") == "old" && text(mine / "Games" / "Set" / "saves" / "sram.bin") == "records");
            CHECK(text(mine / "Games" / "Set" / "earlier" / "settings.ini") == "new" && !fs::exists(mine / "Games" / "Set.new"));
        }
        // (played since: what it has stays, what it has not got comes)
        put(all / "Both" / "settings.ini", "old");
        put(all / "Both" / "saves" / "sram.bin", "old");
        put(all / "Both" / "saves" / "state1.bin", "one");
        put(all / "Both" / "saves" / "videos" / "a.mp4", "a");
        put(mine / "Games" / "Both" / "settings.ini", "new");
        put(mine / "Games" / "Both" / "saves" / "sram.bin", "new");
        put(mine / "Games" / "Both" / "saves" / "videos" / "b.mp4", "b");
        const fs::path both = mine / "Games" / "Both";
        CHECK(recomp::CollectionGameFolder(slash, "Both") == both && !fs::exists(all / "Both"));
        CHECK(text(both / "settings.ini") == "new" && text(both / "saves" / "sram.bin") == "new");
        CHECK(text(both / "saves" / "state1.bin") == "one" && text(both / "saves" / "videos" / "a.mp4") == "a" &&
              text(both / "saves" / "videos" / "b.mp4") == "b");
        CHECK(text(both / "earlier" / "settings.ini") == "old" && text(both / "earlier" / "saves" / "sram.bin") == "old");
        CHECK(!fs::exists(both / "earlier" / "saves" / "state1.bin") && !fs::exists(both / "earlier" / "saves" / "videos"));
    }

    fs::remove_all(root);
    if (failures == 0) {
        std::printf("folders_test: all as it should be\n");
    }
    return failures == 0 ? 0 : 1;
}
