/* libpng 1.2.0 pngrutil.c: the chunk handlers, the CRC checks, the row filters and interlacing.    From
   swv21brew.mod, reconstructed from its machine code: the banner of each function gives its address
   (see ../README.md). libpng 1.2.0 (C) 1998-2001 Glenn Randers-Pehrson and the libpng authors, the libpng
   licence (see libpng/README.md). */
#include "png.h"


/* 0x010410D0: was STRING_INVALID_CHUNK_TYPE_OFFSET + pc */
static const char STRING_INVALID_CHUNK_TYPE[] = "invalid chunk type";
#define INTEGER_3855 0x00000F0F   /* was DAT_010356fc, DAT_01035e78 (word at 0x010356FC); integer 3855 */
#define INTEGER_16191 0x00003F3F   /* was DAT_01035700, DAT_01035e80 (word at 0x01035700); integer 16191 */
/* 0x01040EC4: was STRING_CRC_ERROR_OFFSET, STRING_CRC_ERROR_OFFSET_2 + pc */
static const char STRING_CRC_ERROR[] = "CRC error";
/* 0x0103FF18: libpng 1.2.0 png_pass_inc; was PNG_PASS_INC_OFFSET, PNG_PASS_INC_OFFSET_2,
   PNG_PASS_INC_OFFSET_3 + pc */
static const int32 PNG_PASS_INC[7] = { 8, 8, 4, 4, 2, 2, 1 };
/* 0x01040FD8: was STRING_NO_IMAGE_IN_FILE_OFFSET + pc */
static const char STRING_NO_IMAGE_IN_FILE[] = "No image in file";
/* 0x01040FEC: was STRING_INCORRECT_IEND_CHUNK_LENGTH_OFFSET + pc */
static const char STRING_INCORRECT_IEND_CHUNK_LENGTH[] = "Incorrect IEND chunk length";
/* 0x01040ED0: was STRING_OUT_OF_PLACE_IHDR_OFFSET + pc */
static const char STRING_OUT_OF_PLACE_IHDR[] = "Out of place IHDR";
/* 0x01040EE4: was STRING_INVALID_IHDR_CHUNK_OFFSET + pc */
static const char STRING_INVALID_IHDR_CHUNK[] = "Invalid IHDR chunk";
/* 0x01040EF8: was STRING_MISSING_IHDR_BEFORE_PLTE_OFFSET + pc */
static const char STRING_MISSING_IHDR_BEFORE_PLTE[] = "Missing IHDR before PLTE";
/* 0x01040F14: was STRING_INVALID_PLTE_AFTER_IDAT_OFFSET + pc */
static const char STRING_INVALID_PLTE_AFTER_IDAT[] = "Invalid PLTE after IDAT";
/* 0x01040F2C: was STRING_DUPLICATE_PLTE_CHUNK_OFFSET + pc */
static const char STRING_DUPLICATE_PLTE_CHUNK[] = "Duplicate PLTE chunk";
/* 0x01040F44: was STRING_IGNORING_PLTE_CHUNK_IN_GRAYSCALE_PNG_OFFSET + pc */
static const char STRING_IGNORING_PLTE_CHUNK_IN_GRAYSCALE_PNG[] = "Ignoring PLTE chunk in grayscale PNG";
/* 0x01040F6C: was STRING_INVALID_PALETTE_CHUNK_OFFSET + pc */
static const char STRING_INVALID_PALETTE_CHUNK[] = "Invalid palette chunk";
/* 0x01040F84: was STRING_TRUNCATING_INCORRECT_TRNS_CHUNK_LENGTH_OFFSET + pc */
static const char STRING_TRUNCATING_INCORRECT_TRNS_CHUNK_LENGTH[] =
  "Truncating incorrect tRNS chunk length";
/* 0x01040FAC: was STRING_TRUNCATING_INCORRECT_INFO_TRNS_CHUNK_LENGTH_OFFSET + pc */
static const char STRING_TRUNCATING_INCORRECT_INFO_TRNS_CHUNK_LENGTH[] =
  "Truncating incorrect info tRNS chunk length";
/* 0x01041008: was STRING_MISSING_IHDR_BEFORE_TRNS_OFFSET + pc */
static const char STRING_MISSING_IHDR_BEFORE_TRNS[] = "Missing IHDR before tRNS";
/* 0x01041024: was STRING_INVALID_TRNS_AFTER_IDAT_OFFSET + pc */
static const char STRING_INVALID_TRNS_AFTER_IDAT[] = "Invalid tRNS after IDAT";
/* 0x0104103C: was STRING_DUPLICATE_TRNS_CHUNK_OFFSET + pc */
static const char STRING_DUPLICATE_TRNS_CHUNK[] = "Duplicate tRNS chunk";
/* 0x01041070: was STRING_INCORRECT_TRNS_CHUNK_LENGTH_OFFSET + pc */
static const char STRING_INCORRECT_TRNS_CHUNK_LENGTH[] = "Incorrect tRNS chunk length";
/* 0x01041054: was STRING_MISSING_PLTE_BEFORE_TRNS_OFFSET + pc */
static const char STRING_MISSING_PLTE_BEFORE_TRNS[] = "Missing PLTE before tRNS";
/* 0x0104108C: was STRING_ZERO_LENGTH_TRNS_CHUNK_OFFSET + pc */
static const char STRING_ZERO_LENGTH_TRNS_CHUNK[] = "Zero length tRNS chunk";
/* 0x010410A4: was STRING_TRNS_CHUNK_NOT_ALLOWED_WITH_ALPHA_OFFSET + pc */
static const char STRING_TRNS_CHUNK_NOT_ALLOWED_WITH_ALPHA[] = "tRNS chunk not allowed with alpha channel";
/* 0x010410E4: was STRING_UNKNOWN_CRITICAL_CHUNK_OFFSET + pc */
static const char STRING_UNKNOWN_CRITICAL_CHUNK[] = "unknown critical chunk";
/* 0x010410FC: was STRING_IGNORING_BAD_ADAPTIVE_FILTER_TYPE_OFFSET + pc */
static const char STRING_IGNORING_BAD_ADAPTIVE_FILTER_TYPE[] = "Ignoring bad adaptive filter type";
/* 0x0103FEFC: libpng 1.2.0 png_pass_start; was PNG_PASS_START_OFFSET, PNG_PASS_START_OFFSET_2 + pc */
static const int32 PNG_PASS_START[7] = { 0, 4, 0, 2, 0, 1, 0 };
/* 0x0103FF34: libpng 1.2.0 png_pass_ystart; was PNG_PASS_YSTART_OFFSET, PNG_PASS_YSTART_OFFSET_2 + pc */
static const int32 PNG_PASS_YSTART[7] = { 0, 0, 4, 0, 2, 0, 1 };
/* 0x0103FF50: libpng 1.2.0 png_pass_yinc; was PNG_PASS_YINC_OFFSET, PNG_PASS_YINC_OFFSET_2 + pc */
static const int32 PNG_PASS_YINC[7] = { 8, 8, 8, 4, 4, 2, 2 };
/* 0x01041120: was STRING_NOT_ENOUGH_IMAGE_DATA_OFFSET + pc */
static const char STRING_NOT_ENOUGH_IMAGE_DATA_2[] = "Not enough image data";
/* 0x01041150: was STRING_DECOMPRESSION_ERROR_OFFSET + pc */
static const char STRING_DECOMPRESSION_ERROR_2[] = "Decompression Error";
/* 0x01041138: was STRING_EXTRA_COMPRESSED_DATA_OFFSET + pc */
static const char STRING_EXTRA_COMPRESSED_DATA_2[] = "Extra compressed data";
/* 0x01041164: was STRING_EXTRA_COMPRESSION_DATA_OFFSET + pc */
static const char STRING_EXTRA_COMPRESSION_DATA[] = "Extra compression data";

