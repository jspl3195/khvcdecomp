/* alignment_tracker_list.cpp - AlignmentTrackerList */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x0100F810  (file offset 0x0F810)  swvAlignment_Trackers ======================================= */
/* GUESS: name. The list of alignment reference trackers (swv_types.h, the alignment reference trackers),
   kept in the engine globals (swv_EngineState, +0x28) and made on first use: 0x14 bytes (swv_New_2), the
   base engine vtable 0x0100203C and then its own, 0x010023E0, and at +4 an engine dynamic array
   (swvArray_Construct, then its vtable 0x01002664); the new list is pushed on the engine's cleanup stack
   (swvCleanupStack_Push on swv_CleanupStack) and popped (swv_CleanupPop) once it is stored. The second
   hand-over test is dead code (the list was moved out of the held pointer just before: an inlined
   reference holder's release, which Ghidra dropped): it is kept. Evidence: 0x0100f810 - 0x0100f8d8 (`ldr
   r0, [r0, #0x28]` / `bne`, `mov r0, #0x14` / `bl 0x0102cbe0`, the three `add r0, pc, r0` / `str`, `bl
   0x01027cb4` on r4 + 4, `bl 0x0100f8e8` / `bl 0x0101807c`, `mov r5, #0` / `bl 0x010171a0` / `mov r4, r5`,
   `str r5, [r0, #0x28]`, the unreachable `bl 0x010171a0` / `blxne r2` with r1 1 at 0x0100f8b0 -
   0x0100f8cc, `ldr r0, [r0, #0x28]` from swv_EngineState again). */
AlignmentTrackerList *AlignmentTrackerList::trackers()
{
  AlignmentTrackerList *list;
  AlignmentTrackerList *held;

  if (swv::engineState()->alignmentReferenceTracker == NULL) {
    list = new AlignmentTrackerList;
    swv::cleanupStack()->push(list);
    held = NULL;
    if (list != NULL) {
      swv::cleanupPop(list);
      held = list;
      list = NULL;
    }
    swv::engineState()->alignmentReferenceTracker = held;
    if (list != NULL) {
      /* dead code: list is NULL here */
      swv::cleanupPop(list);
      /* engine virtual call, slot +0x0: the list's destructor, deleting (1) */
      delete list;
    }
  }
  return swv::engineState()->alignmentReferenceTracker;
}

/* ==== 0x0101FFBC  (file offset 0x1FFBC)  swvAlignment_RegisterReference ============================== */
/* GUESS: name. Registers the aligned node node with the tracker of its alignment reference reference
   (nothing for NULL) in the tracker list trackers (swv_types.h, the alignment reference trackers; +8 the
   trackers, +0xc the count, read once for the search): the tracker whose reference (+4) it is gets the
   node (swvAlignmentTracker_AddNode); without one, a new tracker (0x18 bytes, swv_New_2; the base engine
   vtable 0x0100203C and then its own, 0x01002890, no reference, at +8 an engine dynamic array,
   swvArray_Construct, then its vtable 0x010023CC) is pushed on the engine's cleanup stack
   (swvCleanupStack_Push), given the reference (swvAlignmentTracker_SetReference) and the node, appended to
   the list (its array grown first when full: its engine vtable +4, with the new capacity from
   swv_GrowCapacity(count + 1, capacity) and the count) and popped (swv_CleanupPop, a tail jump that Ghidra
   took in). Called twice by swvAlignment_Register (z, then y). Evidence: 0x0101ffbc - 0x010200f4 (`movs
   r6, r2` / `beq`, `ldr r2, [r5, #0xc]` before the loop, `bl 0x010031a0` on a match, `mov r0, #0x18` / `bl
   0x0102cbe0`, `stm r4, {r0, r1}` with r1 0, `bl 0x01027cb4` on r4 + 8, `bl 0x0100f8e8` / `bl 0x0101807c`
   when not NULL, `bl 0x01008744`, `bl 0x010031a0`, `add r5, r5, #4`, `bl 0x0102df78` with r1 the
   capacity, `blx r3` with r2 the count, `popne` / `bne 0x010171a0`). */
