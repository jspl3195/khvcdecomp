/* zlib 1.1.4 inflate.c: zlib interface to inflate modules (Mark Adler).    From swv21brew.mod,
   reconstructed from its machine code: the banner of each function gives its address    (see
   ../README.md). zlib 1.1.4 (C) 1995-2002 Jean-loup Gailly and Mark Adler, the zlib licence (see
   zlib/README.md). */
#include "zutil.h"
#include "infblock.h"


/* ---- zlib's internal_state (inflate.c) ---------------------------------------------------
 * zlib 1.1.4's inflate state, 0x18 bytes (z_stream's state): mode (inflate_mode: METHOD 0, FLAG, DICT4,
 * DICT3, DICT2, DICT1, DICT0, BLOCKS 7, CHECK4, CHECK3, CHECK2, CHECK1, DONE 12, BAD 13), sub is zlib's
 * union (method: sub[0]; check: was sub[0], need sub[1]; marker: sub[0]), nowrap set for a raw stream
 * (no zlib header or Adler-32), the window bits and the blocks state. */
typedef struct internal_state {
    int32    mode;           /* +0x00 */
    uint32   sub[2];         /* +0x04 the submode's union */
    int32    nowrap;         /* +0x0c */
    uint32   wbits;          /* +0x10 log2(window size) (8..15) */
    inflate_blocks_state *blocks;   /* +0x14 */
} internal_state;

/* 0x01040054: was STRING_UNKNOWN_COMPRESSION_METHOD_OFFSET + pc */
static const char STRING_UNKNOWN_COMPRESSION_METHOD[] = "unknown compression method";
/* 0x01040070: was STRING_INVALID_WINDOW_SIZE_OFFSET + pc */
static const char STRING_INVALID_WINDOW_SIZE[] = "invalid window size";
/* 0x01040084: was STRING_INCORRECT_HEADER_CHECK_OFFSET + pc */
static const char STRING_INCORRECT_HEADER_CHECK[] = "incorrect header check";
/* 0x0104009C: was STRING_NEED_DICTIONARY_OFFSET + pc */
static const char STRING_NEED_DICTIONARY[] = "need dictionary";
/* 0x010400AC: was STRING_INCORRECT_DATA_CHECK_OFFSET + pc */
static const char STRING_INCORRECT_DATA_CHECK[] = "incorrect data check";
/* 0x0104004C: was STRING_1_DOT_1_DOT_4_OFFSET + pc */
static const char STRING_1_DOT_1_DOT_4_3[] = "1.1.4";

/* ==== 0x01026D84  (file offset 0x26D84)  inflate ===================================================== */
/* zlib 1.1.4's inflate(z, f) (inflate.c, Mark Adler): the stream-level state machine on z->state
   (METHOD 0, FLAG, DICT4 .. DICT0, BLOCKS 7, CHECK4 .. CHECK1, DONE 12, BAD 13): reads the zlib header
   (deflate method, window size against wbits, the FCHECK multiple of 31 and the preset-dictionary
   flag), runs inflate_blocks, and after the last block resets the blocks state (taking its Adler-32
   into check.was) and compares the trailer's Adler-32. f is the flush (Z_FINISH 4 turns Z_OK into
   Z_BUF_ERROR). Returns Z_OK (0) or Z_BUF_ERROR (-5) when the input runs out, Z_STREAM_END (1),
   Z_NEED_DICT (2, the dictionary's Adler-32 in z->adler), Z_DATA_ERROR (-3, with z->msg "unknown
   compression method", "invalid window size", "incorrect header check" or "incorrect data check", or
   from inflate_blocks), Z_STREAM_ERROR (-2) for a NULL z, state or next_in, a bad mode or DICT0 ("need
   dictionary"). The % 31 is the ARM runtime's division (swv_rt_udiv, the remainder). Called by libpng's
   png_read_row (0x010374dc) and png_read_finish_row (0x01036f6c) and the engine's swvInflater_Feed.
   Evidence: 0x01026d84 - 0x01027240 (the 14-way switch on z->state->mode, `cmp r1, #4` / `mvneq r0,
   #4`, `mov r0, #0x1f` / `bl swv_rt_udiv`, `bl inflate_blocks`, `bl inflate_blocks_reset`). */
