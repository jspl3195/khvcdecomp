/* zlib 1.1.4 infblock.c: interpret and process block types to last block (Mark Adler).    From
   swv21brew.mod, reconstructed from its machine code: the banner of each function gives its address
   (see ../README.md). zlib 1.1.4 (C) 1995-2002 Jean-loup Gailly and Mark Adler, the zlib licence (see
   zlib/README.md). */
#include "zutil.h"
#include "infblock.h"
#include "inftrees.h"
#include "infcodes.h"
#include "infutil.h"


/* 0x01040E50: was STRING_INVALID_BLOCK_TYPE_OFFSET + pc */
static const char STRING_INVALID_BLOCK_TYPE[] = "invalid block type";
/* 0x01040E64: was STRING_INVALID_STORED_BLOCK_LENGTHS_OFFSET + pc */
static const char STRING_INVALID_STORED_BLOCK_LENGTHS[] = "invalid stored block lengths";
/* 0x01040E84: was STRING_TOO_MANY_LENGTH_OR_DISTANCE_SYMBOLS_OFFSET + pc */
static const char STRING_TOO_MANY_LENGTH_OR_DISTANCE_SYMBOLS[] = "too many length or distance symbols";
/* 0x01040E04: zlib 1.1.4 border (infblock.c): the order of the code length code lengths; was
   DATA_AT_01040E04_OFFSET + pc */
static const uint32 INFLATE_BORDER[19] = {
  16,17,18,0,8,7,9,6,10,5,11,4,12,3,13,2,14,1,15
};
/* 0x01040EA8: was STRING_INVALID_BIT_LENGTH_REPEAT_OFFSET + pc */
static const char STRING_INVALID_BIT_LENGTH_REPEAT[] = "invalid bit length repeat";

/* ==== 0x01031224  (file offset 0x31224)  inflate_blocks ============================================== */
/* zlib 1.1.4's inflate_blocks(s, z, r) (infblock.c, Mark Adler): the block-level state machine of
   inflate (TYPE 0, LENS, STORED, TABLE, BTREE, DTREE, CODES 6, DRY, DONE, BAD 9): reads a block header;
   copies a stored block into the window; for a fixed block takes the trees from inflate_trees_fixed,
   for a dynamic one reads the code-length codes in the order `border` (0x01040e04) and builds them with
   inflate_trees_bits, then the literal / length and distance code lengths (the repeat codes 16 / 17 /
   18) and the trees with inflate_trees_dynamic; makes a codes state with inflate_codes_new and runs
   inflate_codes on it (returning through inflate_flush unless it ended the block); after the last block
   flushes the window. Returns through inflate_flush (zlib's LEAVE): Z_STREAM_END (1) when all blocks
   are out, Z_DATA_ERROR (-3) with z->msg "invalid block type", "invalid stored block lengths", "too
   many length or distance symbols" or "invalid bit length repeat" (mode BAD), Z_MEM_ERROR (-4),
   Z_STREAM_ERROR (-2) on a bad mode, or r when input or output runs out (Ghidra had made it void).
   Called by inflate. Evidence: 0x01031224 - 0x01031ac4 (the 10-way `addls pc, pc, r0,
   lsl #2` switch on s->mode, the calls to inflate_trees_fixed / bits / dynamic, inflate_codes_new,
   inflate_codes, inflate_codes_free, thunk_swv_memcpy and the four `bl inflate_flush`). */
int32 inflate_blocks(inflate_blocks_state *s,z_stream *z,int32 r)

