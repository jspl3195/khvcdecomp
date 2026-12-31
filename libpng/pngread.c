/* libpng 1.2.0 pngread.c: the read interface, png_create_read_struct to png_destroy_read_struct.    From
   swv21brew.mod, reconstructed from its machine code: the banner of each function gives its address
   (see ../README.md). libpng 1.2.0 (C) 1998-2001 Glenn Randers-Pehrson and the libpng authors, the libpng
   licence (see libpng/README.md). */
#include "png.h"


/* 0x0103FED0: png_libpng_ver; was STRING_1_DOT_2_DOT_0_OFFSET_2 + pc */
static const char STRING_1_DOT_2_DOT_0_2[] = "1.2.0";
/* 0x0103FAB8: was STRING_INCOMPATIBLE_LIBPNG_VERSION_IN_APPLICATION_AND_OFFSET + pc */
static const char STRING_INCOMPATIBLE_LIBPNG_VERSION_IN_APPLICATION_AND[] =
  "Incompatible libpng version in application and library";
/* 0x0103FAF0: ZLIB_VERSION; was STRING_1_DOT_1_DOT_4_OFFSET_2 + pc */
static const char STRING_1_DOT_1_DOT_4_2[] = "1.1.4";
/* 0x0103FB0C: was STRING_ZLIB_VERSION_ERROR_OFFSET + pc */
static const char STRING_ZLIB_VERSION_ERROR[] = "zlib version error";
/* 0x0103FAF8: was STRING_ZLIB_MEMORY_ERROR_OFFSET + pc */
static const char STRING_ZLIB_MEMORY_ERROR[] = "zlib memory error";
/* 0x0103FB20: was STRING_UNKNOWN_ZLIB_ERROR_OFFSET + pc */
static const char STRING_UNKNOWN_ZLIB_ERROR[] = "Unknown zlib error";
/* 0x0103FD58: was STRING_TOO_MANY_IDAT_S_FOUND_OFFSET + pc */
static const char STRING_TOO_MANY_IDAT_S_FOUND[] = "Too many IDAT's found";
/* 0x0103FEF1: was STRING_PLTE_OFFSET, STRING_PLTE_OFFSET_2 + pc */
static const char STRING_PLTE[] = "PLTE";
/* 0x0103FEF6: was STRING_TRNS_OFFSET, STRING_TRNS_OFFSET_2 + pc */
static const char STRING_TRNS[] = "tRNS";
/* 0x0103FEE2: was STRING_IHDR_OFFSET, STRING_IHDR_OFFSET_2 + pc */
static const char STRING_IHDR[] = "IHDR";
/* 0x0103FEEC: was STRING_IEND_OFFSET, STRING_IEND_OFFSET_2 + pc */
static const char STRING_IEND[] = "IEND";
/* 0x0103FC38: was STRING_NOT_A_PNG_FILE_OFFSET + pc */
static const char STRING_NOT_A_PNG_FILE[] = "Not a PNG file";
/* 0x0103FC48: was STRING_PNG_FILE_CORRUPTED_BY_ASCII_CONVERSION_OFFSET + pc */
static const char STRING_PNG_FILE_CORRUPTED_BY_ASCII_CONVERSION[] =
  "PNG file corrupted by ASCII conversion";
/* 0x0103FC70: was STRING_MISSING_IHDR_BEFORE_IDAT_OFFSET + pc */
static const char STRING_MISSING_IHDR_BEFORE_IDAT[] = "Missing IHDR before IDAT";
/* 0x0103FC8C: was STRING_MISSING_PLTE_BEFORE_IDAT_OFFSET + pc */
static const char STRING_MISSING_PLTE_BEFORE_IDAT[] = "Missing PLTE before IDAT";
/* 0x0103FCF0: was STRING_INVALID_ATTEMPT_TO_READ_ROW_DATA_OFFSET + pc */
static const char STRING_INVALID_ATTEMPT_TO_READ_ROW_DATA[] = "Invalid attempt to read row data";
/* 0x0103FF88: libpng 1.2.0 png_pass_dsp_mask; was PNG_PASS_DSP_MASK_OFFSET + pc */
static const int32 PNG_PASS_DSP_MASK[7] = { 255, 15, 255, 51, 255, 85, 255 };
/* 0x0103FF6C: libpng 1.2.0 png_pass_mask; was PNG_PASS_MASK_OFFSET + pc */
static const int32 PNG_PASS_MASK[7] = { 128, 8, 136, 34, 170, 85, 255 };
/* 0x0103FD14: was STRING_NOT_ENOUGH_IMAGE_DATA_OFFSET_2 + pc */
static const char STRING_NOT_ENOUGH_IMAGE_DATA[] = "Not enough image data";
/* 0x0103FD2C: was STRING_EXTRA_COMPRESSED_DATA_OFFSET_2 + pc */
static const char STRING_EXTRA_COMPRESSED_DATA[] = "Extra compressed data";
/* 0x0103FD44: was STRING_DECOMPRESSION_ERROR_OFFSET_2 + pc */
static const char STRING_DECOMPRESSION_ERROR[] = "Decompression error";

