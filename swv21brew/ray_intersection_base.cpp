/* ray_intersection_base.cpp - RayIntersectionBase */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x0102A7A8  (file offset 0x2A7A8)  swvRayIntersectionBase_Destroy ============================== */
/* GUESS: name. A routine Ghidra has no function for, and which swv21brew.c lacked until now
   (CreateHandWrittenFunctions.java makes it), slot +0x0 of the engine vtable 0x01002248: the destructor of
   the RayIntersection's base class (swv_types.h, RayIntersection; swvRayIntersection_New and
   swvPick_NewRecord store these tables between the root's and the RayIntersection's; its slot +0x4 is the
   pure virtual trap). A leaf: only the base tables stored back, 0x0100203C at +0 and 0x01001E5C at +4 (one
   `stm`). deleting is not read: this slot never frees the object. Evidence: 0x0102a7a8 - 0x0102a7bc (`stm
   r0, {r1, r2}`, `bx lr`; the literals 0x0102a7c0 / 0x0102a7c4). Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases with the other nine, the same. */
RayIntersectionBase::~RayIntersectionBase()
{
}

}   /* namespace swv */
