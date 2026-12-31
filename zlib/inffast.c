/* zlib 1.1.4 inffast.c: process literals and length/distance pairs fast (Mark Adler).    From
   swv21brew.mod, reconstructed from its machine code: the banner of each function gives its address
   (see ../README.md). zlib 1.1.4 (C) 1995-2002 Jean-loup Gailly and Mark Adler, the zlib licence (see
   zlib/README.md). */
#include "zutil.h"
#include "inftrees.h"
#include "infblock.h"
#include "infcodes.h"
#include "infutil.h"
#include "inffast.h"


/* 0x010427B4: was STRING_INVALID_DISTANCE_CODE_OFFSET_2 + pc */
static const char STRING_INVALID_DISTANCE_CODE_2[] = "invalid distance code";
/* 0x010427CC: was STRING_INVALID_LITERAL_SLASH_LENGTH_CODE_OFFSET_2 + pc */
static const char STRING_INVALID_LITERAL_SLASH_LENGTH_CODE_2[] = "invalid literal/length code";

/* ==== 0x010322AC  (file offset 0x322AC)  inflate_fast ================================================ */
/* zlib 1.1.4's inflate_fast(bl, bd, tl, td, s, z) (inffast.c, Mark Adler): the fast decoding loop for a
   fixed or dynamic block, called by inflate_codes when at least 258 bytes of window and 10 of input are
   left: decodes literals and length / distance pairs with the trees tl / td (bl / bd lookup bits, masks
   from inflate_mask at 0x010425CC) straight into the window, until less than 258 window bytes or 10
   input bytes are left (Z_OK), the end of block (Z_STREAM_END, 1) or a bad code (z->msg "invalid
   literal/length code" or "invalid distance code", Z_DATA_ERROR -3); the unused whole bytes of the bit
   buffer are given back to the input (UNGRAB) and the state stored (UPDATE). The binary loads
   inflate_mask through two literals (one for ml / md, one for the rest). Evidence: 0x010322ac -
   0x01032644 (`cmp r?, #0x14` GRABBITS(20), `ldrb [.., #0]` exop / `ldrb [.., #1]` bits, `tst #0x10` /
   `#0x40` / `#0x20`, the copy loops, `cmp #0x102` / `cmp #10`). */
int32 inflate_fast(uint32 bl,uint32 bd,inflate_huft *tl,inflate_huft *td,inflate_blocks_state *s,
                   z_stream *z)

