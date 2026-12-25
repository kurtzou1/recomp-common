# recomp-common has no build of its own: each project compiles its copy of src/ and launcher/. This tests it
# (make test), builds the example host (make example) and the example launcher (make launcher), and checks the
# files before a push (make audit).
CXX ?= c++
CC ?= cc
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -Wpedantic -Isrc
B := build

.PHONY: test example launcher launcher-no-updates launcher-shots audit clean
test: $(B)/overlay_text_test $(B)/menu_test $(B)/menu_tabs_test $(B)/i18n_test $(B)/c_test $(B)/settings_test $(B)/settings_c_test $(B)/folders_test $(B)/proxy_test $(B)/update_test $(B)/messages_test $(B)/online_test $(B)/covers_test $(B)/layout_test $(B)/curl_args_test $(B)/menu_buttons_test $(B)/menu_buttons_port_test $(B)/own_shaders_test $(B)/own_shaders_test20 $(B)/shader_params_test $(B)/menu_turn_test $(B)/frame_delay_test $(B)/report_test $(B)/archive_test $(B)/scene_page_test $(B)/scene_page_test20 $(B)/idle_cursor_test $(B)/state_slots_test $(B)/frame_time_test $(B)/menu_theme_test
	@$(B)/menu_test
	@$(B)/menu_tabs_test
	@$(B)/menu_theme_test
	@$(B)/i18n_test
	@$(B)/overlay_text_test
	@$(B)/c_test
	@$(B)/settings_test
	@cd $(B) && ./settings_c_test > /dev/null && echo "settings_c_test: all as it should be"
	@$(B)/folders_test
	@$(B)/proxy_test
	@$(B)/update_test
	@$(B)/messages_test
	@$(B)/online_test
	@$(B)/covers_test
	@$(B)/layout_test
	@$(B)/curl_args_test
	@$(B)/menu_buttons_test
	@$(B)/menu_buttons_port_test
	@if pkg-config --exists sdl3 2> /dev/null; then $(MAKE) -s $(B)/video_keys_test && $(B)/video_keys_test; else echo "video_keys_test: skipped (no SDL 3)"; fi
	@if pkg-config --exists sdl3 2> /dev/null; then $(MAKE) -s $(B)/start_cache_test && $(B)/start_cache_test; else echo "start_cache_test: skipped (no SDL 3)"; fi
	@$(B)/own_shaders_test
	@$(B)/own_shaders_test20
	@$(B)/shader_params_test
	@$(B)/menu_turn_test
	@$(B)/frame_delay_test
	@$(B)/report_test
	@$(B)/scene_page_test
	@$(B)/scene_page_test20
	@$(B)/idle_cursor_test
	@$(B)/frame_time_test
	@$(B)/state_slots_test
	@$(B)/archive_test tests/archives
	@launcher/catalog/test.sh
	@if pkg-config --exists sdl3 2> /dev/null; then $(MAKE) -s $(B)/menu_sdl_test && $(B)/menu_sdl_test; else echo "menu_sdl_test: skipped (no SDL 3)"; fi
	@if pkg-config --exists sdl3 2> /dev/null; then $(MAKE) -s $(B)/arcade_sdl_test && $(B)/arcade_sdl_test; else echo "arcade_sdl_test: skipped (no SDL 3)"; fi
	@if pkg-config --exists sdl2 2> /dev/null; then $(MAKE) -s $(B)/arcade_sdl2_test && $(B)/arcade_sdl2_test; else echo "arcade_sdl2_test: skipped (no SDL 2)"; fi
	@if pkg-config --exists sdl3 2> /dev/null; then $(MAKE) -s $(B)/borderless_test && $(B)/borderless_test; else echo "borderless_test: skipped (no SDL 3)"; fi
	@if pkg-config --exists sdl2 2> /dev/null; then $(MAKE) -s $(B)/borderless_sdl2_test && $(B)/borderless_sdl2_test; else echo "borderless_sdl2_test: skipped (no SDL 2)"; fi
	@if pkg-config --exists sdl3 2> /dev/null; then $(MAKE) -s $(B)/pad_players_test && $(B)/pad_players_test; else echo "pad_players_test: skipped (no SDL 3)"; fi
	@if pkg-config --exists sdl3 2> /dev/null; then $(MAKE) -s $(B)/chime_test && $(B)/chime_test; else echo "chime_test: skipped (no SDL 3)"; fi
	@if pkg-config --exists sdl3 2> /dev/null; then $(MAKE) -s $(B)/gamepads_test && $(B)/gamepads_test; else echo "gamepads_test: skipped (no SDL 3)"; fi
	@if pkg-config --exists sdl3 2> /dev/null; then $(MAKE) -s $(B)/pad_setup_test && $(B)/pad_setup_test; else echo "pad_setup_test: skipped (no SDL 3)"; fi
	@if pkg-config --exists sdl3 2> /dev/null; then $(MAKE) -s $(B)/button_panel_test && $(B)/button_panel_test; else echo "button_panel_test: skipped (no SDL 3)"; fi

