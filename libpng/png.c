/* libpng 1.2.0 png.c: the signature, the CRC, the info structure, the version string and the interlace
   tables.    From swv21brew.mod, reconstructed from its machine code: the banner of each function gives
   its address    (see ../README.md). libpng 1.2.0 (C) 1998-2001 Glenn Randers-Pehrson and the libpng
   authors, the libpng licence (see libpng/README.md). */
#include "png.h"


/* 0x0103FD70: libpng 1.2.0 png_signature (89 50 4E 47 0D 0A 1A 0A), read as two words by png_sig_cmp; was
   PNG_SIGNATURE_OFFSET + pc */
static const union { uint8 bytes[8]; uint32 words[2]; } png_signature =
    { { 137, 80, 78, 71, 13, 10, 26, 10 } };

/* ==== 0x010353B4  (file offset 0x353B4)  png_calculate_crc =========================================== */
/* A routine Ghidra has no function for (ghidra_scripts/CreateHandWrittenFunctions.java creates it; it
   follows swvRenderer_DepthBuffer), reached only by png_crc_read's tail jump; written from its
   disassembly. libpng 1.2.0's png_calculate_crc(png_ptr, ptr, length) (png.c): the CRC is skipped for
   an ancillary chunk (bit 0x20 of chunk_name[0], +0x150) when the flags (+0xa0) have both
   PNG_FLAG_CRC_ANCILLARY_USE 0x100 and PNG_FLAG_CRC_ANCILLARY_NOWARN 0x200, and for a critical one when
   they have PNG_FLAG_CRC_CRITICAL_IGNORE 0x800; else the png_struct's crc (+0x144) = crc32(crc, ptr,
   length). Evidence: 0x010353b4 - 0x01035400 (`ldrb r3, [r4, #0x150]` / `tst r3, #0x20`, `ldr r3, [r4,
   #0xa0]`, `mov ip, #0x300` / `bics r3, ip, r3`, `tst r3, #0x800`, `ldr r0, [r4, #0x144]` / `bl
   0x0102e860` / `str r0, [r4, #0x144]`). */
void png_calculate_crc(uint8 *png_ptr,const uint8 *ptr,uint32 length)

{
  int32 need_crc = 1;
  uint32 flags = *(const uint32 *)(png_ptr + 0xa0);

  if ((png_ptr[0x150] & 0x20) != 0) {   /* ancillary */
    if ((flags & 0x300) == 0x300)
      need_crc = 0;
  }
  else if ((flags & 0x800) != 0)        /* critical */
    need_crc = 0;
  if (need_crc != 0)
    *(uint32 *)(png_ptr + 0x144) = crc32(*(const uint32 *)(png_ptr + 0x144),ptr,length);
}

/* ==== 0x0103583C  (file offset 0x3583C)  png_create_info_struct ====================================== */
/* libpng 1.2.0's png_create_info_struct(png_ptr) (png.c, without PNG_USER_MEM_SUPPORTED): NULL for a NULL
   png_ptr; else a png_info from png_create_struct(PNG_STRUCT_INFO), cleared by png_info_init_3(&info_ptr,
   sizeof(png_info) 0x40) when there is one. Called by the engine's PNG loader swvLoader_DecodePng.
   Evidence: 0x0103583c - 0x01035868 (`cmp r0, #0` / `bxeq lr`, `mov r0, #2` / `bl png_create_struct`, `str
   r0, [sp]` / `movne r0, sp` / `movne r1, #0x40` / `blne png_info_init_3`). */
uint8 *png_create_info_struct(uint8 *png_ptr)

{
  uint8 *info_ptr;

  if (png_ptr == NULL)
    return NULL;
  if ((info_ptr = (uint8 *)png_create_struct(2)) != NULL)   /* PNG_STRUCT_INFO */
    png_info_init_3(&info_ptr,0x40);   /* sizeof(png_info) */
  return info_ptr;
}