{
  inflate_huft *t;              /* temporary pointer */
  uint32 e;                     /* extra bits or operation */
  uint32 b;                     /* bit buffer */
  uint32 k;                     /* bits in bit buffer */
  uint8 *p;                     /* input data pointer */
  uint32 n;                     /* bytes available there */
  uint8 *q;                     /* output window write pointer */
  uint32 m;                     /* bytes to end of window or read pointer */
  uint32 ml;                    /* mask for literal/length tree */
  uint32 md;                    /* mask for distance tree */
  uint32 c;                     /* bytes to copy */
  uint32 d;                     /* distance back to copy from */
  uint8 *r;                     /* copy source pointer */
  const uint32 *inflate_mask;   /* zlib's inflate_mask[17] */

  /* load input, output, bit values (LOAD) */
  p = z->next_in;
  n = z->avail_in;
  b = s->bitb;
  k = s->bitk;
  q = s->write;
  m = (uint32)(q < s->read ? s->read - q - 1 : s->end - q);

  /* initialize masks */
  ml = INFLATE_MASK[bl];
  md = INFLATE_MASK[bd];
  inflate_mask = INFLATE_MASK;

  /* do until not enough input or output space for fast loop */
  do {
    /* get literal/length code: GRABBITS(20) */
    while (k < 20) {
      n--;
      b |= (uint32)*p++ << k;
      k += 8;
    }
    if ((e = (t = tl + (b & ml))->exop) == 0) {
      b >>= t->bits;
      k -= t->bits;
      *q++ = (uint8)t->base;
      m--;
      continue;
    }
    do {
      b >>= t->bits;
      k -= t->bits;
      if (e & 16) {
        /* get extra bits for length */
        e &= 15;
        c = t->base + (b & inflate_mask[e]);
        b >>= e;
        k -= e;

        /* decode distance base of block to copy: GRABBITS(15) */
        while (k < 15) {
          n--;
          b |= (uint32)*p++ << k;
          k += 8;
        }
        e = (t = td + (b & md))->exop;
        do {
          b >>= t->bits;
          k -= t->bits;
          if (e & 16) {
            /* get extra bits to add to distance base: GRABBITS(e) */
            e &= 15;
            while (k < e) {
              n--;
              b |= (uint32)*p++ << k;
              k += 8;
            }
            d = t->base + (b & inflate_mask[e]);
            b >>= e;
            k -= e;

            /* do the copy */
            m -= c;
            r = q - d;
            if (r < s->window) {
              /* wrap if needed */
              do {
                r += s->end - s->window;   /* force pointer in window */
              } while (r < s->window);     /* covers invalid distances */
              e = (uint32)(s->end - r);
              if (c > e) {
                c -= e;   /* wrapped copy */
                do {
                  *q++ = *r++;
                } while (--e);
                r = s->window;
                do {
                  *q++ = *r++;
                } while (--c);
              }
              else {
                /* normal copy */
                *q++ = *r++;
                c--;
                *q++ = *r++;
                c--;
                do {
                  *q++ = *r++;
                } while (--c);
              }
            }
            else {
              /* normal copy */
              *q++ = *r++;
              c--;
              *q++ = *r++;
              c--;
              do {
                *q++ = *r++;
              } while (--c);
            }
            break;
          }
          else if ((e & 64) == 0) {
            t += t->base;
            e = (t += (b & inflate_mask[e]))->exop;
          }
          else {
            z->msg = (char *)STRING_INVALID_DISTANCE_CODE_2;
            /* UNGRAB, UPDATE */
            c = z->avail_in - n;
            c = (k >> 3) < c ? k >> 3 : c;
            n += c;
            p -= c;
            k -= c << 3;
            s->bitb = b;
            s->bitk = k;
            z->avail_in = n;
            z->total_in += (uint32)(p - z->next_in);
            z->next_in = p;
            s->write = q;
            return -3;   /* Z_DATA_ERROR */
          }
        } while (1);
        break;
      }
      if ((e & 64) == 0) {
        t += t->base;
        if ((e = (t += (b & inflate_mask[e]))->exop) == 0) {
          b >>= t->bits;
          k -= t->bits;
          *q++ = (uint8)t->base;
          m--;
          break;
        }
      }
      else if (e & 32) {
        /* end of block: UNGRAB, UPDATE */
        c = z->avail_in - n;
        c = (k >> 3) < c ? k >> 3 : c;
        n += c;
        p -= c;
        k -= c << 3;
        s->bitb = b;
        s->bitk = k;
        z->avail_in = n;
        z->total_in += (uint32)(p - z->next_in);
        z->next_in = p;
        s->write = q;
        return 1;   /* Z_STREAM_END */
      }
      else {
        z->msg = (char *)STRING_INVALID_LITERAL_SLASH_LENGTH_CODE_2;
        /* UNGRAB, UPDATE */
        c = z->avail_in - n;
        c = (k >> 3) < c ? k >> 3 : c;
        n += c;
        p -= c;
        k -= c << 3;
        s->bitb = b;
        s->bitk = k;
        z->avail_in = n;
        z->total_in += (uint32)(p - z->next_in);
        z->next_in = p;
        s->write = q;
        return -3;   /* Z_DATA_ERROR */
      }
    } while (1);
  } while (m >= 258 && n >= 10);

  /* not enough input or output: restore pointers and return (UNGRAB, UPDATE) */
  c = z->avail_in - n;
  c = (k >> 3) < c ? k >> 3 : c;
  n += c;
  p -= c;
  k -= c << 3;
  s->bitb = b;
  s->bitk = k;
  z->avail_in = n;
  z->total_in += (uint32)(p - z->next_in);
  z->next_in = p;
  s->write = q;
  return 0;
}
