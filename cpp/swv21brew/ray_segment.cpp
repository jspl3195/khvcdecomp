/* ray_segment.cpp - RaySegment */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01029878  (file offset 0x29878)  swvRaySegment_Construct ===================================== */
/* GUESS: name. The constructor of the 24-byte ray segments (two x, y, z vectors; swvRaySegment_Destroy is
   the destructor): swvRaySegmentArray_Allocate hands it to swv_vec_new, and swvPickState_Create constructs
   the segment of its new object (+0x18) directly. With segment NULL a new one is allocated
   (helper_malloc(0x18); NULL returned when that fails); its six words zeroed and segment returned. Ghidra
   had made it void. Evidence: `cmp r0, #0` / `bne`, `mov r0, #0x18` / `bl 0x0102cbf8` / `cmp r0, #0` /
   `beq` the return, the six `str r2` with r2 0, r0 kept: 0x01029878 - 0x010298b0. Verified against the
   binary under emulation (unicorn, callees stubbed): 5,000 cases with the other nine of its round, the
   same. */
RaySegment::RaySegment()   /* 0x18 bytes */
{
  int32 i;

  for (i = 0; i < 6; i++)
    ((uint32 *)this)[i] = 0;
}

/* ==== 0x0102C584  (file offset 0x2C584)  swvRaySegment_Destroy ======================================= */
/* GUESS: name. The destructor of a ray segment (24 bytes: two points, six words; the constructor
   swvRaySegment_Construct zeroes them, swv_Vec3PairCopy copies one, swvRaySegmentArray_Move moves an array
   of them), the element of the pick state's segment stack (+8, engine vtable 0x010025E8: items +0xc, count
   +0x10, capacity +0x14; swvPicker_PushSegment pushes, swvPicker_PopSegment pops) and its current segment
   (+0x18): nothing to clean up, it only frees the segment when deleting is set (helper_free's third entry,
   0x01029910, a tail jump at 0x0102c588). r0 at the end is the segment, which nobody reads. Reached by
   address through swv_vec_delete from swvRaySegmentArray_Free (vtable 0x010025E8 +0x10),
   swvRaySegmentArray_Destroy (0x010025E8 +0x0) and swvRaySegmentStack_Destroy (0x010025FC +0x0); called
   once directly, with deleting 0, by swvPickState_Destroy (the pick state's destructor) on the current
   segment (a no-op the compiler kept). Ghidra read the jump to helper_free as a jump table and lost the
   argument. The same three instructions as swvSkinBoneEntry_Destroy, which follows. Evidence: 0x0102c584 -
   0x0102c58c (`cmp r1, #0` / `bne 0x01029910` / `bx lr`). Verified against the binary under emulation
   (unicorn, helper_free stubbed): 1,000 cases, the same. */
RaySegment::~RaySegment()
{
}

}   /* namespace swv */
