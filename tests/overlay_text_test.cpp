// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of recomp-common: https://github.com/tmcleroy/recomp-common
//
// The text over the game (overlay_text.h): each letter in its cell, no two of a size alike, and lines broken to fit.
#include "frame_time.h"
#include "overlay_text.h"

#include <cstdio>
#include <map>

using namespace recomp::overlay;

static int failed = 0;
#define CHECK(x) do { if (!(x)) { std::printf("overlay_text_test: line %d: %s\n", __LINE__, #x); failed++; } } while (0)

int main() {
    for (int n = 0; n < kSizes; n++) {
        const Size size = static_cast<Size>(n);
        constexpr int kWide = 40, kHigh = 40, kTop = 10;
        std::map<std::vector<uint32_t>, char> seen;
        for (char letter : std::string("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789abcdefghijklmnopqrstuvwxyz")) {
            std::vector<uint32_t> px(kWide * kHigh, 0xFF808080u);
            Draw({px.data(), kWide, kHigh}, 4, kTop, size, {255, 255, 255, 255}, std::string(1, letter));
            bool inside = true;
            for (int i = 0; i < kWide * kHigh; i++) {
                const int x = i % kWide, y = i / kWide;
                inside = inside && (px[static_cast<size_t>(i)] == 0xFF808080u ||
                                    (y >= kTop && y < kTop + LineHeight(size) + 1 && x >= 3 && x < 4 + CharWidth(size)));
            }
            CHECK(inside);
            // (three pixels a dot: the same picture, three times the size)
            std::vector<uint32_t> large(kWide * kHigh * 9, 0xFF808080u);
            Draw({large.data(), kWide * 3, kHigh * 3}, 12, kTop * 3, size, {255, 255, 255, 255}, std::string(1, letter), 3);
            bool same = true;
            for (int i = 0; i < kWide * kHigh * 9; i++) {
                same = same && large[static_cast<size_t>(i)] == px[static_cast<size_t>(i / (kWide * 3) / 3 * kWide + i % (kWide * 3) / 3)];
            }
            CHECK(same);
            CHECK(seen.insert({px, letter}).second);
        }
        CHECK(Width("AB", size) == 2 * CharWidth(size) - 1);
        const std::string text = "MATCH CODE K7QX2B   ON THIS NETWORK 203.0.113.200:7845";
        for (int room : {90, 214, 374}) {
            std::string joined, bare = text;
            for (const std::string &line : Lines(text, size, room)) {
                CHECK(!line.empty() && Width(line, size) <= room);
                joined += line;
            }
            std::string packed;
            for (char c : joined) if (c != ' ') packed += c;
            std::string all;
            for (char c : bare) if (c != ' ') all += c;
            CHECK(packed == all);
        }
    }
    CHECK(Fitting("MATCH CODE 9F6-MMC", Size::ExtraLarge, 374) == Size::ExtraLarge);
    CHECK(Fitting("MATCH CODE 9F6-MMC", Size::ExtraLarge, 214) == Size::Large);
    CHECK(Lines("", Size::Small, 100).size() == 1);

    // (the small graph draws in its box alone)
    using Graph = recomp::FrameTimeGraph;
    Graph graph;
    for (int i = 0; i < 600; i++) {
        graph.Frame(i % 50 ? 4.0 : 30.0, 16.8, 16.8);
    }
    constexpr int kW = Graph::kSmallWidth + 8, kH = Graph::kSmallHeight + 8;
    std::vector<uint32_t> px(static_cast<size_t>(kW) * kH, 0xFF808080u);
    graph.DrawSmall({px.data(), kW, kH}, 4, 4);
    bool inside = true;
    for (int y = 0; y < kH; y++) {
        for (int x = 0; x < kW; x++) {
            const bool box = x >= 4 && x < kW - 4 && y >= 4 && y < kH - 4;
            inside = inside && (box || px[static_cast<size_t>(y) * kW + static_cast<size_t>(x)] == 0xFF808080u);
        }
    }
    CHECK(inside);
    if (!failed) std::printf("overlay_text_test: ok\n");
    return failed != 0;
}
