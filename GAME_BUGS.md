# Bugs in kh.mod

Bugs in the game's own code (kh.mod, build 11839), found while decompiling it. Each entry describes the
original binary. **khvcdecomp fixes them**: the entry's *Status* line says how, and the function carries a
`FIXED (GAME_BUGS.md, "<title>")` comment. So the `kh.mod` built from this repository does not behave as the
original in these places, and the harness rounds of the fixed functions differ from the binary (README,
"Tests"). Three of the fixes rest on a guess about what the source meant, and change how the game plays:
the enemies' facing check, the enemies' walk along an axis, and the camera's height near walls.

The names are the C names of the first listing (`web_request_retry`); `kh_mod/names.json` maps them to the
C++ methods (`WebRequest::retry`), and each function's banner comment carries its address.

## The web request's retry never retries

- **Where:** `web_request_retry` (0x001091fc), the 1000 ms timer set by `web_request_read` when the
  server answers with a status outside 200-299, sends no response information, or a read fails.
- **What it is meant to do:** while a download is in progress (state 3), send it again from the bytes
  already received (`web_request_download` with the position), at most 3 times (`retries` at +0x34),
  telling the listener each time (event 3); after the third, give up (event 4).
- **What it does:** its first call is `web_request_cancel(request, request)`, which sets the state to 1.
  The test `state == 3` that follows (0x0010920c: `ldr r0, [r4, #0x48]; cmp r0, #3; bne 0x00109298`)
  therefore always fails, and the timer always takes the other branch: the buffers are freed and the
  listener told event 5, reason 4 ("the server did not answer"). So one failed or timed-out read ends a
  download at once; the resume code (0x00109218 - 0x00109294) never runs.
- **Likely intent:** test the state before cancelling, or keep it in a local.
- **Effect in khvcemu:** none unless a download fails; a failed one is reported straight away instead
  of after up to three retries.
- **Status in khvcdecomp:** fixed: `WebRequest::retry` reads the state before cancelling, so a failed
  download is sent again from the bytes received, up to 3 times. The resend passes no file name;
  `WebRequest::download` rebuilds the base URL only when given one and creates its file manager only once
  (both were wrong in the code the binary never reached).

## A text box's tail can be left dangling

- **Where:** `text_box_set_tail` (0x0010955c), which gives a text box a speech bubble's tail pointing at
  a point (x, y) outside it.
- **What it does:** it first frees the old tail (`helper_free(box->tail)`, 0x00109574), then works out
  which side the point is outside. When the point is inside the box (outside no side), it returns
  (0x001096dc) without allocating a new tail and without clearing `box->tail`, which still points at
  the freed block.
- **Effect:** `text_box_draw` would then draw the tail from freed memory, and `text_box_destroy` would
  free it a second time. It only happens when a box is given a tail point inside itself; the point comes
  from the level's script (script_command_run → FUN_001052e0, an addUIText), so it depends on the data. Not seen in
  practice.
- **Likely intent:** set `box->tail = 0` after freeing it.
- **Status in khvcdecomp:** fixed: `TextBox::setTail` clears `tail` when it frees it, and checks the new
  tail's allocation.

## The web response reader leaks its read buffer on failure

- **Where:** `web_request_read` (0x00105e44).
- **What it does:** it allocates a 1 KB read buffer on every call. When it reports out of memory for the
  data (event 5, reason 1, at 0x00105f00) or not enough room on the file system (event 5, reason 5, at
  0x00105f54), it returns (0x00105fd4) without freeing that buffer. Only the failed grow (0x001060d8)
  frees it before reporting.
- **Effect:** 1 KB lost per such failure; harmless in practice.
- **Status in khvcdecomp:** fixed: `WebRequest::read` frees the buffer once on every path, and checks its
  allocation (out of memory is reported as event 5, reason 1).

## The string splitter can write one part past its array

- **Where:** `string_split` (0x00110084), which splits a text at a separator into new strings.
- **What it does:** it stores part `n` while `n <= maxParts` (the test before the malloc), so with more
  parts than `maxParts` it stores `maxParts + 1` of them: one pointer past the array it was given.
- **Callers:** most count the parts first (`parts = 0, maxParts = 0`) and pass that count, so they never
  hit it. `script_sequence_create` (0x0010b080) splits each line "<time>:<command>" into an 8-byte array
  with `maxParts` 2: a line with two or more ':' writes a third pointer past it (heap corruption), and
  that string is never freed.
- **Effect:** none with the game's own scripts (no extra ':' in the sequence lines); only malformed data.
- **Likely intent:** `count < maxParts`.
- **Status in khvcdecomp:** fixed: `AppContext::stringSplit` stores part n only while n < maxParts; a part
  whose allocation fails is left 0.

## ifVar reads its left number from the wrong word

- **Where:** `script_command_run` (0x00110924), type 0x50 (`ifVar <a> <op> <b>`), at 0x001113d8.
- **What it does:** each side is a variable (`FUN_001146f0`) or else a number. For the left side the
  number is parsed from `words[2]` (`ldr r1, [r5, #8]`), the right side's word, not `words[0]`. So
  `ifVar 3 == 5` compares 5 with 5 and holds; a left side that is not a variable always equals the
  right number.
- **Effect:** none when the left side is a variable (or ENGINE_VER), as the game's scripts seem to use
  it.
