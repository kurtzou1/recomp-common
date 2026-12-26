// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of recomp-common: https://github.com/tmcleroy/recomp-common
// Startup caches for --list-features and ROM checks (launcher/src/start_cache.h).
#include "start_cache.h"

#include <chrono>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>

static int failures = 0;
#define CHECK(x)                                                                                                       \
    do {                                                                                                               \
        if (!(x)) {                                                                                                    \
            std::fprintf(stderr, "start_cache_test: %s:%d: %s\n", __FILE__, __LINE__, #x);                             \
            failures++;                                                                                                \
        }                                                                                                              \
    } while (0)

static void write_text(const std::filesystem::path& p, const std::string& data) {
    std::filesystem::create_directories(p.parent_path());
    std::ofstream out(p, std::ios::binary | std::ios::trunc);
    out << data;
}

static std::string read_text(const std::filesystem::path& p) {
    std::ifstream in(p, std::ios::binary);
    return std::string(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
}

int main() {
    namespace fs = std::filesystem;
    const fs::path root = fs::temp_directory_path() / "recomp_start_cache_test";
    std::error_code ec;
    fs::remove_all(root, ec);
    fs::create_directories(root, ec);

    // FeatureCache: round-trip, multiline values, empty output ignored, invalidation on binary change.
    {
        const fs::path exe = root / "bin" / "sfa2";
        const fs::path cache_file = root / "features-cache.txt";
        write_text(exe, "binary-v1");

        launcher::FeatureCache fc;
        fc.put(exe, "feat_a\tOn|Off\nfeat_b\t1:2:3\n");
        fc.put(root / "bin" / "empty", "");
        CHECK(fc.save(cache_file));

        launcher::FeatureCache loaded;
        loaded.load(cache_file);
        std::string out;
        CHECK(loaded.find(exe, out));
        CHECK(out == "feat_a\tOn|Off\nfeat_b\t1:2:3\n");
        CHECK(!loaded.find(root / "bin" / "empty", out));

        // Changing binary size invalidates cache.
        write_text(exe, "binary-v2-longer");
        CHECK(!loaded.find(exe, out));
    }

    // RomCache: file and directory stamps, v1 upgrade, v2 format, header invalidation, sibling invalidation, erase.
    {
        const fs::path rom_zip = root / "roms" / "mvsc.zip";
        const fs::path rom_dir = root / "roms_unpacked" / "sfa2";
        const fs::path cache_file = root / "rom-cache.txt";
        write_text(rom_zip, "zip-bytes");
        write_text(rom_dir / "rom1.bin", "123456");
        write_text(rom_dir / "rom2.bin", "abcdef");

        launcher::FileCheck zip_check;
        zip_check.result = launcher::FileCheck::Result::Good;
        zip_check.message = "Marvel Vs. Capcom (Euro 980123)";
        zip_check.versions = {
            {"mvsc", "Euro 980123", "Marvel Vs. Capcom (Euro 980123)"},
            {"mvscu", "USA 980123", "Marvel Vs. Capcom (USA 980123)"},
        };
        zip_check.version = 1;

        launcher::FileCheck dir_check;
        dir_check.result = launcher::FileCheck::Result::Usable;
        dir_check.message = "Street Fighter Alpha 2";

        launcher::FileCheck bad_check;
        bad_check.result = launcher::FileCheck::Result::NotUsable;
        bad_check.message = "Missing files";

        launcher::RomCache rc;
        rc.load(cache_file);
        CHECK(rc.put("mvsc", rom_zip.u8string(), "check-1", zip_check));
        CHECK(rc.put("sfa2", rom_dir.u8string(), "", dir_check));
        CHECK(!rc.put("bad", rom_zip.u8string(), "check-1", bad_check));
        CHECK(rc.save(cache_file));

        // Reload -> hits for both.
        launcher::RomCache loaded;
        loaded.load(cache_file);
        launcher::FileCheck got;
        CHECK(loaded.find("mvsc", rom_zip.u8string(), "check-1", got));
        CHECK(got.result == launcher::FileCheck::Result::Good);
        CHECK(got.message == zip_check.message);
        CHECK(got.version == 1);
        CHECK(got.versions.size() == 2);
        CHECK(got.versions[1].id == "mvscu");

        launcher::FileCheck got_dir;
        CHECK(loaded.find("sfa2", rom_dir.u8string(), "", got_dir));
        CHECK(got_dir.result == launcher::FileCheck::Result::Usable);
        CHECK(got_dir.message == dir_check.message);

        // Saved as v2 with no release-version field: the header is the cache's version.
        const std::string v2 = read_text(cache_file);
        CHECK(v2.rfind("v2\n4:mvsc", 0) == 0);

        // An entry's check version is the port's (Description::check_version): one saved with another version does
        // not match, so only that game's file is looked at again; putting it with the new version replaces it.
        CHECK(!loaded.find("mvsc", rom_zip.u8string(), "check-2", got));
        CHECK(!loaded.find("mvsc", rom_zip.u8string(), "", got));
        CHECK(loaded.put("mvsc", rom_zip.u8string(), "check-2", zip_check));
        CHECK(!loaded.find("mvsc", rom_zip.u8string(), "check-1", got));
        CHECK(loaded.find("mvsc", rom_zip.u8string(), "check-2", got));
        CHECK(loaded.find("sfa2", rom_dir.u8string(), "", got_dir));  // (another game's empty version stays)
        CHECK(loaded.save(cache_file));
        launcher::RomCache versioned;
        versioned.load(cache_file);
        CHECK(versioned.find("mvsc", rom_zip.u8string(), "check-2", got));
        CHECK(!versioned.find("mvsc", rom_zip.u8string(), "check-1", got));

        // A v1 cache (a release-version field after the header, no per-entry check version) is read: an update to
        // the launcher no longer throws the cache away. Its entries match a game whose check version is empty.
        auto field = [](const std::string& value) { return std::to_string(value.size()) + ":" + value + "\n"; };
        const fs::path v1_file = root / "rom-cache-v1.txt";
        write_text(v1_file, "v1\n" + field("1.0.0") + field("mvsc") + field(rom_zip.u8string()) + field(launcher::rom_stamp(rom_zip)) +
                                field("good") + field(zip_check.message) + field("1") + field("2") + field("mvsc") +
                                field("Euro 980123") + field("Marvel Vs. Capcom (Euro 980123)") + field("mvscu") +
                                field("USA 980123") + field("Marvel Vs. Capcom (USA 980123)") + field("sfa2") +
                                field(rom_dir.u8string()) + field(launcher::rom_stamp(rom_dir)) + field("usable") +
                                field(dir_check.message) + field("0") + field("0"));
        launcher::RomCache upgraded;
        upgraded.load(v1_file);
        CHECK(upgraded.find("mvsc", rom_zip.u8string(), "", got));
        CHECK(got.message == zip_check.message);
        CHECK(!upgraded.find("mvsc", rom_zip.u8string(), "check-1", got));
        CHECK(upgraded.find("sfa2", rom_dir.u8string(), "", got_dir));
        CHECK(got_dir.message == dir_check.message);

        // An unknown header is ignored rather than misread.
        const fs::path unknown_file = root / "rom-cache-unknown.txt";
        write_text(unknown_file, "v9\n" + v2.substr(3));
        launcher::RomCache unknown;
        unknown.load(unknown_file);
        CHECK(!unknown.find("mvsc", rom_zip.u8string(), "check-1", got));

        // A ROM path's stamp is taken once a session: a change within it is seen at the next launch, which misses.
        // Modifying a file inside the unpacked ROM dir invalidates the dir cache entry.
        write_text(rom_dir / "rom2.bin", "abcdef-changed");
        CHECK(loaded.find("sfa2", rom_dir.u8string(), "", got_dir));  // (this session's stamp, taken before the change)
        launcher::RomCache next_launch;
        next_launch.load(cache_file);
        CHECK(!next_launch.find("sfa2", rom_dir.u8string(), "", got_dir));

        // Modifying the ROM zip invalidates the file cache entry.
        write_text(rom_zip, "zip-bytes-updated");
        CHECK(loaded.find("mvsc", rom_zip.u8string(), "check-2", got));  // (still this session's stamp)
        launcher::RomCache next_launch_zip;
        next_launch_zip.load(cache_file);
        CHECK(!next_launch_zip.find("mvsc", rom_zip.u8string(), "check-2", got));

        // Loading a cache again forgets the stamps it took before.
        loaded.load(cache_file);
        CHECK(!loaded.find("sfa2", rom_dir.u8string(), "", got_dir));
        CHECK(!loaded.find("mvsc", rom_zip.u8string(), "check-2", got));

        // Erase works.
        CHECK(loaded.erase("mvsc"));
        CHECK(!loaded.erase("mvsc"));
    }

    fs::remove_all(root, ec);
    if (failures) {
        return 1;
    }
    std::puts("start_cache_test: all as it should be");
    return 0;
}