/* ==== 0x0103586C  (file offset 0x3586C)  png_create_read_struct ====================================== */
/* libpng 1.2.0's png_create_read_struct(user_png_ver, error_ptr, error_fn, warn_fn) (pngread.c, without
   PNG_USER_MEM_SUPPORTED, built with PNG_NO_STDIO): a png_struct from
   png_create_struct(PNG_STRUCT_PNG); its jmpbuf armed with swv_setjmp (a longjmp back frees zbuf and
   the structure and returns NULL); png_set_error_fn; PNG_FLAG_LIBRARY_MISMATCH (0x20000) in flags
   (+0xa0) when user_png_ver differs from png_libpng_ver "1.2.0" (0x0103FED0), png_error("Incompatible
   libpng version in application and library") when the major version differs; an 0x2000-byte zbuf
   (+0xe0, zbuf_size +0xe4, png_malloc), zstream (+0xa8) zalloc / zfree / opaque png_zalloc, png_zfree
   and png_ptr, inflateInit_(.., "1.1.4" (0x0103FAF0), 0x38) with png_error "zlib version error" / "zlib
   memory error" / "Unknown zlib error" (one shared call), next_out / avail_out the zbuf, and
   png_set_read_fn(png_ptr, NULL, NULL). Ghidra had dropped png_malloc's size (r1 still 0x2000). Called
   by the engine's PNG loader swvLoader_DecodePng. Evidence: 0x0103586c - 0x01035a1c (`mov r0, #1` / `bl
   png_create_struct`, `bl swv_setjmp`, `bl png_free` / `bl png_destroy_struct`, `bl png_set_error_fn`,
   the version loop with `orrne r1, r1, #0x20000`, `cmp r0, #0x31` / `#0x30` / `#0x39`, `mov r1,
   #0x2000` / `str r1, [r4, #0xe4]` / `bl png_malloc`, `str [r4, #0xc8]` / `#0xcc` / `#0xd0`, `mov r2,
   #0x38` / `bl inflateInit_`, `cmn r0, #6` / `#4` / `#2`, `bl png_set_read_fn`). */
uint8 *png_create_read_struct(const char *user_png_ver,void *error_ptr,
                              void (*error_fn)(uint8 *png_ptr,const char *message),
                              void (*warn_fn)(uint8 *png_ptr,const char *message))

