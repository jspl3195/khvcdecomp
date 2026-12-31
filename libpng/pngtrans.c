/* libpng 1.2.0 pngtrans.c: the transformation settings (packing, strip 16, interlace handling).    From
   swv21brew.mod, reconstructed from its machine code: the banner of each function gives its address
   (see ../README.md). libpng 1.2.0 (C) 1998-2001 Glenn Randers-Pehrson and the libpng authors, the libpng
   licence (see libpng/README.md). */
#include "png.h"


/* ==== 0x01037D08  (file offset 0x37D08)  png_set_interlace_handling ================================== */
/* libpng 1.2.0's png_set_interlace_handling(png_ptr) (pngtrans.c): for an interlaced image (+0x157)
   sets PNG_INTERLACE (2) in transformations (+0xa4) and returns the 7 passes, else 1. Called by
   png_read_image. Evidence: 0x01037d08 - 0x01037d24 (`ldrb [r0, #0x157]`, `orr #2`, `mov r0, #7`). */
int32 png_set_interlace_handling(uint8 *png_ptr)

{
  if (png_ptr[0x157]) {   /* interlaced */
    *(uint32 *)(png_ptr + 0xa4) |= 2;   /* PNG_INTERLACE */
    return 7;
  }
  return 1;
}

/* ==== 0x01037D28  (file offset 0x37D28)  png_set_packing ============================================= */
/* libpng 1.2.0's png_set_packing(png_ptr) (pngtrans.c): for bit depths below 8 (+0x15b) sets PNG_PACK (4)
   in transformations (+0xa4) and usr_bit_depth (+0x15c) to 8. Called by the engine's PNG loader
   swvLoader_DecodePng. Evidence: 0x01037d28 - 0x01037d44 (`ldrb [r0, #0x15b]` / `cmp #8`, `orr #4`, `strb
   [r0, #0x15c]`). */
void png_set_packing(uint8 *png_ptr)

{
  if (png_ptr[0x15b] < 8) {   /* bit_depth */
    *(uint32 *)(png_ptr + 0xa4) |= 4;   /* PNG_PACK */
    png_ptr[0x15c] = 8;   /* usr_bit_depth */
  }
}

/* ==== 0x01037D98  (file offset 0x37D98)  png_set_strip_16 ============================================ */
/* libpng 1.2.0's png_set_strip_16(png_ptr) (pngrtran.c): sets PNG_16_TO_8 (0x400) in transformations
   (+0xa4). Called by the engine's PNG loader swvLoader_DecodePng. Evidence: 0x01037d98 - 0x01037da4 (`orr
   #0x400`). */
void png_set_strip_16(uint8 *png_ptr)

{
  *(uint32 *)(png_ptr + 0xa4) |= 0x400;   /* PNG_16_TO_8 */
}
