/* zlib 1.1.4 infutil.h: the blocks state shared by infblock.c, infcodes.c and inffast.c, and
   inflate_flush. zlib 1.1.4 (C) 1995-2002 Jean-loup Gailly and Mark Adler, the zlib licence (see
   zlib/README.md). */
#ifndef INFUTIL_H
#define INFUTIL_H
#include "zlib.h"
#include "inftrees.h"

/* ---- zlib's inflate_blocks_state (infutil.h) --------------------------------------------
 * zlib 1.1.4's blocks state, 0x40 bytes: mode (inflate_block_mode: TYPE 0, LENS, STORED, TABLE, BTREE,
 * DTREE, CODES 6, DRY, DONE, BAD 9), sub is zlib's union (left; trees: table, index, blens, bb, tb;
 * decode: codes), then the bit buffer, the tree space, the sliding window and the check function
 * (adler32 or NULL) with its value. */
typedef struct inflate_blocks_state {
    int32    mode;           /* +0x00 */
    uint32   sub[5];         /* +0x04 the submode's union */
    uint32   last;           /* +0x18 true if this block is the last block */
    uint32   bitk;           /* +0x1c bits in bit buffer */
    uint32   bitb;           /* +0x20 bit buffer */
    inflate_huft *hufts;     /* +0x24 single malloc for tree space */
    uint8   *window;         /* +0x28 sliding window */
    uint8   *end;            /* +0x2c one byte after sliding window */
    uint8   *read;           /* +0x30 window read pointer */
    uint8   *write;          /* +0x34 window write pointer */
    uint32 (*checkfn)(uint32 check, const uint8 *buf, uint32 len);   /* +0x38 */
    uint32   check;          /* +0x3c check on output */
} inflate_blocks_state;

/* 0x01032658 zlib 1.1.4, see infutil.c */
int32 inflate_flush(inflate_blocks_state *s,z_stream *z,int32 r);

#endif
