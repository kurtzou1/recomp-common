// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of recomp-common: https://github.com/tmcleroy/recomp-common
// Controllers SDL has no mapping for (gamepads.h, MapUnknownJoystick): a virtual joystick with no gamepad layout,
// as an arcade stick in DirectInput mode is, becomes a gamepad with the generic DirectInput layout; one with too few
// inputs stays a joystick.
#include "gamepads.h"
#include "../launcher/src/bindings.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <cstdio>
#include <fstream>
#include <cstdlib>
#include <string>

#define CHECK(what)                                                                     \
    do {                                                                                \
        if (!(what)) {                                                                  \
            fprintf(stderr, "%s:%d: not so: %s\n", __FILE__, __LINE__, #what);         \
            exit(1);                                                                    \
        }                                                                               \
    } while (0)

static SDL_JoystickID Attach(const char *name, int buttons, int axes, int hats) {
    SDL_VirtualJoystickDesc desc;
    SDL_INIT_INTERFACE(&desc);
    desc.type = SDL_JOYSTICK_TYPE_UNKNOWN;
    desc.vendor_id = 0x1234;
    desc.product_id = static_cast<Uint16>(0x5600 + buttons);
    desc.naxes = static_cast<Uint16>(axes);
    desc.nbuttons = static_cast<Uint16>(buttons);
    desc.nhats = static_cast<Uint16>(hats);
    desc.name = name;
    return SDL_AttachVirtualJoystick(&desc);
}

// The PS360+ (gamepads.h, kCorrectedWindowsMappings): the corrected layout is used on Windows only, a player's own before
// it, and its lever works as the d-pad (Down is Down alone) and as the left stick
static void TestCorrected() {
    auto mapping = [](const std::string &guid) {
        char *text = SDL_GetGamepadMappingForGUID(SDL_StringToGUID(guid.c_str()));
        const std::string out = text ? text : "";
        SDL_free(text);
        return out;
    };
    // (as Windows names it: with its name's CRC and a version)
    const std::string board = recomp::UsbPadGuid(0x0010, 0x0082, 0xCDAB, 0x0166);
    Uint16 vendor = 0, product = 0, version = 0, crc = 0;
    SDL_GetJoystickGUIDInfo(SDL_StringToGUID(board.c_str()), &vendor, &product, &version, &crc);
    CHECK(vendor == 0x0010 && product == 0x0082 && version == 0x0166 && crc == 0xCDAB);
    const std::string before = mapping(board);
    recomp::AddCorrectedMappings("Linux");
    CHECK(mapping(board) == before);
    recomp::AddCorrectedMappings("Windows");
    CHECK(mapping(board).find("leftx:a0") != std::string::npos && mapping(board).find("leftx:h0.4") == std::string::npos);
    CHECK(SDL_AddGamepadMapping((board + ",Mine,a:b7,").c_str()) >= 0);
    recomp::AddCorrectedMappings("Windows");
    CHECK(mapping(board).find("a:b7") != std::string::npos);

    const SDL_JoystickID id = Attach("PS360+", 13, 4, 1);
    CHECK(id);
    char guid[33];
    SDL_GUIDToString(SDL_GetJoystickGUIDForID(id), guid, sizeof(guid));
    CHECK(SDL_AddGamepadMapping((std::string(guid) + "," + recomp::kCorrectedWindowsMappings[0].layout).c_str()) >= 0);
    SDL_Gamepad *pad = SDL_OpenGamepad(id);
    CHECK(pad);
    SDL_Joystick *joy = SDL_GetGamepadJoystick(pad);
    SDL_SetJoystickVirtualHat(joy, 0, SDL_HAT_DOWN);
    SDL_UpdateJoysticks();
    CHECK(SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_DPAD_DOWN));
    CHECK(SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_LEFTX) == 0);
    SDL_SetJoystickVirtualHat(joy, 0, SDL_HAT_CENTERED);
    SDL_SetJoystickVirtualAxis(joy, 0, -32768);
    SDL_SetJoystickVirtualAxis(joy, 1, 32767);
    SDL_UpdateJoysticks();
    CHECK(SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_LEFTX) < -16000 && SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_LEFTY) > 16000);
    SDL_CloseGamepad(pad);
    SDL_DetachVirtualJoystick(id);
}