/* ==== 0x01035404  (file offset 0x35404)  png_check_chunk_name ======================================== */
/* libpng 1.2.0's png_check_chunk_name(png_ptr, chunk_name) (pngrutil.c): png_chunk_error(png_ptr,
   "invalid chunk type") (the string at 0x010410D0) unless the four bytes are letters, the source's
   isnonalpha(c) being c < 41 || c > 122 || (c > 90 && c < 97); the error is the binary's tail jump
   (Ghidra had pasted png_chunk_error's body). Called by png_handle_unknown. Evidence: 0x01035404 -
   0x01035480 (`cmp r2, #0x29` / `blo`, `cmp r2, #0x7a` / `bhi`, `sub r2, r2, #0x5b` / `cmp r2, #6`,
   four times, `bxhs lr`, `add r1, pc, r1` / `b png_chunk_error`). */
void png_check_chunk_name(uint8 *png_ptr,const uint8 *chunk_name)

{
  /* isnonalpha(c) on each of the four bytes */
  if (chunk_name[0] < 41 || chunk_name[0] > 122 || (chunk_name[0] > 90 && chunk_name[0] < 97) ||
      chunk_name[1] < 41 || chunk_name[1] > 122 || (chunk_name[1] > 90 && chunk_name[1] < 97) ||
      chunk_name[2] < 41 || chunk_name[2] > 122 || (chunk_name[2] > 90 && chunk_name[2] < 97) ||
      chunk_name[3] < 41 || chunk_name[3] > 122 || (chunk_name[3] > 90 && chunk_name[3] < 97))
    /* a tail jump (b) to png_chunk_error */
    png_chunk_error(png_ptr,STRING_INVALID_CHUNK_TYPE);
}

/* ==== 0x010354E0  (file offset 0x354E0)  png_combine_row ============================================= */
/* libpng 1.2.0's png_combine_row(png_ptr, row, mask) (pngrutil.c, built without
   PNG_READ_PACKSWAP_SUPPORTED, so the shifts always run from the high bits): with mask 0xff the whole row,
   png_memcpy(row, png_ptr->row_buf + 1, (png_ptr->width * png_ptr->row_info.pixel_depth + 7) >> 3) (width
   at +0xfc, row_buf at +0x120, pixel_depth at +0x13f), a tail jump to thunk_swv_memcpy; otherwise the
   pixels the interlace mask selects (one bit a pixel, from 0x80, repeating every 8), by pixel depth: 1, 2
   and 4 bits merged into the row's bytes (the keep masks 0x7f7f, 0x3f3f and 0x0f0f shifted), other depths
   copied whole (thunk_swv_memcpy, pixel_depth >> 3 bytes a pixel). No result: Ghidra's byte * was r0 as
   the loops leave it. Evidence: 0x010354e0 - 0x010356f8 (`cmp r4, #0xff`, `muleq r3, r2, r9` / `addeq r2,
   r3, #0x7` / `moveq r2, r2, lsr #0x3` / `beq 0x01039dec`, `cmp r2, #0x1` / `#0x2` / `#0x4`, `eor r6, r1,
   r10, lsr #0x11` 0x7f7f, `ldr r6, [0x1035700]` 0x3f3f, `ldr r6, [0x10356fc]` 0x0f0f, `tst r1, r4`, `rsb
   r8, r0, #0x7` / `and r7, r7, r6, lsr r8` / `orr r5, r7, r5, lsl r0`, `movne r1, r1, asr #0x1`, `cmp r12,
   r9` / `bcc`, `movne r7, r2, lsr #0x3`, `tst r8, r4` / `blne 0x01039dec`, `movne r8, r8, lsr #0x1`). */
void png_combine_row(uint8 *png_ptr,uint8 *row,int32 mask)

{
  uint8 *sp = *(uint8 **)(png_ptr + 0x120) + 1;
  uint8 *dp = row;
  uint32 row_width = *(uint32 *)(png_ptr + 0xfc);
  uint32 pixel_depth = *(png_ptr + 0x13f);
  uint32 pixel_bytes;
  uint32 i;
  int32 m = 0x80;
  int32 shift;

  if (mask == 0xff)
    thunk_swv_memcpy((undefined4)row,(undefined4)sp,(row_width * pixel_depth + 7) >> 3);
  else if (pixel_depth == 1) {
    shift = 7;
    for (i = 0; i < row_width; i++) {
      if ((m & mask) != 0)
        *dp = (uint8)((*dp & 0x7f7f >> (7 - shift)) | ((*sp >> shift & 1) << shift));
      if (shift == 0) {
        shift = 7;
        sp++;
        dp++;
      }
      else
        shift -= 1;
      if (m == 1)
        m = 0x80;
      else
        m >>= 1;
    }
  }
  else if (pixel_depth == 2) {
    shift = 6;
    for (i = 0; i < row_width; i++) {
      if ((m & mask) != 0)
        *dp = (uint8)((*dp & INTEGER_16191 >> (6 - shift)) | ((*sp >> shift & 3) << shift));
      if (shift == 0) {
        shift = 6;
        sp++;
        dp++;
      }
      else
        shift -= 2;
      if (m == 1)
        m = 0x80;
      else
        m >>= 1;
    }
  }
  else if (pixel_depth == 4) {
    shift = 4;
    for (i = 0; i < row_width; i++) {
      if ((m & mask) != 0)
        *dp = (uint8)((*dp & INTEGER_3855 >> (4 - shift)) | ((*sp >> shift & 0xf) << shift));
      if (shift == 0) {
        shift = 4;
        sp++;
        dp++;
      }
      else
        shift -= 4;
      if (m == 1)
        m = 0x80;
      else
        m >>= 1;
    }
  }
  else {
    pixel_bytes = pixel_depth >> 3;
    for (i = 0; i < row_width; i++) {
      if ((m & mask) != 0)
        thunk_swv_memcpy((undefined4)dp,(undefined4)sp,pixel_bytes);
      if (m == 1)
        m = 0x80;
      else
        m >>= 1;
      sp += pixel_bytes;
      dp += pixel_bytes;
    }
  }
}

/* ==== 0x01035704  (file offset 0x35704)  png_crc_error =============================================== */
/* libpng 1.2.0's png_crc_error(png_ptr) (pngrutil.c): reads the chunk's 4-byte CRC (png_read_data) and
   returns 1 when it differs from the running crc (+0x144), unless the check is off: for an ancillary
   chunk (bit 0x20 of chunk_name[0], +0x150) when flags (+0xa0) has both PNG_FLAG_CRC_ANCILLARY_USE
   (0x100) and _NOWARN (0x200), for a critical one with PNG_FLAG_CRC_CRITICAL_IGNORE (0x800). Ghidra's
   three extra arguments were phantoms. Called by png_crc_finish and png_handle_PLTE. Evidence:
   0x01035704 - 0x01035770 (`ldrb [r0, #0x150]` / `tst #0x20`, `bics r0, #0x300, r0`, `tst #0x800`, `mov
   r2, #4` / `bl png_read_data`, `bl png_get_uint_32` / `ldr [r4, #0x144]` / `cmp`). */
int32 png_crc_error(uint8 *png_ptr)