int32 inflate(z_stream *z,int32 f)

{
  int32 r;
  uint32 b;
  internal_state *st;

  if (z == NULL || z->state == NULL || z->next_in == NULL)
    return -2;   /* Z_STREAM_ERROR */
  f = f == 4 ? -5 : 0;   /* Z_FINISH ? Z_BUF_ERROR : Z_OK */
  r = -5;   /* Z_BUF_ERROR */
  st = (internal_state *)z->state;
  while (1) {
    switch (st->mode) {
    case 0:   /* METHOD */
      /* NEEDBYTE */
      if (z->avail_in == 0)
        return r;
      r = f;
      if (((st->sub[0] = (z->avail_in--,z->total_in++,*z->next_in++)) & 0xf) != 8) {   /* Z_DEFLATED */
        st->mode = 13;   /* BAD */
        z->msg = (char *)STRING_UNKNOWN_COMPRESSION_METHOD;
        st->sub[0] = 5;   /* marker: can't try inflateSync */
        break;
      }
      if ((st->sub[0] >> 4) + 8 > st->wbits) {
        st->mode = 13;   /* BAD */
        z->msg = (char *)STRING_INVALID_WINDOW_SIZE;
        st->sub[0] = 5;   /* marker: can't try inflateSync */
        break;
      }
      st->mode = 1;   /* FLAG */
      /* falls through */
    case 1:   /* FLAG */
      if (z->avail_in == 0)
        return r;
      r = f;
      b = (z->avail_in--,z->total_in++,*z->next_in++);
      if (swv_rt_udiv(31,(st->sub[0] << 8) + b).high != 0) {   /* % 31 */
        st->mode = 13;   /* BAD */
        z->msg = (char *)STRING_INCORRECT_HEADER_CHECK;
        st->sub[0] = 5;   /* marker: can't try inflateSync */
        break;
      }
      if (!(b & 0x20)) {   /* PRESET_DICT */
        st->mode = 7;   /* BLOCKS */
        break;
      }
      st->mode = 2;   /* DICT4 */
      /* falls through */
    case 2:   /* DICT4 */
      if (z->avail_in == 0)
        return r;
      r = f;
      st->sub[1] = (uint32)(z->avail_in--,z->total_in++,*z->next_in++) << 24;
      st->mode = 3;   /* DICT3 */
      /* falls through */
    case 3:   /* DICT3 */
      if (z->avail_in == 0)
        return r;
      r = f;
      st->sub[1] += (uint32)(z->avail_in--,z->total_in++,*z->next_in++) << 16;
      st->mode = 4;   /* DICT2 */
      /* falls through */
    case 4:   /* DICT2 */
      if (z->avail_in == 0)
        return r;
      r = f;
      st->sub[1] += (uint32)(z->avail_in--,z->total_in++,*z->next_in++) << 8;
      st->mode = 5;   /* DICT1 */
      /* falls through */
    case 5:   /* DICT1 */
      if (z->avail_in == 0)
        return r;
      r = f;
      st->sub[1] += (uint32)(z->avail_in--,z->total_in++,*z->next_in++);
      z->adler = st->sub[1];
      st->mode = 6;   /* DICT0 */
      return 2;   /* Z_NEED_DICT */
    case 6:   /* DICT0 */
      st->mode = 13;   /* BAD */
      z->msg = (char *)STRING_NEED_DICTIONARY;
      st->sub[0] = 0;   /* marker: can try inflateSync */
      return -2;   /* Z_STREAM_ERROR */
    case 7:   /* BLOCKS */
      r = inflate_blocks(st->blocks,z,r);
      if (r == -3) {   /* Z_DATA_ERROR */
        st->mode = 13;   /* BAD */
        st->sub[0] = 0;   /* marker: can try inflateSync */
        break;
      }
      if (r == 0)
        r = f;
      if (r != 1)   /* Z_STREAM_END */
        return r;
      r = f;
      inflate_blocks_reset(st->blocks,z,&st->sub[0]);   /* check.was */
      if (st->nowrap) {
        st->mode = 12;   /* DONE */
        break;
      }
      st->mode = 8;   /* CHECK4 */
      /* falls through */
    case 8:   /* CHECK4 */
      if (z->avail_in == 0)
        return r;
      r = f;
      st->sub[1] = (uint32)(z->avail_in--,z->total_in++,*z->next_in++) << 24;
      st->mode = 9;   /* CHECK3 */
      /* falls through */
    case 9:   /* CHECK3 */
      if (z->avail_in == 0)
        return r;
      r = f;
      st->sub[1] += (uint32)(z->avail_in--,z->total_in++,*z->next_in++) << 16;
      st->mode = 10;   /* CHECK2 */
      /* falls through */
    case 10:   /* CHECK2 */
      if (z->avail_in == 0)
        return r;
      r = f;
      st->sub[1] += (uint32)(z->avail_in--,z->total_in++,*z->next_in++) << 8;
      st->mode = 11;   /* CHECK1 */
      /* falls through */
    case 11:   /* CHECK1 */
      if (z->avail_in == 0)
        return r;
      r = f;
      st->sub[1] += (uint32)(z->avail_in--,z->total_in++,*z->next_in++);
      if (st->sub[0] != st->sub[1]) {
        st->mode = 13;   /* BAD */
        z->msg = (char *)STRING_INCORRECT_DATA_CHECK;
        st->sub[0] = 5;   /* marker: can't try inflateSync */
        break;
      }
      st->mode = 12;   /* DONE */
      /* falls through */
    case 12:   /* DONE */
      return 1;   /* Z_STREAM_END */
    case 13:   /* BAD */
      return -3;   /* Z_DATA_ERROR */
    default:
      return -2;   /* Z_STREAM_ERROR */
    }
  }
}