{
  uint32 t;                 /* temporary storage */
  uint32 b;                 /* bit buffer */
  uint32 k;                 /* bits in bit buffer */
  uint8 *p;                 /* input data pointer */
  uint32 n;                 /* bytes available there */
  uint8 *q;                 /* output window write pointer */
  uint32 m;                 /* bytes to end of window or read pointer */
  uint32 bl;                /* literal / length tree bits */
  uint32 bd;                /* distance tree bits */
  inflate_huft *tl;         /* literal / length tree */
  inflate_huft *td;         /* distance tree */
  inflate_codes_state *c;   /* the new codes state */
  inflate_huft *h;          /* bit-length code */
  uint32 i;                 /* index, extra bits of a repeat */
  uint32 j;                 /* repeat count */
  uint32 cl;                /* the code length or repeat code (zlib's c) */
  int32 leave;              /* zlib's LEAVE: stop and flush */
  const uint32 *border;     /* zlib's border[19]: the order of the bit length code lengths */

  /* s->sub is zlib's union: left (sub[0]); trees: table (sub[0]), index (sub[1]), blens (sub[2]), bb
     (sub[3]), tb (sub[4]); decode: codes (sub[0]) */

  /* copy input/output information to locals (LOAD; the UPDATE macro restores) */
  p = z->next_in;
  n = z->avail_in;
  b = s->bitb;
  k = s->bitk;
  q = s->write;
  m = (uint32)(q < s->read ? s->read - q - 1 : s->end - q);

  /* process input based on current state */
  leave = 0;
  do {
    switch (s->mode) {
    case 0:   /* TYPE */
      /* NEEDBITS(3) */
      while (k < 3) {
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
      t = b & 7;
      s->last = t & 1;
      switch (t >> 1) {
      case 0:   /* stored */
        b >>= 3;
        k -= 3;
        t = k & 7;   /* go to byte boundary */
        b >>= t;
        k -= t;
        s->mode = 1;   /* LENS: get length of stored block */
        break;
      case 1:   /* fixed */
        inflate_trees_fixed(&bl,&bd,&tl,&td,z);
        s->sub[0] = (uint32)inflate_codes_new(bl,bd,tl,td,z);
        if (s->sub[0] == 0) {
          r = -4;   /* Z_MEM_ERROR */
          leave = 1;
          break;
        }
        b >>= 3;
        k -= 3;
        s->mode = 6;   /* CODES */
        break;
      case 2:   /* dynamic */
        b >>= 3;
        k -= 3;
        s->mode = 3;   /* TABLE */
        break;
      case 3:   /* illegal */
        b >>= 3;
        k -= 3;
        s->mode = 9;   /* BAD */
        z->msg = (char *)STRING_INVALID_BLOCK_TYPE;
        r = -3;   /* Z_DATA_ERROR */
        leave = 1;
        break;
      }
      break;
    case 1:   /* LENS */
      /* NEEDBITS(32) */
      while (k < 32) {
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
      if (((~b >> 16) & 0xffff) != (b & 0xffff)) {
        s->mode = 9;   /* BAD */
        z->msg = (char *)STRING_INVALID_STORED_BLOCK_LENGTHS;
        r = -3;   /* Z_DATA_ERROR */
        leave = 1;
        break;
      }
      s->sub[0] = b & 0xffff;
      b = k = 0;   /* dump bits */
      s->mode = s->sub[0] ? 2 : (s->last ? 7 : 0);   /* STORED : DRY : TYPE */
      break;
    case 2:   /* STORED */
      if (n == 0) {
        leave = 1;
        break;
      }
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
      t = s->sub[0];
      if (t > n)
        t = n;
      if (t > m)
        t = m;
      thunk_swv_memcpy(q,p,t);
      p += t;
      n -= t;
      q += t;
      m -= t;
      if ((s->sub[0] -= t) != 0)
        break;
      s->mode = s->last ? 7 : 0;   /* DRY : TYPE */
      break;
    case 3:   /* TABLE */
      /* NEEDBITS(14) */
      while (k < 14) {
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
      s->sub[0] = t = b & 0x3fff;
      if ((t & 0x1f) > 29 || ((t >> 5) & 0x1f) > 29) {
        s->mode = 9;   /* BAD */
        z->msg = (char *)STRING_TOO_MANY_LENGTH_OR_DISTANCE_SYMBOLS;
        r = -3;   /* Z_DATA_ERROR */
        leave = 1;
        break;
      }
      t = 258 + (t & 0x1f) + ((t >> 5) & 0x1f);
      if ((s->sub[2] = (uint32)(*z->zalloc)(z->opaque,t,sizeof(uint32))) == 0) {
        r = -4;   /* Z_MEM_ERROR */
        leave = 1;
        break;
      }
      b >>= 14;
      k -= 14;
      s->sub[1] = 0;
      s->mode = 4;   /* BTREE */
      /* falls through */
    case 4:   /* BTREE */
      border = INFLATE_BORDER;
      while (s->sub[1] < 4 + (s->sub[0] >> 10)) {
        /* NEEDBITS(3) */
        while (k < 3) {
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
        ((uint32 *)s->sub[2])[border[s->sub[1]++]] = b & 7;
        b >>= 3;
        k -= 3;
      }
      if (leave)
        break;
      while (s->sub[1] < 19)
        ((uint32 *)s->sub[2])[border[s->sub[1]++]] = 0;
      s->sub[3] = 7;
      t = (uint32)inflate_trees_bits((uint32 *)s->sub[2],&s->sub[3],(inflate_huft **)&s->sub[4],s->hufts,
                                     z);
      if (t != 0) {
        r = (int32)t;
        if (r == -3) {   /* Z_DATA_ERROR */
          (*z->zfree)(z->opaque,(void *)s->sub[2]);   /* ZFREE(z, s->sub.trees.blens) */
          s->mode = 9;   /* BAD */
        }
        leave = 1;
        break;
      }
      s->sub[1] = 0;
      s->mode = 5;   /* DTREE */
      /* falls through */
    case 5:   /* DTREE */
      while (t = s->sub[0], s->sub[1] < 258 + (t & 0x1f) + ((t >> 5) & 0x1f)) {
        t = s->sub[3];
        /* NEEDBITS(t) */
        while (k < t) {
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
        h = (inflate_huft *)s->sub[4] + (b & INFLATE_MASK[t]);
        t = h->bits;
        cl = h->base;
        if (cl < 16) {
          b >>= t;
          k -= t;
          ((uint32 *)s->sub[2])[s->sub[1]++] = cl;
        }
        else {   /* c == 16..18 */
          i = cl == 18 ? 7 : cl - 14;
          j = cl == 18 ? 11 : 3;
          /* NEEDBITS(t + i) */
          while (k < t + i) {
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
          b >>= t;
          k -= t;
          j += b & INFLATE_MASK[i];
          b >>= i;
          k -= i;
          i = s->sub[1];
          t = s->sub[0];
          if (i + j > 258 + (t & 0x1f) + ((t >> 5) & 0x1f) || (cl == 16 && i < 1)) {
            (*z->zfree)(z->opaque,(void *)s->sub[2]);   /* ZFREE(z, s->sub.trees.blens) */
            s->mode = 9;   /* BAD */
            z->msg = (char *)STRING_INVALID_BIT_LENGTH_REPEAT;
            r = -3;   /* Z_DATA_ERROR */
            leave = 1;
            break;
          }
          cl = cl == 16 ? ((uint32 *)s->sub[2])[i - 1] : 0;
          do {
            ((uint32 *)s->sub[2])[i++] = cl;
          } while (--j);
          s->sub[1] = i;
        }
      }
      if (leave)
        break;
      s->sub[4] = 0;
      bl = 9;   /* must be <= 9 for lookahead assumptions */
      bd = 6;   /* must be <= 9 for lookahead assumptions */
      t = s->sub[0];
      t = (uint32)inflate_trees_dynamic(257 + (t & 0x1f),1 + ((t >> 5) & 0x1f),(uint32 *)s->sub[2],&bl,&bd,
                                        &tl,&td,s->hufts,z);
      if (t != 0) {
        if (t == (uint32)-3) {   /* Z_DATA_ERROR */
          (*z->zfree)(z->opaque,(void *)s->sub[2]);   /* ZFREE(z, s->sub.trees.blens) */
          s->mode = 9;   /* BAD */
        }
        r = (int32)t;
        leave = 1;
        break;
      }
      if ((c = inflate_codes_new(bl,bd,tl,td,z)) == NULL) {
        r = -4;   /* Z_MEM_ERROR */
        leave = 1;
        break;
      }
      s->sub[0] = (uint32)c;
      (*z->zfree)(z->opaque,(void *)s->sub[2]);   /* ZFREE(z, s->sub.trees.blens) */
      s->mode = 6;   /* CODES */
      /* falls through */
    case 6:   /* CODES */
      /* UPDATE */
      s->bitb = b;
      s->bitk = k;
      z->avail_in = n;
      z->total_in += (uint32)(p - z->next_in);
      z->next_in = p;
      s->write = q;
      if ((r = inflate_codes(s,z,r)) != 1)   /* Z_STREAM_END */
        return inflate_flush(s,z,r);
      r = 0;
      inflate_codes_free((inflate_codes_state *)s->sub[0],z);
      /* LOAD */
      p = z->next_in;
      n = z->avail_in;
      b = s->bitb;
      k = s->bitk;
      q = s->write;
      m = (uint32)(q < s->read ? s->read - q - 1 : s->end - q);
      if (!s->last) {
        s->mode = 0;   /* TYPE */
        break;
      }
      s->mode = 7;   /* DRY */
      /* falls through */
    case 7:   /* DRY */
      /* FLUSH */
      s->write = q;
      r = inflate_flush(s,z,r);
      q = s->write;
      m = (uint32)(q < s->read ? s->read - q - 1 : s->end - q);
      if (s->read != s->write) {
        leave = 1;
        break;
      }
      s->mode = 8;   /* DONE */
      /* falls through */
    case 8:   /* DONE */
      r = 1;   /* Z_STREAM_END */
      leave = 1;
      break;
    case 9:   /* BAD */
      r = -3;   /* Z_DATA_ERROR */
      leave = 1;
      break;
    default:
      r = -2;   /* Z_STREAM_ERROR */
      leave = 1;
      break;
    }
  } while (!leave);

  /* LEAVE: UPDATE, then inflate_flush */
  s->bitb = b;
  s->bitk = k;
  z->avail_in = n;
  z->total_in += (uint32)(p - z->next_in);
  z->next_in = p;
  s->write = q;
  return inflate_flush(s,z,r);
}

/* ==== 0x01031AE4  (file offset 0x31AE4)  inflate_blocks_free ========================================= */
/* zlib 1.1.4's inflate_blocks_free(s, z) (infblock.c, Mark Adler): resets the blocks state
   (inflate_blocks_reset(s, z, NULL), which frees a codes state or bit-length array in use) and frees
   the window, the Huffman table space and the state through zfree; returns Z_OK (0). Called by
   inflateEnd. Evidence: 0x01031ae4 - 0x01031b2c (`mov r2, #0` / `bl inflate_blocks_reset`, `ldr r0,
   [r4, #0x28]` / `#0x24` and the three zfree `blx`, `mov r0, #0`). */
int32 inflate_blocks_free(inflate_blocks_state *s,z_stream *z)

{
  inflate_blocks_reset(s,z,NULL);
  (*z->zfree)(z->opaque,s->window);
  (*z->zfree)(z->opaque,s->hufts);
  (*z->zfree)(z->opaque,s);
  return 0;   /* Z_OK */
}

/* ==== 0x01031B30  (file offset 0x31B30)  inflate_blocks_new ========================================== */
/* zlib 1.1.4's inflate_blocks_new(z, c, w) (infblock.c, Mark Adler): allocates the blocks state (0x40
   bytes), its Huffman table space (MANY = 1440 entries of 8 bytes) and the w-byte sliding window
   through zalloc, freeing what it got through zfree when one fails (then NULL); sets end, the check
   function c (adler32, or NULL for a raw stream) and mode TYPE, and resets it with
   inflate_blocks_reset(s, z, NULL). Called by inflateInit2_ (w = 0x8000, a 15-bit window). Evidence:
   0x01031b30 - 0x01031c00 (`mov r1, #1` / `mov r2, #0x40`, `mov r1, #8` / `mov r2, #0x5a0`, the three
   zfree / two zalloc `blx`, `bl inflate_blocks_reset`). */
inflate_blocks_state *inflate_blocks_new(z_stream *z,uint32 (*c)(uint32 check,const uint8 *buf,uint32 len),
                                         uint32 w)

{
  inflate_blocks_state *s;

  if ((s = (inflate_blocks_state *)(*z->zalloc)(z->opaque,1,sizeof(inflate_blocks_state))) == NULL)
    return s;
  if ((s->hufts = (inflate_huft *)(*z->zalloc)(z->opaque,sizeof(inflate_huft),1440)) == NULL) {
    (*z->zfree)(z->opaque,s);
    return NULL;
  }
  if ((s->window = (uint8 *)(*z->zalloc)(z->opaque,1,w)) == NULL) {
    (*z->zfree)(z->opaque,s->hufts);
    (*z->zfree)(z->opaque,s);
    return NULL;
  }
  s->end = s->window + w;
  s->checkfn = c;
  s->mode = 0;   /* TYPE */
  inflate_blocks_reset(s,z,NULL);
  return s;
}

/* ==== 0x01031C04  (file offset 0x31C04)  inflate_blocks_reset ======================================== */
/* zlib 1.1.4's inflate_blocks_reset(s, z, c) (infblock.c, Mark Adler): stores the running check in *c
   when c is not NULL, frees the bit-length array of a dynamic header in progress (modes BTREE 4 / DTREE
   5) through zfree or the codes state (mode CODES 6) through inflate_codes_free, then sets mode TYPE
   (0), empties the bit buffer and the window (read = write = window) and restarts the check with
   checkfn(0, NULL, 0) into s->check and z->adler when there is a checkfn. Called by inflate_blocks_new,
   inflate_blocks_free, inflate (at the end of the blocks) and inflateReset. Evidence: 0x01031c04 -
   0x01031c8c (`cmp #4` / `cmp #5`, `cmp #6` / `bl inflate_codes_free`, the stores to +0, +0x1c, +0x20,
   +0x30, +0x34, `ldr r3, [r4, #0x38]` / `blx r3`). */
void inflate_blocks_reset(inflate_blocks_state *s,z_stream *z,uint32 *c)

{
  if (c != NULL)
    *c = s->check;
  if (s->mode == 4 || s->mode == 5)   /* BTREE, DTREE */
    (*z->zfree)(z->opaque,(void *)s->sub[2]);   /* ZFREE(z, s->sub.trees.blens) */
  if (s->mode == 6)   /* CODES */
    inflate_codes_free((inflate_codes_state *)s->sub[0],z);
  s->mode = 0;   /* TYPE */
  s->bitk = 0;
  s->bitb = 0;
  s->read = s->write = s->window;
  if (s->checkfn != NULL)
    z->adler = s->check = (*s->checkfn)(0,NULL,0);
}
