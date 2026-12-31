/* zlib 1.1.4 inffast.h: the fast decoder for literals and length / distance pairs. zlib 1.1.4 (C)
   1995-2002 Jean-loup Gailly and Mark Adler, the zlib licence (see zlib/README.md). */
#ifndef INFFAST_H
#define INFFAST_H
#include "zlib.h"
#include "inftrees.h"
#include "infutil.h"

/* 0x010322AC zlib 1.1.4, see inffast.c */
int32 inflate_fast(uint32 bl,uint32 bd,inflate_huft *tl,inflate_huft *td,inflate_blocks_state *s,
                   z_stream *z);

#endif