{
  uint8 crc_bytes[4];
  int32 need_crc = 1;

  if ((png_ptr[0x150] & 0x20) != 0) {   /* ancillary */
    /* PNG_FLAG_CRC_ANCILLARY_MASK == PNG_FLAG_CRC_ANCILLARY_USE | PNG_FLAG_CRC_ANCILLARY_NOWARN */
    if ((*(uint32 *)(png_ptr + 0xa0) & 0x300) == 0x300)
      need_crc = 0;
  }
  else if ((*(uint32 *)(png_ptr + 0xa0) & 0x800) != 0)   /* critical, PNG_FLAG_CRC_CRITICAL_IGNORE */
    need_crc = 0;

  png_read_data(png_ptr,crc_bytes,4);
  if (need_crc)
    return png_get_uint_32(crc_bytes) != *(uint32 *)(png_ptr + 0x144);
  return 0;
}

/* ==== 0x01035774  (file offset 0x35774)  png_crc_finish ============================================== */
/* libpng 1.2.0's png_crc_finish(png_ptr, skip) (pngrutil.c): reads the skip bytes left in the chunk
   through png_crc_read into zbuf (+0xe0), zbuf_size (+0xe4) at a time, then checks the CRC
   (png_crc_error): on a mismatch png_chunk_warning("CRC error") for an ancillary chunk without
   PNG_FLAG_CRC_ANCILLARY_NOWARN (0x200) or a critical one with PNG_FLAG_CRC_CRITICAL_USE (0x400), else
   png_chunk_error, and returns 1; else 0. Called by the chunk handlers (png_handle_IEND and
   png_handle_unknown by tail jumps), png_read_end and png_read_info. Evidence: 0x01035774 - 0x0103580c
   (`ldr r6, [r0, #0xe4]`, `cmp r5, r6` / `bhi`, the two `bl png_crc_read`, `bl png_crc_error`, `tst
   #0x20`, `tst #0x200`, `tst #0x400`, `bl png_chunk_warning`, `bl png_chunk_error`, `mov r0, #1`). */
int32 png_crc_finish(uint8 *png_ptr,uint32 skip)

{
  uint32 i;
  uint32 istop = *(uint32 *)(png_ptr + 0xe4);   /* zbuf_size */

  for (i = skip; i > istop; i -= istop)
    png_crc_read(png_ptr,*(uint8 **)(png_ptr + 0xe0),*(uint32 *)(png_ptr + 0xe4));
  if (i != 0)
    png_crc_read(png_ptr,*(uint8 **)(png_ptr + 0xe0),i);

  if (png_crc_error(png_ptr)) {
    if (((png_ptr[0x150] & 0x20) != 0 &&   /* ancillary */
         (*(uint32 *)(png_ptr + 0xa0) & 0x200) == 0) ||   /* PNG_FLAG_CRC_ANCILLARY_NOWARN */
        ((png_ptr[0x150] & 0x20) == 0 &&   /* critical */
         (*(uint32 *)(png_ptr + 0xa0) & 0x400) != 0))   /* PNG_FLAG_CRC_CRITICAL_USE */
      png_chunk_warning(png_ptr,STRING_CRC_ERROR);
    else
      png_chunk_error(png_ptr,STRING_CRC_ERROR);
    return 1;
  }
  return 0;
}

/* ==== 0x01035814  (file offset 0x35814)  png_crc_read ================================================ */
/* libpng 1.2.0's png_crc_read(png_ptr, buf, length) (pngrutil.c): png_read_data(png_ptr, buf, length),
   then png_calculate_crc on the same bytes, a tail jump (0x01035838 `b 0x010353b4`; Ghidra had pasted
   its code here, with three phantom crc32 arguments and a goto). Evidence: 0x01035814 - 0x01035838 (`bl
   0x01036b2c`, r0 - r2 restored, `pop {r4, r5, r6, lr}` / `b 0x010353b4`). */
void png_crc_read(uint8 *png_ptr,uint8 *buf,uint32 length)

{
  png_read_data(png_ptr,buf,length);
  png_calculate_crc(png_ptr,buf,length);
}

/* ==== 0x01035B70  (file offset 0x35B70)  png_do_read_interlace ======================================= */
/* libpng 1.2.0's png_do_read_interlace(png_ptr) (pngrutil.c, without PNG_READ_PACKSWAP_SUPPORTED):
   expands the current pass's row in place (row_buf +0x120, plus 1; row_info +0x134) to its final width,
   width * png_pass_inc[pass] (pass +0x158; png_pass_inc {8, 8, 4, 4, 2, 2, 1} at 0x0103FF18), working
   from the right: 1, 2 and 4-bit pixels shifted within the bytes (masks 0x7f7f, 0x3f3f, 0x0f0f), larger
   ones copied pixel_depth / 8 bytes at a time through an 8-byte buffer with thunk_swv_memcpy; then sets
   width and rowbytes. Ghidra's three extra arguments were that buffer, on the stack. Called by
   png_read_row (Ghidra had dropped png_ptr there). Evidence: 0x01035b70 - 0x01035e70 (`add r4, r0,
   #0x134`, `ldr r1, [r0, #0x120]` / `adds r1, r1, #1` / `cmpne r4, #0`, `ldr fp, [r3, r2, lsl #2]`,
   `ldrb r2, [r4, #0xb]` / `cmp #1` / `#2` / `#4`, the literals 0x7f7f, 0x3f3f, 0x0f0f at 0x01035e78 -
   0x01035e80, `add r0, sp, #4` / `bl thunk_swv_memcpy` twice, `str r5, [r4]`, `str r0, [r4, #4]`). */
void png_do_read_interlace(uint8 *png_ptr)

{
  uint8 *row_info = png_ptr + 0x134;
  uint8 *row = *(uint8 **)(png_ptr + 0x120) + 1;   /* row_buf + 1 */
  int32 pass = png_ptr[0x158];
  const int32 *png_pass_inc = PNG_PASS_INC;
  uint32 final_width;
  uint8 *sp;
  uint8 *dp;
  int32 sshift;
  int32 dshift;
  int32 jstop;
  uint8 v;
  uint8 pixel[8];
  uint32 pixel_bytes;
  uint32 i;
  int32 j;

  if (row != NULL && row_info != NULL) {
    final_width = *(uint32 *)row_info * png_pass_inc[pass];
    jstop = png_pass_inc[pass];

    switch (row_info[0xb]) {   /* pixel_depth */
    case 1:
      sp = row + ((*(uint32 *)row_info - 1) >> 3);
      dp = row + ((final_width - 1) >> 3);
      sshift = 7 - (int32)((*(uint32 *)row_info + 7) & 7);
      dshift = 7 - (int32)((final_width + 7) & 7);
      for (i = 0; i < *(uint32 *)row_info; i++) {
        v = (uint8)((*sp >> sshift) & 1);
        for (j = 0; j < jstop; j++) {
          *dp &= (uint8)((0x7f7f >> (7 - dshift)) & 0xff);
          *dp |= (uint8)(v << dshift);
          if (dshift == 7) {
            dshift = 0;
            dp--;
          }
          else
            dshift += 1;
        }
        if (sshift == 7) {
          sshift = 0;
          sp--;
        }
        else
          sshift += 1;
      }
      break;
    case 2:
      sp = row + ((*(uint32 *)row_info - 1) >> 2);
      dp = row + ((final_width - 1) >> 2);
      sshift = (int32)((3 - ((*(uint32 *)row_info + 3) & 3)) << 1);
      dshift = (int32)((3 - ((final_width + 3) & 3)) << 1);
      for (i = 0; i < *(uint32 *)row_info; i++) {
        v = (uint8)((*sp >> sshift) & 3);
        for (j = 0; j < jstop; j++) {
          *dp &= (uint8)((0x3f3f >> (6 - dshift)) & 0xff);
          *dp |= (uint8)(v << dshift);
          if (dshift == 6) {
            dshift = 0;
            dp--;
          }
          else
            dshift += 2;
        }
        if (sshift == 6) {
          sshift = 0;
          sp--;
        }
        else
          sshift += 2;
      }
      break;
    case 4:
      sp = row + ((*(uint32 *)row_info - 1) >> 1);
      dp = row + ((final_width - 1) >> 1);
      sshift = (int32)((1 - ((*(uint32 *)row_info + 1) & 1)) << 2);
      dshift = (int32)((1 - ((final_width + 1) & 1)) << 2);
      for (i = 0; i < *(uint32 *)row_info; i++) {
        v = (uint8)((*sp >> sshift) & 0xf);
        for (j = 0; j < jstop; j++) {
          *dp &= (uint8)((0xf0f >> (4 - dshift)) & 0xff);
          *dp |= (uint8)(v << dshift);
          if (dshift == 4) {
            dshift = 0;
            dp--;
          }
          else
            dshift += 4;
        }
        if (sshift == 4) {
          sshift = 0;
          sp--;
        }
        else
          sshift += 4;
      }
      break;
    default:
      pixel_bytes = row_info[0xb] >> 3;
      sp = row + (*(uint32 *)row_info - 1) * pixel_bytes;
      dp = row + (final_width - 1) * pixel_bytes;
      for (i = 0; i < *(uint32 *)row_info; i++) {
        thunk_swv_memcpy(pixel,sp,pixel_bytes);
        for (j = 0; j < jstop; j++) {
          thunk_swv_memcpy(dp,pixel,pixel_bytes);
          dp -= pixel_bytes;
        }
        sp -= pixel_bytes;
      }
      break;
    }
    *(uint32 *)row_info = final_width;
    *(uint32 *)(row_info + 4) = (final_width * row_info[0xb] + 7) >> 3;   /* rowbytes */
  }
}

