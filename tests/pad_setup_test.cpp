// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of recomp-common: https://github.com/tmcleroy/recomp-common
// "Set up buttons" (pad_setup.h): the mapping line made of what was pressed, the file's lines kept and replaced, and
// the raw joystick events heard step by step (a hat, a stick's axes, buttons, a trigger resting at its far end).
#include "pad_setup.h"

#include <SDL3/SDL.h>

#include <cstdio>
#include <cstdlib>

#define CHECK(what)                                                                     \
    do {                                                                                \
        if (!(what)) {                                                                  \
            fprintf(stderr, "%s:%d: not so: %s\n", __FILE__, __LINE__, #what);         \
            exit(1);                                                                    \
        }                                                                               \
    } while (0)

static SDL_Event Button(SDL_JoystickID id, int button, bool down) {
    SDL_Event e = {};
    e.type = down ? SDL_EVENT_JOYSTICK_BUTTON_DOWN : SDL_EVENT_JOYSTICK_BUTTON_UP;
    e.jbutton.which = id;
    e.jbutton.button = static_cast<Uint8>(button);
    return e;
}
static SDL_Event Hat(SDL_JoystickID id, int value) {
    SDL_Event e = {};
    e.type = SDL_EVENT_JOYSTICK_HAT_MOTION;
    e.jhat.which = id;
    e.jhat.value = static_cast<Uint8>(value);
    return e;
}
static SDL_Event Axis(SDL_JoystickID id, int axis, int value) {
    SDL_Event e = {};
    e.type = SDL_EVENT_JOYSTICK_AXIS_MOTION;
    e.jaxis.which = id;
    e.jaxis.axis = static_cast<Uint8>(axis);
    e.jaxis.value = static_cast<Sint16>(value);
    return e;
}

static void TestMapping() {
    recomp::RawPadInput in[recomp::kPadStepCount];
    // (a stick on axes 0 and 1: up is negative on Y; the buttons in another order; a trigger across its range)
    in[0] = {recomp::RawPadInput::Axis, 1, -1, false};
    in[1] = {recomp::RawPadInput::Axis, 1, 1, false};
    in[2] = {recomp::RawPadInput::Axis, 0, -1, false};
    in[3] = {recomp::RawPadInput::Axis, 0, 1, false};
    in[4] = {recomp::RawPadInput::Button, 5, 0, false};
    in[10] = {recomp::RawPadInput::Axis, 2, 1, true};
    in[13] = {recomp::RawPadInput::Button, 9, 0, false};
    CHECK(recomp::BuildPadMapping("0300aa", "Zero, Delay", "macOS", in) ==
          "0300aa,Zero  Delay,lefty:a1,leftx:a0,a:b5,lefttrigger:a2,start:b9,platform:macOS,");
    // (up growing positive: the stick's Y is the other way round; a hat; one side of an axis alone)
    in[0] = {recomp::RawPadInput::Axis, 1, 1, false};
    in[1] = {recomp::RawPadInput::Axis, 1, -1, false};
    in[2] = {recomp::RawPadInput::Hat, 0, 8, false};
    in[3] = {recomp::RawPadInput::Axis, 0, 1, false};
    const std::string mapping = recomp::BuildPadMapping("0300aa", "", "Linux", in);
    CHECK(mapping.find("lefty:a1~,") != std::string::npos);
    CHECK(mapping.find(",dpleft:h0.8,dpright:+a0,") != std::string::npos);
    CHECK(mapping.find("leftx") == std::string::npos);
    CHECK(mapping.find("0300aa,Joystick,") == 0);
}

static void TestLines() {
    const std::string other = "# my pads\n03ffff,Other,a:b0,platform:macOS,\n";
    const std::string mine = "0300AA,Zero,a:b1,platform:macOS,";
    std::string text = recomp::ReplaceMappingLine(other, "0300aa", "macOS", mine);
    CHECK(text == other + mine + "\n");
    CHECK(recomp::HasMappingLine(text, "0300aa", "macOS") && !recomp::HasMappingLine(text, "0300aa", "Windows"));
    // (replaced in its place; the same controller on another system, and every other line, stay)
    const std::string win = "0300aa,Zero,a:b3,platform:Windows,";
    text = recomp::ReplaceMappingLine(text, "0300aa", "Windows", win);
    text = recomp::ReplaceMappingLine(text, "0300aa", "macOS", "0300aa,Zero,a:b7,platform:macOS,");
    CHECK(text == other + "0300aa,Zero,a:b7,platform:macOS,\n" + win + "\n");
    text = recomp::RemoveMappingLine(text, "0300aa", "macOS");
    CHECK(text == other + win + "\n");
    CHECK(recomp::RemoveMappingLine("", "0300aa", "macOS").empty());
}

static void TestFile() {
    const std::filesystem::path folder = std::filesystem::temp_directory_path() / "pad_setup_test";
    std::filesystem::remove_all(folder);
    CHECK(recomp::SavePadMapping(folder, "0300aa", "macOS", "0300aa,Zero,a:b1,platform:macOS,"));
    CHECK(recomp::SavePadMapping(folder, "0300aa", "macOS", "0300aa,Zero,a:b2,platform:macOS,"));
    CHECK(recomp::ReadPadMappings(folder) == "0300aa,Zero,a:b2,platform:macOS,\n");
    CHECK(recomp::SavePadMapping(folder, "0300aa", "macOS", ""));
    CHECK(recomp::ReadPadMappings(folder).empty());
    std::filesystem::remove_all(folder);
}

static void TestCapture() {
    const SDL_JoystickID id = 7;
    recomp::PadCapture cap;
    // (axis 2 is a trigger resting at -32768)
    cap.Begin(id, {0, 0, -32768, 0});
    CHECK(!cap.Feed(Button(8, 1, true)));  // (another controller's)
    CHECK(cap.Feed(Axis(id, 1, -3000)) && cap.step() == 0);   // (under the threshold)
    CHECK(cap.Feed(Axis(id, 1, -32768)) && cap.step() == 1);  // Up
    CHECK(cap.Feed(Axis(id, 1, -32768)) && cap.step() == 1);  // (held: not Down)
    CHECK(cap.Feed(Axis(id, 1, 0)));
    CHECK(cap.Feed(Axis(id, 1, 32767)) && cap.step() == 2);   // Down
    CHECK(cap.Feed(Axis(id, 1, 0)));
    CHECK(cap.Feed(Hat(id, SDL_HAT_LEFT)) && cap.step() == 3);
    CHECK(cap.Feed(Hat(id, SDL_HAT_LEFT | SDL_HAT_UP)) && cap.step() == 3);  // (a diagonal: nothing)
    CHECK(cap.Feed(Hat(id, 0)));
    CHECK(cap.Feed(Hat(id, SDL_HAT_RIGHT)) && cap.step() == 4);
    CHECK(cap.Feed(Hat(id, 0)));
    CHECK(cap.Feed(Button(id, 5, true)) && cap.step() == 5);  // South
    CHECK(cap.Feed(Button(id, 5, false)));
    CHECK(cap.Feed(Button(id, 5, true)) && cap.step() == 5);  // (again: not taken twice)
    CHECK(cap.Feed(Button(id, 5, false)));
    cap.Skip();  // East
    CHECK(cap.step() == 6);
    cap.Skip();
    cap.Skip();
    CHECK(cap.Feed(Button(id, 2, true)) && cap.step() == 9);  // L1 (Skip took East, West, North)
    CHECK(cap.Feed(Button(id, 2, false)));
    CHECK(cap.Feed(Button(id, 3, true)) && cap.step() == 10);  // R1
    CHECK(cap.Feed(Button(id, 3, false)));
    CHECK(cap.Feed(Axis(id, 2, 32767)) && cap.step() == 11);   // L2: the trigger, whole range
    const recomp::RawPadInput(&in)[recomp::kPadStepCount] = cap.inputs();
    CHECK(in[0].Text() == "-a1" && in[1].Text() == "+a1" && in[2].Text() == "h0.8" && in[3].Text() == "h0.2");
    CHECK(in[4].Text() == "b5" && in[5].kind == recomp::RawPadInput::None && in[8].Text() == "b2" && in[9].Text() == "b3" && in[10].Text() == "a2");
    CHECK(cap.any() && !cap.done());
    cap.Begin(id, {});
    CHECK(!cap.any() && cap.step() == 0);
}

static void TestOther() {
    // (the lever pressed as a stick: the hat stays the d-pad; pressed as a hat: the stick stays the left stick)
    recomp::RawPadInput in[recomp::kPadStepCount];
    const recomp::PadOther both = {true, true};
    for (int i = 0; i < 4; i++) {
        in[i] = {recomp::RawPadInput::Axis, i < 2 ? 1 : 0, i % 2 ? 1 : -1, false};
    }
    const std::string hat = ",dpup:h0.1,dpright:h0.2,dpdown:h0.4,dpleft:h0.8", stick = ",leftx:a0,lefty:a1";
    CHECK(recomp::BuildPadMapping("03", "S", "Windows", in, both) == "03,S,lefty:a1,leftx:a0" + hat + ",platform:Windows,");
    CHECK(recomp::BuildPadMapping("03", "S", "Windows", in) == "03,S,lefty:a1,leftx:a0,platform:Windows,");
    const int way[] = {1, 4, 8, 2};
    for (int i = 0; i < 4; i++) {
        in[i] = {recomp::RawPadInput::Hat, 0, way[i], false};
    }
    CHECK(recomp::BuildPadMapping("03", "S", "Windows", in, both) ==
          "03,S,dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2" + stick + ",platform:Windows,");
    // (an axis pressed for something else is not the stick's)
    in[10] = {recomp::RawPadInput::Axis, 1, 1, true};
    CHECK(recomp::BuildPadMapping("03", "S", "Windows", in, both).find("leftx") == std::string::npos);
}

// The sticks the controller had, which no step asks for, are in the new mapping too
static void TestSticksKept() {
    recomp::RawPadInput in[recomp::kPadStepCount];
    recomp::PadOther other;
    other.before = "03,S,a:b0,leftx:a0,lefty:a1,lefttrigger:a4,rightx:a2,righty:a3,platform:macOS,";
    const int way[] = {1, 4, 8, 2};
    for (int i = 0; i < 4; i++) {
        in[i] = {recomp::RawPadInput::Hat, 0, way[i], false};
    }
    const std::string dpad = "03,S,dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2", end = ",platform:macOS,";
    CHECK(recomp::BuildPadMapping("03", "S", "macOS", in, other) == dpad + ",leftx:a0,rightx:a2,lefty:a1,righty:a3" + end);
    // (an axis pressed for a button is that button's alone)
    in[4] = {recomp::RawPadInput::Axis, 3, 1, false};
    CHECK(recomp::BuildPadMapping("03", "S", "macOS", in, other) == dpad + ",a:+a3,leftx:a0,rightx:a2,lefty:a1" + end);
    in[4] = recomp::RawPadInput();
    // (the directions pressed on the right stick: it is the left one now, and the left one is the right)
    for (int i = 0; i < 4; i++) {
        in[i] = {recomp::RawPadInput::Axis, i < 2 ? 3 : 2, i % 2 ? 1 : -1, false};
    }
    CHECK(recomp::BuildPadMapping("03", "S", "macOS", in, other) == "03,S,lefty:a3,leftx:a2,rightx:a0,righty:a1" + end);
}

static void TestFalseRest() {
    // (a lever said to rest at its far end, either way round)
    for (const int up : {-32768, 32767}) {
        const SDL_JoystickID id = 7;
        const int down = up < 0 ? 32767 : -32768;
        recomp::PadCapture cap;
        cap.Begin(id, {down, down});
        CHECK(cap.Feed(Axis(id, 1, 0)) && cap.step() == 0);
        CHECK(cap.Feed(Axis(id, 1, up)) && cap.step() == 1);
        CHECK(cap.Feed(Axis(id, 1, 0)));
        CHECK(cap.Feed(Axis(id, 1, down)) && cap.step() == 2);
        CHECK(cap.Feed(Axis(id, 1, 0)));
        CHECK(cap.Feed(Axis(id, 0, up)) && cap.step() == 3);
        CHECK(cap.Feed(Axis(id, 0, 0)));
        CHECK(cap.Feed(Axis(id, 0, down)) && cap.step() == 4);
        CHECK(recomp::BuildPadMapping("03", "S", "Windows", cap.inputs()) ==
              std::string("03,S,lefty:a1") + (up < 0 ? "" : "~") + ",leftx:a0" + (up < 0 ? "" : "~") + ",platform:Windows,");
    }
}

static void TestRestPutRight() {
    // (the same through SDL, whose own idea of the rest is the middle: Up is the end it was said to rest at)
    SDL_SetHint(SDL_HINT_JOYSTICK_HIDAPI, "0");
    CHECK(SDL_Init(SDL_INIT_GAMEPAD));
    SDL_VirtualJoystickDesc desc;
    SDL_INIT_INTERFACE(&desc);
    desc.vendor_id = 0x1234;
    desc.product_id = 0x5698;
    desc.naxes = 2;
    desc.nbuttons = 8;
    desc.nhats = 1;
    desc.name = "Lever";
    const SDL_JoystickID id = SDL_AttachVirtualJoystick(&desc);
    SDL_Joystick *joy = SDL_OpenJoystick(id);
    CHECK(joy);
    SDL_SetJoystickVirtualAxis(joy, 0, 0);
    SDL_SetJoystickVirtualAxis(joy, 1, 0);
    SDL_UpdateJoysticks();
    Sint16 first = 1;
    CHECK(SDL_GetJoystickAxisInitialState(joy, 1, &first) && first == 0);
    recomp::PadCapture cap;
    cap.Begin(id, {-32768, -32768});
    CHECK(cap.Feed(Axis(id, 1, 0)) && cap.step() == 0);
    CHECK(cap.Feed(Axis(id, 1, -32768)) && cap.step() == 1 && cap.inputs()[0].Text() == "-a1");
    CHECK(cap.Feed(Axis(id, 1, 0)));
    CHECK(cap.Feed(Axis(id, 1, 32767)) && cap.step() == 2 && cap.inputs()[1].Text() == "+a1");
    cap.Begin(joy);
    CHECK(cap.other().hat && cap.other().stick);
    SDL_CloseJoystick(joy);
    SDL_Quit();
}

static void TestVirtual() {
    // (a real SDL joystick: Begin reads the axes' rest, and the file's mapping makes it a gamepad that presses as asked)
    SDL_SetHint(SDL_HINT_JOYSTICK_HIDAPI, "0");
    CHECK(SDL_Init(SDL_INIT_GAMEPAD));
    SDL_VirtualJoystickDesc desc;
    SDL_INIT_INTERFACE(&desc);
    desc.type = SDL_JOYSTICK_TYPE_UNKNOWN;
    desc.vendor_id = 0x1234;
    desc.product_id = 0x5699;
    desc.naxes = 3;
    desc.nbuttons = 8;
    desc.nhats = 0;
    desc.name = "Encoder";
    const SDL_JoystickID id = SDL_AttachVirtualJoystick(&desc);
    CHECK(id);
    SDL_Joystick *joy = SDL_OpenJoystick(id);
    CHECK(joy);
    SDL_SetJoystickVirtualAxis(joy, 2, -32768);
    SDL_UpdateJoysticks();
    recomp::PadCapture cap;
    cap.Begin(joy);
    CHECK(cap.id() == id);
    // (raw events from the device itself reach the queue even if it is a gamepad)
    SDL_FlushEvents(SDL_EVENT_FIRST, SDL_EVENT_LAST);
    SDL_SetJoystickVirtualButton(joy, 6, true);
    SDL_UpdateJoysticks();
    SDL_Event event;
    bool heard = false;
    while (SDL_PollEvent(&event)) {
        heard = cap.Feed(event) || heard;
    }
    CHECK(heard && cap.step() == 1 && cap.inputs()[0].Text() == "b6");
    SDL_SetJoystickVirtualButton(joy, 6, false);
    char guid[33];
    SDL_GUIDToString(SDL_GetJoystickGUIDForID(id), guid, sizeof(guid));
    recomp::RawPadInput in[recomp::kPadStepCount];
    in[0] = {recomp::RawPadInput::Axis, 1, -1, false};
    in[1] = {recomp::RawPadInput::Axis, 1, 1, false};
    in[4] = {recomp::RawPadInput::Button, 6, 0, false};
    const std::string line = recomp::BuildPadMapping(guid, "Encoder", SDL_GetPlatform(), in);
    CHECK(SDL_AddGamepadMapping(line.c_str()) >= 0);
    CHECK(SDL_IsGamepad(id));
    SDL_Gamepad *pad = SDL_OpenGamepad(id);
    CHECK(pad);
    SDL_SetJoystickVirtualButton(joy, 6, true);
    SDL_UpdateJoysticks();
    CHECK(SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_SOUTH));
    // (and once it is a gamepad, with the gamepad open, the raw events still come: setting a pad up again)
    SDL_SetJoystickVirtualButton(joy, 6, false);
    SDL_UpdateJoysticks();
    SDL_FlushEvents(SDL_EVENT_FIRST, SDL_EVENT_LAST);
    SDL_SetJoystickVirtualButton(joy, 6, true);
    SDL_UpdateJoysticks();
    bool raw = false;
    while (SDL_PollEvent(&event)) {
        raw = raw || event.type == SDL_EVENT_JOYSTICK_BUTTON_DOWN;
    }
    CHECK(raw);
    SDL_CloseGamepad(pad);
    SDL_CloseJoystick(joy);
    SDL_Quit();
}

