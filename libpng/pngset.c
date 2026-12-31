/* libpng 1.2.0 pngset.c: the png_set_* storage of IHDR, PLTE and tRNS.    From swv21brew.mod,
   reconstructed from its machine code: the banner of each function gives its address    (see
   ../README.md). libpng 1.2.0 (C) 1998-2001 Glenn Randers-Pehrson and the libpng authors, the libpng
   licence (see libpng/README.md). */
#include "png.h"


/* 0x01042610: was STRING_IMAGE_WIDTH_OR_HEIGHT_IS_ZERO_OFFSET + pc */
static const char STRING_IMAGE_WIDTH_OR_HEIGHT_IS_ZERO[] = "Image width or height is zero in IHDR";
/* 0x01042638: was STRING_INVALID_IMAGE_SIZE_IN_IHDR_OFFSET + pc */
static const char STRING_INVALID_IMAGE_SIZE_IN_IHDR[] = "Invalid image size in IHDR";
/* 0x01042654: was STRING_INVALID_BIT_DEPTH_IN_IHDR_OFFSET + pc */
static const char STRING_INVALID_BIT_DEPTH_IN_IHDR[] = "Invalid bit depth in IHDR";
/* 0x01042670: was STRING_INVALID_COLOR_TYPE_IN_IHDR_OFFSET + pc */
static const char STRING_INVALID_COLOR_TYPE_IN_IHDR[] = "Invalid color type in IHDR";
/* 0x0104268C: was STRING_INVALID_COLOR_TYPE_SLASH_BIT_DEPTH_OFFSET + pc */
static const char STRING_INVALID_COLOR_TYPE_SLASH_BIT_DEPTH[] =
  "Invalid color type/bit depth combination in IHDR";
/* 0x010426C0: was STRING_UNKNOWN_INTERLACE_METHOD_IN_IHDR_OFFSET + pc */
static const char STRING_UNKNOWN_INTERLACE_METHOD_IN_IHDR[] = "Unknown interlace method in IHDR";
/* 0x010426E4: was STRING_UNKNOWN_COMPRESSION_METHOD_IN_IHDR_OFFSET + pc */
static const char STRING_UNKNOWN_COMPRESSION_METHOD_IN_IHDR[] = "Unknown compression method in IHDR";
/* 0x01042708: was STRING_UNKNOWN_FILTER_METHOD_IN_IHDR_OFFSET + pc */
static const char STRING_UNKNOWN_FILTER_METHOD_IN_IHDR[] = "Unknown filter method in IHDR";
/* 0x01042728: was STRING_WIDTH_TOO_LARGE_TO_PROCESS_IMAGE_OFFSET + pc */
static const char STRING_WIDTH_TOO_LARGE_TO_PROCESS_IMAGE[] =
  "Width too large to process image data; rowbytes will overflow.";

/* ==== 0x01037A90  (file offset 0x37A90)  png_set_IHDR ================================================ */
/* libpng 1.2.0's png_set_IHDR(png_ptr, info_ptr, width, height, bit_depth, color_type, interlace_type,
   compression_type, filter_type) (pngset.c, without MNG features): validates the header (png_error
   "Image width or height is zero in IHDR", "Invalid image size in IHDR", "Invalid bit depth in IHDR",
   "Invalid color type in IHDR", "Invalid color type/bit depth combination in IHDR", "Unknown interlace
   method in IHDR", "Unknown compression method in IHDR", "Unknown filter method in IHDR") and stores it
   in the png_info with its channels (+0x1d), pixel_depth (+0x1e) and rowbytes (+0xc; 0 with the warning
   "Width too large to process image data; rowbytes will overflow." when width > 0x7fffffff / bytes per
   pixel, the runtime's swv_rt_udiv). Called by png_handle_IHDR. Evidence: 0x01037a90 - 0x01037c40 (the
   eight `bl png_error`, the `strb` at +0x18 .. +0x1e, `bl swv_rt_udiv`, `bl png_warning`). */