- **Likely intent:** `words[0]` (`ldr r1, [r5]`).
- **Status in khvcdecomp:** fixed: the left number is parsed from `words[0]`.

## setScreenMode reads a word the line may not have

- **Where:** `script_command_parse` (0x00115118), `setScreenMode`.
- **What it does:** it compares `words[1]` with "CINEMATIC" without checking that the line has a second
  word (every other command checks the count). A line `setScreenMode` alone reads past the 4-byte words
  array.
- **Effect:** only with such a line; the game's scripts always give the mode.
- **Status in khvcdecomp:** fixed: the count is tested first; a line with no mode gives mode 0.

## loadClipart tests its fifth word twice

- **Where:** `script_command_parse`, `loadClipart`: two identical `strcmp(words[5], "1")` setting
  flag 2 (the stores at 0x00115928 and 0x00115944), then `words[6]` for flag 3.
- **Effect:** none (the second test repeats the first); likely a copy-paste slip.
- **Status in khvcdecomp:** fixed: the second test is removed.

## fireProjectile at a missing target uses an unset position

- **Where:** `script_command_run`, type 0xf (`fireProjectile`), 0x0011112c.
- **What it does:** with a target (flag 0) it reads the target's position only when the target exists;
  with no target it fires anyway, from whatever the stack holds at sp+0x34.
- **Effect:** only when the named target is not in the level.
- **Status in khvcdecomp:** fixed: with a target that is not in the level nothing is fired.

## Setting a status flag again adds a second copy (possible, not seen)

- **Where:** `progress_set_status` (0x0011fef4), the setter of the player's named status flags
  (`Progress.statusTexts` / `statusFlags`).
- **What it does:** with a non-zero flag it stores the name in a free slot (`progress_find_free_status`)
  without first looking for that name. Clearing (flag 0) removes only the first copy it finds.
- **When it would happen:** `progress_add_magic_points` sets "OUT_OF_MAGIC" whenever MP is 0 after the
  change, so a call that leaves MP at 0 (an amount of 0 or less while MP is already 0) adds another
  copy; one later clear removes only one of them, and `progress_get_status` would still see the flag
  set. The spell code (0x0010DB04) also sets it when it spends the last MP. Whether the game ever calls
  `progress_add_magic_points` that way has not been checked.
- **Likely intent:** reuse the slot of an existing name, as the record setter (FUN_0011fddc) does.
- **Status in khvcdecomp:** fixed: `Progress::setStatus` looks for the name first and only updates the flag
  of a text already stored.

## The saved game's string reader does not check its allocation

- **Where:** `save_read_string` (0x0011dd80), used by the saved-game loaders (FUN_0011b178, FUN_0011b5f0,
  FUN_0011b6f0) for the level names, the status texts, the variable and record names.
- **What it does:** it allocates the string's length (`malloc` at 0x0011ddbc) and copies into it at once
  (`memmove` at 0x0011dddc) without testing the result.
- **Effect:** when the allocation fails while loading, it writes to address 0; only when out of memory.
- **Status in khvcdecomp:** fixed: `Progress::saveReadString` returns 0 when the allocation fails (the
  position still moves on).

## Storing the online user id leaks an empty one

- **Where:** `progress_set_user_id` (0x001200ac), called by `web_request_parse_reply` with the id a
  server reply gave (`Progress.userId`, +0x590).
- **What it does:** when the stored id is "" (not 0), it treats it as unset and stores a new copy
  (`str r0, [r4, #0x590]` at 0x00120100) without freeing the old one. Its allocation (`helper_malloc`
  at 0x001200fc) is not checked before the `strcpy` either.
- **Effect:** 1 byte leaked for each id stored while the stored one is ""; a write to address 0 when
  out of memory. Whether an empty id is ever stored (a server reply with an empty id field, or a saved
  game with "") has not been checked.
- **Status in khvcdecomp:** fixed: `Progress::setUserId` frees a stored "" and copies only into a block it
  got.

## The string setter does not check its allocation

- **Where:** `string_replace` (0x001204f0), which every heap string of the game goes through: the
  level names (KHApp +0xc4, +0xc8), the 13 sound file names, the script commands' texts, the objects'
  clipart names and the Progress name tables.
- **What it does:** it allocates the length + 1 (`malloc` at 0x00120544) and copies into it at once
  (`strcpy` at 0x00120558), then writes the terminator again, without testing the result.
- **Effect:** when the allocation fails, it writes to address 0; only when out of memory.
- **Status in khvcdecomp:** fixed: `AppContext::stringReplace` leaves the slot 0 and returns 0 when the
  allocation fails.

## The framed screen's draw method checks its allocation only for the copy

- **Where:** `screen_draw` (0x00106e44), the draw method of the plain screen class (VTABLE_00101700),
  run each time a framed screen (a menu dialog) is drawn.
- **What it does:** it allocates 8 bytes for a copy of the screen's rectangle (`helper_malloc_2` at
  0x00106e60) and skips only the `memcpy` when that fails (`movs r4, r0` and the conditional `blne` at
  0x00106e74). It then passes the pointer to `IGraphics ClearRectBg` and shrinks the rectangle through
  it (`strh` at 0x00106ebc and on) all the same.
- **Effect:** when the allocation fails, ClearRectBg gets a NULL rectangle and the game writes to
  address 0; only when out of memory.
- **Status in khvcdecomp:** fixed: `Screen::draw` draws nothing when the copy cannot be allocated.

