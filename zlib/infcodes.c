/* zlib 1.1.4 infcodes.c: process literals and length/distance pairs (Mark Adler).    From swv21brew.mod,
   reconstructed from its machine code: the banner of each function gives its address    (see
   ../README.md). zlib 1.1.4 (C) 1995-2002 Jean-loup Gailly and Mark Adler, the zlib licence (see
   zlib/README.md). */
#include "zutil.h"
#include "inftrees.h"
#include "infblock.h"
#include "infcodes.h"
#include "infutil.h"
#include "inffast.h"


/* 0x01042768: was STRING_INVALID_LITERAL_SLASH_LENGTH_CODE_OFFSET + pc */
static const char STRING_INVALID_LITERAL_SLASH_LENGTH_CODE[] = "invalid literal/length code";
/* 0x01042784: was STRING_INVALID_DISTANCE_CODE_OFFSET + pc */
static const char STRING_INVALID_DISTANCE_CODE[] = "invalid distance code";

/* ==== 0x01031C90  (file offset 0x31C90)  inflate_codes =============================================== */
/* zlib 1.1.4's inflate_codes(s, z, r) (infcodes.c, Mark Adler): the state machine that decodes one
   fixed or dynamic block with the codes state s->sub[0] (START 0, LEN, LENEXT, DIST, DISTEXT, COPY,
   LIT, WASH, END, BADCODE 9): hands off to inflate_fast while at least 258 window bytes and 10 input
   bytes are left, otherwise decodes one code at a time, copying literals and matches into the window,
   flushing it through inflate_flush when it fills. Returns through LEAVE, the binary's tail jump to
   inflate_flush: Z_STREAM_END (1) at the end of the block, Z_DATA_ERROR (-3) with z->msg "invalid
   literal/length code" or "invalid distance code", Z_STREAM_ERROR (-2) on a bad mode, or r (Z_OK, or
   the caller's Z_BUF_ERROR) when input or output runs out. The four inflate_mask lookups each load the
   table through their own literal. Called by inflate_blocks (mode CODES). Evidence: 0x01031c90 -
   0x01032248 (the 10-way `addls pc, pc, r2, lsl #2` switch on c->mode, `bl inflate_fast`, three `bl
   inflate_flush`, the tail jump `b inflate_flush` at 0x010320f4). */
int32 inflate_codes(inflate_blocks_state *s,z_stream *z,int32 r)

