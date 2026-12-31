/* random.cpp - Random */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x010181B4  (file offset 0x181B4)  swvRandom_Next ============================================== */
/* GUESS: name. The next 16-bit random number of the generator generator (a 0xc-byte engine object,
   swvRandom_Construct: +0 its vtable, +4 the seed, +8 the state): state = state * 1664525 + 1013904223
   (mod 2^32), stored back; returns its low 16 bits. The multiplier and increment are the quick generator
   of Numerical Recipes in C, 2nd ed., ch. 7.1 (ranqd1). The procedural Image2D (swv_types.h, Image2D) has
   one at +0x48, seeded 0x31417926 by its constructor swvProceduralImage_Construct;
   swvProceduralImage_Generate resets the state from the seed (+0x4c to +0x50) before each fill, so an
   image always gets the same noise, and takes three numbers a point (less their mean) as the colour
   jitter. Evidence: 0x010181b4 - 0x010181d4 (`ldr r1, [r0, #8]`, `mul r1, r2, r1` / `add r1, r1, r2` with
   the words at 0x010181d8 / 0x010181dc, `str r1, [r0, #8]`, `lsl r0, r1, #0x10` / `lsr r0, r0, #0x10`). */
uint32 Random::next()
{
  uint32 state = 0x0019660d * field_08 + 0x3c6ef35f;

  field_08 = state;
  return state & 0xffff;
}

/* ==== 0x0102885C  (file offset 0x2885C)  swvRandom_Construct ========================================= */
/* GUESS: name. The procedural image's random generator constructor (swvProceduralImage_Construct calls it
   on the image's +0x48; destructor swvRandom_Destroy): when generator is NULL a new 0xc-byte one is
   allocated (helper_malloc); then its table 0x0100220C at +0, +4 (the seed, which
   swvProceduralImage_Construct then sets) and +8 (the state, swvRandom_Next) 0. Returns the generator,
   NULL when the allocation failed (r0; the caller does not read it). Evidence: 0x0102885c - 0x01028890
   (`cmp r0, #0` / `bne`, `mov r0, #0xc` / `bl 0x0102cbf8` / `cmp r0, #0` / `beq`, `str r1, [r0]`, `str r1,
   [r0, #4]` / `str r1, [r0, #8]`, `pop {r3, pc}` with r0). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases, the same. */
Random::Random()   /* 0xc bytes */
{
  if (this != NULL) {
    field_04 = 0;
    field_08 = 0;
  }
}

/* ==== 0x0102A6D8  (file offset 0x2A6D8)  swvRandom_Destroy =========================================== */
/* GUESS: name. The destructor of the procedural image's random generator (slot +0 of its table 0x0100220C;
   the ProceduralImage's +0x48, its seed at +4, its state at +8; swvRandom_Construct makes it): nothing to
   clean up, the table stored back and, when deleting is set, the generator freed (helper_free's third
   entry, 0x01029910; a tail jump at 0x0102a6e8). swvProceduralImage_Destroy calls it with 0. Evidence:
   0x0102a6d8 - 0x0102a6ec (`ldr r2, [pc, #0x10]` / `add r2, pc, r2` / `str r2, [r0]`, `cmp r1, #0` / `bne
   0x01029910` / `bx lr`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000
   cases, the same. */
Random::~Random()
{
}

}   /* namespace swv */