/* ==== 0x01036424  (file offset 0x36424)  png_get_uint_16 ============================================= */
/* libpng 1.2.0's png_get_uint_16(buf) (pngrutil.c): the big-endian 16-bit value at buf. Evidence:
   0x01036424 - 0x01036434 (`ldrb r1, [r0]` / `ldrb r0, [r0, #1]` / `add r0, r0, r1, lsl #8`). */
uint16 png_get_uint_16(const uint8 *buf)

{
  return (uint16)((buf[0] << 8) + buf[1]);
}

/* ==== 0x01036438  (file offset 0x36438)  png_get_uint_32 ============================================= */
/* libpng 1.2.0's png_get_uint_32(buf) (pngrutil.c): the big-endian 32-bit value at buf. Evidence:
   0x01036438 - 0x01036458 (four `ldrb`, `lsl #24` / `#16` / `#8`). */
uint32 png_get_uint_32(const uint8 *buf)

{
  return ((uint32)buf[0] << 24) + ((uint32)buf[1] << 16) + ((uint32)buf[2] << 8) + (uint32)buf[3];
}

/* ==== 0x01036474  (file offset 0x36474)  png_handle_IEND ============================================= */
/* libpng 1.2.0's png_handle_IEND(png_ptr, info_ptr, length) (pngrutil.c): png_error("No image in file")
   unless mode (+0x9c) has PNG_HAVE_IHDR (1) and PNG_HAVE_IDAT (4); sets PNG_AFTER_IDAT | PNG_HAVE_IEND
   (0x18), warns "Incorrect IEND chunk length" (0x01040FEC) for a nonzero length and skips it with
   png_crc_finish, the binary's tail jump (Ghidra had pasted png_crc_finish's body and given png_error
   three extra arguments). info_ptr is not read. Called by png_read_end and png_read_info. Evidence:
   0x01036474 - 0x010364c8 (`tst r0, #1` / `tstne r0, #4` / `bleq png_error`, `orr r0, r0, #0x18`, `blne
   png_warning`, `mov r1, r5` / `b png_crc_finish`). */
void png_handle_IEND(uint8 *png_ptr,uint8 *info_ptr,uint32 length)

{
  /* mode +0x9c: PNG_HAVE_IHDR, PNG_HAVE_IDAT */
  if ((*(uint32 *)(png_ptr + 0x9c) & 1) == 0 || (*(uint32 *)(png_ptr + 0x9c) & 4) == 0)
    png_error(png_ptr,STRING_NO_IMAGE_IN_FILE);

  *(uint32 *)(png_ptr + 0x9c) |= 0x18;   /* PNG_AFTER_IDAT | PNG_HAVE_IEND */

  if (length != 0)
    png_warning(png_ptr,STRING_INCORRECT_IEND_CHUNK_LENGTH);
  /* a tail jump (b) to png_crc_finish */
  png_crc_finish(png_ptr,length);
}

/* ==== 0x010364D4  (file offset 0x364D4)  png_handle_IHDR ============================================= */
/* libpng 1.2.0's png_handle_IHDR(png_ptr, info_ptr, length) (pngrutil.c, without MNG features):
   png_error("Out of place IHDR") when PNG_HAVE_IHDR (1) is already in mode (+0x9c) and "Invalid IHDR
   chunk" unless length is 13; sets PNG_HAVE_IHDR, reads the 13 bytes (png_crc_read, png_crc_finish) and
   keeps width (+0xfc), height (+0x100), bit_depth (+0x15b), interlaced (+0x157), color_type (+0x15a),
   channels (+0x15e: 1 grey or palette, 3 RGB, 2 grey + alpha, 4 RGBA; unchanged for the invalid types),
   pixel_depth (+0x15d) and rowbytes (+0x10c), then png_set_IHDR. Called by png_read_end and
   png_read_info. Evidence: 0x010364d4 - 0x01036604 (`blne png_error` twice, `cmp r5, #0xd`, `orr r0,
   r0, #1`, `mov r2, #0xd` / `bl png_crc_read`, `bl png_crc_finish`, the two `bl png_get_uint_32`, `strb
   [r4, #0x15b]` / `#0x157` / `#0x15a`, `addls pc, pc, r0, lsl #2`, `strb r7, [r4, #0x15e]`, `bl
   png_set_IHDR`). */
void png_handle_IHDR(uint8 *png_ptr,uint8 *info_ptr,uint32 length)

{
  uint8 buf[13];
  uint32 width;
  uint32 height;
  int32 bit_depth;
  int32 color_type;
  int32 compression_type;
  int32 filter_type;
  int32 interlace_type;

  if ((*(uint32 *)(png_ptr + 0x9c) & 1) != 0)   /* mode & PNG_HAVE_IHDR */
    png_error(png_ptr,STRING_OUT_OF_PLACE_IHDR);

  /* check the length */
  if (length != 13)
    png_error(png_ptr,STRING_INVALID_IHDR_CHUNK);

  *(uint32 *)(png_ptr + 0x9c) |= 1;   /* PNG_HAVE_IHDR */

  png_crc_read(png_ptr,buf,13);
  png_crc_finish(png_ptr,0);

  width = png_get_uint_32(buf);
  height = png_get_uint_32(buf + 4);
  bit_depth = buf[8];
  color_type = buf[9];
  compression_type = buf[10];
  filter_type = buf[11];
  interlace_type = buf[12];

  /* set internal variables */
  *(uint32 *)(png_ptr + 0xfc) = width;
  *(uint32 *)(png_ptr + 0x100) = height;
  png_ptr[0x15b] = (uint8)bit_depth;
  png_ptr[0x157] = (uint8)interlace_type;
  png_ptr[0x15a] = (uint8)color_type;

  /* find number of channels */
  switch (color_type) {
  case 0:   /* PNG_COLOR_TYPE_GRAY */
  case 3:   /* PNG_COLOR_TYPE_PALETTE */
    png_ptr[0x15e] = 1;
    break;
  case 2:   /* PNG_COLOR_TYPE_RGB */
    png_ptr[0x15e] = 3;
    break;
  case 4:   /* PNG_COLOR_TYPE_GRAY_ALPHA */
    png_ptr[0x15e] = 2;
    break;
  case 6:   /* PNG_COLOR_TYPE_RGB_ALPHA */
    png_ptr[0x15e] = 4;
    break;
  }

  /* set up other useful info */
  png_ptr[0x15d] = (uint8)(png_ptr[0x15e] * bit_depth);   /* pixel_depth */
  *(uint32 *)(png_ptr + 0x10c) = (width * png_ptr[0x15d] + 7) >> 3;   /* rowbytes */
  png_set_IHDR(png_ptr,info_ptr,width,height,bit_depth,color_type,interlace_type,compression_type,
               filter_type);
}

