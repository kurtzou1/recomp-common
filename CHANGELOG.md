# Changelog

Versions follow [semantic versioning](https://semver.org/). Before 1.0 the interface may change in
a minor version. A port's copy only changes when it runs `tools/sync-common.sh`.

## Unreleased

- **Launcher: the ROM check cache kept across updates** (`launcher/src/start_cache.h`, `launcher/src/app.cpp`): the cache
  was thrown away whenever the launcher's version changed, so the first start after every update re-read and re-hashed
  every remembered ROM set. Its own file header is now its version (a `v1` cache is read and saved as `v2`), each entry
  also keeps the port's check version (`Description::check_version`, empty by default) so only a game whose check changed
  is looked at again, a folder's stamp is taken once a session instead of once for every game that points at it, and a
  folder chosen with "Look in a folder" is tried after each game's own candidates, so a game in a shared folder
  remembers its `<set>.zip` rather than the folder (spelunkomp#187).
- **The tabbed menu's colours are the player's** (`src/menu_theme.h`, `menu_theme_file.h`, new): a cog beside Resume opens
  eight themes and every colour of the menu, each set on a colour wheel or typed as red, green and blue or hex. Themes are
  written as JSON files that work in every port with this menu; one is imported by putting it in the `menu_themes` folder or
  dropping it on the menu. A port calls `KeepTheme(settingsPath, sdl::OpenFolder)` once; without that call there is no cog
  and the menu is as it was. `sdl::MouseEvent` now also takes the keys typed on the wheel, and `MenuMouse` has `Drag`.
- **Text over the game in four sizes** (`src/overlay_text.h`, new): Small (5x7), Medium (the same in bold), Large and Extra
  large, each letter outlined, for a port's names, readings and notices. Every dot is a whole pixel, so it reads on a CRT.
- **The small frame time graph's words are 5x7 letters** in place of 3x5: `FrameTimeGraph::kSmallHeight` is 31, was 28.
- **Launcher on Android: a button that adds files to a game's folder** (`FolderChoice::add_button`, `add_folder`,
  `add_detail`): the player picks files and they are copied into that folder of the game's, its custom soundtrack's say,
  in place of a Choose… that did nothing in a port whose activity has no `pickFolder`.
- **The Library's sorts and the Settings tab in Portuguese, Spanish and Korean** (`i18n_*.h`): Series, Last played, Date
  released and Settings were still in English.
- **Launcher: Big Picture no longer flashes on Windows** (`launcher/src/preview.cpp`): the live picture's program opened a
  console window that took the launcher's place in front, so the launcher ended it, came back in front and started it
  again, about nine times a second, the task bar coming up with it. It is now started with no console; the same for Tools'
  Videos for Big Picture.
- **Launcher: Big Picture's live picture for a game never played**: it did not start, for want of the game's folder.
- Opening a game directly can now start its launcher with `--play-or-setup` (`start_launcher.h`). It plays with
  the saved file and settings or opens setup for that game if the file is missing or unusable.

- **The sticks can be given to any action** (`src/pad_input.h`, `bindings.h`, `button_panel.h`): each way of the right
  stick, and of the left one, on the launcher's Controllers page and in the game's Set up buttons, where before the right
  stick was not heard at all. In `settings.ini` as `-righty` (up), `+rightx` (right) and so on. A way of the left stick
  given to something does that alone; the rest of it still moves, so a stick can be turned a quarter for a screen held
  upright. A port reads its bindings with `PadInputHeld` and its left stick with `LeftStickHeld`: a stick's way is not a
  number `SDL_GetGamepadAxis` knows. `LeftStickAnswer` and `LeftStickDirection` are gone (`StickPushes`,
  `StickMovesAlready`).
- **Launcher: Set up buttons keeps the controller's sticks**: a layout it saved had no right stick. One pressed for the
  directions changes places with the left. That the left stick already moves a direction is said in its row.
- **`GamepadMappingFolders`** (`gamepads.h`): the folders a game gives `AddGamepadMappings`, the launcher's among them. A
  game that doesn't call them plays a controller set up in the launcher as if it had not been.
- **The frame time graph** (`src/frame_time.h`): how long this machine works on each frame, as bars against the time the
  game's own screen gives one, green through yellow to red at the line where frames begin to drop. The bars, the words
  and the whole panel, drawn on a port's own pixels; the port measures the time. See `docs/USING.md`.
- **Launcher: a red close button at the top right, always**: it was there only while the window said it was full screen,
  which it does not in Steam's game mode, so a player with a gamepad alone could not close the launcher. With a gamepad:
  Right along the tabs (Tabs layout), or Up from the top of the sidebar or a page (Sidebar layout, whose Close the
  launcher button at the foot is gone). Right from inside a page never lands on it. In a narrow window the tabs sit closer
  together, so that they end before it.
- **Launcher: two of a collection's games may share a program** (`CollectionGame::exe`), one started with other arguments (a
  mod that is only features of its game, say): the one with no file of its own is given the other's as the launcher
  opens, if its own check takes it.
- **A page's commands first** (`MenuPage::commandsFirst`): a page may have its commands above its Speed, Mute and
  Reset all rows, so a Training mode page's Start is its first row.
- **Catalog entries** (`launcher/catalog/`): a game's catalog entry, `games/<id>/game.toml` (its title, when it came
  out, who made it, its board, genre, players, screen and controls), the fixed words those may use (`vocab.toml`) and
  `check_manifest.py`, which a project runs in its checks. Nothing reads the entries yet; they are for the launcher's
  catalog and filters to come. See `launcher/catalog/README.md`.
