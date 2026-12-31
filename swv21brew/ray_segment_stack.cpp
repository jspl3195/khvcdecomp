/* ray_segment_stack.cpp - RaySegmentStack */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x0102BD4C  (file offset 0x2BD4C)  swvRaySegmentStack_Destroy ================================== */
/* GUESS: name. A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached
   only through slot +0x0 of the engine vtable 0x010025FC (its only slot): the destructor of the pick
   state's stack of ray segments (pick state +4; made by swvPickState_Create; swvPickState_Destroy tears it
   down inline). Its own vtable is not stored again; its array (+4: vtable 0x010025E8,
   swvRaySegmentArray_Destroy's body) torn down inline: its vtable, the segments destroyed (swv_vec_delete
   with 0x18 and swvRaySegment_Destroy, deleting 0) on the items (+8) and, when the count (+0xc) is -1, on
   the new buffer (+0x10); then the root table 0x0100203C at +4 and +0 and, when deleting is set, the stack
   freed (helper_free's second entry, 0x0102990c; a tail jump at 0x0102bdbc). Evidence: 0x0102bd4c -
   0x0102bdc0 (`add r4, r0, #4`, `str r0, [r4]`, `mov r1, #0x18` / `ldr r0, [r4, #4]` / `bl 0x01000474`,
   `cmn r0, #1` and the same call under eq, `str r0, [r4]` / `str r0, [r5]`, `cmp r7, #0` / `bne
   0x0102990c`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with
   the other nine, the same. */
RaySegmentStack::~RaySegmentStack()
{
}

}   /* namespace swv */
