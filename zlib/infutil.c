/* zlib 1.1.4 infutil.c: data and routines common to blocks and codes (Mark Adler).    From swv21brew.mod,
   reconstructed from its machine code: the banner of each function gives its address    (see
   ../README.md). zlib 1.1.4 (C) 1995-2002 Jean-loup Gailly and Mark Adler, the zlib licence (see
   zlib/README.md). */
#include "zutil.h"
#include "infblock.h"
#include "inftrees.h"
#include "infcodes.h"
#include "infutil.h"


/* ==== 0x01032658  (file offset 0x32658)  inflate_flush =============================================== */
/* zlib 1.1.4's inflate_flush(s, z, r) (infutil.c, Mark Adler): copies as much as the output has room for
   from the sliding window (s->read up to s->write, or to s->end and then from s->window up to s->write) to
   z->next_out, counting it off avail_out and into total_out and running the check function (s->checkfn,
   the stream's adler32 when it is set) over it into s->check and z->adler; r Z_BUF_ERROR (-5) becomes Z_OK
   when anything was copied; returns r. zmemcpy is the engine's memcpy (thunk_swv_memcpy). Called by
   inflate_blocks and inflate_codes (also its tail jump), the FLUSH / LEAVE macros.
   Evidence: 0x01032658 - 0x01032788 (the `ldr [r4, #0x30]` / `#0x34` / `#0x2c` window pointers, `cmn r6,
   #5`, `ldr r3, [r4, #0x38]` / `blx r3` / `str r0, [r4, #0x3c]` / `str r0, [r5, #0x30]`, the two `bl`
   thunk_swv_memcpy). */
int32 inflate_flush(inflate_blocks_state *s,z_stream *z,int32 r)

{
  uint32 n;
  uint8 *p;
  uint8 *q;

  /* local copies of source and destination pointers */
  p = z->next_out;
  q = s->read;

  /* compute number of bytes to copy as far as end of window */
  n = (uint32)((q <= s->write ? s->write : s->end) - q);
  if (n > z->avail_out)
    n = z->avail_out;
  if (n && r == -5)
    r = 0;

  /* update counters */
  z->avail_out -= n;
  z->total_out += n;

  /* update check information */
  if (s->checkfn != NULL)
    z->adler = s->check = (*s->checkfn)(s->check,q,n);

  /* copy as far as end of window */
  thunk_swv_memcpy(p,q,n);
  p += n;
  q += n;

  /* see if more to copy at beginning of window */
  if (q == s->end) {
    /* wrap pointers */
    q = s->window;
    if (s->write == s->end)
      s->write = s->window;

    /* compute bytes to copy */
    n = (uint32)(s->write - q);
    if (n > z->avail_out)
      n = z->avail_out;
    if (n && r == -5)
      r = 0;

    /* update counters */
    z->avail_out -= n;
    z->total_out += n;

    /* update check information */
    if (s->checkfn != NULL)
      z->adler = s->check = (*s->checkfn)(s->check,q,n);

    /* copy */
    thunk_swv_memcpy(p,q,n);
    p += n;
    q += n;
  }

  /* update pointers */
  z->next_out = p;
  s->read = q;
  return r;
}