- **Launcher: a collection's games have their earlier saves and settings back** (`src/folders.h` `CollectionGameFolder`,
  `launcher/src/app.cpp`): since the games' folders are kept in the collection's own (bbad448), the ones from before were
  looked for in the wrong place (SDL_GetPrefPath's path ends in a slash) and never moved in, so every game began anew.
  They are moved in now, and where the game has a new folder already the two are made one, nothing written over: a game
  not played since has its earlier settings back, a played one keeps its own and gets the saves it has not got. Of a
  file both have, the other is kept in `earlier/` in the game's folder.
- **Sliders** (`MenuFeature::slider`, settings.h's `kFeatureSlider`): a feature that is a choice may be drawn as a slider,
  in the menu (a track filled up to its knob, the value before it; a click on the track puts the knob there) and on the
  launcher's Features page (dragged, or moved with Left and Right, which then stay on it rather than going to the
  sidebar). Its first choice, the usual one, is at the right end, so a Volume whose usual setting is 100% can be one.
  Left goes on to the later choices and Right back, stopping at the ends; Confirm leaves it as it is.
- **Launcher: a settings file it may not look at no longer ends it as it starts** (`launcher/src/app.cpp`): on Android, the
  files an app removed before left behind belong to that app, and asking whether one exists threw.
- Added Korean to the launcher and in-game menu, including Hangul in both menu layouts.
  Expanded Brazilian Portuguese and Spanish coverage for the library, controls, online play and settings.
  Fixed clipping that could leave an incomplete UTF-8 character at the end of a menu label.

- **Launcher: lighter per-frame Library rendering** (`src/settings.h`, `settings.cpp`, `launcher/src/app.h`, `app.cpp`):
  with the launcher drawing every vsync while focused (#197), large collections spent milliseconds per frame re-parsing
  `launcher.ini`, scanning every game for mod relationships, calling `steady_clock::now()` in `Slot::has_program()`, and
  emitting clipped tile geometry. `recomp::Ini` now indexes keys for O(1) lookup, `Slot` caches its mod base and
  children, `has_program()` stamps the clock once per frame, and `library_grid()` skips drawing off-screen tiles while
  keeping 1-row cover preloading.
- **Launcher: a Sound card folder made from a file** (`launcher/src/launcher.h` `FolderChoice::make_button`,
  `make_argument`, `make_folder`, `make_filter`, `make_detail`; `app.cpp` `choose_make_file`, `folder_make_start`,
  `folder_make_step`): a folder row (a custom soundtrack's) can have a second button that asks for a file of the
  player's (a game's CD, say) and starts the game unseen with `make_argument FILE FOLDER`, FOLDER in the game's
  folder. The row shows each line the game writes while it works (its output kept in `logs/make.log`), and when it
  ends with 0 the folder becomes the row's choice; otherwise the row says the game's last line, why not. Not on
  Android. First use: neogecomp's "From a Neo Geo CD…", a game's arranged soundtrack read from the player's disc.
- **Controllers: a lever read as the left stick** (`launcher/src/bindings.h` `LeftStickAnswer`): an arcade stick in its
  PC or analog mode sends its lever as the left stick, and the Controllers page heard nothing when it was pushed for
  Up, Down, Left or Right, so those never set. Pushed the way the direction waiting goes, it now ends the wait with a
  note (the left stick moves it already; Set up buttons makes a lever the d-pad); pushed another way, it says the
  stick can't be given to an action and keeps waiting. A port's own Controls page asks the same.
- **Launcher: matches on this network** (`launcher/src/online.h`: `LanBeacon`, `LanListener`): a host's game says what
  it is hosting by a UDP broadcast (port 7846) every second while it waits, and the Online page lists those matches
  under On this network, each joined straight at its address: no online service and no internet needed (cps2recomp
  #751). The page's join box takes the host's address as well as a code, asking the game there what it hosts. A port's
  game sends `lan_words` through a `LanBeacon` and answers a `kLanAsk` at its game's port with the same words.
- **Launcher: sort by Date added** (`launcher/src/launcher.h`, `app.cpp`): `CollectionGame::added` ("YYYY-MM-DD", the day
  the game went into the port) gives the sidebar's Sort a **Date added** choice (`[games] sort=added`) and the Library's
  Filter & Sort a **Date added** pill (`library_sort=added`), the newest first, pressed again the oldest first; games
  with no date last.
- **Launcher: Big Picture shows the game playing** (`src/preview_frames.h`, `launcher/src/preview.cpp`,
  `launcher/src/clips.cpp`): a collection that gives `Collection::preview_argument` has the game shown run unseen and
  unheard in its attract show half a second after it is chosen, its frames sent down the program's output and drawn in
  place of the still picture (no controls, nothing saved; ended when another game is chosen, a game is played or Big
  Picture is left; `[big_picture] live=0` turns it off). With `Collection::clip_argument` the Tools tab gets Videos for
  Big Picture: half a minute of each game's show made once (`big-picture.clip` in its folder, JPEG frames, about 15 MB),
  played the moment the game is chosen, before the live one would start.
- **Launcher: Big Picture** (`launcher/src/big_picture.cpp`; a collection's): the games alone, full screen, for a TV or
  a cabinet, with a stick and buttons alone. One row of games: left and right choose one, up and down (or B, or player
  1's Button 2) its version, A, Start, Enter, player 1's Button 1 or a click plays it; Esc, Back or Guide go to the
  launcher's pages. On a screen wider than tall the game's picture is at the right at its own shape, its title, name
  and versions at the left; taller than wide (a cabinet's monitor on its side) the picture is across the top. The
  picture is the game's last screen (`picture.png`), else its newest screenshot, else its title screen
  (`Collection::title_picture`). The mouse pointer is hidden. Opened from the Big Picture button at the top right, the
  Start up card's Open in Big Picture (`[launcher] big_picture`) or `--big-picture`; the game shown is kept
  (`[big_picture] game`), the version chosen is the Library's (`[games] version.<id>`).
- **Esc quits a game started from Big Picture** (`menu_sdl.h` `EscQuits`, `RECOMP_ESC_QUITS`): the launcher sets it for
  the games it starts from Big Picture, and a port asks it before `MenuKey`: Esc with the menu closed quits back to Big
  Picture. F1, Tab, Guide, Start and Back together and the player's own menu button still open the menu.
- **Launcher: Tate/Yoko filter** (`CollectionGame::orientation`): a collection whose games say how their monitor stood
  ("Tate", on its side, or "Yoko") has a Screen choice on the Games page and a SCREEN row of pills in the Library's
  Filter & Sort, as the hardware has, kept in `launcher.ini` (`[games] orientation`).
- **Open the menu from any key or button** (`launcher/src/bindings.h` `kMenuAction`, `MenuActionHeld`): an action a
  port puts in its table before Quit to launcher, given a key or button on the Controllers page (nothing until then):
  it opens and closes the in-game menu besides Esc, F1 and the gamepad's, for an arcade cabinet's spare button.
- **Hide the mouse pointer** (Controllers page; `[launcher] hide_pointer`, `RECOMP_HIDE_POINTER`; `idle_cursor.h`):
  in the games the pointer stays hidden even when the mouse moves, shown only while the in-game menu is open (or
  whatever else the port keeps it for). Off, as before: hidden after two seconds still.
- **Launcher: covers kept as JPEGs**: a cover that is a JPEG (some in libretro's thumbnails are, though named .png: Akai
  Katana's in MAME's) is downloaded and made a PNG, which the tiles and the games' Side art read; it was skipped as not a
  PNG, and the tile showed the title screen. A cover named by its whole address may end in .jpg or .jpeg (one from
  another site than libretro's). stb_image's JPEG reader, fetched as the launcher is built.
- **Launcher: no flicker on a variable refresh screen** (VRR, FreeSync, G-Sync): in front, the launcher draws every
  vsync, moving or not. It rested between events (four frames a second with the mouse still), so the screen fell to its
  lowest rate when the mouse stopped and jumped back up when it moved, and flickered with each change. It still rests
  behind a game, covered or hidden, and always on Android.
- **Shader settings while playing** (`src/shader_params.h`): the preset drawing now's own settings (its
  `#pragma parameter`s: scanline strength, mask, curve and the rest) as rows of the in-game menu's Shader settings page,
  under Display, changed live and kept for each preset in `settings.ini` (`[shader settings: <preset>]`). The port
  reads them from librashader and sets them in its chain; `docs/USING.md` says how.
- **Launcher: Controllers > Set for lists a game's versions and mods too**: only the main games were there, so a version
  (Guwange Blue Label in spelunkomp) always had every game's autofire, with no way to turn it off for it alone.
- **Launcher: a collection keeps its games' folders inside its own** (`<collection>/Games/<game>`): the system's
  folder (Application Support on macOS) holds one folder for the whole collection, not one for each of its games. A
  game's folder from before is moved in the first time the launcher opens; one that can't be moved is used where it
  is. And a game never played gets no folder: its first settings are kept when it is first played or set up.
- **Save states without the menu** (`bindings.h`'s `kStateActions`, `StatePresses`): Save state, Load state and the
  slot before or after as actions a port's table has before Quit to launcher, so a player can give them a gamepad
  button (nothing has them on a gamepad until chosen) and practise without opening the menu. The port shows
  `Menu::SlotLine` when the slot changes.
- **What a slot holds** (`src/state_slots.h`, `MenuConfig::slotInfo`, `MenuSlotInfo`): when a state was saved, where in
  the game (the port's words) and a small picture of the screen, kept beside the state (`state3.bin.info`,
  `state3.bin.thumb`; the state's own file is untouched). The menu says it with Save state, Load state and Slot, the
  picture in the pane beside the rows, so a player knows a slot without loading it. A state saved before shows when.
- **The right face button can confirm** (`menu_buttons.h`'s `MenuConfirmEastFromEnvironment`; the Controllers page's
  "Right face button confirms", `[launcher] menu_confirm = east`, `RECOMP_MENU_CONFIRM`): for a player used to
  Nintendo's games, the right button chooses and the bottom one goes back, in the launcher and the in-game menu, whose
  hint line names them so.
- **Launcher, portable mode: a `roms` folder that travels with it**: a `roms` folder beside the launcher (and the
  folders in it) is looked in at start for each game that has no file that works, as Look in a folder does. In
  portable mode a file inside the launcher's folder is kept in launcher.ini as a path from that folder
  (`rom=roms/mushisam.zip`), so the whole folder can go to another drive or computer and the games still find their
  sets. Nothing already in launcher.ini is rewritten: a path kept before stays as it is, and a game whose file works is
  never given another.
- **Quit to launcher** (`bindings.h`'s `kQuitAction`, `QuitHeld`, `QuitPress`): an action every port's table ends with,
  a key or button that quits the game at once and brings the launcher back. The Controllers page lists it with the
  rest; nothing has it until a player chooses one.
- **The mouse pointer hides while it is still** (`src/idle_cursor.h`): in the game it goes after two seconds without
  moving and comes back as soon as the mouse moves, clicks or scrolls; it stays while the in-game menu is open.
  `IdleCursor` is the rule alone, with the time given; `recomp::sdl::IdleMouse` is it on SDL 3 (`Event` for every event,
  `Frame(keep)` once a frame). A touch screen's taps never bring it back. A port without it changes nothing.
- **Covers for the games themselves** (`src/game_covers.h`, `recomp::covers`): the launcher tells each game it starts
  which covers it has (`RECOMP_COVERS`: the player's own, or the one chosen and then the other downloaded ones; a mod
  or a version its game's), so a port can show them beside the picture, as its Side art. `Given()` is the files that are
  there, the one the Library shows first; `Halve` makes a picture half as large, for one shown much smaller than it is.
  A port without it changes nothing.
- **Launcher: messages from the maintainer** (`messages.h`, `LAUNCHER_MESSAGES_URL`, `tools/message.py`): a word to the
  players of every port, or of some ports, systems or older versions only, in a strip like the new version's, with an
  optional link. Dismiss closes it until the launcher is next opened; with "Do not show again" ticked, for good, that
  message alone. Read from one file on this repository's `messages` branch when the launcher opens (the updates' switch
  turns both off), so a message needs no release. Ports of other maintainers show none unless they name a file of their own.

- **Launcher (Windows): no console window behind the game**: a game built as a console program (Soulcalibur II) opened
  an empty console window, and closing that ended the game, which the launcher then called a crash ("stopped with code
  -1073741510"). The window no longer opens, and a game ended from outside that way counts as quit.
- **Launcher: the library's tiles laid out anew**: the name under the picture (larger, 18), then "Series: …" for a game
  in a series, then how it stands at the foot when there is more to say than Ready (playing, checking, no ROM set, the
  version or mod it starts). A folded tile's versions and mods are two badges of their own at the picture's top left.
  The star at the top right is a button: a click makes the game a favourite, or no longer one (an outline when it is
  not one). The star is drawn on its disc's centre.
- **Launcher: one mark on the top bar's tab**: the tab the arrow keys or a gamepad are on was drawn with two outlines
  (Dear ImGui's nav cursor round the whole tab, and the launcher's own round its label) besides the open tab's
  underline. Both outlines are gone; the underline is the tab bar's one mark, as it is with the mouse.
- **Launcher waiting room: click a game you both have to select it for Invite** (`ui::Piece::clickable`,
  `ui::pieces`): in a collection's Waiting Room, clicking any game name you and another player have in common under
  their entry selects that game in the Invite to dropdown, so you can invite them straight away without hunting
  through the dropdown.

- **Launcher: an invitation says its set; Invite joins theirs** (`Invitation::set`, `Invitations`): a service that
  says an invitation's `set` (cps2recomp's online/: the host's Set format, "Casual", "FT3"...) has it shown, "Ann
  invites you to a first-to-3 set of Super Turbo" or "... a casual match of ...". Invite on a player who has already
  invited you to the same game, not yet answered, joins their match instead of hosting a second one: before, both
  hosted and each waited for the other. (Invitations sent at the same moment, before either launcher has seen the
  other's, the service puts together.)

- **Launcher: each waiting room player's ping** (asked on Discord, 2026-12-10: see everyone's ping, as Fightcade
  does): a service that says `ping` with a waiting room player (cps2recomp's online/, as for a lobby's match: its
  guess from how far apart the two are) has "Ping ~N ms" shown beside their flag. A service without it shows nothing
  new.

- **Launcher: Set up buttons by the hardware's names** (`Description::pad_setup_buttons`, `PadAskOrder`,
  `PadCapture::Ask` and `asking`): a port can have the Controllers page's Set up buttons ask for its board's own
  buttons right after the directions (a Neo Geo's A, B, C, D, not South, East, West, North), each kept as the gamepad
  button its usual layout gives it, so an arcade stick with unlabelled buttons is set up as the board names them. The
  steps it does not name follow by their usual names. Ports that leave it empty ask as before.

- **Launcher: a default for Pictures** (`Collection::default_pictures`, `Ini::has`): the Pictures choice a collection
  starts with when launcher.ini has no `[games] pictures` key ("cover"); a player's own choice, Last screen included,
  is kept. Ports that leave it unset behave as before.

- **Launcher: one online match at a time** (a tester report, 2026-12-09: players hosted two games hoping someone would
  join either, and the second could never be reached): in a collection, Host is off while another game is hosting or
  playing a match it joined, saying which and pointing to Arcade while waiting; a refused Join says so at the top of the
  Online page. Watching is not counted.

- **Button panel: a layout** (`button_panel.h`): `ButtonSetup::Start` takes an optional `PanelLayout{columns, rows}`
  for the buttons' slots; the default (3 x 2, a six-button stick) draws exactly as before, `{4, 1}` is one row of four
  (a Neo Geo panel's A B C D) in the width the three took.

- **Launcher: whose a setting is** (the user's pick of four designs, 2026-12-08: "the ui could be a bit more explicit
  with the global/individual game settings"): a collection's Library pane puts what is the game's own (Favorite, Cover,
  its own switches, ROM set, board and more) in an amber THIS GAME ONLY box, and the switches every game shares
  (`Toggle::global`: Full screen, Widescreen) in an EVERY GAME box that says "Changes all N games." with a link to
  Settings. The Settings page (Tabs layout) opens with a "For every game" banner. A port's launcher of one game is
  unchanged.

- **ROM sets in .rar** (`archive.h`; a tester's request, 2026-12-08): RAR 2.9-4 and RAR 5, solid or not, read with
  libarchive's own readers (BSD-2; `archive.cmake` downloads 3.8.9, checked by its SHA-256, and builds its library
  alone; `-DRECOMP_ARCHIVE_RAR=OFF` leaves it out). `ArchiveEndings`/`ArchivePaths` add `.rar`, after `.zip` and
  `.7z`. libarchive does not give a rar's CRC32s, so `Open` unpacks each file once to work them out (a file that does
  not unpack, an encrypted one say, has none); a solid rar's files are kept as `Read` passes them, until `Forget`.
  Encrypted names and rars in parts are not read. Tested on archives from libarchive's own tests (`tests/archives/rar*`).

- **Launcher: rests at all** (found measuring a Steam Deck, 2026-12-08): the update banner set its hidden slide to 0
  every frame, and `ui::set_value` counted every set as a change to draw, so the launcher never rested: on its own page
  and behind a running game it drew at the screen's rate (90 a second on a Deck OLED, about a tenth of a CPU core).
  `set_value` now asks for frames only when the value changes. Idle on the Deck: 10% of a core → 3%.
- **Launcher: rests while a game runs and on the Controllers page** (a player's report, 2026-12-08: a third of the
  GPU): a running game no longer keeps the launcher behind it drawing every frame (`App::busy`; the game's end still
  wakes it at once), and the Controllers page with a gamepad connected redraws on the gamepad's own events instead of
  every frame. Both drew at the screen's refresh rate for as long as they lasted.
- **Launcher: sets in the folders of a folder** (a player's request, 2026-12-08): Look in a folder (and a folder
  dropped on the window) looks in the folders inside it too, three levels down and up to 500 folders, so sets sorted
  into CPS1, CPS2, CPS2 HACKS... are all found from the one folder above them (`folders.h`, `FoldersWithin`). A
  game's own set anywhere comes before its parent's; the nearer folder first.
- **Set up buttons in the game** (`button_panel.h`; players with unlabelled sticks, 2026-12-07): a port's menu command
  draws an arcade panel in the menu's own look (`menu_look.h`: its window and CRT looks, its font; arrow keys for the
  lever, LP MP HP over LK MK HK, Coin and Start) over the stopped game and lights each button in turn;
  the player presses the one on their own stick they want for it, so a stick is set up by where its buttons are, not by
  what a gamepad calls them. The directions are asked for first, a gamepad's too (its left stick always moves, and
  pushed the way asked keeps that direction as it was). The mouse: Back, a right click or a click off the card leaves;
  Keep and Again in the test; a key clicked sets that one alone. Then a test lights what is pressed; Start
  keeps, Coin goes again, Esc, Guide or Start+Select leaves with nothing changed. `ApplyButtonSetup` puts it into the port's bindings
  (another action that had a button loses it). The launcher takes up what a game left in its settings.ini when it ends
  (`bindings_after_game`), and in a collection gives every game that shares the layout the same.
- **Launcher: a cover from another repository**: a cover's name may be its whole address (`https://…/Named_Boxarts/Dolphin
  Blue`), for a game whose art is in another thumbnail repository than the rest of its collection's (naomicomp's
  Atomiswave games); the file's name is encoded as any other's.
- **Launcher: a choice of covers** (a player's ask, 2026-12-07): a game's `CollectionGame::cover_name` may name several
  covers apart by `||`; each is downloaded (`covers/downloaded/<id>.png`, `<id>-2.png`..), and the game's pane in the
  Library has **Cover** with < and > through them while Pictures > Cover shows (`[covers] <id>`, from 1). The player's
  own cover still wins, with no choice.
- **Launcher: opens larger on a large screen**: three quarters of the screen's usable room where that is more than its
  980 x 660 (a 4K screen at 100%, as macOS gives it, had a small window in a corner), its shape kept. `--size` and the
  pictures for a test are as before.

- **Launcher: covers** (a player's ask, 2026-12-07): **Filter & Sort > Pictures > Cover** (`[games] pictures=cover`)
  makes the Library's tiles tall (2:3) with each game's cover. A cover is the player's own PNG in the `covers` folder
  of the player's folder, named after the game's id (the folder's `games.txt` lists them), or one the launcher downloads
  into `covers/downloaded/` from where the port says (`Collection::covers_url` and `covers_from`, a game's
  `CollectionGame::cover_name`; no key, nothing shipped): by itself the first time in a run the Library shows covers,
  and from the Tools tab's **Covers** card (Shift+Download fetches them again). The player's own is never fetched over;
  a mod or a version shows its game's; a cover much wider than 2:3, and a game with none (its title or last screen),
  is shown whole on itself blurred.
- **Launcher: search in long dropdowns** (a player's ask, 2026-12-07): a list of more than 12 (a collection's games,
  the countries) opens with a Search field at its top, typed in at once from a mouse or keyboard (a gamepad starts on
  the list). Every word typed must be in the name, letters and digits only, or in its words' first letters (`sfa3`,
  `ssf2t`, `xmvsf`); Enter takes the first left. The list opens wider than a narrow box, for long names.
- **Launcher, the Online page: Host a match and Invite to list the games A to Z**, not in the sidebar's series order.
- **Launcher: favourite games** (a player's asks, 2026-12-07): **Favorite** in a game's pane in the Library (a star on its
  tile), and a **Favorites** pill in Filter & Sort. Kept in launcher.ini, `[games] favorites` (ids).
- **Launcher, Start up's Start a game: Random game and Random favorite**: another game each time the launcher opens,
  of those whose set is found, or of the favourites (any game while none is).
- **Launcher: Shut down in the top bar** while Restart and shut down is on: at its right end, reached from the tabs,
  two presses as on the Start up card.
- **Launcher: Refresh the lists** on the Online page's You card (`[online] refresh`: Off, 3, 5 or 10 seconds). Off keeps
  the matches and the waiting room's players as shown until **Refresh** above them is pressed; the room is still checked
  in at every 10 seconds so as not to be let go, and invitations still come.
- **Launcher, a collection's Controllers page: Set for every game, or one game's own** (`[games] own_controls`): a
  game with its own (Description::controller_features: autofire, say) is left out of the rows for every game and of
  what another game's menu changes.
- **Own shaders: a RetroArch pack from wherever it is put** (`shaders::Resolve`): a preset whose passes and pictures
  aren't where its paths say (made to go in RetroArch's `shaders_slang`, as Retro Crisis' are, and #referencing others
  that are too) has them found by their paths' ends in the shaders folders and the port's own, and a copy with every
  path in full, in the system's temporary folder, is the one drawn. Ports call it on the preset file before librashader.
- **Launcher: each open match's ping in the lobby** (`OpenMatch::ping`): a service that sends `"ping"` with a lobby entry
  has ". Ping ~N ms" on the match's line, on the Online page and a game's Online card.
- **Launcher, Tabs layout: a mod's or a version's own page opens** (its file, its custom soundtrack's folder, its board's
  settings): with its game set up too, the pane's button to it did nothing.
- **Launcher: a close button while full screen** (the window has none of its own then): an × at the right end of the Tabs
  layout's top bar, reached from the tabs with a gamepad, and Close the launcher at the foot of the Sidebar layout.
- **The games' menu: Restart and Shut down the computer in red words**, as Quit game and Reset all options are, with no
  red fill.
- **Full screen as a borderless window** (`borderless.h`, sf3comp's made shared): the Display page's **Full screen as**
  (`display_borderless`: Full screen, Borderless window). `BorderlessWindow` covers the screen with an edgeless window
  for what needs the game in a window (NVIDIA RTX HDR, overlays, recorders, switching windows at once) and puts the
  window back where it was; `IsFullScreen` knows either way; `Go` goes full screen and back the way chosen, with an
  `exclusive` hook for an arcade monitor's mode. Works on SDL 3 and on SDL 2 (src/sdl2). Each port wires it in.
- **Launcher: a Start up card**, for a computer that does nothing but play, from a pad alone (startup.h): **Open with the
  computer** (Windows' Run key, a macOS LaunchAgent, a Linux autostart entry; made again with the program's path when it
  moves), **Launcher full screen**, **Start a game** (one of a collection's, or a port's one game) full screen as soon as
  the launcher opens, quitting it back to the launcher; and **Restart and shut down**: red Restart and Shut down buttons
  there, and the same rows on a new last tab of the games' menu, **System** (`MenuRow::Restart`, `MenuRow::Shutdown`,
  `layout::kTabSystem`), each wanting a second press. The menu shows them only when the launcher names the file to ask in
  (`RECOMP_POWER_FILE`); a second press writes the request and quits the game the usual way, and the launcher then restarts
  or shuts down the computer. No port needs any change of its own: a re-sync is all.
- **Launcher: Card size** (the Tabs layout's game grid, Filter & Sort): Small (the tiles as they were), Medium or Large
  (`[games] card_size`); a Large tile takes a column alone where two would not fit.
- **Akishop PS360+ arcade sticks on Windows**: SDL's own layout for the board has no left stick (with the lever set to it,
  only the buttons worked) and gives Down as Down and Right. `AddGamepadMappings` adds a corrected one; a layout the
  player set up is used before it, so one saved wrong before needs Reset to default.
- **Waiting room: a player whose launcher is minimized stays in it**, and hears invitations: the check-ins stopped with the
  drawing, and the others no longer saw them. A check-in that fails is tried again after 3 seconds, not 10.
  A player's first check-in has their name: without it they weren't shown until the next, 3 to 10 seconds later.
- **The waiting room shows each player's version**, and the players on another version too, last, with Invite off and why.
  They were not shown at all. The service says them apart (`others`), so an older launcher still shows only its own version's.
- **A Tools tab** (the Tabs layout, a collection): what was in the Library's Tools drawer (the tools, Find your games, Your
  files), which is gone, and two lists over every game, or the one chosen. **Saved scenes** (`Collection::scene_viewer`):
  each scene, clip and whole stage with its picture, opened in the viewer in the browser. **Replays**
  (`Collection::replays`, `replay_argument`): each match kept, its game started with it. A port that gives neither has the
  tab with the rest.
- **`src/scene_page.h`**: the scenes a game saved, listed, and the viewer's page written with one inside it (a page opened
  from the disk can read no other file). For the launcher, and a game's own menu.
- **Set up buttons: arcade sticks whose directions stopped working**: a lever said to rest at its far end until it is first
  moved had its directions missed or saved wrong (only the buttons worked); and the saved layout keeps both the d-pad and
  the left stick, whichever the directions were pressed on, so a stick whose lever goes back to its other mode still moves.
  A layout saved before needs Set up once more.
- **A mod's "Get the patch" link has a line of its own** in its game's pane: the Version list's title was drawn over it.
- **Launcher: a game file's versions to choose from**: a port's check may say which versions of the game the file can be
  played as (`FileCheck::versions`: the regions of an arcade set found with it, say). With two or more, the game's pane and
  its file card have a list of them (`Description::file_versions` heads it); the one chosen is kept in launcher.ini beside
  the file (`<file_key>_version`) and given to the port as `Launch::file_version`. Choosing another file forgets it.
- **Launcher (Tabs): a new version in a banner under the tabs**: a pink strip on every page, with Update and What's new, the
  download's progress, and why an update failed. It takes the place of the Library's Update drawer opening by itself and
  of the cards on the Online and Features pages, which players didn't notice. The Sidebar layout is as before.
- **Title screens as the Library's pictures**: with `Collection::title_picture` (a picture each game makes in its saves
  folder, "side-art/title.png") Filter & Sort has Pictures: Last screen (as before) or Title screen, which shows a game's
  title on its tile in place of its last screen or screenshot, whole, where it has been made. Nothing is overwritten.
- **Filter & Sort: Hardware in a row of its own, and Reset filters**: the boards' pills are under the search, above Series,
  not beside it; Reset filters turns every filter off and empties the search (the sort and Versions as tiles stay).
- **A game's versions and mods folded into its Library tile** (#140): `CollectionGame::version_of` names the game an
  official revision or region is another version of (listed with it as a mod is); `mod_author` and `mod_url` name a
  mod's maker and the page its patch is had from. In the Library tab a game's versions and mods no longer have tiles
  of their own: its tile says how many ("+1 version · +2 mods") and plays the one chosen in its pane's Version list
  (the game, then its versions, then its mods; kept in launcher.ini as `[games] version.<id>`). The search finds a
  version or mod by name (or a mod by its maker) and shows its game's tile playing it. Filter & Sort gains Has mods
  (only the games with one) and Versions as tiles (a tile each, as before). The sidebar names a version's row by
  what its name has past its game's ("Ver 1.0").
- **The frame delay on macOS and Linux, and in a window** (`RefreshClock`): the screen's refreshes are now followed on
  macOS (a CVDisplayLink of the window's display, CoreVideo opened as the program runs) and on Linux and the Steam Deck
  (the DRM device's vertical blank, which needs no DRM master), as on Windows. So with VSync on, each frame's controls
  are read as late before the refresh that shows it as the work allows there too. On macOS and Linux it runs in a
  window as well: each refresh is counted early by the compositor's lead (`RefreshClock::Lead`: macOS 5 ms, measured;
  Linux 3 ms, not measured yet; `RECOMP_SCREEN_LEAD_MS` sets it), and the vsync log line says it. Windows stays full
  screen only. Android and the web have no clock, as before.
- **ROM sets in .7z as well as .zip** (`archive.h`, built by `archive.cmake` as `recomp_archive`): one reader of a
  set's archive for every port, instead of each port's own zip code. A .zip stored, deflated or LZMA, zip64 too; a
  .7z solid or not, LZMA, LZMA2, PPMd, with its filters (the LZMA SDK's decoder, public domain, in `src/lzma/`). The
  kind comes from the file's first bytes; entries carry their CRC32, so a set's files are found by checksum without
  unpacking; `OpenFile` reads one a piece at a time (a disc's track in a zip, never held whole); `ArchivePaths` gives `<name>.zip` and `<name>.7z` to look for beside a set. Tested on archives of both
  kinds made by Python's zipfile and 7-Zip (`tests/archives/`).
- **An arcade monitor for a picture sent interlaced** (`ArcadeBoard::interlaced`, `SwitchresMake`'s `interlaced`): a
  board or console whose picture is 480i on a television (an Xbox's 640 x 480) has Switchres make an interlaced mode
  of its lines on a CRT of 15 kHz, at the fields' rate; every other board's mode stays never interlaced. The CRT
  output's description says so. Soulcalibur II's.
- **The arcade monitor on SDL 2** (for Bonkers, which has not moved to SDL 3): `src/sdl2/` holds SDL 3's calls that
  `arcade_sdl.h` and `arcade_screen.cpp` make (displays, listed modes, full screen in a mode, the clock) over SDL 2's. A port
  with SDL 2 puts `recomp-common/sdl2` first on its include path and compiles the arcade files as they are; a port with SDL 3 is
  as before. SDL 2 lists whole hertz only, so without Switchres (Windows) a listed mode can be at most the nearest hertz.
- **An arcade monitor for a picture that changes while playing** (`ArcadeScreen::SetBoard`, `ArcadeModeOutdated`): a
  console's video mode changes its lines, or its rate with its dot clock, after the window is made. The port says so,
  and full screen on an arcade mode no longer the picture's has its mode made again (Switchres's at the new rate, or
  the screen's listed one) with the choices the window was given; otherwise the new picture is kept for the modes
  made from then, the frame delay and the log. For the Saturn ports.
- **Clear keyboard** (Controllers page, Buttons): one click leaves every key of the player shown Not set, their
  gamepad as it is, so a player on a gamepad who types in the chat or the lobby throws no punches doing it.
- **Send a log** (`launcher/src/report.h`): a card on a port's Game page, and on each game's page in a collection, with
  Copy (the version, the system, settings.ini and the last 150 lines of each of the last three runs, ready to paste in
  Discord or an issue) and Save (all of it, as a .txt in Downloads, shown in Finder or Explorer). The home folder is
  written as `~` in both. The launcher now keeps the two runs before the last (`logs/game.1.log`, `game.2.log`), so
  starting the game again to show the problem no longer writes over the run it happened in.
- **A Tool can be a job done for every game** (`Tool::each_game`, `at_once`, `none_code`): its button starts each
  game whose file is set up as Play does, with those arguments after its own, a few at a time; the row counts the
  games done, names those running, shows a bar and Stop (no more started), and says at the end how many were done
  and how many could not be (each one's logs/tool.log). Spelunkomp's Make side art.
- **Library tab with a gamepad** (`Layout::Tabs`): A (or Enter) on a game's tile takes the ring to its pane's Play
  button (Choose ROM set… for a game not set up), so the pane's switches and buttons can be reached; B from the pane
  goes back to the tile, and B again to the tabs. A mouse click on a tile still picks it, and a second click plays.
- **Library tab on a phone** (`Layout::Tabs`): a phone held sideways (narrow and short) gets the grid beside the
  game's pane; the pane over the grid had taken the whole screen, leaving only the first game. Over the grid (an
  upright screen) the pane takes at most half the height. A finger's drag at the left of the screen scrolls the page
  again, not the sidebar the Tabs layout doesn't have.
- **The waiting room's games lists fold** (a collection's Online page): a player's list shows the games you both have,
  with a Show all N link that opens the whole list and Show fewer to fold it again; a list of 4 games or fewer is shown
  whole. One player with many games no longer pushes everyone under them down the page.
- **Android: the Controllers page's Menu button** says what opens the menu there (Start and Select, the touch controls'
  Menu button, the phone's Back key), not Esc and F1 on a keyboard.
- **A tab's page under a page with commands** (Training's Dummy) comes right after those commands, not after every option.
- **The tabbed menu's Slot**: Confirm takes it up, then Left and Right go through the slots either way (a click on
  its left or right half too); it used to go forward only.
- **Tabs too many for the strip**: only whole tabs are drawn, with an arrow at an end that has more, never a name cut
  by the card's edge.
- **Library tab: links, search and filters, mods, one outline** (`Layout::Tabs`): above the grid, text links to the
  community (`Collection::community_url`, its button gone from the pane) and the code (new `Collection::repo_url`,
  `repo_title`), a search field (name, series, id; Esc empties it), and pills for genre (new
  `CollectionGame::genre`, last in the struct: set it with `c.games.back().genre = "Fighting"`) and series (those of
  two or more games), combinable with the board and "Only installed games" pills. Mods (`mod_of`) get tiles after
  their game's ("Mod of ..."), and are linked from their game's pane. A tile has one outline (ImGui's own is off), and a
  new version shows as a notice that leads to the update card on the Settings tab. New `ui::link`.

- **A CRT with one setting, nothing to install** (`arcade_sdl.h`, `arcade_screen.cpp`): Switchres now adds the mode it
  makes to the driver's list itself (`allow_hardware_refresh`), as GroovyMAME can, so CRT Emudriver needs no VMMaker
  modes; it aims at the chosen screen by its Windows name, and makes the board's own columns where a super resolution
  fails. The listed modes fall back from a super resolution to the board's own. Two features for a port's Arcade
  monitor page: *CRT output* (`kCrtOutputNames`, `CrtOutputDescription`, `CrtMode`, `CrtMonitorPreset`) and *CRT
  screen* (`kCrtScreenNames`, `CrtScreen`), whose Auto (`kAutoScreen`, `AutoDisplay`) finds the CRT by its desktop of
  576 lines or fewer.
- **The CRT picture's size and place** (`crt_picture.h`, `CrtGeometry`): set on the CRT itself, a test grid in place of
  the game, the d-pad moving it and the shoulders making it narrower or wider; Switchres's `h_size`, `h_shift` and
  `v_shift`, so the mode's own timings, never the picture scaled. Each change makes the mode again while it runs
  (`ArcadeScreen::SetGeometry`, `SwitchresAdjust`: a second or two), once the presses stop. Kept for the machine in
  recomp's own folder (`LoadCrtGeometry`, `SaveCrtGeometry`: `crt.ini`), so every port and game shares it.
- **Set up buttons** (`pad_setup.h`, the Controllers page): a row for each connected controller walks the player through
  Up, Down, Left, Right and then the buttons, hearing the controller's raw joystick events (a button, a hat, an axis
  moved past a threshold from where it rested; a trigger resting at its far end is no press). Space or ten seconds
  with nothing pressed skips a step, Esc cancels, and the launcher's own gamepad navigation is paused meanwhile.
  The mapping is used at once and kept in the launcher folder's `gamecontrollerdb.txt` (the line for that controller
  on that system replaced, every other line kept), which launcher and games read before the generic guess, so it
  wins in both. **Reset to default** removes the line. For arcade encoders in DirectInput mode, whose buttons come in
  any order. `GenericPadMapping` is `MapUnknownJoystick`'s guess, given out.
- **A frame delay with VSync on** (`arcade_screen.h`'s `Paced(..., vsync)`, `BoardStart`, `Handed`; `frame_delay.h`):
  on the board's clock, VSync on, full screen and the screen's refreshes known (Windows), each frame still goes up at
  the refresh it would without it, but starts (reads the controls) as late before that refresh as its work and a
  margin allow, instead of just after the frame before: up to most of a refresh of lag taken out, the board's rate
  kept. Only for a screen faster than the board (60 Hz and up; at 120 and 144 Hz less is taken out); a screen at the
  board's rate or slower, a variable refresh one, a window (whose compositor wants the picture earlier than the
  refresh, by a time the system doesn't say), Linux and macOS (no refresh clock) as before. `Handed` gives the refresh
  a frame goes up at, for a port's input lag readout. `RECOMP_FRAME_DELAY=0` turns the delay off.
- **The launcher on a Steam Deck in Game Mode**: started by Steam on Linux (`SteamGameId` or `SteamAppId` set), the
  launcher reads the Deck's own controller through Steam Input's pad, not SDL's HIDAPI driver for it, whose watchdog
  feature reports held the main thread about 8 ms every second or so (spelunkomp#18).
  `SDL_JOYSTICK_HIDAPI_STEAMDECK` set by hand wins.
- **Display switches for every game** (`Toggle::global`, `launcher.h`): a collection's launcher shows a switch marked
  global once, as a **Display** card on its Games page, and keeps it in `launcher.ini`'s `[video]` for every game,
  instead of on each game's page and in `[video.<id>]`. A game whose `arguments` never asks for the switch (no
  widescreen, say) is not affected. A port's launcher of one game is as before, and a switch not marked global stays
  the game's own. A collection that had them per game takes the value of the game played last that had one set (the
  latest `logs/game.log`), else the default, the first time. The launcher gives the game it starts `RECOMP_LAUNCHER_INI`
  (launcher.ini), `RECOMP_LAUNCHER_GLOBAL` (the global keys, comma separated) and `RECOMP_LAUNCHER_VIDEO` (the game's own
  section), so that a switch the game changes in its own menu is kept where the launcher reads it.
- **A chime for an invitation** (`chime.h`, `launcher::play_chime`): when a player in the waiting room invites this
  one, the launcher plays a short two-tone chime, made in code (no sound file), once for each invitation; not while the
  Sound card's Muted switch is on.
- **The Online page starts with the matches**: the community link (Discord) moved to the Games page (the Tabs layout:
  under the chosen game's buttons), and the hosting settings that are seldom changed (spectators, input delay, the
  arcade while waiting) to a card of their own at the bottom, after the join code and the player's own settings.
- The Tabs layout's game pictures: found in the game's saves folder, where the game writes them (`--saves`); they
  were looked for one folder up, so no tile ever showed one.
- **A port's icon** (`tools/make_icons.sh`, `src/icon.h`, docs/ICONS.md): one SVG made into every system's icon
  (PNGs, .icns, .ico, Android mipmaps, the PNG as bytes); the window's icon, `Description::icon_png` beside the name
  in the launcher's top bar, `MenuConfig::icon` at the left of the in-game menu's command row. docs/ICONS.md also
  says how the ports' icons are drawn, so they look like one family.
- **Hotkeys for the in-game menu's options** (`hotkey.h`, `MenuConfig::hotkey`, `kMenuHotkey`, `Menu::Step`): H or a
  gamepad's Y on an option's row asks for a key or button, which then steps the option while playing (Shift: back).
- **The tabbed menu on a stood-up or narrow picture**: its scale follows the width as well as the height, and the
  command row tightens (short words, less padding, Back as "<", smaller letters) until every item fits.
- **The Tabs layout** (`Description::layout`): the launcher in the in-game menu's look, its pages as tabs along the top and a
  collection's games as a grid of pictures, the chosen one's Play and switches beside it. `ui::set_menu_look`.
- **A launcher with only what is set before a game starts** (`Description::launcher_features_only`, `kFeatureLauncher`):
  the rest of a game's options are its in-game menu's alone. `board_category` puts a card of the board's own settings
  on each game's page, `controller_features` puts features on the Controllers page.
- **The tabbed menu** (`MenuConfig::tabs`, `MenuConfig::bar`, `layout::Tabbed`): a row of commands (Back, the port's,
  Resume), tabs under it and the tab's rows; the nine standard tabs, named and ordered the same in every port. Up and
  Down go through the rows, the tabs and the command row; `kMenuTabPrev`, `kMenuTabNext` and `kMenuDefault`
  (`MenuConfig::defaultValue`) are new buttons, given by `menu_sdl.h` to Q/E, the shoulder buttons, Delete and X.
  Reset game and Quit game want a second press. A window look (the description and choices beside the rows, clickable)
  and a CRT look (`SetCompact`: the board's own resolution, capitals, a solid bar), sharing the layout and the mouse.
  `MenuFont` for a port's own font in the window look. The page menu is unchanged where there are no tabs.

- **Which gamepad is which player's** (`bindings.h`: `[controllers]`, `PadIdentity`, `LoadPadChoices`, `AssignPads`):
  each gamepad on the Controllers page's Connected list has a choice, Automatic, Player 1 to the last, or Not used,
  kept in every game's `settings.ini`, and a held button shows on its row to tell two of the same gamepad apart. A game
  gives out its open gamepads with `AssignPads` (those chosen first, then the automatic ones in the order connected),
  so a Steam Deck's own controls can play nothing and two gamepads plugged into it play each other. With nothing
  chosen it is as before. The words are in Spanish and Portuguese.
- **The menu turned with the picture** (`menu_turn.h`; `sdl::MenuPlace::turn`, `ToMenu`): for a vertical game shown
  as the board sends it on a monitor turned on its side, a **Menu orientation** feature (Auto, the default: as the
  game's picture stands; Upright, as before; Top to the right, Upside down, Top to the left), the turn for it, the
  menu's picture turned onto the screen's, and the mouse and fingers mapped back through the turn. The words are in
  Spanish and Portuguese.
- **A note from the game's program** (`FeatureListNote`, `ParseFeatureListNote`; `settings.h`): a line `!note` and a few
  words after the features `--list-features` prints, about the program itself (a build with none of its game's code
  translated, which plays slower, say). The launcher shows it on the game's row of the Games page and under its Play.
  Older readers pass over it.
- **More save-state slots, the port's choice** (`MenuConfig::slots`, `RMenuConfig::slots`): the Slot row goes from 1
  to the number a port gives (9 unless it says), around both ways, and its description says the range. `SlotCount()`
  gives it to the host for its own slot keys.
- **A feature's choice kept by name** (`FeatureInfo::ids`, `numbered`; `settings.h`): a feature can give its choices
  stable names, so their list can be put in another order without a saved choice changing its meaning. It is kept as
  `[features] name_id = <id>` with the old number beside it (`name = N`, by the order `numbered` gives), and the
  menu's offered choices as `[menu] name_id` with their old numbers, so an older build reads the same choice and the
  same favourites. Reads prefer the name. `MigrateFeatures` makes an older file over once (the launcher does it as
  it reads a game's features; `SetFeature` does it too), and `--list-features` carries the ids as a seventh and eighth
  field, which older readers pass over. A feature without ids is kept by number, as before.
- **The player's own shader presets** (`own_shaders.h`): one shared `shaders/` folder in the launcher's own folder for
  every game (made by the launcher and given to the games in `RECOMP_SHADERS`; a game's own `shaders/` still works and
  comes first), every `.slangp` in it and its folders found, and the player's choice kept by name in `settings.ini`
  (`[shader] own`), not by place. A port names its Shader feature's Your own choice in `Description::own_shaders`, and
  the launcher draws **Your own preset** (the presets found, built anew as the folder changes; choosing one chooses Your
  own, for every game that has the feature) and the folder's row with its path and **Open shaders folder** (on
  Android, where no button can open it, the row says so). A game's menu changing it is the other games' choice too,
  as its features are. Updates never touch the folder (the update test checks). The words are in Spanish and
  Portuguese.
- **Fix: a feature's description stayed in English** on the Features page when a note followed it ("Only in …", "Not
  the same in every game yet"): it is now translated before the note is put after it.
- **A menu feature's choices built at run time**: a value past the end of a list that has become shorter is shown as
  its last choice, and Left goes back into the list (it stayed stuck before).
- **The menu button, the player's choice**: a Menu button row on the launcher's Controllers page (launcher.ini
  `[launcher] menu_button`, given to the games in `RECOMP_MENU_BUTTON`) chooses which of a gamepad's buttons open the
  in-game menu: Guide, left-stick click or Start+Select (as before, and recomp-common's own), Guide or Start+Select, or
  Start+Select only. Start and Select together always open it; Esc and F1 are unchanged. `sdl::MenuButton(button)`
  follows it (`sdl::MenuButton(button, choice)` for a given one; `menu_buttons.h`). A port starts its players on
  another with `RECOMP_MENU_BUTTON_DEFAULT` for its game and `LAUNCHER_MENU_BUTTON` for its launcher. The words are in
  Spanish and Portuguese.
- **A game's mods under its row** (`CollectionGame::mod_of`): a collection's game that is a mod of another (a
  community change of its ROM set) is listed under that game, whose sidebar row opens and closes like a series' row
  (launcher.ini `[games] mods_open`), so a game's mods don't fill the list. The mods move with their game, are listed
  after it on the Games page and its series' page ("A mod of …"), and going to a mod's page opens its game's row.
- **The arcade monitor's modes at the board's exact rate, and synced to the screen** (`arcade_screen.h`, from
  cps2recomp): Make the mode at the board's rate with a Monitor preset (Switchres 2.2.2, downloaded at build time by
  `switchres.cmake`, Windows), Keep the board's pace (off: the frames paced by the screen's refreshes in an arcade mode),
  and a frame delay where the screen's refreshes are known (Windows). `ArcadeScreen` puts it together for a port;
  `arcade_sdl.h` has the choices' words, and its `SetFullscreenMode` logs the mode chosen.
- **The Discord link for every launcher**: a game of its own (`Description::community_url`, title, detail and
  button, as `Collection` has them) shows it at the top of its Online page, or on the Game page under Play when it
  has none. The words "Join us on Discord", its line and "Open Discord" are in Spanish and Portuguese here, for
  every game.
- **Fix: the launcher hung on Windows with "Only the games you have" on** (a collection's Features page). Each
  game's row asked `shown()`, which read launcher.ini and looked for every game's program on the disk; the Features
  page asks it for every game of every feature, thousands of looks on the disk a frame. `hardware_chosen()` and
  `installed_only()` are now worked out once a frame, and `Slot::has_program()` looks on the disk at most every two
  seconds.
- **The Online page, reordered from players' feedback**: an optional link to where the players talk at the top
  (`Collection::community_url`, with its title, detail and button); the open matches, then Host a match, with the
  host's match choices in it (`Collection::online_host_features`: features of `online_features` shown under Host
  rather than under In a match); the waiting room with the player first, saying whether the others see them, ready
  to play; a **You** card at the bottom with the name, country, Let others invite me and the blocked players (the
  name stays at the top of Host a match until the launcher closes when the page was opened without one); Join with
  a code folded under it, for unlisted matches only. `feature_row` is one feature's row, as `feature_list` draws it.
- **A game's own online defaults**: `Online::spectators_default` (Allow spectators until the player switches it) and
  `Online::delay_default` (the Input delay row's, and what Host, Invite and Join pass until the player chooses: the
  delay is always passed now).
- **The lobby and the waiting room every 3 seconds** (10 while the launcher isn't the window in front; were 10 and 20).
- **A smaller font** (`text.h`): `kSmallFont`, 3x5 dots in a 4-dot cell (capitals, digits and ASCII's signs; small
  letters drawn as capitals), with `Canvas::SmallText` and `SmallTextWidth`, for a readout over the picture that must
  not cover it (cps2recomp's and sf3comp's input lag readout).
- **Input delay, each player's own** (`launcher::Online::delay_own`): Join passes `delay_argument` too, and the Online
  page's Input delay row says the delay is the player's own in every match, for a game whose machines each hold back
  their own controls by their own delay. Off: as before, the host's for everyone.
- **Windows: requests with WinHTTP, not a hidden curl.exe** (`launcher/src/winhttp_curl.h`). `run_program(curl_program(),
  …)` makes the request itself from curl's arguments (the ones the updates, the Online card and a game's online play
  use), as on Android, and starts the system's curl only for any other. A program that starts `curl.exe` with no
  window to fetch from the internet is what downloaders do: Windows Defender's machine learning flagged a port's game
  as `Program:Win32/Wacapew.A!ml`. The launcher (`launcher.cmake`) turns it on; a port that compiles
  `run_program.cpp` into its game turns it on there with `RECOMP_WINHTTP=1` and links `winhttp`. Proxies: the
  `HTTPS_PROXY`/`HTTP_PROXY` (an http one) that `UseSystemProxy` sets, else Windows' own and its automatic script;
  a SOCKS one is left to curl. CI's Windows job makes the requests against GitHub.
- **An arcade monitor** (`arcade_sdl.h`, SDL 3, header only): cps2recomp's full screen at the board's own resolution
  or a super resolution (the board's lines and 1920 columns or more; 240 lines where the card has none of fewer), at
  the refresh nearest the board's, and the screen to play on, for every arcade port. `ArcadeModeIndex` (the choice of
  mode, pure, tested on made-up lists of modes), `ChosenDisplay`, `SetFullscreenMode`, `CentreOnScreen`,
  `OnArcadeMode`, `ArcadeLines`, `ArcadeFollow`, and the features' words. See docs/USING.md.
- **Reset all options asks first**: choosing it shows "Reset all options: are you sure?" with **No** (chosen at
  first) and **Yes**; only Yes resets. Back, Left, No and closing the menu leave every option as it is. A tester reset
  their settings by accident, meaning Reset game, the row beside it. A page's name too wide for the panel (a screen of
  224 lines) is drawn in the small letters.
- `rsettings_set_preset` (settings_c.h): a preset chosen from C, as `SetPreset`, for a C port's Reset all options.
- **Pages from C** (`menu_c.h`): `RMenuPage` (a page's parent, its row's words, Speed and Mute at its top),
  `RMENU_ROW_PAGE` (a page's row on the first page) and `RMenuConfig::normalSpeed`, so a C port can have the standard
  layout. A config with none of them is as before.
- **The standard layout** (`menu_layout.h`, `recomp::layout`): `Standard()` lays out the first page and puts the
  standard pages where they belong, so every port's menu is the same: Online, Display, Game (Speed and Mute at its
  top, Board, Cheats and Sound under it), Stage; Alternative modes (Training mode under it, Dummy under that); the
  states; the other pages and the board's own rows; Reset all options, Reset game, Quit game, Resume. The pages'
  names as constants, and `Speeds()` (1/8 to 8x, Full in the middle) with `SpeedOf()`.
- **The menu's controls on SDL 3** (`menu_sdl.h`, `recomp::sdl`): the keys and buttons that open and close it
  (`MenuKey`, `MenuButton`, `MenuChord` for Start and Back together), its buttons held on the keyboard and every
  gamepad (`MenuHeld`, the left stick too), and the mouse's events made into `Menu::Mouse` (`MouseEvent`, given where
  the menu's picture is on the window; touches the system makes into mouse events are left alone).
- **Reset game and Reset all options rows** (`MenuRow::Reset`, `MenuRow::ResetOptions`; C `RMENU_ROW_RESET`,
  `RMENU_ROW_RESET_OPTIONS`): the same words in every port, beside Quit game. Choosing one returns `Chosen::Reset` or
  `Chosen::ResetOptions` for the host to carry out; Reset all options puts the speed back to full first. A row's
  `description` replaces the menu's own when the port has more to say.
- **The mouse in the in-game menu** (`Menu::Mouse`, C `rmenu_mouse`): the host passes where the mouse is, in the pixels of
  the picture it last drew the menu over, and what it did. Over a row chooses it; a left click does what Confirm does
  there; the right button is Back; the wheel is Up and Down. A click away from the rows does nothing. Hosts that pass
  nothing are as before.
- **Compact menu** (`Menu::SetCompact`, `rmenu_setCompact`): the rows in the small letters and close together, for a
  screen of few lines (an arcade monitor at 224 or 240 lines), where the usual rows, twice as large, run into each other
  and only a few fit. Off unless the host asks.
- **Each game's files on its page**: a collection's game page has a **This game's files** card (above its features):
  the game's own folder (settings, saves, save states, logs) and a **Show** button that opens it. The collection's
  Your files card on the Games page is as before (`App::folder_card` draws both).
- **Tools** (`Collection::tools`): files a collection ships beside its games (a page for the browser, say), each a row
  of a Tools card on the Games page whose button has the system open it. A row whose file is not there is not shown;
  none on Android.
- **A choice the player can't use is left out** (`Description::choice_shown`): as `feature_shown`, but for one of
  a feature's choices (one that needs a file the player may not have, say). The Features page's dropdown leaves it out
  unless it is the one chosen now.
- **Country flags in the waiting room**: **Your country** (under Let others invite me; none unless chosen,
  `[online] country`) is sent with the check-in as `country`, and a player whose service passes it back
  (`RoomPlayer::country`) has their flag and country beside their name. Every ISO country's flag, from flag-icons
  (MIT), in `launcher/flags.png` (made by `tools/flags.sh`); a port's service must keep and return `country` (an
  older one ignores it). Ports that give out a launcher include `launcher/flags-LICENSE.txt`. Needs SDL 3.4 for the
  pictures (a system SDL before it shows the country's name alone).
- **Input delay for hosting**: a port that gives `Online::delay_argument` has an **Input delay** choice (0 to 8 frames)
  under Host, which Host and Invite pass to the game once the player has chosen one (`[online] delay`). Other ports are
  as before.
- **Clear a game's file**: a game with a file chosen has a **Clear** button beside Choose… (on the Games list and the
  game's page), which forgets it (`launcher.ini`) and leaves the file where it is. Not while it is being checked or played.
- `tools/sync-common.sh` dates the copy's files now, not at the commit (a build noticed none of them changed: a link
  error, the new code not compiled), and lists the commits in `src/` and `launcher/` a sync brings since the last.
- **Watch a running match** (from liquidmetalxy-debug, #64): a port that gives `Online::watch_argument` and
  `spectators_argument` has an **Allow spectators** switch for hosting, and a lobby entry the service marks `watching`
  (a match under way whose host allows it) offers **Watch** in place of Join. Other ports are as before.
- **A folder of the games' files beside the launcher** (`Description::find_beside`, from Fileover, cps2recomp #208): a
  release that ships its games' files beside the launcher (a `roms` folder, say) can have the launcher find them when it
  opens. For each game that has no file chosen, or whose remembered one is not usable, the port is given the folder the
  download was unpacked to (`recomp::InstallFolder`: the app's own on macOS, the AppImage's) and answers where the game's
  file may be; each is put through the game's own `check`, and the first that is usable becomes the game's file, kept in
  `launcher.ini`. One thread, one read of each file, and the folder is only read. The port's `find_nearby` is now looked
  for once the check of a remembered file is done, so that a check on a thread no longer keeps it from running.
- **No console window beside the launcher on Windows** (from Fileover, cps2recomp #208): it is built as a windowed
  program, as the games are; started from a terminal, it attaches to that terminal's console for its output.
- **The menu and the launcher in the player's language** (`i18n.h`): English, Brazilian Portuguese (`pt-BR`) and Spanish
  (`es`). Every word is written in English where it is used and looked up where it is drawn (`Tr`, and `TrFormat` for a
  text with `{}` in it), so a port's own rows, features and launcher pages are translated by the tables it adds
  (`i18n::Add`); a text no table has stays in English. The launcher's Game page (a collection's Games page) has a
  **Language** choice (the system's, or one of them), kept in launcher.ini's `[launcher] language` and handed to the
  games it starts in `RECOMP_LANGUAGE`; a game started on its own takes that or the system's (`i18n::Resolve`,
  `FromEnvironment`). `RECOMP_I18N_MISSING=FILE` lists the texts drawn that the language's tables do not have.
- **The menu's font is UTF-8 and has Latin-1's accented letters** (á, ã, ç, é, ñ, ü..., ¿ ¡ º ª), drawn as their letter
  and a mark (over a capital, two rows above its cell; `text.h`).

- **The menu's arrows repeat while held** (`MenuRepeat`, C `rmenu_repeat`): a host gives it what is down each frame and
  gets the presses, Up, Down, Left and Right again after a moment's hold, and faster after a second.
- **Favourites in the menu** (`MenuFeature::favourites`, `MenuConfig::favourite` and `setFavourite`): a long choice
  (stages, say) whose Confirm marks the one shown a favourite, with a row under it that goes through the favourites
  alone. The host keeps them.
- **An Online page for a launcher of one game** (`Description::online_page`): hosting, joining, the lobby and the
  waiting room on a page of their own after Game, as a collection's Online page has them, rather than a card on the
  Game page. **The port's own pages after Game** (`Description::own_pages_after_game`): Game, Online, then the
  port's pages, then Features and Controllers. `App::single_layout()` gives a one-game launcher's pages in order.
- **The update card at the top of the Game page**, new version or not, as a collection's Games page has it.
- **Paths with accents on Windows** (cps2recomp #223): SDL's paths and the ports' are UTF-8, and a
  `std::filesystem::path` made from a narrow string reads it in the system's code page there, so a folder named with an
  é, ã or ç was another folder. `Ini` takes a path given as text (`std::string`, `const char *`) as UTF-8,
  `LoadBindings` reads settings.ini by its wide name, and the launcher keeps its own folder (`SDL_GetBasePath`), the
  file dialog's start, the player's folder (`SDL_GetPrefPath`) and the settings path as UTF-8, and gives the updater's
  programs (curl, tar) their paths as UTF-8.
- **Updating on Android from the launcher** (cps2recomp #211): the update card's **Update** downloads the release's APK
  into the app's cache, checks it against the release's `SHA256SUMS.txt` (`Updater::sum_in`), and hands it to the
  port's activity (`installPackage(String path)`), which opens Android's installer (or first Android's Settings, for
  the player to allow the app to install apps). Then the card says so (`State::Downloaded`), with **Install** to open
  the installer again. A release without `SHA256SUMS.txt` still has **Download**, for the browser.
- **A waiting room for a launcher of one game** (`Online::room`, `room_protocol`): what a collection's Online page has,
  on the Game page under the Online card: the invitations waiting for this player, and the players in the room to
  invite to the game. The launcher checks in while the Game page is open. `App::room_url()` and `room_protocol()` are
  the collection's or the game's; `Online::game`, the id the service knows the game by, is the one game's there (`App::room_game`).
- The Your files card says "Settings, saves, save states and the logs": "each board's memory" meant nothing to a
  port of a console game.
- **A new version on Android** (cps2recomp #209): the updater checks the releases there too. As an app can't replace
  its own files, it looks for the newest release's APK rather than a manifest, and the update card's **Download**
  (`Updater::Status::download_url`) opens it for the player to install. `Updater::platform` is `android` there.
- **What's worth attention stands out on the Online page** (cps2recomp #196): an invitation, open matches that can be
  joined (their Join the primary button), the waiting room while someone is in it, and a new version are cards tinted and
  edged with the accent (`Card(width, highlight)`). A new version also puts a dot on the Games row and a card at the top of
  the Online page, whose **Update…** goes to the Games page's update card. The page's order: open matches (and joining
  with a code), the waiting room, hosting a match, then the features about a match.
- **The player's name with Join too** (cps2recomp #196): `App::join_arguments` gives `Online::name_argument NAME` to
  every Join (an open match, a code, an invitation, an address), and Host gives it whether or not there's a lobby, so
  that a game can show each player the other's name.
- **The Online page second**, after Games (cps2recomp #196): the pages played from first, then Features, Controllers
  and Multi game.
- **Speed and Mute on a page** (cps2recomp #196): `MenuPage::rows` puts those rows at the top of a page rather than
  on the first one (a page with only them is there too). The Mute row is "Mute", Off or On, rather than "Sound", On
  or Muted.
- **A port's pages as extras** (`Description::open_on_game_page`): the launcher opens on the Game page, not on the
  first of the port's own pages, and a file dropped on the window goes to a page of the port's own only while that
  page is shown (else it is the game file). For a port whose own page is an extra (Soulcalibur II's Guest page).
- **Dark unless the system says light**: where the system says nothing of its theme (Steam's Gaming Mode on the Steam
  Deck and Steam Machine, a Linux desktop with no preference) the launcher is dark, as Steam is, rather than light.
- **The sidebar scrolls with a finger** on a touch screen (`App::scroll_sidebar`), as the page beside it does: its list of
  games was reached only with a mouse wheel. A finger's drag is a scroll before it is a row dragged to another place.
- **Android** (cps2recomp #104): `launcher.cmake` makes the launcher a library there, and the launcher starts each
  game's library through the port's activity (`startGame`, `gameResult`), asks a game's library for its features
  (`RecompListFeatures`), copies the files the player chooses with the system's picker into `roms/` in its folder
  (`importFiles`, `importResult`; on a collection's first page **Add ROM sets…**), and makes the online requests
  through the activity (`curl`). The player's folders are in the app's folder on the shared storage. A finger dragged
  up or down scrolls what is under it (on every system with a touch screen), and a phone's Back is Esc.
  `LAUNCHER_VERSION` no longer needs `LAUNCHER_UPDATE_REPO`.
- **Play at the top** of a game's page (a collection's game, and a port's Game page), under its heading: its ROM set,
  Display and Sound, Online and Steam follow.
- **The Online page's waiting room** (`Collection::room`, `room_protocol`; online.h `room_check_in`): while the page is
  open and no game runs, the launcher checks in every five seconds with the player's name, the games they can play and
  whether others may invite them (`launcher.ini` `[online] invitable`), and lists the other players there, each with
  **Invite** (Host with `Online::invite_argument` and `invite_name_argument`, in the game chosen in the card) and
  **Block** (`[online] blocked`, with **Unblock all**). Invitations to this player are a card at the top of the page:
  **Accept** joins the match's code (**Add…** for a game without its file), **Decline**, **Block**. The player's
  secret, from which the service makes their id, is `[online] room`.

- **A collection's games in series** (`CollectionGame::series`): two or more games of a series with a page are under
  one sidebar row, which opens and closes (a chevron; kept in `launcher.ini` `[games] open`) and is a page of the
  series' games, each with Play and its page. A series moves as one in the player's order (dragged, or Move up/down
  on its page); a game under it moves among the series' games. The Games page puts the series' name over its games.
- **Arcade while waiting** on the Online card and the Online page's Host a match (`Online::arcade_argument`, kept in
  `launcher.ini` `[online] arcade`): a switch that makes Host start the game with that argument too, for a game that
  lets its host play alone until the other player comes.
- The launcher's version under its name, at the top of the sidebar. Online play's matches must be on the same version:
  an open match says its host's version (`OpenMatch::version`), and one on another version is greyed, its Join off;
  Join with a code says so too (`CodeLookup::version`).
- The lobby follows the player's name: with **Your name** set, a match hosted from the Online card or the Online page
  is listed (`Online::list_argument`); without one it's joined only by its code. The card's "List my matches in the
  lobby" switch is gone, and Your name is on the card always. The Online page's section is **Host a match**. The code
  field's hint is "The host's code".
- **Join with a code** on the Online page (`Collection::code_lookup`): the code a host gave, and Join, which asks the
  service which game the match is for (`lookup_code`) and starts that game with its Online's join argument and the
  code; a game whose file isn't chosen is said, with Add…; one the collection hasn't, and a code that isn't a match's,
  are said too.
- The Online page puts Open matches first, above Host in the lobby and In a match.
- The Online page shows the features of one category (`Collection::online_features`: what a match shows, the ping
  and the like) under **In a match**, as the Features page does, set for every game that has them.
- The Online page's open matches include those of games whose file isn't chosen yet, greyed, with **Add…**, which
  chooses it as the Games page's Choose… does (`Collection::file_name`: what the file is called there), and those of games the
  collection hasn't, greyed, by the name the host's game gave (`OpenMatch::title`), with **Update…** to the Games
  page when the launcher updates itself. A row can be greyed (`layout::row`'s `dim`).
- A collection's **Online** page (`Collection::lobby`, `online_intro`), after Multi game: **Host in the lobby** (your
  name, any of the games that can be played, Host: the game started with its Online's host, list and name arguments)
  and **Open matches**, every game's, with the game's name and Join (a game whose file is not chosen says so). The
  list comes from `lobby` every five seconds while the page is shown (`OpenMatch::game`).
- A lobby on the Online card (`launcher::Online::lobby`, `list_argument`, `name_argument`): **List my matches in the
  lobby** (opt-in, kept in `launcher.ini` `[online] listed`) and **Your name** (`[online] name`) make Host start the
  game with the list and name arguments; **Open matches** shows the lobby's list (fetched from `lobby` every five
  seconds while it is shown, on another thread: `fetch_lobby`, `src/online.h`), each with Join. The curl runner moves
  from `update.cpp` to `run_program.h`/`run_program.cpp`, which every launcher builds.
- A collection's **Only the games you have**: a switch on the Games page (shown once a game is set up; `launcher.ini`
  `[games] installed_only`, off unless switched on) that leaves the games whose file has not been chosen out of the
  Games page, the Features page (a feature none of the player's games has, and their names in its note) and the
  Controllers page's Layout for list. What is chosen on the Features page is still set for every game that has it.
- The Online card for a game that gives hosts a code (`launcher::Online::codes`): Host says the game shows a code to
  hand out, and Join takes the code or an address.
- Online play: a port that sets `Description::online` (`launcher::Online`: its host and join arguments, the port,
  a line about it) gets an Online card under Play. **Host** starts the game with the host argument and says this
  machine's addresses (`local_addresses()`, `src/online.h`: the home network's and Tailscale's, not virtual
  machines' or containers'); **Join** starts it with the join argument and the address typed (`ui::text_field`),
  kept in `launcher.ini` under `[online]`. Windows links `iphlpapi` and `ws2_32` for it.
- A long choice can be made shorter in the game's menu: a feature marked `kFeatureMenuChoices` has, under its row on
  the launcher's Features page (or a collection game's page), "In the game's menu: N of M" and Choose, which opens a
  switch for each of its choices. The game's menu (`MenuConfig::offered`) then goes past those switched off with
  Left, Right and Confirm; off and the one chosen now always stay. Kept in `settings.ini`, `[menu] <name> = 1,3`
  (`MenuChoices`, `SetMenuChoices`; no value: every choice). A collection sets it for every game that has the feature.

- The Speed row can have speeds faster than full: `MenuConfig::normalSpeed` is full speed's place in `speeds` (slowest
  first; the slower before it, the faster after) and where the menu starts. Left at 0, the row is as it was.
- A multi-game mode can list the keys and buttons that work while its games play (`MultiMode::buttons`,
  `launcher::MultiButton`: a title, what it does, and keycaps for its keys): a While it plays card under the mode's
  choices, and the same rows in the Now playing card.
- **Multi game**: a collection's modes that play several of its games one after another (`Collection::multi`,
  `launcher::MultiMode`), on a page of their own after Controllers. The player chooses the games (those that have
  the mode and a page of their own; kept in `launcher.ini`, `[multi.<key>] off`), their order (the sidebar's, or
  shuffled, anew each time round) and the mode's choices (`MultiChoice`, each shown only with another's value if it
  says); Start starts the first with its Play's arguments and the mode's. A game that ends with `next_code` has had
  its turn and the next starts; ended any other way, the run stops (and says why), as does Stop after this game.
  `--page multi` opens the page. A collection with no modes has the three pages it had.
- A collection's games are in the player's order: dragging a game's row in the sidebar moves it (the others make
  room), and Move up and Move down on the game's page (under Play) do it with a gamepad or the keys. The Games page
  and the Controllers page's Layout for list them the same way. Kept in `launcher.ini`, `[games] order` (their ids;
  a game not named there comes after, in the collection's order).
- A small window: the launcher no longer opens bigger than the screen, and can be made as small as 600×400 (it was
  800×540, which a small screen with large text could not show: the rows' words went under their buttons). Below
  760 wide the sidebar is narrower (a long name is cut short with "…") and the page has less room round it;
  `layout::row` puts its control under the words when there is too little room beside them; and the sidebar's list
  scrolls (the mouse wheel, and to keep the ring's row or the page shown in view) when it is longer than the window.
  A port's launcher at its usual size is the same pixels as before.
- A collection's Games page: the Updates card is always at the top (it was at the page's end until there was a new
  version), and each game's Play comes before its Choose…, where the ring lands coming into the row.
- `--press`: `@X,Y;` moves the mouse, `(` and `)` press and let go of its left button.
- **Portable mode** (`src/folders.h`): `portable.txt` beside the launcher (on macOS beside the app, beside the
  AppImage for one) keeps the player's folders in `user/<name>/` there instead of the system's. The first time,
  the launcher offers to copy what the system's folders have, never moving or writing over anything; a folder it
  cannot write to is said, and it stops. Taking `portable.txt` away goes back to the system's folders. The first
  page has a Your files card: where they are kept, and Show to open the folder. `make test` tests the folders,
  and that an update keeps `portable.txt` and `user/`.

- A collection's games can each have a layout of their own: the Controllers page's Layout for chooses every
  game's or one game's, and Its own layout gives that game keys and buttons of its own, with its own table's
  names for its buttons (`Description::bindings`; `Collection::bindings` is the table every game shares). It
  starts as every game's is; switched off, the game has every game's again. Which games have their own is kept
  in `launcher.ini`, under `[controls]`; the shared actions a game's own table has not got are `none` in its
  `settings.ini`. A collection that gives its games no table of their own is as it was.

- **Updates**: a launcher built with `LAUNCHER_UPDATE_REPO` and `LAUNCHER_VERSION` checks the port's GitHub
  releases when it opens (the first page's Updates card has the switch and Check now) and offers a newer version
  at the top of that page. Update downloads the system's archive from the release, checks it against the
  manifest the release carries beside it (`launcher/src/update.h` has its format), unpacks it, checks each file
  that changed against its SHA-256 and puts them all in place or none, then starts the new launcher. (At first
  each file was a gzipped release file of its own: a release then had a file for every file of every download.
  A release now has only its archives and a manifest per system, and the launcher needs no zlib.) A beta is offered only to a beta; a build that is not a release's
  download is only told. `make test` runs a whole check and install from releases in a folder.

- Bindings for up to four players (`kBindMaxPlayers`; `BindTable::players` is still two unless a port says):
  `[keyboard3]`, `[gamepad3]` and so on, the third gamepad player 3's, and a button for each player on the
  Controllers page. For cps2recomp's three-player games. A port with one or two players is as it was.
- A collection's game is told the file chosen for another of its games (`Launch::file_of`, by the game's id):
  for a game that reads another's files too (cps2recomp's Vampire Savior Definitive, which reads Vampire Savior
  2's ROM set).

- The launcher's Sound card can have folders the player chooses for the game (`Description::folders`,
  `FolderChoice`): a row with Choose… (the system's folder dialog, or the launcher's own browser with a gamepad)
  and Clear, kept in `launcher.ini`, and given to the game as `ARGUMENT FOLDER`. For cps2recomp's custom
  soundtrack (the folder of the player's music files).

- A collection's games can run at once, one of each: Play is only off for a game that is running. A shared
  feature one game's menu changes while another runs is set in that one when it ends (unless its own menu changed
  it too). The launcher's arrow keys and gamepad stay on while a game runs, unless another window is in front.
  A port's launcher is as it was.

- **The launcher can be a collection**: one launcher for several games (`LAUNCHER_COLLECTION`,
  `launcher::describe_collection()`; README). Games, Features (what more than one game has, under the same
  name and with the same choices, set for all of them; what a game's menu changes of it is set for the others
  when the game ends), Controllers (every game's), and a page for each game whose file is chosen. Each game keeps
  its own folder and complete `settings.ini`, and the file chosen in a launcher of its own is taken over.
  `--play ID`, `--play [ID] -- ARGS` (more arguments for the game), `--page ID`; what `--play` cannot do is
  said on the terminal too. A port's launcher is unchanged (its pages' pictures are the same, pixel for pixel,
  and so are its pictures after keys and gamepad buttons pressed).
- `kFeatureOwn` (64): a game's feature that a collection's launcher never sets for another game.
- The launcher's `Description::check`, `find_nearby`, `arguments` and the new `candidates` (where in a
  folder a game's file may be) are `std::function`s; a plain function still does.

## 0.5.0 (2026-10-15)

- In-game menu: a description longer than three lines no longer runs over the hint at the panel's
  foot. The panel leaves room for the longest description on the page (three lines at least), and
  the rows close up when the picture is short.
- In-game menu: a value too long for the room beside its title (a long choice's name) is drawn in
  the small letters, and cut short with ".." if even those do not fit, instead of over the title.
- In-game menu: the panel is opaque; the game's own text no longer shows faintly through it.
- In-game menu: Right on a page's row goes into that page, as Confirm does (Left still comes back).
- **The launcher's Features page has a search box.** Only the features with every word typed in
  their name, description, category or choices are shown, with how many of them match. Ctrl+F (or
  Cmd+F) goes into it; Esc empties it, a second Esc leaves it; with a gamepad, A goes into it and B
  leaves it with what was typed kept. The other pages' pictures are the same bytes as before.
- Launcher tests: `--press` takes `f` for Ctrl+F and types what is between double quotes.

## 0.4.0 (2026-10-13)

- **The launcher works with a gamepad, and with the arrow keys, alone.** The d-pad, the left stick
  or the arrow keys move a ring from one button, switch, list or sidebar row to the next; A, Space
  or Enter presses what the ring is on; B or Esc closes a list, or goes from a page to the sidebar;
  the shoulder buttons go to the page before and after; the right stick scrolls a page. In the
  sidebar, up and down change the page and right goes into it (at its first control); the ring
  never jumps from a sidebar row to whatever in the page happens to be nearest. With a gamepad connected the ring
  is shown from the start; using the mouse hides it. A launcher nobody presses a key in looks as it
  did: its pages' pictures are the same bytes.
- A game file can be chosen with a gamepad: Choose, pressed with one, opens a list of folders and
  files in the launcher's own window (the system's file dialog wants a mouse or a keyboard).
- Choosing a button on the Controllers page with a gamepad: the button pressed is the button
  chosen and nothing more; while a key is waited for, any gamepad button leaves things as they were.
- **Muted**: the Game page has a Sound card with one switch, off unless the player switches it on.
  When it is on the game is started with `--mute` after the port's own arguments
  (`Description::mute_argument`; `nullptr` for no card). A game should take that argument and have
  a row in its menu that switches the sound off and on.
- **Menu**: a `MenuRow::Mute` row ("Sound": On / Muted) through `MenuConfig::muted` and `setMuted`
  (`RMENU_ROW_MUTE` for C). `kMenuBack` now leaves a page for the one it was reached from and closes
  the menu only on the first page (it closed the menu from anywhere). A host should give Space,
  Enter and a gamepad's A to Confirm, and Backspace and B to Back.
- `ui.h`: `focus_item`, `focus_next_item`, `show_focus`, `focus_shown`, `gamepad_in_use`, and
  `nav_item` takes `reachable`. A port's own pages get the ring from the widgets they already use.
- `--screenshot PREFIX --press KEYS` presses keys, and the buttons of a gamepad made for the test,
  then takes one picture: the launcher's navigation can be checked with no window and no gamepad.

## 0.3.0 (2026-10-13)

- **The launcher takes pages of a port's own** (`launcher.h`: `Description::pages`), shown in the
  sidebar before its own and drawn with the launcher's widgets. A page may take files dropped on
  the window and may say it is busy. `launcher/src/layout.h` now holds what pages are built from
  (`Card`, `row`, `inset_separator`, `heading`, `label`), for those pages to use.
- A port with no one game file can leave out the Game page (`game_page = false`); its own pages
  then start the game (`PageContext::play`).
- The Features page can be given another name and other first lines, and can be shown without the
  preset chooser (`features_name`, `features_intro`, `presets`). The sidebar's line under the
  game's name can be set (`subtitle`).
- When the game stops, the launcher reads `settings.ini` again, so a feature switched in the game's
  menu is not undone by the launcher's next save.
- A launcher that sets none of these is as it was: its pages' pictures are the same bytes.
- **Menu**: pages under pages, and a page's row wherever the host wants it. `MenuConfig::pages`
  names a page's parent (its row is then on the parent's page, after the parent's commands), what
  its row says, and whether the row counts the features that are on. `MenuRow::Page` is a row for
  one page on the first page; the `Pages` row leaves that page out. Left and Back go to the page a
  page was reached from. With no `pages` and no `Page` row the menu is as it was.

## 0.2.0 (2026-10-12)

- **Settings** (`settings.h`, and `settings_c.h` for C): the `[features]` rules a launcher and its
  game must agree on, in one place. A file editor that keeps every line it was not asked to change;
  the feature list as text (`--list-features`), now with a feature's choices as an optional sixth
  field (a reader of five fields still reads it, and a list of five fields still parses); reading
  every feature's value; changing one without rewriting the others; choosing a preset.
- **The launcher** (`launcher/`): the Game, Features and Controllers pages and Play, as one program
  for every port. A port supplies a description (`launcher.h`): the words for its game file, the
  check of it, the game's arguments, the Display card's switches, the actions whose keys and gamepad
  buttons can be chosen. Features that are a choice show as a dropdown. `--screenshot` shows no
  window and takes `--size WxH`. `launcher/example` builds it with a stand-in for the game.
- **Key and button bindings** (`launcher/src/bindings.h`, SDL 3): the `[keyboard1]` / `[gamepad1]`
  format, for the launcher and for a game's frontend.
- `tools/sync-common.sh` copies `launcher/` as well as `src/`. The `COMMIT` file is as before; a
  project's copy of the script must be replaced with this one.
- The launcher's look comes from another project and its build downloads three libraries:
  `THIRD_PARTY_NOTICES.md` credits them, and the audit knows which files are whose.

## 0.1.0 (2026-10-12)

The first public version.

- The in-game menu (`menu.h`): a first page in groups (save states, slot, speed, the host's own
  rows, quit, resume), a page per category of features and commands, on/off and choice features,
  a description and a note line, a hint line with the host's button names, scrolling about the
  chosen row where the rows do not fit, and room for a two-line hint on a narrow picture.
- A C interface (`menu_c.h`).
- Text (`text.h`): a 5x7 font, blended fills, wrapped text and its measurement.
- `tools/sync-common.sh`: a project's committed copy, the commit and hashes it records, `--check`.
- Tests, an example host with no game, the file audit, CI.