/* ==== 0x01036610  (file offset 0x36610)  png_handle_PLTE ============================================= */
/* libpng 1.2.0's png_handle_PLTE(png_ptr, info_ptr, length) (pngrutil.c, without
   PNG_READ_OPT_PLTE_SUPPORTED): png_error "Missing IHDR before PLTE" / "Duplicate PLTE chunk" (one
   shared call), or a warning ("Invalid PLTE after IDAT", "Ignoring PLTE chunk in grayscale PNG") and
   png_crc_finish to skip it; sets PNG_HAVE_PLTE (2) in mode (+0x9c); skips it too for a non-palette
   colour image. For a palette image a length over 768 or not a multiple of 3 is png_error("Invalid
   palette chunk") (the source's warning for non-palette images compiles away here, color_type being 3),
   then length / 3 RGB entries are read (png_crc_read, 3 bytes each) into a 768-byte palette, checked
   (png_crc_finish; the source's ancillary CRC handling is kept, color_type being reloaded) and stored
   with png_set_PLTE; an earlier tRNS longer than the palette is cut down with the warnings "Truncating
   incorrect tRNS chunk length" (num_trans +0x14e) and "Truncating incorrect info tRNS chunk length"
   (+0x16). The % 3 and / 3 are the runtime's swv_rt_udiv and swv_rt_sdiv. Called by png_read_end and
   png_read_info. Evidence: 0x01036610 - 0x01036814 (`sub sp, sp, #0x308`, `tst r0, #1` / `#4` / `#2`,
   `orr r0, r0, #2`, `ldrb [r4, #0x15a]` / `tst #2` / `cmp #3`, `cmp r5, #0x300` / `bl swv_rt_udiv` /
   `cmp r1, #0`, `bl swv_rt_sdiv`, `mov r2, #3` / `bl png_crc_read`, `bl png_crc_error`, `tst #0x100`,
   `bl png_set_PLTE`, `ldrh [r5, #0x4e]`, `ldrh [r7, #0x16]`). */
void png_handle_PLTE(uint8 *png_ptr,uint8 *info_ptr,uint32 length)

{
  uint8 palette[3 * 256];   /* png_color[PNG_MAX_PALETTE_LENGTH] */
  int32 num;
  int32 i;
  uint8 *pal_ptr;
  uint8 buf[3];
  const char *error_message = NULL;
  const char *message = NULL;

  /* mode +0x9c */
  if ((*(uint32 *)(png_ptr + 0x9c) & 1) == 0)   /* PNG_HAVE_IHDR */
    error_message = STRING_MISSING_IHDR_BEFORE_PLTE;
  else if ((*(uint32 *)(png_ptr + 0x9c) & 4) != 0)   /* PNG_HAVE_IDAT */
    message = STRING_INVALID_PLTE_AFTER_IDAT;
  else if ((*(uint32 *)(png_ptr + 0x9c) & 2) != 0)   /* PNG_HAVE_PLTE */
    error_message = STRING_DUPLICATE_PLTE_CHUNK;
  /* the binary shares one png_error call */
  if (error_message != NULL)
    png_error(png_ptr,error_message);

  if (message == NULL) {
    *(uint32 *)(png_ptr + 0x9c) |= 2;   /* PNG_HAVE_PLTE */
    if ((png_ptr[0x15a] & 2) == 0)   /* color_type & PNG_COLOR_MASK_COLOR */
      message = STRING_IGNORING_PLTE_CHUNK_IN_GRAYSCALE_PNG;
  }
  /* the binary shares one png_warning call, and one png_crc_finish with the non-palette images */
  if (message != NULL)
    png_warning(png_ptr,message);
  if (message != NULL || png_ptr[0x15a] != 3) {   /* PNG_COLOR_TYPE_PALETTE */
    png_crc_finish(png_ptr,length);
    return;
  }

  if (length > 3 * 256 || swv_rt_udiv(3,length).high != 0)
    png_error(png_ptr,STRING_INVALID_PALETTE_CHUNK);

  num = swv_rt_sdiv(3,(int32)length).low;
  for (i = 0, pal_ptr = palette; i < num; i++, pal_ptr += 3) {
    png_crc_read(png_ptr,buf,3);
    pal_ptr[0] = buf[0];   /* red */
    pal_ptr[1] = buf[1];   /* green */
    pal_ptr[2] = buf[2];   /* blue */
  }

  /* If we actually NEED the PLTE chunk (ie for a paletted image), we do whatever the normal CRC
     configuration tells us.  However, if we have an RGB image, the PLTE can be considered ancillary, so
     we will act as though it is. */
  if (png_ptr[0x15a] == 3)
    png_crc_finish(png_ptr,0);
  else if (png_crc_error(png_ptr)) {   /* Only if we have a CRC error */
    /* flags +0xa0 */
    if ((*(uint32 *)(png_ptr + 0xa0) & 0x100) == 0) {   /* PNG_FLAG_CRC_ANCILLARY_USE */
      if ((*(uint32 *)(png_ptr + 0xa0) & 0x200) != 0)   /* PNG_FLAG_CRC_ANCILLARY_NOWARN */
        png_chunk_error(png_ptr,STRING_CRC_ERROR);
      else {
        png_chunk_warning(png_ptr,STRING_CRC_ERROR);
        return;
      }
    }
    /* Otherwise, we (optionally) emit a warning and use the chunk. */
    else if ((*(uint32 *)(png_ptr + 0xa0) & 0x200) == 0)
      png_chunk_warning(png_ptr,STRING_CRC_ERROR);
  }

  png_set_PLTE(png_ptr,info_ptr,palette,num);

  if (png_ptr[0x15a] == 3) {
    if (info_ptr != NULL && (*(uint32 *)(info_ptr + 8) & 0x10) != 0) {   /* valid & PNG_INFO_tRNS */
      if (*(uint16 *)(png_ptr + 0x14e) > (uint16)num) {   /* num_trans */
        png_warning(png_ptr,
                    STRING_TRUNCATING_INCORRECT_TRNS_CHUNK_LENGTH);
        *(uint16 *)(png_ptr + 0x14e) = (uint16)num;
      }
      if (*(uint16 *)(info_ptr + 0x16) > (uint16)num) {
        png_warning(png_ptr,
                    STRING_TRUNCATING_INCORRECT_INFO_TRNS_CHUNK_LENGTH);
        *(uint16 *)(info_ptr + 0x16) = (uint16)num;
      }
    }
  }
}

