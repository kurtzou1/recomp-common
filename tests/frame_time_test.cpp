// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of recomp-common: https://github.com/tmcleroy/recomp-common
// src/frame_time.h: the bars made, their colours and heights, the words. With a file's name: the panel's picture there (.ppm).
#include "../src/frame_time.h"

#include <cstdio>
#include <vector>

static int failed = 0;
#define CHECK(what) ((what) ? (void)0 : (void)(failed++, printf("frame_time_test: line %d: %s\n", __LINE__, #what)))

using recomp::FrameTimeGraph;

int main(int argc, char **argv) {
    constexpr double kFrame = 16.7;
    constexpr int kW = 100, kH = 50;
    std::vector<uint32_t> pixels(static_cast<size_t>(kW) * kH);
    const auto at = [&](int x, int up) { return pixels[static_cast<size_t>(kH - 1 - up) * kW + static_cast<size_t>(x)]; };
    const auto draw = [&](const FrameTimeGraph &g) { g.Draw(pixels.data(), kW, kH, 0, 0, kW, kH); };
    const auto red = [](uint32_t c) { return static_cast<int>(c & 0xFF); };
    const auto green = [](uint32_t c) { return static_cast<int>(c >> 8 & 0xFF); };

    // none yet: drawn all the same
    FrameTimeGraph g;
    draw(g);
    const uint32_t empty = at(kW - 1, 0);
    CHECK(g.WorstMs() == 0 && g.Made() == 0);

    // a bar for each kEvery frames, the worst of them
    for (int i = 0; i < FrameTimeGraph::kEvery; i++) {
        CHECK(g.Frame(i == 3 ? 8.35 : 5, kFrame) == (i == FrameTimeGraph::kEvery - 1));
    }
    CHECK(g.Made() == 1 && std::abs(g.WorstMs() - 8.35) < 0.01);
    draw(g);
    CHECK(green(at(kW - 1, 0)) > red(at(kW - 1, 0))); // (green at its foot)
    CHECK(at(kW - 1, 18) != empty && at(kW - 1, 24) == empty); // (half the frame's time: 20 of the 50 rows)
    CHECK(at(kW - 2, 0) == empty);

    // not frames to count: the bar being made is dropped
    for (int i = 0; i < FrameTimeGraph::kEvery - 1; i++) {
        g.Frame(5, kFrame);
    }
    CHECK(!g.Frame(0, kFrame) && !g.Frame(5000, kFrame) && !g.Frame(5, 0) && !g.Frame(5, kFrame) && g.Made() == 1);

    // too long: red at the line and over it, never out of the box
    g.Clear();
    for (int i = 0; i < FrameTimeGraph::kEvery; i++) {
        g.Frame(90, kFrame);
    }
    draw(g);
    CHECK(red(at(kW - 1, kH - 1)) > 200 && green(at(kW - 1, kH - 1)) < 60);
    // late although its work was in time: marked over the line only
    g.Clear();
    for (int i = 0; i < FrameTimeGraph::kEvery; i++) {
        g.Frame(5, kFrame, i == 2 ? 33.4 : 16.7);
    }
    draw(g);
    CHECK(red(at(kW - 1, kH - 1)) > 200 && at(kW - 1, 30) == empty);

    // the colours
    CHECK(FrameTimeGraph::Colour(0.1) == FrameTimeGraph::Colour(0.5) && FrameTimeGraph::Colour(1) == FrameTimeGraph::Colour(3));
    CHECK(red(FrameTimeGraph::Colour(0.75)) > 200 && green(FrameTimeGraph::Colour(0.75)) > 200);

    // the words, and what of them a narrow panel holds
    g.Clear();
    for (int i = 0; i < 40; i++) {
        g.Frame(i == 35 ? 7.1 : 5.2, kFrame);
    }
    CHECK(g.Words(24) == "5.2/16.7 MS  MAX 7.1");
    CHECK(g.Words(12) == "5.2/16.7 MS");
    CHECK(g.Words(8) == "5.2 MS");
    CHECK(g.Words(3).size() == 3 && g.Words(0).empty());

    // no more bars kept than kMostBars; a panel partly outside its picture
    for (int i = 0; i < FrameTimeGraph::kEvery * 300; i++) {
        g.Frame(5.2, kFrame);
    }
    CHECK(g.WorstMs() < 5.3);
    g.DrawPanel(pixels.data(), kW, kH, -20, 30, 156);
    g.DrawPanel(pixels.data(), kW, kH, 0, 0, 10);

    // the small one: in its own box and nowhere else
    pixels.assign(pixels.size(), 0xFF123456u);
    g.DrawSmall({pixels.data(), kW, kH}, 10, 5);
    bool inside = true;
    for (int y = 0; y < kH; y++) {
        for (int x = 0; x < kW; x++) {
            const bool in = x >= 10 && x < 10 + FrameTimeGraph::kSmallWidth && y >= 5 && y < 5 + FrameTimeGraph::kSmallHeight;
            inside = inside && (in != (pixels[static_cast<size_t>(y) * kW + static_cast<size_t>(x)] == 0xFF123456u));
        }
    }
    CHECK(inside);

    if (argc > 1) {
        // (a run that starts easy, gets heavy, goes over, and drops two frames of the graphics chip's)
        g.Clear();
        for (int i = 0; i < 1200; i++) {
            const double heavy = i < 400 ? 0 : i < 900 ? (i - 400) / 500.0 * 11 : 3;
            g.Frame(4.5 + heavy + (i * 7919 % 97) / 40.0 + (i % 331 == 0 ? 3 : 0), kFrame, i == 1000 || i == 1100 ? 34 : 16.7);
        }
        constexpr int kScale = 6, kPw = 160 + FrameTimeGraph::kSmallWidth + 4, kPh = FrameTimeGraph::kPanelHeight + 4;
        std::vector<uint32_t> panel(static_cast<size_t>(kPw) * kPh, 0xFF000000u);
        g.DrawPanel(panel.data(), kPw, kPh, 2, 2, 156);
        g.DrawSmall({panel.data(), kPw, kPh}, 162, 2);
        if (FILE *file = fopen(argv[1], "wb")) {
            fprintf(file, "P6 %d %d 255\n", kPw * kScale, kPh * kScale);
            for (int y = 0; y < kPh * kScale; y++) {
                for (int x = 0; x < kPw * kScale; x++) {
                    const uint32_t c = panel[static_cast<size_t>(y / kScale) * kPw + static_cast<size_t>(x / kScale)];
                    const unsigned char rgb[3] = {static_cast<unsigned char>(c), static_cast<unsigned char>(c >> 8), static_cast<unsigned char>(c >> 16)};
                    fwrite(rgb, 1, 3, file);
                }
            }
            fclose(file);
        }
    }
    printf(failed ? "frame_time_test: %d failed\n" : "frame_time_test: all as it should be\n", failed);
    return failed != 0;
}
