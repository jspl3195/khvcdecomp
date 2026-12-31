/* zlib 1.1.4 zutil.h: the internal interface and configuration. Here also the engine services the library
   is    built on, as swv21brew.h declares them: the BREW helper's malloc / free (zcalloc / zcfree), the
   engine's    memcpy / memset thunks and its integer division. zlib 1.1.4 (C) 1995-2002 Jean-loup Gailly
   and Mark Adler, the zlib licence (see zlib/README.md). */
#ifndef ZUTIL_H
#define ZUTIL_H
#include "zlib.h"

/* ---- the engine's services (swv21brew.h) ---- */
void helper_free(void *p);   /* 0x010398D0 */
void * helper_malloc(uint32 size);   /* 0x01039598 */
/* 0x010002C8 GUESS: name (ARM's __rt_udiv: .low the quotient, .high the remainder), see swv21brew.c */
uint64 swv_rt_udiv(uint32 divisor,uint32 dividend);
void * thunk_swv_memcpy(void *destination,const void *source,uint32 byteCount);   /* 0x01039DEC */

/* ---- the default allocator (zutil.c) ---- */
void *zcalloc(void *opaque,uint32 items,uint32 size);   /* 0x0103D3B8 zlib 1.1.4, see zutil.c */
void zcfree(void *opaque,void *ptr);   /* 0x0103D3C0 zlib 1.1.4, see zutil.c */

/* 0x010425CC: zlib 1.1.4 inflate_mask (infutil.c); was DATA_AT_010425CC_OFFSET, DATA_AT_010425CC_OFFSET_2,
   DATA_AT_010425CC_OFFSET_3, DATA_AT_010425CC_OFFSET_4, DATA_AT_010425CC_OFFSET_5,
   DATA_AT_010425CC_OFFSET_6, DATA_AT_010425CC_OFFSET_7, DATA_AT_010425CC_OFFSET_8 + pc */
static const uint32 INFLATE_MASK[17] = {
  0x00000000,0x00000001,0x00000003,0x00000007,0x0000000F,0x0000001F,0x0000003F,0x0000007F,0x000000FF,
  0x000001FF,0x000003FF,0x000007FF,0x00000FFF,0x00001FFF,0x00003FFF,0x00007FFF,0x0000FFFF
};
#endif
