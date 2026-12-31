/* zlib 1.1.4 infcodes.h: the codes state and the literal / length-distance decoder. zlib 1.1.4 (C)
   1995-2002 Jean-loup Gailly and Mark Adler, the zlib licence (see zlib/README.md). */
#ifndef INFCODES_H
#define INFCODES_H
#include "zlib.h"
#include "inftrees.h"
#include "infutil.h"

/* ---- zlib's inflate_codes_state (infcodes.c) -------------------------------------------
 * zlib 1.1.4's codes state, 0x1c bytes: made by inflate_codes_new, freed by inflate_codes_free. sub
 * is zlib's union (code: the tree pointer and the bits needed; lit: the literal; copy: the extra bits
 * to get and the distance); pad is the compiler's padding before ltree. */
typedef struct inflate_codes_state {
    int32    mode;           /* +0x00 inflate_codes_mode, START 0 */
    uint32   len;            /* +0x04 */
    uint32   sub[2];         /* +0x08 the submode's union */
    uint8    lbits;          /* +0x10 ltree bits decoded per branch */
    uint8    dbits;          /* +0x11 dtree bits decoded per branch */
    uint8    pad[2];         /* +0x12 */
    inflate_huft *ltree;     /* +0x14 literal / length / end-of-block tree */
    inflate_huft *dtree;     /* +0x18 distance tree */
} inflate_codes_state;

/* 0x01032260 zlib 1.1.4, see infcodes.c */
inflate_codes_state *inflate_codes_new(uint32 bl,uint32 bd,inflate_huft *tl,inflate_huft *td,z_stream *z);
/* 0x01031C90 zlib 1.1.4, see infcodes.c */
int32 inflate_codes(inflate_blocks_state *s,z_stream *z,int32 r);
void inflate_codes_free(inflate_codes_state *c,z_stream *z);   /* 0x0103224C zlib 1.1.4, see infcodes.c */

#endif