## The menu items' box drawer does not check its allocation

- **Where:** `ui_element_draw_box` (0x00107adc), which draws every menu item's box and bevel (called by
  the menu item class's draw methods FUN_00106bd4 and FUN_00107230).
- **What it does:** it allocates 32 bytes for the box's 8 points (`malloc` at 0x00107b9c) and writes them
  into the block at once (`strh` at 0x00107ba8 and on) without testing the result.
- **Effect:** when the allocation fails, it writes to address 0; only when out of memory.
- **Status in khvcdecomp:** fixed: `UIElement::drawBox` draws nothing when the block cannot be allocated.

## The number-to-text helper does not check its allocations

- **Where:** `integer_to_wide` (0x00107ecc), which the menu handler FUN_00101ad8 uses for every number its
  pages show.
- **What it does:** it allocates 16 bytes (`helper_malloc` at 0x00107ed8) and `sprintf`s into them at
  once (0x00107f00), then allocates the wide copy (`helper_malloc` at 0x00107f20) and converts into it
  (`strtowstr` at 0x00107f3c), testing neither result.
- **Effect:** when an allocation fails, it writes to address 0; only when out of memory.
- **Status in khvcdecomp:** fixed: `ScreenStack::integerToWide` returns 0 when an allocation fails; the
  callers that append the number pass over a missing one.

## A downloaded file cut short counts as saved (possible, not seen)

- **Where:** `download_write_file` (0x001093f8), which `download_save_files` (0x0010a12c) calls for each
  file of a downloaded bundle (a "*d" server reply, `web_request_parse_reply`).
- **What it does:** it treats only a write of 0 bytes as a failure (`IFile Write` at 0x001094dc,
  `cmp r0, #0`): a write of fewer bytes than the file's size is reported as done (event 2).
- **Effect:** when the handset's storage fills up during a download, the file is left cut short and the
  game goes on as if it had been saved. The other way round, a file of size 0 makes `Write` return 0, is
  reported as failed (event 5) and stops the rest of the bundle. Whether the server ever sends either has
  not been checked.
- **Status in khvcdecomp:** fixed: `WebRequest::downloadWriteFile` fails (event 5) unless `Write` returns
  the whole size, so a short write fails and an empty file passes.

## The download's file writers do not check their allocations

- **Where:** `download_save_files` (0x0010a12c) and `download_write_file` (0x001093f8).
- **What it does:** each file's name is copied into a block from `malloc` (0x0010a168) and its path into
  another (`malloc` at 0x00109450), and both are written into at once (`strncpy` at 0x0010a184, `strcpy`
  at 0x0010946c) without testing the result.
- **Effect:** when an allocation fails, it writes to address 0; only when out of memory.
- **Status in khvcdecomp:** fixed: both return event 5 when the allocation fails.

## A bundle with no files reports a garbage event

- **Where:** `download_save_files` (0x0010a12c).
- **What it does:** it returns the last file's event in r9, which is only set inside its loop
  (`mov r9, r0` at 0x0010a1d8); with a count of 0 it returns r9 as its caller left it (`mov r0, r9` at
  0x0010a204).
- **Effect:** an empty "*d" reply is reported to the listener with whatever web_request_parse_reply had in
  r9 as the event. Whether the server ever sends one has not been checked.
- **Status in khvcdecomp:** fixed: `WebRequest::downloadSaveFiles` returns event 2 (done) for a bundle with
  no files.

## The screen stack's constructor checks only its own allocation

- **Where:** `screen_stack_create` (0x0010ac6c), run once by `kh_OnAppStart`.
- **What it does:** after allocating the stack itself (checked), it allocates the device info block
  (`malloc` at 0x0010ad14) and the display's rectangle (`helper_malloc_2` at 0x0010ad38) and writes into
  both at once, and allocates the 12 key glyphs (`helper_malloc` at 0x0010adc4) for `strtowstr` to write
  into, testing none of them; the IGraphics from `CreateInstance` (0x0010acf4) is not tested either.
- **Effect:** when an allocation fails, it writes to address 0; only when out of memory at start-up.
- **Status in khvcdecomp:** fixed: `ScreenStack::ScreenStack` passes over a block it did not get, and
  `kh_OnAppStart` fails with error 265 when the stack has no rectangle or no list of screens. The IGraphics
  stays unchecked while drawing (only the destructor tests it).

## The screen size is read without setting wStructSize (possible, not seen)

- **Where:** `screen_stack_create` (0x0010ac6c).
- **What it does:** it calls `IShell GetDeviceInfo` (0x0010ad30) into a fresh block from `malloc`, which
  BREW zeroes, so `AEEDeviceInfo.wStructSize` is 0, and then reads `cxScreen` and `cyScreen` from it.
- **Effect:** BREW 3.x fills the structure only up to `wStructSize`; if a handset's `GetDeviceInfo`
  honours a size of 0, the screen stack's rectangle (every menu screen's size) is 0 x 0. Older BREW and
  khvcemu fill the fields regardless. Whether a real handset does this has not been checked.
- **Status in khvcdecomp:** fixed: `wStructSize` is set to the block's size (0x40) before `GetDeviceInfo`.

## A menu item's key map is not checked