{
  uint8 *png_ptr;
  const char *png_libpng_ver = STRING_1_DOT_2_DOT_0_2;
  int32 i;
  int32 ret;
  const char *message;

  if ((png_ptr = (uint8 *)png_create_struct(1)) == NULL)   /* PNG_STRUCT_PNG */
    return NULL;

  if (swv_setjmp((uint32 *)png_ptr)) {   /* png_ptr->jmpbuf */
    png_free(png_ptr,*(void **)(png_ptr + 0xe0));   /* zbuf */
    *(uint8 **)(png_ptr + 0xe0) = NULL;
    png_destroy_struct(png_ptr);
    return NULL;
  }

  png_set_error_fn(png_ptr,error_ptr,error_fn,warn_fn);

  i = 0;
  do {
    if (user_png_ver[i] != png_libpng_ver[i])
      *(uint32 *)(png_ptr + 0xa0) |= 0x20000;   /* flags |= PNG_FLAG_LIBRARY_MISMATCH */
  } while (png_libpng_ver[i++]);

  if ((*(uint32 *)(png_ptr + 0xa0) & 0x20000) != 0) {
    /* Libpng 0.90 and later are binary incompatible with libpng 0.89, so we must recompile any
       applications that use any older library version. For versions after libpng 1.0, we will be
       compatible, so we need only check the first digit. */
    if (user_png_ver == NULL || user_png_ver[0] != png_libpng_ver[0] ||
        (user_png_ver[0] == '1' && user_png_ver[2] != png_libpng_ver[2]) ||
        (user_png_ver[0] == '0' && user_png_ver[2] < '9'))
      png_error(png_ptr,
                STRING_INCOMPATIBLE_LIBPNG_VERSION_IN_APPLICATION_AND);
  }

  /* initialize zbuf - compression buffer */
  *(uint32 *)(png_ptr + 0xe4) = 0x2000;   /* zbuf_size = PNG_ZBUF_SIZE */
  *(uint8 **)(png_ptr + 0xe0) = (uint8 *)png_malloc(png_ptr,*(uint32 *)(png_ptr + 0xe4));
  /* zstream (+0xa8): zalloc +0xc8, zfree +0xcc, opaque +0xd0 */
  *(uint32 *)(png_ptr + 0xc8) = (uint32)png_zalloc;   /* png_zalloc */
  *(uint32 *)(png_ptr + 0xcc) = (uint32)png_zfree;   /* png_zfree */
  *(uint8 **)(png_ptr + 0xd0) = png_ptr;

  /* inflateInit(&png_ptr->zstream): ZLIB_VERSION "1.1.4", sizeof(z_stream) */
  ret = inflateInit_((z_stream *)(png_ptr + 0xa8),
                     STRING_1_DOT_1_DOT_4_2,
                     0x38);
  message = NULL;
  if (ret == -6)   /* Z_VERSION_ERROR */
    message = STRING_ZLIB_VERSION_ERROR;
  else if (ret == -4 || ret == -2)   /* Z_MEM_ERROR, Z_STREAM_ERROR */
    message = STRING_ZLIB_MEMORY_ERROR;
  else if (ret != 0)   /* Z_OK */
    message = STRING_UNKNOWN_ZLIB_ERROR;
  /* the binary shares one png_error call */
  if (message != NULL)
    png_error(png_ptr,message);

  /* zstream.next_out +0xb4, avail_out +0xb8 */
  *(uint8 **)(png_ptr + 0xb4) = *(uint8 **)(png_ptr + 0xe0);
  *(uint32 *)(png_ptr + 0xb8) = *(uint32 *)(png_ptr + 0xe4);

  png_set_read_fn(png_ptr,NULL,NULL);
  return png_ptr;
}

/* ==== 0x01035A84  (file offset 0x35A84)  png_destroy_read_struct ===================================== */
/* libpng 1.2.0's png_destroy_read_struct(png_ptr_ptr, info_ptr_ptr, end_info_ptr_ptr) (pngread.c, without
   PNG_USER_MEM_SUPPORTED or text support): png_read_destroy on the three structures (each NULL when its
   pointer is), then png_destroy_struct on the info, end info and png structures that exist, clearing the
   caller's pointers. Called by the engine's PNG loader swvLoader_DecodePng. Evidence: 0x01035a84 -
   0x01035b04 (`movs r7, r0` / `ldrne r4, [r7]`, `ldrne r5, [r8]`, `ldrne r6, [sb]`, `bl png_read_destroy`,
   the three `bl png_destroy_struct` / `str sl, [..]`). */
void png_destroy_read_struct(uint8 **png_ptr_ptr,uint8 **info_ptr_ptr,uint8 **end_info_ptr_ptr)

{
  uint8 *png_ptr = NULL;
  uint8 *info_ptr = NULL;
  uint8 *end_info_ptr = NULL;

  if (png_ptr_ptr != NULL)
    png_ptr = *png_ptr_ptr;
  if (info_ptr_ptr != NULL)
    info_ptr = *info_ptr_ptr;
  if (end_info_ptr_ptr != NULL)
    end_info_ptr = *end_info_ptr_ptr;

  png_read_destroy(png_ptr,info_ptr,end_info_ptr);

  if (info_ptr != NULL) {
    png_destroy_struct(info_ptr);
    *info_ptr_ptr = NULL;
  }
  if (end_info_ptr != NULL) {
    png_destroy_struct(end_info_ptr);
    *end_info_ptr_ptr = NULL;
  }
  if (png_ptr != NULL) {
    png_destroy_struct(png_ptr);
    *png_ptr_ptr = NULL;
  }
}