void png_set_IHDR(uint8 *png_ptr,uint8 *info_ptr,uint32 width,uint32 height,int32 bit_depth,
                  int32 color_type,
                  int32 interlace_type,int32 compression_type,int32 filter_type)

{
  int32 rowbytes_per_pixel;

  if (png_ptr == NULL || info_ptr == NULL)
    return;

  /* check for width and height valid values */
  if (width == 0 || height == 0)
    png_error(png_ptr,STRING_IMAGE_WIDTH_OR_HEIGHT_IS_ZERO);
  if (width > 0x7fffffff || height > 0x7fffffff)   /* PNG_MAX_UINT */
    png_error(png_ptr,STRING_INVALID_IMAGE_SIZE_IN_IHDR);

  /* check other values */
  if (bit_depth != 1 && bit_depth != 2 && bit_depth != 4 && bit_depth != 8 && bit_depth != 16)
    png_error(png_ptr,STRING_INVALID_BIT_DEPTH_IN_IHDR);

  if (color_type < 0 || color_type == 1 || color_type == 5 || color_type > 6)
    png_error(png_ptr,STRING_INVALID_COLOR_TYPE_IN_IHDR);

  if ((color_type == 3 && bit_depth > 8) ||
      ((color_type == 2 || color_type == 4 || color_type == 6) && bit_depth < 8))
    png_error(png_ptr,STRING_INVALID_COLOR_TYPE_SLASH_BIT_DEPTH);

  if (interlace_type >= 2)   /* PNG_INTERLACE_LAST */
    png_error(png_ptr,STRING_UNKNOWN_INTERLACE_METHOD_IN_IHDR);

  if (compression_type != 0)   /* PNG_COMPRESSION_TYPE_BASE */
    png_error(png_ptr,STRING_UNKNOWN_COMPRESSION_METHOD_IN_IHDR);

  if (filter_type != 0)   /* PNG_FILTER_TYPE_BASE */
    png_error(png_ptr,STRING_UNKNOWN_FILTER_METHOD_IN_IHDR);

  *(uint32 *)(info_ptr + 0) = width;
  *(uint32 *)(info_ptr + 4) = height;
  info_ptr[0x18] = (uint8)bit_depth;
  info_ptr[0x19] = (uint8)color_type;
  info_ptr[0x1a] = (uint8)compression_type;
  info_ptr[0x1b] = (uint8)filter_type;
  info_ptr[0x1c] = (uint8)interlace_type;
  if (info_ptr[0x19] == 3)   /* PNG_COLOR_TYPE_PALETTE */
    info_ptr[0x1d] = 1;   /* channels */
  else if (info_ptr[0x19] & 2)   /* PNG_COLOR_MASK_COLOR */
    info_ptr[0x1d] = 3;
  else
    info_ptr[0x1d] = 1;
  if (info_ptr[0x19] & 4)   /* PNG_COLOR_MASK_ALPHA */
    info_ptr[0x1d]++;
  info_ptr[0x1e] = (uint8)(info_ptr[0x1d] * info_ptr[0x18]);   /* pixel_depth */

  /* check for overflow */
  rowbytes_per_pixel = (info_ptr[0x1e] + 7) >> 3;
  if (width > swv_rt_udiv((uint32)rowbytes_per_pixel,0x7fffffff).low) {   /* PNG_MAX_UINT / ... */
    png_warning(png_ptr,STRING_WIDTH_TOO_LARGE_TO_PROCESS_IMAGE);
    *(uint32 *)(info_ptr + 0xc) = 0;   /* rowbytes */
  }
  else
    *(uint32 *)(info_ptr + 0xc) = (*(uint32 *)(info_ptr + 0) * info_ptr[0x1e] + 7) >> 3;
}

