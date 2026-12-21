// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of recomp-common: https://github.com/tmcleroy/recomp-common
// The menu's rules, without a picture to compare: what rows there are, what the buttons do, and that
// drawing stays inside the picture at any size.
#include "menu.h"
#include "text.h"

#include <cstdio>
#include <cstdlib>
#include <map>
#include <vector>

using namespace recomp;

#define CHECK(what)                                                    \
    do {                                                               \
        if (!(what)) {                                                 \
            fprintf(stderr, "%s:%d: not so: %s\n", __FILE__, __LINE__, #what); \
            exit(1);                                                   \
        }                                                              \
    } while (0)

namespace {
    std::map<size_t, int> g_values;

    MenuConfig Config() {
        MenuConfig c;
        c.groups = {
            {{MenuRow::Save}, {MenuRow::Load}, {MenuRow::Slot}},
            {{MenuRow::Pages}, {MenuRow::Speed}, {MenuRow::Action, 7, "Insert coin", "Puts a coin in."}},
            {{MenuRow::Action, 9, "Reset", "Starts again."}, {MenuRow::Quit}, {MenuRow::Resume}},
        };
        c.features = {
            {"Cheats", "Endless time", "The clock stands still."},
            {"Cheats", "Health", "Whose health is kept full.", {"Off", "Player 1", "Both"}},
            {"Picture", "Wide", "A wider picture."},
        };
        c.commands = {
            {"", "Start over", "Back to where the round began."},
            {"Training", "Begin", "Starts a session."},
        };
        c.value = [](size_t feature) { return g_values[feature]; };
        c.setValue = [](size_t feature, int value) { g_values[feature] = value; };
        c.speeds = {"Full", "1/2", "1/4"};
        c.speedDescription = "Left/Right: slow motion.";
        return c;
    }

    Menu::Chosen Press(Menu &menu, std::initializer_list<unsigned> presses) {
        Menu::Chosen chosen;
        for (unsigned press : presses) {
            chosen = menu.Buttons(press);
        }
        return chosen;
    }
} // namespace

int main() {
    // First page: Save, Load, Slot | Start over, Cheats, Picture, Training, Speed, Insert coin | Reset, Quit, Resume
    Menu menu;
    menu.Configure(Config());
    CHECK(Press(menu, {kMenuConfirm}).kind == Menu::Chosen::None); // (closed: nothing)
    menu.Open();
    CHECK(menu.IsOpen());
    CHECK(Press(menu, {kMenuConfirm}).kind == Menu::Chosen::Save);
    CHECK(Press(menu, {kMenuDown, kMenuConfirm}).kind == Menu::Chosen::Load);

    // The slot: 1-9, around, by Left/Right and Confirm
    Press(menu, {kMenuDown, kMenuLeft});
    CHECK(menu.Slot() == 9);
    Press(menu, {kMenuRight, kMenuConfirm});
    CHECK(menu.Slot() == 2);
    // ... and as many slots as the config gives
    {
        MenuConfig more = Config();
        more.slots = 99;
        Menu many;
        many.Configure(more);
        many.SetSlot(0);
        CHECK(many.Slot() == 99);
        many.SetSlot(100);
        CHECK(many.Slot() == 1);
        many.SetSlot(42);
        CHECK(many.Slot() == 42);
    }

    // A command of no category is on the first page
    Menu::Chosen chosen = Press(menu, {kMenuDown, kMenuConfirm});
    CHECK(chosen.kind == Menu::Chosen::Command && chosen.id == 0);

    // The Cheats page: an on/off feature changes by Confirm only, a choice by Left/Right (to its ends) and
    // Confirm (around)
    Press(menu, {kMenuDown, kMenuConfirm});
    Press(menu, {kMenuRight});
    CHECK(g_values[0] == 0);
    Press(menu, {kMenuConfirm});
    CHECK(g_values[0] == 1);
    Press(menu, {kMenuDown, kMenuRight, kMenuRight, kMenuRight});
    CHECK(g_values[1] == 2);
    Press(menu, {kMenuConfirm});
    CHECK(g_values[1] == 0);
    Press(menu, {kMenuLeft});
    CHECK(g_values[1] == 0);
    {
        // Choices the menu does not offer are passed over (MenuConfig::offered): Health's "Player 1"
        MenuConfig only = Config();
        only.offered = [](size_t feature, int choice) { return !(feature == 1 && choice == 1); };
        Menu narrowed;
        narrowed.Configure(std::move(only));
        narrowed.Open();
        g_values[1] = 0;
        Press(narrowed, {kMenuDown, kMenuDown, kMenuDown, kMenuDown, kMenuConfirm, kMenuDown, kMenuRight});
        CHECK(g_values[1] == 2);
        Press(narrowed, {kMenuLeft});
        CHECK(g_values[1] == 0);
        Press(narrowed, {kMenuConfirm});
        CHECK(g_values[1] == 2);
        Press(narrowed, {kMenuConfirm});
        CHECK(g_values[1] == 0);
        // (one chosen elsewhere stays reachable from where it is)
        g_values[1] = 1;
        Press(narrowed, {kMenuRight});
        CHECK(g_values[1] == 2);
        g_values[1] = 0;
    }
    // Back (the row after the two features), and the first page is where it was left
    Press(menu, {kMenuDown, kMenuConfirm});
    // ... on the Cheats row: two down is Training, whose page has the command
    Press(menu, {kMenuDown, kMenuDown, kMenuConfirm});
    chosen = Press(menu, {kMenuConfirm});
    CHECK(chosen.kind == Menu::Chosen::Command && chosen.id == 1);
    Press(menu, {kMenuDown, kMenuLeft}); // (Left on a row with no values: the first page)

    // Speed: Left/Right to the ends, Confirm around
    Press(menu, {kMenuDown, kMenuRight, kMenuRight, kMenuRight});
    CHECK(menu.Speed() == 2);
    Press(menu, {kMenuConfirm});
    CHECK(menu.Speed() == 0);
    Press(menu, {kMenuLeft});
    CHECK(menu.Speed() == 0);
    {
        // Full speed in the middle (slower ones before it, faster after): where the menu starts
        MenuConfig faster = Config();
        faster.speeds = {"1/2", "Full", "2x"};
        faster.normalSpeed = 1;
        Menu both;
        both.Configure(faster);
        CHECK(both.Speed() == 1);
        both.SetSpeed(2);
        both.Configure(faster);
        CHECK(both.Speed() == 2); // (chosen, kept)
    }
    {
        // A choice whose list is built at run time (the files found, say: own_shaders.h): configured again with more
        // while open, the row stays where it was and Right goes on into the new ones; with fewer, a value past the end
        // is drawn as the last and Left goes back into the list
        MenuConfig files = Config();
        files.features[1].choices = {"The first one found", "a"};
        Menu built;
        built.Configure(files);
        built.Open();
        g_values[1] = 0;
        Press(built, {kMenuDown, kMenuDown, kMenuDown, kMenuDown, kMenuConfirm, kMenuDown, kMenuRight, kMenuRight});
        CHECK(g_values[1] == 1);
        files.features[1].choices = {"The first one found", "a", "b", "c"};
        built.Configure(files);
        Press(built, {kMenuRight, kMenuRight});
        CHECK(g_values[1] == 3);
        files.features[1].choices = {"The first one found", "a"};
        built.Configure(files);
        std::vector<uint32_t> picture(320 * 240);
        built.Draw(picture.data(), 320, 240);
        Press(built, {kMenuLeft});
        CHECK(g_values[1] == 0);
        g_values[1] = 0;
    }

    // The host's rows hand back their ids
    chosen = Press(menu, {kMenuDown, kMenuConfirm});
    CHECK(chosen.kind == Menu::Chosen::Action && chosen.id == 7);
    chosen = Press(menu, {kMenuDown, kMenuConfirm});
    CHECK(chosen.kind == Menu::Chosen::Action && chosen.id == 9);
    CHECK(Press(menu, {kMenuDown, kMenuConfirm}).kind == Menu::Chosen::Quit);
    CHECK(menu.IsOpen());
    Press(menu, {kMenuDown, kMenuConfirm}); // Resume
    CHECK(!menu.IsOpen());

    // Opened again on the row it was closed on; Down from the last row is the first; Back closes
    menu.Open();
    CHECK(Press(menu, {kMenuDown, kMenuConfirm}).kind == Menu::Chosen::Save);
    Press(menu, {kMenuBack});
    CHECK(!menu.IsOpen());

    // Back in a page leaves the page (the menu stays open); a Mute row switches the sound, and is not
    // there without the two functions
    {
        MenuConfig c = Config();
        bool muted = false;
        c.groups.insert(c.groups.begin(), {{MenuRow::Mute}});
        Menu plain;
        plain.Configure(c);
        plain.Open();
        CHECK(Press(plain, {kMenuConfirm}).kind == Menu::Chosen::Save); // (no Mute row: the first is Save)
        c.muted = [&] { return muted; };
        c.setMuted = [&](bool to) { muted = to; };
        Menu sound;
        sound.Configure(c);
        sound.Open();
        CHECK(Press(sound, {kMenuConfirm}).kind == Menu::Chosen::None);
        CHECK(muted);
        Press(sound, {kMenuLeft});
        CHECK(!muted);
        std::vector<uint32_t> picture(640 * 480);
        sound.Draw(picture.data(), 640, 480);
        // (or on a page of its own, with Speed: the page is there for them alone, and they work there)
        MenuConfig paged = c;
        paged.groups = {{{MenuRow::Page, 0, "Settings"}, {MenuRow::Resume}}};
        paged.pages.push_back({"Settings", "", "", false, {MenuRow::Speed, MenuRow::Mute}});
        Menu inPage;
        inPage.Configure(paged);
        inPage.Open();
        const int speed = inPage.Speed();
        Press(inPage, {kMenuConfirm, kMenuRight}); // (into the page; its first row, Speed, a step faster)
        CHECK(inPage.Speed() == speed + 1);
        Press(inPage, {kMenuDown, kMenuConfirm});   // (Mute: on)
        CHECK(muted);
    }

    // With no speeds there is no Speed row; with nothing at all, nothing happens
    MenuConfig bare = Config();
    bare.speeds.clear();
    bare.groups = {{{MenuRow::Speed}, {MenuRow::Resume}}};
    Menu small;
    small.Configure(bare);
    small.Open();
    Press(small, {kMenuConfirm});
    CHECK(!small.IsOpen());
    Menu empty;
    empty.Open();
    CHECK(Press(empty, {kMenuConfirm}).kind == Menu::Chosen::None);

    // Drawing stays in the picture: pictures of many sizes with a guard either side (and the address
    // sanitizer the test is built with)
    for (int height : {1, 100, 224, 240, 448, 672, 720, 1080}) {
        for (int width : {1, 256, 320, 896, 1920}) {
            const size_t count = static_cast<size_t>(width) * height;
            std::vector<uint32_t> pixels(count + 2 * 64, 0x12345678);
            for (int page = 0; page < 4; page++) {
                Menu drawn;
                drawn.Configure(Config());
                drawn.SetCompact(page >= 2); // (and compact, for a screen of few lines)
                drawn.Open();
                if (page & 1) {
                    Press(drawn, {kMenuDown, kMenuDown, kMenuDown, kMenuDown, kMenuConfirm});
                }
                drawn.Note(page & 1 ? "" : "Nothing is kept in slot 1.");
                drawn.Draw(pixels.data() + 64, width, height);
            }
            for (size_t i = 0; i < 64; i++) {
                CHECK(pixels[i] == 0x12345678 && pixels[64 + count + i] == 0x12345678);
            }
            CHECK(pixels[64] != 0x12345678);
        }
    }
    // Pages under a page, and a page given a row of its own: Modes at the top, with Begin (a command of
    // its own), then the pages Show and Viewer under it; Left and Back go to where each was reached from
    {
        MenuConfig c = Config();
        c.groups.insert(c.groups.begin(), {{MenuRow::Page, 0, "Modes"}});
        c.commands.push_back({"Modes", "Begin", "Starts."});
        c.commands.push_back({"Show", "Start", "Starts the show."});
        c.features.push_back({"Show", "Parts", "What is shown.", {"All", "Some"}});
        c.features.push_back({"Viewer", "Place", "Where.", {"Here", "There"}});
        c.pages = {{"Modes", "", "Other ways to run the game.", false}, {"Show", "Modes", "", false}, {"Viewer", "Modes", "", false}};
        g_values.clear();
        Menu nested;
        nested.Configure(c);
        nested.Open();
        // (the first row is the Modes page; on it: Begin, Show, Viewer, Back)
        CHECK(Press(nested, {kMenuConfirm}).kind == Menu::Chosen::None);
        Menu::Chosen begin = Press(nested, {kMenuConfirm});
        CHECK(begin.kind == Menu::Chosen::Command && begin.id == 2);
        // Show: Start, Parts, Back
        Press(nested, {kMenuDown, kMenuConfirm});
        Menu::Chosen start = Press(nested, {kMenuConfirm});
        CHECK(start.kind == Menu::Chosen::Command && start.id == 3);
        Press(nested, {kMenuDown, kMenuRight});
        CHECK(g_values[3] == 1);
        // Back from Show is on Modes's Show row; Down and Confirm is then Viewer, whose first row is Place
        Press(nested, {kMenuDown, kMenuConfirm});
        Press(nested, {kMenuDown, kMenuConfirm, kMenuRight});
        CHECK(g_values[4] == 1);
        // Left twice, from rows that Left does not change: Modes, then the first page on its first row
        // again. The pages under Modes are not rows of the first page: Save is its second row
        Press(nested, {kMenuDown, kMenuLeft, kMenuLeft});
        // Right on a page's row goes into it as Confirm does, and Left comes back to that row: Modes, Show
        // (from the Begin row), back on Modes's Show row (Up from which is Begin), and the first page again
        Press(nested, {kMenuRight});
        Press(nested, {kMenuDown, kMenuRight});
        CHECK(Press(nested, {kMenuConfirm}).id == 3);
        Press(nested, {kMenuLeft});
        Menu::Chosen again = Press(nested, {kMenuUp, kMenuConfirm});
        CHECK(again.kind == Menu::Chosen::Command && again.id == 2);
        Press(nested, {kMenuLeft});
        CHECK(Press(nested, {kMenuDown, kMenuConfirm}).kind == Menu::Chosen::Save);
        // ... and Modes is not listed again among the pages: after Slot and Start over comes Cheats
        Press(nested, {kMenuDown, kMenuDown, kMenuDown, kMenuDown, kMenuConfirm});
        Press(nested, {kMenuConfirm});
        CHECK(g_values[0] == 1);
        g_values.clear();
    }

    {
        // The arrows held repeat: the first frame a press, then nothing until kRepeatAfter, then every kRepeatEvery
        // (faster after kFasterAfter); Confirm held does not repeat, and anything else gone down starts over
        MenuRepeat repeat;
        CHECK(repeat.Step(kMenuDown) == kMenuDown);
        int presses = 0;
        for (int frame = 1; frame < MenuRepeat::kRepeatAfter; frame++) {
            presses += repeat.Step(kMenuDown) != 0;
        }
        CHECK(presses == 0);
        CHECK(repeat.Step(kMenuDown) == kMenuDown);
        presses = 0;
        for (int frame = MenuRepeat::kRepeatAfter + 1; frame <= MenuRepeat::kFasterAfter; frame++) {
            presses += repeat.Step(kMenuDown) != 0;
        }
        CHECK(presses == (MenuRepeat::kFasterAfter - MenuRepeat::kRepeatAfter) / MenuRepeat::kRepeatEvery + 1); // (and the faster one at kFasterAfter)
        CHECK(repeat.Step(kMenuDown) == 0 && repeat.Step(kMenuDown) == kMenuDown); // (every kFasterEvery now)
        CHECK(repeat.Step(0) == 0);
        CHECK(repeat.Step(kMenuConfirm) == kMenuConfirm);
        for (int frame = 0; frame < 100; frame++) {
            CHECK(repeat.Step(kMenuConfirm) == 0);
        }
        CHECK(repeat.Step(kMenuConfirm | kMenuUp) == kMenuUp); // (Up gone down: pressed, Confirm still held)
    }

    {
        // A favourites feature: a row under it; Confirm marks the stage shown, or not; the favourites row goes
        // through the marked alone, around; without the host's favourites it is any other feature
        std::map<int, bool> marked;
        MenuConfig c;
        c.groups = {{{MenuRow::Pages}, {MenuRow::Resume}}};
        c.features = {{"Training", "Stage", "Where to fight.", {"Random", "Ryu's", "Ken's", "Akuma's", "Guy's"}, true}};
        c.value = [](size_t feature) { return g_values[feature]; };
        c.setValue = [](size_t feature, int value) { g_values[feature] = value; };
        c.favourite = [&](size_t, int choice) { return marked[choice]; };
        c.setFavourite = [&](size_t, int choice, bool on) { marked[choice] = on; };
        Menu menu;
        menu.Configure(c);
        menu.Open();
        Press(menu, {kMenuConfirm}); // (into Training: Stage, Stage: favourites, Back)
        Press(menu, {kMenuConfirm, kMenuConfirm}); // (the first, marked and not again)
        CHECK(!marked[0]);
        Press(menu, {kMenuRight, kMenuRight, kMenuConfirm}); // (Ken's)
        CHECK(marked[2]);
        Press(menu, {kMenuRight, kMenuRight, kMenuConfirm}); // (Guy's)
        CHECK(marked[4] && g_values[0] == 4);
        Press(menu, {kMenuLeft, kMenuLeft, kMenuLeft, kMenuLeft}); // (Random)
        Press(menu, {kMenuDown, kMenuRight});
        CHECK(g_values[0] == 2);
        Press(menu, {kMenuRight});
        CHECK(g_values[0] == 4);
        Press(menu, {kMenuRight});
        CHECK(g_values[0] == 2);
        Press(menu, {kMenuLeft});
        CHECK(g_values[0] == 4);
        Press(menu, {kMenuUp, kMenuConfirm}); // (Guy's no longer)
        CHECK(!marked[4]);
        Press(menu, {kMenuDown, kMenuRight, kMenuRight});
        CHECK(g_values[0] == 2);
        // (no favourites from the host: no row under it, Confirm goes on to the next as before)
        c.favourite = nullptr;
        Menu plain;
        plain.Configure(c);
        plain.Open();
        Press(plain, {kMenuConfirm, kMenuConfirm});
        CHECK(g_values[0] == 3);
        Press(plain, {kMenuDown, kMenuConfirm}); // (Back, not a favourites row)
        CHECK(Press(plain, {kMenuDown, kMenuConfirm}).kind == Menu::Chosen::None && !plain.IsOpen());
        g_values.clear();
    }

    {
        // A slider: its first choice at the right end; Left goes on to the later choices and Right back, stopping at the
        // ends (not around), and Confirm leaves it as it is
        MenuConfig c;
        c.groups = {{{MenuRow::Pages}, {MenuRow::Resume}}};
        c.features = {{"Sound", "Volume", "How loud the game is.", {"100%", "50%", "0%"}, false, true}};
        c.value = [](size_t feature) { return g_values[feature]; };
        c.setValue = [](size_t feature, int value) { g_values[feature] = value; };
        Menu menu;
        menu.Configure(c);
        menu.Open();
        Press(menu, {kMenuConfirm}); // (into Sound: Volume, Back)
        Press(menu, {kMenuRight});
        CHECK(g_values[0] == 0);
        Press(menu, {kMenuLeft});
        CHECK(g_values[0] == 1);
        Press(menu, {kMenuLeft, kMenuLeft});
        CHECK(g_values[0] == 2);
        Press(menu, {kMenuConfirm});
        CHECK(g_values[0] == 2);
        Press(menu, {kMenuRight});
        CHECK(g_values[0] == 1);
        CHECK(menu.Step(0, 1) == "Volume: 100%" && menu.Step(0, -1) == "Volume: 50%");
        g_values.clear();
    }

    {
        // The mouse: over a row chooses it, a click does what Confirm does there, the right button is Back, the wheel
        // Up and Down; away from the rows nothing (in the pixels of the picture last drawn over)
        Menu mouse;
        mouse.Configure(Config());
        mouse.Open();
        std::vector<uint32_t> picture(640 * 480);
        mouse.Draw(picture.data(), 640, 480);
        CHECK(mouse.Mouse(MenuMouse::Click, 2, 2).kind == Menu::Chosen::None); // (the corner: no row)
        // (where Save and Load are: down the middle of the picture, a click on each line in a menu of its own)
        float first = -1, second = -1;
        for (float y = 0; y < 480 && second < 0; y += 1) {
            Menu probe;
            probe.Configure(Config());
            probe.Open();
            probe.Draw(picture.data(), 640, 480);
            const Menu::Chosen::Kind kind = probe.Mouse(MenuMouse::Click, 320, y).kind;
            if (first < 0 && kind == Menu::Chosen::Save) {
                first = y;
            } else if (first >= 0 && kind == Menu::Chosen::Load) {
                second = y;
            }
        }
        CHECK(first >= 0 && second > first);
        mouse.Draw(picture.data(), 640, 480);
        CHECK(mouse.Mouse(MenuMouse::Click, 320, second).kind == Menu::Chosen::Load);
        CHECK(mouse.Mouse(MenuMouse::Click, 320, first).kind == Menu::Chosen::Save);
        // (the wheel: from Save down to Load and back)
        mouse.Mouse(MenuMouse::WheelDown, 0, 0);
        CHECK(mouse.Buttons(kMenuConfirm).kind == Menu::Chosen::Load);
        mouse.Mouse(MenuMouse::WheelUp, 0, 0);
        CHECK(mouse.Buttons(kMenuConfirm).kind == Menu::Chosen::Save);
        // (Move alone chooses, does nothing more)
        CHECK(mouse.Mouse(MenuMouse::Move, 320, second).kind == Menu::Chosen::None);
        CHECK(mouse.Buttons(kMenuConfirm).kind == Menu::Chosen::Load);
        // (the right button on the first page closes, as Back)
        mouse.Mouse(MenuMouse::Back, 0, 0);
        CHECK(!mouse.IsOpen());
        CHECK(mouse.Mouse(MenuMouse::Click, 320, first).kind == Menu::Chosen::None); // (closed: nothing)
    }
    {
        // Reset game and Reset all options: the host's to do; Reset all options puts the speed back to full first
        MenuConfig resets = Config();
        resets.groups = {{{MenuRow::Speed}, {MenuRow::Reset}, {MenuRow::ResetOptions, 0, "", "Mine."}, {MenuRow::Quit}}};
        Menu both;
        both.Configure(std::move(resets));
        both.Open();
        both.Buttons(kMenuRight);
        CHECK(both.Speed() == 1);
        CHECK(Press(both, {kMenuDown, kMenuConfirm}).kind == Menu::Chosen::Reset);
        // (Reset all options asks first: No is chosen at first, and Back, Left and No leave the options as they are)
        CHECK(Press(both, {kMenuDown, kMenuConfirm}).kind == Menu::Chosen::None);
        CHECK(both.Speed() == 1);
        CHECK(both.Buttons(kMenuConfirm).kind == Menu::Chosen::None); // (No)
        CHECK(both.Speed() == 1 && both.IsOpen());
        CHECK(both.Buttons(kMenuConfirm).kind == Menu::Chosen::None); // (back on its row: asked again)
        CHECK(both.Buttons(kMenuBack).kind == Menu::Chosen::None);    // (Back: No, the menu still open)
        CHECK(both.IsOpen());
        CHECK(both.Buttons(kMenuConfirm).kind == Menu::Chosen::None);
        CHECK(both.Buttons(kMenuLeft).kind == Menu::Chosen::None); // (Left: No)
        CHECK(both.Buttons(kMenuConfirm).kind == Menu::Chosen::None);
        {
            std::vector<uint32_t> asking(320 * 240);
            both.Draw(asking.data(), 320, 240);
        }
        CHECK(Press(both, {kMenuDown, kMenuConfirm}).kind == Menu::Chosen::ResetOptions); // (Yes)
        CHECK(both.Speed() == 0);
        // (after Yes, back on the Reset all options row: Down goes on to Quit game)
        CHECK(Press(both, {kMenuDown, kMenuConfirm}).kind == Menu::Chosen::Quit);
        // (closed while asking: asked again from the start the next time)
        both.Open();
        Press(both, {kMenuUp, kMenuConfirm});
        both.Close();
        both.Open();
        CHECK(both.Buttons(kMenuConfirm).kind == Menu::Chosen::None);
        std::vector<uint32_t> picture(320 * 240);
        both.Draw(picture.data(), 320, 240);
    }
    {
        // The smaller font (text.h, kSmallFont): 4 dots a character, small letters as capitals, anything else '?'
        using namespace recomp::text;
        CHECK(SmallTextWidth("LAG 3F", 1) == 24);
        CHECK(SmallGlyphOf('a') == SmallGlyphOf('A'));
        CHECK(SmallGlyphOf(0xE9) == SmallGlyphOf('?'));
        CHECK(SmallGlyphOf('~') == kSmallFont[68] && SmallGlyphOf('`') == kSmallFont[64]);
        std::vector<uint32_t> pixels(40 * 8, 0);
        const Canvas canvas{pixels.data(), 40, 8};
        canvas.SmallText(0, 0, 1, {255, 255, 255, 255}, "1");
        int lit = 0;
        for (const uint32_t p : pixels) lit += p != 0;
        CHECK(lit == 8); // (the 1: 010 110 010 010 111)
    }
    puts("menu_test: all as it should be");
    return 0;
}
