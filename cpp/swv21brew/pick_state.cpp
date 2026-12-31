/* pick_state.cpp - PickState */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x0100F7B0  (file offset 0x0F7B0)  swvPickState_Get ============================================ */
/* GUESS: name. The engine's pick state (swvPickState_Destroy describes it), made the first time
   (swvPickState_Create when the engine state's +0x2c is NULL) and returned, the engine state reloaded
   (swv_EngineState) after. Evidence: 0x0100f7b0 - 0x0100f7cc (`bl 0x0102ecec` / `ldr r0, [r0, #0x2c]` /
   `cmp r0, #0` / `bleq 0x010126d0`, `bl 0x0102ecec` / `ldr r0, [r0, #0x2c]`). Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases with the other two of its round, the same. */
PickState *PickState::get()
{
  if (swv::engineState()->pickState == NULL)
    PickState::create();
  return swv::engineState()->pickState;
}

/* ==== 0x010126D0  (file offset 0x126D0)  swvPickState_Create ========================================= */
/* GUESS: name. Makes the engine's pick state (swvPickState_Destroy describes it; 0x3c bytes) and keeps it
   in the engine state (swv_EngineState) +0x2c; swvPickState_Get calls it the first time. swv_New_2(0x3c)
   (r1 0, which it does not read); when that gives an object, its tables stored as the inlined constructors
   chain them: the root table 0x0100203C, then the pick state's 0x01001E58 at +0 and its segment stack's
   0x010025FC at +4; the stack's array at +8 (0x01001EAC, the base array, then the ray segment array
   0x010025E8 over it) with its items, count and capacity 0; the current ray segment at +0x18 constructed
   (swvRaySegment_Construct). The pointer, NULL too, is stored either way. Evidence: 0x010126d0 -
   0x01012740 (`mov r1, #0` / `mov r0, #0x3c` / `bl 0x0102cbe0` / `movs r4, r0` / `beq`, `str r0, [r4]`,
   `stm r4, {r0, r1}`, `str r1, [r4, #8]` twice, the three zero stores, `add r0, r4, #0x18` / `bl
   0x01029878`, `bl 0x0102ecec` / `str r4, [r0, #0x2c]`). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases with the other two of its round, the same. */
void PickState::create()
{
  PickState *state = new PickState;

  swv::engineState()->pickState = state;
}

/* ==== 0x01029AC0  (file offset 0x29AC0)  swvPickState_Destroy ======================================== */
/* GUESS: name. The pick state's destructor (slot +0x0 of its engine vtable 0x01001E58; Ghidra has the
   function). The pick state: 0x3c bytes, made once by swvPickState_Create and kept in the engine globals
   (swv_EngineState) +0x2c; swvPickState_Get hands it to the pick calls (+0x30 the camera, +0x38 the
   scope). At +4 an embedded segment stack (vtable 0x010025FC, slot +0 swvRaySegmentStack_Destroy) whose
   own +4 is an engine dynamic array of 0x18-byte ray segments (pick +8: vtable 0x010025E8, slot +0
   swvRaySegmentArray_Destroy; items +0xc, count +0x10, capacity +0x14); at +0x18 the current ray segment
   (swvRaySegment_Construct zeroes it). Destroys the segment at +0x18 (swvRaySegment_Destroy, deleting 0);
   tears the stack's array down inline (its vtable stored, swv_vec_delete with the element size 0x18 and
   swvRaySegment_Destroy on the items and, when the count is -1, swvArray_Reserve's move under way, on the
   new buffer at +0x14); then the root table 0x0100203C at +8, +4 and +0 (its own vtable is not stored
   first) and, when deleting is set, the pick state freed (helper_free's second entry, 0x0102990c; a tail
   jump at 0x01029b44, which Ghidra took in). Evidence: 0x01029ac0 - 0x01029b48 (`add r0, r0, #0x18` / `mov
   r1, #0` / `bl 0x0102c584`, `str r0, [r5, #8]`, `mov r1, #0x18` / `ldr r0, [r5, #0xc]` / `bl 0x01000474`,
   `cmn r0, #1` and the same call under eq on +0x14, `str r0, [r4]` / `str r0, [r6]` / `str r0, [r5]`, `cmp
   r8, #0` / `bne 0x0102990c`; the literal 0x01029b50 is swvRaySegment_Destroy's PC-relative offset, not an
   integer). Verified against the binary under emulation (unicorn, callees stubbed): 2,500 cases with the
   other five, the same. */
PickState::~PickState()
{
  segment.~RaySegment();
  delete[] ((RaySegment *)segments.segments.items);
  if (segments.segments.count == -1)
    delete[] ((RaySegment *)segments.segments.capacity);
}

/* ==== 0x010126D0  (file offset 0x126D0)  swvPickState_Construct ========================================= */
/* The constructor of PickState: inlined by the compiler into swvPickState_Create (0x010126D0), the 0x3c bytes it allocates;
   written out here as the class constructor the C++ needs (the factory calls it). */
PickState::PickState()
{
  segments.segments.items = 0;
  segments.segments.count = 0;
  segments.segments.capacity = 0;
}


}   /* namespace swv */
