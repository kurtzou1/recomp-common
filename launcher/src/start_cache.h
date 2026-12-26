// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of recomp-common: https://github.com/tmcleroy/recomp-common
//
// Disk caches for launcher startup:
//   - FeatureCache (features-cache.txt): each game binary's `--list-features` output, keyed by the binary's path,
//     size and modification time, so warm launches do not spawn every game program.
//   - RomCache (rom-cache.txt): each game's last usable FileCheck result, keyed by the ROM path and a fast
//     metadata stamp (file size + mtime + parent folder mtime, or folder entry count + sizes + mtimes), so warm
//     launches do not re-hash gigabytes of unchanged ROMs on every open. Its version is the file header (v2; a v1
//     file is read and saved as v2), not the launcher's release version, so an update keeps the cache. Each entry
//     also keeps the port's check version (Description::check_version): an entry saved with another version is
//     looked at again, so a port that changes what its check looks at rechecks only its own games.
#pragma once

#include <cstdint>
#include <filesystem>
#include <fstream>
#include <map>
#include <sstream>
#include <string>
#include <system_error>
#include <vector>

#include "launcher.h"

namespace launcher {

namespace detail {

inline long long mtime_ticks(const std::filesystem::path& path, bool& ok) {
    std::error_code error;
    const auto time = std::filesystem::last_write_time(path, error);
    if (error) {
        ok = false;
        return 0;
    }
    ok = true;
    return static_cast<long long>(time.time_since_epoch().count());
}

inline void write_field(std::string& out, const std::string& value) {
    out += std::to_string(value.size());
    out += ':';
    out += value;
    out += '\n';
}

inline bool read_field(std::istream& in, std::string& value) {
    std::string len_str;
    if (!std::getline(in, len_str, ':')) {
        return false;
    }
    size_t len = 0;
    try {
        len = static_cast<size_t>(std::stoull(len_str));
    } catch (...) {
        return false;
    }
    if (len > 4u * 1024u * 1024u) {  // sanity cap: 4 MB per field
        return false;
    }
    value.assign(len, '\0');
    if (len > 0 && !in.read(value.data(), static_cast<std::streamsize>(len))) {
        return false;
    }
    char nl = '\0';
    if (!in.get(nl) || nl != '\n') {
        return false;
    }
    return true;
}

inline bool write_atomic(const std::filesystem::path& path, const std::string& content) {
    std::error_code error;
    std::filesystem::create_directories(path.parent_path(), error);
    std::filesystem::path part = path;
    part += ".part";
    {
        std::ofstream out(part, std::ios::binary | std::ios::trunc);
        if (!out) {
            return false;
        }
        out.write(content.data(), static_cast<std::streamsize>(content.size()));
        if (!out.flush()) {
            return false;
        }
    }
    std::filesystem::rename(part, path, error);
    if (error) {
        std::filesystem::remove(part, error);
        return false;
    }
    return true;
}

}  // namespace detail

// Fast metadata stamp for a game binary (size + mtime). Empty if missing.
inline std::string program_stamp(const std::filesystem::path& program) {
    std::error_code error;
    const auto size = std::filesystem::file_size(program, error);
    if (error) {
        return {};
    }
    bool ok = false;
    const long long mtime = detail::mtime_ticks(program, ok);
    if (!ok) {
        return {};
    }
    return "p:" + std::to_string(static_cast<uint64_t>(size)) + ":" + std::to_string(mtime);
}

// Fast metadata stamp for a ROM file or unpacked ROM folder. Empty if missing.
// For a regular file, includes the parent folder's mtime too so adding/removing sibling split-set archives invalidates it.
// For a directory, hashes the direct children's count, total size, and mtimes without reading file contents.
inline std::string rom_stamp(const std::filesystem::path& path) {
    std::error_code error;
    const auto status = std::filesystem::status(path, error);
    if (error || !std::filesystem::exists(status)) {
        return {};
    }
    if (std::filesystem::is_regular_file(status)) {
        const auto size = std::filesystem::file_size(path, error);
        if (error) {
            return {};
        }
        bool ok = false;
        const long long mtime = detail::mtime_ticks(path, ok);
        if (!ok) {
            return {};
        }
        bool parent_ok = false;
        const long long parent_mtime = detail::mtime_ticks(path.parent_path(), parent_ok);
        return "f:" + std::to_string(static_cast<uint64_t>(size)) + ":" + std::to_string(mtime) + ":" +
               std::to_string(parent_ok ? parent_mtime : 0LL);
    }
    if (std::filesystem::is_directory(status)) {
        bool ok = false;
        const long long dir_mtime = detail::mtime_ticks(path, ok);
        if (!ok) {
            return {};
        }
        uint64_t count = 0;
        uint64_t total_size = 0;
        uint64_t mtime_mix = 0;
        for (std::filesystem::directory_iterator it(path, error), end; !error && it != end; it.increment(error)) {
            count++;
            std::error_code entry_err;
            if (it->is_regular_file(entry_err)) {
                const auto sz = it->file_size(entry_err);
                if (!entry_err) {
                    total_size += static_cast<uint64_t>(sz);
                }
            }
            const auto mt = it->last_write_time(entry_err);
            if (!entry_err) {
                const uint64_t v = static_cast<uint64_t>(mt.time_since_epoch().count());
                mtime_mix ^= v + 0x9e3779b97f4a7c15ULL + (mtime_mix << 6) + (mtime_mix >> 2);
            }
        }
        return "d:" + std::to_string(dir_mtime) + ":" + std::to_string(count) + ":" + std::to_string(total_size) + ":" +
               std::to_string(mtime_mix);
    }
    return {};
}

class FeatureCache {
public:
    void load(const std::filesystem::path& path) {
        entries_.clear();
        std::ifstream in(path, std::ios::binary);
        if (!in) {
            return;
        }
        std::string header;
        if (!std::getline(in, header) || header != "v1") {
            return;
        }
        while (in.peek() != std::char_traits<char>::eof()) {
            std::string key, stamp, output;
            if (!detail::read_field(in, key) || !detail::read_field(in, stamp) || !detail::read_field(in, output)) {
                break;
            }
            entries_[std::move(key)] = {std::move(stamp), std::move(output)};
        }
    }