- **Where:** `menu_item_create` (0x0010bba0), which makes every menu item.
- **What it does:** it creates the item's key map (`list_create` at 0x0010bd48) and stores it at +0x60
  without testing it; `ui_element_set_key_target` then writes into it when the menu links its rows, and
  `ui_element_handle_key` searches it on every key.
- **Effect:** when the allocation fails, those writes and reads go through address 0; only when out of
  memory.
- **Status in khvcdecomp:** fixed: `MenuItem::setKeyTarget` and `MenuItem::handleKey` pass over a missing
  key map.

## The screen stack's destructor tests the glyph list after using it

- **Where:** `screen_stack_destroy` (0x0010c3f8), run once by `kh_OnAppStop`.
- **What it does:** it frees the key glyphs in a loop that reads the list's count (`ldr r1, [r0, #0]` at
  0x0010c454) and only then tests the list for 0 (`cmp r0, #0` at 0x0010c460) before destroying it.
- **Effect:** the test protects nothing: a stack whose glyph list was never created (an allocation failure
  in `screen_stack_create`) is read through address 0 when the app stops. Only after an out-of-memory
  start-up.
- **Status in khvcdecomp:** fixed: the list is tested before its count is read.

## The screen stack releases its graphics without checking them

- **Where:** `screen_stack_destroy` (0x0010c3f8).
- **What it does:** it releases the stack's IGraphics and IDisplay (0x0010c4f4, 0x0010c504) without the
  null test it gives the six frame images; `screen_stack_create` does not check its
  `CreateInstance(AEECLSID_GRAPHICS)` either.
- **Effect:** on a handset that cannot create an IGraphics, quitting the game calls through address 0
  (and the menus could not have drawn before that).
- **Status in khvcdecomp:** fixed: `ScreenStack::~ScreenStack` tests the IGraphics and the IDisplay before
  releasing them.

## A sound set is destroyed without checking its sounds (possible)

- **Where:** `sound_set_destroy` (0x0010ce08); the entries come from `sound_set_create` (0x0010bec4).
- **What it does:** for each entry it reads the entry's IMedia and calls its `Release` (0x0010ce28 -
  0x0010ce3c) before it tests the entry for 0 (0x0010ce60), and it never tests the IMedia. In
  `sound_set_create` each entry is an unchecked `malloc(12)`, and its IMedia is `CreateInstance`'s
  out-parameter, which stays 0 when the media class cannot be created (its result is only used to skip
  setting the media data).
- **Effect:** a sound whose class the handset lacks (for example PMD, which the ".qcp" files are renamed
  to), or an entry whose allocation failed, makes the game call through address 0 when the set is
  destroyed: when a level's sounds are replaced (the script's loadSounds) or when the game quits. The
  later test of the entry protects nothing. Whether a target handset lacks one of the classes has not been
  checked.
- **Status in khvcdecomp:** fixed: `SoundSet::SoundSet` checks its allocations, frees an entry that got no
  IMedia and sets the count to the entries it made, so play, loop, stop and set-volume see the later sounds
  as out of range; `SoundSet::~SoundSet` tests the entry and its IMedia before the release.

## The error screen frees stack memory

