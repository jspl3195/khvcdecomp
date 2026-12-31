/* libpng 1.2.0 pngconf.h: the configuration. Here: the engine's types (common.h) stand for png_byte,
   png_uint_16, png_uint_32, ...; the png_struct and png_info are reached as byte pointers with the
   offsets of the original build (uint8 *png_ptr, uint8 *info_ptr); and the engine services the library
   is built on are declared as swv21brew.h declares them: the BREW helper's malloc / free, the engine's
   memcpy / memset / memcmp thunks, its integer division and its setjmp / longjmp (png_error ends in the
   engine's error frames). libpng 1.2.0 (C) 1998-2001 Glenn Randers-Pehrson and the libpng authors, the
   libpng licence (see libpng/README.md). */
#ifndef PNGCONF_H
#define PNGCONF_H
#include "../common.h"
#include "../zlib/zlib.h"

/* ---- the engine's services (swv21brew.h) ---- */
void helper_free(void *p);   /* 0x010398D0 */
void * helper_malloc(uint32 size);   /* 0x01039598 */
void swv_longjmp(uint32 *env,int32 val);   /* 0x01000524 GUESS: name, see swv21brew.c */
int32 swv_memcmp(const uint8 *a,const uint8 *b,uint32 n);   /* 0x01000080 GUESS: name, see swv21brew.c */
/* 0x010001F4 GUESS: name (ARM's __rt_sdiv: .low the quotient, .high the remainder), see swv21brew.c */
int64 swv_rt_sdiv(int32 divisor,int32 dividend);
/* 0x010002C8 GUESS: name (ARM's __rt_udiv: .low the quotient, .high the remainder), see swv21brew.c */
uint64 swv_rt_udiv(uint32 divisor,uint32 dividend);
int32 swv_setjmp(uint32 *env);   /* 0x01000500 */
void * thunk_swv_memcpy(void *destination,const void *source,uint32 byteCount);   /* 0x01039DEC */
void * thunk_swv_memset(void *destination,uint32 value,uint32 byteCount);   /* 0x01039DF0 */
#endif
