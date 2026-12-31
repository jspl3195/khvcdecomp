/* libpng 1.2.0 pngrtran.c: the read transformations (unpack, chop).    From swv21brew.mod, reconstructed
   from its machine code: the banner of each function gives its address    (see ../README.md). libpng 1.2.0
   (C) 1998-2001 Glenn Randers-Pehrson and the libpng authors, the libpng licence (see libpng/README.md).
   */
#include "png.h"


/* 0x010400F0: was STRING_NULL_ROW_BUFFER_OFFSET + pc */
static const char STRING_NULL_ROW_BUFFER[] = "NULL row buffer";

/* ==== 0x01035B14  (file offset 0x35B14)  png_do_chop ================================================= */
/* libpng 1.2.0's png_do_chop(row_info, row) (pngrtran.c, without PNG_READ_16_TO_8_ACCURATE_SCALE): for
   a 16-bit row (a png_row_info: width +0, rowbytes +4, color_type +8, bit_depth +9, channels +0xa,
   pixel_depth +0xb) keeps the high byte of each of the width * channels samples, and sets bit_depth 8,
   pixel_depth 8 * channels and rowbytes width * channels. Called by png_do_read_transformations for
   PNG_16_TO_8. Evidence: 0x01035b14 - 0x01035b6c (`ldrb r2, [r0, #9]` / `cmp r2, #0x10` / `bxne lr`,
   `mul lr, r3, ip`, `ldrblo ip, [r1], #2` / `strblo ip, [r2], #1`, `mov r1, #8` / `strb r1, [r0, #9]`,
   `lsl r2, r1, #3` / `strb r2, [r0, #0xb]`, `str r2, [r0, #4]`). */
void png_do_chop(uint8 *row_info,uint8 *row)

{
  uint8 *sp;
  uint8 *dp;
  uint32 i;
  uint32 istop;

  if (row_info[9] == 16) {   /* bit_depth */
    sp = row;
    dp = row;
    istop = *(uint32 *)row_info * row_info[0xa];   /* width * channels */
    for (i = 0; i < istop; i++, sp += 2, dp++)
      /* Simply discard the low order byte */
      *dp = *sp;
    row_info[9] = 8;
    row_info[0xb] = (uint8)(8 * row_info[0xa]);   /* pixel_depth */
    *(uint32 *)(row_info + 4) = *(uint32 *)row_info * row_info[0xa];   /* rowbytes */
  }
}

/* ==== 0x01035E84  (file offset 0x35E84)  png_do_read_transformations ================================= */
/* libpng 1.2.0's png_do_read_transformations(png_ptr) (pngrtran.c, built with PNG_NO_STDIO and only the
   16-to-8, pack and user transformations): png_error("NULL row buffer") without a row_buf (+0x120);
   then on row_info (+0x134) and row_buf + 1, by transformations (+0xa4): PNG_16_TO_8 (0x400)
   png_do_chop, PNG_PACK (4) png_do_unpack, PNG_USER_TRANSFORM (0x100000) the read_user_transform_fn
   (+0x98) when set (Ghidra had dropped its row argument and Ghidra's png_error three phantom ones),
   then pixel_depth (+0x13f) = bit_depth * channels and rowbytes (+0x138) from width. Called by
   png_read_row. Evidence: 0x01035e84 - 0x01035f28 (`ldr r0, [r0, #0x120]` / `bleq png_error`, `add r5,
   r4, #0x134`, `tst r0, #0x400` / `blne png_do_chop`, `tst r0, #4` / `blne png_do_unpack`, `tst r0,
   #0x100000`, `ldr r3, [r4, #0x98]` / `addne r2, r0, #1` / `blxne r3`, `smulbb`, `strb r0, [r4,
   #0x13f]`, `str r0, [r4, #0x138]`). */
void png_do_read_transformations(uint8 *png_ptr)

