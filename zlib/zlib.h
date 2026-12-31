/* zlib 1.1.4 zlib.h: the interface of the general purpose compression library, the inflate side the engine
   and libpng use (no deflate was linked). Each prototype's comment gives the routine's address in
   swv21brew.mod. zlib 1.1.4 (C) 1995-2002 Jean-loup Gailly and Mark Adler, the zlib licence (see
   zlib/README.md). */
#ifndef ZLIB_H
#define ZLIB_H
#include "zconf.h"

/* ---- zlib's z_stream (zlib.h) -----------------------------------------------------------
 * zlib 1.1.4's stream, 0x38 bytes on a 32-bit target (libpng's zstream): the in and out buffers, the
 * last error message (msg, set by the inflater to its static strings), the inflater's state, and the
 * allocator zalloc / zfree called with opaque (ZALLOC / ZFREE). */
typedef struct z_stream {
    uint8   *next_in;        /* +0x00 next input byte */
    uint32   avail_in;       /* +0x04 number of bytes available at next_in */
    uint32   total_in;       /* +0x08 total number of input bytes read so far */
    uint8   *next_out;       /* +0x0c next output byte */
    uint32   avail_out;      /* +0x10 remaining free space at next_out */
    uint32   total_out;      /* +0x14 total number of bytes output so far */
    char    *msg;            /* +0x18 last error message, NULL if no error */
    void    *state;          /* +0x1c the inflater's internal state */
    void *(*zalloc)(void *opaque, uint32 items, uint32 size);   /* +0x20 */
    void (*zfree)(void *opaque, void *address);                 /* +0x24 */
    void    *opaque;         /* +0x28 passed to zalloc and zfree */
    int32    data_type;      /* +0x2c */
    uint32   adler;          /* +0x30 adler32 of the uncompressed data */
    uint32   reserved;       /* +0x34 */
} z_stream;

/* 0x010311C4 zlib 1.1.4, see inflate.c */
int32 inflateInit_(z_stream *z,const char *version,int32 stream_size);
/* 0x01031080 zlib 1.1.4, see inflate.c */
int32 inflateInit2_(z_stream *z,int32 w,const char *version,int32 stream_size);
int32 inflate(z_stream *z,int32 f);   /* 0x01026D84 zlib 1.1.4, see inflate.c */
int32 inflateEnd(z_stream *z);   /* 0x01031034 zlib 1.1.4, see inflate.c */
int32 inflateReset(z_stream *z);   /* 0x010311D4 zlib 1.1.4, see inflate.c */
uint32 adler32(uint32 adler,const uint8 *buf,uint32 len);
uint32 crc32(uint32 crc,const uint8 *buf,uint32 len);   /* 0x0102E860 zlib 1.1.4, see crc32.c */

#endif