{
  uint32 j;                 /* temporary storage */
  inflate_huft *t;          /* temporary pointer */
  uint32 e;                 /* extra bits or operation */
  uint32 b;                 /* bit buffer */
  uint32 k;                 /* bits in bit buffer */
  uint8 *p;                 /* input data pointer */
  uint32 n;                 /* bytes available there */
  uint8 *q;                 /* output window write pointer */
  uint32 m;                 /* bytes to end of window or read pointer */
  uint8 *f;                 /* pointer to copy strings from */
  int32 leave;              /* zlib's LEAVE: stop and flush */
  inflate_codes_state *c;   /* codes state */

  /* c->sub is zlib's union: code (tree sub[0], need sub[1]), lit (sub[0]), copy (get sub[0], dist
     sub[1]) */
  c = (inflate_codes_state *)s->sub[0];

  /* copy input/output information to locals (LOAD; the UPDATE macro restores) */
  p = z->next_in;
  n = z->avail_in;
  b = s->bitb;
  k = s->bitk;
  q = s->write;
  m = (uint32)(q < s->read ? s->read - q - 1 : s->end - q);

  /* process input and output based on current state */
  leave = 0;
  do {
    switch (c->mode) {   /* waiting for "i:"=input, "o:"=output, "x:"=nothing */
    case 0:   /* START, x: set up for LEN */
      if (m >= 258 && n >= 10) {
        /* UPDATE */
        s->bitb = b;
        s->bitk = k;
        z->avail_in = n;
        z->total_in += (uint32)(p - z->next_in);
        z->next_in = p;
        s->write = q;
        r = inflate_fast(c->lbits,c->dbits,c->ltree,c->dtree,s,z);
        /* LOAD */
        p = z->next_in;
        n = z->avail_in;
        b = s->bitb;
        k = s->bitk;
        q = s->write;
        m = (uint32)(q < s->read ? s->read - q - 1 : s->end - q);
        if (r != 0) {
          c->mode = r == 1 ? 7 : 9;   /* WASH : BADCODE */
          break;
        }
      }
      c->sub[1] = c->lbits;
      c->sub[0] = (uint32)c->ltree;
      c->mode = 1;   /* LEN */
      /* falls through */
    case 1:   /* LEN, i: get length/literal/eob next */
      j = c->sub[1];
      /* NEEDBITS(j) */
      while (k < j) {
        if (n == 0) {
          leave = 1;
          break;
        }
        r = 0;
        n--;
        b |= (uint32)*p++ << k;
        k += 8;
      }
      if (leave)
        break;
      t = (inflate_huft *)c->sub[0] + (b & INFLATE_MASK[j]);
      b >>= t->bits;
      k -= t->bits;
      e = t->exop;
      if (e == 0) {   /* literal */
        c->sub[0] = t->base;
        c->mode = 6;   /* LIT */
        break;
      }
      if (e & 16) {   /* length */
        c->sub[0] = e & 15;
        c->len = t->base;
        c->mode = 2;   /* LENEXT */
        break;
      }
      if ((e & 64) == 0) {   /* next table */
        c->sub[1] = e;
        c->sub[0] = (uint32)(t + t->base);
        break;
      }
      if (e & 32) {   /* end of block */
        c->mode = 7;   /* WASH */
        break;
      }
      c->mode = 9;   /* BADCODE: invalid code */
      z->msg = (char *)STRING_INVALID_LITERAL_SLASH_LENGTH_CODE;
      r = -3;   /* Z_DATA_ERROR */
      leave = 1;
      break;
    case 2:   /* LENEXT, i: getting length extra (have base) */
      j = c->sub[0];
      /* NEEDBITS(j) */
      while (k < j) {
        if (n == 0) {
          leave = 1;
          break;
        }
        r = 0;
        n--;
        b |= (uint32)*p++ << k;
        k += 8;
      }
      if (leave)
        break;
      c->len += b & INFLATE_MASK[j];
      b >>= j;
      k -= j;
      c->sub[1] = c->dbits;
      c->sub[0] = (uint32)c->dtree;
      c->mode = 3;   /* DIST */
      /* falls through */
    case 3:   /* DIST, i: get distance next */
      j = c->sub[1];
      /* NEEDBITS(j) */
      while (k < j) {
        if (n == 0) {
          leave = 1;
          break;
        }
        r = 0;
        n--;
        b |= (uint32)*p++ << k;
        k += 8;
      }
      if (leave)
        break;
      t = (inflate_huft *)c->sub[0] + (b & INFLATE_MASK[j]);
      b >>= t->bits;
      k -= t->bits;
      e = t->exop;
      if (e & 16) {   /* distance */
        c->sub[0] = e & 15;
        c->sub[1] = t->base;
        c->mode = 4;   /* DISTEXT */
        break;
      }
      if ((e & 64) == 0) {   /* next table */
        c->sub[1] = e;
        c->sub[0] = (uint32)(t + t->base);
        break;
      }
      c->mode = 9;   /* BADCODE: invalid code */
      z->msg = (char *)STRING_INVALID_DISTANCE_CODE;
      r = -3;   /* Z_DATA_ERROR */
      leave = 1;
      break;
    case 4:   /* DISTEXT, i: getting distance extra */
      j = c->sub[0];
      /* NEEDBITS(j) */
      while (k < j) {
        if (n == 0) {
          leave = 1;
          break;
        }
        r = 0;
        n--;
        b |= (uint32)*p++ << k;
        k += 8;
      }
      if (leave)
        break;
      c->sub[1] += b & INFLATE_MASK[j];
      b >>= j;
      k -= j;
      c->mode = 5;   /* COPY */
      /* falls through */
    case 5:   /* COPY, o: copying bytes in window, waiting for space */
      f = q - c->sub[1];
      while (f < s->window)             /* modulo window size-"while" instead */
        f += s->end - s->window;        /* of "if" handles invalid distances */
      while (c->len) {
        /* NEEDOUT */
        if (m == 0) {
          /* WRAP */
          if (q == s->end && s->read != s->window) {
            q = s->window;
            m = (uint32)(q < s->read ? s->read - q - 1 : s->end - q);
          }
          if (m == 0) {
            /* FLUSH */
            s->write = q;
            r = inflate_flush(s,z,r);
            q = s->write;
            m = (uint32)(q < s->read ? s->read - q - 1 : s->end - q);
            /* WRAP */
            if (q == s->end && s->read != s->window) {
              q = s->window;
              m = (uint32)(q < s->read ? s->read - q - 1 : s->end - q);
            }
            if (m == 0) {
              leave = 1;
              break;
            }
          }
        }
        r = 0;
        /* OUTBYTE(*f++) */
        *q++ = *f++;
        m--;
        if (f == s->end)
          f = s->window;
        c->len--;
      }
      if (leave)
        break;
      c->mode = 0;   /* START */
      break;
    case 6:   /* LIT, o: got literal, waiting for output space */
      /* NEEDOUT */
      if (m == 0) {
        /* WRAP */
        if (q == s->end && s->read != s->window) {
          q = s->window;
          m = (uint32)(q < s->read ? s->read - q - 1 : s->end - q);
        }
        if (m == 0) {
          /* FLUSH */
          s->write = q;
          r = inflate_flush(s,z,r);
          q = s->write;
          m = (uint32)(q < s->read ? s->read - q - 1 : s->end - q);
          /* WRAP */
          if (q == s->end && s->read != s->window) {
            q = s->window;
            m = (uint32)(q < s->read ? s->read - q - 1 : s->end - q);
          }
          if (m == 0) {
            leave = 1;
            break;
          }
        }
      }
      r = 0;
      /* OUTBYTE(c->sub.lit) */
      *q++ = (uint8)c->sub[0];
      m--;
      c->mode = 0;   /* START */
      break;
    case 7:   /* WASH, o: got eob, possibly more output */
      if (k > 7) {   /* return unused byte, if any */
        k -= 8;
        n++;
        p--;   /* can always return one */
      }
      /* FLUSH */
      s->write = q;
      r = inflate_flush(s,z,r);
      q = s->write;
      m = (uint32)(q < s->read ? s->read - q - 1 : s->end - q);
      if (s->read != s->write) {
        leave = 1;
        break;
      }
      c->mode = 8;   /* END */
      /* falls through */
    case 8:   /* END */
      r = 1;   /* Z_STREAM_END */
      leave = 1;
      break;
    case 9:   /* BADCODE, x: got error */
      r = -3;   /* Z_DATA_ERROR */
      leave = 1;
      break;
    default:
      r = -2;   /* Z_STREAM_ERROR */
      leave = 1;
      break;
    }
  } while (!leave);

  /* LEAVE: UPDATE, then a tail jump to inflate_flush */
  s->bitb = b;
  s->bitk = k;
  z->avail_in = n;
  z->total_in += (uint32)(p - z->next_in);
  z->next_in = p;
  s->write = q;
  return inflate_flush(s,z,r);
}