/* ==== 0x01036838  (file offset 0x36838)  png_handle_tRNS ============================================= */
/* libpng 1.2.0's png_handle_tRNS(png_ptr, info_ptr, length) (pngrutil.c): png_error "Missing IHDR before
   tRNS"; for a tRNS after IDAT or a second one, and for a bad length ("Incorrect tRNS chunk length", "Zero
   length tRNS chunk") or a colour type with alpha ("tRNS chunk not allowed with alpha channel"), a warning
   and png_crc_finish to skip it (the binary shares that png_warning call); "Missing PLTE before tRNS" is
   only a warning. Reads a palette image's alpha table (length bytes, at most num_palette +0x14c when PLTE
   came first, into a 256-byte buffer: CVE-2004-0597, a tRNS longer than 256 bytes before PLTE overruns the
   stack, fixed in libpng 1.2.6; kept as is), an RGB image's 6-byte colour key (trans_values.red / .green /
   .blue, +0x16a / +0x16c / +0x16e) or a grey image's 2-byte one (.gray, +0x170), sets num_trans (+0x14e),
   and when png_crc_finish finds the CRC good stores them with png_set_tRNS(png_ptr, info_ptr, readbuf,
   num_trans, &trans_values +0x168). Called by png_read_end and png_read_info (Ghidra had dropped all three
   arguments there). Evidence: 0x01036838 - 0x010369d4 (`sub sp, sp, #0x108`, `tst r0, #1` / `bl
   png_error`, `tst r0, #4`, `ldrne r0, [r7, #8]` / `tstne r0, #0x10`, `ldrb [r4, #0x15a]` / `cmp #3` /
   `#2` / `#0`, `ldrh [r6, #0x4c]`, `strh [r6, #0x4e]`, the three `bl png_get_uint_16`, `bl png_warning` /
   `bl png_crc_finish` at 0x0103696c, `add r3, r4, #0x168` / `bl png_set_tRNS`). */
void png_handle_tRNS(uint8 *png_ptr,uint8 *info_ptr,uint32 length)

{
  uint8 readbuf[256];   /* PNG_MAX_PALETTE_LENGTH */
  uint8 buf[6];
  const char *message = NULL;

  /* mode +0x9c */
  if ((*(uint32 *)(png_ptr + 0x9c) & 1) == 0)   /* PNG_HAVE_IHDR */
    png_error(png_ptr,STRING_MISSING_IHDR_BEFORE_TRNS);
  else if ((*(uint32 *)(png_ptr + 0x9c) & 4) != 0)   /* PNG_HAVE_IDAT */
    message = STRING_INVALID_TRNS_AFTER_IDAT;
  else if (info_ptr != NULL && (*(uint32 *)(info_ptr + 8) & 0x10) != 0)   /* valid & PNG_INFO_tRNS */
    message = STRING_DUPLICATE_TRNS_CHUNK;

  if (message == NULL) {
    if (png_ptr[0x15a] == 3) {   /* PNG_COLOR_TYPE_PALETTE */
      if ((*(uint32 *)(png_ptr + 0x9c) & 2) == 0)   /* PNG_HAVE_PLTE */
        /* Should be an error, but we can cope with it */
        png_warning(png_ptr,STRING_MISSING_PLTE_BEFORE_TRNS);
      else if (length > *(uint16 *)(png_ptr + 0x14c))   /* num_palette */
        message = STRING_INCORRECT_TRNS_CHUNK_LENGTH;

      if (message == NULL && length == 0)
        message = STRING_ZERO_LENGTH_TRNS_CHUNK;
      if (message == NULL) {
        png_crc_read(png_ptr,readbuf,length);
        *(uint16 *)(png_ptr + 0x14e) = (uint16)length;   /* num_trans */
      }
    }
    else if (png_ptr[0x15a] == 2) {   /* PNG_COLOR_TYPE_RGB */
      if (length != 6)
        message = STRING_INCORRECT_TRNS_CHUNK_LENGTH;
      else {
        png_crc_read(png_ptr,buf,length);
        *(uint16 *)(png_ptr + 0x14e) = 1;
        *(uint16 *)(png_ptr + 0x16a) = png_get_uint_16(buf);   /* trans_values.red */
        *(uint16 *)(png_ptr + 0x16c) = png_get_uint_16(buf + 2);   /* .green */
        *(uint16 *)(png_ptr + 0x16e) = png_get_uint_16(buf + 4);   /* .blue */
      }
    }
    else if (png_ptr[0x15a] == 0) {   /* PNG_COLOR_TYPE_GRAY */
      if (length != 2)
        message = STRING_INCORRECT_TRNS_CHUNK_LENGTH;
      else {
        png_crc_read(png_ptr,buf,2);
        *(uint16 *)(png_ptr + 0x14e) = 1;
        *(uint16 *)(png_ptr + 0x170) = png_get_uint_16(buf);   /* trans_values.gray */
      }
    }
    else
      message = STRING_TRNS_CHUNK_NOT_ALLOWED_WITH_ALPHA;
  }

  if (message != NULL) {
    png_warning(png_ptr,message);
    png_crc_finish(png_ptr,length);
  }
  else if (png_crc_finish(png_ptr,0) == 0)
    png_set_tRNS(png_ptr,info_ptr,readbuf,*(uint16 *)(png_ptr + 0x14e),png_ptr + 0x168);
}

/* ==== 0x010369F4  (file offset 0x369F4)  png_handle_unknown ========================================== */
/* libpng 1.2.0's png_handle_unknown(png_ptr, info_ptr, length) (pngrutil.c, without unknown or user
   chunk support): after IDAT (mode +0x9c & 4) any chunk but IDAT (swv_memcmp with "IDAT") sets
   PNG_AFTER_IDAT (8); checks the name (png_check_chunk_name on chunk_name +0x150), png_chunk_error
   "unknown critical chunk" for a critical one (bit 0x20 of the first byte clear), and skips the length
   bytes with png_crc_finish, the binary's tail jump (Ghidra had pasted png_crc_finish's body). info_ptr
   is not read. Called by png_read_end and png_read_info. Evidence: 0x010369f4 - 0x01036a64 (`add r5,
   r4, #0x150`, `tst r0, #4`, `mov r2, #4` / `bl swv_memcmp`, `orrne r0, r0, #8`, `bl
   png_check_chunk_name`, `tst r0, #0x20` / `bleq png_chunk_error`, `mov r1, r6` / `b png_crc_finish`). */
void png_handle_unknown(uint8 *png_ptr,uint8 *info_ptr,uint32 length)

{
  if ((*(uint32 *)(png_ptr + 0x9c) & 4) != 0) {   /* mode & PNG_HAVE_IDAT */
    /* not an IDAT */
    if (swv_memcmp(png_ptr + 0x150,(const uint8 *)STRING_IDAT,4) != 0)
      *(uint32 *)(png_ptr + 0x9c) |= 8;   /* PNG_AFTER_IDAT */
  }

  png_check_chunk_name(png_ptr,png_ptr + 0x150);

  if ((png_ptr[0x150] & 0x20) == 0)   /* critical */
    png_chunk_error(png_ptr,STRING_UNKNOWN_CRITICAL_CHUNK);

  /* skip = length; a tail jump (b) to png_crc_finish */
  png_crc_finish(png_ptr,length);
}

/* ==== 0x01036DB4  (file offset 0x36DB4)  png_read_filter_row ========================================= */
/* libpng 1.2.0's png_read_filter_row(png_ptr, row_info, row, prev_row, filter) (pngrutil.c): undoes the
   row's PNG filter in place over rowbytes (row_info +4) bytes, bpp being (pixel_depth (+0xb) + 7) >> 3:
   0 none, 1 Sub, 2 Up, 3 Average, 4 Paeth (the predictor of the PNG specification); any other filter
   warns "Ignoring bad adaptive filter type" and zeroes the first byte. Called by png_read_row (Ghidra
   had dropped the filter there, the 5th argument on the stack). Evidence: 0x01036db4 - 0x01036f58 (`cmp
   r12, #4` / `addls pc, pc, r12, lsl #2`, `add r12, r12, #7` / `lsr #3`, the Paeth `rsbmi` absolute
   values, `bl png_warning`, `strb r0, [r2]`). */
void png_read_filter_row(uint8 *png_ptr,uint8 *row_info,uint8 *row,uint8 *prev_row,int32 filter)