// A port's own buttons (a Neo Geo's A B C D on West, South, North, East): asked by those names right after the
// directions, each press kept as the gamepad button it was named for; the rest follow by their usual names
static void TestOwnButtons() {
    const std::vector<recomp::PadStep> own = {{"x", "A"}, {"a", "B"}, {"y", "C"}, {"b", "D"}, {"back", "Select"},
                                              {"dpup", "not a button"}, {"nope", "?"}, {"x", "again"}};
    const std::vector<recomp::PadAsk> order = recomp::PadAskOrder(own);
    CHECK(order.size() == static_cast<size_t>(recomp::kPadStepCount));
    CHECK(order[0].step == 0 && order[3].step == 3 && order[3].name == "Right");
    CHECK(order[4].step == 6 && order[4].name == "A");
    CHECK(order[5].step == 4 && order[6].step == 7 && order[7].step == 5 && order[7].name == "D");
    CHECK(order[8].step == 12 && order[8].name == "Select");
    CHECK(order[9].step == 8 && order[9].name == std::string(recomp::kPadSteps[8].name));
    CHECK(recomp::PadAskOrder().size() == static_cast<size_t>(recomp::kPadStepCount) && recomp::PadAskOrder()[4].step == 4);

    recomp::PadCapture cap;
    cap.Ask(own);
    const SDL_JoystickID id = 9;
    cap.Begin(id, {0, 0});
    for (int i = 0; i < 4; i++) {
        cap.Skip();
    }
    CHECK(cap.asking() == "A");
    CHECK(cap.Feed(Button(id, 0, true)) && cap.Feed(Button(id, 0, false)));  // A: the stick's button 0
    CHECK(cap.asking() == "B");
    CHECK(cap.Feed(Button(id, 1, true)) && cap.Feed(Button(id, 1, false)));
    CHECK(cap.Feed(Button(id, 2, true)) && cap.Feed(Button(id, 2, false)));
    CHECK(cap.Feed(Button(id, 3, true)) && cap.Feed(Button(id, 3, false)));
    CHECK(cap.asking() == "Select" && cap.step() == 8);
    const recomp::RawPadInput(&in)[recomp::kPadStepCount] = cap.inputs();
    CHECK(in[6].Text() == "b0" && in[4].Text() == "b1" && in[7].Text() == "b2" && in[5].Text() == "b3");
    CHECK(recomp::BuildPadMapping("0300aa", "Stick", "macOS", in) == "0300aa,Stick,a:b1,b:b3,x:b0,y:b2,platform:macOS,");
    while (!cap.done()) {
        cap.Skip();
    }
    CHECK(cap.asking().empty());
}

int main() {
    TestMapping();
    TestOwnButtons();
    TestLines();
    TestFile();
    TestCapture();
    TestOther();
    TestSticksKept();
    TestFalseRest();
    TestRestPutRight();
    TestVirtual();
    printf("pad_setup_test: ok\n");
    return 0;
}