/* ==== 0x0103619C  (file offset 0x3619C)  png_free_data =============================================== */
/* libpng 1.2.0's png_free_data(png_ptr, info_ptr, mask, num) (png.c, PNG_FREE_ME_SUPPORTED, with only
   tRNS, PLTE and the image rows built in): frees what mask and info_ptr->free_me (+0x38) both select:
   PNG_FREE_TRNS (0x2000) the transparency (+0x28, clearing PNG_INFO_tRNS 0x10 in valid, +8),
   PNG_FREE_PLTE (0x1000) the palette (+0x10, num_palette +0x14 to 0, PNG_INFO_PLTE 8; source's
   png_zfree, inlined here as its png_free), PNG_FREE_ROWS (0x40) the row pointers (+0x3c, one per row
   of height +4, then the array; PNG_INFO_IDAT 0x8000); then clears mask in free_me, without
   PNG_FREE_MUL (0x4220) unless num is -1. Called by png_info_destroy, png_set_PLTE and png_set_tRNS.
   Evidence: 0x0103619c - 0x0103629c (`ldr [r5, #0x38]` / `and` / `tst #0x2000`, `#0x1000`, `#0x40`, the
   four `bl png_free`, `cmn r3, #1` / `bic #0x4200` / `bic #0x20`). */
void png_free_data(uint8 *png_ptr,uint8 *info_ptr,uint32 mask,int32 num)

{
  int32 row;

  if (png_ptr == NULL || info_ptr == NULL)
    return;

  /* free_me +0x38, valid +8 */
  if ((mask & 0x2000) & *(uint32 *)(info_ptr + 0x38)) {   /* PNG_FREE_TRNS */
    png_free(png_ptr,*(uint8 **)(info_ptr + 0x28));
    *(uint32 *)(info_ptr + 8) &= ~0x10;   /* PNG_INFO_tRNS */
    *(uint8 **)(info_ptr + 0x28) = NULL;
  }

  /* free any PLTE entry that was internally allocated */
  if ((mask & 0x1000) & *(uint32 *)(info_ptr + 0x38)) {   /* PNG_FREE_PLTE */
    png_free(png_ptr,*(uint8 **)(info_ptr + 0x10));   /* the source's png_zfree */
    *(uint8 **)(info_ptr + 0x10) = NULL;
    *(uint32 *)(info_ptr + 8) &= ~8;   /* PNG_INFO_PLTE */
    *(uint16 *)(info_ptr + 0x14) = 0;
  }

  /* free any image bits attached to the info structure */
  if ((mask & 0x40) & *(uint32 *)(info_ptr + 0x38)) {   /* PNG_FREE_ROWS */
    if (*(uint8 ***)(info_ptr + 0x3c) != NULL) {
      for (row = 0; row < (int32)*(uint32 *)(info_ptr + 4); row++) {
        png_free(png_ptr,(*(uint8 ***)(info_ptr + 0x3c))[row]);
        (*(uint8 ***)(info_ptr + 0x3c))[row] = NULL;
      }
      png_free(png_ptr,*(uint8 ***)(info_ptr + 0x3c));
      *(uint8 ***)(info_ptr + 0x3c) = NULL;
    }
    *(uint32 *)(info_ptr + 8) &= ~0x8000;   /* PNG_INFO_IDAT */
  }

  if (num == -1)
    *(uint32 *)(info_ptr + 0x38) &= ~mask;
  else
    *(uint32 *)(info_ptr + 0x38) &= ~(mask & ~0x4220);   /* PNG_FREE_MUL */
}

/* ==== 0x01036A70  (file offset 0x36A70)  png_info_destroy ============================================ */
/* libpng 1.2.0's png_info_destroy(png_ptr, info_ptr) (png.c, without unknown-chunk support):
   png_free_data(png_ptr, info_ptr, PNG_FREE_ALL 0x7fff, -1) and png_info_init_3(&info_ptr, 0x40) to
   clear it (Ghidra had dropped the -1). Called by png_read_destroy. Evidence: 0x01036a70 - 0x01036a94
   (`mvn r3, #0` / `lsr r2, r3, #0x11` / `bl png_free_data`, `mov r1, #0x40` / `add r0, sp, #8` / `bl
   png_info_init_3`). */
void png_info_destroy(uint8 *png_ptr,uint8 *info_ptr)

{
  png_free_data(png_ptr,info_ptr,0x7fff,-1);   /* PNG_FREE_ALL */
  png_info_init_3(&info_ptr,0x40);   /* sizeof(png_info) */
}

/* ==== 0x01036A98  (file offset 0x36A98)  png_info_init_3 ============================================= */
/* libpng 1.2.0's png_info_init_3(ptr_ptr, png_info_struct_size) (png.c): when the caller's png_info is
   smaller than this build's (0x40), destroys it and makes a new one
   (png_create_struct(PNG_STRUCT_INFO)) into *ptr_ptr; then clears the 0x40 bytes, the memset being the
   binary's tail jump (r0 is left the info pointer; void, as libpng's). Called by png_create_info_struct
   and png_info_destroy. Evidence: 0x01036a98 - 0x01036ac8 (`ldr r4, [r0]`, `cmp r1, #0x40` / `bcs`, `bl
   png_destroy_struct`, `mov r0, #2` / `bl png_create_struct`, `mov r2, #0x40` / `mov r1, #0` / `b
   thunk_swv_memset`). */