void AlignmentTrackerList::registerReference(Node *node, Node *reference)
{
  AlignmentTrackerArray *list;
  AlignmentTracker *tracker;
  int32 count;
  int32 capacity;
  int32 i;

  if (reference != NULL) {
    count = field_04.count;
    for (i = 0; i < count && (((AlignmentTracker * *)field_04.items))[i]->reference != reference; i++)
      ;
    if (i < count)
      ((AlignmentTracker *)((((AlignmentTracker * *)field_04.items))[i]))->addNode(node);
    else {
      tracker = new AlignmentTracker;
      tracker->reference = NULL;
      new (&tracker->field_08) AlignmentNodeArray();
      swv::cleanupStack()->push(tracker);
      tracker->setReference(reference);
      tracker->addNode(node);
      list = &field_04;
      count = list->count;
      if (count == list->capacity) {
        capacity = swv::growCapacity(count + 1, list->capacity);
        /* engine virtual call, slot +0x4: the tracker array's grow (GUESS; as in swvArray_SetCount), r1
           the new capacity, r2 the count */
        list->reserve(capacity, list->count);
      }
      count = list->count;
      list->count = count + 1;
      (((AlignmentTracker * *)list->items))[count] = tracker;
      if (tracker != NULL)
        swv::cleanupPop(tracker);
    }
  }
}

/* ==== 0x0102B004  (file offset 0x2B004)  swvAlignmentTrackerList_Destroy ============================= */
/* GUESS: name. A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached
   only through slot +0x0 of the engine vtable 0x010023E0: the alignment tracker list's destructor
   (swv_types.h, the alignment reference trackers; 0x14 bytes, swvAlignment_Trackers makes it). Its vtable
   stored again; each tracker of its array (+4: items +8, count +0xc, both reloaded each time) deleted (its
   slot +0, swvAlignmentTracker_Destroy, with deleting 1) when set, and its entry cleared; the array torn
   down inline (swvAlignmentTrackerArray_Destroy's body: its vtable 0x01002664, helper_free on the items
   and, when the count is -1, on +0x10); then the root table 0x0100203C at +4 and +0 and, when deleting is
   set, the list freed (helper_free's second entry, 0x0102990c; a tail jump at 0x0102b0ac). Evidence:
   0x0102b004 - 0x0102b0b0 (`str r0, [r5]`, `ldr r0, [r5, #8]` / `add r0, r0, r4, lsl #2` / `ldr r0, [r0]`,
   `movne r1, #1` / `blxne r2`, `str r6, [r0]` with 0, `ldr r0, [r5, #0xc]` / `cmp r0, r4` / `bgt`, `str
   r0, [r5, #4]`, `bl 0x01029908` / `bleq 0x01029908`, `str r0, [r4]` / `str r0, [r5]`, `cmp r7, #0` / `bne
   0x0102990c`). Verified against the binary under emulation (unicorn, callees stubbed): 2,500 cases with
   the other five, the same. */
AlignmentTrackerList::~AlignmentTrackerList()
{
  AlignmentTracker *tracker;
  int32 i;

  for (i = 0; i < field_04.count; i++) {
    tracker = (((AlignmentTracker * *)field_04.items))[i];
    if (tracker != NULL) {
      /* engine virtual call, slot +0x0: the tracker's destructor (swvAlignmentTracker_Destroy),
         deleting (1) */
      delete tracker;
    }
    (((AlignmentTracker * *)field_04.items))[i] = NULL;
  }
}

/* ==== 0x0100F810  (file offset 0x0F810)  swvAlignmentTrackerList_Construct ======================================= */
/* The constructor of AlignmentTrackerList: inlined by the compiler into swvAlignment_Trackers (0x0100F810), the 0x14 bytes it allocates;
   written out here as the class constructor the C++ needs (the factory calls it). */
AlignmentTrackerList::AlignmentTrackerList()
{
}


}   /* namespace swv */