/* ==== 0x01036B48  (file offset 0x36B48)  png_read_destroy ============================================ */
/* libpng 1.2.0's png_read_destroy(png_ptr, info_ptr, end_info_ptr) (pngread.c, PNG_FREE_ME_SUPPORTED,
   without dither, gamma, background, hIST or progressive reading): png_info_destroy on the info
   structures given; frees zbuf (+0xe0), big_row_buf (+0x180) and prev_row (+0x11c), the palette
   (+0x148, png_zfree) and trans (+0x164) when free_me (+0x17c) has PNG_FREE_PLTE (0x1000) /
   PNG_FREE_TRNS (0x2000), clearing those bits; inflateEnd on the zstream (+0xa8); then clears the
   0x184-byte png_struct, keeping the jmpbuf (0x80 bytes, through a stack copy), error_fn, warning_fn
   and error_ptr (+0x80 - +0x88). Called by png_destroy_read_struct. Evidence: 0x01036b48 - 0x01036c20
   (`sub sp, sp, #0x84`, the two `blne png_info_destroy`, three `bl png_free`, `tst r0, #0x1000` / `blne
   png_zfree`, `bic #0x1000`, `tst #0x2000` / `blne png_free`, `add r0, r4, #0xa8` / `bl inflateEnd`,
   `mov r2, #0x80` / `bl thunk_swv_memcpy`, `ldm r7, {r5, r6, r7}`, `mov r2, #0x184` / `bl
   thunk_swv_memset`, `stm r3, {r5, r6, r7}`). */
void png_read_destroy(uint8 *png_ptr,uint8 *info_ptr,uint8 *end_info_ptr)

{
  uint8 tmp_jmp[0x80];   /* jmp_buf */
  void (*error_fn)(uint8 *png_ptr,const char *message);
  void (*warning_fn)(uint8 *png_ptr,const char *message);
  void *error_ptr;

  if (info_ptr != NULL)
    png_info_destroy(png_ptr,info_ptr);
  if (end_info_ptr != NULL)
    png_info_destroy(png_ptr,end_info_ptr);

  png_free(png_ptr,*(void **)(png_ptr + 0xe0));   /* zbuf */
  png_free(png_ptr,*(void **)(png_ptr + 0x180));   /* big_row_buf */
  png_free(png_ptr,*(void **)(png_ptr + 0x11c));   /* prev_row */

  /* free_me +0x17c */
  if ((*(uint32 *)(png_ptr + 0x17c) & 0x1000) != 0)   /* PNG_FREE_PLTE */
    png_zfree(png_ptr,*(void **)(png_ptr + 0x148));   /* palette */
  *(uint32 *)(png_ptr + 0x17c) &= ~0x1000;
  if ((*(uint32 *)(png_ptr + 0x17c) & 0x2000) != 0)   /* PNG_FREE_TRNS */
    png_free(png_ptr,*(void **)(png_ptr + 0x164));   /* trans */
  *(uint32 *)(png_ptr + 0x17c) &= ~0x2000;

  inflateEnd((z_stream *)(png_ptr + 0xa8));

  /* Save the important info out of the png_struct, in case it is being used again. */
  thunk_swv_memcpy(tmp_jmp,png_ptr,0x80);   /* png_ptr->jmpbuf */
  error_fn = *(void (**)(uint8 *,const char *))(png_ptr + 0x80);
  warning_fn = *(void (**)(uint8 *,const char *))(png_ptr + 0x84);
  error_ptr = *(void **)(png_ptr + 0x88);

  thunk_swv_memset(png_ptr,0,0x184);   /* sizeof(png_struct) */

  *(void (**)(uint8 *,const char *))(png_ptr + 0x80) = error_fn;
  *(void (**)(uint8 *,const char *))(png_ptr + 0x84) = warning_fn;
  *(void **)(png_ptr + 0x88) = error_ptr;
  thunk_swv_memcpy(png_ptr,tmp_jmp,0x80);
}

/* ==== 0x01036C24  (file offset 0x36C24)  png_read_end ================================================ */
/* libpng 1.2.0's png_read_end(png_ptr, info_ptr) (pngread.c, with only the tRNS ancillary chunk built in):
   finishes the last IDAT's CRC (png_crc_finish(0)), then reads chunks (a 4-byte length through
   png_read_data, png_reset_crc, the name into chunk_name +0x150 with png_crc_read) and passes them to
   png_handle_IHDR / IEND / PLTE / tRNS / unknown, an IDAT being png_error("Too many IDAT's found") unless
   empty and before PNG_AFTER_IDAT (8) and else skipped with png_crc_finish, until mode (+0x9c) has
   PNG_HAVE_IEND (0x10). Ghidra's two extra arguments were the chunk_length buffer on the stack. Called by
   the engine's PNG loader swvLoader_DecodePng. Evidence: 0x01036c24 - 0x01036d9c (`mov r1, #0` / `bl
   png_crc_finish`, `mov r2, #4` / `bl png_read_data`, `bl png_get_uint_32`, `bl png_reset_crc`, `bl
   png_crc_read`, the `bl swv_memcmp` chain, `bl png_error`, `tst r0, #0x10`). */