- **Where:** `kh_show_error` (0x0010d3a4), the fatal error screen ("The application has failed / and will
  close (Error %x) / Press any key to continue"), shown by `kh_OnAppStart` when the start fails and by the
  app's timer tick (FUN_001242b4) on every tick while `KHApp.nErr` is set.
- **What it does:** each line is converted to a wide string in a stack buffer (`strtowstr` at
  0x0010d460 into sp+0x8c + i * 0xa0), drawn, and then passed to the helper table's `free`
  (`mov r0, r5; blx` at 0x0010d49c - 0x0010d4a0): three frees of stack addresses per draw. The code
  looks like a MALLOC / STRTOWSTR / DrawText / FREE sequence whose MALLOC became a stack array.
- **Effect:** BREW's FREE of a pointer that MALLOC did not return is undefined: on a handset it can
  corrupt the heap or abort the app, and it repeats on every timer tick while the error screen is up.
  khvcemu's heap ignores pointers it does not own, so there the screen works.
- **Status in khvcdecomp:** fixed: the `free` is removed from `kh_show_error`.

## The save writers do not check the buffer's size (possible, not seen)

- **Where:** `save_write_string` (0x00124734), with `save_write_int`, `save_write_float` and
  `save_write_byte`; the settings writer FUN_0011ead4 allocates only 0x40 bytes (`malloc(0x40)`).
- **What it does:** each writer copies at `data + *position` and advances the position, with no limit.
  The settings are 9 ints (the 7 controls, +0x594, +0x598), the user id with its terminator, then 2 ints:
  44 bytes plus the id.
- **When it would happen:** a user id (the server's reply, `progress_set_user_id`) longer than 19
  characters writes past the 0x40-byte block. The game save (0x800 bytes, FUN_0011e6b8) could overflow
  the same way only with very many or very long status texts and variable names. How long the server's
  ids are has not been checked.
- **Status in khvcdecomp:** fixed: `Progress::save`, `recordsSave` and `settingsSave` work out the size
  first and return 0 (nothing saved) when it does not fit or the buffer cannot be allocated; the loaders
  check their buffers too. The settings buffer is 0x100 bytes for saving and loading (0x40 in the binary),
  so a user id of up to 210 characters is kept; a shorter file still loads. The original game cannot read
  the settings of an id longer than 19 characters written this way.

## A new game drops the collectables' name without freeing it

- **Where:** `progress_new_game` (0x0010f9a4), Progress's reset for a new game (called by
  `progress_create`, by the menu when there is no saved game to load, and by FUN_001242b4 case 2).
- **What it does:** it sets `collectablesText` (+0x5bc) to 0 (`str r1, [r4, #0x5bc]` at 0x0010fa40)
  without freeing it. The string is a heap copy: the script's `setCollectables` makes it with
  `string_to_wide` (after freeing the previous one), and `progress_destroy` frees it.
- **Effect:** when a level has set collectables and the game is then reset, that wide string leaks
  (a few dozen bytes per reset).
- **Status in khvcdecomp:** fixed: `Progress::newGame` frees the text first.

## An outer sphere lets a body overlap it (possible, not seen)

- **Where:** `collision_shape_allows` (0x00119d58), the collision test of one shape, form 7 ("sphere").
- **What it does:** for an outer shape (kind 2, one the body must not overlap) it allows the body when
  distance + radius >= the sphere's radius (`float_add` at 0x0011a2d0, `bcs` at 0x0011a2dc). The circle
  and cylinder test the same case with distance - radius (`float_subtract` at 0x00119e58).
- **Effect:** a body counts as clear of an outer sphere while its centre is still up to one radius
  inside it, i.e. it can sink in by up to twice its radius. Whether a level uses outer spheres, and
  whether the "+" is intended, has not been checked.
- **Status in khvcdecomp:** fixed: the outer test subtracts the radius, as the circle's and cylinder's do.
  Intent not proven: a level that relied on the "+" would now keep bodies further out.

## The time played falls behind (possible, small)

- **Where:** `progress_add_play_time` (0x001216c4), which adds the time since the app's `dwStartTimeMS`
  (app +0xb0) to Progress `playTime` (+0x5c4). kh_OnAppStop calls it before saving the settings, and the
  online menu (FUN_00101ad8) before each request that sends `playTime` as `t=`.
- **What it does:** it adds the elapsed milliseconds divided by 1000 (`rt_udiv` at 0x001216f0), which
  drops the remainder, then reads the clock a second time (`blx r0` at 0x00121708) for the new start
  instead of advancing the old one by the seconds counted.
- **Effect:** each call loses up to 999 ms plus the time between the two clock reads, so `t=` and the
  saved time fall a little behind real play time at every save and every web request.
- **Status in khvcdecomp:** fixed: `Progress::addPlayTime` reads the clock once and moves the start on by
  the seconds counted, so the remainder is kept.

## Degrees turned into radians with 0.0175 (possible, small)

- **Where:** FUN_0011abc4 (0x0011abc4). An object's heading, plus 90 degrees, goes to double
  (`float_to_double`), is multiplied by the double 0.0175 (`DOUBLE_0_POINT_0175`, the words at
  0x0011ADB8) and then goes to `math_cos` and `math_sin`.
- **What it does:** 0.0175 stands for pi / 180 = 0.0174533; it is 0.27% too large.
- **Effect:** the angle the cosine and sine get grows wrong with the heading: about 0.5 degree off at 180
  degrees, about 1 degree at 360. Whether that is visible, and what the vector is used for, has not been
  checked.
- **Status in khvcdecomp:** fixed: `Enemy::lunge` multiplies by pi / 180 (`DOUBLE_PI_OVER_180`).

## Enemies never walk straight along an axis (possible)

- **Where:** `enemy_fit_walk` (0x00112e84), which fits a planned walk to the enemy's combat region for
  `enemy_roam` (0x0011c330).
- **What it does:** it halves the step while both halves are larger than 0.1: the X half is tested
  (`bhi`/`bhs` at 0x00112f58, 0x00112f68), then the Y half (0x00112f78, 0x00112f88), and only both
  passing loops. After the loop it steps back by the half once. A walk with one component 0 never
  enters the loop, so stepping back leaves (0, 0) and the walk is refused.
- **Effect:** four of the eight directions in ENEMY_WALK_DIRECTIONS ((-2, 0), (0, 2), (2, 0), (0, -2))
  are always refused. An enemy walking away from the player starts on a diagonal and, when that is refused,
  tries the next direction: every second try fails at once. A random walk is refused only when one of its
  two remainders is exactly the middle value. Whether the source meant "either half is large" cannot be
  told from the binary.
- **Status in khvcdecomp:** fixed: `Enemy::fitWalk` loops while either half is larger than 0.1. Intent not
  proven from the binary: enemies now also walk along the axes, which the original never did.

## The wall check pulls the camera in only flat (possible)

- **Where:** `camera_avoid_walls` (0x0010e280), called by `camera_update` (0x00122b90) for the camera's
  next position.
- **What it does:** it casts a ray from the camera's position toward the next one (all three axes, the
  direction normalised). When something is hit before the end, it computes the pulled-in point as
  position + direction * (hit distance - 1.1) for x, y and z (0x0010e3ac to 0x0010e3d4), but stores only
  x and y (0x0010e3e4, 0x0010e3f8). The z it computed is dropped, so the camera keeps its planned height.
- **Effect:** on a ray that climbs or falls (the camera above or below its old position), the point is
  pulled in horizontally but not vertically, so it is not on the ray, and it can still be inside the
  wall's or ceiling's geometry. How much this shows depends on the levels' geometry and has not been
  checked. The source may have meant it: the height comes from the pitch, which
  `camera_pitch_over_ground` keeps above the ground on its own.