/* ==== 0x01037C78  (file offset 0x37C78)  png_set_PLTE ================================================ */
/* libpng 1.2.0's png_set_PLTE(png_ptr, info_ptr, palette, num_palette) (pngset.c): frees the old
   palette (png_free_data(PNG_FREE_PLTE 0x1000, 0); Ghidra had added an argument), copies the
   num_palette RGB triples into a new one from png_zalloc, kept in both the png_struct (+0x148,
   num_palette +0x14c) and the png_info (+0x10, +0x14), and sets PNG_FREE_PLTE in free_me (+0x38) and
   PNG_INFO_PLTE (8) in valid. Called by png_handle_PLTE. Evidence: 0x01037c78 - 0x01037cf4 (`mov r2,
   #0x1000` / `mov r3, #0` / `bl png_free_data`, `mov r2, #3` / `bl png_zalloc`, `add r2, r4, r4, lsl
   #1` / `bl thunk_swv_memcpy`, `strh [.., #0x14c]` / `strh [.., #0x14]`). */
void png_set_PLTE(uint8 *png_ptr,uint8 *info_ptr,const uint8 *palette,int32 num_palette)

{
  if (png_ptr == NULL || info_ptr == NULL)
    return;

  png_free_data(png_ptr,info_ptr,0x1000,0);   /* PNG_FREE_PLTE */
  /* sizeof(png_color) 3 */
  *(uint8 **)(png_ptr + 0x148) = (uint8 *)png_zalloc(png_ptr,(uint32)num_palette,3);
  thunk_swv_memcpy(*(uint8 **)(png_ptr + 0x148),palette,(uint32)num_palette * 3);
  *(uint8 **)(info_ptr + 0x10) = *(uint8 **)(png_ptr + 0x148);
  *(uint16 *)(info_ptr + 0x14) = *(uint16 *)(png_ptr + 0x14c) = (uint16)num_palette;

  *(uint32 *)(info_ptr + 0x38) |= 0x1000;   /* free_me |= PNG_FREE_PLTE */
  *(uint32 *)(info_ptr + 8) |= 8;   /* valid |= PNG_INFO_PLTE */
}

/* ==== 0x01037DA8  (file offset 0x37DA8)  png_set_tRNS ================================================ */
/* libpng 1.2.0's png_set_tRNS(png_ptr, info_ptr, trans, num_trans, trans_values) (pngset.c): with a
   palette alpha table trans, frees the old one (png_free_data(PNG_FREE_TRNS 0x2000, 0)) and copies
   num_trans bytes into a new png_malloc block kept in both the png_struct (+0x164) and the png_info
   (+0x28), setting PNG_FREE_TRNS in free_me (+0x38); with a colour key trans_values copies its 10-byte
   png_color_16 to +0x2c (num_trans 0 then counts as 1); stores num_trans (+0x16) and sets PNG_INFO_tRNS
   (0x10) in valid. Called by png_handle_tRNS. Evidence: 0x01037da8 - 0x01037e44 (`mov r2, #0x2000` /
   `bl png_free_data`, `bl png_malloc`, `str [.., #0x164]`, the two `bl thunk_swv_memcpy`, `mov r2,
   #10`, `strh [.., #0x16]`). */
void png_set_tRNS(uint8 *png_ptr,uint8 *info_ptr,const uint8 *trans,int32 num_trans,
                  const uint8 *trans_values)

{
  if (png_ptr == NULL || info_ptr == NULL)
    return;

  if (trans != NULL) {
    png_free_data(png_ptr,info_ptr,0x2000,0);   /* PNG_FREE_TRNS */
    *(uint8 **)(png_ptr + 0x164) = *(uint8 **)(info_ptr + 0x28) =
      (uint8 *)png_malloc(png_ptr,(uint32)num_trans);
    thunk_swv_memcpy(*(uint8 **)(info_ptr + 0x28),trans,(uint32)num_trans);
    *(uint32 *)(info_ptr + 0x38) |= 0x2000;   /* free_me |= PNG_FREE_TRNS */
  }

  if (trans_values != NULL) {
    thunk_swv_memcpy(info_ptr + 0x2c,trans_values,10);   /* sizeof(png_color_16) */
    if (num_trans == 0)
      num_trans = 1;
  }
  *(uint16 *)(info_ptr + 0x16) = (uint16)num_trans;
  *(uint32 *)(info_ptr + 8) |= 0x10;   /* valid |= PNG_INFO_tRNS */
}
