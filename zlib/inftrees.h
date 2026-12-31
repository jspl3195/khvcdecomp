/* zlib 1.1.4 inftrees.h: the Huffman tree entry and the tree builders. zlib 1.1.4 (C) 1995-2002 Jean-loup
   Gailly and Mark Adler, the zlib licence (see zlib/README.md). */
#ifndef INFTREES_H
#define INFTREES_H
#include "zlib.h"

/* ---- zlib's inflate_huft (inftrees.h) -----------------------------------------------------
 * zlib 1.1.4's Huffman table entry, 8 bytes on a 32-bit target: built by huft_build. exop: the extra
 * bits or operation (0 a literal, 0x60 the end of block, 16 + 64 + extra bits a length or distance,
 * 128 + 64 an invalid code; in a link, the subtable's bits), bits: the bits of this code or subcode,
 * pad: zlib's union with a uInt, padding the entry to a power of two, base: the literal, the length or
 * distance base, or the subtable's offset. */
typedef struct inflate_huft {
    uint8    exop;           /* +0x00 */
    uint8    bits;           /* +0x01 */
    uint16   pad;            /* +0x02 */
    uint32   base;           /* +0x04 */
} inflate_huft;

/* 0x01030624 zlib 1.1.4, see inftrees.c */
int32 huft_build(uint32 *b,uint32 n,uint32 s,const uint32 *d,const uint32 *e,inflate_huft **t,uint32 *m,
                 inflate_huft *hp,uint32 *hn,uint32 *v);
/* 0x0103278C zlib 1.1.4, see inftrees.c */
int32 inflate_trees_bits(uint32 *c,uint32 *bb,inflate_huft **tb,inflate_huft *hp,z_stream *z);
/* 0x01032858 zlib 1.1.4, see inftrees.c */
int32 inflate_trees_dynamic(uint32 nl,uint32 nd,uint32 *c,uint32 *bl,uint32 *bd,inflate_huft **tl,
                            inflate_huft **td,inflate_huft *hp,z_stream *z);
/* 0x01032A28 zlib 1.1.4, see inftrees.c */
int32 inflate_trees_fixed(uint32 *bl,uint32 *bd,inflate_huft **tl,inflate_huft **td,z_stream *z);

#endif
