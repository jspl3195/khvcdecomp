# zlib 1.1.4, as linked into swv21brew.mod

The inflate side of zlib 1.1.4 (March 2002, Jean-loup Gailly and Mark Adler), reconstructed from the
engine module's machine code and split into upstream's files. No deflate code was linked. The
reconstruction is the engine's build of the library, not upstream's source: the names, the file split and
the tables are upstream's, the code is what the ARM compiler made of it, written back as C (see
[../README.md](../README.md) for the conventions; every function starts with its address banner).

The library is identified by its version string `"1.1.4"` (0x0104004C), which `inflateInit2_` checks, and
by its code: `huft_build`'s Z_DATA_ERROR on the table-space overflow (1.1.3 returned Z_MEM_ERROR),
`crc32` in its byte-wise DO1 / DO8 form with the static `crc_table` (replaced in zlib 1.2.0).

## Files

| File | Routines (address in swv21brew.mod) | Upstream |
|---|---|---|
| `adler32.c` | `adler32` (0x0102CC94) | adler32.c |
| `crc32.c` | `crc32` (0x0102E860), `CRC_TABLE` (0x01040A04) | crc32.c |
| `infblock.c` | `inflate_blocks_reset` (0x01031C04), `inflate_blocks_new` (0x01031B30), `inflate_blocks` (0x01031224), `inflate_blocks_free` (0x01031AE4), `INFLATE_BORDER` (0x01040E04) | infblock.c |
| `infcodes.c` | `inflate_codes_new` (0x01032260), `inflate_codes` (0x01031C90), `inflate_codes_free` (0x0103224C) | infcodes.c |
| `inffast.c` | `inflate_fast` (0x010322AC) | inffast.c |
| `inflate.c` | `inflateReset` (0x010311D4), `inflateEnd` (0x01031034), `inflateInit2_` (0x01031080), `inflateInit_` (0x010311C4), `inflate` (0x01026D84), `internal_state` | inflate.c |
| `inftrees.c` | `huft_build` (0x01030624), `inflate_trees_bits` (0x0103278C), `inflate_trees_dynamic` (0x01032858), `inflate_trees_fixed` (0x01032A28), `INFLATE_CPLENS` / `CPLEXT` / `CPDIST` / `CPDEXT` (0x010411F4, 0x01041270, 0x010412EC, 0x01041364), `INFLATE_FIXED_TL` / `TD` (0x010413DC, 0x010423DC, inffixed.h) | inftrees.c, inffixed.h |
| `infutil.c` | `inflate_flush` (0x01032658) | infutil.c |
| `zutil.c` | `zcalloc` (0x0103D3B8), `zcfree` (0x0103D3C0) | zutil.c |
| `zlib.h`, `zconf.h` | `z_stream`, the public prototypes; the engine's types for zlib's | zlib.h, zconf.h |
| `zutil.h` | the engine services the library calls, `zcalloc` / `zcfree`, `INFLATE_MASK` (0x010425CC) | zutil.h, infutil.c |
| `inftrees.h`, `infblock.h`, `infcodes.h`, `infutil.h`, `inffast.h` | `inflate_huft`, `inflate_blocks_state`, `inflate_codes_state` and the internal prototypes | the same |

## What differs from upstream

- **Types.** The engine's `common.h` types stand for zlib's: `uint8` for `Bytef`, `uint32` for `uInt` and
  `uLong`, `int32` for `int`; the structures carry the offsets of the original build in their comments.
- **The allocator.** `zcalloc` and `zcfree` are the BREW helper table's `malloc` and `free`
  (`helper_malloc`, `helper_free` in `swv21brew.h`), which `zutil.h` declares; the engine passes no
  `zalloc` of its own.
- **Division.** `adler32` divides with the ARM C library's `__rt_udiv` (`swv_rt_udiv`), as the compiler
  emitted it; upstream's `%` is what it stands for.
- **memcpy.** `inflate_flush` and `inflate_blocks` copy through the engine's `thunk_swv_memcpy`.
- **Strings.** The error messages (`z->msg`) are the module's string literals, named `STRING_*` where
  they are used; a message the original held twice has a `_2` copy, as the binary does.

## Licence

zlib is distributed under the zlib licence:

> Copyright (C) 1995-2002 Jean-loup Gailly and Mark Adler
>
> This software is provided 'as-is', without any express or implied warranty. In no event will the
> authors be held liable for any damages arising from the use of this software.
>
> Permission is granted to anyone to use this software for any purpose, including commercial
> applications, and to alter it and redistribute it freely, subject to the following restrictions:
>
> 1. The origin of this software must not be misrepresented; you must not claim that you wrote the
>    original software. If you use this software in a product, an acknowledgment in the product
>    documentation would be appreciated but is not required.
> 2. Altered source versions must be plainly marked as such, and must not be misrepresented as being
>    the original software.
> 3. This notice may not be removed or altered from any source distribution.
>
> Jean-loup Gailly jloup@gzip.org, Mark Adler madler@alumni.caltech.edu

This is an altered version: a reconstruction from a compiled module, not upstream's source.