{
  void (*read_user_transform_fn)(uint8 *png_ptr,uint8 *row_info,uint8 *data);

  if (*(uint8 **)(png_ptr + 0x120) == NULL)   /* row_buf */
    png_error(png_ptr,STRING_NULL_ROW_BUFFER);

  /* transformations +0xa4, row_info +0x134 */
  if ((*(uint32 *)(png_ptr + 0xa4) & 0x400) != 0)   /* PNG_16_TO_8 */
    png_do_chop(png_ptr + 0x134,*(uint8 **)(png_ptr + 0x120) + 1);
  if ((*(uint32 *)(png_ptr + 0xa4) & 4) != 0)   /* PNG_PACK */
    png_do_unpack(png_ptr + 0x134,*(uint8 **)(png_ptr + 0x120) + 1);
  if ((*(uint32 *)(png_ptr + 0xa4) & 0x100000) != 0) {   /* PNG_USER_TRANSFORM */
    read_user_transform_fn = *(void (**)(uint8 *,uint8 *,uint8 *))(png_ptr + 0x98);
    if (read_user_transform_fn != NULL)
      (*read_user_transform_fn)(png_ptr,png_ptr + 0x134,*(uint8 **)(png_ptr + 0x120) + 1);
    /* row_info.pixel_depth = bit_depth * channels */
    png_ptr[0x13f] = (uint8)(png_ptr[0x13d] * png_ptr[0x13e]);
    *(uint32 *)(png_ptr + 0x138) = (*(uint32 *)(png_ptr + 0x134) * png_ptr[0x13f] + 7) >> 3;
  }
}

/* ==== 0x01035F30  (file offset 0x35F30)  png_do_unpack =============================================== */
/* libpng 1.2.0's png_do_unpack(row_info, row) (pngrtran.c): for a row of 1, 2 or 4-bit samples (a
   png_row_info: width +0, rowbytes +4, color_type +8, bit_depth +9, channels +0xa, pixel_depth +0xb)
   spreads them, from the right, one to a byte; then for any depth below 8 sets bit_depth 8, pixel_depth
   8 * channels and rowbytes width * channels. Called by png_do_read_transformations for PNG_PACK.
   Evidence: 0x01035f30 - 0x01036084 (`ldrb r3, [r0, #9]` / `cmp r3, #8` / `pophs`, `cmp r3, #1` / `#2`
   / `#4`, `lsr r4, r4, r1` / `and r4, r4, #1` / `#3` / `#0xf`, `strb r4, [ip]`, `mov r1, #8` / `strb
   r1, [r0, #9]`, `str r1, [r0, #4]`). */
void png_do_unpack(uint8 *row_info,uint8 *row)

{
  uint32 i;
  uint32 row_width;
  uint8 *sp;
  uint8 *dp;
  uint32 shift;

  if (row_info[9] < 8) {   /* bit_depth */
    row_width = *(uint32 *)row_info;
    switch (row_info[9]) {
    case 1:
      sp = row + ((row_width - 1) >> 3);
      dp = row + row_width - 1;
      shift = 7 - (uint32)((row_width + 7) & 7);
      for (i = 0; i < row_width; i++) {
        *dp = (uint8)((*sp >> shift) & 1);
        if (shift == 7) {
          shift = 0;
          sp--;
        }
        else
          shift++;
        dp--;
      }
      break;
    case 2:
      sp = row + ((row_width - 1) >> 2);
      dp = row + row_width - 1;
      shift = (uint32)((3 - ((row_width + 3) & 3)) << 1);
      for (i = 0; i < row_width; i++) {
        *dp = (uint8)((*sp >> shift) & 3);
        if (shift == 6) {
          shift = 0;
          sp--;
        }
        else
          shift += 2;
        dp--;
      }
      break;
    case 4:
      sp = row + ((row_width - 1) >> 1);
      dp = row + row_width - 1;
      shift = (uint32)((1 - ((row_width + 1) & 1)) << 2);
      for (i = 0; i < row_width; i++) {
        *dp = (uint8)((*sp >> shift) & 0xf);
        if (shift == 4) {
          shift = 0;
          sp--;
        }
        else
          shift = 4;
        dp--;
      }
      break;
    }
    row_info[9] = 8;
    row_info[0xb] = (uint8)(8 * row_info[0xa]);   /* pixel_depth */
    *(uint32 *)(row_info + 4) = row_width * row_info[0xa];   /* rowbytes */
  }
}

/* ==== 0x01036ACC  (file offset 0x36ACC)  png_init_read_transformations =============================== */
/* libpng 1.2.0's png_init_read_transformations(png_ptr) (pngrtran.c): empty in this build, its whole
   body being behind the background, gamma, expand and shift transformations, none of which is built in.
   Called by png_read_start_row. Evidence: 0x01036acc (`bx lr`). */
void png_init_read_transformations(uint8 *png_ptr)

{
}