{
  uint32 i;
  uint32 istop;
  uint32 bpp;
  uint8 *rp;
  uint8 *pp;
  uint8 *lp;
  uint8 *cp;
  int32 a;
  int32 b;
  int32 c;
  int32 pa;
  int32 pb;
  int32 pc;
  int32 p;

  switch (filter) {
  case 0:   /* PNG_FILTER_VALUE_NONE */
    break;
  case 1:   /* PNG_FILTER_VALUE_SUB */
    istop = *(uint32 *)(row_info + 4);   /* rowbytes */
    bpp = (row_info[0xb] + 7) >> 3;   /* pixel_depth */
    rp = row + bpp;
    lp = row;
    for (i = bpp; i < istop; i++) {
      *rp = (uint8)(((int32)*rp + (int32)*lp++) & 0xff);
      rp++;
    }
    break;
  case 2:   /* PNG_FILTER_VALUE_UP */
    istop = *(uint32 *)(row_info + 4);
    rp = row;
    pp = prev_row;
    for (i = 0; i < istop; i++) {
      *rp = (uint8)(((int32)*rp + (int32)*pp++) & 0xff);
      rp++;
    }
    break;
  case 3:   /* PNG_FILTER_VALUE_AVG */
    rp = row;
    pp = prev_row;
    lp = row;
    bpp = (row_info[0xb] + 7) >> 3;
    istop = *(uint32 *)(row_info + 4) - bpp;
    for (i = 0; i < bpp; i++) {
      *rp = (uint8)(((int32)*rp + ((int32)*pp++ / 2)) & 0xff);
      rp++;
    }
    for (i = 0; i < istop; i++) {
      *rp = (uint8)(((int32)*rp + (int32)(*pp++ + *lp++) / 2) & 0xff);
      rp++;
    }
    break;
  case 4:   /* PNG_FILTER_VALUE_PAETH */
    rp = row;
    pp = prev_row;
    lp = row;
    cp = prev_row;
    bpp = (row_info[0xb] + 7) >> 3;
    istop = *(uint32 *)(row_info + 4) - bpp;
    for (i = 0; i < bpp; i++) {
      *rp = (uint8)(((int32)*rp + (int32)*pp++) & 0xff);
      rp++;
    }
    for (i = 0; i < istop; i++) {   /* use leftover rp,pp */
      a = *lp++;
      b = *pp++;
      c = *cp++;
      p = b - c;
      pc = a - c;
      pa = p < 0 ? -p : p;
      pb = pc < 0 ? -pc : pc;
      pc = (p + pc) < 0 ? -(p + pc) : p + pc;
      p = (pa <= pb && pa <= pc) ? a : (pb <= pc) ? b : c;
      *rp = (uint8)(((int32)*rp + p) & 0xff);
      rp++;
    }
    break;
  default:
    png_warning(png_ptr,STRING_IGNORING_BAD_ADAPTIVE_FILTER_TYPE);
    *row = 0;
    break;
  }
}

/* ==== 0x01036F6C  (file offset 0x36F6C)  png_read_finish_row ========================================= */
/* libpng 1.2.0's png_read_finish_row(png_ptr) (pngrutil.c): counts the row (row_number +0x118); after
   the last one (num_rows +0x104) of an interlaced image (+0x157) clears prev_row (+0x11c,
   png_memset_check) and moves on to the next pass (+0x158) with rows in it, setting iwidth (+0x114) and
   irowbytes (+0x110) and, without PNG_INTERLACE (2) in transformations, num_rows, from the Adam7 tables
   png_pass_start / _inc / _ystart / _yinc (the divisions are the runtime's swv_rt_udiv); after the last
   pass, unless PNG_FLAG_ZLIB_FINISHED (0x20) is in flags, inflates (feeding IDAT chunks as png_read_row
   does) into a 1-byte dummy until Z_STREAM_END, png_error "Not enough image data", "Decompression
   Error" (or the zstream's msg +0xc0) or "Extra compressed data", then sets PNG_AFTER_IDAT and the
   flag; png_error("Extra compression data") for any data left; inflateReset. Ghidra's three extra
   arguments were the chunk_length and dummy buffers on the stack. Called by png_read_row. Evidence:
   0x01036f6c - 0x01037220 (`ldr [r0, #0x118]` / `add #1`, `bl png_memset_check`, `strb r5, [r4,
   #0x158]` / `cmp r5, #7`, the two `bl swv_rt_udiv`, `tst r0, #2`, `add r0, sp, #8` / `str r0, [r4,
   #0xb4]`, `bl inflate`, `bl inflateReset`). */
void png_read_finish_row(uint8 *png_ptr)

{
  const int32 *png_pass_start = PNG_PASS_START;
  const int32 *png_pass_inc = PNG_PASS_INC;
  const int32 *png_pass_ystart = PNG_PASS_YSTART;
  const int32 *png_pass_yinc = PNG_PASS_YINC;
  uint8 chunk_length[4];
  uint8 extra;
  int32 ret;

  (*(uint32 *)(png_ptr + 0x118))++;   /* row_number */
  if (*(uint32 *)(png_ptr + 0x118) < *(uint32 *)(png_ptr + 0x104))   /* num_rows */
    return;

  if (png_ptr[0x157] != 0) {   /* interlaced */
    *(uint32 *)(png_ptr + 0x118) = 0;
    png_memset_check(png_ptr,*(void **)(png_ptr + 0x11c),0,*(uint32 *)(png_ptr + 0x10c) + 1);
    do {
      png_ptr[0x158]++;   /* pass */
      if (png_ptr[0x158] >= 7)
        break;
      /* iwidth, irowbytes */
      *(uint32 *)(png_ptr + 0x114) =
        swv_rt_udiv(png_pass_inc[png_ptr[0x158]],
                    *(uint32 *)(png_ptr + 0xfc) + png_pass_inc[png_ptr[0x158]] - 1 -
                    png_pass_start[png_ptr[0x158]]).low;
      *(uint32 *)(png_ptr + 0x110) = ((*(uint32 *)(png_ptr + 0x114) * png_ptr[0x15d] + 7) >> 3) + 1;
      if ((*(uint32 *)(png_ptr + 0xa4) & 2) == 0) {   /* !PNG_INTERLACE */
        *(uint32 *)(png_ptr + 0x104) =
          swv_rt_udiv(png_pass_yinc[png_ptr[0x158]],
                      *(uint32 *)(png_ptr + 0x100) + png_pass_yinc[png_ptr[0x158]] - 1 -
                      png_pass_ystart[png_ptr[0x158]]).low;
        if (*(uint32 *)(png_ptr + 0x104) == 0)
          continue;
      }
      else
        break;
    } while (*(uint32 *)(png_ptr + 0x114) == 0);

    if (png_ptr[0x158] < 7)
      return;
  }

  if ((*(uint32 *)(png_ptr + 0xa0) & 0x20) == 0) {   /* PNG_FLAG_ZLIB_FINISHED */
    *(uint8 **)(png_ptr + 0xb4) = &extra;   /* zstream.next_out */
    *(uint32 *)(png_ptr + 0xb8) = 1;   /* zstream.avail_out */
    for (;;) {
      if (*(uint32 *)(png_ptr + 0xac) == 0) {
      while (*(uint32 *)(png_ptr + 0x140) == 0) {   /* idat_size */
        png_crc_finish(png_ptr,0);
        png_read_data(png_ptr,chunk_length,4);
        *(uint32 *)(png_ptr + 0x140) = png_get_uint_32(chunk_length);
        png_reset_crc(png_ptr);
        png_crc_read(png_ptr,png_ptr + 0x150,4);   /* chunk_name */
        if (swv_memcmp(png_ptr + 0x150,(const uint8 *)STRING_IDAT,4))
          png_error(png_ptr,STRING_NOT_ENOUGH_IMAGE_DATA_2);
      }
      /* zstream: next_in +0xa8, avail_in +0xac; zbuf +0xe0, zbuf_size +0xe4 */
      *(uint32 *)(png_ptr + 0xac) = *(uint32 *)(png_ptr + 0xe4);
      *(uint8 **)(png_ptr + 0xa8) = *(uint8 **)(png_ptr + 0xe0);
      if (*(uint32 *)(png_ptr + 0xe4) > *(uint32 *)(png_ptr + 0x140))
        *(uint32 *)(png_ptr + 0xac) = *(uint32 *)(png_ptr + 0x140);
      png_crc_read(png_ptr,*(uint8 **)(png_ptr + 0xe0),*(uint32 *)(png_ptr + 0xac));
      *(uint32 *)(png_ptr + 0x140) -= *(uint32 *)(png_ptr + 0xac);
      }
      ret = inflate((z_stream *)(png_ptr + 0xa8),1);   /* Z_PARTIAL_FLUSH */
      if (ret == 1) {   /* Z_STREAM_END */
        if (*(uint32 *)(png_ptr + 0xb8) == 0 || *(uint32 *)(png_ptr + 0xac) != 0 ||
            *(uint32 *)(png_ptr + 0x140) != 0)
          png_error(png_ptr,STRING_EXTRA_COMPRESSED_DATA_2);
        *(uint32 *)(png_ptr + 0x9c) |= 8;   /* mode |= PNG_AFTER_IDAT */
        *(uint32 *)(png_ptr + 0xa0) |= 0x20;   /* flags |= PNG_FLAG_ZLIB_FINISHED */
        break;
      }
      if (ret != 0)   /* Z_OK */
        png_error(png_ptr,*(const char **)(png_ptr + 0xc0) != NULL ? *(const char **)(png_ptr + 0xc0) :
                          STRING_DECOMPRESSION_ERROR_2);
      if (*(uint32 *)(png_ptr + 0xb8) == 0)
        png_error(png_ptr,STRING_EXTRA_COMPRESSED_DATA_2);
    }
    *(uint32 *)(png_ptr + 0xb8) = 0;
  }

  if (*(uint32 *)(png_ptr + 0x140) != 0 || *(uint32 *)(png_ptr + 0xac) != 0)
    png_error(png_ptr,STRING_EXTRA_COMPRESSION_DATA);

  inflateReset((z_stream *)(png_ptr + 0xa8));

  *(uint32 *)(png_ptr + 0x9c) |= 8;   /* PNG_AFTER_IDAT */
}

