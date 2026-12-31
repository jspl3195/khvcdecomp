/* cleanup_frame.cpp - CleanupFrame */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x010050AC  (file offset 0x050AC)  swvCleanupFrame_DestroyAll ================================== */
/* GUESS: name. Destroys every object the cleanup frame frame holds, the last first: each non-NULL one
   through its engine vtable +0 (the destructor, deleting), then the frame's array (+4: +8 the items, +0xc
   the count) sized to count - 1 (swvArray_SetCount), until it is empty (the empty last slot as well).
   Called by swvCleanupStack_Unwind. Evidence: 0x010050ac - 0x01005100 (`add r5, r0, #4`, `ldr r0, [r4,
   #0xc]` / `cmp r0, #0` / `bne`, the slot at count - 1, `ldrne r1, [r0]` / `blxne r2` with r1 1, `sub r1,
   r0, #1` / `mov r0, r5` / `bl 0x01023184`). */
void CleanupFrame::destroyAll()
{
  Object3D *object;

  while (field_04.count != 0) {
    object = (Object3D *)((((RootObject * *)field_04.items))[field_04.count - 1]);
    if (object != NULL) {
      /* engine virtual call, slot +0x0: the held object's destructor, deleting (1) */
      delete object;
    }
    field_04.setCount(field_04.count - 1);
  }
}

/* ==== 0x010125BC  (file offset 0x125BC)  swvCleanupFrame_Open ======================================== */
/* A routine Ghidra has no function for (swvCleanupStack_Enter reaches it by a tail jump, and Ghidra took
   it into that function's body), written from its disassembly (0x010125bc - 0x010125e0). GUESS: name.
   Opens the cleanup frame frame for a new level: one empty slot appended (swvCleanupFrame_Append, the
   slot swvCleanupStack_Push fills), then open (+0x14 = 1). Evidence: `add r1, sp, #4` / `str r0, [sp,
   #4]` with 0 / `bl 0x01038280`, `mov r0, #1` / `str r0, [r4, #0x14]`. */
void CleanupFrame::open()
{
  uint32 slot = 0;

  append(&slot);
  field_14 = 1;
}

/* ==== 0x010171B8  (file offset 0x171B8)  swvCleanupFrame_Pop ========================================= */
/* A routine Ghidra has no function for (swvCleanupStack_Pop reaches it by a tail jump, and Ghidra took it
   into that function's body), written from its disassembly (0x010171b8 - 0x010171e8). GUESS: name. Drops
   the last slot of the cleanup frame frame: its array (+4: +8 the items, +0xc the count) sized to count -
   1 (swvArray_SetCount), then the new last slot cleared (the empty slot swvCleanupStack_Push fills next).
   object is passed on by swvCleanupStack_Pop but not read. Evidence: `ldr r0, [r0, #0xc]` / `sub r1, r0,
   #1` / `add r0, r4, #4` / `bl 0x01023184`, the count read again, `str r1, [r0]` with 0. */
void CleanupFrame::pop(RootObject *object)
{
  field_04.setCount(field_04.count - 1);
  ((uint32 *)field_04.items)[field_04.count - 1] = 0;
}

/* ==== 0x01018188  (file offset 0x18188)  swvCleanupFrame_Push ======================================== */
/* A routine Ghidra has no function for (swvCleanupStack_Push reaches it by a tail jump, and Ghidra took it
   into that function's body), written from its disassembly (0x01018188 - 0x010181b0). GUESS: name. Puts
   object in the cleanup frame frame's empty last slot (+4 its array: +8 the items, +0xc the count), then
   appends a new empty slot (swvCleanupFrame_Append): the object is held before the append can run out
   of memory and throw. Evidence: `ldr r2, [r0, #0xc]` / `ldr r3, [r0, #8]` / `sub r2, r2, #1` / `str r1,
   [r2]` at r2 * 4, `str r1, [sp]` with 0 / `mov r1, sp` / `bl 0x01038280`. */
void CleanupFrame::push(RootObject *object)
{
  uint32 slot;

  ((int32 *)field_04.items)[field_04.count - 1] = (int32)object;
  slot = 0;
  append(&slot);
}

