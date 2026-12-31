/* zlib 1.1.4 infblock.h: the block interpreter. zlib 1.1.4 (C) 1995-2002 Jean-loup Gailly and Mark Adler,
   the zlib licence (see zlib/README.md). */
#ifndef INFBLOCK_H
#define INFBLOCK_H
#include "zlib.h"
#include "infutil.h"

/* 0x01031B30 zlib 1.1.4, see infblock.c */
inflate_blocks_state *inflate_blocks_new(z_stream *z,
                                         uint32 (*c)(uint32 check,const uint8 *buf,uint32 len),uint32 w);
/* 0x01031224 zlib 1.1.4, see infblock.c */
int32 inflate_blocks(inflate_blocks_state *s,z_stream *z,int32 r);
/* 0x01031C04 zlib 1.1.4, see infblock.c */
void inflate_blocks_reset(inflate_blocks_state *s,z_stream *z,uint32 *c);
/* 0x01031AE4 zlib 1.1.4, see infblock.c */
int32 inflate_blocks_free(inflate_blocks_state *s,z_stream *z);

#endif
