// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of recomp-common: https://github.com/tmcleroy/recomp-common
// The menu's colours: the cog is there once offered; its rows change the colours with the buttons and the mouse; they are
// kept when a change is done with, in the launcher's folder; no choice of colours leaves a menu that can't be read; and
// Standard is each look's own colours.
#include "menu.h"
#include "menu_layout.h"
#include "menu_look.h"
#include "menu_theme_file.h"

#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <initializer_list>
#include <string>
#include <vector>

using namespace recomp;

#define CHECK(what)                                                                     \
    do {                                                                                \
        if (!(what)) {                                                                  \
            fprintf(stderr, "%s:%d: not so: %s\n", __FILE__, __LINE__, #what);          \
            exit(1);                                                                    \
        }                                                                               \
    } while (0)

namespace {
    int g_value = 0;

    MenuConfig Config() {
        MenuConfig c;
        c.features = {{layout::kGame, "Free play", "Start works without a coin."}, {layout::kDisplay, "Wide", "A wider picture."}};
        layout::Tabbed(c, {});
        c.value = [](size_t feature) { return feature ? 0 : g_value; };
        c.setValue = [](size_t feature, int value) { (feature ? value : g_value) = value; };
        return c;
    }

    void Press(Menu &menu, std::initializer_list<unsigned> presses) {
        for (unsigned press : presses) {
            menu.Buttons(press);
        }
    }

    // From the first tab's top row: the command row's right end is Resume, the cog beside it
    void ToCog(Menu &menu) {
        Press(menu, {kMenuUp, kMenuUp});
        for (int i = 0; i < 10; i++) {
            Press(menu, {kMenuRight});
        }
        Press(menu, {kMenuLeft});
    }
} // namespace

int main() {
    using theme::Same;
    unsetenv("RECOMP_LAUNCHER_INI");
    const std::filesystem::path folder = std::filesystem::path("build") / "menu_theme_files";
    std::filesystem::remove_all(folder);
    const std::string settings = (folder / "game" / "settings.ini").string();
    const std::filesystem::path file = folder / "game" / "menu_theme.ini", themes = folder / "game" / "menu_themes";
    std::vector<uint32_t> picture(1152 * 672);
    {
        // Not offered: no cog (beside Resume is Quit game, which asks for a second press)
        Menu menu;
        menu.Configure(Config());
        menu.Open();
        ToCog(menu);
        Press(menu, {kMenuConfirm});
        CHECK(menu.Buttons(kMenuConfirm).kind == Menu::Chosen::Quit);
    }
    KeepTheme(settings, [](const std::string &) { return true; });
    CHECK(theme::Offered() && theme::IsStandard());
    CHECK(!std::filesystem::exists(folder)); // (nothing written for looking)
    {
        // The rows: Theme, Export, Open folder, Accent, Background, Text, Match, the rest, Reset
        Menu menu;
        menu.Configure(Config());
        menu.Open();
        ToCog(menu);
        Press(menu, {kMenuConfirm, kMenuRight});
        CHECK(theme::Current().id == "ember");
        CHECK(!std::filesystem::exists(file)); // (not while it is being changed)
        Press(menu, {kMenuDown});
        CHECK(theme::Load(file).id == "ember");
        const theme::Colours ember = theme::Now();

        // Export: a file, in the list of themes from then on; again: another file
        Press(menu, {kMenuConfirm, kMenuConfirm});
        CHECK(std::filesystem::exists(themes / "Ember.json") && std::filesystem::exists(themes / "Ember 2.json"));
        CHECK(theme::Themes().size() == theme::BuiltIn().size() + 2);
        CHECK(Same(theme::Themes().back().colours, ember));

        // The wheel, on the background: opened, it changes nothing; the stick moves the spot
        Press(menu, {kMenuDown, kMenuDown, kMenuDown, kMenuConfirm});
        CHECK(menu.ColourOpen() && theme::Current().id == "ember");
        menu.Draw(picture.data(), 1152, 672);
        Press(menu, {kMenuRight, kMenuUp});
        CHECK(theme::Current().id == theme::kCustom);
        for (size_t r = 0; r < theme::kRoles; r++) { // (that one alone)
            CHECK(Same(theme::Now()[r], ember[r]) == (r != theme::kBackground));
        }
        Press(menu, {kMenuDefault}); // (as it was)
        CHECK(Same(theme::Now(), ember));

        // Typed: red, green and blue, three digits or a comma going on to the next; more than 255 is 255
        const auto type = [&menu](const char *keys) {
            for (; *keys; keys++) {
                CHECK(menu.TypeKey(*keys));
            }
        };
        const auto is = [](int r, int g, int b) {
            const theme::Color c = theme::Now()[theme::kBackground];
            return c.r == r && c.g == g && c.b == b;
        };
        type("012,034,5,");
        type(",,56"); // (Hex, then red again, green: 56)
        CHECK(is(12, 56, 5));
        type("#,012034056");
        CHECK(is(12, 34, 56));
        Press(menu, {kMenuTabPrev, kMenuTabPrev});
        type("999");
        CHECK(is(255, 34, 56));
        // (Backspace: the last digit away, and not Back too; with nothing typed it is Back's)
        type("7");
        CHECK(is(255, 7, 56) && menu.TypeKey('\b'));
        Press(menu, {kMenuBack});
        CHECK(menu.ColourOpen());
        CHECK(!menu.TypeKey('\b'));
        // Hex: whole numbers only; e is a digit there, not the next tab
        type("#8e44aD");
        Press(menu, {kMenuTabNext});
        CHECK(is(0x8E, 0x44, 0xAD) && menu.ColourOpen());
        CHECK(!menu.TypeKey('g') && !menu.TypeKey('z'));
        // Pasted
        CHECK(menu.TypeColour(" #0A0B0C\n") && is(10, 11, 12));
        CHECK(menu.TypeColour("rgb(200, 100, 50)") && is(200, 100, 50));
        CHECK(!menu.TypeColour("1, 2") && !menu.TypeColour("1 2 3 4") && !menu.TypeColour("256 0 0") && !menu.TypeColour("") && is(200, 100, 50));
        // Black and back: the hue is where it was
        const float hue = theme::ToHsv(theme::Now()[theme::kBackground]).h;
        Press(menu, {kMenuTabNext, kMenuTabPrev});
        while (menu.ColourOpen() && !is(0, 0, 0)) {
            type("#000000");
        }
        Press(menu, {kMenuUp, kMenuUp, kMenuUp, kMenuUp}); // (Hex, up to Brightness)
        for (int i = 0; i < 60; i++) {
            Press(menu, {kMenuRight});
        }
        CHECK(std::abs(theme::ToHsv(theme::Now()[theme::kBackground]).h - hue) < 2);
        const theme::Color mine = theme::Now()[theme::kBackground];
        Press(menu, {kMenuBack});
        CHECK(!menu.ColourOpen() && menu.IsOpen() && !menu.TypeKey('1'));
        CHECK(theme::Load(file) == theme::Current());

        // Match the rest: from the three
        Press(menu, {kMenuDown, kMenuDown, kMenuConfirm});
        CHECK(Same(theme::Now(), theme::Derive(ember[theme::kAccent], mine, ember[theme::kText])));

        // Another theme and back to Custom: the player's own colours still there; closing with the wheel open keeps them
        const theme::Colours own = theme::Now();
        Press(menu, {kMenuUp, kMenuUp, kMenuUp, kMenuUp, kMenuUp, kMenuUp, kMenuDefault});
        CHECK(theme::IsStandard());
        Press(menu, {kMenuLeft});
        CHECK(theme::Current().id == theme::kCustom && Same(theme::Now(), own));
        Press(menu, {kMenuDown, kMenuDown, kMenuDown, kMenuConfirm, kMenuUp, kMenuUp});
        menu.Close();
        CHECK(!menu.ColourOpen() && theme::Load(file) == theme::Current() && !Same(theme::Now(), own));

        // Reset colours, the last row; Back: to the cog, then closes; a tab: that tab's rows
        menu.Open();
        ToCog(menu);
        Press(menu, {kMenuConfirm});
        for (int i = 0; i < 4 + theme::kRoles; i++) {
            Press(menu, {kMenuDown});
        }
        Press(menu, {kMenuConfirm});
        CHECK(theme::Current() == theme::Choice{} && theme::Load(file) == theme::Choice{});
        Press(menu, {kMenuBack});
        CHECK(menu.IsOpen());
        Press(menu, {kMenuConfirm, kMenuTabNext});
        CHECK(menu.Tab() == 1);
        Press(menu, {kMenuRight, kMenuBack});
        CHECK(theme::IsStandard() && !menu.IsOpen());
    }
    {
        // The mouse: the wheel dragged, past its rim too; away from the box closes it
        Menu menu;
        menu.Configure(Config());
        menu.Open();
        ToCog(menu);
        Press(menu, {kMenuConfirm, kMenuDown, kMenuDown, kMenuDown, kMenuConfirm});
        menu.Draw(picture.data(), 1152, 672);
        menu.Mouse(MenuMouse::Click, 460, 336); // (on the wheel, in the box's left half)
        CHECK(menu.ColourOpen() && theme::Current().id == theme::kCustom);
        const theme::Color first = theme::Now()[theme::kAccent];
        menu.Mouse(MenuMouse::Drag, 460, 20);
        CHECK(menu.ColourOpen() && !Same(theme::Now()[theme::kAccent], first));
        const theme::Color second = theme::Now()[theme::kAccent];
        menu.Mouse(MenuMouse::Move, 460, 336);
        menu.Mouse(MenuMouse::Drag, 460, 336); // (the button was let go: not on the wheel's any more)
        CHECK(Same(theme::Now()[theme::kAccent], second));
        menu.Mouse(MenuMouse::Click, 5, 5);
        CHECK(!menu.ColourOpen() && menu.IsOpen());
        theme::Set({});
        theme::Keep();
        // In both looks at any size, the wheel open and closed (the sanitizers see a pixel outside)
        for (const bool crt : {false, true}) {
            for (const auto &size : std::vector<std::pair<int, int>>{{384, 224}, {320, 240}, {224, 384}, {2560, 1440}, {96, 64}, {1, 1}}) {
                std::vector<uint32_t> small(static_cast<size_t>(size.first) * size.second);
                menu.SetCompact(crt);
                menu.Draw(small.data(), size.first, size.second);
                Press(menu, {kMenuConfirm});
                CHECK(menu.ColourOpen());
                menu.Draw(small.data(), size.first, size.second);
                Press(menu, {kMenuBack});
            }
        }
    }
    {
        // JSON: there and back; three colours are enough; what is not a theme is not one
        theme::Colours made = theme::BuiltIn()[3].colours, read;
        std::string name;
        CHECK(theme::FromJson(theme::ToJson("A \"name\" \\ é", made), name, read) && name == "A \"name\" \\ é" && Same(made, read));
        const std::string head = "{\"format\": \"recomp-menu-theme\", \"colors\": {\"accent\": \"#ff0000\", \"background\": \"#000000\"";
        CHECK(theme::FromJson(head + ", \"text\": \"#ffffff\", \"one of a newer build\": 3}}", name, read) && name.empty());
        CHECK(Same(read, theme::Derive({255, 0, 0, 255}, {0, 0, 0, 255}, {255, 255, 255, 255})));
        CHECK(!theme::FromJson(head + "}}", name, read) && !theme::FromJson(head + ", \"text\": \"white\"}}", name, read));
        CHECK(!theme::FromJson(head + ", \"text\": \"#ffffff\", \"line\": \"#12\"}}", name, read));
        CHECK(!theme::FromJson("", name, read) && !theme::FromJson("[]", name, read) && !theme::FromJson("{\"colors\": {}}", name, read));
        // A file dropped on the menu: into the folder, chosen, and not twice; its name can lead nowhere else
        const std::filesystem::path from = folder / "from another.json";
        std::ofstream(from) << theme::ToJson("../../Mine", made);
        Menu menu;
        menu.Configure(Config());
        CHECK(!menu.TakeTheme(from.string())); // (closed)
        menu.Open();
        const size_t before = theme::Themes().size();
        CHECK(menu.TakeTheme(from.string()) && Same(theme::Now(), made) && theme::Themes().size() == before + 1);
        CHECK(menu.TakeTheme(from.string()) && theme::Themes().size() == before + 1);
        CHECK(theme::Current().id == "file:------Mine.json" && std::filesystem::exists(themes / "------Mine.json"));
        std::ofstream(from) << "{}";
        CHECK(!menu.TakeTheme(from.string()) && !menu.TakeTheme((folder / "none.json").string()));
        // (the file taken away: Standard)
        std::filesystem::remove(themes / "------Mine.json");
        theme::Scan();
        CHECK(theme::IsStandard());
        theme::Set({});
        theme::Keep();
    }
    {
        // The themes read well, in both looks; and colours that can't be told apart leave the rows' words to be read
        const auto looks = [] { return std::vector<menu_look::Look>{menu_look::WindowLook(1152, 672), menu_look::CrtLook(384, 224)}; };
        for (const theme::Theme &one : theme::BuiltIn()) {
            theme::Set({one.id, {}});
            for (const menu_look::Look &look : looks()) {
                CHECK(theme::Contrast(look.textColor, look.panel) >= 4.5f && theme::Contrast(look.textColor, look.strip) >= 4.5f);
                CHECK(theme::Contrast(look.said, look.pane) >= 4 && theme::Contrast(look.dim, look.panel) >= 3);
                CHECK(theme::Contrast(look.accent, look.panel) >= 3 && theme::Contrast(look.onAccent, look.accent) >= 4);
                CHECK(theme::Contrast(look.danger, look.panel) >= 4 && theme::Contrast(look.value, look.panel) >= 4);
            }
        }
        for (int v = 0; v < 216; v++) {
            const theme::Color one{static_cast<uint8_t>(v / 36 * 51), static_cast<uint8_t>(v / 6 % 6 * 51), static_cast<uint8_t>(v % 6 * 51), 255};
            theme::Choice choice{theme::kCustom, {}};
            choice.custom.fill(one);
            theme::Set(choice);
            for (const menu_look::Look &look : looks()) {
                CHECK(theme::Contrast(look.textColor, look.panel) >= 1.95f && theme::Contrast(look.onAccent, look.accent) >= 1.95f);
            }
        }
        // Standard: each look's own, and the same as its colours in the list
        theme::Set({});
        CHECK(Same(menu_look::CrtLook(384, 224).panel, {16, 24, 74, 255}));
        CHECK(Same(menu_look::ColoursOf(menu_look::WindowLook(1152, 672)), theme::Now()));
        for (int c = 0; c < 4096; c++) {
            const theme::Color one{static_cast<uint8_t>((c >> 8) * 17), static_cast<uint8_t>((c >> 4 & 15) * 17), static_cast<uint8_t>((c & 15) * 17), 255};
            CHECK(Same(theme::FromHsv(theme::ToHsv(one)), one));
        }
    }
    {
        // Started by a launcher: its folder's, the same for each of its games
        setenv("RECOMP_LAUNCHER_INI", (folder / "launcher" / "launcher.ini").string().c_str(), 1);
        KeepTheme(settings);
        theme::Set({"violet", {}});
        theme::Keep();
        CHECK(std::filesystem::exists(folder / "launcher" / "menu_theme.ini"));
        KeepTheme((folder / "another" / "settings.ini").string());
        CHECK(theme::Current().id == "violet");
        // No settings file: nothing read, nothing written
        KeepTheme("");
        CHECK(theme::Offered() && theme::IsStandard() && !theme::TheFiles().write);
        theme::Set({"rose", {}});
        theme::Keep();
        CHECK(theme::Load(folder / "launcher" / "menu_theme.ini").id == "violet");
        unsetenv("RECOMP_LAUNCHER_INI");
    }
    std::filesystem::remove_all(folder);
    puts("menu_theme_test: all as it should be");
    return 0;
}
