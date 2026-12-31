/* inflater.cpp - Inflater */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x010395B4  (file offset 0x395B4)  swvInflater_Feed ============================================ */
/* GUESS: name. Inflates length bytes at data through the engine's inflater *pInflater (made by
   swvInflater_Open, tagged "ZLIB"): the input given to its z_stream, then rounds of zlib's inflate
   (Z_SYNC_FLUSH 2) into the inflater's 0x400-byte output buffer, each round's output handed to the sink
   (swvSink_Write(sink, count, buffer), under a try frame; 0 when the sink fails), while the buffer comes
   back full and inflate says Z_OK. Returns 1 on success: inflate Z_OK with room left over, Z_STREAM_END
   (1), or Z_BUF_ERROR (-5) with nothing produced in the last round (the input used up); 0 for another
   inflate error, a failed sink, no inflater or an inflater without the tag. Evidence: 0x010395b4 -
   0x01039668 (`cmp r2, #0` / `ldrne r6, [r2]` / `cmpne r6, #0`, `ldr r2, [r6]` / `cmp r2, r3` the tag,
   `stm r4, {r0, r1}`, `str r8, [r4, #0xc]` / `str sb, [r4, #0x10]` (0x400), `mov r1, #2` / `bl
   inflate`, `rsbs r1, r0, #0x400` / `beq`, `bl swvSink_Write`, `cmp r7, #1`, `cmn r7, #5` / `ldreq r0,
   [r4, #0x10]` / `cmpeq r0, #0x400`, `mov r5, #1`). swvSectionZlib_Feed calls it. Verified with
   swvInflater_Open, swvInflater_Close and the thunk against the binary under emulation (unicorn; the
   rewritten zlib 1.1.4 on the host, the sink stubbed): 3,000 zlib streams, whole, split, cut short,
   damaged or with trailing bytes, some sinks failing, wrong tags and NULL pointers, 18,450 calls, every
   allocation, free, sink call (count and the bytes' CRC) and result the same, 0 mismatches. */
uint32 Inflater::feed(uint32 length, Inflater **pInflater) const
{
  Inflater *inflater;
  z_stream *theStream;
  int32 err;
  uint32 produced;
  uint32 fed = 0;

  if (pInflater != NULL && (inflater = *pInflater) != NULL && inflater->tag == FOUR_CHARACTER_TAG_ZLIB) {
    theStream = inflater->stream;
    fed = 1;
    theStream->next_in = (uint8 *)this;
    theStream->avail_in = length;
    do {
      theStream->next_out = inflater->output;
      theStream->avail_out = 0x400;
      err = inflate(theStream, 2);   /* Z_SYNC_FLUSH */
      produced = 0x400 - theStream->avail_out;
      if (produced != 0)
        fed = swv::sinkWrite((Loader *)inflater->sink, produced, (const VertexBuffer *)inflater->output);
    } while (fed != 0 && err == 0 && theStream->avail_out == 0);
    if (fed != 0 && err != 0 && err != 1 && (err != -5 || theStream->avail_out != 0x400))
      fed = 0;   /* not Z_OK, Z_STREAM_END or a Z_BUF_ERROR with nothing left to do */
  }
  return fed;
}

/* ==== 0x01039670  (file offset 0x39670)  swvInflater_Close =========================================== */
/* GUESS: name. Tears down the engine's inflater *pInflater: for one tagged "ZLIB", zlib's inflateEnd on
   its z_stream and the stream freed; then the inflater freed and *pInflater cleared. Returns 1 when
   inflateEnd said Z_OK, else 0 (0 also with no inflater, or one without the tag, which is only freed).
   Evidence: 0x01039670 - 0x010396c4 (`movs r5, r0` / `ldrne r4, [r5]` / `cmpne r4, #0`, `ldr r0, [r4]`
   / `cmp r0, r1` the tag, `bl inflateEnd` / `cmp r0, #0` / `moveq r6, #1`, the two `bl helper_free`,
   `str r0, [r5]` with 0). Its thunk thunk_swvInflater_Close (0x010395b0) is what the zlib section reader
   calls; swvSectionZlib_Destroy calls both, the second finding nothing. Verified with swvInflater_Feed
   (see there). */
uint32 Inflater::close(Inflater **pInflater)
{
  Inflater *inflater;
  uint32 closed = 0;

  if (pInflater != NULL && (inflater = *pInflater) != NULL) {
    if (inflater->tag == FOUR_CHARACTER_TAG_ZLIB) {
      if (inflateEnd(inflater->stream) == 0)
        closed = 1;
      operator delete(inflater->stream);
    }
    operator delete(inflater);
    *pInflater = NULL;
  }
  return closed;
}

/* ==== 0x010396CC  (file offset 0x396CC)  swvInflater_Open ============================================ */
/* GUESS: name. Makes the engine's inflater for a stream of the given kind into *pInflater (NULL first):
   only tag "ZLIB" is known; the 1036-byte SwvInflater (helper_malloc) gets the tag, the sink its output
   goes to and a cleared 0x400-byte output buffer, then its 0x38-byte z_stream (helper_malloc) with
   next_in, avail_in, zalloc, zfree and opaque cleared (so inflateInit2_ installs zcalloc / zcfree) is
   opened by zlib's inflateInit_ ("1.1.4", sizeof z_stream). Returns 1 when inflateInit_ says Z_OK, else
   0; the inflater stays in *pInflater on a later failure, for the caller to close. Evidence: 0x010396cc
   - 0x0103975c (`str r7, [r2]`, `cmp r0, r8` the tag, `ldr r0` 1036 / `bl helper_malloc`, `str r4,
   [r6]` / `stm r4, {r8, sb}`, `mov r2, #0x400` / `bl thunk_swv_memset`, `mov r0, #0x38` / `bl
   helper_malloc` / `str r0, [r4, #8]`, the five `str r7` (+0, +4, +0x20, +0x24, +0x28), `add r1, pc,
   r1` "1.1.4" / `mov r2, #0x38` / `bl inflateInit_`, `moveq r5, #1`). swvSectionZlib_Init calls it.
   Verified with swvInflater_Feed (see there). */
uint32 Inflater::open(uint32 tag, Loader *sink, Inflater **pInflater)
{
  Inflater *inflater;
  z_stream *theStream;
  uint32 opened = 0;

  *pInflater = NULL;
  if (tag == FOUR_CHARACTER_TAG_ZLIB &&
      (inflater = (Inflater *)operator new(1036)) != NULL) {
    *pInflater = inflater;
    inflater->tag = tag;
    inflater->sink = (void *)sink;
    memset(inflater->output, 0, 0x400);
    theStream = (z_stream *)operator new(0x38);
    inflater->stream = theStream;
    if (theStream != NULL) {
      theStream->next_in = NULL;
      theStream->avail_in = 0;
      theStream->zalloc = NULL;
      theStream->zfree = NULL;
      theStream->opaque = NULL;
      if (inflateInit_(theStream, STRING_1_DOT_1_DOT_4, 0x38) == 0)
        opened = 1;
    }
  }
  return opened;
}

}   /* namespace swv */
