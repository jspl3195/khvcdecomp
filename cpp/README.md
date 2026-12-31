# cpp/: kh.mod and swv21brew.mod rewritten as C++98

The C listings `kh_mod.c` and `swv21brew.c` read like ARM ADS/RVCT C++ compiled for BREW (relative vtables,
`this`-first method families, `type_create` / `type_destroy` and `swvClass_Construct` / `swvClass_Destroy`
pairs, `helper_malloc` / `swv_New` as `operator new`, the ARM C library's soft-float, division and signal
routines). This tree is those programs written back as C++: classes with members, constructors, destructors
and virtual methods; native `float` / `double` / `long long`; `new` / `delete`; the BREW and Swerve
interfaces as abstract classes. It builds into `build/cpp/kh.mod` and `build/cpp/swv21brew.mod` (`make cpp`),
drop-in modules like the C build (same entry, same BREW and engine ABI, self-relocating, load anywhere).
libpng and zlib stay C (`libpng/`, `zlib/`): the engine module links the same archives as the C build.

The tree is **generated** from the C listings: `kh_mod/` by `tools/cpp_convert.py`, `swv21brew/` by
`tools/cpp_convert_swv.py` (`python tools/cpp_convert.py`, `python tools/cpp_convert_swv.py --emit` from
the repository root; `KH=<root>` overrides the location). Hand corrections live in the scripts' tables
(`PATCHES` in the first, the `HAND_*` tables in the second) and are re-applied on every run: do not edit the
output by hand. The C tree stays the reference and keeps its rules (C90, floats as `uint32` bits, two-word
64-bit types); this tree alone may use `float`, `double` and `long long`, as the original source did (the
splits were the compiler's r0:r1 convention, not the author's).

The first part of this file is about kh.mod; the engine follows under "swv21brew.mod".

## Files