    bool save(const std::filesystem::path& path) const {
        std::string out = "v1\n";
        for (const auto& [key, entry] : entries_) {
            detail::write_field(out, key);
            detail::write_field(out, entry.stamp);
            detail::write_field(out, entry.output);
        }
        return detail::write_atomic(path, out);
    }

    bool find(const std::filesystem::path& program, std::string& output) const {
        const std::string stamp = program_stamp(program);
        if (stamp.empty()) {
            return false;
        }
        const auto it = entries_.find(program.u8string());
        if (it == entries_.end() || it->second.stamp != stamp || it->second.output.empty()) {
            return false;
        }
        output = it->second.output;
        return true;
    }

    void put(const std::filesystem::path& program, const std::string& output) {
        if (output.empty()) {
            return;
        }
        const std::string stamp = program_stamp(program);
        if (stamp.empty()) {
            return;
        }
        entries_[program.u8string()] = {stamp, output};
    }

private:
    struct Entry {
        std::string stamp;
        std::string output;
    };
    std::map<std::string, Entry> entries_;
};

class RomCache {
public:
    // The cache's version is the file header, not the launcher's release version, so updating the launcher keeps
    // the entries. (v1 had a release-version field after the header, read and dropped, and no per-entry check
    // version; v2 has no release-version field and a check version per entry. Raise the header only when a field
    // or what a FileCheck says changes.)
    void load(const std::filesystem::path& path) {
        entries_.clear();
        stamps_.clear();
        std::ifstream in(path, std::ios::binary);
        if (!in) {
            return;
        }
        std::string header;
        if (!std::getline(in, header) || (header != "v1" && header != "v2")) {
            return;
        }
        if (header == "v1") {
            std::string release_version;
            if (!detail::read_field(in, release_version)) {
                return;
            }
        }
        while (in.peek() != std::char_traits<char>::eof()) {
            std::string slot_key, rom_path, stamp, check_version, res_str, message, ver_idx_str, ver_count_str;
            if (!detail::read_field(in, slot_key) || !detail::read_field(in, rom_path) || !detail::read_field(in, stamp) ||
                (header == "v2" && !detail::read_field(in, check_version)) || !detail::read_field(in, res_str) ||
                !detail::read_field(in, message) || !detail::read_field(in, ver_idx_str) || !detail::read_field(in, ver_count_str)) {
                break;
            }
            FileCheck check;
            if (res_str == "good") {
                check.result = FileCheck::Result::Good;
            } else if (res_str == "usable") {
                check.result = FileCheck::Result::Usable;
            } else {
                continue;
            }
            check.message = std::move(message);
            size_t ver_count = 0;
            try {
                check.version = static_cast<size_t>(std::stoull(ver_idx_str));
                ver_count = static_cast<size_t>(std::stoull(ver_count_str));
            } catch (...) {
                break;
            }
            if (ver_count > 1024) {
                break;
            }
            bool ok = true;
            for (size_t i = 0; i < ver_count; i++) {
                FileVersion fv;
                if (!detail::read_field(in, fv.id) || !detail::read_field(in, fv.name) || !detail::read_field(in, fv.full)) {
                    ok = false;
                    break;
                }
                check.versions.push_back(std::move(fv));
            }
            if (!ok) {
                break;
            }
            if (!check.versions.empty() && check.version >= check.versions.size()) {
                check.version = 0;
            }
            entries_[std::move(slot_key)] = {std::move(rom_path), std::move(stamp), std::move(check_version), std::move(check)};
        }
    }