/* ==== 0x0103224C  (file offset 0x3224C)  inflate_codes_free ========================================== */
/* zlib 1.1.4's inflate_codes_free(c, z) (infcodes.c, Mark Adler): frees the codes state c through the
   stream's zfree, ZFREE(z, c) = (*z->zfree)(z->opaque, c). The call is the binary's tail jump (`bx
   r2`), so r0 is what zfree leaves: void, as zlib's. Called by inflate_blocks (when
   inflate_codes ends a block) and inflate_blocks_reset (in mode CODES, 6). Evidence:
   0x0103224c - 0x0103225c (`ldr r2, [r1, #0x24]!` / `ldr r0, [r1, #4]` / `mov r1, r3` / `bx r2`). */
void inflate_codes_free(inflate_codes_state *c,z_stream *z)

{
  /* a tail jump (bx) to zfree */
  (*z->zfree)(z->opaque,c);
}

/* ==== 0x01032260  (file offset 0x32260)  inflate_codes_new =========================================== */
/* zlib 1.1.4's inflate_codes_new(bl, bd, tl, td, z) (infcodes.c, Mark Adler): allocates the codes state
   through the stream's zalloc, ZALLOC(z, 1, sizeof(struct inflate_codes_state)) (0x1c bytes), and when
   it got one sets mode START (0), the bits per branch bl and bd (bytes, +0x10 / +0x11) and the literal
   / length and distance trees tl and td (+0x14 / +0x18); returns it, or NULL (Ghidra had made it void,
   with two arguments too many on the zalloc call). Called by inflate_blocks (the fixed
   trees from inflate_trees_fixed, and the dynamic ones). Evidence: 0x01032260 -
   0x010322a8 (`ldr r3, [r1, #0x20]!` / `ldr r0, [r1, #8]` / `mov r1, #1` / `mov r2, #0x1c` / `blx r3`,
   `strne` / `strbne` at +0, +0x10, +0x11, +0x14, +0x18). */
inflate_codes_state *inflate_codes_new(uint32 bl,uint32 bd,inflate_huft *tl,inflate_huft *td,z_stream *z)

{
  inflate_codes_state *c;

  c = (inflate_codes_state *)(*z->zalloc)(z->opaque,1,sizeof(inflate_codes_state));
  if (c != NULL) {
    c->mode = 0;   /* START */
    c->lbits = (uint8)bl;
    c->dbits = (uint8)bd;
    c->ltree = tl;
    c->dtree = td;
  }
  return c;
}