- **Status in khvcdecomp:** fixed: `Camera::avoidWalls` stores the pulled-in z too. Intent not proven from
  the binary: near walls the camera can sit at a different height than in the original.

## A failed lookup can release an animation's controller twice (possible, not seen)

- **Where:** `animations_drop_missing` (0x0010e94c), which frees the animations whose controllers left the
  scene (after `script_command_run`'s loadScene and `app_context_remove_object`).
- **What it does:** the word World Find writes the found controller to is cleared once, before the loop
  over the 100 slots (0x0010e95c), not before each lookup. Find (0x01034e8c) clears it itself through
  `swv_WrapObject`, but when the engine fails before that (the lookup raising, caught by its setjmp), the word still
  holds the previous slot's controller, which was released at 0x0010e9a8.
- **Effect:** that controller is released a second time, which can free an object the scene still uses,
  and the slot whose lookup failed is kept. It needs an engine error inside Find, which the game is not
  known to cause.
- **Status in khvcdecomp:** fixed: `Animations::dropMissing` clears the result before each lookup.

## The screen clear does not check its allocation (possible, not seen)

- **Where:** `screen_clear` (0x0010ea00), which clears the HUD to black (after a script text is removed,
  "!LOADING" hidden, the layout recomputed, and from the timer tick before the 3D view is rendered).
- **What it does:** it copies the screen's rectangle into 8 bytes from `helper_malloc_2` and skips the copy
  when the allocation fails (0x0010ea14 - 0x0010ea20), but then passes the pointer to IGraphics
  ClearRectBg (0x0010ea54) and `helper_free` either way.
- **Effect:** when out of memory, ClearRectBg gets no rectangle. What BREW does then is not known; khvcemu's
  `Graphics.ClearRectBg` would read the rectangle from address 0. The copy itself is not needed: the
  screen's own rectangle could have been passed.
- **The same in the key picker's draw:** `menu_item_draw` (0x00106bd4) copies an enabled key picker's
  rectangle the same way (0x00106c90 - 0x00106ca8) and, when it has the focus, insets the copy by 3
  pixels (0x00106ce8 - 0x00106d18), so with no memory it writes to address 0; both paths then hand the
  copy to `ui_element_draw_box`.
- **And in the item's drawOverChildren:** `menu_item_draw_over_children` (0x00107230) copies every
  item's rectangle the same way (0x00107248) and insets the copy of a button or soft key by 1 pixel
  (0x001072f8 - 0x00107330); an enabled key picker's second copy (0x001073ac) is inset unchecked too
  (0x001073c4 - 0x001073f8).
- **And the HUD's "loading" text:** `hud_create` (0x0010aa8c) adds the text line `text_line_create`
  returns as a child and hides it (0x0010ac38 - 0x0010ac40) without checking it, so with no memory
  it writes to address 4.
- **Status in khvcdecomp:** fixed: `Screen::clear` passes the screen's own rectangle when the copy cannot be
  allocated; `MenuItem::draw` and `MenuItem::drawOverChildren` draw nothing without their copy; `Hud::Hud`,
  `Hud::showLoading` and `Hud::hideLoading` pass over a missing "loading" text.

## The enemies' facing check does nothing (possible)

- **Where:** `enemy_take_hit` (0x0010f2e8), each enemy's take-hit method, called for every enemy of the
  region a player attack is aimed at (`combat_region_hit_enemies`).
- **What it does:** before the range check it computes the direction from the enemy to the player's point
  (`direction_to`, 0x0010f334), the player's heading (`motion_entity_get_heading`, 0x0010f344) and two
  `% 360` (only their divide-by-zero checks are left, `rt_div0` at 0x0010f34c and 0x0010f354), and then
  uses none of them: r0 is overwritten by the next call's arguments.
- **Effect:** the source apparently compared the player's heading with the enemy's direction (an attack
  that hits only in front), but the comparison is gone, so every enemy within the attack's range (squared
  planar distance below 1.0) is hit, whichever way the player faces. Whether the source meant to drop it
  cannot be told from the binary.
- **Status in khvcdecomp:** fixed: `Enemy::takeHit` ignores a hit unless the player faces the enemy: the
  direction from the player's point to the enemy minus the player's heading, wrapped, must be within
  `FLOAT_HIT_FACING_ANGLE` either side. The limit, 90 degrees, is a guess (the binary has no value for it),
  and so is the intent. **Combat is harder than in the original**: an enemy behind the player is no longer
  hit. Set the constant to 180 to get the original behaviour back.

## The world files are removed while they are enumerated (possible, not seen)

- **Where:** `files_remove_by_prefix` (0x0010faa8), called four times by the menus' event 9
  (`FUN_0010888c`, after saving the game) with "island", "wonderland", "agrabah" and "castle".
- **What it does:** it walks the module's folder with IFileMgr EnumInit / EnumNext and calls IFileMgr
  Remove (0x0010fb48) on each matching file inside the same loop, without restarting the enumeration.
- **Effect:** BREW does not say what EnumNext returns after the current file is removed; on a file system
  whose enumeration moves on by position, the file after each removed one can be skipped, so some of a
  world's files would stay behind. khvcemu lists the folder at EnumInit, so there every match is removed.