    bool save(const std::filesystem::path& path) const {
        std::string out = "v2\n";
        for (const auto& [slot_key, entry] : entries_) {
            if (!entry.check.usable()) {
                continue;
            }
            detail::write_field(out, slot_key);
            detail::write_field(out, entry.rom_path);
            detail::write_field(out, entry.stamp);
            detail::write_field(out, entry.check_version);
            detail::write_field(out, entry.check.result == FileCheck::Result::Good ? "good" : "usable");
            detail::write_field(out, entry.check.message);
            detail::write_field(out, std::to_string(entry.check.version));
            detail::write_field(out, std::to_string(entry.check.versions.size()));
            for (const FileVersion& fv : entry.check.versions) {
                detail::write_field(out, fv.id);
                detail::write_field(out, fv.name);
                detail::write_field(out, fv.full);
            }
        }
        return detail::write_atomic(path, out);
    }

    bool find(const std::string& slot_key, const std::string& rom_path, const std::string& check_version, FileCheck& out) const {
        const auto it = entries_.find(slot_key);
        if (it == entries_.end() || it->second.rom_path != rom_path || it->second.check_version != check_version ||
            !it->second.check.usable()) {
            return false;
        }
        const std::string stamp = stamp_of(rom_path);
        if (stamp.empty() || stamp != it->second.stamp) {
            return false;
        }
        out = it->second.check;
        return true;
    }

    bool put(const std::string& slot_key, const std::string& rom_path, const std::string& check_version, const FileCheck& check) {
        if (!check.usable()) {
            return erase(slot_key);
        }
        const std::string stamp = stamp_of(rom_path);
        if (stamp.empty()) {
            return false;
        }
        auto it = entries_.find(slot_key);
        if (it != entries_.end() && it->second.rom_path == rom_path && it->second.stamp == stamp &&
            it->second.check_version == check_version && it->second.check.result == check.result &&
            it->second.check.message == check.message && it->second.check.version == check.version &&
            it->second.check.versions.size() == check.versions.size()) {
            return false;
        }
        entries_[slot_key] = {rom_path, stamp, check_version, check};
        return true;
    }

    bool erase(const std::string& slot_key) {
        return entries_.erase(slot_key) > 0;
    }

private:
    // A ROM folder's stamp walks every entry in it: taken once a session, not again for every game that points at
    // the same folder (the launcher only uses the cache on its main thread, so no lock is needed). Cleared by load.
    std::string stamp_of(const std::string& rom_path) const {
        if (const auto it = stamps_.find(rom_path); it != stamps_.end()) {
            return it->second;
        }
        std::string stamp = rom_stamp(std::filesystem::u8path(rom_path));
        if (!stamp.empty()) {
            stamps_[rom_path] = stamp;
        }
        return stamp;
    }

    struct Entry {
        std::string rom_path;
        std::string stamp;
        std::string check_version;
        FileCheck check;
    };
    std::map<std::string, Entry> entries_;
    mutable std::map<std::string, std::string> stamps_;
};

}  // namespace launcher
