/* cleanup_stack.cpp - CleanupStack */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01005028  (file offset 0x05028)  swvCleanupStack_Unwind ====================================== */
/* GUESS: name. Frees what the cleanup stack stack's current level holds, when the stack is ready (+0x18;
   swvCleanupStack_Enter clears it while it grows the stack) and a level is open (+0x14 the depth): a
   level with no frame is closed (depth - 1); a frame not open (+0x14 0) is destroyed
   (swvCleanupFrame_Destroy, deleting), its slot cleared and the level closed; an open frame has every
   object it holds destroyed (swvCleanupFrame_DestroyAll) and stays. The stack is then ready (+0x18 = 1).
   Called by swvCleanupStack_Leave and by swvErrorFrame_Throw for a frame not armed. Evidence: 0x01005028
   - 0x010050a8 (`ldr r0, [r0, #0x18]` / `cmp r0, #0` / `ldrne r0, [r4, #0x14]` / `cmpne r0, #0` / `ble`,
   `streq r1, [r4, #0x14]` with depth - 1, `ldr r1, [r0, #0x14]` / `bne` to `bl 0x010050ac`, `mov r1, #1`
   / `bl 0x0102b4c4`, the slot and depth reloaded, `str r0, [r4, #0x18]` with 1). */
void CleanupStack::unwind()
{
  int32 depth;
  CleanupFrame *frame;

  if (field_18 != 0 && field_14 > 0) {
    depth = field_14;
    frame = (((CleanupFrame * *)field_04.items))[depth - 1];
    if (frame == NULL)
      field_14 = depth - 1;
    else if (frame->field_14 == 0) {
      delete frame;
      (((CleanupFrame * *)field_04.items))[field_14 - 1] = NULL;
      field_14 = field_14 - 1;
    }
    else
      frame->destroyAll();
  }
  field_18 = 1;
}

/* ==== 0x0101303C  (file offset 0x1303C)  swvCleanupStack_Create ====================================== */
/* GUESS: name. Makes the engine's cleanup stack (swv_types.h, the cleanup stack and the error frames) and
   stores it at the engine state's (swv_GetGlobal00) +0x10, where swv_CleanupStack reads it: 0x1c bytes
   (helper_malloc), the engine vtable 0x010024D8 (slot +0 swvCleanupStack_Destroy), at +4 an engine dynamic
   array of frames (first the base vtable 0x01001EAC, then 0x010025D4; +8 the items, +0xc the count, +0x10
   the capacity, all 0) and the depth (+0x14) 0. Nothing without an engine state. Returns the stack (NULL
   without an engine state or memory); swvEngineState_InitErrorHandling tests it (Ghidra had made it void).
   Evidence: 0x0101303c - 0x0101309c (`bl 0x0102f464` / `cmp r0, #0` / `popeq` with r0 0, `add r4, r0,
   #0x10`, `mov r0, #0x1c` / `bl 0x0102cbfc`, `stm r0, {r1, r2}`, the zero stores, `str r3, [r0, #4]`, `str
   r0, [r4]` with r0 left the result). */
CleanupStack *CleanupStack::create()
{
  EngineState *engine = swv_GetGlobal00();
  CleanupStack *stack = NULL;

  if (engine != NULL) {
    stack = new (swv::nothrow) CleanupStack;
    engine->cleanupStack = stack;
  }
  return (CleanupStack *)stack;
}

/* ==== 0x0101715C  (file offset 0x1715C)  swvCleanupStack_Pop ========================================= */
/* GUESS: name. Pops the last object off the cleanup stack stack (swv_types.h, the cleanup stack and the
   error frames), its caller having stored it: swvCleanupFrame_Pop on the current level's frame (+8 the
   frames, +0x14 the depth) and object (a tail jump; Ghidra took swvCleanupFrame_Pop in). object is passed
   on but not read (the last slot goes, whichever object it holds). swvCleanupStack_Push is the push.
   Evidence: 0x0101715c - 0x01017170 (`ldr r2, [r0, #0x14]`, `ldr r0, [r0, #8]`, `sub r2, r2, #1`, `ldr
   r0, [r0]` at r2 * 4, `b 0x010171b8` with r1 unchanged). */
void CleanupStack::pop(RootObject *object)
{
  ((CleanupFrame *)((((CleanupFrame * *)field_04.items))[field_14 - 1]))->pop(object);
}

/* ==== 0x01017174  (file offset 0x17174)  swvCleanupStack_Leave ======================================= */
/* GUESS: name. Leaves the cleanup stack stack's current level, the one swvCleanupStack_Enter opened:
   swvCleanupStack_Unwind (what it still holds destroyed), then the depth (+0x14) less one. Called by
   swv_TryPop and by swvErrorFrame_Throw for an armed frame. Evidence: 0x01017174 - 0x0101718c (`mov r4,
   r0` / `bl 0x01005028`, `ldr r0, [r4, #0x14]` / `sub r0, r0, #1` / `str`). */
void CleanupStack::leave()
{
  unwind();
  field_14 = field_14 - 1;
}