- **Status in khvcdecomp:** fixed: `AppContext::filesRemoveByPrefix` starts the enumeration again after each
  removal, until a pass removes nothing.

## A blocked move turns by the first crossed edge, not the nearest (possible, not seen)

- **Where:** `collision_shape_turn_direction` (0x00113da4), which `motion_entity_block_move` (0x0010e448)
  asks which way a blocked mover turns (5 degrees per call) to slide along a blocking shape. The test is
  Franklin Antonio's segment intersection ("Faster Line Segment Intersection", Graphics Gems III).
- **What it does:** it tests the move against the shape's edges in vertex order and returns at the first
  edge the move crosses (0x00114090), without comparing where along the move each crossing lies.
- **Effect:** on a concave "poly", or a move long enough to cross two edges, the turn can follow the normal
  of an edge farther along the move than the wall actually hit, so the mover turns the wrong way and stays
  stuck or slides off at an angle. The game's moves are short steps, so this is unlikely to show.
- **Status in khvcdecomp:** fixed: `CollisionShape::turnDirection` tests every edge and takes the one
  crossed nearest the move's start.

## The file reader releases a file manager it never got (possible, not seen)

- **Where:** `progress_read_file` (0x0011b0cc), which reads the save, replay, score and settings files and
  tests whether a level's file is installed (`progress_file_exists`).
- **What it does:** it asks IShell CreateInstance for an IFileMgr into a stack word that holds the `size`
  argument (r3, pushed at entry), and releases that word at the end (0x0011b15c - 0x0011b168) whether or
  not CreateInstance succeeded.
- **Effect:** when the file manager cannot be created (out of memory), the game calls Release through
  whatever is left in the word: `size` (0x800, 0x40, or a leftover) if BREW does not touch it, or a null
  pointer if BREW clears it. Either way it crashes. A file manager is rarely refused, so this is unlikely
  to show.
- **Status in khvcdecomp:** fixed: `Progress::readFile` starts the pointer at 0 and releases it only when it
  was created.

## The saved-progress loader leaks its buffer (small)

- **Where:** `progress_load` (0x0011b178), with no file name (load from the in-memory copy).
- **What it does:** it allocates its 0x800-byte buffer first, then returns 0 when there is no saved copy
  (`saveCopy` is 0) without freeing it. The file path frees it on a failed read.
- **Effect:** 2 KB lost each time the in-memory copy is asked for before a game was saved.
- **Status in khvcdecomp:** fixed: `Progress::load` frees the buffer on that path, and checks its
  allocation.

## A save cut short or a failed rename loses the save (possible, not seen)

- **Where:** `progress_write_file` (0x0011e574), which writes every save: the game (`progress_save`,
  "savegame.dat" / "replaygame.dat"), the records (`records_save`, "scoredata.dat") and the settings
  (`settings_save`, "settings.dat").
- **What it does:** it writes the data to "tmp.dat", then removes the old file and renames "tmp.dat" to
  it. The write fails only when IFile Write returns 0 (0x0011e614 - 0x0011e61c), so fewer bytes than
  asked for still count as written; and the old file is removed (0x0011e644) before the rename
  (0x0011e65c), whose failure only makes the function return 0.
- **Effect:** with the storage full, a partly written "tmp.dat" replaces a good save, which then loads
  cut short. When the rename fails, the save under its name is gone and only "tmp.dat" holds it, which
  nothing reads back. Writing to a temporary file was meant to keep the old save safe; these two cases
  defeat it.
- **Status in khvcdecomp:** fixed: `Progress::writeFile` fails unless the whole size was written; the old
  file is renamed to "bak.dat" until "tmp.dat" has its name, and gets its name back when that rename fails.

## A key with no label shows the previous one (possible, not seen)

- **Where:** `text_expand_key_names` (0x0011ed3c), which puts the player's keys into the help screens'
  and the scripts' texts ("#UP", "#ACTION", ...).
- **What it does:** it copies a label for AVK_0..AVK_9, AVK_STAR, AVK_POUND and the "#VER" code (-1)
  only; any other key code falls out of its binary search (0x0011eec4 - 0x0011ef74) without a copy, and
  the 32-byte label buffer on the stack keeps what it held.
- **Effect:** a control bound to any other key shows the label of the tag replaced before it, or stack
  garbage if it is the first one. The Controls screen's key pickers offer those twelve keys and
  AVK_UNDEFINED (a control with no key), so an unbound control's tag shows a wrong label; the screen
  asks for every key to be bound before leaving (screen_stack_all_keys_bound), which makes this rare.
- **Status in khvcdecomp:** fixed: another key code gives an empty label; the two allocations are checked.

## A trigger's facing angle is not wrapped (possible)

