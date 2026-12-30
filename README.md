# khvcdecomp

A decompilation of KH V-CAST, the BREW game, into C.

This repository contains no game assets, only C reconstructed from the game's machine code. The code was decompiled with [Ghidra](https://github.com/nationalsecurityagency/ghidra) and AI tools. Function names and types are recovered over time; a `GUESS:` comment marks a name or meaning that is inferred, not certain. The code has not been built against the BREW SDK or recompiled to machine code.

This work was possible thanks to [khvcemu](https://github.com/khrecast/khvcemu).

## Contents

| File | What it is |
|---|---|
| `kh_mod.c`, `kh_mod.h` | kh.mod, the game applet: 476 functions, with globals and prototypes |
| `kh_types.h` | the game's structures (application, characters, enemies, levels, ...) |
| `common.h` | the types and macros both modules' headers share: Ghidra's type names, the 64-bit word types and their macros |
| `swv21brew.c`, `swv21brew.h` | swv21brew.mod, the Swerve 3D engine 2.1 the game loads: 1551 functions |
| `swv_types.h` | Swerve types and class IDs |
| `brew_types.h` | the BREW interfaces both modules use (IShell, IDisplay, the helper table, ...) |

Each function starts with a banner that gives its address in the module and its offset in the file:

```c
/* ==== 0x00124954  (file offset 0x24954)  FUN_00124954 ==== */
```

## Target C version

`kh_mod.c` is written in **strict C90 (ISO/IEC 9899:1990), without compiler extensions**. That is the language of the ARM C compiler the game was built with.

It is checked with:

```sh
gcc -std=c90 -pedantic -fsyntax-only kh_mod.c
```

This must give no errors and no `-Wpedantic`, `-Wlong-long`, `-Woverflow` or shift-width warnings. The warnings that remain come from Ghidra's types, mostly an integer passed where a pointer is expected, and are being fixed function by function.

`swv21brew.c` is still Ghidra's raw output and does not compile yet; it will be brought to the same standard.

## Conventions

- **64-bit values.** C90 has no 64-bit integer type, so a 64-bit value is two 32-bit words, as the ARM code holds it in r0:r1:

  ```c
  typedef struct uint64 { uint32 low; uint32 high; } uint64;   /* Ghidra's ulonglong; undefined8 is uint64 */
  typedef struct int64 { uint32 low; int32 high; } int64;      /* Ghidra's longlong: a distinct type */
  ```

  The 64-bit arithmetic is done with macros in `kh_mod.h`: `MAKE_WORDS`, `MULTIPLY_WORDS`, `ADD_WORDS`, `SUBTRACT_WORDS`, `SUBTRACT_WORD` and `SHIFT_LEFT_WORDS`. The double-precision routines return their result this way.
- **Floating point.** The phones had no FPU, and the game does its float and double arithmetic in its own soft-float routines. Floats are kept as their 32-bit patterns (`uint32`), and doubles as two words.
- **Shifts by a variable count.** The binary uses the count's low byte, and a count of 32 or more gives 0 (or the sign, for an arithmetic shift). C leaves such a shift undefined, so these shifts are written with the macros `SHIFT_LEFT`, `SHIFT_RIGHT` and `SHIFT_RIGHT_SIGNED`. The carry and overflow tests are `ADD_CARRIES`, `ADD_OVERFLOWS` and `SUBTRACT_OVERFLOWS`, and the leading-zero count is `LEADING_ZEROS`. All of these are macros, not calls.
- **Returns.** Where the binary returns through the caller's link register with the result already in r0:r1, the code is a plain `return`.
- **Tail jumps.** Where the binary ends a function by jumping into another function, the code calls that function, even when Ghidra pasted the target's code inline.
- **Stack buffers.** A stack area whose address the code passes on is a typed local, such as an `AEERect`, an `AEEImageInfo` or a `uint32` vector.
- **Data.** The binary reaches its read-only data through offsets from the program counter. In the C, each address the code takes is an object at the end of `kh_mod.h`. Strings are string literals, and other data are arrays of words or bytes reaching to the next such address; the comment gives the address. A function's address is the function itself.
- **Vtables.** The game's own objects use vtables whose entries hold the method's offset from the table (0x00101650–0x00101743). In the C they are arrays of function pointers (`VTABLE_<address>`), and a call through them is `(*(code *)*(int *)(*object + slot))(object)`. Methods and routines that Ghidra has no function for are written from the disassembly and say so in their comment.
- **Compares in the flags.** The soft-float compares leave their result in the CPU flags. The listing writes such a compare as the call, then the test its branch makes on the bits, with the `FLOAT_LT` / `FLOAT_LE` / `FLOAT_GT` / `FLOAT_GE` / `FLOAT_EQ` macros of `common.h` (floats are their `uint32` bits): `(float_compare_greater(a,b), FLOAT_GT(a,b))`.
- **Rewritten functions.** Functions that have been cleaned up have named, typed parameters, no `goto`, and the same calls as the binary, with none added or removed. The one exception is the privileged status-register and cp15 (MMU / cache) instructions of `engine_memory_set_caching`, `swv_RestoreSectionCaching` and `swv_SetSectionWriteBack`: they have no C equivalent and are written as the instruction helpers declared in `common.h` (`cpsr_read`, `cp15_*`).
- **Ghidra names.** Names such as `FUN_<address>`, `uVar3` and `param_1` are Ghidra's and have not been reviewed yet.

## Dependencies

The code shows it was built against these libraries:

| Library | Module | Evidence |
|---|---|---|
| libpng 1.2.0 | swv21brew.mod (the PNG decoder) | the version string `"1.2.0"` (0x0103FAA4) the engine's loader passes to `png_create_read_struct` (0x0103586C), which compares it with its own `png_libpng_ver` `"1.2.0"` (0x0103FED0) for its "Incompatible libpng version in application and library" check, and every routine of the read path matching libpng 1.2.0's source (`png_read_info`, `png_read_row`, `png_read_end`, the chunk handlers, `png_sig_cmp`, `png_error`, `png_malloc`, `png_combine_row` and the rest). It carries CVE-2004-0597: `png_handle_tRNS` (0x01036838) checks a palette image's tRNS length against the palette only when PLTE came first, so a tRNS chunk longer than 256 bytes before PLTE overruns its 256-byte stack buffer (fixed in libpng 1.2.6); the rewrite keeps this behaviour |
| zlib 1.1.4 (libpng 1.2.0 came with 1.1.3) | swv21brew.mod (libpng's inflate and CRCs) | zlib's ZLIB_VERSION `"1.1.4"` (0x0104004c), which `inflateInit2_` checks, and the `"1.1.4"` libpng and the engine pass to `inflateInit_` (0x0103faf0, 0x0103fa60); `huft_build`'s Z_DATA_ERROR on its table-space (MANY) overflow, which 1.1.3 returned as Z_MEM_ERROR; libpng's "zlib version error" / "zlib memory error" messages, `adler32`, and `crc32` in its byte-wise DO1 / DO8 form with the static `crc_table`, which zlib 1.2.0 replaced |

## Known code

Some routines are known code, recognised from their structure. Their comments name the source:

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

## Status

Many of kh.mod's functions are still Ghidra's output with renamed constants and comments. The rest have been rewritten.

The soft-float routines (single and double precision) have been checked against the original binary under emulation and give the same results on hundreds of thousands of cases each.