/* ==== 0x01031034  (file offset 0x31034)  inflateEnd ================================================== */
/* zlib 1.1.4's inflateEnd(z) (inflate.c, Mark Adler): frees the blocks state (inflate_blocks_free) and
   the internal state (zfree) and clears z->state; Z_STREAM_ERROR (-2) when z, its state or zfree is
   NULL, else Z_OK (0) (Ghidra had made it void). Called by inflateInit2_ (on a bad window size or no
   blocks state), libpng's png_read_destroy (0x01036b48) and the engine's swvInflater_Close (twice).
   Evidence: 0x01031034 - 0x0103107c (`movs r4, r0` / `ldrne [r4, #0x1c]` / `ldrne [r4, #0x24]` / `mvneq
   r0, #1`, `blne inflate_blocks_free`, `blx r2` zfree, `str r0, [r4, #0x1c]` of 0). */
int32 inflateEnd(z_stream *z)

{
  if (z == NULL || z->state == NULL || z->zfree == NULL)
    return -2;   /* Z_STREAM_ERROR */
  if (((internal_state *)z->state)->blocks != NULL)
    inflate_blocks_free(((internal_state *)z->state)->blocks,z);
  (*z->zfree)(z->opaque,z->state);   /* ZFREE(z, z->state) */
  z->state = NULL;
  return 0;   /* Z_OK */
}

/* ==== 0x01031080  (file offset 0x31080)  inflateInit2_ =============================================== */
/* zlib 1.1.4's inflateInit2_(z, w, version, stream_size) (inflate.c, Mark Adler), reached only by
   inflateInit_'s tail jump (Ghidra read it as inflateInit_'s code): Z_VERSION_ERROR (-6) unless
   version[0] is zlib's own ZLIB_VERSION's ("1.1.4", 0x0104004C) and stream_size is sizeof(z_stream)
   (0x38); Z_STREAM_ERROR (-2) for a NULL z; clears msg, defaults zalloc / zfree to zcalloc / zcfree
   (zcalloc / zcfree, the engine's allocator) with opaque NULL, allocates the internal state
   (0x18 bytes; Z_MEM_ERROR -4 without), takes a negative w as a raw stream (nowrap), rejects w outside
   8..15 (inflateEnd, Z_STREAM_ERROR), makes the blocks state with inflate_blocks_new (adler32 as the
   check unless nowrap, a 1 << w window; inflateEnd and Z_MEM_ERROR without) and resets with
   inflateReset; Z_OK (0). Evidence: 0x01031080 - 0x010311b0 (`ldrb r0, [r2]` / `ldrb r1, [r1]` / `cmpeq
   r3, #0x38` / `mvn r0, #5`, `mov r2, #0x18` / `blx r3`, `rsblt r5, r5, #0`, `cmp r5, #8` / `cmp r5,
   #0xf`, `lsl r2, r0, r5` / `bl inflate_blocks_new`, `bl inflateEnd` twice, `bl inflateReset`; its
   literals 0x010311b4 - 0x010311c0). */