/* ==== 0x0101807C  (file offset 0x1807C)  swvCleanupStack_Push ======================================== */
/* GUESS: name. Pushes object, just made, on the cleanup stack stack (swv_types.h, the cleanup stack and
   the error frames), so that an error thrown before its caller stores it destroys it:
   swvCleanupFrame_Push on the current level's frame (+8 the frames, +0x14 the depth) and object (a tail
   jump; Ghidra took swvCleanupFrame_Push in). swv_CleanupPop / swvCleanupStack_Pop take it off again.
   Evidence: 0x0101807c - 0x01018090 (`ldr r2, [r0, #0x14]`, `ldr r0, [r0, #8]`, `sub r2, r2, #1`, `ldr
   r0, [r0]` at r2 * 4, `b 0x01018188` with r1 unchanged). */
void CleanupStack::push(RootObject *object)
{
  ((CleanupFrame *)((((CleanupFrame * *)field_04.items))[field_14 - 1]))->push(object);
}

/* ==== 0x01018094  (file offset 0x18094)  swvCleanupStack_Enter ======================================= */
/* GUESS: name. Enters a new level of the cleanup stack stack, for swv_TryArm: the stack not ready
   (+0x18 = 0) meanwhile; when every frame is in use (the frame count +0xc equal to the depth +0x14) a
   new one is added: an empty slot appended to the frame array (+4; grown first when full: its engine
   vtable +4, with the new capacity from swv_GrowCapacity(count + 1, capacity) and the count), then a new
   frame (swv_New(0x18), swvCleanupFrame_Construct when not NULL, swv_CheckNotNull) stored in it. Then
   the depth one more, the stack ready (+0x18 = 1), and the new level's frame opened
   (swvCleanupFrame_Open; a tail jump that Ghidra took in). Ghidra had dropped the swv_GrowCapacity and
   swvCleanupFrame_Construct arguments. Evidence: 0x01018094 - 0x0101816c (`str r0, [r4, #0x18]` with 0,
   `cmp r0, r1` with +0xc / +0x14, `add r5, r4, #4`, `bl 0x0102df78` with r1 the capacity, `blx r3` with
   r2 the count, `str r1, [r0]` the 0 from `[sp]`, `mov r0, #0x18` / `bl 0x0102cc00`, `blne 0x01029208`,
   `bl 0x01013bb4`, `str r5, [r0]` at count - 1, the depth stored + 1, `str r1, [r4, #0x18]` with 1, `b
   0x010125bc` with the frame at the new depth - 1). */
void CleanupStack::enter()
{
  CleanupFrameArray *frames = &field_04;
  int32 count;
  int32 capacity;
  int32 depth;
  CleanupFrame *frame;

  field_18 = 0;
  if (field_04.count == field_14) {
    count = field_04.count;
    if (count == field_04.capacity) {
      capacity = swv::growCapacity(count + 1, field_04.capacity);
      /* engine virtual call, slot +0x4: the frame array's grow (GUESS; as in swvArray_SetCount), r1 the
         new capacity, r2 the count */
      frames->reserve(capacity, frames->count);
    }
    count = frames->count;
    frames->count = count + 1;
    ((uint32 *)frames->items)[count] = 0;
    frame = (CleanupFrame *)(operator new(0x18));
    if (frame != NULL)
      new (frame) CleanupFrame();
    swv::checkNotNull((int32)frame);
    (((CleanupFrame * *)field_04.items))[field_04.count - 1] = frame;
  }
  depth = field_14 + 1;
  field_14 = depth;
  field_18 = 1;
  ((CleanupFrame *)((((CleanupFrame * *)field_04.items))[depth - 1]))->open();
}

/* ==== 0x0102B428  (file offset 0x2B428)  swvCleanupStack_Destroy ===================================== */
/* A routine Ghidra has no function for, reached only through the engine vtable at 0x010024D8 +0x0;
   written from its disassembly (0x0102b428 - 0x0102b4b4). GUESS: name. The cleanup stack's destructor
   (swvCleanupStack_Create): its class's vtable; each non-NULL frame of its frame array (+4: +8 the items,
   +0xc the count) destroyed (swvCleanupFrame_Destroy, deleting); that array's destructor inlined: its
   vtable 0x010025D4, the items freed and, when +0xc is -1, the buffer at +0x10 (as the other engine
   arrays' destructors), then the base engine vtable 0x0100203C; when deleting is set the stack is freed
   (helper_free's third entry, 0x01029910; a tail jump). Evidence: `str r0, [r5]`, the loop to `cmp r0,
   r4` / `bgt` with `blne 0x0102b4c4` and r1 1, `str r0, [r5, #4]`, `bl 0x01029908` twice (`cmn r0, #1`),
   `str r0, [r4]`, `cmp r6, #0` / `bne 0x01029910`. */
CleanupStack::~CleanupStack()
{

  CleanupFrame *frame;
  int32 i;

  for (i = 0; i < field_04.count; i++) {
    frame = (((CleanupFrame * *)field_04.items))[i];
    if (frame != NULL)
      delete frame;
  }
}

/* ==== 0x0101303C  (file offset 0x1303C)  swvCleanupStack_Construct ====================================== */
/* The constructor of CleanupStack: inlined by the compiler into swvCleanupStack_Create (0x0101303C), the 0x1c bytes it allocates;
   written out here as the class constructor the C++ needs (the factory calls it). */
CleanupStack::CleanupStack()
{
  field_04.items = 0;
  field_04.count = 0;
  field_04.capacity = 0;
  field_14 = 0;
}


}   /* namespace swv */