void png_read_end(uint8 *png_ptr,uint8 *info_ptr)

{
  uint8 chunk_length[4];
  uint32 length;
  uint8 *chunk_name = png_ptr + 0x150;

  png_crc_finish(png_ptr,0);   /* Finish off CRC from last IDAT chunk */

  do {
    png_read_data(png_ptr,chunk_length,4);
    length = png_get_uint_32(chunk_length);
    png_reset_crc(png_ptr);
    png_crc_read(png_ptr,chunk_name,4);

    if (swv_memcmp(chunk_name,(const uint8 *)STRING_IHDR,4) == 0)
      png_handle_IHDR(png_ptr,info_ptr,length);
    else if (swv_memcmp(chunk_name,(const uint8 *)STRING_IEND,4) == 0)
      png_handle_IEND(png_ptr,info_ptr,length);
    else if (swv_memcmp(chunk_name,(const uint8 *)STRING_IDAT,4) == 0) {
      /* Zero length IDATs are legal after the last IDAT has been read, but not after other chunks have
         been read. */
      if (length > 0 || (*(uint32 *)(png_ptr + 0x9c) & 8) != 0)   /* mode & PNG_AFTER_IDAT */
        png_error(png_ptr,STRING_TOO_MANY_IDAT_S_FOUND);
      png_crc_finish(png_ptr,length);
    }
    else if (swv_memcmp(chunk_name,(const uint8 *)STRING_PLTE,4) == 0)
      png_handle_PLTE(png_ptr,info_ptr,length);
    else if (swv_memcmp(chunk_name,(const uint8 *)STRING_TRNS,4) == 0)
      png_handle_tRNS(png_ptr,info_ptr,length);
    else
      png_handle_unknown(png_ptr,info_ptr,length);
  } while ((*(uint32 *)(png_ptr + 0x9c) & 0x10) == 0);   /* PNG_HAVE_IEND */
}

/* ==== 0x01037248  (file offset 0x37248)  png_read_image ============================================== */
/* libpng 1.2.0's png_read_image(png_ptr, image) (pngread.c): sets num_rows (+0x104) to height (+0x100)
   and reads every row of the image, once per interlace pass (png_set_interlace_handling), with
   png_read_row(png_ptr, image[i], NULL). Called by the engine's PNG loader swvLoader_DecodePng. Evidence:
   0x01037248 - 0x010372a4 (`bl png_set_interlace_handling`, `ldr r8, [r6, #0x100]` / `str r8, [r6,
   #0x104]`, `mov r2, #0` / `ldr r1, [r4]` / `bl png_read_row`, the two loops). */
void png_read_image(uint8 *png_ptr,uint8 **image)

{
  uint32 i;
  uint32 image_height;
  int32 pass;
  int32 j;
  uint8 **rp;

  pass = png_set_interlace_handling(png_ptr);
  image_height = *(uint32 *)(png_ptr + 0x100);   /* height */
  *(uint32 *)(png_ptr + 0x104) = image_height;   /* num_rows: make sure this is set correctly */

  for (j = 0; j < pass; j++) {
    rp = image;
    for (i = 0; i < image_height; i++) {
      png_read_row(png_ptr,*rp,NULL);
      rp++;
    }
  }
}

/* ==== 0x010372A8  (file offset 0x372A8)  png_read_info =============================================== */
/* libpng 1.2.0's png_read_info(png_ptr, info_ptr) (pngread.c, with only the tRNS ancillary chunk built
   in): checks the signature bytes not yet seen (sig_bytes +0x160) into info_ptr->signature (+0x20) with
   png_read_data and png_sig_cmp, png_error "Not a PNG file" or "PNG file corrupted by ASCII conversion"
   (one shared call), and sets PNG_HAVE_PNG_SIGNATURE (0x1000) when fewer than 3 were checked before;
   then reads chunks as png_read_end does (IHDR, IEND, PLTE, tRNS, unknown) up to the first IDAT, where
   png_error("Missing IHDR before IDAT" / "Missing PLTE before IDAT", one shared call) for a bad order,
   and keeps its length as idat_size (+0x140) with PNG_HAVE_IDAT (4). Ghidra's two extra arguments were
   the chunk_length buffer on the stack. Called by the engine's PNG loader swvLoader_DecodePng. Evidence:
   0x010372a8 - 0x01037480 (`ldrb [r0, #0x160]` / `cmp #8`, `add r1, .., #0x20` / `bl png_read_data`,
   `strb #8`, the two `bl png_sig_cmp`, `orrlo #0x1000`, the chunk loop, `ldrb [.., #0x15a]` / `cmp #3`,
   `str [.., #0x140]`, `orr #4`). */