int32 inflateInit2_(z_stream *z,int32 w,const char *version,int32 stream_size)

{
  internal_state *st;

  if (version == NULL || version[0] != STRING_1_DOT_1_DOT_4_3[0] ||
      stream_size != sizeof(z_stream))
    return -6;   /* Z_VERSION_ERROR */

  /* initialize state */
  if (z == NULL)
    return -2;   /* Z_STREAM_ERROR */
  z->msg = NULL;
  if (z->zalloc == NULL) {
    /* zcalloc */
    z->zalloc = (void *(*)(void *,uint32,uint32))zcalloc;
    z->opaque = NULL;
  }
  if (z->zfree == NULL)   /* zcfree */
    z->zfree = (void (*)(void *,void *))zcfree;
  if ((z->state = (*z->zalloc)(z->opaque,1,sizeof(internal_state))) == NULL)
    return -4;   /* Z_MEM_ERROR */
  st = (internal_state *)z->state;
  st->blocks = NULL;

  /* handle undocumented nowrap option (no zlib header or check) */
  st->nowrap = 0;
  if (w < 0) {
    w = -w;
    st->nowrap = 1;
  }

  /* set window size */
  if (w < 8 || w > 15) {
    inflateEnd(z);
    return -2;   /* Z_STREAM_ERROR */
  }
  st->wbits = (uint32)w;

  /* create inflate_blocks state */
  if ((st->blocks = inflate_blocks_new(z,st->nowrap ? NULL : (uint32 (*)(uint32,const uint8 *,uint32))
                                       (uint32)adler32,(uint32)1 << w)) == NULL) {
    inflateEnd(z);
    return -4;   /* Z_MEM_ERROR */
  }

  /* reset state */
  inflateReset(z);
  return 0;   /* Z_OK */
}

/* ==== 0x010311C4  (file offset 0x311C4)  inflateInit_ ================================================ */
/* zlib 1.1.4's inflateInit_(z, version, stream_size) (inflate.c, Mark Adler): inflateInit2_(z,
   DEF_WBITS 15, version, stream_size), the binary's tail jump (`b 0x01031080`). Called by libpng's
   png_create_read_struct (0x0103586c) and the engine's swvInflater_Open, both with "1.1.4" (0x0103FAF0 /
   0x0103FA60) and 0x38. Evidence: 0x010311c4 - 0x010311d0 (`mov r3, r2` / `mov r2, r1` / `mov r1, #0xf`
   / `b 0x01031080`). */
int32 inflateInit_(z_stream *z,const char *version,int32 stream_size)

{
  /* a tail jump (b) to inflateInit2_ */
  return inflateInit2_(z,15,version,stream_size);
}

/* ==== 0x010311D4  (file offset 0x311D4)  inflateReset ================================================ */
/* zlib 1.1.4's inflateReset(z) (inflate.c, Mark Adler): Z_STREAM_ERROR (-2) for a NULL z or state; else
   clears total_in / total_out and msg, sets mode BLOCKS (7) for a raw stream (nowrap) or METHOD (0),
   resets the blocks state (inflate_blocks_reset(blocks, z, NULL)) and returns Z_OK (0). Called by
   inflateInit2_ and libpng's png_read_finish_row (0x01036f6c). Evidence: 0x010311d4 - 0x01031220 (`str`
   of 0 to +0x14, +8, +0x18, `ldr [r1, #0xc]` / `movne r2, #7`, `mov r2, #0` / `bl
   inflate_blocks_reset`). */
int32 inflateReset(z_stream *z)

{
  if (z == NULL || z->state == NULL)
    return -2;   /* Z_STREAM_ERROR */
  z->total_in = z->total_out = 0;
  z->msg = NULL;
  /* BLOCKS : METHOD */
  ((internal_state *)z->state)->mode = ((internal_state *)z->state)->nowrap ? 7 : 0;
  inflate_blocks_reset(((internal_state *)z->state)->blocks,z,NULL);
  return 0;   /* Z_OK */
}