/* ==== 0x01029208  (file offset 0x29208)  swvCleanupFrame_Construct =================================== */
/* GUESS: name. Constructs the cleanup frame frame (0x18 bytes; made with helper_malloc when NULL): the
   engine vtable 0x01002558, at +4 an engine dynamic array of the held objects (first the base vtable
   0x01001EAC, then 0x01002540; +8 the items, +0xc the count, +0x10 the capacity, all 0), not open (+0x14
   0). Returns the frame (NULL without memory); its caller, swvCleanupStack_Enter, does not read it
   (Ghidra had made it void). Evidence: 0x01029208 - 0x01029258 (`cmp r0, #0` / `bne`, `mov r0, #0x18` /
   `bl 0x0102cbf8` / `beq` to the end, `stm r0, {r1, r2}`, the zero stores, `str r3, [r0, #4]`, r0 kept to
   `pop {r3, pc}`). */
CleanupFrame::CleanupFrame()   /* 0x18 bytes */
{
  if (this != NULL) {
    field_04.items = 0;
    field_04.count = 0;
    field_04.capacity = 0;
    field_14 = 0;
  }
}

/* ==== 0x0102B4C4  (file offset 0x2B4C4)  swvCleanupFrame_Destroy ===================================== */
/* GUESS: name. Destroys the cleanup frame frame, not what it holds (swvCleanupFrame_DestroyAll does
   that): its array's (+4) destructor inlined: that array's vtable 0x01002540, the items (+8) freed
   and, when +0xc is -1, the buffer at +0x10 (as the other engine arrays' destructors), then the base
   engine vtable 0x0100203C for both; when deleting is set the frame is freed (helper_free's third entry,
   0x01029910; a tail jump, which Ghidra took in). Called by swvCleanupStack_Unwind and
   swvCleanupStack_Destroy. Evidence: 0x0102b4c4 - 0x0102b518 (`add r4, r0, #4` / `str r0, [r4]`, `ldr
   r0, [r4, #4]` / `bl 0x01029908`, `cmn r0, #1` / `bleq 0x01029908`, `str r0, [r4]` / `str r0, [r5]`,
   `cmp r6, #0` / `bne 0x01029910`). */
/* 102B8AC swvCleanupFrame_Destroy_2 (slot 0 of the cleanup frame table 0x01002558) is the compiler's
   second copy of this function, the same body but for its helper table entry: the one C++ function
   stands for both. */
CleanupFrame::~CleanupFrame()
{
}

/* ==== 0x01038280  (file offset 0x38280)  swvCleanupFrame_Append ====================================== */
/* GUESS: name. Appends the word at slot to the cleanup frame frame's array (+4: +8 the items, +0xc the
   count, +0x10 the capacity), grown first when full (its engine vtable +4, with the new capacity from
   swv_GrowCapacity(count + 1, capacity) and the count). Called by swvCleanupFrame_Push and
   swvCleanupFrame_Open, each with an empty slot (0). Ghidra had read r2 / r3 as more parameters.
   Evidence: 0x01038280 - 0x010382dc (`add r4, r0, #4`, `ldr r0, [r0, #0xc]` / `ldr r1, [r4, #0xc]` / `cmp
   r0, r1`, `bl 0x0102df78`, `blx r3` with r2 the count, `str r1, [r4, #8]` + 1, `ldr r1, [r5]` / `str r1,
   [r0]`). */
void CleanupFrame::append(const uint32 *slot)
{
  CleanupObjectArray *objects = &field_04;
  int32 count = field_04.count;
  int32 capacity;

  if (count == objects->capacity) {
    capacity = swv::growCapacity(count + 1, objects->capacity);
    /* engine virtual call, slot +0x4: the array's grow (GUESS; as in swvArray_SetCount), r1 the new
       capacity, r2 the count */
    objects->reserve(capacity, objects->count);
  }
  count = objects->count;
  objects->count = count + 1;
  ((uint32 *)objects->items)[count] = *slot;
}

}   /* namespace swv */
