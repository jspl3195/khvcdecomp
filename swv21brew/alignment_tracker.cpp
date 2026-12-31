/* alignment_tracker.cpp - AlignmentTracker */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x010031A0  (file offset 0x031A0)  swvAlignmentTracker_AddNode ================================= */
/* GUESS: name. Adds the aligned node node to the alignment reference tracker tracker (swv_types.h, the
   alignment reference trackers): nothing for a NULL node or one already in its node array (+8: +0xc the
   items, +0x10 the count, read once for the search); otherwise appended, the array grown first when full
   (its engine vtable +4, given the new capacity from swv_GrowCapacity(count + 1, capacity) and the count).
   Called by swvAlignment_RegisterReference. Ghidra had read r2 / r3 as more parameters (r0 / r1 are only
   pushed, the node kept on the stack). Evidence: 0x010031a0 - 0x01003230 (`push {r0, r1, r4, lr}` / `ldr
   r12, [sp, #4]` / `cmp r12, #0`, `ldr r3, [r0, #0x10]` before the loop, `cmp r2, r12` / `beq` to the
   end, `add r4, r0, #8`, `cmp r0, r1` / `bne`, `bl 0x0102df78` with r1 the capacity, `blx r3` with r2 the
   count, `str r1, [r4, #8]`, the store of `[sp, #4]`). */
void AlignmentTracker::addNode(Node *node)
{
  AlignmentNodeArray *nodes = &field_08;
  int32 count;
  int32 capacity;
  int32 i;

  if (node != NULL) {
    count = field_08.count;
    for (i = 0; i < count && (((Node * *)field_08.items))[i] != node; i++)
      ;
    if (i >= count) {
      count = nodes->count;
      if (count == nodes->capacity) {
        capacity = swv::growCapacity(count + 1, nodes->capacity);
        /* engine virtual call, slot +0x4: the node array's grow (GUESS; as in swvArray_SetCount), r1 the
           new capacity, r2 the count */
        nodes->reserve(capacity, nodes->count);
      }
      count = nodes->count;
      nodes->count = count + 1;
      (((Node * *)nodes->items))[count] = node;
    }
  }
}

/* ==== 0x01008744  (file offset 0x08744)  swvAlignmentTracker_SetReference ============================ */
/* GUESS: name. Gives the alignment reference tracker tracker its reference node (+4) and empties its node
   array (+8; swvArray_SetCount to 0 items, a tail jump that Ghidra took in, and with it two phantom
   parameters). Called by swvAlignment_RegisterReference on a new tracker. Evidence: 0x01008744 -
   0x01008750 (`str r1, [r0, #4]`, `mov r1, #0`, `add r0, r0, #8`, `b 0x01023184`). */
void AlignmentTracker::setReference(Node *reference)
{
  this->reference = reference;
  field_08.setCount(0);
}

/* ==== 0x01009E54  (file offset 0x09E54)  swvAlignmentTracker_Clear =================================== */
/* GUESS: name. Empties the alignment reference tracker tracker (swv_types.h, the alignment reference
   trackers) unless it has no reference (+4): every node of its array (+8: +0xc the items, +0x10 the count)
   forgets the reference (swvNode_ForgetAlignmentReference, which sets it to -1), the array is sized to 0
   (swvArray_SetCount) and the reference cleared. Only swvAlignmentTracker_Destroy calls it, so the nodes
   aligned to a destroyed reference node end up with -1 there. Evidence: 0x01009e54 - 0x01009ea8 (`ldr r0,
   [r0, #4]` / `cmp r0, #0` / `beq`, the loop reloading +0xc, +4 and +0x10, `bl 0x010151f0`, `add r0, r4,
   #8` / `mov r1, #0` / `bl 0x01023184`, `str r0, [r4, #4]` with 0). */
void AlignmentTracker::clear()
{
  int32 i;

  if (reference != NULL) {
    for (i = 0; i < field_08.count; i++)
      ((Node *)((((Node * *)field_08.items))[i]))->forgetAlignmentReference(reference);
    field_08.setCount(0);
    reference = NULL;
  }
}

/* ==== 0x0101A154  (file offset 0x1A154)  swvAlignmentTracker_RemoveNode ============================== */
/* GUESS: name. Takes the aligned node node out of the alignment reference tracker tracker (swv_types.h,
   the alignment reference trackers; nothing for a NULL node): each slot of its node array (+8: +0xc the
   items, +0x10 the count) holding node gets the last node, the count is dropped, and node forgets the
   tracker's reference (+4; swvNode_ForgetAlignmentReference, which sets it to -1). The slot just filled is
   not looked at again. Only swvAlignment_Unregister calls it. Evidence: 0x0101a154 - 0x0101a1ac (`movs r6,
   r1` / `popeq`, `cmp r2, r6` / `bne`, `sub r1, r1, #1` / `str r1, [r5, #0x10]`, `ldr r1, [r0, r1, lsl
   #2]` / `str r1, [r0, r4, lsl #2]`, `ldr r1, [r5, #4]` / `bl 0x010151f0`, `add r4, r4, #1`). */
void AlignmentTracker::removeNode(Node *node)
{
  Node * *nodes;
  int32 count;
  int32 i;

  if (node != NULL) {
    for (i = 0; i < field_08.count; i++) {
      nodes = ((Node * *)field_08.items);
      if (nodes[i] == node) {
        count = field_08.count - 1;
        field_08.count = count;
        nodes[i] = nodes[count];
        node->forgetAlignmentReference(reference);
      }
    }
  }
}

/* ==== 0x0102C5A8  (file offset 0x2C5A8)  swvAlignmentTracker_Destroy ================================= */
/* GUESS: name. The alignment reference tracker's destructor (slot +0 of its engine vtable 0x01002890;
   swv_types.h, the alignment reference trackers): its class's vtable, swvAlignmentTracker_Clear (so the
   nodes aligned to its reference get -1 for it); its node array's (+8) destructor inlined: that array's
   vtable 0x010023CC, the items (+0xc) freed and, when +0x10 is -1, the buffer at +0x14 (as the other
   engine arrays' destructors); then the base engine vtable 0x0100203C for both and, when deleting is
   set, the tracker freed (helper_free's second entry, 0x0102990c; a tail jump, which Ghidra took in).
   Called through that slot by swvAlignment_Unregister and swvAlignment_ReferenceDestroyed. Evidence:
   0x0102c5a8 - 0x0102c610 (`str r0, [r5]`, `bl 0x01009e54`, `str r0, [r5, #8]`, `ldr r0, [r5, #0xc]` /
   `bl 0x01029908`, `cmn r0, #1` / `bleq 0x01029908`, `str r0, [r4]` / `str r0, [r5]`, `cmp r6, #0` /
   `bne 0x0102990c`). */
AlignmentTracker::~AlignmentTracker()
{
  clear();
}

/* ==== 0x0101FFBC  (file offset 0x1FFBC)  swvAlignmentTracker_Construct ============================== */
/* The constructor of AlignmentTracker: inlined by the compiler into swvAlignment_RegisterReference (0x0101FFBC), the 0x18 bytes it allocates;
   written out here as the class constructor the C++ needs (the factory calls it). */
AlignmentTracker::AlignmentTracker()
{
}


}   /* namespace swv */