void png_read_info(uint8 *png_ptr,uint8 *info_ptr)

{
  uint32 num_checked;
  uint32 num_to_check;
  uint8 chunk_length[4];
  uint32 length;
  uint8 *chunk_name = png_ptr + 0x150;
  const char *message;

  /* If we haven't checked all of the PNG signature bytes, do so now. */
  if (png_ptr[0x160] < 8) {   /* sig_bytes */
    num_checked = png_ptr[0x160];
    num_to_check = 8 - num_checked;
    png_read_data(png_ptr,info_ptr + 0x20 + num_checked,num_to_check);   /* info_ptr->signature */
    png_ptr[0x160] = 8;

    if (png_sig_cmp(info_ptr + 0x20,num_checked,num_to_check)) {
      if (num_checked < 4 && png_sig_cmp(info_ptr + 0x20,num_checked,num_to_check - 4))
        message = STRING_NOT_A_PNG_FILE;
      else
        message = STRING_PNG_FILE_CORRUPTED_BY_ASCII_CONVERSION;
      png_error(png_ptr,message);
    }
    if (num_checked < 3)
      *(uint32 *)(png_ptr + 0x9c) |= 0x1000;   /* PNG_HAVE_PNG_SIGNATURE */
  }

  for (;;) {
    png_read_data(png_ptr,chunk_length,4);
    length = png_get_uint_32(chunk_length);
    png_reset_crc(png_ptr);
    png_crc_read(png_ptr,chunk_name,4);

    if (swv_memcmp(chunk_name,(const uint8 *)STRING_IHDR,4) == 0)
      png_handle_IHDR(png_ptr,info_ptr,length);
    else if (swv_memcmp(chunk_name,(const uint8 *)STRING_IEND,4) == 0)
      png_handle_IEND(png_ptr,info_ptr,length);
    else if (swv_memcmp(chunk_name,(const uint8 *)STRING_PLTE,4) == 0)
      png_handle_PLTE(png_ptr,info_ptr,length);
    else if (swv_memcmp(chunk_name,(const uint8 *)STRING_IDAT,4) == 0)
      break;
    else if (swv_memcmp(chunk_name,(const uint8 *)STRING_TRNS,4) == 0)
      png_handle_tRNS(png_ptr,info_ptr,length);
    else
      png_handle_unknown(png_ptr,info_ptr,length);
  }

  /* IDAT; mode +0x9c */
  message = NULL;
  if ((*(uint32 *)(png_ptr + 0x9c) & 1) == 0)   /* PNG_HAVE_IHDR */
    message = STRING_MISSING_IHDR_BEFORE_IDAT;
  else if (png_ptr[0x15a] == 3 && (*(uint32 *)(png_ptr + 0x9c) & 2) == 0)   /* palette, no PLTE */
    message = STRING_MISSING_PLTE_BEFORE_IDAT;
  if (message != NULL)
    png_error(png_ptr,message);
  *(uint32 *)(png_ptr + 0x140) = length;   /* idat_size */
  *(uint32 *)(png_ptr + 0x9c) |= 4;   /* PNG_HAVE_IDAT */
}