- **Where:** `level_object_update_trigger` (0x001213fc), the onEntry / onExit trigger of a level object
  with a facing angle (its node's user parameter 0x32CA0CC6), run for the player by `game_update_objects`.
- **What it does:** it takes the direction from the player to the object (`direction_to`, 0x00121488 /
  0x00121500) minus the player's heading (`float_subtract`) and tests it against +-facingAngle
  (0x001214a4 - 0x001214b4, 0x0012151c - 0x0012152c) without bringing the difference into -180..180
  (no `wrap_angle`, which the game's other angle code calls).
- **Effect:** facing an object whose direction lies near the +-180 degree line (direction 179, heading
  -179: a difference of 358) counts as facing away, so the player cannot trigger it from that side, or is
  sent out of it (onExit) at once. Whether any level has such a trigger has not been checked. The
  player is also tested against the trigger's shapes as a point (radius 0), which looks meant.
- **Status in khvcdecomp:** fixed: `LevelObject::updateTrigger` wraps the difference into -180..180 before
  both tests.

## A scrolled-out HUD text is never removed (possible, not seen)

- **Where:** `hud_draw` (0x00106398), the HUD's draw method, for a text that scrolls
  (`hud_show_scrolling_text`); slot 3, the munny message, scrolls out when its messageTime runs out.
- **What it does:** a leaving text moves up each frame, and is removed (`hud_remove_text`) when the box's
  rectangle has `dy - y < 0` (0x001066fc - 0x0010671c), its height minus its top. A box moving up has a
  top at or below 0, so that is never true; the intended test was likely `y + dy < 0` (the box wholly
  above the screen).
- **Effect:** the text keeps moving up off the screen and stays allocated until its slot is used again
  (the next munny message removes it), or until its 16-bit y wraps after many minutes and the test
  passes. Nothing shows on screen.
- **Status in khvcdecomp:** fixed: the test is `y + dy < 0`.

## The download bar divides 0 by 0 before the size is known (possible, not seen)

- **Where:** `menu_item_draw_over_children` (0x00107230), drawing the download progress bar
  (MENU_ITEM_PROGRESS_BAR, created by `menu_item_create` at 0 of 0).
- **What it does:** its filled width is the bar's width times progressValue / progressMaximum, computed
  with the helper `f_op` (FO_DIV, 0x00107718) on doubles; while progressMaximum is still 0 that is 0 / 0,
  a NaN, which `double_to_float`, `float_multiply` and `float_to_int` then turn into the width (minus 2)
  handed to IGraphics ClearRectBg (0x00107794).
- **Effect:** if the bar is drawn before the download's size arrives, the filled width is whatever
  `float_to_int` makes of a NaN, so the bar can show full, empty or spill out of its frame for that
  moment. Whether the menu draws it that early has not been checked.
- **Status in khvcdecomp:** fixed: while `progressMaximum` is 0 only the bar's frame is drawn.

## A boss with no visible marker divides by zero (possible, not seen)

- **Where:** `boss_combat_region_pick_marker` (0x00114638), which the boss's hitspheres call to choose
  the marker (one of the level objects its level data names) they aim at next (FUN_00114c00,
  FUN_00121c6c).
- **What it does:** it lists the visible markers (`level_object_is_visible`) and returns one at a random
  number % their count, through `rt_sdiv` (0x001146d8), without checking the count.
- **Effect:** when every marker is hidden (the script's setVis can hide level objects), the count is 0
  and `rt_sdiv` goes to the divide-by-zero handler (`rt_div0_raise`: SIGFPE), which ends the
  application. Whether any level can hide all of a boss's markers has not been checked.
- **Status in khvcdecomp:** fixed: `BossCombatRegion::pickMarker` then picks among all the markers (0 when
  the region has none).

## A better score for a known level is not saved at once (possible)

- **Where:** the level summary (event 0x75 of the menus, `FUN_00101ad8`) and `progress_set_record`
  (0x0011fddc).
- **What it does:** the summary saves the records (`records_save`, "scoredata.dat") and only then, when
  the level's score beats its record, stores the new best (`progress_set_record`, called at 0x00102dc4).
  `progress_set_record` saves the records itself only when it adds a new record; an existing record is
  updated in memory and returns without saving.
- **Effect:** a better score on a level that already has a record reaches "scoredata.dat" only with the
  next save of the records (the next level summary, or the ranking list's download). If the game is
  closed before that, the improvement is lost; a first score for a level is saved at once.
- **Status in khvcdecomp:** fixed: the level summary saves the records after it stores the new best, not
  before.

## A camera that stands still reads an unset byte (small)

- **Where:** `camera_avoid_walls` (0x0010e280), called by `camera_update` on every frame.
- **What it does:** it casts a ray from the camera's position toward its next one (`Group.pick`) and tests a
  byte on its stack that the pick sets when it hits. When the camera does not move the direction is 0; the
  engine refuses such a ray and returns an error without writing the byte, and the error is not looked at. So
  the test reads whatever the stack held.
- **Effect:** when the byte happens not to be 0, the distance of an earlier hit is used and the yaw is worked
  out again from the positions, which can turn the camera by under 0.001 degrees and change a few pixels. Seen in 2
  of 14 random plays of 75 seconds.
- **Likely intent:** no hit.
- **Status in khvcdecomp:** fixed: `Camera::avoidWalls` clears the byte before the pick.

## A script's terrain level is returned without saying it was found (possible)

- **Where:** `game_get_surface_height` (0x00114240), asked for the ground with `useTerrainLevel` by
  `character_*` (the climb and fall), `motion_entity_begin_move_to` and two script commands.
- **What it does:** when a script has set a terrain level it returns that level at once, before `*found` is
  written. Its callers then test their own `found`, which they never set.
- **Effect:** whether the level counts as ground depends on what the stack held. It only happens in a level
  whose script sets a terrain level. Found by reading and by random tests; not seen in play.
- **Likely intent:** the level is the ground.
- **Status in khvcdecomp:** fixed: `Game::getSurfaceHeight` sets `*found` with the terrain level.