// A stick's ways as a game reads them, and a layout the launcher saved read by a game from the launcher's folder
static void TestSticks() {
    namespace fs = std::filesystem;
    const SDL_JoystickID id = Attach("Two sticks", 13, 6, 1);
    CHECK(id);
    char guid[33];
    SDL_GUIDToString(SDL_GetJoystickGUIDForID(id), guid, sizeof(guid));
    CHECK(SDL_AddGamepadMapping((std::string(guid) + ",Two sticks,a:b0,leftx:a0,lefty:a1,rightx:a2,righty:a3,").c_str()) >= 0);
    SDL_Gamepad *pad = SDL_OpenGamepad(id);
    CHECK(pad);
    SDL_Joystick *joy = SDL_GetGamepadJoystick(pad);
    auto push = [&](int axis, int value) {
        SDL_SetJoystickVirtualAxis(joy, axis, static_cast<Sint16>(value));
        SDL_UpdateJoysticks();
    };
    static const recomp::BindAction actions[] = {{"up", "Up", {}, {}}, {"down", "Down", {}, {}}, {"left", "Left", {}, {}}, {"right", "Right", {}, {}}};
    const recomp::BindTable table{actions, 4, 1};
    recomp::Bindings b = recomp::DefaultBindings(table);
    recomp::ApplyBinding(b, table, "gamepad1", "up", "-righty");
    push(3, -32768);
    CHECK(recomp::PadInputHeld(pad, b.pad[0][0]) && recomp::ActionHeld(b, table, 0, nullptr, 0, &pad));
    CHECK(!recomp::LeftStickHeld(pad, b, table, 0).up);
    push(3, 32767);
    CHECK(!recomp::PadInputHeld(pad, b.pad[0][0]));
    push(3, 0);
    // (the left stick moves with nothing bound; a way given to another direction is that one alone)
    push(0, -32768);
    CHECK(recomp::LeftStickHeld(pad, b, table, 0).left);
    recomp::ApplyBinding(b, table, "gamepad1", "up", "-leftx");
    CHECK(recomp::PadInputHeld(pad, b.pad[0][0]) && !recomp::LeftStickHeld(pad, b, table, 0).left);
    // (a stick already pushed is not heard until let go, then once a push)
    recomp::StickPushes pushes;
    pushes.Begin();
    SDL_GamepadAxisEvent e{};
    e.which = id;
    auto event = [&](SDL_GamepadAxis axis, int value) {
        e.axis = static_cast<Uint8>(axis);
        e.value = static_cast<Sint16>(value);
        return pushes.Event(e);
    };
    CHECK(event(SDL_GAMEPAD_AXIS_LEFTX, -32000) == -1);
    CHECK(event(SDL_GAMEPAD_AXIS_RIGHTX, 32000) == recomp::StickInput(SDL_GAMEPAD_AXIS_RIGHTX, true)); // (the other stick)
    CHECK(event(SDL_GAMEPAD_AXIS_LEFTX, 0) == -1);
    CHECK(event(SDL_GAMEPAD_AXIS_LEFTY, -32768) == recomp::StickInput(SDL_GAMEPAD_AXIS_LEFTY, false));
    CHECK(event(SDL_GAMEPAD_AXIS_LEFTX, 32000) == -1); // (a diagonal)
    push(0, 0);

    const fs::path launcher = fs::temp_directory_path() / "gamepads_test_launcher", game = launcher / "Games" / "One";
    fs::remove_all(launcher);
    fs::create_directories(game);
    std::ofstream(launcher / "launcher.ini") << "[launcher]\n";
    std::ofstream(launcher / recomp::kGamepadMappingsFile)
        << guid << ",Two sticks,a:b0,leftx:a2,lefty:a3,platform:" << SDL_GetPlatform() << ",\n";
    const std::vector<fs::path> folders = recomp::GamepadMappingFolders((game / "settings.ini").string());
    CHECK(std::count(folders.begin(), folders.end(), launcher) == 1 && folders.back() == game);
    recomp::AddGamepadMappings(folders); // (its count is of controllers new to SDL alone)
    push(2, 32767);
    CHECK(SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_LEFTX) > 16000 && recomp::LeftStickHeld(pad, b, table, 0).right);
    fs::remove_all(launcher);
    SDL_CloseGamepad(pad);
    SDL_DetachVirtualJoystick(id);
}

int main() {
    SDL_SetHint(SDL_HINT_JOYSTICK_HIDAPI, "0");
    CHECK(SDL_Init(SDL_INIT_GAMEPAD));
    const SDL_JoystickID stick = Attach("Arcade, Stick", 10, 2, 1);
    const SDL_JoystickID knob = Attach("Knob", 2, 1, 0);
    CHECK(stick && knob);
    const bool before = SDL_IsGamepad(stick);
    if (before) {
        printf("gamepads_test: skipped (this SDL maps virtual joysticks itself)\n");
        return 0;
    }
    CHECK(recomp::MapUnknownJoysticks() == 1);
    CHECK(SDL_IsGamepad(stick) && !SDL_IsGamepad(knob));
    CHECK(!recomp::MapUnknownJoystick(stick)); // (once only)
    SDL_Gamepad *pad = SDL_OpenGamepad(stick);
    SDL_Joystick *joy = SDL_GetGamepadJoystick(pad);
    CHECK(pad && joy);
    // (b1 is Cross, the south button; b9 Start; the hat's down the d-pad's)
    SDL_SetJoystickVirtualButton(joy, 1, true);
    SDL_SetJoystickVirtualButton(joy, 9, true);
    SDL_SetJoystickVirtualHat(joy, 0, SDL_HAT_DOWN);
    SDL_UpdateJoysticks();
    CHECK(SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_SOUTH));
    CHECK(SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_START));
    CHECK(SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_DPAD_DOWN));
    CHECK(!SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_WEST));
    SDL_CloseGamepad(pad);
    TestCorrected();
    TestSticks();
    SDL_Quit();
    printf("gamepads_test: ok\n");
    return 0;
}
