# libpng 1.2.0, as linked into swv21brew.mod

The read side of libpng 1.2.0 (September 2001, Glenn Randers-Pehrson and the libpng authors),
reconstructed from the engine module's machine code and split into upstream's files: what the engine's
PNG loader (`swvLoader_DecodePng`, `swvPng_ReadFromMemory` in `swv21brew.c`) uses to read paletted and
truecolour images with optional transparency. No write code, no gamma, background or 16-bit paths were
linked. The reconstruction is the engine's build of the library, not upstream's source: the names, the
file split and the tables are upstream's, the code is what the ARM compiler made of it, written back as C
(see [../README.md](../README.md) for the conventions; every function starts with its address banner).

The library is identified by its version string `"1.2.0"` (0x0103FED0, `png_libpng_ver`), which
`png_create_read_struct` compares with the `"1.2.0"` the engine passes (0x0103FAA4) for its "Incompatible
libpng version in application and library" check, and by the read path matching libpng 1.2.0's source
routine for routine. It carries CVE-2004-0597: `png_handle_tRNS` checks a palette image's tRNS length
against the palette only when PLTE came first, so a tRNS chunk longer than 256 bytes before PLTE overruns
its 256-byte stack buffer (fixed in libpng 1.2.6). The reconstruction keeps this behaviour: it is what the
module does.

## Files

| File | Routines (address in swv21brew.mod) | Upstream |
|---|---|---|
| `png.c` | `png_sig_cmp` (0x01037E48), `png_zalloc` (0x01037EEC), `png_zfree` (0x01037F3C), `png_reset_crc` (0x01037A70), `png_calculate_crc` (0x010353B4), `png_create_info_struct` (0x0103583C), `png_info_init_3` (0x01036A98), `png_info_destroy` (0x01036A70), `png_free_data` (0x0103619C), `png_signature` (0x0103FD70), `png_libpng_ver` | png.c |
| `pngerror.c` | `png_error` (0x01036088), `png_warning` (0x01037EB0), `png_format_buffer` (0x010360B0), `png_chunk_error` (0x01035488), `png_chunk_warning` (0x010354B4), `png_set_error_fn` (0x01037CF8) | pngerror.c |
| `pngget.c` | `png_get_valid` (0x0103645C), `png_get_IHDR` (0x010362A0), `png_get_PLTE` (0x01036370), `png_get_tRNS` (0x010363A8) | pngget.c |
| `pngmem.c` | `png_create_struct` (0x01035A40), `png_destroy_struct` (0x01035B08), `png_malloc` (0x01036AD0), `png_free` (0x01036188), `png_memcpy_check` (0x01036B0C), `png_memset_check` (0x01036B1C) | pngmem.c |
| `pngread.c` | `png_create_read_struct` (0x0103586C), `png_read_info` (0x010372A8), `png_read_row` (0x010374DC), `png_read_image` (0x01037248), `png_read_end` (0x01036C24), `png_read_destroy` (0x01036B48), `png_destroy_read_struct` (0x01035A84) | pngread.c |
| `pngrio.c` | `png_read_data` (0x01036B2C), `png_set_read_fn` (0x01037D48) | pngrio.c |
| `pngrtran.c` | `png_init_read_transformations` (0x01036ACC), `png_do_read_transformations` (0x01035E84), `png_do_unpack` (0x01035F30), `png_do_chop` (0x01035B14) | pngrtran.c |
| `pngrutil.c` | `png_get_uint_32` (0x01036438), `png_get_uint_16` (0x01036424), `png_crc_read` (0x01035814), `png_crc_finish` (0x01035774), `png_crc_error` (0x01035704), `png_check_chunk_name` (0x01035404), `png_handle_IHDR` (0x010364D4), `png_handle_PLTE` (0x01036610), `png_handle_IEND` (0x01036474), `png_handle_tRNS` (0x01036838), `png_handle_unknown` (0x010369F4), `png_combine_row` (0x010354E0), `png_do_read_interlace` (0x01035B70), `png_read_filter_row` (0x01036DB4), `png_read_finish_row` (0x01036F6C), `png_read_start_row` (0x01037904), the interlace tables `PNG_PASS_*` (0x0103FF18 ...) | pngrutil.c |
| `pngset.c` | `png_set_IHDR` (0x01037A90), `png_set_PLTE` (0x01037C78), `png_set_tRNS` (0x01037DA8) | pngset.c |
| `pngtrans.c` | `png_set_packing` (0x01037D28), `png_set_strip_16` (0x01037D98), `png_set_interlace_handling` (0x01037D08) | pngtrans.c |
| `png.h`, `pngconf.h` | every prototype (the public interface and the PNG_INTERNAL routines), the engine services the library calls | png.h, pngconf.h |

## What differs from upstream

- **Types.** The engine's `common.h` types stand for libpng's (`uint8` for `png_byte`, `uint32` for
  `png_uint_32`, `int32` for `int`), and the `png_struct` and `png_info` are reached as byte pointers
  (`uint8 *png_ptr`, `uint8 *info_ptr`) with the field offsets of the original build in the code and its
  comments: the structures' layout is the module's, not the SDK's.
- **Memory.** `png_create_struct` and `png_destroy_struct` are the BREW helper table's `malloc` and `free`
  (`helper_malloc`, `helper_free`); `png_memcpy_check` and `png_memset_check` go through the engine's
  `thunk_swv_memcpy` / `thunk_swv_memset`.
- **Errors.** `png_error` ends in the engine's error frames: the module's `setjmp` / `longjmp`
  (`swv_setjmp`, `swv_longjmp`) stand for libpng's `png_jmpbuf` / `longjmp`, and the engine's PNG loader
  is the frame that catches them.
- **Division.** The row arithmetic divides with the ARM C library's `__rt_udiv` / `__rt_sdiv`
  (`swv_rt_udiv`, `swv_rt_sdiv`), as the compiler emitted it.
- **Strings.** The warning and error messages are the module's string literals, named `STRING_*` where
  they are used; a message the original held twice has a `_2` copy, as the binary does.
- **zlib.** The CRC and the inflater are the module's zlib 1.1.4, in [`../zlib/`](../zlib/README.md).

## Licence

libpng is distributed under the libpng licence. For libpng 1.2.0 (libpng versions 1.0.7, July 1, 2000,
through 1.2.0, September 1, 2001) it reads, in short: Copyright (c) 2000, 2001 Glenn Randers-Pehrson, with
the earlier copyrights of Glenn Randers-Pehrson (1998-2000), Andreas Dilger (1996, 1997) and Guy Eric
Schalnat, Group 42, Inc. (1995, 1996), and the contributing authors listed in upstream's `png.h`. The
software is provided "as is", without warranty of any kind. Permission is granted to use, copy, modify
and distribute it, for any purpose and without fee, subject to the restrictions that the origin of the
source code must not be misrepresented, that altered versions must be plainly marked as such and must not
be misrepresented as the original, and that the copyright notice may not be removed or altered from any
source or altered source distribution. The full text is in upstream's `png.h` and `LICENSE`.

This is an altered version: a reconstruction from a compiled module, not upstream's source.
