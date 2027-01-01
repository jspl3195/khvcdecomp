# khvcdecomp

A decompilation of KH V-CAST, the BREW game, into C++.

This repository contains no game assets, only C++ (and, for zlib and libpng, C) reconstructed from the game's machine code. The decompilation was made with the help of AI, working on the output of [Ghidra](https://github.com/nationalsecurityagency/ghidra). Function names and types are recovered over time; a `GUESS:` comment marks a name or meaning that is inferred, not certain. The code builds into working BREW modules with the GNU ARM toolchain (see [Building](#building)); it has not been built against the BREW SDK, and the build is a functional reconstruction, not a byte-identical one. The bugs found in the game's own code are fixed here, so in those places the rebuilt game does not behave as the original: see [Game bugs](#game-bugs).

**The decompilation is still a work in progress.**

Many thanks to [khvcemu](https://github.com/khrecast/khvcemu) for its precious inputs, which made this work possible.

## Contents

| File | What it is |
|---|---|
| `kh_mod/` | kh.mod, the game applet: `kh_mod.hpp` (the classes, free functions and BREW glue), `kh_data.hpp` (constants and read-only tables), one `.cpp` per class, `NAMES.md` / `names.json` (listing name, C++ form, address), `layout_check.cpp` (object sizes and field offsets) |
| `swv21brew/` | swv21brew.mod, the Swerve 3D engine 2.1 the game loads: the same layout (`swv21brew.hpp`, `swv_data.hpp`, `swv_types.hpp`), plus `hand/` (the cleanup holder template, run-time pieces, the C run-time zlib and libpng call) |
| `brew/` | the BREW and Swerve interfaces as abstract classes in ABI slot order |
| `rt/` | the run-time the compiler needs (`rt.cpp`, `rt.hpp`: `new` / `delete` over the helper table, `memcpy`, `memset`, `Math::`) and the assembly: entry stub, status-register / cp15 helpers, the engine's setjmp / longjmp |
| `zlib/` | the module's zlib 1.1.4 (22 functions, the inflate side), split into upstream's files, with its own [README](zlib/README.md) and licence; built into `build/libz.a` |
| `libpng/` | the module's libpng 1.2.0 (60 functions, the read side), with its own [README](libpng/README.md) and licence; built into `build/libpng.a` |
| `common.h`, `brew_types.h` | types shared with the C libraries |
| `Makefile`, `mk/`, `ld/`, `tools/mkmod.py` | the build: flags, per-module and per-library rules, linker script, the ELF-to-.mod step |
| `tests/` | `load_test.py`, `run_test.py`, and `wrap_cpp.py` with its round configurations `wrap_cfg/` and `kh_protos.json` |
| `GAME_BUGS.md` | the bugs found in kh.mod's own code: what the original binary does, and how each is fixed here |

Each function starts with a banner that gives its address in the module and its offset in the file:

```c
/* ==== 0x00124954  (file offset 0x24954)  double_add ==== */
```

The code began as a C90 listing (`kh_mod.c`, `swv21brew.c`) in which every function was checked against the binary under emulation. The C++ was derived from it and replaced it; the listing is in the history (commit 23fcf2a). Comments that say "the listing", or name those files, mean that version.

## Code and conventions

The originals were C++ built with ARM ADS / RVCT: relative (ROPI) vtables, `this`-first method families, constructor / destructor pairs, `helper_malloc` as `operator new`. The code is that program written back as C++98, freestanding, without exceptions, RTTI or the standard library.

- **Classes.** kh.mod: `UIElement` with `TextLine`, `TextBox`, `MenuItem`, `Screen` (and `Hud`), `Hitsphere`, `Enemy` and the rest, with virtual methods in the slot order of its 8 vtables (0x00101650–0x00101743). Its classes have virtual destructors, so these tables are not the binary's layout; no other module calls them.
- **The engine's object model.** A native object has the class's vtable pointer at +0 (`RootObject`), for classes other code holds a second one at +4 (`RootInterface`), then the reference count. `static_cast<RootInterface *>(object)` is the pointer `ISwerveObject.pNative` holds. The virtual methods keep the slot order of the original tables.
- **ABI interfaces** (`brew/`) have no virtual destructor, so their slots match what the other module calls.
- **Types.** Floating point is `float` / `double`, 64-bit integers `long long`: the two-word forms of the binary are the compiler's r0:r1 convention.
- **Run-time code.** The ARM run-time of the original (soft float, `__rt_sdiv` / `__rt_udiv`, `memcpy` / `memset`, the array construction helpers, signals, thunks) is left to the compiler. Each dropped routine is listed with its address in the `NAMES.md` files; some still appear under [Known code](#known-code) as descriptions of the binary.
- **Layout.** Every class keeps the binary's object size and field offsets, checked at compile time by `layout_check.cpp`.
- **Open items.** The renderer's per-vertex slots and the rasteriser's texture-unit state are still accessed by raw offset; the render list has no element struct; the dynamic arrays could be one `Array<T>` template.

## Dependencies

The code shows it was built against these libraries. Their code is kept in C in `zlib/` and `libpng/`, in upstream's files, and linked back as `build/libz.a` and `build/libpng.a` (each directory's README has the address-to-file table and the licence). Their types and prototypes are in `zlib/zlib.h` and `libpng/png.h`, which the engine includes:

| Library | Module | Evidence |
|---|---|---|
| libpng 1.2.0 | swv21brew.mod (the PNG decoder) | the version string `"1.2.0"` (0x0103FAA4) the engine's loader passes to `png_create_read_struct` (0x0103586C), which compares it with its own `png_libpng_ver` `"1.2.0"` (0x0103FED0) for its "Incompatible libpng version in application and library" check, and every routine of the read path matching libpng 1.2.0's source (`png_read_info`, `png_read_row`, `png_read_end`, the chunk handlers, `png_sig_cmp`, `png_error`, `png_malloc`, `png_combine_row` and the rest). It carries CVE-2004-0597: `png_handle_tRNS` (0x01036838) checks a palette image's tRNS length against the palette only when PLTE came first, so a tRNS chunk longer than 256 bytes before PLTE overruns its 256-byte stack buffer (fixed in libpng 1.2.6); the code keeps this behaviour |
| zlib 1.1.4 (libpng 1.2.0 came with 1.1.3) | swv21brew.mod (libpng's inflate and CRCs) | zlib's ZLIB_VERSION `"1.1.4"` (0x0104004c), which `inflateInit2_` checks, and the `"1.1.4"` libpng and the engine pass to `inflateInit_` (0x0103faf0, 0x0103fa60); `huft_build`'s Z_DATA_ERROR on its table-space (MANY) overflow, which 1.1.3 returned as Z_MEM_ERROR; libpng's "zlib version error" / "zlib memory error" messages, `adler32`, and `crc32` in its byte-wise DO1 / DO8 form with the static `crc_table`, which zlib 1.2.0 replaced |

## Known code

Some routines are known code, recognised from their structure. Their comments name the source (the zlib and libpng routines are in `zlib/` and `libpng/` since the split; the table keeps calling them swv21brew's, the module they come from):

| Routine | Source |
|---|---|
| `AEEMod_Load` (0x00100000), `AEEStaticMod_New` (0x00101a18), `AEEMod_CreateInstance` (0x00101998), `AEEMod_AddRef` (0x00101984), `AEEMod_Release` (0x001019cc), `AEEMod_FreeResources` (0x001019c8), `AEEClsCreateInstance` (0x0010191c), `AEEApplet_New` (0x00101760), `AEEApplet_AddRef` (0x00101744), `AEEApplet_Release` (0x00101898), `AEEApplet_HandleEvent` (0x00101758) | the BREW SDK's generic module and applet code, AEEModGen.c and AEEAppGen.c (Qualcomm), linked into every BREW module |
| `collision_shape_turn_direction` (0x00113da4) | Franklin Antonio's segment intersection test, "Faster Line Segment Intersection", *Graphics Gems III* (1992) |
| the double-precision `acos`, `sin`, `cos` and their kernels | fdlibm: `__ieee754_acos`, `__ieee754_rem_pio2`, `__kernel_sin`, `__kernel_cos`, `sin`, `cos` |
| swv21brew's `math_cos` (0x01000550), `math_sin` (0x01000728), `math_tan` (0x01000880), `math_frexp` (0x01000F1C), `math_kernel_cos` (0x01000D48), `math_kernel_sin` (0x01001474), `math_kernel_tan` (0x010015EC), `math_rem_pio2` (0x01000F94), `math_polynomial` (0x01001A58), `math_sqrt` (0x01000810) and `set_errno` (0x01000938) | fdlibm: `cos`, `sin`, `tan`, `frexp`, `__kernel_cos`, `__kernel_sin`, `__kernel_tan`, `__ieee754_rem_pio2` (with the ARM library's own reduction for the largest arguments), Horner's rule, `sqrt`'s domain check; and the ARM C library's `__set_errno`. All but `math_tan`, `math_kernel_tan` and `math_frexp` are kh.mod's `math_*` and `set_errno`, byte for byte but for the branch offsets (`math_sqrt` compiled a little differently) |
| `rt_div0`, the word `memcpy` / `memclr`; swv21brew's `swv_memcpy_word_aligned` (0x01000188), `rt_memcpy` (0x01000c94), `rt_memclr_w` (0x01000130) and `rt_memset` (0x01000c54) | the ARM C library: `__rt_div0`, `__rt_memcpy_w`, `__rt_memclr_w`; `__rt_memcpy_w`, `__rt_memcpy` (certain from its shape), `__rt_memclr_w`, GUESS: `__rt_memset` |
| swv21brew's `ll_mul` (0x0100094c) and `ll_mul_int` (0x01000028) | the ARM C library's 64-bit multiply, `_ll_mul` (`__aeabi_lmul` in later ABIs) |
| swv21brew's `ll_sdiv` (0x01000030) and `ll_udiv` (0x01000964) | the ARM C library's 64-bit division, `_ll_sdiv` and `_ll_udiv` (`__aeabi_ldivmod`, `__aeabi_uldivmod` in later ABIs) |
| swv21brew's `swv_rt_sdiv` (0x010001f4), `swv_rt_udiv` (0x010002c8) and `swv_rt_div0` (0x01000c44) | the ARM C library's integer division `__rt_sdiv`, `__rt_udiv` (quotient and remainder) and its divide-by-zero path (`__rt_div0`, SIGFPE) |
| swv21brew's `swv_ddiv` (0x0103DB7C), `swv_drdiv` (0x0103DB5C), `swv_ddiv_mantissas` (0x0103DE24) and `swv_dflt` (0x0103E23C) | the ARM C library's soft-float double divide and int -> double conversion: fplib `_ddiv`, `_drdiv` and `_dflt` (`__aeabi_ddiv`, `__aeabi_ddrdiv`, `__aeabi_i2d` in the run-time ABI) and the divide's mantissa division (GUESS: name), byte for byte kh.mod's `double_divide`, `double_reverse_divide`, `double_divide_mantissas` and `int_to_double` |
| swv21brew's `swv_d2f` (0x0103D3D4), `swv_dadd` (0x0103D58C), `swv_drsb` (0x0103D778), `swv_dsub` (0x0103D7BC), `swv_dcmp_a` (0x0103E10C), `swv_dfix` (0x0103E18C), `swv_dcmp_b` (0x0103E26C), `swv_dcmp_c` (0x0103E2EC), `swv_dmul` (0x0103E36C), `swv_drem` (0x0103E620), `swv_dsqrt` (0x0103E908) and `float_raise_exception` (0x010019E0) | the ARM C library's soft-float doubles: fplib `_d2f`, `_dadd`, `_drsb`, `_dsub`, the compares (`__aeabi_cdcmpeq`, `__aeabi_cdcmple`; GUESS: ADS `_dcmpeq`, `_dcmpge`, `_dcmple`), `_dfix`, `_dmul`, `_drem`, `_dsqrt` (`__aeabi_d2f`, `__aeabi_dadd`, `__aeabi_drsub`, `__aeabi_dsub`, `__aeabi_d2iz`, `__aeabi_dmul` in the run-time ABI) and its floating-point exception routine, byte for byte kh.mod's `double_to_float`, `double_add`, `double_reverse_subtract`, `double_subtract`, `double_compare_equal`, `double_to_int`, `double_compare_greater`, `double_compare_less`, `double_multiply`, `double_remainder`, `double_sqrt` and `float_raise_exception` |
| swv21brew's `swv_memcmp` (0x01000080) | `memcmp` (GUESS: the ARM C library's, from its shape) |
| swv21brew's `swv_abs` (0x0102EDB4) | `abs` (GUESS: the ARM C library's, from its shape) |
| swv21brew's `swv_InvSqrt` (0x0102F3E4) | the fast inverse square root (the bit trick of Quake III Arena's `Q_rsqrt`), here with the magic 0x5F374800 instead of 0x5F3759DF and two Newton steps |
| swv21brew's `swv_FixedAtan` (0x0102EE88) | W. J. Cody and W. Waite's ATAN (*Software Manual for the Elementary Functions*, 1980: the reductions by 1/x and (sqrt(3) x - 1)/(x + sqrt(3)), the rational P(g)/Q(g) with their p0 - p3, q0 - q3), in 16.16 fixed point |
| swv21brew's `adler32` (0x0102cc94) | zlib's `adler32` (Mark Adler's checksum: BASE 65521, NMAX 5552) |
| swv21brew's `huft_build` (0x01030624) and its tables `cplens`, `cplext`, `cpdist`, `cpdext` (0x010411f4, 0x01041270, 0x010412ec, 0x01041364) | zlib 1.1.4's `huft_build` (inftrees.c, Mark Adler; inflate's Huffman decoding tables) |
| swv21brew's `inflate_trees_bits` (0x0103278c), `inflate_trees_dynamic` (0x01032858), `inflate_trees_fixed` (0x01032a28) and its tables `fixed_tl`, `fixed_td` (0x010413dc, 0x010423dc) | zlib 1.1.4's `inflate_trees_bits`, `inflate_trees_dynamic`, `inflate_trees_fixed` and inffixed.h's tables (inftrees.c, Mark Adler) |
| swv21brew's `inflate_flush` (0x01032658) and the table `inflate_mask` (0x010425cc) | zlib 1.1.4's `inflate_flush` and `inflate_mask` (infutil.c, Mark Adler) |
| swv21brew's `inflate_fast` (0x010322ac) | zlib 1.1.4's `inflate_fast` (inffast.c, Mark Adler) |
| swv21brew's `inflate` (0x01026d84), `inflateEnd` (0x01031034), `inflateInit2_` (0x01031080), `inflateInit_` (0x010311c4), `inflateReset` (0x010311d4) | zlib 1.1.4's `inflate`, `inflateEnd`, `inflateInit2_`, `inflateInit_`, `inflateReset` (inflate.c, Mark Adler) |
| swv21brew's `zcalloc` (0x0103d3b8) and `zcfree` (0x0103d3c0) | zlib 1.1.4's default allocator (zutil.c, Jean-loup Gailly), over the BREW helper's `malloc` / `free` |
| swv21brew's `inflate_blocks` (0x01031224), `inflate_blocks_free` (0x01031ae4), `inflate_blocks_new` (0x01031b30), `inflate_blocks_reset` (0x01031c04) and the table `border` (0x01040e04) | zlib 1.1.4's `inflate_blocks`, `inflate_blocks_free`, `inflate_blocks_new`, `inflate_blocks_reset` and `border` (infblock.c, Mark Adler) |
| swv21brew's `inflate_codes` (0x01031c90), `inflate_codes_new` (0x01032260) and `inflate_codes_free` (0x0103224c) | zlib 1.1.4's `inflate_codes`, `inflate_codes_new` and `inflate_codes_free` (infcodes.c, Mark Adler) |
| swv21brew's `crc32` (0x0102e860) and its table (0x01040a04) | zlib 1.1.4's `crc32` and `crc_table` (crc32.c, Mark Adler; the CRC-32 with the reflected polynomial 0xEDB88320) |
| swv21brew's `swvRandom_Next` (0x010181b4), `swvRandom_Hash` (0x0101dbcc) and the entry-name hash in `swvArchive_OpenEntry` (0x01004638) | the quick linear congruential generator of *Numerical Recipes in C*, 2nd ed., ch. 7.1 (`ranqd1`: x = 1664525 x + 1013904223) |
| swv21brew's `swv_RayTriangleIntersect` (0x01025EC8) | Tomas Möller and Ben Trumbore's ray / triangle test, "Fast, Minimum Storage Ray-Triangle Intersection", *Journal of Graphics Tools* 2(1) (1997): the determinant with back / front culling, the barycentric weights and the distance; here the edges run from the third corner and the bound on the weights' sum is det * 1.0000151 |
| `raise_signal`, `raise_signal_and_exit`, `default_signal_handler`, `semihosting_exit`, `debug_write_char`; swv21brew's `raise_signal` (0x01001bb4), `default_signal_handler` (0x01001c30), `raise_signal_and_exit` (0x01001a40), `semihosting_exit` (0x01001c18), `debug_write_char` (0x01001d94) and `c_raise` (0x01000c30, swv21brew only, not called) | the ARM C library's signal raising (GUESS: `__raise`), its default signal handler, the semihosting SYS_EXIT, `_ttywrch` (SYS_WRITEC) and ISO C `raise` (GUESS) |
| swv21brew's `swv_setjmp` (0x01000500), `swv_longjmp` (0x01000524), `rt_stack_postlongjmp` (0x01000c24) | GUESS: the ARM C library's `setjmp`, `longjmp`, `__rt_stack_postlongjmp` |
| swv21brew's `swv_vec_ctor` (0x01000388), `swv_vec_dtor` (0x010003cc), `swv_vec_new` (0x01000414) and `swv_vec_delete` (0x01000474) | GUESS: the C++ run-time's array construction helpers of the ARM compiler that built the engine (as EDG's `__vec_ctor`, `__vec_dtor`, `__vec_new`, `__vec_delete`; with a count word before the elements) |
| swv21brew's `swvRenderer_ClipPlane` (0x01006240) | Sutherland and Hodgman's polygon clipping, "Reentrant Polygon Clipping", *Communications of the ACM* 17(1) (1974), in homogeneous coordinates |
| swv21brew's `swvRenderer_PrepareVertices` (0x010255DC) | Cohen and Sutherland's outcodes and trivial rejection (W. M. Newman and R. F. Sproull, *Principles of Interactive Computer Graphics*, McGraw-Hill (1973)), in homogeneous clip coordinates against ±w |
| swv21brew's `swvRenderer_DrawSubmesh` (0x0101BD48) | The back-face test by the sign of the 3x3 determinant of the vertices' homogeneous screen positions (x, y, w), which needs no division by w (M. Olano and T. Greer, "Triangle Scan Conversion using 2D Homogeneous Coordinates", *Proceedings of the 1997 SIGGRAPH/Eurographics Workshop on Graphics Hardware*); with three equal w, the 2D signed area |
| swv21brew's PNG decoder: `png_create_read_struct` (0x0103586c), `png_destroy_read_struct` (0x01035a84), `png_read_destroy` (0x01036b48), `png_read_end` (0x01036c24), `png_read_finish_row` (0x01036f6c), `png_read_image` (0x01037248), `png_read_info` (0x010372a8), `png_read_row` (0x010374dc), `png_read_start_row` (0x01037904), `png_do_chop` (0x01035b14), `png_do_read_interlace` (0x01035b70), `png_do_read_transformations` (0x01035e84), `png_do_unpack` (0x01035f30), `png_read_filter_row` (0x01036db4), `png_check_chunk_name` (0x01035404), `png_crc_error` (0x01035704), `png_crc_finish` (0x01035774), `png_handle_IEND` (0x01036474), `png_handle_IHDR` (0x010364d4), `png_handle_PLTE` (0x01036610), `png_handle_tRNS` (0x01036838), `png_handle_unknown` (0x010369f4), `png_create_info_struct` (0x0103583c), `png_free_data` (0x0103619c), `png_get_IHDR` (0x010362a0), `png_get_PLTE` (0x01036370), `png_get_tRNS` (0x010363a8), `png_get_uint_16` (0x01036424), `png_get_uint_32` (0x01036438), `png_get_valid` (0x0103645c), `png_info_destroy` (0x01036a70), `png_info_init_3` (0x01036a98), `png_init_read_transformations` (0x01036acc), `png_set_IHDR` (0x01037a90), `png_set_PLTE` (0x01037c78), `png_set_interlace_handling` (0x01037d08), `png_set_packing` (0x01037d28), `png_set_strip_16` (0x01037d98), `png_set_tRNS` (0x01037da8), `png_zalloc` (0x01037eec), `png_chunk_error` (0x01035488), `png_chunk_warning` (0x010354b4), `png_create_struct` (0x01035a40), `png_destroy_struct` (0x01035b08), `png_format_buffer` (0x010360b0), `png_free` (0x01036188), `png_set_error_fn` (0x01037cf8), `png_set_read_fn` (0x01037d48), `png_zfree` (0x01037f3c), `png_sig_cmp` (0x01037e48), `png_warning` (0x01037eb0), `png_error` (0x01036088), `png_read_data` (0x01036b2c), `png_malloc` (0x01036ad0), `png_memcpy_check` (0x01036b0c), `png_memset_check` (0x01036b1c), `png_combine_row` (0x010354e0), `png_crc_read` (0x01035814), `png_calculate_crc` (0x010353b4), `png_reset_crc` (0x01037a70), ... | libpng 1.2.0 (its version string); its inflate is zlib |

## Building

The code builds into two BREW modules, `build/kh.mod` and `build/swv21brew.mod`, that are **drop-in compatible** with the originals: the same file form (a raw ARM image whose first instruction is `AEEMod_Load(IShell *, AEEHelperFuncs *, IModule **)` and which reads the helper table pointer from the word before its base), loadable at any address, the same BREW interfaces (IModule, IApplet, the class ids 0x01026191 and 0x0102bbfc), the same engine interfaces between the two (ISwerve, ISwerveObject, the engine object vtables kh.mod calls) and the same BREW helper and IShell calls. The originals were compiled with ARM ADS / RVCT, so gcc does not reproduce them byte for byte; the build is checked by running it, not by comparing it.

### Toolchain

The GNU ARM Embedded toolchain (`arm-none-eabi-gcc`, 13.x), GNU make and Python 3. On Windows the build runs in WSL:

```sh
sudo apt install gcc-arm-none-eabi make python3     # Ubuntu / Debian
make                # build/kh.mod and build/swv21brew.mod (and build/libz.a, build/libpng.a they need)
make libz libpng    # the two libraries alone (zlib/Makefile and libpng/Makefile forward here)
make check          # syntax check of zlib and libpng with the host gcc, no cross compiler needed
make load-test      # tests/load_test.py on both modules (needs the unicorn Python package)
make run-test       # tests/run_test.py: the game booted in khvcemu with the built modules, three mixes
make test-cpp       # the per-function harness over kh.mod, every round (from Windows)
make clean
```

`CROSS=` selects another `*-gcc` prefix, `PYTHON=` the interpreter for the tools and tests (the tests need `unicorn`, `run-test` also khvcemu's `numpy`), `V=1` shows the commands.

### How the modules are made

- **Flags** (`mk/toolchain.mk`): `-march=armv5te -marm -mfloat-abi=soft -Os -ffreestanding -fno-builtin -nostdlib`, every function and object in its own section; C++ as `-std=gnu++98 -fno-exceptions -fno-rtti -fno-delete-null-pointer-checks` (the engine tests `this` against 0 in a few methods, as the binary does), the libraries as `-std=c90 -pedantic`. swv21brew.mod links `build/libpng.a` and `build/libz.a`; the only other library is `-lgcc`, for the soft-float, 64-bit and division helpers.
- **Layout** (`ld/module.ld.in`, filled in for each module's base by `mk/module.mk`): the entry stub first, then the code and the read-only data, nothing else: the sources have no writable file-scope data, like the originals (BREW modules keep their state in the applet). `g_pHelperFuncs` is the word at base − 4.
- **Position independence.** The originals were built ROPI (read-only position independent, every address relative to the pc), which gcc has no mode for. So the image is linked at the base khvcemu uses (0x00100000, 0x01000000) and **relocates itself**: `ld --emit-relocs` keeps the relocations, `tools/mkmod.py` appends the offsets of every word that holds an absolute address (literal pools, vtables) to the image as a fix-up table, and the entry stub `rt/entry.S` adds (load address − link address) to each of them the first time the module is entered, then continues into `AEEMod_Load` with its arguments untouched. A BREW loader never sees the difference: it copies the file to RAM and jumps to offset 0.
- **Assembly** (`rt/`): the status-register and cp15 helpers (`insn.S`) and the engine's `swv_setjmp`, `swv_longjmp` and `rt_stack_postlongjmp` (`setjmp.S`, instruction for instruction from the original).

### Tests

- `tests/load_test.py MODULE LINK_BASE CLASS_ID LOAD_BASE` loads a module away from its link address, as the OS does, and checks `AEEMod_Load`, the module's vtables, the fix-ups, `CreateInstance` and `Release`.
- `tests/run_test.py [--kh MOD] [--swv MOD] [--world] [--dump DIR]` boots the game headless in khvcemu with the chosen modules: the title screen must draw with no CPU fault, and with `--world` the first level must load and render. `orig` means the module in the dump folder, so that folder must hold the original modules. `make run-test` runs the three mixes. khvcemu's speed patches are skipped for a rebuilt engine.
- `tests/wrap_cpp.py ROUND [N]` runs a `tests/wrap_cfg/k*.py` round: a kh.mod method compiled for the host (WSL `g++ -m32`, everything else stubbed) and the original function under unicorn must leave the same memory, result and call log on N random cases. `KHMOD` names the original kh.mod (default `dumps/mod/11839/kh.mod` of khvcemu). Only kh.mod has this harness; the engine is checked by running it. The rounds of functions changed by a bug fix differ from the binary on purpose (see [Game bugs](#game-bugs)).

## Game bugs

`GAME_BUGS.md` lists 48 bugs in kh.mod's own code, found while decompiling it: unchecked allocations, leaks, a dangling pointer, frees of stack memory, divisions by zero, and logic slips. All are fixed in the C++: each function says so in a `FIXED (GAME_BUGS.md, "<title>")` comment, and each entry of the list has a *Status* line. The original binary is described in the entries; it is not changed.

Three fixes rest on a guess about what the source meant, and change how the game plays:

- **Enemies are hit only from the front.** The binary computes whether the player faces the enemy and then ignores it. Here a hit needs the enemy within `FLOAT_HIT_FACING_ANGLE` (90 degrees, a guess) either side of the player's heading, so combat is harder than in the original. 180 gives the original behaviour back.
- **Enemies also walk straight along an axis**, which the binary always refused.
- **The camera is pulled in along its ray near walls**, height included; the binary kept the planned height.

Harness rounds that differ from the binary since the fixes, each checked by hand (all other rounds report the same as the binary):

| Round | Function | Difference |
|---|---|---|
| `k4` | `Camera::avoidWalls` | stores the pulled-in z; clears the hit byte before the pick |
| `k8` | `Game::getSurfaceHeight` | sets `*found` with a script's terrain level |
| `k11` | `Progress::settingsSave` | a 0x100-byte buffer instead of 0x40 |
| `k17` | `Progress::recordsLoad`, `settingsLoad` | return when the buffer cannot be allocated; the settings buffer's size |
| `k18` | `SoundSet::SoundSet` | the count is the number of entries made |
| `k24` | `Enemy::lunge` | pi / 180 instead of 0.0175 |
| `k27` | `Progress::load` | returns when the buffer cannot be allocated; frees it when there is no saved copy |
| `k80`, `k80b` | `kh_OnAppStart` | error 265 when the screen stack has no rectangle (the round's stubbed constructor gives none) |
| `k85` | `ScriptCommand::run` | ifVar parses its left number from the first word |

`k46` also reports 1 of its 3,000 cases, which is not a difference in the code: the word already holds ARM's default NaN (0x7fc00000), and the host build writes x86's (0xffc00000) over it, which the harness counts as a change.

The other fixed functions have no round configuration; the logic fixes among them were checked by calling the original and the rebuilt function under emulation with the same input (string split, enemy walk, enemy hit, turn direction, outer sphere, play time, status flags, boss marker, web retry, trigger angle).

## Limits

Both come from the original program:

- **Maximum internal resolution: 1024x1024 px.** The 3D engine draws into a viewport of at most 1024 by 1024 pixels (`Graphics3D::setViewport` refuses a larger one, and a larger render target is clamped).
- **Frame rate capped at 25 fps.** The game runs one tick every 40 ms (`KHApp::tick`).

## Status

Both modules build and run: title and first level load with no CPU fault in all three mixes, and the engine's title and first-level frames are pixel-identical to the original engine's. The kh.mod harness rounds report the same results as the binary, except the ten listed under [Game bugs](#game-bugs).

Many of kh.mod's functions still read as Ghidra's output with renamed constants and comments.
