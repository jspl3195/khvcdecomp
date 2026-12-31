/* procedural_image_entry.cpp - ProceduralImageEntry */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x0102C2E8  (file offset 0x2C2E8)  swvProceduralImageEntry_Destroy ============================= */
/* GUESS: name. A routine Ghidra has no function for, and which swv21brew.c lacked until now
   (CreateHandWrittenFunctions.java makes it), reached only by address: the element destructor
   swvProceduralImage_Destroy hands swv_vec_dtor for the procedural image's four 12-byte entries (+0x160 ..
   +0x184; swv_Vec3ConstructZero zeroes one). An entry has nothing to clean up: it is freed when deleting
   is set (helper_free's third entry, 0x01029910; a tail jump at 0x0102c2ec), as swv_Matrix4Destroy.
   Evidence: 0x0102c2e8 - 0x0102c2f0 (`cmp r1, #0` / `bne 0x01029910` / `bx lr`). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,000 cases with the other nine, the same. */
ProceduralImageEntry::~ProceduralImageEntry()
{
}

}   /* namespace swv */
