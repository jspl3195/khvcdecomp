/* libpng 1.2.0 pngget.c: the png_get_* accessors.    From swv21brew.mod, reconstructed from its machine
   code: the banner of each function gives its address    (see ../README.md). libpng 1.2.0 (C) 1998-2001
   Glenn Randers-Pehrson and the libpng authors, the libpng licence (see libpng/README.md). */
#include "png.h"


/* 0x01040100: was STRING_WIDTH_TOO_LARGE_FOR_LIBPNG_TO_OFFSET + pc */
static const char STRING_WIDTH_TOO_LARGE_FOR_LIBPNG_TO[] =
  "Width too large for libpng to process image data.";

/* ==== 0x010362A0  (file offset 0x362A0)  png_get_IHDR ================================================ */
/* libpng 1.2.0's png_get_IHDR(png_ptr, info_ptr, width, height, bit_depth, color_type, interlace_type,
   compression_type, filter_type) (pngget.c): with png_ptr, info_ptr and the first four outputs
   non-NULL, copies the png_info's width (+0), height (+4), bit_depth (+0x18), color_type (+0x19) and,
   when asked, compression_type (+0x1a), filter_type (+0x1b), interlace_type (+0x1c); warns "Width too
   large for libpng to process image data." when width > 0x7fffffff / bytes per pixel (the runtime's
   swv_rt_udiv) and returns 1, else 0. Called by the engine's PNG loader swvLoader_DecodePng. Evidence:
   0x010362a0 - 0x0103636c (the six NULL tests, `ldrb [r1, #0x18]` .. `#0x1c`, `cmp #3` / `tst #2` /
   `tst #4`, `mvn r1, #0x80000000` / `bl swv_rt_udiv`, `bl png_warning`). */
uint32 png_get_IHDR(uint8 *png_ptr,uint8 *info_ptr,uint32 *width,uint32 *height,int32 *bit_depth,
                    int32 *color_type,int32 *interlace_type,int32 *compression_type,int32 *filter_type)

{
  int32 pixel_depth;
  int32 channels;
  uint32 rowbytes_per_pixel;

  if (png_ptr != NULL && info_ptr != NULL && width != NULL && height != NULL && bit_depth != NULL &&
      color_type != NULL) {
    *width = *(uint32 *)(info_ptr + 0);
    *height = *(uint32 *)(info_ptr + 4);
    *bit_depth = info_ptr[0x18];
    *color_type = info_ptr[0x19];
    if (compression_type != NULL)
      *compression_type = info_ptr[0x1a];
    if (filter_type != NULL)
      *filter_type = info_ptr[0x1b];
    if (interlace_type != NULL)
      *interlace_type = info_ptr[0x1c];

    /* check for potential overflow of rowbytes */
    if (*color_type == 3)   /* PNG_COLOR_TYPE_PALETTE */
      channels = 1;
    else if (*color_type & 2)   /* PNG_COLOR_MASK_COLOR */
      channels = 3;
    else
      channels = 1;
    if (*color_type & 4)   /* PNG_COLOR_MASK_ALPHA */
      channels++;
    pixel_depth = *bit_depth * channels;
    rowbytes_per_pixel = (uint32)((pixel_depth + 7) >> 3);
    if (*width > swv_rt_udiv(rowbytes_per_pixel,0x7fffffff).low)   /* PNG_MAX_UINT / rowbytes_per_pixel */
      png_warning(png_ptr,STRING_WIDTH_TOO_LARGE_FOR_LIBPNG_TO);
    return 1;
  }
  return 0;
}

/* ==== 0x01036370  (file offset 0x36370)  png_get_PLTE ================================================ */
/* libpng 1.2.0's png_get_PLTE(png_ptr, info_ptr, palette, num_palette) (pngget.c): with png_ptr,
   info_ptr, PNG_INFO_PLTE (8) in valid (+8) and palette non-NULL, returns the palette (+0x10) and its
   size (+0x14, 16 bits) and PNG_INFO_PLTE, else 0. Called by the engine's PNG loader swvLoader_DecodePng.
   Evidence: 0x01036370 - 0x010363a4 (`ldr [r1, #8]` / `and #8`, `ldr [r1, #0x10]`, `ldrh [r1, #0x14]`,
   `mov r0, #8`). */
uint32 png_get_PLTE(uint8 *png_ptr,uint8 *info_ptr,uint8 **palette,int32 *num_palette)

{
  if (png_ptr != NULL && info_ptr != NULL && (*(uint32 *)(info_ptr + 8) & 8) && palette != NULL) {
    *palette = *(uint8 **)(info_ptr + 0x10);
    *num_palette = *(uint16 *)(info_ptr + 0x14);
    return 8;   /* PNG_INFO_PLTE */
  }
  return 0;
}

/* ==== 0x010363A8  (file offset 0x363A8)  png_get_tRNS ================================================ */
/* libpng 1.2.0's png_get_tRNS(png_ptr, info_ptr, trans, num_trans, trans_values) (pngget.c): with
   PNG_INFO_tRNS (0x10) in valid (+8), returns for a palette image the alpha table (+0x28) and for
   others NULL, the colour key trans_values (+0x2c, a png_color_16) and num_trans (+0x16, 16 bits), each
   when asked; PNG_INFO_tRNS when anything useful was returned, else 0. Called by the engine's PNG
   loader swvLoader_DecodePng. Evidence: 0x010363a8 - 0x01036420 (`ldr [r1, #8]` / `tst #0x10`, `ldrb [r1,
   #0x19]` / `cmp #3`, `ldr [r1, #0x28]`, `add #0x2c`, `ldrh [r1, #0x16]`). */
uint32 png_get_tRNS(uint8 *png_ptr,uint8 *info_ptr,uint8 **trans,int32 *num_trans,uint8 **trans_values)

{
  uint32 retval = 0;

  if (png_ptr != NULL && info_ptr != NULL && (*(uint32 *)(info_ptr + 8) & 0x10)) {   /* PNG_INFO_tRNS */
    if (info_ptr[0x19] == 3) {   /* PNG_COLOR_TYPE_PALETTE */
      if (trans != NULL) {
        *trans = *(uint8 **)(info_ptr + 0x28);
        retval |= 0x10;
      }
      if (trans_values != NULL)
        *trans_values = info_ptr + 0x2c;
    }
    else {
      if (trans_values != NULL) {
        *trans_values = info_ptr + 0x2c;
        retval |= 0x10;
      }
      if (trans != NULL)
        *trans = NULL;
    }
    if (num_trans != NULL) {
      *num_trans = *(uint16 *)(info_ptr + 0x16);
      retval |= 0x10;
    }
  }
  return retval;
}

/* ==== 0x0103645C  (file offset 0x3645C)  png_get_valid =============================================== */
/* libpng 1.2.0's png_get_valid(png_ptr, info_ptr, flag) (pngget.c): info_ptr->valid (+8) & flag, or 0 for
   a NULL png_ptr or info_ptr. Called by the engine's PNG loader swvLoader_DecodePng. Evidence: 0x0103645c
   - 0x01036470 (`ldrne r0, [r1, #8]` / `andne r0, r0, r2`). */
uint32 png_get_valid(uint8 *png_ptr,uint8 *info_ptr,uint32 flag)

{
  if (png_ptr != NULL && info_ptr != NULL)
    return *(uint32 *)(info_ptr + 8) & flag;
  else
    return 0;
}