| File | What it is |
|---|---|
| `kh_mod/kh_mod.hpp` | the 31 classes, the free functions and the BREW glue prototypes; every member ends in `/* c_name, 0xADDR */` |
| `kh_mod/kh_data.hpp` | the named constants and the read-only tables of `kh_mod.h`, typed `float` / `double` where the code reads them so |
| `kh_mod/*.cpp` | one file per class (or group of free functions), the listing's banners and comments kept |
| `kh_mod/NAMES.md`, `kh_mod/names.json` | C name → C++ form (class, method, kind) and address, for readers and for the harness |
| `kh_mod/layout_check.cpp` | compile-time checks that every class has the binary's object size and field offsets |
| `brew/brew.hpp`, `brew/swerve.hpp` | the BREW interfaces (IShell, IDisplay, the helper table, ...) and the Swerve engine interfaces (ISwerve, ISwerveObject and the object vtables kh.mod calls) as abstract classes in ABI slot order, no virtual destructors |
| `rt/rt.hpp`, `rt/rt.cpp` | the run-time the compiler needs: `operator new` / `delete` over the helper table (`throw()`, so `new T` yields 0 on failure as the listing's prologues did), `memcpy`, `memset`, `__cxa_pure_virtual`, and `Math::` (IEEE sqrt, fmod, remainder from fdlibm, the word accessors) |
| `swv21brew/swv21brew.hpp` | the engine's 109 classes (the JSR-184 tree under `Object3D`, the arrays, the renderer, the loader), the `swv::` free functions, the `api::` BREW wrappers and the glue prototypes; every member ends in `/* c_name, 0xADDR */` |
| `swv21brew/swv_data.hpp` | the engine's named constants (the `WORD_HEXADECIMAL_*` / `INTEGER_*` / `FLOAT_*` names are literals in the code; the `*_LOW_WORD` / `*_HIGH_WORD` pairs are doubles) |
| `swv21brew/*.cpp` | one file per class (or group of free functions), the listing's banners and comments kept |
| `swv21brew/hand/` | hand-written code the listing has no C form for: `cleanup_holder.hpp` (the `swvCleanupHolder_*` template instances as `CleanupHolder<T>`), `runtime.hpp`, `clib.cpp` (the C run-time zlib and libpng call: the helper table's malloc / free, memcpy / memset, memcmp, `__rt_udiv` / `__rt_sdiv`) |
| `swv21brew/NAMES.md`, `swv21brew/names.json` | C name → C++ form (class, method, kind) and address, for readers and for the trace tools |
| `swv21brew/layout_check.cpp` | compile-time checks that every engine class has the binary's object size and field offsets |

## Mapping rules (what `tools/cpp_convert.py` does)

- **Classes** come from `kh_types.h`'s structs; the 8 relative vtables of the binary (0x00101650–0x00101743)
  give the virtual methods, in slot order; `UIElement` → `TextLine`, `TextBox`, `MenuItem`, `Screen` →
  `Hud`, ...; `Hitsphere`; `Enemy`. kh.mod's own classes get virtual destructors (gcc gives a destructor
  two slots, so these tables are not the binary's layout: no other module calls them). Fields keep their
  offsets; a derived struct's copy of a base field becomes the base's (`FIELD_ALIAS`, e.g.
  `Character.field_88` → `LevelObject.updateTime`); named fields are promoted into `unknown_` padding.
- **Methods**: `type_method(self, ...)` whose first parameter (or, for `*_create`, whose result) is the
  class → a member; the name-prefix class wins when it derives from the parameter's class
  (`menu_item_create` is `MenuItem::MenuItem`, not a `UIElement` method). `type_create(0 or self, ...)` →
  constructor (`new Type(...)` or placement on an embedded object); `type_destroy(self, freeIt)` → destructor,
  `freeIt` → `delete`. A few are renamed to read as methods (`RENAME`: `ui_element_draw` → `render`,
  `screen_handle_key` → `dispatchKey`, `character_drop` → `dropItem`, `screen_stack_top` → `topScreen`,
  `motion_entity_move_to` → `beginMoveTo`, `boss_combat_region_throw` → `throwHitsphere`).
- **Virtual calls** `(*((const XVtbl *)o->vtable)->slot)(o, ...)` → `o->slot(...)`; engine calls through
  `->pvt` → calls on the abstract interface classes; BREW helper calls keep the table (`g_pHelperFuncs`).
- **Floats**: a fixed-point inference over the whole listing (parameters ↔ arguments, assignments, returns,
  comparisons, engine slot signatures, the `FLOAT_*` / `*_LOW_WORD` constants, the word tables read as
  floats) types every `uint32` that carries a float as `float` and every `float64` as `double`; the
  soft-float calls become operators, the comma-form compares `(float_compare_greater(a,b), FLOAT_GT(a,b))`
  become `a > b`, `WORD_HEXADECIMAL_XXXXXXXX` becomes the literal (a float literal in float context, e.g.
  `999999.0f`), `x ^= 0x80000000` becomes negation, `int_to_float` of an unsigned-typed value becomes
  `(float)(int32)x` (the routine was signed). `MAKE_WORDS` / `MULTIPLY_WORDS` / ... → `long long`. A float
  assigned `(uint32)e` keeps `e`'s value when `e` is a float (the cast was the vtable slot's word type) and
  takes its bits otherwise (`Math::floatFromBits`: the listing's register leftovers, e.g. `MotionEntity::setup`).
  The inference reports (`WARN int-typed ...`) a field the C headers type as an integer but the code hands
  to a soft-float routine: the C header is wrong and is fixed there (so `Character.field_290`).
- **Dropped: the compiler's and library's run-time** (49 functions, each listed in `kh_mod/NAMES.md` with
  its address): `rt_div0` 0x00100104, `memset` 0x00100110, `memcpy` 0x00100168, `memcpy_word_aligned`
  0x0010021C, `rt_sdiv` 0x00100288, `rt_udiv` 0x0010035C, `set_errno` 0x00100A38, `rt_div0_raise`
  0x00100A4C, `float_raise_exception` 0x001013E0, `raise_signal_and_exit` 0x00101440, `raise_signal`
  0x00101458, `semihosting_exit` 0x001014BC, `default_signal_handler` 0x001014D4, `debug_write_char`
  0x00101638, `helper_free` 0x0010C290, `helper_malloc` 0x0010CF4C, `helper_malloc_2` 0x0010CF64,
  `kh_GetErrnoPtr` 0x0010CF7C, `kh_GetFpStatusPtr` 0x0010CFA0, the soft-float `float_*` (0x00126248–
  0x001269CC) and `double_*` (0x0012479C–0x00125CD0) routines, and the three `thunk_*` tail-call stubs.
  Their work is done by the compiler (`/`, `%`, `new`, `delete`, `float` arithmetic, `=` of structs). The
  `VTABLE_*` arrays and the `DOUBLE_DIVIDE_RECIPROCALS` table go with them. `errno` is not set by the
  fdlibm `Math::` functions (the original's `set_errno` through the applet's errno word).
- **Register leftovers**: where the C returned what happened to be in r0 (the listing documents each), the
  C++ either returns nothing (`Enemy::roam`, 0x0011C330) or the same value explicitly
  (`AppContext::userParameterGetText`, 0x0011448C: `return (int32)this`; `LevelObject::updateTrigger`,
  0x001213FC; `Enemy::hopperTurn`, 0x0011D28C). The harness normalises these when comparing.
- **Hand-typed accesses** (in `PATCHES`): the raw-offset reads of `Hud` in `script_command.cpp`, of `Game`
  in `brew_glue.cpp` / `boss_combat_region.cpp` / `hud.cpp`, of `Screen` in `screen_stack.cpp`, of
  `LevelObject` in `camera.cpp`; `KHApp.pGame` is retyped `Game *`; the `AppContext` number union holds a
  `double`; `Enemy::roam` keeps the elapsed time as both an integer and a float.
- **BREW glue** (`AEEMod_Load`, `AEEClsCreateInstance`, the IModule / IApplet vtable functions, the event
  handler) stays `extern "C"` with the C structs; the engine memory setup keeps the `cpsr_read` / `cp15_*`
  helpers of `rt/insn.S`.

The script prints the warnings it could not resolve itself; the expected ones are the `ISwerveObjectVtbl`
sizeof (the C's opaque interface), the `element ['box']` interface-call form and the `SUSPECT` hex
literals (BREW event codes, class ids and hashes that look like float bit patterns but are not).

## Verification: `tests/wrap_cpp.py`

The per-function harness of the C listing, ported to the C++: the original kh.mod runs under unicorn with
every callee stubbed and logged; the C++ method under test is compiled for the host with
`g++ -m32 -std=gnu++98 -O0 -fno-rtti -fno-exceptions -msse2 -mfpmath=sse` (WSL) in a generated program
that stubs every other method, constructor, destructor, virtual slot and allocation with the same scripted
answers; the memory image, the return value and the call log are compared case by case.

```sh
python tests/wrap_cpp.py tests/wrap_cfg/k7.py 200        # one round, 200 cases; exit code 0 when the same
python tests/wrap_cpp.py tests/wrap_cfg/k1.py 100 --only 2   # one function of the round
for f in tests/wrap_cfg/k*.py; do python tests/wrap_cpp.py $f 100 | tail -1; done
```

Environment: `KHMOD` (the original kh.mod, default the dump in khvcemu), `WSL_DISTRO` (default
Ubuntu-24.04), `DUMPEXP=<file>` to write every expected line to a file, `WL` the report's line width. The
report prints the first six differing cases (expected line, host line, and the differing words). The 110 round
configurations in `tests/wrap_cfg/` are the C harness's (84 functions); each names the C functions and the
harness maps them through `kh_mod/names.json` (`this` at the C's self index, the C argument order for the
stubs). Host-side differences the harness levels: every float NaN is read as ARM's default `0x7fc00000` on both
sides (x86 keeps an operand's payload and sign, ARM's library does not); float-to-integer casts in the
function under test run with ARM semantics (NaN gives 0, out of range saturates; x86 gives 0x80000000);
a case that faults, loops without end or runs out of log on either side is skipped and counted. Further
normalisations: `set_errno` entries are dropped; `x_destroy(p, flag)` of a class
with a virtual destructor is `~(p)` + `helper_free(p)`; gcc's extra base-class constructor / destructor
entries on the same object are folded into the derived call (checked against the class tree, the `delete`
flag carried over); `new Cls(...)` of a stubbed class is logged and answered as the C stub `cls_create(0, ...)`
was (no allocation entry, the scripted result); a round's functions that are compiler run-time in the
C (the `thunk_*` tail calls, the soft-float entry points) are skipped with a note; the pointer region
sits at the emulator's address on the host (`mmap`), so pointer values agree. Each run works in a fresh
`build/wrap/<round>/r<time>_<pid>/` (WSL's drive cache once served a previous run's files for a name just
rewritten from Windows, a whole-round "DIFF" that vanished on rerun). `tests/wrap_cfg/insnlib.py`
gives the cp15 / cpsr helper definitions for the memory-caching round (k86), `k85.py` the shared base of
the k85* rounds; a config reaches a sibling through `CFGDIR`.

Status (2026-12-31): all 110 rounds run against the generated tree; 109 report "same" on 100 cases each
(round k82 holds only run-time functions and has nothing to run; in round k30 two cases fault in the
binary with that configuration and are skipped on both sides). `make test-cpp` (from Windows) runs the
whole sweep, about half an hour.

Return values the listing documents as register leftovers (`enemy_turn`, `enemy_between_turns`,
`enemy_hopper_turn`) are not compared. The host build is a different compiler and ABI, so what is compared
is the program's meaning (memory, results, the sequence of calls), not code.

## swv21brew.mod: the engine (`tools/cpp_convert_swv.py`)

The engine is the larger half: 1,495 C functions in 109 classes, with the native object model of ARM ADS C++.
A native object carries two vtable pointers (the class's own table at +0, the `RootInterface` table at +4,
followed by the reference count at +8); `Object3D` derives from `RootObject` and `RootInterface`, so a
`static_cast<RootInterface *>(object)` is the listing's `object + 4`, and the BREW wrappers keep that
`+ 4` pointer in `pNative`. The script derives the class tree from the 126 static vtables
(`swv_vtables.h`, the slot each class fills, the `GetType` answers), the struct layouts from `swv_types.h`
and the field accesses of the code, and then rewrites every function:

- **Kinds** (`names.json`): 356 methods, 262 virtual methods and 89 virtual destructors (in the slot order
  of the original tables, so the compiler's tables dispatch the same way; the tables themselves are the
  compiler's now, the ROPI tables of `rt/swv_vtables.S` are not linked), 75 constructors, 12 destructors,
  84 static methods, 125 `swv::` free functions, 292 `api::` wrappers (the ISwerve / ISwerveObject slots
  kh.mod calls, `extern "C"` ABI kept), 94 BREW glue functions, 11 `Math::` routines (the ARM library's
  fdlibm `cos`, `sin`, `tan`, `sqrt`, ..., kept and credited), 95 dropped.
- **Dropped: the compiler's and library's run-time**, each listed in `swv21brew/NAMES.md` with its address:
  the soft-float `swv_f*` / `swv_d*` and the `ll_*` 64-bit helpers (→ `float`, `double`, `long long`
  operators), `swv_rt_sdiv` / `swv_rt_udiv` / `rt_div0` (→ `/`, `%`), `swv_memcpy` / `swv_memset` /
  `swv_memcpy_word_aligned` / `rt_memclr_w` (→ `memcpy`, `memset`, assignment), `swv_vec_ctor` /
  `swv_vec_dtor` / `swv_vec_new` / `swv_vec_delete` (→ `new T[n]`, `delete[]`), `swv_New` and the helper
  thunks (→ `operator new` / `delete`), `rt_pvfn` (→ `__cxa_pure_virtual`), the this-adjusting thunks, the
  `swvCleanupHolder_*` instances (→ `hand/cleanup_holder.hpp`), `set_errno` and the signal group, and the
  second copy of `swvCleanupFrame_Destroy`. `swv_setjmp` / `swv_longjmp` stay (`rt/setjmp.S`): the engine's
  error frames are its own code, not the compiler's.
- **Arithmetic**: the same fixed-point float inference as kh.mod's over the whole engine (parameters ↔
  arguments, fields, returns, the `FLOAT_*` constants, the matrix / vector routines); `Vec3` and `Matrix4`
  are structs of `float`, a pointer the listing stepped in words (`v + 3`) becomes a step on their floats
  (`(float *)v + 3`), a word array read under a float operator becomes `Math::floatFromBits` of each word.
  `-Wfloat-conversion -Wconversion` over the tree reports no int ↔ float conversion.
- **Fields and arrays**: the engine's dynamic arrays (`Array` {vptr, items, count, capacity} and its
  element-typed subclasses, `HalfwordArray`, `TriangleStripArray`, ...) are classes; `items` is `uint8 *`
  in the base and read through the subclass's element cast; member objects (an array inside a class) are
  members, so `&this->lights` replaces `this + 0xf4`.
- **Hand tables** (`HAND_*` in the script): method names the automatic naming gets wrong (`HAND_METHOD`),
  parameter types and classes (`HAND_PARAM_TYPE`, `HAND_PARAM_CLASS`, `HAND_NOCLASS` for a `buffer` that is
  bytes, not a `VertexBuffer`), member objects and field types / counts / names the detection misses
  (`HAND_MEMBERS`, `HAND_FIELD_*`, `HAND_LAYOUT`), the class a guarded downcast means (`HAND_VCAST`,
  `HAND_DOWNCAST`).
- **Debugging the script**: `python tools/cpp_convert_swv.py --emit --trace <C function>` prints the
  function after every pass; `--why <C function>` prints why each variable got its class; `--report` the
  class model.

### Verification

The engine has no per-function harness port (the kh.mod harness `tests/wrap_cpp.py` is kh.mod-specific:
relative tables, `kh_data.hpp`, the 0x00100000 base; the engine would need the two-pointer object model,
the static tables of the binary side and the error frames modelled). The C++ engine is checked at run
time instead, on the whole program:

```sh
python tests/load_test.py build/cpp/swv21brew.mod 0x01000000 0x0102bbfc 0x02400000
python tests/run_test.py --swv build/cpp/swv21brew.mod --world                              # original kh.mod
python tests/run_test.py --kh build/cpp/kh.mod --swv build/cpp/swv21brew.mod --world        # both C++
```

Status (2026-12-31): both modules build; the load test passes; the three `run_test` mixes reach the title
and the first level with no CPU fault; the title frame and the first level's frame three seconds in, drawn
by the C++ engine, are pixel-identical to the original engine's (220×176 RGB565, 0 pixels differ), with the
original kh.mod and with the C++ one. The bugs the run-time comparison found and the script now handles:
a strip length read as a byte (the subclass field after a downcast), a bone matrix pointer cast binding
(`(Matrix4 *)entry + 0x12`), a `Vec3` pointer stepped in structs instead of floats (the pick segment stack),
the RootInterface part of a member or dereferenced pointer (`intersected + 4`, `*slot + 4`) stepped in
objects instead of bytes, a float operator over two word reads taken as word arithmetic.

Open: the per-function harness for the engine; `sprite3d.cpp`'s pick segment pointer stays `const uint32 *`
(correct, read through `Math::floatFromBits`); the renderer's per-vertex slots (0x11c bytes at +0x408) and
the raster's texture-unit state (0x34 bytes at +0x158) are still raw offsets; a `RenderList` element struct;
`Array<T>` as a template.