void png_info_init_3(uint8 **ptr_ptr,uint32 png_info_struct_size)

{
  uint8 *info_ptr = *ptr_ptr;

  if (0x40 > png_info_struct_size) {   /* sizeof(png_info) */
    png_destroy_struct(info_ptr);
    info_ptr = (uint8 *)png_create_struct(2);   /* PNG_STRUCT_INFO */
    *ptr_ptr = info_ptr;
  }

  /* set everything to 0; a tail jump (b) to the memset */
  thunk_swv_memset(info_ptr,0,0x40);
}

/* ==== 0x01037A70  (file offset 0x37A70)  png_reset_crc =============================================== */
/* libpng 1.2.0's png_reset_crc(png_ptr) (png.c): the png_struct's crc (+0x144) = crc32(0, NULL, 0), the
   initial value (0). Evidence: 0x01037a70 - 0x01037a8c (`mov r0, #0` / `mov r2, #0` / `mov r1, #0` /
   `bl 0x0102e860` / `str r0, [r4, #0x144]`). */
void png_reset_crc(uint8 *png_ptr)

{
  *(uint32 *)(png_ptr + 0x144) = crc32(0,NULL,0);
}

/* ==== 0x01037E48  (file offset 0x37E48)  png_sig_cmp ================================================= */
/* libpng 1.2.0's png_sig_cmp (the routine is certain; the engine's PNG decoder is libpng 1.2.0, from
   its version string). Compares numToCheck bytes of sig, from start, with the PNG signature (89 50 4E 47
   0D 0A 1A 0A, copied from its literal pool at 0x0103FD70): numToCheck is capped at 8 and clipped to
   8 - start; 0 when it is 0 or start > 7, else swv_memcmp's result. */
int32 png_sig_cmp(const uint8 *sig,uint32 start,uint32 numToCheck)

{
  const uint32 *pool;
  uint32 signature[2];

  pool = png_signature.words;
  signature[0] = pool[0];
  signature[1] = pool[1];
  if (numToCheck > 8)
    numToCheck = 8;
  else if (numToCheck < 1)
    return 0;
  if (start > 7)
    return 0;
  if (start + numToCheck > 8)
    numToCheck = 8 - start;
  return swv_memcmp(sig + start,(const uint8 *)signature + start,numToCheck);
}

/* ==== 0x01037EEC  (file offset 0x37EEC)  png_zalloc ================================================== */
/* libpng 1.2.0's png_zalloc(png_ptr, items, size) (png.c, without PNG_NO_ZALLOC_ZERO): zlib's zalloc
   for libpng's stream (stored at zstream.zalloc, +0xc8) and png_set_PLTE's palette: png_malloc(items *
   size), cleared, in two memsets of 0x8000 and the rest when it is larger (the binary shares the second
   memset call with the small case; Ghidra had dropped its size). Evidence: 0x01037eec - 0x01037f38
   (`mul r5, r2, r1` / `bl png_malloc`, `cmp r5, #0x8000` / `bls`, the two `bl thunk_swv_memset`). */
void *png_zalloc(void *png_ptr,uint32 items,uint32 size)

{
  uint32 num_bytes = items * size;
  uint8 *ptr = (uint8 *)png_malloc((uint8 *)png_ptr,num_bytes);
  uint8 *p = ptr;
  uint32 n = num_bytes;

  if (num_bytes > 0x8000) {
    thunk_swv_memset(ptr,0,0x8000);
    p = ptr + 0x8000;
    n = num_bytes - 0x8000;
  }
  thunk_swv_memset(p,0,n);
  return ptr;
}

/* ==== 0x01037F3C  (file offset 0x37F3C)  png_zfree =================================================== */
/* libpng 1.2.0's png_zfree(png_ptr, ptr) (png.c): zlib's zfree for libpng's stream (stored at
   zstream.zfree, +0xcc, by png_create_read_struct): png_free(png_ptr, ptr), the binary's tail jump
   (Ghidra had named it png_zfree and pasted png_free's code). Also called by png_read_destroy
   for the palette. Evidence: 0x01037f3c (`b 0x01036188`). */
void png_zfree(void *png_ptr,void *ptr)

{
  /* a tail jump (b) to png_free */
  png_free((uint8 *)png_ptr,ptr);
}