# "Set up buttons" in the game, a panel to press on (src/button_panel.h; needs SDL 3, no gamepad)
$(B)/button_panel_test: tests/button_panel_test.cpp src/button_panel.h src/menu_look.h src/menu_theme.h src/menu.h src/menu_sdl.h src/text.h src/i18n.h src/pad_input.h launcher/src/bindings.h
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) -fsanitize=address,undefined $$(pkg-config --cflags sdl3) tests/button_panel_test.cpp $$(pkg-config --libs sdl3) -o $@
# Controllers SDL has no mapping for (src/gamepads.h; needs SDL 3, a virtual joystick)
$(B)/gamepads_test: tests/gamepads_test.cpp src/gamepads.h src/pad_input.h launcher/src/bindings.h
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) -fsanitize=address,undefined $$(pkg-config --cflags sdl3) tests/gamepads_test.cpp $$(pkg-config --libs sdl3) -o $@
# Setting up a controller's buttons by pressing them (src/pad_setup.h; needs SDL 3, a virtual joystick)
$(B)/pad_setup_test: tests/pad_setup_test.cpp src/pad_setup.h
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) -fsanitize=address,undefined $$(pkg-config --cflags sdl3) tests/pad_setup_test.cpp $$(pkg-config --libs sdl3) -o $@
# Which gamepad is which player's (launcher/src/bindings.h; needs SDL 3, no gamepad)
$(B)/pad_players_test: tests/pad_players_test.cpp launcher/src/bindings.h src/pad_input.h
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) -fsanitize=address,undefined $$(pkg-config --cflags sdl3) tests/pad_players_test.cpp $$(pkg-config --libs sdl3) -o $@
# The Display switches a game changed while the launcher ran (launcher/src/video_keys.h)
$(B)/video_keys_test: tests/video_keys_test.cpp launcher/src/video_keys.h launcher/src/launcher.h src/settings.cpp
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) -Ilauncher/src $$(pkg-config --cflags sdl3) -fsanitize=address,undefined tests/video_keys_test.cpp src/settings.cpp -o $@
# Startup caches for --list-features and ROM checks (launcher/src/start_cache.h)
$(B)/start_cache_test: tests/start_cache_test.cpp launcher/src/start_cache.h launcher/src/launcher.h
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) -Ilauncher/src $$(pkg-config --cflags sdl3) -fsanitize=address,undefined tests/start_cache_test.cpp -o $@
# The launcher's notification chime (launcher/src/chime.cpp; needs SDL 3, no sound device)
$(B)/chime_test: tests/chime_test.cpp launcher/src/chime.cpp launcher/src/chime.h
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) -fsanitize=address,undefined $$(pkg-config --cflags sdl3) tests/chime_test.cpp launcher/src/chime.cpp $$(pkg-config --libs sdl3) -o $@
# ROM sets' archives, .zip, .7z and .rar (src/archive.h; the 7z decoder: src/lzma, the LZMA SDK, as C; rar: the
# system's libarchive when pkg-config finds it (Homebrew's is keg-only: looked for there too), else rar left out)
LZMA_C := $(wildcard src/lzma/*.c)
LIBARCHIVE_PKG := PKG_CONFIG_PATH="$$PKG_CONFIG_PATH:/opt/homebrew/opt/libarchive/lib/pkgconfig:/usr/local/opt/libarchive/lib/pkgconfig" pkg-config
LIBARCHIVE_INC := $(shell $(LIBARCHIVE_PKG) --variable=includedir libarchive 2> /dev/null)
ifneq ($(LIBARCHIVE_INC),)
RAR_FLAGS := -DRECOMP_ARCHIVE_RAR '-DRECOMP_LIBARCHIVE_H="$(LIBARCHIVE_INC)/archive.h"' \
	'-DRECOMP_LIBARCHIVE_ENTRY_H="$(LIBARCHIVE_INC)/archive_entry.h"' $(shell $(LIBARCHIVE_PKG) --libs libarchive)
endif
$(B)/archive_test: tests/archive_test.cpp src/archive.cpp src/archive.h $(LZMA_C) $(wildcard tests/archives/*)
	@mkdir -p $(B)/lzma
	for f in $(LZMA_C); do $(CC) -O2 -DZ7_PPMD_SUPPORT -DZ7_EXTRACT_ONLY -fsanitize=address,undefined -fno-sanitize=alignment -c $$f -o $(B)/lzma/$$(basename $$f .c).o || exit 1; done
	$(CXX) $(CXXFLAGS) -fsanitize=address,undefined tests/archive_test.cpp src/archive.cpp $(B)/lzma/*.o $(RAR_FLAGS) -lz -o $@
	@$(if $(LIBARCHIVE_INC),,echo "archive_test: built without rar (no libarchive found by pkg-config)")
# The frame delay on the board's clock (frame_delay.h; no screen)
$(B)/frame_delay_test: tests/frame_delay_test.cpp src/frame_delay.h
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) -fsanitize=address,undefined tests/frame_delay_test.cpp -o $@
# The arcade monitor's choice of mode and the rest of its page (arcade_sdl.h, arcade_screen.h; needs SDL 3, no screen)
$(B)/arcade_sdl_test: tests/arcade_sdl_test.cpp src/arcade_sdl.h src/arcade_screen.h src/arcade_screen.cpp src/crt_picture.h src/frame_delay.h src/text.h
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) $$(pkg-config --cflags sdl3) tests/arcade_sdl_test.cpp src/arcade_screen.cpp $$(pkg-config --libs sdl3) -o $@

# The same on SDL 2 (src/sdl2: SDL 3's calls the arcade files make, over SDL 2's, for a port that has not moved to SDL 3)
$(B)/arcade_sdl2_test: tests/arcade_sdl_test.cpp src/arcade_sdl.h src/arcade_screen.h src/arcade_screen.cpp src/crt_picture.h src/frame_delay.h src/text.h src/sdl2/sdl3_on_sdl2.h
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) -Isrc/sdl2 $$(pkg-config --cflags sdl2) tests/arcade_sdl_test.cpp src/arcade_screen.cpp $$(pkg-config --libs sdl2) -o $@

# The frame time graph (src/frame_time.h); with a file's name it leaves the panel's picture there
$(B)/frame_time_test: tests/frame_time_test.cpp src/frame_time.h src/text.h
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) -fsanitize=address,undefined tests/frame_time_test.cpp -o $@
# The pointer hidden while the mouse is still (src/idle_cursor.h); IdleMouse compiled too where SDL 3 is
$(B)/idle_cursor_test: tests/idle_cursor_test.cpp src/idle_cursor.h
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) $$(pkg-config --cflags sdl3 2> /dev/null) tests/idle_cursor_test.cpp $$(pkg-config --libs sdl3 2> /dev/null) -o $@

# Full screen as a borderless window (src/borderless.h; SDL's dummy video driver), on SDL 3 and on SDL 2 (src/sdl2)
$(B)/borderless_test: tests/borderless_test.cpp src/borderless.h
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) $$(pkg-config --cflags sdl3) tests/borderless_test.cpp $$(pkg-config --libs sdl3) -o $@
$(B)/borderless_sdl2_test: tests/borderless_test.cpp src/borderless.h src/sdl2/sdl3_on_sdl2.h
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) -Isrc/sdl2 $$(pkg-config --cflags sdl2) tests/borderless_test.cpp $$(pkg-config --libs sdl2) -o $@

# What a save-state slot holds, beside the state (src/state_slots.h), and the menu's words for it
$(B)/state_slots_test: tests/state_slots_test.cpp src/state_slots.h src/menu.cpp src/menu.h src/menu_look.h src/menu_theme.h src/menu_buttons.h src/i18n.h
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) -fsanitize=address,undefined tests/state_slots_test.cpp src/menu.cpp -o $@
$(B)/menu_test: tests/menu_test.cpp src/menu.cpp src/menu.h src/menu_look.h src/menu_theme.h src/text.h src/i18n.h src/i18n_pt_br.h src/i18n_es.h src/i18n_ko.h src/hangul.inc
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) -fsanitize=address,undefined tests/menu_test.cpp src/menu.cpp -o $@

# The tabbed menu (menu.h's MenuConfig::tabs, menu_layout.h's Tabbed)
$(B)/menu_tabs_test: tests/menu_tabs_test.cpp src/menu.cpp src/menu.h src/menu_look.h src/menu_theme.h src/menu_layout.h src/text.h src/i18n.h src/i18n_pt_br.h src/i18n_es.h src/i18n_ko.h src/hangul.inc
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) -fsanitize=address,undefined tests/menu_tabs_test.cpp src/menu.cpp -o $@

# The menu's colours: the cog, the themes, the file they are kept in (src/menu_theme.h, menu_theme_file.h)
$(B)/menu_theme_test: tests/menu_theme_test.cpp src/menu.cpp src/menu.h src/menu_look.h src/menu_theme.h src/menu_theme_file.h src/menu_layout.h src/settings.cpp src/settings.h src/text.h src/i18n.h launcher/src/json.h
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) -fsanitize=address,undefined tests/menu_theme_test.cpp src/menu.cpp src/settings.cpp -o $@

# curl's arguments, as Windows' own requests read them (launcher/src/winhttp_curl.h)
$(B)/curl_args_test: tests/curl_args_test.cpp launcher/src/winhttp_curl.h
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) -fsanitize=address,undefined tests/curl_args_test.cpp -o $@

# The standard layout (menu_layout.h)
# Covers: SteamGridDB's answers read, the cover chosen (launcher/src/covers.cpp)
$(B)/covers_test: tests/covers_test.cpp src/game_covers.h launcher/src/covers.cpp launcher/src/covers.h launcher/src/run_program.cpp
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) -fsanitize=address,undefined tests/covers_test.cpp launcher/src/run_program.cpp -o $@
$(B)/layout_test: tests/layout_test.cpp src/menu_layout.h src/menu.cpp src/menu.h
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) -fsanitize=address,undefined tests/layout_test.cpp src/menu.cpp -o $@

# The menu's gamepad buttons as the player chose them (menu_buttons.h), with recomp-common's own choice and with a
# port's (RECOMP_MENU_BUTTON_DEFAULT)
$(B)/menu_buttons_test: tests/menu_buttons_test.cpp src/menu_buttons.h
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) -fsanitize=address,undefined tests/menu_buttons_test.cpp -o $@
$(B)/menu_buttons_port_test: tests/menu_buttons_test.cpp src/menu_buttons.h
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) -fsanitize=address,undefined '-DRECOMP_MENU_BUTTON_DEFAULT="guide"' -DEXPECTED_DEFAULT=MenuButtons::Guide \
	  tests/menu_buttons_test.cpp -o $@

# The menu turned with the picture (menu_turn.h)
$(B)/menu_turn_test: tests/menu_turn_test.cpp src/menu_turn.h src/menu.cpp src/menu.h
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) -fsanitize=address,undefined tests/menu_turn_test.cpp src/menu.cpp -o $@

# The menu's SDL controls (menu_sdl.h; needs SDL 3)
$(B)/menu_sdl_test: tests/menu_sdl_test.cpp src/menu_layout.h src/hotkey.h src/menu_sdl.h src/menu_turn.h src/menu_buttons.h src/menu.cpp src/menu.h
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) $$(pkg-config --cflags sdl3) tests/menu_sdl_test.cpp src/menu.cpp $$(pkg-config --libs sdl3) -o $@

# The text over the game (overlay_text.h)
$(B)/overlay_text_test: tests/overlay_text_test.cpp src/overlay_text.h src/frame_time.h src/text.h src/hangul.inc
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) -fsanitize=address,undefined tests/overlay_text_test.cpp -o $@

# The words in the player's language, and the font's accented letters
$(B)/i18n_test: tests/i18n_test.cpp src/i18n.h src/i18n_pt_br.h src/i18n_es.h src/i18n_ko.h src/hangul.inc src/text.h
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) -fsanitize=address,undefined tests/i18n_test.cpp -o $@

# (the C interface, from a host compiled as C)
$(B)/c_test: tests/c_test.c src/menu.cpp src/menu_c.cpp src/menu_c.h src/menu.h src/text.h src/i18n.h
	@mkdir -p $(B)
	$(CC) -std=c99 -Wall -Wextra -Wpedantic -Isrc -c tests/c_test.c -o $(B)/c_test.o
	$(CXX) $(CXXFLAGS) $(B)/c_test.o src/menu.cpp src/menu_c.cpp -o $@

# The settings rules (settings.h), and from C
$(B)/settings_test: tests/settings_test.cpp src/settings.cpp src/settings.h
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) -fsanitize=address,undefined tests/settings_test.cpp src/settings.cpp -o $@

$(B)/settings_c_test: tests/settings_c_test.c src/settings.cpp src/settings_c.cpp src/settings_c.h src/settings.h
	@mkdir -p $(B)
	$(CC) -std=c99 -Wall -Wextra -Wpedantic -Isrc -c tests/settings_c_test.c -o $(B)/settings_c_test.o
	$(CXX) $(CXXFLAGS) $(B)/settings_c_test.o src/settings.cpp src/settings_c.cpp -o $@

# The proxy Windows is set to use, for curl (proxy.h)
$(B)/proxy_test: tests/proxy_test.cpp src/proxy.h
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) -fsanitize=address,undefined tests/proxy_test.cpp -o $@

# The saved scenes, and the viewer's page with one in it (scene_page.h; as C++20 too, where u8string is another type)
$(B)/scene_page_test: tests/scene_page_test.cpp src/scene_page.h
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) -fsanitize=address,undefined tests/scene_page_test.cpp -o $@
$(B)/scene_page_test20: tests/scene_page_test.cpp src/scene_page.h
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) -std=c++20 -fsanitize=address,undefined tests/scene_page_test.cpp -o $@

# Where the player's things are, and portable mode (folders.h)
$(B)/folders_test: tests/folders_test.cpp src/folders.h
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) -fsanitize=address,undefined tests/folders_test.cpp -o $@

# A shader preset's parameters, the Shader settings page (shader_params.h)
$(B)/shader_params_test: tests/shader_params_test.cpp src/shader_params.h src/settings.cpp src/settings.h src/i18n.h src/i18n_es.h src/i18n_ko.h src/hangul.inc src/i18n_pt_br.h
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) -fsanitize=address,undefined tests/shader_params_test.cpp src/settings.cpp -o $@

# The player's own shader presets (own_shaders.h)
$(B)/own_shaders_test: tests/own_shaders_test.cpp src/own_shaders.h src/folders.h src/settings.cpp src/settings.h src/i18n.h src/i18n_es.h src/i18n_ko.h src/hangul.inc src/i18n_pt_br.h
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) -fsanitize=address,undefined tests/own_shaders_test.cpp src/settings.cpp -o $@
# (and as a port of C++20 has it, where a path's UTF-8 is of char8_t)
$(B)/own_shaders_test20: tests/own_shaders_test.cpp src/own_shaders.h src/folders.h src/settings.cpp src/settings.h src/i18n.h src/i18n_es.h src/i18n_ko.h src/hangul.inc src/i18n_pt_br.h
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) -std=c++20 tests/own_shaders_test.cpp src/settings.cpp -o $@

# The launcher's updates (launcher/src/update.h; needs curl and tar, or ditto, to run)
$(B)/update_test: tests/update_test.cpp launcher/src/update.cpp launcher/src/update.h launcher/src/json.h launcher/src/run_program.cpp launcher/src/run_program.h
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) -Ilauncher/src -fsanitize=address,undefined tests/update_test.cpp launcher/src/update.cpp launcher/src/run_program.cpp -o $@

# The maintainer's messages (launcher/src/messages.h; needs curl to run)
$(B)/messages_test: tests/messages_test.cpp launcher/src/messages.cpp launcher/src/messages.h launcher/src/json.h launcher/src/update.cpp launcher/src/update.h launcher/src/run_program.cpp launcher/src/run_program.h
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) -Ilauncher/src -fsanitize=address,undefined tests/messages_test.cpp launcher/src/messages.cpp launcher/src/update.cpp launcher/src/run_program.cpp -o $@

# A host with no game: build/shot OUT.ppm [KEYS] [WIDTHxHEIGHT] (examples/shot.cpp)
example: $(B)/shot
$(B)/shot: examples/shot.cpp src/menu.cpp src/menu.h src/menu_look.h src/menu_theme.h src/menu_layout.h src/text.h src/i18n.h src/i18n_pt_br.h src/i18n_es.h src/i18n_ko.h src/hangul.inc
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) examples/shot.cpp src/menu.cpp -o $@

# The launcher with a stand-in for the game (launcher/example; needs cmake, and fetches Dear ImGui, the Inter
# fonts and, where the system has none, SDL 3)
launcher:
	@cmake -S launcher/example -B $(B)/launcher > /dev/null
	@cmake --build $(B)/launcher
# The same with no updates (no LAUNCHER_UPDATE_REPO), as some ports build it: only that it compiles
launcher-no-updates:
	@cmake -S launcher/example -B $(B)/launcher-no-updates -DEXAMPLE_NO_UPDATES=ON > /dev/null
	@cmake --build $(B)/launcher-no-updates --target launcher
# Its pages as pictures, $(B)/launcher-shots/page0.png.., with no window and no display needed
launcher-shots: launcher
	@mkdir -p $(B)/launcher-shots/home
	@SDL_VIDEO_DRIVER=dummy SDL_RENDER_DRIVER=software EXAMPLE_HOME=$(B)/launcher-shots/home \
	  $(B)/launcher/example-launcher --screenshot $(B)/launcher-shots/page
	@ls $(B)/launcher-shots/page0.png $(B)/launcher-shots/page1.png $(B)/launcher-shots/page2.png

audit:
	@tools/audit.sh

clean:
	rm -rf $(B)

# A log to send for help (launcher/src/report.h): the runs kept, their ends, the home folder as ~
$(B)/report_test: tests/report_test.cpp launcher/src/report.h
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) -Ilauncher/src -fsanitize=address,undefined tests/report_test.cpp -o $@

# The lobby's list as the launcher reads it (launcher/src/online.cpp): Join, or Watch for a running match
$(B)/online_test: tests/online_test.cpp launcher/src/online.cpp launcher/src/online.h launcher/src/run_program.cpp
	@mkdir -p $(B)
	$(CXX) $(CXXFLAGS) -Ilauncher/src -fsanitize=address,undefined tests/online_test.cpp launcher/src/run_program.cpp -o $@