/* ==== 0x01037904  (file offset 0x37904)  png_read_start_row ========================================== */
/* libpng 1.2.0's png_read_start_row(png_ptr) (pngrutil.c, with only the pack and user transformations
   built in): clears zstream.avail_in (+0xac), runs png_init_read_transformations, and sets num_rows
   (+0x104), iwidth (+0x114) and irowbytes (+0x110), for an interlaced image from the Adam7 tables (pass
   0's rows unless PNG_INTERLACE; the divisions are the runtime's swv_rt_udiv; the source's irowbytes
   overflow check compiles away, png_size_t being 32 bits); then png_mallocs big_row_buf (+0x180) for
   the widest row (width rounded up to 8 pixels at max_pixel_depth, 8 for packed depths below 8, plus a
   byte and a pixel, plus 64), row_buf (+0x120) 32 bytes into it, and prev_row (+0x11c) of rowbytes + 1,
   cleared with png_memset_check; sets PNG_FLAG_ROW_INIT (0x40). Called by png_read_row. Evidence:
   0x01037904 - 0x01037a5c (`str r0, [r4, #0xac]`, `bl png_init_read_transformations`, `ldrb [r4,
   #0x157]`, the two `bl swv_rt_udiv`, `cmpne r1, #8` / `movlo r0, #8`, `bic r1, r1, #7`, `add r1, r0,
   #0x41` / `bl png_malloc`, `add r0, r0, #0x20`, `bl png_malloc`, `bl png_memset_check`, `orr r0, r0,
   #0x40`). */
void png_read_start_row(uint8 *png_ptr)

{
  const int32 *png_pass_yinc = PNG_PASS_YINC;
  const int32 *png_pass_ystart = PNG_PASS_YSTART;
  const int32 *png_pass_inc = PNG_PASS_INC;
  const int32 *png_pass_start = PNG_PASS_START;
  int32 max_pixel_depth;
  uint32 row_bytes;

  *(uint32 *)(png_ptr + 0xac) = 0;   /* zstream.avail_in */
  png_init_read_transformations(png_ptr);
  if (png_ptr[0x157] != 0) {   /* interlaced */
    if ((*(uint32 *)(png_ptr + 0xa4) & 2) == 0)   /* !PNG_INTERLACE */
      *(uint32 *)(png_ptr + 0x104) =
        swv_rt_udiv(png_pass_yinc[0],*(uint32 *)(png_ptr + 0x100) + png_pass_yinc[0] - 1 -
                    png_pass_ystart[0]).low;
    else
      *(uint32 *)(png_ptr + 0x104) = *(uint32 *)(png_ptr + 0x100);

    *(uint32 *)(png_ptr + 0x114) =
      swv_rt_udiv(png_pass_inc[png_ptr[0x158]],
                  *(uint32 *)(png_ptr + 0xfc) + png_pass_inc[png_ptr[0x158]] - 1 -
                  png_pass_start[png_ptr[0x158]]).low;
    row_bytes = ((*(uint32 *)(png_ptr + 0x114) * png_ptr[0x15d] + 7) >> 3) + 1;
    *(uint32 *)(png_ptr + 0x110) = row_bytes;
  }
  else {
    *(uint32 *)(png_ptr + 0x104) = *(uint32 *)(png_ptr + 0x100);   /* num_rows = height */
    *(uint32 *)(png_ptr + 0x114) = *(uint32 *)(png_ptr + 0xfc);   /* iwidth = width */
    *(uint32 *)(png_ptr + 0x110) = *(uint32 *)(png_ptr + 0x10c) + 1;   /* irowbytes = rowbytes + 1 */
  }

  max_pixel_depth = png_ptr[0x15d];   /* pixel_depth */
  if ((*(uint32 *)(png_ptr + 0xa4) & 4) != 0 && png_ptr[0x15b] < 8)   /* PNG_PACK, bit_depth */
    max_pixel_depth = 8;

  /* align the width on the next larger 8 pixels.  Mainly used for interlacing */
  row_bytes = (*(uint32 *)(png_ptr + 0xfc) + 7) & ~7;
  /* calculate the maximum bytes needed, adding a byte and a pixel for safety's sake */
  row_bytes = ((row_bytes * (uint32)max_pixel_depth + 7) >> 3) + 1 + ((max_pixel_depth + 7) >> 3);

  *(uint8 **)(png_ptr + 0x180) = (uint8 *)png_malloc(png_ptr,row_bytes + 64);   /* big_row_buf */
  *(uint8 **)(png_ptr + 0x120) = *(uint8 **)(png_ptr + 0x180) + 32;   /* row_buf */

  *(uint8 **)(png_ptr + 0x11c) = (uint8 *)png_malloc(png_ptr,*(uint32 *)(png_ptr + 0x10c) + 1);
  png_memset_check(png_ptr,*(void **)(png_ptr + 0x11c),0,*(uint32 *)(png_ptr + 0x10c) + 1);

  *(uint32 *)(png_ptr + 0xa0) |= 0x40;   /* PNG_FLAG_ROW_INIT */
}