/* ==== 0x010374DC  (file offset 0x374DC)  png_read_row ================================================ */
/* libpng 1.2.0's png_read_row(png_ptr, row, dsp_row) (pngread.c, with interlace handling): starts the
   rows (png_read_start_row) unless PNG_FLAG_ROW_INIT (0x40); for an interlaced image read with
   PNG_INTERLACE, a row the current pass (+0x158) does not hold only gets the pass's pixels merged into
   dsp_row (png_combine_row with png_pass_dsp_mask, 0x0103FF88) and is counted (png_read_finish_row);
   else png_error("Invalid attempt to read row data") before PNG_HAVE_IDAT, inflates irowbytes (+0x110)
   into row_buf (+0x120), feeding it IDAT chunks (png_crc_finish, png_read_data, png_reset_crc,
   png_crc_read; "Not enough image data" for another chunk), with png_error "Extra compressed data" at a
   premature end and "Decompression error" (or the zstream's msg) on failure; sets row_info (+0x134)
   from the image, undoes the filter (png_read_filter_row, when row_buf[0] is not 0), keeps it as
   prev_row (png_memcpy_check), runs png_do_read_transformations, expands interlaced rows
   (png_do_read_interlace for passes 0 - 5) and merges them into dsp_row and row (png_pass_mask,
   0x0103FF6C), or copies the row whole (mask 0xff); then png_read_finish_row and the read_row_fn
   (+0x174) with row_number and pass, a tail call (Ghidra had dropped pass, and the arguments of one
   png_combine_row). The binary shares one png_combine_row call between the skipped rows' cases and one
   between the interlaced row and the plain dsp_row. Called by png_read_image. Evidence: 0x010374dc -
   0x010378e0 (`tst r0, #0x40` / `bleq png_read_start_row`, `addls pc, pc, r1, lsl #2` on the pass, the
   `ldrne r2, [r8, #..]` masks, `bl png_combine_row` at 0x01037610, 0x01037868, 0x0103789c and
   0x010378b4, `bl png_read_finish_row` at 0x01037624 and 0x010378bc, `bl inflate`, `bl
   png_read_filter_row`, `bl png_memcpy_check`, `blne png_do_read_transformations`, `bllo
   png_do_read_interlace`, `ldr r3, [r4, #0x174]` / `bxne ip`). */
void png_read_row(uint8 *png_ptr,uint8 *row,uint8 *dsp_row)

{
  const int32 *png_pass_dsp_mask = PNG_PASS_DSP_MASK;
  const int32 *png_pass_mask = PNG_PASS_MASK;
  uint8 chunk_length[4];
  int32 ret;
  int32 skip;
  int32 combine;
  uint8 *last_row;
  int32 last_mask;
  void (*read_row_fn)(uint8 *png_ptr,uint32 row_number,int32 pass);

  if ((*(uint32 *)(png_ptr + 0xa0) & 0x40) == 0)   /* PNG_FLAG_ROW_INIT */
    png_read_start_row(png_ptr);

  /* if interlaced and we do not need a new row, combine row and return; row_number +0x118, width +0xfc */
  if (png_ptr[0x157] != 0 && (*(uint32 *)(png_ptr + 0xa4) & 2) != 0) {   /* PNG_INTERLACE */
    skip = 0;
    combine = dsp_row != NULL;
    switch (png_ptr[0x158]) {   /* pass */
    case 0:
      skip = (*(uint32 *)(png_ptr + 0x118) & 7) != 0;
      break;
    case 1:
      skip = (*(uint32 *)(png_ptr + 0x118) & 7) != 0 || *(uint32 *)(png_ptr + 0xfc) < 5;
      break;
    case 2:
      skip = (*(uint32 *)(png_ptr + 0x118) & 7) != 4;
      combine = dsp_row != NULL && (*(uint32 *)(png_ptr + 0x118) & 4) != 0;
      break;
    case 3:
      skip = (*(uint32 *)(png_ptr + 0x118) & 3) != 0 || *(uint32 *)(png_ptr + 0xfc) < 3;
      break;
    case 4:
      skip = (*(uint32 *)(png_ptr + 0x118) & 3) != 2;
      combine = dsp_row != NULL && (*(uint32 *)(png_ptr + 0x118) & 2) != 0;
      break;
    case 5:
      skip = (*(uint32 *)(png_ptr + 0x118) & 1) != 0 || *(uint32 *)(png_ptr + 0xfc) < 2;
      break;
    case 6:
      skip = (*(uint32 *)(png_ptr + 0x118) & 1) == 0;
      combine = 0;
      break;
    }
    if (skip) {
      if (combine)
        png_combine_row(png_ptr,dsp_row,png_pass_dsp_mask[png_ptr[0x158]]);
      png_read_finish_row(png_ptr);
      return;
    }
  }

  if ((*(uint32 *)(png_ptr + 0x9c) & 4) == 0)   /* mode & PNG_HAVE_IDAT */
    png_error(png_ptr,STRING_INVALID_ATTEMPT_TO_READ_ROW_DATA);

  /* zstream.next_out +0xb4 = row_buf, avail_out +0xb8 = irowbytes */
  *(uint8 **)(png_ptr + 0xb4) = *(uint8 **)(png_ptr + 0x120);
  *(uint32 *)(png_ptr + 0xb8) = *(uint32 *)(png_ptr + 0x110);
  do {
    if (*(uint32 *)(png_ptr + 0xac) == 0) {
      while (*(uint32 *)(png_ptr + 0x140) == 0) {   /* idat_size */
        png_crc_finish(png_ptr,0);
        png_read_data(png_ptr,chunk_length,4);
        *(uint32 *)(png_ptr + 0x140) = png_get_uint_32(chunk_length);
        png_reset_crc(png_ptr);
        png_crc_read(png_ptr,png_ptr + 0x150,4);   /* chunk_name */
        if (swv_memcmp(png_ptr + 0x150,(const uint8 *)STRING_IDAT,4))
          png_error(png_ptr,STRING_NOT_ENOUGH_IMAGE_DATA);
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
      if (*(uint32 *)(png_ptr + 0xb8) != 0 || *(uint32 *)(png_ptr + 0xac) != 0 ||
          *(uint32 *)(png_ptr + 0x140) != 0)
        png_error(png_ptr,STRING_EXTRA_COMPRESSED_DATA);
      *(uint32 *)(png_ptr + 0x9c) |= 8;   /* mode |= PNG_AFTER_IDAT */
      *(uint32 *)(png_ptr + 0xa0) |= 0x20;   /* flags |= PNG_FLAG_ZLIB_FINISHED */
      break;
    }
    if (ret != 0)   /* Z_OK */
      png_error(png_ptr,*(const char **)(png_ptr + 0xc0) != NULL ? *(const char **)(png_ptr + 0xc0) :
                        STRING_DECOMPRESSION_ERROR);
  } while (*(uint32 *)(png_ptr + 0xb8) != 0);

  /* row_info +0x134: color_type, width = iwidth, channels, bit_depth, pixel_depth, rowbytes */
  png_ptr[0x13c] = png_ptr[0x15a];
  *(uint32 *)(png_ptr + 0x134) = *(uint32 *)(png_ptr + 0x114);
  png_ptr[0x13e] = png_ptr[0x15e];
  png_ptr[0x13d] = png_ptr[0x15b];
  png_ptr[0x13f] = png_ptr[0x15d];
  *(uint32 *)(png_ptr + 0x138) = (*(uint32 *)(png_ptr + 0x134) * png_ptr[0x13f] + 7) >> 3;

  if ((*(uint8 **)(png_ptr + 0x120))[0] != 0)   /* row_buf[0], the filter */
    png_read_filter_row(png_ptr,png_ptr + 0x134,*(uint8 **)(png_ptr + 0x120) + 1,
                        *(uint8 **)(png_ptr + 0x11c) + 1,(int32)(*(uint8 **)(png_ptr + 0x120))[0]);

  /* prev_row = row_buf, rowbytes + 1 */
  png_memcpy_check(png_ptr,*(void **)(png_ptr + 0x11c),*(void **)(png_ptr + 0x120),
                   *(uint32 *)(png_ptr + 0x10c) + 1);

  if (*(uint32 *)(png_ptr + 0xa4) != 0)   /* transformations */
    png_do_read_transformations(png_ptr);

  /* blow up interlaced rows to full size */
  if (png_ptr[0x157] != 0 && (*(uint32 *)(png_ptr + 0xa4) & 2) != 0) {
    if (png_ptr[0x158] < 6)
      png_do_read_interlace(png_ptr);
    if (dsp_row != NULL)
      png_combine_row(png_ptr,dsp_row,png_pass_dsp_mask[png_ptr[0x158]]);
    last_row = row;
    last_mask = row != NULL ? png_pass_mask[png_ptr[0x158]] : 0;
  }
  else {
    if (row != NULL)
      png_combine_row(png_ptr,row,0xff);
    last_row = dsp_row;
    last_mask = 0xff;
  }
  /* the binary shares this call: row with png_pass_mask, or dsp_row with 0xff */
  if (last_row != NULL)
    png_combine_row(png_ptr,last_row,last_mask);

  png_read_finish_row(png_ptr);

  read_row_fn = *(void (**)(uint8 *,uint32,int32))(png_ptr + 0x174);
  if (read_row_fn != NULL)
    /* a tail call (bx) */
    (*read_row_fn)(png_ptr,*(uint32 *)(png_ptr + 0x118),png_ptr[0x158]);
}
