/* arrays.cpp - AlignmentNodeArray, AlignmentTrackerArray, AnimationTrackArray, AnimationTrackList, AppearanceArray, Array, ByteArray, CleanupFrameArray, CleanupObjectArray, ClipVertexArray, DoublewordArray, FixedArray, Graphics3DLightArray, Graphics3DLightTransformArray, HalfwordArray, IndexBufferArray, IntArray, LightArray, M3GObjectTable, MorphTargetArray, RaySegmentArray, ReferenceArray, ReferencedFlagArray, RenderList, RendererLightArray, SkinBoneArray, SkinBoneEntryArray, SkinBoneSetArray, UserParameterArray, Vec3Array, VertexStageEntryArray, VertexStageVectorArray, WordArray */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01002B00  (file offset 0x02B00)  swvObject3D_InsertAnimationTrack ============================ */
/* GUESS: name. A routine Ghidra had no function for (only swvObject3D_AddAnimationTrackValue reaches it,
   by a tail jump, and Ghidra took it into that function's body), written from its disassembly (0x01002b00
   - 0x01002c68): inserts the AnimationTrack track into an Object3D's track list tracks (0x20 bytes, two
   engine dynamic arrays: the tracks, +4 the items, +8 the count, kept grouped by property, track +0x24;
   and at +0x10 each group's track count, +0x14 the items, +0x18 the count, +0x1c the capacity). Error
   -1301 (IllegalArgumentException; swv_Throw, which does not return) for a track already in the list, or
   for one on a property already animated whose keyframe sequence (+0x1c; none counts as 0) has another
   component count (+0x34, the spec's keyframe size: JSR-184 1.1, Object3D.addAnimationTrack). Walking the
   tracks, the group number goes up at each change of property (as swvObject3D_RemoveAnimationTrackValue
   does); the track is inserted (swvAnimationTrackArray_Insert, given the address of the track) before the
   first track on its property, or after all of them for a new property (the spec leaves the order
   undefined); its count of references (+8) up; its group's count up, or for a new property a count of 1
   appended to the second array (grown first when full: its engine vtable +4 with the new capacity,
   swv_GrowCapacity(count + 1, capacity), and the count). Evidence: 0x01002b00 - 0x01002c68 (`push {r0, r1,
   ...}` the track kept at sp + 8, `cmp r0, r1` / `bleq` the duplicate test; `mov r2, #0xff` / `mvn r7,
   #0x0` / `mov r1, r6` / `ldr r8, [r4, #0x18]`, `cmp r2, r0` / `movne r2, r0` / `addne r7, r7, #1`, `cmp
   ip, r0` / `bne`, `ldrne r0, [r0, #0x34]` twice / `cmp r1, r0` / `blne`, `mov r1, r5` / `mov r8, r7`;
   `add r2, sp, #0x8` / `bl 0x01013368`, `ldr r1, [r0, #4]` / `add r1, r1, #1` on track + 8, `cmp r0, r8` /
   `ldrgt` / `addgt`, `ldr r1, [r4, #0xc]` kept as swv_GrowCapacity's r1, `blx r3`, `str r1, [r0]`). No
   result (r0 is left pointing at the count it stored). */
void AnimationTrackList::insertAnimationTrack(AnimationTrack *track)
{
  uint8 *const *theItems = (uint8 **)items;
  IntArray *counts = &groupCounts;
  const KeyframeSequence *sequence;
  int32 theCount = count;
  int32 position = theCount;
  int32 property = 0xff;
  int32 group = -1;
  int32 target;
  int32 components;
  int32 theCapacity;
  int32 i;

  for (i = 0; i < theCount; i++)
    if (theItems[i] == (uint8 *)track)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  target = groupCounts.count;
  for (i = 0; i < theCount; i++) {
    if (property != *(int32 *)(theItems[i] + 0x24)) {
      property = *(int32 *)(theItems[i] + 0x24);
      group++;
    }
    if (track->targetProperty == property) {
      sequence = (KeyframeSequence *)(*(const uint8 **)(theItems[i] + 0x1c));
      components = sequence != NULL ? sequence->componentCount : 0;
      sequence = track->keyframeSequence;
      if ((sequence != NULL ? sequence->componentCount : 0) != components)
        swv::throwError(SWVE_ILLEGAL_ARGUMENT);
      position = i;
      target = group;
      break;
    }
  }
  insert(position, (const uint32 * ) & track);
  track->refCount = track->refCount + 1;
  if (groupCounts.count > target)
    ((int32 *)groupCounts.items)[target]++;
  else {
    if (counts->count == counts->capacity) {
      theCapacity = swv::growCapacity(counts->count + 1, counts->capacity);
      /* engine virtual call, slot +0x4: the group theCount array's growth to theCapacity */
      counts->reserve(theCapacity, counts->count);
    }
    theCount = counts->count;
    counts->count = theCount + 1;
    ((int32 *)counts->items)[theCount] = 1;
  }
}

/* ==== 0x010036A0  (file offset 0x036A0)  swvReferencedFlagArray_Allocate ============================= */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0xc of the engine ReferencedFlagArray's vtable 0x01001EC0 (swvReferencedFlagArray_Destroy). GUESS:
   name. Allocates the items for capacity 4-byte elements (swv_NewArray of capacity * 4, a tail jump; r1 is
   set to 0, which swv_NewArray does not read); array is not read. Evidence: 0x010036a0 - 0x010036a8 (the
   size, `mov r1, #0` / `b 0x0102cb54`). Verified against the binary under emulation (unicorn, callees
   stubbed): 5,500 cases with the other 54 functions of its round, the same. */
uint8 *ReferencedFlagArray::allocate(int32 capacity)
{
  return (uint8 *)operator new(capacity << 2);
}

/* ==== 0x010036AC  (file offset 0x036AC)  swvWordArray_Allocate ======================================= */
/* A routine Ghidra has no function for, reached only through slot +0xc of the engine word array's
   vtable 0x01001ED4; written from its disassembly. GUESS: name. Allocates the items for capacity 4-byte
   elements (swv_NewArray of capacity * 4, a tail jump; r1 is set to 0, which swv_NewArray does not
   read); array is not read. Evidence: 0x010036ac - 0x010036b4 (`lsl r0, r1, #2` / `mov r1, #0` / `b
   0x0102cb54`). */
uint8 *WordArray::allocate(int32 capacity)
{
  return (uint8 *)operator new(capacity << 2);
}

/* ==== 0x010036B8  (file offset 0x036B8)  swvIntArray_Allocate ======================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0xc of the engine IntArray's vtable 0x01001EE8 (swvIntArray_Destroy). GUESS: name. Allocates the
   items for capacity 4-byte elements (swv_NewArray of capacity * 4, a tail jump; r1 is set to 0, which
   swv_NewArray does not read); array is not read. Evidence: 0x010036b8 - 0x010036c0 (the size, `mov r1,
   #0` / `b 0x0102cb54`). Verified against the binary under emulation (unicorn, callees stubbed): 6,000
   cases with the other 35 array slots, the same. */
uint8 *IntArray::allocate(int32 capacity)
{
  return (uint8 *)operator new(capacity << 2);
}

/* ==== 0x010036C4  (file offset 0x036C4)  swvFixedArray_Allocate ====================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0xc of the engine FixedArray's vtable 0x01001EFC (swvFixedArray_Destroy). GUESS: name. Allocates
   the items for capacity 4-byte elements (swv_NewArray of capacity * 4, a tail jump; r1 is set to 0, which
   swv_NewArray does not read); array is not read. Evidence: 0x010036c4 - 0x010036cc (the size, `mov r1,
   #0` / `b 0x0102cb54`). Verified against the binary under emulation (unicorn, callees stubbed): 6,000
   cases with the other 35 array slots, the same. */
uint8 *FixedArray::allocate(int32 capacity)
{
  return (uint8 *)operator new(capacity << 2);
}

/* ==== 0x010036D0  (file offset 0x036D0)  swvByteArray_Allocate ======================================= */
/* A routine Ghidra has no function for, reached only through slot +0xc of the engine byte array's
   vtable 0x01001FAC; written from its disassembly. GUESS: name. Allocates the items for capacity bytes
   (swv_NewArray, a tail jump; r1 is set to 0, which swv_NewArray does not read); array is not read.
   Evidence: 0x010036d0 - 0x010036d8 (`mov r0, r1` / `mov r1, #0` / `b 0x0102cb54`). */
uint8 *ByteArray::allocate(int32 capacity)
{
  return (uint8 *)operator new(capacity);
}

/* ==== 0x010036DC  (file offset 0x036DC)  swvHalfwordArray_Allocate =================================== */
/* A routine Ghidra has no function for, reached only through slot +0xc of the engine halfword array's
   vtable 0x01001FC0; written from its disassembly. GUESS: name. Allocates the items for capacity 2-byte
   elements (swv_NewArray of capacity * 2, a tail jump; r1 is set to 0, which swv_NewArray does not
   read); array is not read. Evidence: 0x010036dc - 0x010036e4 (`lsl r0, r1, #1` / `mov r1, #0` / `b
   0x0102cb54`). */
uint8 *HalfwordArray::allocate(int32 capacity)
{
  return (uint8 *)operator new(capacity << 1);
}

/* ==== 0x010036E8  (file offset 0x036E8)  swvDoublewordArray_Allocate ================================= */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0xc of the engine DoublewordArray's vtable 0x01002348 (swvDoublewordArray_Destroy). GUESS: name.
   Allocates the items for capacity 8-byte elements (swv_NewArray of capacity * 8, a tail jump; r1 is set
   to 0, which swv_NewArray does not read); array is not read. Evidence: 0x010036e8 - 0x010036f0 (the size,
   `mov r1, #0` / `b 0x0102cb54`). Verified against the binary under emulation (unicorn, callees stubbed):
   6,000 cases with the other 35 array slots, the same. */
uint8 *DoublewordArray::allocate(int32 capacity)
{
  return (uint8 *)operator new(capacity << 3);
}

/* ==== 0x010036F4  (file offset 0x036F4)  swvAlignmentNodeArray_Allocate ============================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0xc of the engine AlignmentNodeArray's vtable 0x010023CC (swvAlignmentNodeArray_Destroy). GUESS:
   name. Allocates the items for capacity 4-byte elements (swv_NewArray of capacity * 4, a tail jump; r1 is
   set to 0, which swv_NewArray does not read); array is not read. Evidence: 0x010036f4 - 0x010036fc (the
   size, `mov r1, #0` / `b 0x0102cb54`). Verified against the binary under emulation (unicorn, callees
   stubbed): 6,000 cases with the other 35 array slots, the same. */
uint8 *AlignmentNodeArray::allocate(int32 capacity)
{
  return (uint8 *)operator new(capacity << 2);
}

/* ==== 0x01003700  (file offset 0x03700)  swvGraphics3DLightTransformArray_Allocate =================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0xc of the engine Graphics3DLightTransformArray's vtable 0x010023E4
   (swvGraphics3DLightTransformArray_Destroy). GUESS: name. Allocates the items for capacity 68-byte
   elements with a 4-byte count word (swv_NewArray of capacity * 68 + 4; r1 is set to 0, which swv_NewArray
   does not read) and constructs them (swv_vec_new with the count, 68, 1 and the element constructor
   swv_Matrix4Construct), whose value, the first element, is returned (Ghidra and swv21brew.c had made it
   void). array is not read. Evidence: 0x01003700 - 0x01003738 (`bl 0x0102cb54`, `str r3, [sp]` the
   constructor, `mov r3, #1` / `mov r2, #0x44` / `mov r1, r4` / `bl 0x01000414`, r0 kept; the literal
   0x0100373c). Verified against the binary under emulation (unicorn, callees stubbed): 6,000 cases with
   the other 35 array slots, the same. */
uint8 *Graphics3DLightTransformArray::allocate(int32 capacity)
{
  return (uint8 *)(new Matrix4[capacity]);
}

/* ==== 0x01003740  (file offset 0x03740)  swvGraphics3DLightArray_Allocate ============================ */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0xc of the engine Graphics3DLightArray's vtable 0x010023F8 (swvGraphics3DLightArray_Destroy).
   GUESS: name. Allocates the items for capacity 4-byte elements (swv_NewArray of capacity * 4, a tail
   jump; r1 is set to 0, which swv_NewArray does not read); array is not read. Evidence: 0x01003740 -
   0x01003748 (the size, `mov r1, #0` / `b 0x0102cb54`). Verified against the binary under emulation
   (unicorn, callees stubbed): 6,000 cases with the other 35 array slots, the same. */
uint8 *Graphics3DLightArray::allocate(int32 capacity)
{
  return (uint8 *)operator new(capacity << 2);
}

/* ==== 0x0100374C  (file offset 0x0374C)  swvLightArray_Allocate ====================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0xc of the engine light array's vtable 0x010024C4. GUESS: name. Allocates the items for capacity
   4-byte elements (swv_NewArray of capacity * 4, a tail jump; r1 is set to 0, which swv_NewArray does not
   read); array is not read. Evidence: 0x0100374c - 0x01003754 (`lsl r0, r1, #2` / `mov r1, #0` / `b
   0x0102cb54`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases
   with the other eight, the same. */
uint8 *LightArray::allocate(int32 capacity)
{
  return (uint8 *)operator new(capacity << 2);
}

/* ==== 0x01003758  (file offset 0x03758)  swvVec3Array_Allocate ======================================= */
/* GUESS: name. Slot +0xc of the engine Vec3 array's vtable 0x010024DC: allocates the items for capacity
   12-byte x, y, z vectors, with a 4-byte header (swv_NewArray of capacity * 12 + 4; r1 is set to 0, which
   swv_NewArray does not read), and constructs them (swv_vec_new with the count, 12, 1 and
   swvVec3_Construct), whose value is returned (GUESS: the first vector). array is not read. Ghidra had
   made it void. Evidence: 0x01003758 - 0x01003798 (`add r0, r1, r1, lsl #1` / `add r0, r1, r0, lsl #2`
   with r1 4, `bl 0x0102cb54`, `str r3, [sp]` the constructor, `mov r3, #1` / `mov r2, #0xc` / `mov r1, r4`
   / `bl 0x01000414`, r0 kept; the literal 0x0100379c). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases with the other eight, the same. */
uint8 *Vec3Array::allocate(int32 capacity)
{
  return (uint8 *)(new Vec3[capacity]);
}

/* ==== 0x010037A0  (file offset 0x037A0)  swvVertexStageEntryArray_Allocate =========================== */
/* GUESS: name. Reached only through slot +0xc of the engine VertexStageEntryArray's vtable 0x010024F0.
   Allocates the items for capacity 0x50-byte entries, with no count word (swv_NewArray of capacity * 0x50;
   r1 is set to 0, which swv_NewArray does not read) and constructs them (swv_vec_new with the count, 0x50,
   0 and the entry constructor swvVertexStageEntry_Construct), whose value, the first entry, is returned
   (Ghidra and swv21brew.c had made it void). array is not read. Evidence: 0x010037a0 - 0x010037dc (`add
   r0, r1, r1, lsl #2` / `lsl r0, r0, #4` / `bl 0x0102cb54`, `str r3, [sp]` the constructor, `mov r3, #0` /
   `mov r2, #0x50` / `bl 0x01000414`, r0 kept; the literal 0x010037e0). Verified against the binary under
   emulation (unicorn, callees stubbed): 5,500 cases with the other 54 functions of its round, the same. */
uint8 *VertexStageEntryArray::allocate(int32 capacity)
{
  return (uint8 *)(new VertexStageEntry[capacity]);
}

/* ==== 0x010037E4  (file offset 0x037E4)  swvReferenceArray_Allocate ================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0xc of the engine ReferenceArray's vtable 0x01002504 (swvReferenceArray_Destroy). GUESS: name.
   Allocates the items for capacity 4-byte elements (swv_NewArray of capacity * 4, a tail jump; r1 is set
   to 0, which swv_NewArray does not read); array is not read. Evidence: 0x010037e4 - 0x010037ec (the size,
   `mov r1, #0` / `b 0x0102cb54`). Verified against the binary under emulation (unicorn, callees stubbed):
   5,500 cases with the other 54 functions of its round, the same. */
uint8 *ReferenceArray::allocate(int32 capacity)
{
  return (uint8 *)operator new(capacity << 2);
}

/* ==== 0x010037F0  (file offset 0x037F0)  swvClipVertexArray_Allocate ================================= */
/* GUESS: name. Reached only through slot +0xc of the engine ClipVertexArray's vtable 0x01002518
   (swvClipVertexArray_Destroy). Allocates the items for capacity 68-byte elements with a 4-byte count word
   (swv_NewArray of capacity * 68 + 4; r1 is set to 0, which swv_NewArray does not read) and constructs
   them (swv_vec_new with the count, 68, 1 and the element constructor swvClipVertex_Construct), whose
   value, the first element, is returned (Ghidra and swv21brew.c had made it void). array is not read.
   Evidence: 0x010037f0 - 0x01003830 (`bl 0x0102cb54`, `str r3, [sp]` the constructor, `mov r3, #1` / `mov
   r2, #0x44` / `mov r1, r4` / `bl 0x01000414`, r0 kept; the literal 0x01003834). Verified against the
   binary under emulation (unicorn, callees stubbed): 5,500 cases with the other 54 functions of its round,
   the same. */
uint8 *ClipVertexArray::allocate(int32 capacity)
{
  return (uint8 *)(new ClipVertex[capacity]);
}

/* ==== 0x01003838  (file offset 0x03838)  swvAppearanceArray_Allocate ================================= */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0xc of the engine AppearanceArray's vtable 0x0100252C (swvAppearanceArray_Destroy). GUESS: name.
   Allocates the items for capacity 4-byte elements (swv_NewArray of capacity * 4, a tail jump; r1 is set
   to 0, which swv_NewArray does not read); array is not read. Evidence: 0x01003838 - 0x01003840 (the size,
   `mov r1, #0` / `b 0x0102cb54`). Verified against the binary under emulation (unicorn, callees stubbed):
   5,500 cases with the other 54 functions of its round, the same. */
uint8 *AppearanceArray::allocate(int32 capacity)
{
  return (uint8 *)operator new(capacity << 2);
}

/* ==== 0x01003844  (file offset 0x03844)  swvCleanupObjectArray_Allocate ============================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0xc of the engine CleanupObjectArray's vtable 0x01002540 (swvCleanupObjectArray_Destroy). GUESS:
   name. Allocates the items for capacity 4-byte elements (swv_NewArray of capacity * 4, a tail jump; r1 is
   set to 0, which swv_NewArray does not read); array is not read. Evidence: 0x01003844 - 0x0100384c (the
   size, `mov r1, #0` / `b 0x0102cb54`). Verified against the binary under emulation (unicorn, callees
   stubbed): 5,500 cases with the other 54 functions of its round, the same. */
uint8 *CleanupObjectArray::allocate(int32 capacity)
{
  return (uint8 *)operator new(capacity << 2);
}

/* ==== 0x01003850  (file offset 0x03850)  swvIndexBufferArray_Allocate ================================ */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0xc of the engine IndexBufferArray's vtable 0x0100255C (swvIndexBufferArray_Destroy). GUESS: name.
   Allocates the items for capacity 4-byte elements (swv_NewArray of capacity * 4, a tail jump; r1 is set
   to 0, which swv_NewArray does not read); array is not read. Evidence: 0x01003850 - 0x01003858 (the size,
   `mov r1, #0` / `b 0x0102cb54`). Verified against the binary under emulation (unicorn, callees stubbed):
   5,500 cases with the other 54 functions of its round, the same. */
uint8 *IndexBufferArray::allocate(int32 capacity)
{
  return (uint8 *)operator new(capacity << 2);
}

/* ==== 0x0100385C  (file offset 0x0385C)  swvVertexStageVectorArray_Allocate ========================== */
/* GUESS: name. slot +0xc of the engine VertexStageVectorArray's vtable 0x01002570
   (swvVertexStageVectorArray_Destroy). Allocates the items for capacity 12-byte elements with a 4-byte
   count word (swv_NewArray of capacity * 12 + 4; r1 is set to 0, which swv_NewArray does not read) and
   constructs them (swv_vec_new with the count, 12, 1 and the element constructor
   swvVertexStageVector_Construct), whose value, the first element, is returned (Ghidra and swv21brew.c had
   made it void). array is not read. Evidence: 0x0100385c - 0x0100389c (`bl 0x0102cb54`, `str r3, [sp]` the
   constructor, `mov r3, #1` / `mov r2, #0xc` / `mov r1, r4` / `bl 0x01000414`, r0 kept; the literal
   0x010038a0). Verified against the binary under emulation (unicorn, callees stubbed): 6,000 cases with
   the other 35 array slots, the same. */
uint8 *VertexStageVectorArray::allocate(int32 capacity)
{
  return (uint8 *)(new VertexStageVector[capacity]);
}

/* ==== 0x010038A4  (file offset 0x038A4)  swvMorphTargetArray_Allocate ================================ */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0xc of the engine MorphTargetArray's vtable 0x01002584 (swvMorphTargetArray_Destroy). GUESS: name.
   Allocates the items for capacity 4-byte elements (swv_NewArray of capacity * 4, a tail jump; r1 is set
   to 0, which swv_NewArray does not read); array is not read. Evidence: 0x010038a4 - 0x010038ac (the size,
   `mov r1, #0` / `b 0x0102cb54`). Verified against the binary under emulation (unicorn, callees stubbed):
   6,000 cases with the other 35 array slots, the same. */
uint8 *MorphTargetArray::allocate(int32 capacity)
{
  return (uint8 *)operator new(capacity << 2);
}

/* ==== 0x010038B0  (file offset 0x038B0)  swvM3GObjectTable_Allocate ================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0xc of the engine M3GObjectTable's vtable 0x01002598 (swvM3GObjectTable_Destroy). GUESS: name.
   Allocates the items for capacity 4-byte elements (swv_NewArray of capacity * 4, a tail jump; r1 is set
   to 0, which swv_NewArray does not read); array is not read. Evidence: 0x010038b0 - 0x010038b8 (the size,
   `mov r1, #0` / `b 0x0102cb54`). Verified against the binary under emulation (unicorn, callees stubbed):
   6,000 cases with the other 35 array slots, the same. */
uint8 *M3GObjectTable::allocate(int32 capacity)
{
  return (uint8 *)operator new(capacity << 2);
}

/* ==== 0x010038BC  (file offset 0x038BC)  swvAnimationTrackArray_Allocate ============================= */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0xc of the engine AnimationTrackArray's vtable 0x010025AC (swvAnimationTrackArray_Destroy). GUESS:
   name. Allocates the items for capacity 4-byte elements (swv_NewArray of capacity * 4, a tail jump; r1 is
   set to 0, which swv_NewArray does not read); array is not read. Evidence: 0x010038bc - 0x010038c4 (the
   size, `mov r1, #0` / `b 0x0102cb54`). Verified against the binary under emulation (unicorn, callees
   stubbed): 5,500 cases with the other 54 functions of its round, the same. */
uint8 *AnimationTrackArray::allocate(int32 capacity)
{
  return (uint8 *)operator new(capacity << 2);
}

/* ==== 0x010038C8  (file offset 0x038C8)  swvRendererLightArray_Allocate ============================== */
/* GUESS: name. Reached only through slot +0xc of the engine RendererLightArray's vtable 0x010025C0
   (swvRendererLightArray_Destroy). Allocates the items for capacity 144-byte elements with a 4-byte count
   word (swv_NewArray of capacity * 144 + 4; r1 is set to 0, which swv_NewArray does not read) and
   constructs them (swv_vec_new with the count, 144, 1 and the element constructor
   swvRendererLight_Construct), whose value, the first element, is returned (Ghidra and swv21brew.c had
   made it void). array is not read. Evidence: 0x010038c8 - 0x01003908 (`bl 0x0102cb54`, `str r3, [sp]` the
   constructor, `mov r3, #1` / `mov r2, #0x90` / `mov r1, r4` / `bl 0x01000414`, r0 kept; the literal
   0x0100390c). Verified against the binary under emulation (unicorn, callees stubbed): 5,500 cases with
   the other 54 functions of its round, the same. */
uint8 *RendererLightArray::allocate(int32 capacity)
{
  return (uint8 *)(new RendererLight[capacity]);
}

/* ==== 0x01003910  (file offset 0x03910)  swvCleanupFrameArray_Allocate =============================== */
/* A routine Ghidra has no function for, and which swv21brew.c lacked until now
   (CreateHandWrittenFunctions.java makes it), reached only through slot +0xc of the engine
   CleanupFrameArray's vtable 0x010025D4 (swvCleanupFrameArray_Destroy). GUESS: name. Allocates the items
   for capacity frame pointers (swv_NewArray of capacity * 4, a tail jump; r1 is set to 0, which
   swv_NewArray does not read); array is not read. Evidence: 0x01003910 - 0x01003918 (`lsl r0, r1, #2`,
   `mov r1, #0` / `b 0x0102cb54`). Verified against the binary under emulation (unicorn, callees stubbed):
   5,500 cases with the other 54 functions of its round, the same. */
uint8 *CleanupFrameArray::allocate(int32 capacity)
{
  return (uint8 *)operator new(capacity << 2);
}

/* ==== 0x0100391C  (file offset 0x0391C)  swvRaySegmentArray_Allocate ================================= */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0xc of the engine RaySegmentArray's vtable 0x010025E8 (swvRaySegmentArray_Destroy). GUESS: name.
   Allocates the items for capacity 24-byte elements with a 4-byte count word (swv_NewArray of capacity *
   24 + 4; r1 is set to 0, which swv_NewArray does not read) and constructs them (swv_vec_new with the
   count, 24, 1 and the element constructor swvRaySegment_Construct), whose value, the first element, is
   returned (Ghidra and swv21brew.c had made it void). array is not read. Evidence: 0x0100391c - 0x01003954
   (`bl 0x0102cb54`, `str r3, [sp]` the constructor, `mov r3, #1` / `mov r2, #0x18` / `mov r1, r4` / `bl
   0x01000414`, r0 kept; the literal 0x01003958). Verified against the binary under emulation (unicorn,
   callees stubbed): 6,000 cases with the other 35 array slots, the same. */
uint8 *RaySegmentArray::allocate(int32 capacity)
{
  return (uint8 *)(new RaySegment[capacity]);
}

/* ==== 0x0100395C  (file offset 0x0395C)  swvSkinBoneArray_Allocate =================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0xc of the engine SkinBoneArray's vtable 0x01002600 (swvSkinBoneArray_Destroy). GUESS: name.
   Allocates the items for capacity 12-byte elements (swv_NewArray of capacity * 12, a tail jump; r1 is set
   to 0, which swv_NewArray does not read); array is not read. Evidence: 0x0100395c - 0x01003968 (the size,
   `mov r1, #0` / `b 0x0102cb54`). Verified against the binary under emulation (unicorn, callees stubbed):
   5,500 cases with the other 54 functions of its round, the same. */
uint8 *SkinBoneArray::allocate(int32 capacity)
{
  return (uint8 *)operator new(capacity * 0xc);
}

/* ==== 0x0100396C  (file offset 0x0396C)  swvSkinBoneEntryArray_Allocate ============================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0xc of the engine SkinBoneEntryArray's vtable 0x01002614 (swvSkinBoneEntryArray_Destroy). GUESS:
   name. Allocates the items for capacity 144-byte elements with a 4-byte count word (swv_NewArray of
   capacity * 144 + 4; r1 is set to 0, which swv_NewArray does not read) and constructs them (swv_vec_new
   with the count, 144, 1 and the element constructor swvSkinBoneEntry_Construct), whose value, the first
   element, is returned (Ghidra and swv21brew.c had made it void). array is not read. Evidence: 0x0100396c
   - 0x010039a4 (`bl 0x0102cb54`, `str r3, [sp]` the constructor, `mov r3, #1` / `mov r2, #0x90` / `mov r1,
   r4` / `bl 0x01000414`, r0 kept; the literal 0x010039a8). Verified against the binary under emulation
   (unicorn, callees stubbed): 5,500 cases with the other 54 functions of its round, the same. */
uint8 *SkinBoneEntryArray::allocate(int32 capacity)
{
  return (uint8 *)(new SkinBoneEntry[capacity]);
}

/* ==== 0x010039AC  (file offset 0x039AC)  swvUserParameterArray_Allocate ============================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0xc of the engine UserParameterArray's vtable 0x01002628 (swvUserParameterArray_Destroy). GUESS:
   name. Allocates the items for capacity 12-byte elements (swv_NewArray of capacity * 12, a tail jump; r1
   is set to 0, which swv_NewArray does not read); array is not read. Evidence: 0x010039ac - 0x010039b8
   (the size, `mov r1, #0` / `b 0x0102cb54`). Verified against the binary under emulation (unicorn, callees
   stubbed): 6,000 cases with the other 35 array slots, the same. */
uint8 *UserParameterArray::allocate(int32 capacity)
{
  return (uint8 *)operator new(capacity * 0xc);
}

/* ==== 0x010039BC  (file offset 0x039BC)  swvSkinBoneSetArray_Allocate ================================ */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0xc of the engine SkinBoneSetArray's vtable 0x0100263C (swvSkinBoneSetArray_Destroy). GUESS: name.
   Allocates the items for capacity 76-byte elements with a 4-byte count word (swv_NewArray of capacity *
   76 + 4; r1 is set to 0, which swv_NewArray does not read) and constructs them (swv_vec_new with the
   count, 76, 1 and the element constructor swvSkinBoneSet_Construct), whose value, the first element, is
   returned (Ghidra and swv21brew.c had made it void). array is not read. Evidence: 0x010039bc - 0x010039f8
   (`bl 0x0102cb54`, `str r3, [sp]` the constructor, `mov r3, #1` / `mov r2, #0x4c` / `mov r1, r4` / `bl
   0x01000414`, r0 kept; the literal 0x010039fc). Verified against the binary under emulation (unicorn,
   callees stubbed): 5,500 cases with the other 54 functions of its round, the same. */
uint8 *SkinBoneSetArray::allocate(int32 capacity)
{
  return (uint8 *)(new SkinBoneSet[capacity]);
}

/* ==== 0x01003A00  (file offset 0x03A00)  swvRenderList_Allocate ====================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0xc of the engine RenderList's vtable 0x01002650 (swvRenderList_Destroy) (and slot +0x30 of the
   vtable 0x01002438, the M3G reader's second table). GUESS: name. Allocates the items for capacity 20-byte
   elements (swv_NewArray of capacity * 20, a tail jump; r1 is set to 0, which swv_NewArray does not read);
   array is not read. Evidence: 0x01003a00 - 0x01003a0c (the size, `mov r1, #0` / `b 0x0102cb54`). Verified
   against the binary under emulation (unicorn, callees stubbed): 5,500 cases with the other 54
   functions of its round, the same. */
uint8 *RenderList::allocate(int32 capacity)
{
  return (uint8 *)operator new(capacity * 0x14);
}

/* ==== 0x01003A10  (file offset 0x03A10)  swvAlignmentTrackerArray_Allocate =========================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0xc of the engine AlignmentTrackerArray's vtable 0x01002664 (swvAlignmentTrackerArray_Destroy).
   GUESS: name. Allocates the items for capacity 4-byte elements (swv_NewArray of capacity * 4, a tail
   jump; r1 is set to 0, which swv_NewArray does not read); array is not read. Evidence: 0x01003a10 -
   0x01003a18 (the size, `mov r1, #0` / `b 0x0102cb54`). Verified against the binary under emulation
   (unicorn, callees stubbed): 6,000 cases with the other 35 array slots, the same. */
uint8 *AlignmentTrackerArray::allocate(int32 capacity)
{
  return (uint8 *)operator new(capacity << 2);
}

/* ==== 0x0100400C  (file offset 0x0400C)  swvReferencedFlagArray_Append =============================== */
/* GUESS: name. Appends the word *value to the M3G reader's referenced-flags array (the reader +0xb0, the
   stream's +0x20; swvReferencedFlagArray_*) (+0 its engine vtable, +4 the items, +8 the count, +0xc the
   capacity): when it is full, the capacity swv_GrowCapacity gives for count + 1 is asked of its vtable
   slot +4 (the grow: r0 the array, r1 the new capacity, r2 the count; Ghidra had passed two more,
   phantom); then the word stored at the count, which is incremented. The same code as swvByteArray_Append
   with a word store, one copy per array class. Its own r2 / r3 are not read: Ghidra had added them. No
   result (r0 is the item address): void. Its callers add one flag per object table entry: 1 (the word at
   0x01040134) for the header object, 0 (the word at 0x01040138) for the null entry and every object read
   (swvM3GReader_InitObjectTable, swvM3GReader_ReadHeaderObject, swvM3GReader_ReadObject,
   swvM3GReader_ReadExternalReferenceObject). Evidence: 0x0100400c - 0x01004068 (`ldr r0, [r0, #8]` / `ldr
   r1, [r4, #0xc]` / `cmp` / `bne`, `add r0, r0, #1` / `bl 0x0102df78`, `ldr r2, [r0, #4]` / `add r3, r2,
   r0` / `blx r3`, `add r1, r0, #1` / `str r1, [r4, #8]`, `add r0, r1, r0, lsl #2` / `ldr r1, [r5]` / `str
   r1, [r0]`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the
   others of its round, the same. */
void ReferencedFlagArray::append(const uint32 *value)
{
  int32 theCount;

  if (count == capacity) {
    this->reserve(swv::growCapacity(count + 1, capacity), count);
  }
  theCount = count;
  count = theCount + 1;
  ((uint32 *)items)[theCount] = *value;
}

/* ==== 0x0100406C  (file offset 0x0406C)  swvIntArray_Append ========================================== */
/* GUESS: name. Appends the word *value to an engine int array (swvIntArray_*) (+0 its engine vtable, +4
   the items, +8 the count, +0xc the capacity): when it is full, the capacity swv_GrowCapacity gives for
   count + 1 is asked of its vtable slot +4 (the grow: r0 the array, r1 the new capacity, r2 the count;
   Ghidra had passed two more, phantom); then the word stored at the count, which is incremented. The same
   code as swvByteArray_Append with a word store, one copy per array class. Its own r2 / r3 are not read:
   Ghidra had added them. No result (r0 is the item address): void. Callers: swvM3GReader_CollectRoots (the
   reader +0xc0, the unreferenced object indices) and swvM3GReader_ReadExternalReferenceObject (+0xd0, the
   external reference's index). Evidence: 0x0100406c - 0x010040c8 (`ldr r0, [r0, #8]` / `ldr r1, [r4,
   #0xc]` / `cmp` / `bne`, `add r0, r0, #1` / `bl 0x0102df78`, `ldr r2, [r0, #4]` / `add r3, r2, r0` / `blx
   r3`, `add r1, r0, #1` / `str r1, [r4, #8]`, `add r0, r1, r0, lsl #2` / `ldr r1, [r5]` / `str r1, [r0]`).
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of
   its round, the same. */
void IntArray::append(const uint32 *value)
{
  int32 theCount;

  if (count == capacity) {
    this->reserve(swv::growCapacity(count + 1, capacity), count);
  }
  theCount = count;
  count = theCount + 1;
  ((int32 *)items)[theCount] = *value;
}

/* ==== 0x010040CC  (file offset 0x040CC)  swvByteArray_Append ========================================= */
/* GUESS: name. Appends the byte *value to the engine byte array array (+0 its engine vtable, +4 the bytes,
   +8 the count, +0xc the capacity): when it is full, the capacity swv_GrowCapacity gives for count + 1 is
   asked of its vtable slot +4 (the grow: r0 the array, r1 the new capacity, r2 the count; Ghidra had
   passed two more, phantom); then the byte stored at the count, which is incremented. Its own r2 / r3 are
   not read: Ghidra had added them. No result (r0 is the byte address): void. Only swvM3G_ReadString calls
   it. Evidence: 0x010040cc - 0x01004128 (`ldr r0, [r0, #8]` / `ldr r1, [r4, #0xc]` / `cmp` / `bne`, `add
   r0, r0, #1` / `bl 0x0102df78`, `ldr r2, [r0, #4]` / `add r3, r2, r0` / `blx r3`, `add r1, r0, #1` / `str
   r1, [r4, #8]`, `ldrb r1, [r5]` / `strb r1, [r0]`). Verified against the binary under emulation (unicorn,
   callees stubbed): 7,000 cases with the others of its round, the same. */
void ByteArray::append(const uint8 *value)
{
  int32 theCount;

  if (count == capacity) {
    this->reserve(swv::growCapacity(count + 1, capacity), count);
  }
  theCount = count;
  count = theCount + 1;
  (items)[theCount] = *value;
}

/* ==== 0x0100412C  (file offset 0x0412C)  swvM3GObjectTable_Append ==================================== */
/* GUESS: name. Appends the word *value to the M3G reader's object table (the reader +0xa0, the stream's
   +0x1c; swvM3GObjectTable_*) (+0 its engine vtable, +4 the items, +8 the count, +0xc the capacity): when
   it is full, the capacity swv_GrowCapacity gives for count + 1 is asked of its vtable slot +4 (the grow:
   r0 the array, r1 the new capacity, r2 the count; Ghidra had passed two more, phantom); then the word
   stored at the count, which is incremented. The same code as swvByteArray_Append with a word store, one
   copy per array class. Its own r2 / r3 are not read: Ghidra had added them. No result (r0 is the item
   address): void. Its callers add the null entry (0) and every object read (swvM3GReader_InitObjectTable,
   swvM3GReader_ReadHeaderObject, swvM3GReader_ReadObject, swvM3GReader_ReadExternalReferenceObject).
   Evidence: 0x0100412c - 0x01004188 (`ldr r0, [r0, #8]` / `ldr r1, [r4, #0xc]` / `cmp` / `bne`, `add r0,
   r0, #1` / `bl 0x0102df78`, `ldr r2, [r0, #4]` / `add r3, r2, r0` / `blx r3`, `add r1, r0, #1` / `str r1,
   [r4, #8]`, `add r0, r1, r0, lsl #2` / `ldr r1, [r5]` / `str r1, [r0]`). Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
void M3GObjectTable::append(const uint32 *value)
{
  int32 theCount;

  if (count == capacity) {
    this->reserve(swv::growCapacity(count + 1, capacity), count);
  }
  theCount = count;
  count = theCount + 1;
  ((uint32 *)items)[theCount] = *value;
}

/* ==== 0x0100418C  (file offset 0x0418C)  swvSkin_AppendBoneSet ======================================= */
/* GUESS: name. Appends a copy of the bone set boneSet (SwvSkinBoneSet, 0x4c bytes: the indices, the
   0x44-byte transform, the weight scale) to the list list (a SkinnedMesh's +0xd0: vtable +0, array +4,
   count +8, capacity +0xc) and returns the new entry: a full list is first grown through its virtual slot
   +4 to swv_GrowCapacity(count + 1, capacity); the entry is swvSkin_BoneSetAt(list, old count), filled by
   a tail jump to swvSkin_CopyBoneSet (0x01027b40; Ghidra had pasted its code here). Called by
   swvSkin_BuildBoneSets (the template) and swvSkin_FindOrAddBoneSet. Evidence: 0x0100418c - 0x010041e8
   (`cmp r0, r1` / `bne`, `add r0, r0, #1` with r1 still the capacity for `bl 0x0102df78` (Ghidra had
   dropped it), r1 its result and r2 the count for the `blx r3`, `ldr r1, [r4, #8]` / `add r0, r1, #1` /
   `str`, r1 the old count for `bl 0x0102cc80` (dropped too), `mov r1, r5` / `b 0x01027b40`). */
SkinBoneSet *SkinBoneSetArray::appendBoneSet(const SkinBoneSet *boneSet)
{
  int32 theCount = count;

  if (theCount == capacity) {
    /* engine virtual call, slot +0x4: one of the 18 functions the static engine vtables put there (by the
       object's class); here the this's grow (the new capacity, the theCount) */
    this->reserve(swv::growCapacity(theCount + 1, capacity), count);
  }
  theCount = count;
  count = theCount + 1;
  return ((SkinBoneSet *)boneSetAt(theCount))->copyBoneSet(boneSet);
}

/* ==== 0x01008754  (file offset 0x08754)  swvReferencedFlagArray_Move ================================= */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x8 of the engine ReferencedFlagArray's vtable 0x01001EC0 (swvReferencedFlagArray_Destroy). GUESS:
   name. Moves count 4-byte elements from source to destination (array is not read): when the two ranges do
   not overlap with one memory copy (thunk_swv_memcpy, a tail jump at 0x01008774), otherwise element by
   element, back to front when destination is above source. r0 is left as the copy or the loop leaves it,
   hence void. Evidence: 0x01008754 - 0x010087a8 (`bls` / `b 0x01039dec`, the two loops). Verified against
   the binary under emulation (unicorn, callees stubbed): 5,500 cases with the other 54 functions of
   its round, the same. */
void ReferencedFlagArray::move(uint8 *sourceBytes, uint8 *destinationBytes, int32 count)
{
  uint32 *source = (uint32 *)sourceBytes;
  uint32 *destination = (uint32 *)destinationBytes;
  uint32 *sourceEnd = source + count;
  uint32 *destinationEnd = destination + count;

  if (destinationEnd <= source || sourceEnd <= destination) {
    memcpy(destination, source, count * 4);
    return;
  }
  if (source < destination) {
    while (sourceEnd != source) {
      sourceEnd = sourceEnd - 1;
      destinationEnd = destinationEnd - 1;
      *destinationEnd = *sourceEnd;
    }
  }
  else if (source != destination) {
    while (source != sourceEnd) {
      *destination = *source;
      destination = destination + 1;
      source = source + 1;
    }
  }
}

/* ==== 0x010087AC  (file offset 0x087AC)  swvWordArray_Move =========================================== */
/* A routine Ghidra has no function for, reached only through slot +0x8 of the engine word array's
   vtable 0x01001ED4; written from its disassembly. GUESS: name. Moves count 4-byte elements from source
   to destination (array is not read): when the two ranges do not overlap with one memory copy
   (thunk_swv_memcpy, a tail jump), otherwise a word at a time, back to front when destination is above
   source. r0 is left as the copy or the loop leaves it, hence void. Evidence: 0x010087ac - 0x01008800
   (`add ip, r2, r3, lsl #2` / `cmp ip, r1`, `addhi r2, r1, r3, lsl #2` / `cmphi r2, r0`, `bls
   0x01039dec`, `ldrne r0, [r2, #-4]!` / `strne r0, [ip, #-4]!` back to front, `ldrne r3, [r1], #4` /
   `strne r3, [r0], #4` front to back). */
void WordArray::move(uint8 *sourceBytes, uint8 *destinationBytes, int32 count)
{
  uint32 *source = (uint32 *)sourceBytes;
  uint32 *destination = (uint32 *)destinationBytes;
  uint32 *sourceEnd = source + count;
  uint32 *destinationEnd = destination + count;

  if (destinationEnd <= source || sourceEnd <= destination) {
    memcpy(destination, source, count * 4);
    return;
  }
  if (source < destination) {
    while (sourceEnd != source) {
      sourceEnd = sourceEnd - 1;
      destinationEnd = destinationEnd - 1;
      *destinationEnd = *sourceEnd;
    }
  }
  else if (source != destination) {
    while (source != sourceEnd) {
      *destination = *source;
      destination = destination + 1;
      source = source + 1;
    }
  }
}

/* ==== 0x01008804  (file offset 0x08804)  swvIntArray_Move ============================================ */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x8 of the engine IntArray's vtable 0x01001EE8 (swvIntArray_Destroy). GUESS: name. Moves count
   4-byte elements from source to destination (array is not read): when the two ranges do not overlap with
   one memory copy (thunk_swv_memcpy, a tail jump at 0x01008824), otherwise element by element, back to
   front when destination is above source. r0 is left as the copy or the loop leaves it, hence void.
   Evidence: 0x01008804 - 0x01008858 (`bls` / `b 0x01039dec`, the two loops). Verified against the binary
   under emulation (unicorn, callees stubbed): 6,000 cases with the other 35 array slots, the same. */
void IntArray::move(uint8 *sourceBytes, uint8 *destinationBytes, int32 count)
{
  uint32 *source = (uint32 *)sourceBytes;
  uint32 *destination = (uint32 *)destinationBytes;
  uint32 *sourceEnd = source + count;
  uint32 *destinationEnd = destination + count;

  if (destinationEnd <= source || sourceEnd <= destination) {
    memcpy(destination, source, count * 4);
    return;
  }
  if (source < destination) {
    while (sourceEnd != source) {
      sourceEnd = sourceEnd - 1;
      destinationEnd = destinationEnd - 1;
      *destinationEnd = *sourceEnd;
    }
  }
  else if (source != destination) {
    while (source != sourceEnd) {
      *destination = *source;
      destination = destination + 1;
      source = source + 1;
    }
  }
}

/* ==== 0x0100885C  (file offset 0x0885C)  swvFixedArray_Move ========================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x8 of the engine FixedArray's vtable 0x01001EFC (swvFixedArray_Destroy). GUESS: name. Moves count
   4-byte elements from source to destination (array is not read): when the two ranges do not overlap with
   one memory copy (thunk_swv_memcpy, a tail jump at 0x01008884), otherwise element by element, back to
   front when destination is above source. r0 is left as the copy or the loop leaves it, hence void.
   Evidence: 0x0100885c - 0x010088c8 (`bls` / `b 0x01039dec`, the two loops). Verified against the binary
   under emulation (unicorn, callees stubbed): 6,000 cases with the other 35 array slots, the same. */
void FixedArray::move(uint8 *sourceBytes, uint8 *destinationBytes, int32 count)
{
  uint32 *source = (uint32 *)sourceBytes;
  uint32 *destination = (uint32 *)destinationBytes;
  uint32 *sourceEnd = source + count;
  uint32 *destinationEnd = destination + count;

  if (destinationEnd <= source || sourceEnd <= destination) {
    memcpy(destination, source, count * 4);
    return;
  }
  if (source < destination) {
    while (sourceEnd != source) {
      sourceEnd = sourceEnd - 1;
      destinationEnd = destinationEnd - 1;
      *destinationEnd = *sourceEnd;
    }
  }
  else if (source != destination) {
    while (source != sourceEnd) {
      *destination = *source;
      destination = destination + 1;
      source = source + 1;
    }
  }
}

/* ==== 0x010088CC  (file offset 0x088CC)  swvByteArray_Move =========================================== */
/* A routine Ghidra has no function for, reached only through slot +0x8 of the engine byte array's
   vtable 0x01001FAC; written from its disassembly. GUESS: name. Moves count bytes from source to
   destination (array is not read): when the two ranges do not overlap with one memory copy
   (thunk_swv_memcpy, a tail jump), otherwise a byte at a time, back to front when destination is above
   source. r0 is left as the copy or the loop leaves it, hence void. Evidence: 0x010088cc - 0x01008938
   (`add ip, r0, r3` / `cmp ip, r1` / `bls`, `add r3, r1, r2` / `cmp r3, r0` / `bhi`, `b 0x01039dec`,
   `ldrb r0, [r3, #-1]!` / `strb r0, [ip, #-1]!` back to front, `ldrb r2, [r1], #1` / `strb r2, [r0],
   #1` front to back). */
void ByteArray::move(uint8 *source, uint8 *destination, int32 count)
{
  uint8 *sourceEnd = source + count;
  uint8 *destinationEnd = destination + count;

  if (destinationEnd <= source || sourceEnd <= destination) {
    memcpy(destination, source, count * 1);
    return;
  }
  if (source < destination) {
    while (sourceEnd != source) {
      sourceEnd = sourceEnd - 1;
      destinationEnd = destinationEnd - 1;
      *destinationEnd = *sourceEnd;
    }
  }
  else if (source != destination) {
    while (source != sourceEnd) {
      *destination = *source;
      destination = destination + 1;
      source = source + 1;
    }
  }
}

/* ==== 0x0100893C  (file offset 0x0893C)  swvHalfwordArray_Move ======================================= */
/* A routine Ghidra has no function for, reached only through slot +0x8 of the engine halfword array's
   vtable 0x01001FC0; written from its disassembly. GUESS: name. Moves count 2-byte elements from source
   to destination (array is not read): when the two ranges do not overlap with one memory copy
   (thunk_swv_memcpy, a tail jump), otherwise a halfword at a time, back to front when destination is
   above source. r0 is left as the copy or the loop leaves it, hence void. Evidence: 0x0100893c -
   0x010089a8 (`add ip, r2, r3, lsl #1` / `cmp ip, r1` / `bls`, `add r2, r1, r3, lsl #1` / `cmp r2, r0`
   / `bhi`, `b 0x01039dec`, `ldrh r0, [r2, #-2]!` / `strh r0, [ip, #-2]!` back to front, `ldrh r3, [r1],
   #2` / `strh r3, [r0], #2` front to back). */
void HalfwordArray::move(uint8 *sourceBytes, uint8 *destinationBytes, int32 count)
{
  uint16 *source = (uint16 *)sourceBytes;
  uint16 *destination = (uint16 *)destinationBytes;
  uint16 *sourceEnd = source + count;
  uint16 *destinationEnd = destination + count;

  if (destinationEnd <= source || sourceEnd <= destination) {
    memcpy(destination, source, count * 2);
    return;
  }
  if (source < destination) {
    while (sourceEnd != source) {
      sourceEnd = sourceEnd - 1;
      destinationEnd = destinationEnd - 1;
      *destinationEnd = *sourceEnd;
    }
  }
  else if (source != destination) {
    while (source != sourceEnd) {
      *destination = *source;
      destination = destination + 1;
      source = source + 1;
    }
  }
}

/* ==== 0x010089AC  (file offset 0x089AC)  swvDoublewordArray_Move ===================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x8 of the engine DoublewordArray's vtable 0x01002348 (swvDoublewordArray_Destroy). GUESS: name.
   Moves count 8-byte elements from source to destination (array is not read): when the two ranges do not
   overlap with one memory copy (thunk_swv_memcpy, a tail jump at 0x010089cc), otherwise an element at a
   time (its words all read, then written, so a source and destination less than an element apart give what
   the binary gives), back to front when destination is above source. r0 is left as the copy or the loop
   leaves it, hence void. Evidence: 0x010089ac - 0x01008a18 (`bls` / `b 0x01039dec`; `ldmdbne r2!, {r0,
   r3}` / `stmdbne ip!, {r0, r3}` back to front). Verified against the binary under emulation (unicorn,
   callees stubbed): 6,000 cases with the other 35 array slots, the same. */
void DoublewordArray::move(uint8 *source, uint8 *destination, int32 count)
{
  uint8 *sourceEnd = source + count * 8;
  uint8 *destinationEnd = destination + count * 8;
  uint32 element[2];
  int32 k;

  if (destinationEnd <= source || sourceEnd <= destination) {
    memcpy(destination, source, count * 8);
    return;
  }
  if (source < destination) {
    while (sourceEnd != source) {
      sourceEnd = sourceEnd - 8;
      destinationEnd = destinationEnd - 8;
      for (k = 0; k < 2; k++)
        element[k] = ((uint32 *)sourceEnd)[k];
      for (k = 0; k < 2; k++)
        ((uint32 *)destinationEnd)[k] = element[k];
    }
  }
  else if (source != destination) {
    while (source != sourceEnd) {
      for (k = 0; k < 2; k++)
        element[k] = ((uint32 *)source)[k];
      for (k = 0; k < 2; k++)
        ((uint32 *)destination)[k] = element[k];
      destination = destination + 8;
      source = source + 8;
    }
  }
}

/* ==== 0x01008A1C  (file offset 0x08A1C)  swvAlignmentNodeArray_Move ================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x8 of the engine AlignmentNodeArray's vtable 0x010023CC (swvAlignmentNodeArray_Destroy). GUESS:
   name. Moves count 4-byte elements from source to destination (array is not read): when the two ranges do
   not overlap with one memory copy (thunk_swv_memcpy, a tail jump at 0x01008a3c), otherwise element by
   element, back to front when destination is above source. r0 is left as the copy or the loop leaves it,
   hence void. Evidence: 0x01008a1c - 0x01008a70 (`bls` / `b 0x01039dec`, the two loops). Verified against
   the binary under emulation (unicorn, callees stubbed): 6,000 cases with the other 35 array slots,
   the same. */
void AlignmentNodeArray::move(uint8 *sourceBytes, uint8 *destinationBytes, int32 count)
{
  uint32 *source = (uint32 *)sourceBytes;
  uint32 *destination = (uint32 *)destinationBytes;
  uint32 *sourceEnd = source + count;
  uint32 *destinationEnd = destination + count;

  if (destinationEnd <= source || sourceEnd <= destination) {
    memcpy(destination, source, count * 4);
    return;
  }
  if (source < destination) {
    while (sourceEnd != source) {
      sourceEnd = sourceEnd - 1;
      destinationEnd = destinationEnd - 1;
      *destinationEnd = *sourceEnd;
    }
  }
  else if (source != destination) {
    while (source != sourceEnd) {
      *destination = *source;
      destination = destination + 1;
      source = source + 1;
    }
  }
}

/* ==== 0x01008A74  (file offset 0x08A74)  swvGraphics3DLightTransformArray_Move ======================= */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x8 of the engine Graphics3DLightTransformArray's vtable 0x010023E4
   (swvGraphics3DLightTransformArray_Destroy). GUESS: name. Moves count 68-byte elements from source to
   destination (array is not read): when the two ranges do not overlap with one memory copy
   (thunk_swv_memcpy, a tail jump at 0x01008aa4), otherwise through swv_Matrix4Assign (destination, source)
   per element, back to front when destination is above source. r0 is left as the copy or the loop leaves
   it, hence void. Evidence: 0x01008a74 - 0x01008af8 (`bls` / `b 0x01039dec`, the two loops). Verified
   against the binary under emulation (unicorn, callees stubbed): 6,000 cases with the other 35 array
   slots, the same. */
void Graphics3DLightTransformArray::move(uint8 *source, uint8 *destination, int32 count)
{
  uint8 *sourceEnd = source + count * 68;
  uint8 *destinationEnd = destination + count * 68;

  if (destinationEnd <= source || sourceEnd <= destination) {
    memcpy(destination, source, count * 68);
    return;
  }
  if (source < destination) {
    while (sourceEnd != source) {
      sourceEnd = sourceEnd - 68;
      destinationEnd = destinationEnd - 68;
      swv::matrix4Assign((Matrix4 *)destinationEnd, (const Matrix4 *)sourceEnd);
    }
  }
  else if (source != destination) {
    while (source != sourceEnd) {
      swv::matrix4Assign((Matrix4 *)destination, (const Matrix4 *)source);
      destination = destination + 68;
      source = source + 68;
    }
  }
}

/* ==== 0x01008AFC  (file offset 0x08AFC)  swvGraphics3DLightArray_Move ================================ */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x8 of the engine Graphics3DLightArray's vtable 0x010023F8 (swvGraphics3DLightArray_Destroy).
   GUESS: name. Moves count 4-byte elements from source to destination (array is not read): when the two
   ranges do not overlap with one memory copy (thunk_swv_memcpy, a tail jump at 0x01008b1c), otherwise
   element by element, back to front when destination is above source. r0 is left as the copy or the loop
   leaves it, hence void. Evidence: 0x01008afc - 0x01008b50 (`bls` / `b 0x01039dec`, the two loops).
   Verified against the binary under emulation (unicorn, callees stubbed): 6,000 cases with the other
   35 array slots, the same. */
void Graphics3DLightArray::move(uint8 *sourceBytes, uint8 *destinationBytes, int32 count)
{
  uint32 *source = (uint32 *)sourceBytes;
  uint32 *destination = (uint32 *)destinationBytes;
  uint32 *sourceEnd = source + count;
  uint32 *destinationEnd = destination + count;

  if (destinationEnd <= source || sourceEnd <= destination) {
    memcpy(destination, source, count * 4);
    return;
  }
  if (source < destination) {
    while (sourceEnd != source) {
      sourceEnd = sourceEnd - 1;
      destinationEnd = destinationEnd - 1;
      *destinationEnd = *sourceEnd;
    }
  }
  else if (source != destination) {
    while (source != sourceEnd) {
      *destination = *source;
      destination = destination + 1;
      source = source + 1;
    }
  }
}

/* ==== 0x01008B54  (file offset 0x08B54)  swvLightArray_Move ========================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x8 of the engine light array's vtable 0x010024C4 (swvLightArray_Destroy). GUESS: name. The same
   body as swvWordArray_Move: moves count 4-byte elements from source to destination (array is not read):
   when the two ranges do not overlap with one memory copy (thunk_swv_memcpy, a tail jump at 0x01008b74),
   otherwise a word at a time, back to front when destination is above source. r0 is left as the copy or
   the loop leaves it, hence void. Evidence: 0x01008b54 - 0x01008ba8 (`add ip, r2, r3, lsl #2` / `cmp ip,
   r1`, `addhi r2, r1, r3, lsl #2` / `cmphi r2, r0`, `bls 0x01039dec`, `ldrne r0, [r2, #-4]!` / `strne r0,
   [ip, #-4]!` back to front, `ldrne r3, [r1], #4` / `strne r3, [r0], #4` front to back). Verified against
   the binary under emulation (unicorn, callees stubbed): 3,000 cases with the other eight, the same.
   */
void LightArray::move(uint8 *sourceBytes, uint8 *destinationBytes, int32 count)
{
  uint32 *source = (uint32 *)sourceBytes;
  uint32 *destination = (uint32 *)destinationBytes;
  uint32 *sourceEnd = source + count;
  uint32 *destinationEnd = destination + count;

  if (destinationEnd <= source || sourceEnd <= destination) {
    memcpy(destination, source, count * 4);
    return;
  }
  if (source < destination) {
    while (sourceEnd != source) {
      sourceEnd = sourceEnd - 1;
      destinationEnd = destinationEnd - 1;
      *destinationEnd = *sourceEnd;
    }
  }
  else if (source != destination) {
    while (source != sourceEnd) {
      *destination = *source;
      destination = destination + 1;
      source = source + 1;
    }
  }
}

/* ==== 0x01008BAC  (file offset 0x08BAC)  swvVec3Array_Move =========================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x8 of the engine Vec3 array's vtable 0x010024DC (swvVec3Array_Destroy). GUESS: name. Moves count
   12-byte x, y, z vectors from source to destination (array is not read): when the two ranges do not
   overlap with one memory copy (thunk_swv_memcpy, a tail jump at 0x01008bdc), otherwise a vector (three
   words) at a time, back to front when destination is above source. r0 is left as the copy or the loop
   leaves it, hence void. Evidence: 0x01008bac - 0x01008c50 (`add r2, r3, r3, lsl #1` / `add ip, r0, r2,
   lsl #2` / `cmp ip, r1`, `cmp r2, r0` / `bhi`, `b 0x01039dec`, `ldr r0, [r2, #-0xc]!` / `str r0, [ip,
   #-0xc]!` and the words at +4 / +8 back to front, `ldr lr, [ip]` / `str lr, [r3]` and +4 / +8 with `add
   r1, r1, #0xc` / `add r0, r0, #0xc` front to back). Verified against the binary under emulation (unicorn,
   callees stubbed): 3,000 cases with the other eight, the same. */
void Vec3Array::move(uint8 *source, uint8 *destination, int32 count)
{
  uint8 *sourceEnd = source + count * 12;
  uint8 *destinationEnd = destination + count * 12;
  int32 k;

  if (destinationEnd <= source || sourceEnd <= destination) {
    memcpy(destination, source, count * 12);
    return;
  }
  if (source < destination) {
    while (sourceEnd != source) {
      sourceEnd = sourceEnd - 12;
      destinationEnd = destinationEnd - 12;
      for (k = 0; k < 3; k++)
        ((uint32 *)destinationEnd)[k] = ((uint32 *)sourceEnd)[k];
    }
  }
  else if (source != destination) {
    while (source != sourceEnd) {
      for (k = 0; k < 3; k++)
        ((uint32 *)destination)[k] = ((uint32 *)source)[k];
      destination = destination + 12;
      source = source + 12;
    }
  }
}

/* ==== 0x01008C54  (file offset 0x08C54)  swvVertexStageEntryArray_Move =============================== */
/* GUESS: name. Reached only through slot +0x8 of the engine VertexStageEntryArray's vtable 0x010024F0
   (swvVertexStageEntryArray_Destroy). Moves count 0x50-byte entries from source to destination (array is
   not read): when the two ranges do not overlap with one memory copy (thunk_swv_memcpy, a tail jump at
   0x01008c84), otherwise an entry at a time with swv_memcpy_word_aligned, back to front when destination
   is above source. r0 is left as the copy or the last swv_memcpy_word_aligned leaves it, hence void
   (Ghidra and swv21brew.c had returned it). Evidence: 0x01008c54 - 0x01008ce8 (`bls 0x01039dec`, the two
   loops with `mov r2, #0x50` / `bl 0x01000188`). Verified against the binary under emulation (unicorn,
   callees stubbed): 5,500 cases with the other 54 functions of its round, the same. */
void VertexStageEntryArray::move(uint8 *source, uint8 *destination, int32 count)
{
  uint8 *sourceEnd = source + count * 0x50;
  uint8 *destinationEnd = destination + count * 0x50;

  if (destinationEnd <= source || sourceEnd <= destination) {
    memcpy(destination, source, count * 0x50);
    return;
  }
  if (source < destination) {
    while (sourceEnd != source) {
      sourceEnd = sourceEnd - 0x50;
      destinationEnd = destinationEnd - 0x50;
      memcpy(destinationEnd, sourceEnd, 0x50);
    }
  }
  else if (source != destination) {
    while (source != sourceEnd) {
      memcpy(destination, source, 0x50);
      destination = destination + 0x50;
      source = source + 0x50;
    }
  }
}

/* ==== 0x01008CEC  (file offset 0x08CEC)  swvReferenceArray_Move ====================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x8 of the engine ReferenceArray's vtable 0x01002504 (swvReferenceArray_Destroy). GUESS: name.
   Moves count 4-byte elements from source to destination (array is not read): when the two ranges do not
   overlap with one memory copy (thunk_swv_memcpy, a tail jump at 0x01008d0c), otherwise element by
   element, back to front when destination is above source. r0 is left as the copy or the loop leaves it,
   hence void. Evidence: 0x01008cec - 0x01008d40 (`bls` / `b 0x01039dec`, the two loops). Verified against
   the binary under emulation (unicorn, callees stubbed): 5,500 cases with the other 54 functions of
   its round, the same. */
void ReferenceArray::move(uint8 *sourceBytes, uint8 *destinationBytes, int32 count)
{
  uint32 *source = (uint32 *)sourceBytes;
  uint32 *destination = (uint32 *)destinationBytes;
  uint32 *sourceEnd = source + count;
  uint32 *destinationEnd = destination + count;

  if (destinationEnd <= source || sourceEnd <= destination) {
    memcpy(destination, source, count * 4);
    return;
  }
  if (source < destination) {
    while (sourceEnd != source) {
      sourceEnd = sourceEnd - 1;
      destinationEnd = destinationEnd - 1;
      *destinationEnd = *sourceEnd;
    }
  }
  else if (source != destination) {
    while (source != sourceEnd) {
      *destination = *source;
      destination = destination + 1;
      source = source + 1;
    }
  }
}

/* ==== 0x01008D44  (file offset 0x08D44)  swvClipVertexArray_Move ===================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x8 of the engine ClipVertexArray's vtable 0x01002518 (swvClipVertexArray_Destroy). GUESS: name.
   Moves count 68-byte elements from source to destination (array is not read): when the two ranges do not
   overlap with one memory copy (thunk_swv_memcpy, a tail jump at 0x01008d74), otherwise the 17 words of
   each element in groups, each read before it is written (the binary's single words for the first three,
   then ldm / stm of 4, 4, 4 and 2 registers: an overlap smaller than an element gives what the binary
   gives), back to front when destination is above source. r0 is left as the copy or the loop leaves it,
   hence void. Evidence: 0x01008d44 - 0x01008e40 (`bls` / `b 0x01039dec`, the two loops). Verified against
   the binary under emulation (unicorn, callees stubbed): 5,500 cases with the other 54 functions of
   its round, the same. */
void ClipVertexArray::move(uint8 *source, uint8 *destination, int32 count)
{
  uint8 *sourceEnd = source + count * 68;
  uint8 *destinationEnd = destination + count * 68;
  uint32 element[4];
  int32 k;
  int32 j;
  int32 n;

  if (destinationEnd <= source || sourceEnd <= destination) {
    memcpy(destination, source, count * 68);
    return;
  }
  if (source < destination) {
    while (sourceEnd != source) {
      sourceEnd = sourceEnd - 68;
      destinationEnd = destinationEnd - 68;
      for (k = 0; k < 17; k += n) {
        n = k < 3 ? 1 : (k < 15 ? 4 : 2);
        for (j = 0; j < n; j++)
          element[j] = ((uint32 *)sourceEnd)[k + j];
        for (j = 0; j < n; j++)
          ((uint32 *)destinationEnd)[k + j] = element[j];
      }
    }
  }
  else if (source != destination) {
    while (source != sourceEnd) {
      for (k = 0; k < 17; k += n) {
        n = k < 3 ? 1 : (k < 15 ? 4 : 2);
        for (j = 0; j < n; j++)
          element[j] = ((uint32 *)source)[k + j];
        for (j = 0; j < n; j++)
          ((uint32 *)destination)[k + j] = element[j];
      }
      destination = destination + 68;
      source = source + 68;
    }
  }
}

/* ==== 0x01008E44  (file offset 0x08E44)  swvAppearanceArray_Move ===================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x8 of the engine AppearanceArray's vtable 0x0100252C (swvAppearanceArray_Destroy). GUESS: name.
   Moves count 4-byte elements from source to destination (array is not read): when the two ranges do not
   overlap with one memory copy (thunk_swv_memcpy, a tail jump at 0x01008e64), otherwise element by
   element, back to front when destination is above source. r0 is left as the copy or the loop leaves it,
   hence void. Evidence: 0x01008e44 - 0x01008e98 (`bls` / `b 0x01039dec`, the two loops). Verified against
   the binary under emulation (unicorn, callees stubbed): 5,500 cases with the other 54 functions of
   its round, the same. */
void AppearanceArray::move(uint8 *sourceBytes, uint8 *destinationBytes, int32 count)
{
  uint32 *source = (uint32 *)sourceBytes;
  uint32 *destination = (uint32 *)destinationBytes;
  uint32 *sourceEnd = source + count;
  uint32 *destinationEnd = destination + count;

  if (destinationEnd <= source || sourceEnd <= destination) {
    memcpy(destination, source, count * 4);
    return;
  }
  if (source < destination) {
    while (sourceEnd != source) {
      sourceEnd = sourceEnd - 1;
      destinationEnd = destinationEnd - 1;
      *destinationEnd = *sourceEnd;
    }
  }
  else if (source != destination) {
    while (source != sourceEnd) {
      *destination = *source;
      destination = destination + 1;
      source = source + 1;
    }
  }
}

/* ==== 0x01008E9C  (file offset 0x08E9C)  swvCleanupObjectArray_Move ================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x8 of the engine CleanupObjectArray's vtable 0x01002540 (swvCleanupObjectArray_Destroy). GUESS:
   name. Moves count 4-byte elements from source to destination (array is not read): when the two ranges do
   not overlap with one memory copy (thunk_swv_memcpy, a tail jump at 0x01008ebc), otherwise element by
   element, back to front when destination is above source. r0 is left as the copy or the loop leaves it,
   hence void. Evidence: 0x01008e9c - 0x01008ef0 (`bls` / `b 0x01039dec`, the two loops). Verified against
   the binary under emulation (unicorn, callees stubbed): 5,500 cases with the other 54 functions of
   its round, the same. */
void CleanupObjectArray::move(uint8 *sourceBytes, uint8 *destinationBytes, int32 count)
{
  uint32 *source = (uint32 *)sourceBytes;
  uint32 *destination = (uint32 *)destinationBytes;
  uint32 *sourceEnd = source + count;
  uint32 *destinationEnd = destination + count;

  if (destinationEnd <= source || sourceEnd <= destination) {
    memcpy(destination, source, count * 4);
    return;
  }
  if (source < destination) {
    while (sourceEnd != source) {
      sourceEnd = sourceEnd - 1;
      destinationEnd = destinationEnd - 1;
      *destinationEnd = *sourceEnd;
    }
  }
  else if (source != destination) {
    while (source != sourceEnd) {
      *destination = *source;
      destination = destination + 1;
      source = source + 1;
    }
  }
}

/* ==== 0x01008EF4  (file offset 0x08EF4)  swvIndexBufferArray_Move ==================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x8 of the engine IndexBufferArray's vtable 0x0100255C (swvIndexBufferArray_Destroy). GUESS: name.
   Moves count 4-byte elements from source to destination (array is not read): when the two ranges do not
   overlap with one memory copy (thunk_swv_memcpy, a tail jump at 0x01008f14), otherwise element by
   element, back to front when destination is above source. r0 is left as the copy or the loop leaves it,
   hence void. Evidence: 0x01008ef4 - 0x01008f48 (`bls` / `b 0x01039dec`, the two loops). Verified against
   the binary under emulation (unicorn, callees stubbed): 5,500 cases with the other 54 functions of
   its round, the same. */
void IndexBufferArray::move(uint8 *sourceBytes, uint8 *destinationBytes, int32 count)
{
  uint32 *source = (uint32 *)sourceBytes;
  uint32 *destination = (uint32 *)destinationBytes;
  uint32 *sourceEnd = source + count;
  uint32 *destinationEnd = destination + count;

  if (destinationEnd <= source || sourceEnd <= destination) {
    memcpy(destination, source, count * 4);
    return;
  }
  if (source < destination) {
    while (sourceEnd != source) {
      sourceEnd = sourceEnd - 1;
      destinationEnd = destinationEnd - 1;
      *destinationEnd = *sourceEnd;
    }
  }
  else if (source != destination) {
    while (source != sourceEnd) {
      *destination = *source;
      destination = destination + 1;
      source = source + 1;
    }
  }
}

/* ==== 0x01008F4C  (file offset 0x08F4C)  swvVertexStageVectorArray_Move ============================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x8 of the engine VertexStageVectorArray's vtable 0x01002570 (swvVertexStageVectorArray_Destroy).
   GUESS: name. Moves count 12-byte elements from source to destination (array is not read): when the two
   ranges do not overlap with one memory copy (thunk_swv_memcpy, a tail jump at 0x01008f7c), otherwise a
   word at a time, back to front when destination is above source. r0 is left as the copy or the loop
   leaves it, hence void. Evidence: 0x01008f4c - 0x01008ff0 (`bls` / `b 0x01039dec`, the two loops).
   Verified against the binary under emulation (unicorn, callees stubbed): 6,000 cases with the other
   35 array slots, the same. */
void VertexStageVectorArray::move(uint8 *source, uint8 *destination, int32 count)
{
  uint8 *sourceEnd = source + count * 12;
  uint8 *destinationEnd = destination + count * 12;
  int32 k;

  if (destinationEnd <= source || sourceEnd <= destination) {
    memcpy(destination, source, count * 12);
    return;
  }
  if (source < destination) {
    while (sourceEnd != source) {
      sourceEnd = sourceEnd - 12;
      destinationEnd = destinationEnd - 12;
      for (k = 0; k < 3; k++)
        ((uint32 *)destinationEnd)[k] = ((uint32 *)sourceEnd)[k];
    }
  }
  else if (source != destination) {
    while (source != sourceEnd) {
      for (k = 0; k < 3; k++)
        ((uint32 *)destination)[k] = ((uint32 *)source)[k];
      destination = destination + 12;
      source = source + 12;
    }
  }
}

/* ==== 0x01008FF4  (file offset 0x08FF4)  swvMorphTargetArray_Move ==================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x8 of the engine MorphTargetArray's vtable 0x01002584 (swvMorphTargetArray_Destroy). GUESS: name.
   Moves count 4-byte elements from source to destination (array is not read): when the two ranges do not
   overlap with one memory copy (thunk_swv_memcpy, a tail jump at 0x01009014), otherwise element by
   element, back to front when destination is above source. r0 is left as the copy or the loop leaves it,
   hence void. Evidence: 0x01008ff4 - 0x01009048 (`bls` / `b 0x01039dec`, the two loops). Verified against
   the binary under emulation (unicorn, callees stubbed): 6,000 cases with the other 35 array slots,
   the same. */
void MorphTargetArray::move(uint8 *sourceBytes, uint8 *destinationBytes, int32 count)
{
  uint32 *source = (uint32 *)sourceBytes;
  uint32 *destination = (uint32 *)destinationBytes;
  uint32 *sourceEnd = source + count;
  uint32 *destinationEnd = destination + count;

  if (destinationEnd <= source || sourceEnd <= destination) {
    memcpy(destination, source, count * 4);
    return;
  }
  if (source < destination) {
    while (sourceEnd != source) {
      sourceEnd = sourceEnd - 1;
      destinationEnd = destinationEnd - 1;
      *destinationEnd = *sourceEnd;
    }
  }
  else if (source != destination) {
    while (source != sourceEnd) {
      *destination = *source;
      destination = destination + 1;
      source = source + 1;
    }
  }
}

/* ==== 0x0100904C  (file offset 0x0904C)  swvM3GObjectTable_Move ====================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x8 of the engine M3GObjectTable's vtable 0x01002598 (swvM3GObjectTable_Destroy). GUESS: name.
   Moves count 4-byte elements from source to destination (array is not read): when the two ranges do not
   overlap with one memory copy (thunk_swv_memcpy, a tail jump at 0x0100906c), otherwise element by
   element, back to front when destination is above source. r0 is left as the copy or the loop leaves it,
   hence void. Evidence: 0x0100904c - 0x010090a0 (`bls` / `b 0x01039dec`, the two loops). Verified against
   the binary under emulation (unicorn, callees stubbed): 6,000 cases with the other 35 array slots,
   the same. */
void M3GObjectTable::move(uint8 *sourceBytes, uint8 *destinationBytes, int32 count)
{
  uint32 *source = (uint32 *)sourceBytes;
  uint32 *destination = (uint32 *)destinationBytes;
  uint32 *sourceEnd = source + count;
  uint32 *destinationEnd = destination + count;

  if (destinationEnd <= source || sourceEnd <= destination) {
    memcpy(destination, source, count * 4);
    return;
  }
  if (source < destination) {
    while (sourceEnd != source) {
      sourceEnd = sourceEnd - 1;
      destinationEnd = destinationEnd - 1;
      *destinationEnd = *sourceEnd;
    }
  }
  else if (source != destination) {
    while (source != sourceEnd) {
      *destination = *source;
      destination = destination + 1;
      source = source + 1;
    }
  }
}

/* ==== 0x010090A4  (file offset 0x090A4)  swvAnimationTrackArray_Move ================================= */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x8 of the engine AnimationTrackArray's vtable 0x010025AC (swvAnimationTrackArray_Destroy). GUESS:
   name. Moves count 4-byte elements from source to destination (array is not read): when the two ranges do
   not overlap with one memory copy (thunk_swv_memcpy, a tail jump at 0x010090c4), otherwise element by
   element, back to front when destination is above source. r0 is left as the copy or the loop leaves it,
   hence void. Evidence: 0x010090a4 - 0x010090f8 (`bls` / `b 0x01039dec`, the two loops). Verified against
   the binary under emulation (unicorn, callees stubbed): 5,500 cases with the other 54 functions of
   its round, the same. */
void AnimationTrackArray::move(uint8 *sourceBytes, uint8 *destinationBytes, int32 count)
{
  uint32 *source = (uint32 *)sourceBytes;
  uint32 *destination = (uint32 *)destinationBytes;
  uint32 *sourceEnd = source + count;
  uint32 *destinationEnd = destination + count;

  if (destinationEnd <= source || sourceEnd <= destination) {
    memcpy(destination, source, count * 4);
    return;
  }
  if (source < destination) {
    while (sourceEnd != source) {
      sourceEnd = sourceEnd - 1;
      destinationEnd = destinationEnd - 1;
      *destinationEnd = *sourceEnd;
    }
  }
  else if (source != destination) {
    while (source != sourceEnd) {
      *destination = *source;
      destination = destination + 1;
      source = source + 1;
    }
  }
}

/* ==== 0x010090FC  (file offset 0x090FC)  swvRendererLightArray_Move ================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x8 of the engine RendererLightArray's vtable 0x010025C0 (swvRendererLightArray_Destroy). GUESS:
   name. Moves count 144-byte elements from source to destination (array is not read): when the two ranges
   do not overlap with one memory copy (thunk_swv_memcpy, a tail jump at 0x0100912c), otherwise element by
   element (the first 7 words read together before they are written, the binary's ldm / stm, then the next
   9 a word at a time, the other 0x50 with swv_memcpy_word_aligned), back to front when destination is
   above source. r0 is left as the copy or the loop leaves it, hence void. Evidence: 0x010090fc -
   0x01009248 (`bls` / `b 0x01039dec`, the two loops). Verified against the binary under emulation
   (unicorn, callees stubbed): 5,500 cases with the other 54 functions of its round, the same. */
void RendererLightArray::move(uint8 *source, uint8 *destination, int32 count)
{
  uint8 *sourceEnd = source + count * 0x90;
  uint8 *destinationEnd = destination + count * 0x90;
  uint32 element[7];
  int32 k;

  if (destinationEnd <= source || sourceEnd <= destination) {
    memcpy(destination, source, count * 0x90);
    return;
  }
  if (source < destination) {
    while (sourceEnd != source) {
      sourceEnd = sourceEnd - 0x90;
      destinationEnd = destinationEnd - 0x90;
      for (k = 0; k < 7; k++)
        element[k] = ((uint32 *)sourceEnd)[k];
      for (k = 0; k < 7; k++)
        ((uint32 *)destinationEnd)[k] = element[k];
      for (k = 7; k < 0x10; k++)
        ((uint32 *)destinationEnd)[k] = ((uint32 *)sourceEnd)[k];
      memcpy(destinationEnd + 0x40, sourceEnd + 0x40, 0x50);
    }
  }
  else if (source != destination) {
    while (source != sourceEnd) {
      for (k = 0; k < 7; k++)
        element[k] = ((uint32 *)source)[k];
      for (k = 0; k < 7; k++)
        ((uint32 *)destination)[k] = element[k];
      for (k = 7; k < 0x10; k++)
        ((uint32 *)destination)[k] = ((uint32 *)source)[k];
      memcpy(destination + 0x40, source + 0x40, 0x50);
      destination = destination + 0x90;
      source = source + 0x90;
    }
  }
}

/* ==== 0x0100924C  (file offset 0x0924C)  swvCleanupFrameArray_Move =================================== */
/* A routine Ghidra has no function for, and which swv21brew.c lacked until now
   (CreateHandWrittenFunctions.java makes it), reached only through slot +0x8 of the engine
   CleanupFrameArray's vtable 0x010025D4 (swvCleanupFrameArray_Destroy). GUESS: name. Moves count frame
   pointers from source to destination (array is not read): when the two ranges do not overlap with one
   memory copy (thunk_swv_memcpy, a tail jump at 0x0100926c), otherwise element by element, back to front
   when destination is above source. r0 is left as the copy or the loop leaves it, hence void. Evidence:
   0x0100924c - 0x010092a0 (`bls 0x01039dec`, the two loops). Verified against the binary under emulation
   (unicorn, callees stubbed): 5,500 cases with the other 54 functions of its round, the same. */
void CleanupFrameArray::move(uint8 *sourceBytes, uint8 *destinationBytes, int32 count)
{
  uint32 *source = (uint32 *)sourceBytes;
  uint32 *destination = (uint32 *)destinationBytes;
  uint32 *sourceEnd = source + count;
  uint32 *destinationEnd = destination + count;

  if (destinationEnd <= source || sourceEnd <= destination) {
    memcpy(destination, source, count * 4);
    return;
  }
  if (source < destination) {
    while (sourceEnd != source) {
      sourceEnd = sourceEnd - 1;
      destinationEnd = destinationEnd - 1;
      *destinationEnd = *sourceEnd;
    }
  }
  else if (source != destination) {
    while (source != sourceEnd) {
      *destination = *source;
      destination = destination + 1;
      source = source + 1;
    }
  }
}

/* ==== 0x010092A4  (file offset 0x092A4)  swvRaySegmentArray_Move ===================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x8 of the engine RaySegmentArray's vtable 0x010025E8 (swvRaySegmentArray_Destroy). GUESS: name.
   Moves count 24-byte elements from source to destination (array is not read): when the two ranges do not
   overlap with one memory copy (thunk_swv_memcpy, a tail jump at 0x010092d4), otherwise through
   swv_Vec3PairCopy (destination, source) per element, back to front when destination is above source. r0
   is left as the copy or the loop leaves it, hence void. Evidence: 0x010092a4 - 0x01009328 (`bls` / `b
   0x01039dec`, the two loops). Verified against the binary under emulation (unicorn, callees stubbed):
   6,000 cases with the other 35 array slots, the same. */
void RaySegmentArray::move(uint8 *source, uint8 *destination, int32 count)
{
  uint8 *sourceEnd = source + count * 24;
  uint8 *destinationEnd = destination + count * 24;

  if (destinationEnd <= source || sourceEnd <= destination) {
    memcpy(destination, source, count * 24);
    return;
  }
  if (source < destination) {
    while (sourceEnd != source) {
      sourceEnd = sourceEnd - 24;
      destinationEnd = destinationEnd - 24;
      swv::vec3PairCopy((Vec3 *)destinationEnd, (const Vec3 *)sourceEnd);
    }
  }
  else if (source != destination) {
    while (source != sourceEnd) {
      swv::vec3PairCopy((Vec3 *)destination, (const Vec3 *)source);
      destination = destination + 24;
      source = source + 24;
    }
  }
}

/* ==== 0x0100932C  (file offset 0x0932C)  swvSkinBoneArray_Move ======================================= */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x8 of the engine SkinBoneArray's vtable 0x01002600 (swvSkinBoneArray_Destroy). GUESS: name. Moves
   count 12-byte elements from source to destination (array is not read): when the two ranges do not
   overlap with one memory copy (thunk_swv_memcpy, a tail jump at 0x01009354), otherwise a whole element at
   a time (read before it is written, the binary's ldm / stm of 3 registers: an overlap smaller than an
   element gives what the binary gives), back to front when destination is above source. r0 is left as the
   copy or the loop leaves it, hence void. Evidence: 0x0100932c - 0x010093ac (`bls` / `b 0x01039dec`, the
   two loops). Verified against the binary under emulation (unicorn, callees stubbed): 5,500 cases with
   the other 54 functions of its round, the same. */
void SkinBoneArray::move(uint8 *source, uint8 *destination, int32 count)
{
  uint8 *sourceEnd = source + count * 12;
  uint8 *destinationEnd = destination + count * 12;
  uint32 element[3];
  int32 k;

  if (destinationEnd <= source || sourceEnd <= destination) {
    memcpy(destination, source, count * 12);
    return;
  }
  if (source < destination) {
    while (sourceEnd != source) {
      sourceEnd = sourceEnd - 12;
      destinationEnd = destinationEnd - 12;
      for (k = 0; k < 3; k++)
        element[k] = ((uint32 *)sourceEnd)[k];
      for (k = 0; k < 3; k++)
        ((uint32 *)destinationEnd)[k] = element[k];
    }
  }
  else if (source != destination) {
    while (source != sourceEnd) {
      for (k = 0; k < 3; k++)
        element[k] = ((uint32 *)source)[k];
      for (k = 0; k < 3; k++)
        ((uint32 *)destination)[k] = element[k];
      destination = destination + 12;
      source = source + 12;
    }
  }
}

/* ==== 0x010093B0  (file offset 0x093B0)  swvSkinBoneEntryArray_Move ================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x8 of the engine SkinBoneEntryArray's vtable 0x01002614 (swvSkinBoneEntryArray_Destroy). GUESS:
   name. Moves count 144-byte elements from source to destination (array is not read): when the two ranges
   do not overlap with one memory copy (thunk_swv_memcpy, a tail jump at 0x010093e0), otherwise through
   swvSkinBoneEntry_Copy (destination, source) per element, back to front when destination is above source.
   r0 is left as the copy or the loop leaves it, hence void. Evidence: 0x010093b0 - 0x01009434 (`bls` / `b
   0x01039dec`, the two loops). Verified against the binary under emulation (unicorn, callees stubbed):
   5,500 cases with the other 54 functions of its round, the same. */
void SkinBoneEntryArray::move(uint8 *source, uint8 *destination, int32 count)
{
  uint8 *sourceEnd = source + count * 144;
  uint8 *destinationEnd = destination + count * 144;

  if (destinationEnd <= source || sourceEnd <= destination) {
    memcpy(destination, source, count * 144);
    return;
  }
  if (source < destination) {
    while (sourceEnd != source) {
      sourceEnd = sourceEnd - 144;
      destinationEnd = destinationEnd - 144;
      ((SkinBoneEntry *)destinationEnd)->copy(sourceEnd);
    }
  }
  else if (source != destination) {
    while (source != sourceEnd) {
      ((SkinBoneEntry *)destination)->copy(source);
      destination = destination + 144;
      source = source + 144;
    }
  }
}

/* ==== 0x01009438  (file offset 0x09438)  swvUserParameterArray_Move ================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x8 of the engine UserParameterArray's vtable 0x01002628 (swvUserParameterArray_Destroy). GUESS:
   name. Moves count 12-byte elements from source to destination (array is not read): when the two ranges
   do not overlap with one memory copy (thunk_swv_memcpy, a tail jump at 0x01009460), otherwise an element
   at a time (its words all read, then written, so a source and destination less than an element apart give
   what the binary gives), back to front when destination is above source. r0 is left as the copy or the
   loop leaves it, hence void. Evidence: 0x01009438 - 0x010094b8 (`bls` / `b 0x01039dec`; `ldmne r0, {r2,
   r3, r4}` / `stmne lr, {r2, r3, r4}` back to front, `ldm r2, {r2, r3, ip}` / `stm lr, {r2, r3, ip}`).
   Verified against the binary under emulation (unicorn, callees stubbed): 6,000 cases with the other
   35 array slots, the same. */
void UserParameterArray::move(uint8 *source, uint8 *destination, int32 count)
{
  uint8 *sourceEnd = source + count * 12;
  uint8 *destinationEnd = destination + count * 12;
  uint32 element[3];
  int32 k;

  if (destinationEnd <= source || sourceEnd <= destination) {
    memcpy(destination, source, count * 12);
    return;
  }
  if (source < destination) {
    while (sourceEnd != source) {
      sourceEnd = sourceEnd - 12;
      destinationEnd = destinationEnd - 12;
      for (k = 0; k < 3; k++)
        element[k] = ((uint32 *)sourceEnd)[k];
      for (k = 0; k < 3; k++)
        ((uint32 *)destinationEnd)[k] = element[k];
    }
  }
  else if (source != destination) {
    while (source != sourceEnd) {
      for (k = 0; k < 3; k++)
        element[k] = ((uint32 *)source)[k];
      for (k = 0; k < 3; k++)
        ((uint32 *)destination)[k] = element[k];
      destination = destination + 12;
      source = source + 12;
    }
  }
}

/* ==== 0x010094BC  (file offset 0x094BC)  swvSkinBoneSetArray_Move ==================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x8 of the engine SkinBoneSetArray's vtable 0x0100263C (swvSkinBoneSetArray_Destroy). GUESS: name.
   Moves count 76-byte elements from source to destination (array is not read): when the two ranges do not
   overlap with one memory copy (thunk_swv_memcpy, a tail jump at 0x010094f0), otherwise through
   swvSkin_CopyBoneSet (destination, source) per element, back to front when destination is above source.
   r0 is left as the copy or the loop leaves it, hence void. Evidence: 0x010094bc - 0x01009544 (`bls` / `b
   0x01039dec`, the two loops). Verified against the binary under emulation (unicorn, callees stubbed):
   5,500 cases with the other 54 functions of its round, the same. */
void SkinBoneSetArray::move(uint8 *source, uint8 *destination, int32 count)
{
  uint8 *sourceEnd = source + count * 76;
  uint8 *destinationEnd = destination + count * 76;

  if (destinationEnd <= source || sourceEnd <= destination) {
    memcpy(destination, source, count * 76);
    return;
  }
  if (source < destination) {
    while (sourceEnd != source) {
      sourceEnd = sourceEnd - 76;
      destinationEnd = destinationEnd - 76;
      ((SkinBoneSet *)destinationEnd)->copyBoneSet((const SkinBoneSet *)sourceEnd);
    }
  }
  else if (source != destination) {
    while (source != sourceEnd) {
      ((SkinBoneSet *)destination)->copyBoneSet((const SkinBoneSet *)source);
      destination = destination + 76;
      source = source + 76;
    }
  }
}

/* ==== 0x01009548  (file offset 0x09548)  swvRenderList_Move ========================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x8 of the engine RenderList's vtable 0x01002650 (swvRenderList_Destroy). GUESS: name. Moves count
   20-byte elements from source to destination (array is not read): when the two ranges do not overlap with
   one memory copy (thunk_swv_memcpy, a tail jump at 0x0100957c), otherwise a whole element at a time (read
   before it is written, the binary's ldm / stm of 5 registers: an overlap smaller than an element gives
   what the binary gives), back to front when destination is above source. r0 is left as the copy or the
   loop leaves it, hence void. Evidence: 0x01009548 - 0x010095dc (`bls` / `b 0x01039dec`, the two loops).
   Verified against the binary under emulation (unicorn, callees stubbed): 5,500 cases with the other
   54 functions of its round, the same. */
void RenderList::move(uint8 *source, uint8 *destination, int32 count)
{
  uint8 *sourceEnd = source + count * 20;
  uint8 *destinationEnd = destination + count * 20;
  uint32 element[5];
  int32 k;

  if (destinationEnd <= source || sourceEnd <= destination) {
    memcpy(destination, source, count * 20);
    return;
  }
  if (source < destination) {
    while (sourceEnd != source) {
      sourceEnd = sourceEnd - 20;
      destinationEnd = destinationEnd - 20;
      for (k = 0; k < 5; k++)
        element[k] = ((uint32 *)sourceEnd)[k];
      for (k = 0; k < 5; k++)
        ((uint32 *)destinationEnd)[k] = element[k];
    }
  }
  else if (source != destination) {
    while (source != sourceEnd) {
      for (k = 0; k < 5; k++)
        element[k] = ((uint32 *)source)[k];
      for (k = 0; k < 5; k++)
        ((uint32 *)destination)[k] = element[k];
      destination = destination + 20;
      source = source + 20;
    }
  }
}

/* ==== 0x010095E0  (file offset 0x095E0)  swvAlignmentTrackerArray_Move =============================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x8 of the engine AlignmentTrackerArray's vtable 0x01002664 (swvAlignmentTrackerArray_Destroy).
   GUESS: name. Moves count 4-byte elements from source to destination (array is not read): when the two
   ranges do not overlap with one memory copy (thunk_swv_memcpy, a tail jump at 0x01009600), otherwise
   element by element, back to front when destination is above source. r0 is left as the copy or the loop
   leaves it, hence void. Evidence: 0x010095e0 - 0x01009634 (`bls` / `b 0x01039dec`, the two loops).
   Verified against the binary under emulation (unicorn, callees stubbed): 6,000 cases with the other
   35 array slots, the same. */
void AlignmentTrackerArray::move(uint8 *sourceBytes, uint8 *destinationBytes, int32 count)
{
  uint32 *source = (uint32 *)sourceBytes;
  uint32 *destination = (uint32 *)destinationBytes;
  uint32 *sourceEnd = source + count;
  uint32 *destinationEnd = destination + count;

  if (destinationEnd <= source || sourceEnd <= destination) {
    memcpy(destination, source, count * 4);
    return;
  }
  if (source < destination) {
    while (sourceEnd != source) {
      sourceEnd = sourceEnd - 1;
      destinationEnd = destinationEnd - 1;
      *destinationEnd = *sourceEnd;
    }
  }
  else if (source != destination) {
    while (source != sourceEnd) {
      *destination = *source;
      destination = destination + 1;
      source = source + 1;
    }
  }
}

/* ==== 0x01009C80  (file offset 0x09C80)  swvReferencedFlagArray_Free ================================= */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x10 of the engine ReferencedFlagArray's vtable 0x01001EC0 (swvReferencedFlagArray_Destroy).
   GUESS: name. Frees the items (helper_free, a tail jump); array is not read. Evidence: 0x01009c80 -
   0x01009c84 (`mov r0, r1` / `b 0x01029908`). Verified against the binary under emulation (unicorn,
   callees stubbed): 5,500 cases with the other 54 functions of its round, the same. */
void ReferencedFlagArray::free(uint8 *itemsBytes)
{
  uint32 *items = (uint32 *)itemsBytes;
  operator delete(items);
}

/* ==== 0x01009C88  (file offset 0x09C88)  swvWordArray_Free =========================================== */
/* A routine Ghidra has no function for, reached only through slot +0x10 of the engine word array's
   vtable 0x01001ED4; written from its disassembly. GUESS: name. Frees the items (helper_free, a tail
   jump); array is not read. Evidence: 0x01009c88 - 0x01009c8c (`mov r0, r1` / `b 0x01029908`). */
void WordArray::free(uint8 *itemsBytes)
{
  uint32 *items = (uint32 *)itemsBytes;
  operator delete(items);
}

/* ==== 0x01009C90  (file offset 0x09C90)  swvIntArray_Free ============================================ */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x10 of the engine IntArray's vtable 0x01001EE8 (swvIntArray_Destroy). GUESS: name. Frees the
   items (helper_free, a tail jump); array is not read. Evidence: 0x01009c90 - 0x01009c94 (`mov r0, r1` /
   `b 0x01029908`). Verified against the binary under emulation (unicorn, callees stubbed): 6,000 cases
   with the other 35 array slots, the same. */
void IntArray::free(uint8 *itemsBytes)
{
  uint32 *items = (uint32 *)itemsBytes;
  operator delete(items);
}

/* ==== 0x01009C98  (file offset 0x09C98)  swvFixedArray_Free ========================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x10 of the engine FixedArray's vtable 0x01001EFC (swvFixedArray_Destroy). GUESS: name. Frees the
   items (helper_free, a tail jump); array is not read. Evidence: 0x01009c98 - 0x01009c9c (`mov r0, r1` /
   `b 0x01029908`). Verified against the binary under emulation (unicorn, callees stubbed): 6,000 cases
   with the other 35 array slots, the same. */
void FixedArray::free(uint8 *itemsBytes)
{
  uint32 *items = (uint32 *)itemsBytes;
  operator delete(items);
}

/* ==== 0x01009CA0  (file offset 0x09CA0)  swvByteArray_Free =========================================== */
/* A routine Ghidra has no function for, reached only through slot +0x10 of the engine byte array's
   vtable 0x01001FAC; written from its disassembly. GUESS: name. Frees the items (helper_free, a tail
   jump); array is not read. Evidence: 0x01009ca0 - 0x01009ca4 (`mov r0, r1` / `b 0x01029908`). */
void ByteArray::free(uint8 *items)
{
  operator delete(items);
}

/* ==== 0x01009CA8  (file offset 0x09CA8)  swvHalfwordArray_Free ======================================= */
/* A routine Ghidra has no function for, reached only through slot +0x10 of the engine halfword array's
   vtable 0x01001FC0; written from its disassembly. GUESS: name. Frees the items (helper_free, a tail
   jump); array is not read. Evidence: 0x01009ca8 - 0x01009cac (`mov r0, r1` / `b 0x01029908`). */
void HalfwordArray::free(uint8 *itemsBytes)
{
  uint16 *items = (uint16 *)itemsBytes;
  operator delete(items);
}

/* ==== 0x01009CEC  (file offset 0x09CEC)  swvDoublewordArray_Free ===================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x10 of the engine DoublewordArray's vtable 0x01002348 (swvDoublewordArray_Destroy). GUESS: name.
   Frees the items (helper_free, a tail jump); array is not read. Evidence: 0x01009cec - 0x01009cf0 (`mov
   r0, r1` / `b 0x01029908`). Verified against the binary under emulation (unicorn, callees stubbed):
   6,000 cases with the other 35 array slots, the same. */
void DoublewordArray::free(uint8 *items)
{
  operator delete(items);
}

/* ==== 0x01009CF4  (file offset 0x09CF4)  swvAlignmentNodeArray_Free ================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x10 of the engine AlignmentNodeArray's vtable 0x010023CC (swvAlignmentNodeArray_Destroy). GUESS:
   name. Frees the items (helper_free, a tail jump); array is not read. Evidence: 0x01009cf4 - 0x01009cf8
   (`mov r0, r1` / `b 0x01029908`). Verified against the binary under emulation (unicorn, callees stubbed):
   6,000 cases with the other 35 array slots, the same. */
void AlignmentNodeArray::free(uint8 *itemsBytes)
{
  uint32 *items = (uint32 *)itemsBytes;
  operator delete(items);
}

/* ==== 0x01009CFC  (file offset 0x09CFC)  swvGraphics3DLightTransformArray_Free ======================= */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x10 of the engine Graphics3DLightTransformArray's vtable 0x010023E4
   (swvGraphics3DLightTransformArray_Destroy). GUESS: name. Destroys the items and frees them
   (swv_vec_delete with 0x44 and swv_Matrix4Destroy, a tail jump); array is not read. Evidence: 0x01009cfc
   - 0x01009d10 (`mov r0, r1`, `mov r3, #0`, `mov r1, #0x44`, `b 0x01000474`; the literal 0x01009d14).
   Verified against the binary under emulation (unicorn, callees stubbed): 6,000 cases with the other
   35 array slots, the same. */
void Graphics3DLightTransformArray::free(uint8 *items)
{
  delete[] ((Matrix4 *)items);
}

/* ==== 0x01009D18  (file offset 0x09D18)  swvGraphics3DLightArray_Free ================================ */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x10 of the engine Graphics3DLightArray's vtable 0x010023F8 (swvGraphics3DLightArray_Destroy).
   GUESS: name. Frees the items (helper_free, a tail jump); array is not read. Evidence: 0x01009d18 -
   0x01009d1c (`mov r0, r1` / `b 0x01029908`). Verified against the binary under emulation (unicorn,
   callees stubbed): 6,000 cases with the other 35 array slots, the same. */
void Graphics3DLightArray::free(uint8 *itemsBytes)
{
  uint32 *items = (uint32 *)itemsBytes;
  operator delete(items);
}

/* ==== 0x01009D20  (file offset 0x09D20)  swvLightArray_Free ========================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x10 of the engine light array's vtable 0x010024C4. GUESS: name. Frees the items (helper_free, a
   tail jump); array is not read. Evidence: 0x01009d20 - 0x01009d24 (`mov r0, r1` / `b 0x01029908`).
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the other
   eight, the same. */
void LightArray::free(uint8 *itemsBytes)
{
  uint32 *items = (uint32 *)itemsBytes;
  operator delete(items);
}

/* ==== 0x01009D28  (file offset 0x09D28)  swvVec3Array_Free =========================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x10 of the engine Vec3 array's vtable 0x010024DC. GUESS: name. Destroys the items and frees them
   (swv_vec_delete with 12 and swvVec3_Destroy, a tail jump); array is not read. Ghidra had read a 64-bit
   value from it. Evidence: 0x01009d28 - 0x01009d3c (`mov r0, r1`, `mov r3, #0`, `mov r1, #0xc`, `b
   0x01000474`; the literal 0x01009d40). Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases with the other eight, the same. */
void Vec3Array::free(uint8 *items)
{
  delete[] ((Vec3 *)items);
}

/* ==== 0x01009D44  (file offset 0x09D44)  swvVertexStageEntryArray_Free =============================== */
/* A routine Ghidra has no function for, and which swv21brew.c lacked until now
   (CreateHandWrittenFunctions.java makes it), reached only through slot +0x10 of the engine
   VertexStageEntryArray's vtable 0x010024F0. GUESS: name. Frees the entries (helper_free, a tail jump;
   nothing is destroyed per entry); array is not read. Evidence: 0x01009d44 - 0x01009d48 (`mov r0, r1` / `b
   0x01029908`). Verified against the binary under emulation (unicorn, callees stubbed): 5,500 cases
   with the other 54 functions of its round, the same. */
void VertexStageEntryArray::free(uint8 *items)
{
  operator delete(items);
}

/* ==== 0x01009D4C  (file offset 0x09D4C)  swvReferenceArray_Free ====================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x10 of the engine ReferenceArray's vtable 0x01002504 (swvReferenceArray_Destroy). GUESS: name.
   Frees the items (helper_free, a tail jump); array is not read. Evidence: 0x01009d4c - 0x01009d50 (`mov
   r0, r1` / `b 0x01029908`). Verified against the binary under emulation (unicorn, callees stubbed):
   5,500 cases with the other 54 functions of its round, the same. */
void ReferenceArray::free(uint8 *itemsBytes)
{
  uint32 *items = (uint32 *)itemsBytes;
  operator delete(items);
}

/* ==== 0x01009D54  (file offset 0x09D54)  swvClipVertexArray_Free ===================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x10 of the engine ClipVertexArray's vtable 0x01002518 (swvClipVertexArray_Destroy). GUESS: name.
   Destroys the items and frees them (swv_vec_delete with 0x44 and swvClipVertex_Destroy, a tail jump);
   array is not read. Evidence: 0x01009d54 - 0x01009d68 (`mov r0, r1`, `mov r3, #0`, `mov r1, #0x44`, `b
   0x01000474`; the literal 0x01009d6c). Verified against the binary under emulation (unicorn, callees
   stubbed): 5,500 cases with the other 54 functions of its round, the same. */
void ClipVertexArray::free(uint8 *items)
{
  delete[] ((ClipVertex *)items);
}

/* ==== 0x01009D70  (file offset 0x09D70)  swvAppearanceArray_Free ===================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x10 of the engine AppearanceArray's vtable 0x0100252C (swvAppearanceArray_Destroy). GUESS: name.
   Frees the items (helper_free, a tail jump); array is not read. Evidence: 0x01009d70 - 0x01009d74 (`mov
   r0, r1` / `b 0x01029908`). Verified against the binary under emulation (unicorn, callees stubbed):
   5,500 cases with the other 54 functions of its round, the same. */
void AppearanceArray::free(uint8 *itemsBytes)
{
  uint32 *items = (uint32 *)itemsBytes;
  operator delete(items);
}

/* ==== 0x01009D78  (file offset 0x09D78)  swvCleanupObjectArray_Free ================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x10 of the engine CleanupObjectArray's vtable 0x01002540 (swvCleanupObjectArray_Destroy). GUESS:
   name. Frees the items (helper_free, a tail jump); array is not read. Evidence: 0x01009d78 - 0x01009d7c
   (`mov r0, r1` / `b 0x01029908`). Verified against the binary under emulation (unicorn, callees stubbed):
   5,500 cases with the other 54 functions of its round, the same. */
void CleanupObjectArray::free(uint8 *itemsBytes)
{
  uint32 *items = (uint32 *)itemsBytes;
  operator delete(items);
}

/* ==== 0x01009D80  (file offset 0x09D80)  swvIndexBufferArray_Free ==================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x10 of the engine IndexBufferArray's vtable 0x0100255C (swvIndexBufferArray_Destroy). GUESS:
   name. Frees the items (helper_free, a tail jump); array is not read. Evidence: 0x01009d80 - 0x01009d84
   (`mov r0, r1` / `b 0x01029908`). Verified against the binary under emulation (unicorn, callees stubbed):
   5,500 cases with the other 54 functions of its round, the same. */
void IndexBufferArray::free(uint8 *itemsBytes)
{
  uint32 *items = (uint32 *)itemsBytes;
  operator delete(items);
}

/* ==== 0x01009D88  (file offset 0x09D88)  swvVertexStageVectorArray_Free ============================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x10 of the engine VertexStageVectorArray's vtable 0x01002570 (swvVertexStageVectorArray_Destroy).
   GUESS: name. Destroys the items and frees them (swv_vec_delete with 0xc and
   swvVertexStageVector_Destroy, a tail jump); array is not read. Evidence: 0x01009d88 - 0x01009d9c (`mov
   r0, r1`, `mov r3, #0`, `mov r1, #0xc`, `b 0x01000474`; the literal 0x01009da0). Verified against the
   binary under emulation (unicorn, callees stubbed): 6,000 cases with the other 35 array slots, the
   same. */
void VertexStageVectorArray::free(uint8 *items)
{
  delete[] ((VertexStageVector *)items);
}

/* ==== 0x01009DA4  (file offset 0x09DA4)  swvMorphTargetArray_Free ==================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x10 of the engine MorphTargetArray's vtable 0x01002584 (swvMorphTargetArray_Destroy). GUESS:
   name. Frees the items (helper_free, a tail jump); array is not read. Evidence: 0x01009da4 - 0x01009da8
   (`mov r0, r1` / `b 0x01029908`). Verified against the binary under emulation (unicorn, callees stubbed):
   6,000 cases with the other 35 array slots, the same. */
void MorphTargetArray::free(uint8 *itemsBytes)
{
  uint32 *items = (uint32 *)itemsBytes;
  operator delete(items);
}

/* ==== 0x01009DAC  (file offset 0x09DAC)  swvM3GObjectTable_Free ====================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x10 of the engine M3GObjectTable's vtable 0x01002598 (swvM3GObjectTable_Destroy). GUESS: name.
   Frees the items (helper_free, a tail jump); array is not read. Evidence: 0x01009dac - 0x01009db0 (`mov
   r0, r1` / `b 0x01029908`). Verified against the binary under emulation (unicorn, callees stubbed):
   6,000 cases with the other 35 array slots, the same. */
void M3GObjectTable::free(uint8 *itemsBytes)
{
  uint32 *items = (uint32 *)itemsBytes;
  operator delete(items);
}

/* ==== 0x01009DB4  (file offset 0x09DB4)  swvAnimationTrackArray_Free ================================= */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x10 of the engine AnimationTrackArray's vtable 0x010025AC (swvAnimationTrackArray_Destroy).
   GUESS: name. Frees the items (helper_free, a tail jump); array is not read. Evidence: 0x01009db4 -
   0x01009db8 (`mov r0, r1` / `b 0x01029908`). Verified against the binary under emulation (unicorn,
   callees stubbed): 5,500 cases with the other 54 functions of its round, the same. */
void AnimationTrackArray::free(uint8 *itemsBytes)
{
  uint32 *items = (uint32 *)itemsBytes;
  operator delete(items);
}

/* ==== 0x01009DBC  (file offset 0x09DBC)  swvRendererLightArray_Free ================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x10 of the engine RendererLightArray's vtable 0x010025C0 (swvRendererLightArray_Destroy). GUESS:
   name. Destroys the items and frees them (swv_vec_delete with 0x90 and swvRendererLight_Destroy, a tail
   jump); array is not read. Evidence: 0x01009dbc - 0x01009dd0 (`mov r0, r1`, `mov r3, #0`, `mov r1,
   #0x90`, `b 0x01000474`; the literal 0x01009dd4). Verified against the binary under emulation (unicorn,
   callees stubbed): 5,500 cases with the other 54 functions of its round, the same. */
void RendererLightArray::free(uint8 *items)
{
  delete[] ((RendererLight *)items);
}

/* ==== 0x01009DD8  (file offset 0x09DD8)  swvCleanupFrameArray_Free =================================== */
/* A routine Ghidra has no function for, and which swv21brew.c lacked until now
   (CreateHandWrittenFunctions.java makes it), reached only through slot +0x10 of the engine
   CleanupFrameArray's vtable 0x010025D4 (swvCleanupFrameArray_Destroy). GUESS: name. Frees the items
   (helper_free, a tail jump; the frames are deleted by swvCleanupStack_Destroy); array is not read.
   Evidence: 0x01009dd8 - 0x01009ddc (`mov r0, r1` / `b 0x01029908`). Verified against the binary under
   emulation (unicorn, callees stubbed): 5,500 cases with the other 54 functions of its round, the
   same. */
void CleanupFrameArray::free(uint8 *itemsBytes)
{
  uint32 *items = (uint32 *)itemsBytes;
  operator delete(items);
}

/* ==== 0x01009DE0  (file offset 0x09DE0)  swvRaySegmentArray_Free ===================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x10 of the engine RaySegmentArray's vtable 0x010025E8 (swvRaySegmentArray_Destroy). GUESS: name.
   Destroys the items and frees them (swv_vec_delete with 0x18 and swvRaySegment_Destroy, a tail jump);
   array is not read. Evidence: 0x01009de0 - 0x01009df4 (`mov r0, r1`, `mov r3, #0`, `mov r1, #0x18`, `b
   0x01000474`; the literal 0x01009df8). Verified against the binary under emulation (unicorn, callees
   stubbed): 6,000 cases with the other 35 array slots, the same. */
void RaySegmentArray::free(uint8 *items)
{
  delete[] ((RaySegment *)items);
}

/* ==== 0x01009DFC  (file offset 0x09DFC)  swvSkinBoneArray_Free ======================================= */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x10 of the engine SkinBoneArray's vtable 0x01002600 (swvSkinBoneArray_Destroy). GUESS: name.
   Frees the items (helper_free, a tail jump); array is not read. Evidence: 0x01009dfc - 0x01009e00 (`mov
   r0, r1` / `b 0x01029908`). Verified against the binary under emulation (unicorn, callees stubbed):
   5,500 cases with the other 54 functions of its round, the same. */
void SkinBoneArray::free(uint8 *items)
{
  operator delete(items);
}

/* ==== 0x01009E04  (file offset 0x09E04)  swvSkinBoneEntryArray_Free ================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x10 of the engine SkinBoneEntryArray's vtable 0x01002614 (swvSkinBoneEntryArray_Destroy). GUESS:
   name. Destroys the items and frees them (swv_vec_delete with 0x90 and swvSkinBoneEntry_Destroy, a tail
   jump); array is not read. Evidence: 0x01009e04 - 0x01009e18 (`mov r0, r1`, `mov r3, #0`, `mov r1,
   #0x90`, `b 0x01000474`; the literal 0x01009e1c). Verified against the binary under emulation (unicorn,
   callees stubbed): 5,500 cases with the other 54 functions of its round, the same. */
void SkinBoneEntryArray::free(uint8 *items)
{
  delete[] ((SkinBoneEntry *)items);
}

/* ==== 0x01009E20  (file offset 0x09E20)  swvUserParameterArray_Free ================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x10 of the engine UserParameterArray's vtable 0x01002628 (swvUserParameterArray_Destroy). GUESS:
   name. Frees the items (helper_free, a tail jump); array is not read. Evidence: 0x01009e20 - 0x01009e24
   (`mov r0, r1` / `b 0x01029908`). Verified against the binary under emulation (unicorn, callees stubbed):
   6,000 cases with the other 35 array slots, the same. */
void UserParameterArray::free(uint8 *items)
{
  operator delete(items);
}

/* ==== 0x01009E28  (file offset 0x09E28)  swvSkinBoneSetArray_Free ==================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x10 of the engine SkinBoneSetArray's vtable 0x0100263C (swvSkinBoneSetArray_Destroy). GUESS:
   name. Destroys the items and frees them (swv_vec_delete with 0x4c and swvSkinBoneSet_Destroy, a tail
   jump); array is not read. Evidence: 0x01009e28 - 0x01009e3c (`mov r0, r1`, `mov r3, #0`, `mov r1,
   #0x4c`, `b 0x01000474`; the literal 0x01009e40). Verified against the binary under emulation (unicorn,
   callees stubbed): 5,500 cases with the other 54 functions of its round, the same. */
void SkinBoneSetArray::free(uint8 *items)
{
  delete[] ((SkinBoneSet *)items);
}

/* ==== 0x01009E44  (file offset 0x09E44)  swvRenderList_Free ========================================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x10 of the engine RenderList's vtable 0x01002650 (swvRenderList_Destroy). GUESS: name. Frees the
   items (helper_free, a tail jump); array is not read. Evidence: 0x01009e44 - 0x01009e48 (`mov r0, r1` /
   `b 0x01029908`). Verified against the binary under emulation (unicorn, callees stubbed): 5,500 cases
   with the other 54 functions of its round, the same. */
void RenderList::free(uint8 *items)
{
  operator delete(items);
}

/* ==== 0x01009E4C  (file offset 0x09E4C)  swvAlignmentTrackerArray_Free =============================== */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only through
   slot +0x10 of the engine AlignmentTrackerArray's vtable 0x01002664 (swvAlignmentTrackerArray_Destroy).
   GUESS: name. Frees the items (helper_free, a tail jump); array is not read. Evidence: 0x01009e4c -
   0x01009e50 (`mov r0, r1` / `b 0x01029908`). Verified against the binary under emulation (unicorn,
   callees stubbed): 6,000 cases with the other 35 array slots, the same. */
void AlignmentTrackerArray::free(uint8 *itemsBytes)
{
  uint32 *items = (uint32 *)itemsBytes;
  operator delete(items);
}

/* ==== 0x0101255C  (file offset 0x1255C)  swvByteArray_Get ============================================ */
/* GUESS: name. The byte at index of a byte array (its items, +4); no bounds check. Missing from the
   listing (Ghidra has it as its own function, the export had dropped it). Its caller is
   swvM3GReader_Feed, three times: the file identifier's expected bytes (the reader's +0x48 / +0x54).
   Evidence: 0x0101255c - 0x01012564 (`ldr r0, [r0, #4]` / `ldrb r0, [r0, r1]` / `bx lr`). Verified
   against the binary under emulation (unicorn): 2,000 cases, the same. */
uint8 ByteArray::get(int32 index) const
{
  return (items)[index];
}

/* ==== 0x01013290  (file offset 0x13290)  swvDoublewordArray_Insert =================================== */
/* GUESS: name. Inserts the element value points at (8 bytes) at index into array, an engine dynamic array
   of 8-byte elements (vtable 0x01002348; the procedural image's curve points,
   swvProceduralImage_ConstructArray) (+4 the items, +8 the count, +0xc the capacity): grown first when
   full (swv_GrowCapacity(count + 1, capacity), then its engine vtable +0x4 with the new capacity and the
   count); at the end it is appended, else the elements from index on are moved up one (vtable +0x8, the
   Move: from, to, count - index) first; the count goes up. Its caller is swvProceduralImage_SetPoint (a
   curve's point, two 16.16 values). Returns nothing. Ghidra had dropped the capacity. Evidence: 0x01013290
   - 0x01013364 (`cmp r0, r5` / `bne`, `cmp r0, r1` / `bl 0x0102df78` / `blx r3` in both branches, `add r0,
   r1, r0, lsl #3`, `add r1, r1, r5, lsl #3` / `add r2, r1, #8` / `sub r3, r3, r5` / `blx ip`, `ldm r6,
   {r1, r2}` / `stm r0, {r1, r2}`). Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases, the same. */
void DoublewordArray::insert(int32 index, const uint32 *value)
{
  int32 theCount = count;
  int32 theCapacity;
  uint32 *slot;

  if (theCount == capacity) {
    theCapacity = swv::growCapacity(theCount + 1, capacity);
    /* engine virtual call, slot +0x4: the this's growth to theCapacity */
    this->reserve(theCapacity, count);
  }
  if (theCount == index) {
    theCount = (count)++;
    slot = (uint32 *)(items + theCount * 8);
  }
  else {
    slot = (uint32 *)(items + index * 8);
    /* engine virtual call, slot +0x8: the Move, the elements from index on up one */
    this->move((uint8 *)slot, (uint8 *)slot + 8, count - index);
    (count)++;
    slot = (uint32 *)(items + index * 8);
  }
  slot[0] = value[0];
  slot[1] = value[1];
}

/* ==== 0x01013368  (file offset 0x13368)  swvAnimationTrackArray_Insert =============================== */
/* GUESS: name. Inserts the element value points at (4 bytes) at index into array, an engine word array
   (vtable swvAnimationTrackArray's; an Object3D's tracks) (+4 the items, +8 the count, +0xc the capacity):
   grown first when full (swv_GrowCapacity(count + 1, capacity), then its engine vtable +0x4 with the new
   capacity and the count); at the end it is appended, else the elements from index on are moved up one
   (vtable +0x8, the Move: from, to, count - index) first; the count goes up. Its caller is
   swvObject3D_InsertAnimationTrack. Returns nothing. Ghidra had dropped the capacity. Evidence: 0x01013368
   - 0x0101343c (`cmp r0, r5` / `bne`, `cmp r0, r1` / `bl 0x0102df78` / `blx r3` in both branches, `add r0,
   r1, r0, lsl #2`, `add r1, r1, r5, lsl #2` / `add r2, r1, #4` / `sub r3, r3, r5` / `blx ip`, `ldr r1,
   [r6]` / `str r1, [r0]`). Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases, the same. */
void AnimationTrackArray::insert(int32 index, const uint32 *value)
{
  int32 theCount = count;
  int32 theCapacity;
  uint32 *slot;

  if (theCount == capacity) {
    theCapacity = swv::growCapacity(theCount + 1, capacity);
    /* engine virtual call, slot +0x4: the this's growth to theCapacity */
    this->reserve(theCapacity, count);
  }
  if (theCount == index) {
    theCount = (count)++;
    slot = (uint32 *)(items + theCount * 4);
  }
  else {
    slot = (uint32 *)(items + index * 4);
    /* engine virtual call, slot +0x8: the Move, the elements from index on up one */
    this->move((uint8 *)slot, (uint8 *)slot + 4, count - index);
    (count)++;
    slot = (uint32 *)(items + index * 4);
  }
  slot[0] = value[0];
}

/* ==== 0x0101A2A4  (file offset 0x1A2A4)  swvAlignment_RemoveTracker ================================== */
/* GUESS: name. Removes the item index from the engine dynamic array list (+4 the items, +8 the count):
   the count dropped and the last item moved into the slot. Used on the tracker list's array (the list +
   4) by swvAlignment_Unregister and swvAlignment_ReferenceDestroyed (swv_types.h, the alignment reference
   trackers). Evidence: 0x0101a2a4 - 0x0101a2bc (`sub r2, r2, #1` / `str r2, [r0, #8]`, `ldr r2, [r0, r2,
   lsl #2]` / `str r2, [r0, r1, lsl #2]`). */
void AlignmentTrackerArray::removeTracker(int32 index)
{
  int32 theCount = count - 1;
  AlignmentTracker**theItems;

  count = theCount;
  theItems = ((AlignmentTracker * *)items);
  theItems[index] = (AlignmentTracker *)theItems[theCount];
}

/* ==== 0x0101D554  (file offset 0x1D554)  swvArray_SetCapacity ======================================== */
/* GUESS: name. Sets the capacity of an engine dynamic array (+0 its engine vtable, +4 the items, +8 the
   count, +0xc the capacity) to capacity: nothing when it is that already; else the count is cut to the new
   capacity when above it and the array's vtable slot +4 (the grow / reallocate, swvArray_Reserve in most
   classes: r0 the array, r1 the capacity, r2 the count kept) called, then the count stored. Callers:
   swvM3GReader_InitObjectTable (32 entries), swvM3G_ReadSkinnedMesh (the bone entries) and
   swvRenderer_BindLights (the light list +0x98c). No result: void. Evidence: 0x0101d554 - 0x0101d594 (`ldr
   r0, [r0, #0xc]` / `cmp r0, r1` / `beq`, `ldr r0, [r4, #8]` / `cmp r0, r1` / `movgt r0, r1`, `ldr r3,
   [r2, #4]` / `add r3, r3, r2` / `mov r2, r5` / `blx r3`, `str r5, [r4, #8]`). Verified against the binary
   under emulation (unicorn, callees stubbed): 2,000 cases, the same. */
void Array::setCapacity(int32 capacity)
{
  int32 theCount;

  if (this->capacity != capacity) {
    theCount = count > capacity ? capacity : count;
    /* engine virtual call, slot +0x4: the this's grow / reallocate (swvArray_Reserve in most classes),
       the new capacity and the theCount kept */
    this->reserve(capacity, theCount);
    count = theCount;
  }
}

/* ==== 0x01023124  (file offset 0x23124)  swvArray_GrowCount ========================================== */
/* GUESS: name. Sets the count (+8) of an engine dynamic array to count, as swvArray_SetCount does, but
   when count is above the capacity (+0xc) the array's vtable slot +4 (the grow) gets the capacity
   swv_GrowCapacity(count, capacity) gives (room to spare, GUESS: doubling) and the old count, not count
   itself: for arrays filled an item at a time (swvRenderer_AddRenderItem's render list,
   swvRenderer_ClipPlane's clip vertices). Nothing when the count is count already. No result: void (Ghidra
   had given it two more parameters). Evidence: 0x01023124 - 0x01023170 (`ldr r0, [r0, #8]` / `cmp r0, r1`
   / `beq`, `ldr r1, [r4, #0xc]` / `cmp r1, r5` / `bge`, `mov r0, r5` / `bl 0x0102df78`, `ldr r2, [r0, #4]`
   / `ldr r2, [r4, #8]` / `blx r3`, `str r5, [r4, #8]`). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases, the same. */
void Array::growCount(int32 count)
{
  int32 theCapacity;

  if (this->count != count) {
    if (capacity < count) {
      theCapacity = swv::growCapacity(count, capacity);
      this->reserve(theCapacity, this->count);
    }
    this->count = count;
  }
}

/* ==== 0x01023184  (file offset 0x23184)  swvArray_SetCount =========================================== */
/* GUESS: name. Sets the count (+8) of an engine dynamic array (+0 its engine vtable, +4 the items, +8 the
   count, +0xc the capacity) to count: nothing when it is that already; when count is above the capacity,
   the array's vtable slot +4 (the grow, swvArray_Reserve in most classes: r0 the array, r1 the new
   capacity, count itself, r2 the old count) first. New items are not cleared, nor dropped ones destroyed.
   Used by most engine code to size or empty an array (and three tail jumps: 0x01008750, 0x0101d670,
   0x01021d48). No result (r0 is the array or the grow's): void. Evidence: 0x01023184 - 0x010231c0 (`ldr
   r2, [r0, #8]` / `cmp r2, r1` / `beq`, `ldr r0, [r4, #0xc]` / `cmp r0, r5`, `ldrlt r3, [r1, #4]` / `addlt
   r3, r3, r1` / `movlt r1, r5` / `blxlt r3`, `str r5, [r4, #8]`). Verified against the binary under
   emulation (unicorn, callees stubbed): 3,500 cases with the others of its round, the same. */
void Array::setCount(int32 count)
{
  if (this->count != count) {
    if (capacity < count) {
      /* engine virtual call, slot +0x4: the this's grow (swvArray_Reserve in most classes), the new
         capacity count and the old count */
      this->reserve(count, this->count);
    }
    this->count = count;
  }
}

/* ==== 0x01023420  (file offset 0x23420)  swvArray_Reserve ============================================ */
/* GUESS: name. Reserves capacity elements in the engine dynamic array (slot +4 of the base vtable
   0x01001EAC and of most array classes'; callers pass the current count): a new buffer from the class's
   slot +0xc (allocate; none when capacity is 0); when count is above 0 the count elements moved into it
   by slot +8 (move: array, the old items, the new buffer, count), with the count (+8) set to -1 and the
   capacity (+0xc) to the new buffer meanwhile, then both restored: the marker by which every array
   destructor frees +0xc too when +8 is -1, so the new buffer is not lost when the move throws; then the
   old items freed by slot +0x10 (free), the new buffer and capacity stored. r0 is left as the free slot
   leaves it, hence void. Ghidra had given it a phantom fourth parameter and the virtual calls phantom
   arguments. Evidence: 0x01023420 - 0x010234b8 (`movs r6, r1` / `beq`, `ldr r2, [r1, #0xc]` / `blx r2`,
   `cmp r7, #0` / `ble`, `mvn r0, #0` / `str r0, [r4, #8]` / `str r5, [r4, #0xc]`, `ldr r2, [r1, #8]` /
   `blx ip`, `str r8` / `str sb` back, `ldr r2, [r1, #0x10]` / `blx r2`, `str r5, [r4, #4]!` / `str r6,
   [r4, #8]`). */
void Array::reserve(int32 capacity, int32 count)
{
  uint8 *buffer = NULL;
  int32 savedCount;
  int32 savedCapacity;

  if (capacity != 0) {
    buffer = (uint8 *)this->allocate(capacity);
    if (count > 0) {
      savedCount = this->count;
      savedCapacity = this->capacity;
      this->count = -1;
      this->capacity = (int32)buffer;
      this->move(items, buffer, count);
      this->count = savedCount;
      this->capacity = savedCapacity;
    }
  }
  this->free(items);
  items = buffer;
  this->capacity = capacity;
}

/* ==== 0x010279EC  (file offset 0x279EC)  swvArray_Assign ============================================= */
/* GUESS: name. Makes an engine dynamic array (swv_types.h, +4 the items, +8 the count) a copy of source:
   resized to source's count (swvArray_SetCount), then source's items put in by the array's Move (engine
   vtable slot +8: array, source items, destination items, count). Returns array. The copies of the other
   classes write the same steps out inline; only swvTriangleStripArray_Clone calls it. Ghidra had given it
   two phantom parameters and dropped the Move's count. Evidence: 0x010279ec - 0x01027a2c (`ldr r1, [r1,
   #8]` / `bl 0x01023184`, `ldr r3, [r5, #8]` / `ble`, `ldr r2, [r1, #8]` / `ldr r2, [r4, #4]` / `ldr r1,
   [r5, #4]` / `blx ip`, `mov r0, r4`). Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases, the same. */
Array *Array::assign(const uint8 *source)
{
  setCount(*(const int32 *)(source + 8));
  if (*(const int32 *)(source + 8) > 0) {
    /* engine virtual call, slot +0x8: the this's Move (source items, destination items, count) */
    this->move(*(uint8 **)(source + 4), items, *(const int32 *)(source + 8));
  }
  return this;
}

/* ==== 0x01027CB4  (file offset 0x27CB4)  swvArray_Construct ========================================== */
/* GUESS: name. Constructs an engine dynamic array (swv_types.h, the engine dynamic array; 0x10 bytes):
   the base vtable 0x01001EAC (+0 swvArray_Destroy, +4 swvArray_Reserve), the items (+4), count (+8) and
   capacity (+0xc) 0. Every caller stores its own class's vtable over +0 straight after (the element
   traits: +8 move, +0xc allocate, +0x10 free): the Object3D track lists (0x010025AC, 0x01001EE8), the
   user parameters (0x01002628), the align tracker (0x010023CC), the M3G reader's four, the containers
   in the class constructors and others. r0 is left the array; none of the 31 call sites reads it, hence
   void. Evidence: 0x01027cb4 - 0x01027cd0 (`ldr r1, [pc, #0x18]` / `add r1, pc, r1` / `str r1, [r0]`,
   `mov r1, #0` / `str r1` at #4, #8, #0xc, `bx lr`). */
Array::Array()
{
  items = 0;
  count = 0;
  capacity = 0;
}

/* ==== 0x01027CD8  (file offset 0x27CD8)  swvWordArray_Construct ====================================== */
/* GUESS: name. Constructs an engine word array (swv_types.h, the engine dynamic array): an array of 4-byte
   elements, class vtable 0x01001ED4 (+0 swvWordArray_Destroy, +4 swvArray_Reserve, +8 swvWordArray_Move,
   +0xc swvWordArray_Allocate, +0x10 swvWordArray_Free); the items (+4), count (+8) and capacity (+0xc) 0
   first, then the vtable: the base part folded in (no swvArray_Construct call, the base vtable never
   stored). Callers: swvM3G_ReadKeyframeSequence (the vectorBias and vectorScale arrays of encodings 1 and
   2, 0x10 bytes each from swv_New_2) and the KeyframeSequence constructor
   swvKeyframeSequence_ConstructEmpty (its keyframe array, +0x3c). swvMorphingMesh_Construct makes one too,
   at its +0xd4 (the morph weights; swvArray_Construct, then this class's vtable). r0 is left the array;
   none of the 3 call sites reads it, hence void. Evidence: 0x01027cd8 - 0x01027cf4 (`mov r1, #0` / `str
   r1` at #4, #8, #0xc, `ldr r1, [pc, #8]` / `add r1, pc, r1` / `str r1, [r0]`, `bx lr`). */
WordArray::WordArray()
{
  items = 0;
  count = 0;
  capacity = 0;
}

/* ==== 0x01027E6C  (file offset 0x27E6C)  swvHalfwordArray_Construct ================================== */
/* GUESS: name. Constructs an engine halfword array (swv_types.h, the engine dynamic array): an array of
   2-byte elements, class vtable 0x01001FC0 (+0 swvHalfwordArray_Destroy, +4 swvArray_Reserve, +8
   swvHalfwordArray_Move, +0xc swvHalfwordArray_Allocate, +0x10 swvHalfwordArray_Free); the items (+4),
   count (+8) and capacity (+0xc) 0 first, then the vtable: the base part folded in, as
   swvWordArray_Construct. Its one caller is the TriangleStripArray constructor
   swvTriangleStripArray_Construct (its two arrays, +0x28 and +0x38; GUESS: the indices and the strip
   lengths, JSR-184 1.1, TriangleStripArray). swvBackground_New (+0xe0), the DepthImage (+0x48) and the
   renderer (+0x9ac) hold one too, made by swvArray_Construct and then this class's vtable. r0 is left the
   array; neither call site reads it, hence void. Evidence: 0x01027e6c - 0x01027e88 (`mov r1, #0` / `str
   r1` at #4, #8, #0xc, `ldr r1, [pc, #8]` / `add r1, pc, r1` / `str r1, [r0]`, `bx lr`). */
HalfwordArray::HalfwordArray()
{
  items = 0;
  count = 0;
  capacity = 0;
}

/* ==== 0x01029C00  (file offset 0x29C00)  swvArray_Destroy ============================================ */
/* GUESS: name. The engine dynamic array's base destructor (slot +0 of the base vtable 0x01001EAC): only
   the root table 0x0100203C stored back. deleting is not read (the base never frees the object; each
   array class's destructor frees its buffers, calls this with 0 and frees the object itself). Evidence:
   0x01029c00 - 0x01029c0c (`ldr r1, [pc, #8]` / `add r1, pc, r1` / `str r1, [r0]`, `bx lr`). */
Array::~Array()
{
}

/* ==== 0x01029C14  (file offset 0x29C14)  swvReferencedFlagArray_Destroy ============================== */
/* GUESS: name. Reached only through slot +0x0 of the engine vtable 0x01001EC0: the destructor of the M3G
   reader's referenced flags (+0xb0: a word per loaded object, 1 for the Header; swvM3GReader_Construct
   builds it, swvM3GReader_Destroy tears it down inline) (the other slots: +0x8 swvReferencedFlagArray_Move
   moves, +0xc swvReferencedFlagArray_Allocate allocates, +0x10 swvReferencedFlagArray_Free frees). Its
   vtable stored again; the items (+4) freed and, when the count (+8) is -1 (swvArray_Reserve's move under
   way), the new buffer at +0xc; then the root table 0x0100203C and, when deleting is set, the array freed
   (helper_free's second entry, 0x0102990c; a tail jump at 0x01029c5c). Evidence: 0x01029c14 - 0x01029c60
   (`str r0, [r4]`, `ldr r0, [r4, #4]` / `bl 0x01029908`, `cmn r0, #1` / `ldreq r0, [r4, #0xc]` / `bleq
   0x01029908`, `str r0, [r4]`, `cmp r5, #0` / `bne 0x0102990c`). Verified against the binary under
   emulation (unicorn, callees stubbed): 5,500 cases with the other 54 functions of its round, the
   same. */
ReferencedFlagArray::~ReferencedFlagArray()
{
  operator delete((uint32 *)items);
  if (count == -1)
    operator delete((void *)capacity);
}

/* ==== 0x01029C6C  (file offset 0x29C6C)  swvWordArray_Destroy ======================================== */
/* A routine Ghidra has no function for, reached only through slot +0x0 of the engine word array's
   vtable 0x01001ED4; written from its disassembly. GUESS: name. The word array's destructor: its vtable
   stored again, the items (+4) freed and, when the count (+8) is -1 (swvArray_Reserve's move under
   way), the new buffer at +0xc; then the root table 0x0100203C (swvArray_Destroy's work, inline) and,
   when deleting is set, the array freed (helper_free's second entry, 0x0102990c; a tail jump).
   Evidence: 0x01029c6c - 0x01029cb8 (`str r0, [r4]`, `ldr r0, [r4, #4]` / `bl 0x01029908`, `cmn r0, #1`
   / `ldreq r0, [r4, #0xc]` / `bleq 0x01029908`, `str r0, [r4]`, `cmp r5, #0` / `movne r0, r4` / `bne
   0x0102990c`). */
WordArray::~WordArray()
{
  operator delete((int32 *)items);
  if (count == -1)
    operator delete((void *)capacity);
}

/* ==== 0x01029CC4  (file offset 0x29CC4)  swvIntArray_Destroy ========================================= */
/* GUESS: name. A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached
   only through slot +0x0 of the engine vtable 0x01001EE8: the destructor of an engine array of 32-bit
   integers (the other slots: +0x8 swvIntArray_Move moves, +0xc swvIntArray_Allocate allocates, +0x10
   swvIntArray_Free frees). Its users: the animation track list (+0x10;
   swvObject3D_AddAnimationTrackValue), the MorphingMesh's work buffer (+0xb4, swvMorphingMesh_Construct),
   the M3G reader's root-level and External Reference indices (+0xc0, +0xd0; swvM3GReader_Destroy calls
   this directly, deleting 0) and swvAnimationTrackList_Destroy's list. The same body as
   swvWordArray_Destroy: its vtable stored again, the items (+4) freed and, when the count (+8) is -1
   (swvArray_Reserve's move under way), the new buffer at +0xc; then the root table 0x0100203C and, when
   deleting is set, the array freed (helper_free's second entry, 0x0102990c; a tail jump at 0x01029d0c).
   Evidence: 0x01029cc4 - 0x01029d10 (`str r0, [r4]`, `ldr r0, [r4, #4]` / `bl 0x01029908`, `cmn r0, #1` /
   `ldreq r0, [r4, #0xc]` / `bleq 0x01029908`, `str r0, [r4]`, `cmp r5, #0` / `movne r0, r4` / `bne
   0x0102990c`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with
   the other nine, the same. */
IntArray::~IntArray()
{
  operator delete((int32 *)items);
  if (count == -1)
    operator delete((void *)capacity);
}

/* ==== 0x01029D1C  (file offset 0x29D1C)  swvFixedArray_Destroy ======================================= */
/* GUESS: name. The destructor of an engine dynamic array of 4-byte elements (slot +0x0 of its engine
   vtable 0x01001EFC; +8 swvFixedArray_Move moves them, +0xc swvFixedArray_Allocate allocates, +0x10
   swvFixedArray_Free frees; nothing is destroyed per element; GUESS: 16.16 fixed-point words, from its
   users: the vertex stage's +0xb0 / +0xc0, torn down inline by swvVertexStage_Destroy, and the work array
   swvProceduralImage_Generate makes for a procedural image's fill). The same body as swvWordArray_Destroy:
   its vtable stored again, the items (+4) freed and, when the count (+8) is -1 (swvArray_Reserve's move
   under way), the new buffer at +0xc; then the root table 0x0100203C and, when deleting is set, the array
   freed (helper_free's second entry, 0x0102990c; a tail jump at 0x01029d64). Evidence: 0x01029d1c -
   0x01029d68 (`str r0, [r4]`, `ldr r0, [r4, #4]` / `bl 0x01029908`, `cmn r0, #1` / `ldreq r0, [r4, #0xc]`
   / `bleq 0x01029908`, `str r0, [r4]`, `cmp r5, #0` / `bne 0x0102990c`; the literals 0x01029d6c /
   0x01029d70). Verified against the binary under emulation (unicorn, callees stubbed): 4,000 cases with
   the other six, the same. */
FixedArray::~FixedArray()
{
  operator delete((int32 *)items);
  if (count == -1)
    operator delete((void *)capacity);
}

/* ==== 0x01029EB8  (file offset 0x29EB8)  swvByteArray_Destroy ======================================== */
/* GUESS: name. The engine byte array's destructor (slot +0 of its vtable 0x01001FAC): its vtable stored
   again, the items (+4) freed and, when the count (+8) is -1 (swvArray_Reserve's move under way), the new
   buffer at +0xc; then the root table 0x0100203C (swvArray_Destroy's work, inline) and, when deleting is
   set, the array freed (helper_free's second entry, 0x0102990c; a tail jump, which Ghidra had read as a
   jump through g_pHelperFuncs). Not called directly: the classes with a byte array inside tear it down
   inline (swvM3GHeader_Destroy, swvVertexArray_Destroy). Evidence: 0x01029eb8 - 0x01029f04 (`str r0,
   [r4]`, `ldr r0, [r4, #4]` / `bl 0x01029908`, `cmn r0, #1` / `ldreq r0, [r4, #0xc]` / `bleq 0x01029908`,
   `str r0, [r4]`, `cmp r5, #0` / `movne r0, r4` / `bne 0x0102990c`). */
ByteArray::~ByteArray()
{
  operator delete(items);
  if (count == -1)
    operator delete((void *)capacity);
}

/* ==== 0x01029F10  (file offset 0x29F10)  swvHalfwordArray_Destroy ==================================== */
/* A routine Ghidra has no function for, reached only through slot +0x0 of the engine halfword array's
   vtable 0x01001FC0; written from its disassembly. GUESS: name. The halfword array's destructor: its
   vtable stored again, the items (+4) freed and, when the count (+8) is -1 (swvArray_Reserve's move
   under way), the new buffer at +0xc; then the root table 0x0100203C (swvArray_Destroy's work, inline)
   and, when deleting is set, the array freed (helper_free's second entry, 0x0102990c; a tail jump).
   Evidence: 0x01029f10 - 0x01029f5c (`str r0, [r4]`, `ldr r0, [r4, #4]` / `bl 0x01029908`, `cmn r0, #1`
   / `ldreq r0, [r4, #0xc]` / `bleq 0x01029908`, `str r0, [r4]`, `cmp r5, #0` / `movne r0, r4` / `bne
   0x0102990c`). */
HalfwordArray::~HalfwordArray()
{
  operator delete(items);
  if (count == -1)
    operator delete((void *)capacity);
}

/* ==== 0x0102AAAC  (file offset 0x2AAAC)  swvDoublewordArray_Destroy ================================== */
/* GUESS: name. A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), slot +0x0
   of the engine vtable 0x01002348: the destructor of the engine dynamic array of 8-byte elements
   (swv_types.h, after the byte array; +8 swvDoublewordArray_Move moves them, +0xc
   swvDoublewordArray_Allocate allocates, +0x10 swvDoublewordArray_Free frees; the procedural image's four
   array holders keep one at their +8, swvProceduralImage_ConstructArray; nothing is destroyed per
   element). The same body as swvWordArray_Destroy: its vtable stored again, the items (+4) freed and, when
   the count (+8) is -1 (swvArray_Reserve's move under way), the new buffer at +0xc; then the root table
   0x0100203C and, when deleting is set, the array freed (helper_free's second entry, 0x0102990c; a tail
   jump at 0x0102aaf4). Evidence: 0x0102aaac - 0x0102aaf8 (`str r0, [r4]`, `ldr r0, [r4, #4]` / `bl
   0x01029908`, `cmn r0, #1` / `ldreq r0, [r4, #0xc]` / `bleq 0x01029908`, `str r0, [r4]`, `cmp r5, #0` /
   `bne 0x0102990c`; the literals 0x0102aafc / 0x0102ab00). Verified against the binary under emulation
   (unicorn, callees stubbed): 4,000 cases with the other eleven, the same. */
DoublewordArray::~DoublewordArray()
{
  operator delete(items);
  if (count == -1)
    operator delete((void *)capacity);
}

/* ==== 0x0102AFAC  (file offset 0x2AFAC)  swvAlignmentNodeArray_Destroy =============================== */
/* GUESS: name. A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached
   only through slot +0x0 of the engine vtable 0x010023CC: the destructor of an alignment tracker's array
   of aligned nodes (tracker +8; swv_types.h, the alignment reference trackers; made by
   swvAlignment_RegisterReference, swvArray_Construct then the vtable; the other slots: +0x8
   swvAlignmentNodeArray_Move moves, +0xc swvAlignmentNodeArray_Allocate allocates, +0x10
   swvAlignmentNodeArray_Free frees, the elements being plain node pointers). The same body as
   swvWordArray_Destroy: its vtable stored again, the items (+4) freed and, when the count (+8) is -1
   (swvArray_Reserve's move under way), the new buffer at +0xc; then the root table 0x0100203C and, when
   deleting is set, the array freed (helper_free's second entry, 0x0102990c; a tail jump at 0x0102aff4).
   Not called directly: swvAlignmentTracker_Destroy tears the array down inline. Evidence: 0x0102afac -
   0x0102aff8 (`str r0, [r4]`, `ldr r0, [r4, #4]` / `bl 0x01029908`, `cmn r0, #1` / `ldreq r0, [r4, #0xc]`
   / `bleq 0x01029908`, `str r0, [r4]`, `cmp r5, #0` / `movne r0, r4` / `bne 0x0102990c`). Verified against
   the binary under emulation (unicorn, callees stubbed): 2,500 cases with the other five, the same. */
AlignmentNodeArray::~AlignmentNodeArray()
{
  operator delete(items);
  if (count == -1)
    operator delete((void *)capacity);
}

/* ==== 0x0102B0C0  (file offset 0x2B0C0)  swvGraphics3DLightTransformArray_Destroy ==================== */
/* GUESS: name. A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached
   only through slot +0x0 of the engine vtable 0x010023E4: the destructor of the Graphics3D's light
   transform array (+0x104: engine float matrices, 0x44 bytes each, in step with the light array; items
   +0x108, count +0x10c, capacity +0x110; swv_types.h, Graphics3D; made by its constructor
   swvGraphics3D_Construct; the other slots: +0x8 swvGraphics3DLightTransformArray_Move moves, +0xc
   swvGraphics3DLightTransformArray_Allocate allocates and constructs, +0x10
   swvGraphics3DLightTransformArray_Free destroys and frees). Its vtable stored again; the matrices
   destroyed and their buffer freed (swv_vec_delete with the element size and swv_Matrix4Destroy, deleting
   0) and, when the count (+8) is -1 (swvArray_Reserve's move under way), the new buffer at +0xc the same
   way; then the root table 0x0100203C and, when deleting is set, the array freed (helper_free's second
   entry, 0x0102990c; a tail jump at 0x0102b128). Not called directly: the Graphics3D destructor
   swvGraphics3D_Destroy tears the array down inline. Evidence: 0x0102b0c0 - 0x0102b12c (`str r0, [r4]`,
   `mov r3, #0` / `mov r2, r5` / `mov r1, #0x44` / `ldr r0, [r4, #4]` / `bl 0x01000474`, `cmn r0, #1` and
   the same call under eq on +0xc, `str r0, [r4]`, `cmp r6, #0` / `movne r0, r4` / `bne 0x0102990c`).
   Verified against the binary under emulation (unicorn, swv_vec_delete and helper_free stubbed): 1,500
   cases with the other two, the same. */
Graphics3DLightTransformArray::~Graphics3DLightTransformArray()
{
  delete[] ((Matrix4 *)items);
  if (count == -1)
    delete[] ((Matrix4 *)capacity);
}

/* ==== 0x0102B13C  (file offset 0x2B13C)  swvGraphics3DLightArray_Destroy ============================= */
/* GUESS: name. A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached
   only through slot +0x0 of the engine vtable 0x010023F8: the destructor of the Graphics3D's light array
   (+0xf4: a word each, the native Lights; items +0xf8, count +0xfc, capacity +0x100; swv_types.h,
   Graphics3D; made by its constructor swvGraphics3D_Construct; the other slots: +0x8
   swvGraphics3DLightArray_Move moves, +0xc swvGraphics3DLightArray_Allocate allocates, +0x10
   swvGraphics3DLightArray_Free frees). The same body as swvWordArray_Destroy: its vtable stored again, the
   items (+4) freed and, when the count (+8) is -1 (swvArray_Reserve's move under way), the new buffer at
   +0xc; then the root table 0x0100203C and, when deleting is set, the array freed (helper_free's second
   entry, 0x0102990c; a tail jump at 0x0102b184). Not called directly: the Graphics3D destructor
   swvGraphics3D_Destroy tears the array down inline. Evidence: 0x0102b13c - 0x0102b188 (`str r0, [r4]`,
   `ldr r0, [r4, #4]` / `bl 0x01029908`, `cmn r0, #1` / `ldreq r0, [r4, #0xc]` / `bleq 0x01029908`, `str
   r0, [r4]`, `cmp r5, #0` / `movne r0, r4` / `bne 0x0102990c`). Verified against the binary under
   emulation (unicorn, helper_free stubbed): 1,500 cases with the other two, the same. */
Graphics3DLightArray::~Graphics3DLightArray()
{
  operator delete(items);
  if (count == -1)
    operator delete((void *)capacity);
}

/* ==== 0x0102B3D0  (file offset 0x2B3D0)  swvLightArray_Destroy ======================================= */
/* GUESS: name. The destructor of an engine dynamic array of 4-byte elements (slot +0x0 of its engine
   vtable 0x010024C4; +8 swvLightArray_Move moves them, +0xc swvLightArray_Allocate allocates, +0x10
   swvLightArray_Free frees; nothing is destroyed per element). Its one user is the World's +0x90
   (swvWorld_Construct builds it, swvWorld_Destroy tears it down inline): swvWorld_CollectLights walks the
   World's scene graph and appends each enabled node (+0x3d bit 0) whose engine type (its slot +4) is 12, a
   Light (JSR-184 1.1, the file format's section 11.13 Light, ObjectType 12); GUESS: the World's light
   list. The same body as swvWordArray_Destroy: its vtable stored again, the items (+4) freed and, when the
   count (+8) is -1 (swvArray_Reserve's move under way), the new buffer at +0xc; then the root table
   0x0100203C and, when deleting is set, the array freed (helper_free's second entry, 0x0102990c; a tail
   jump at 0x0102b418). Evidence: 0x0102b3d0 - 0x0102b41c (`str r0, [r4]`, `ldr r0, [r4, #4]` / `bl
   0x01029908`, `cmn r0, #1` / `ldreq r0, [r4, #0xc]` / `bleq 0x01029908`, `str r0, [r4]`, `cmp r5, #0` /
   `bne 0x0102990c`; the literals 0x0102b420 / 0x0102b424). Verified against the binary under emulation
   (unicorn, callees stubbed): 1,000 cases with the other two, the same. */
LightArray::~LightArray()
{
  operator delete(items);
  if (count == -1)
    operator delete((void *)capacity);
}

/* ==== 0x0102B524  (file offset 0x2B524)  swvVec3Array_Destroy ======================================== */
/* GUESS: name. The destructor of an engine dynamic array of 12-byte x, y, z vectors (slot +0x0 of its
   engine vtable 0x010024DC; +8 swvVec3Array_Move moves them, +0xc swvVec3Array_Allocate allocates and
   constructs them with swvVec3_Construct, +0x10 swvVec3Array_Free destroys and frees them). Its users: the
   renderer's +0x97c and the SkinnedMesh's work buffer (+0x104, swvSkinnedMesh_New builds it), both torn
   down inline by their destructors. Its vtable stored again; the items (+4) destroyed and freed
   (swv_vec_delete with 0xc and swvVec3_Destroy) and, when the count (+8) is -1 (swvArray_Reserve's move
   under way), the new buffer at +0xc the same way; then the root table 0x0100203C and, when deleting is
   set, the array freed (helper_free's second entry, 0x0102990c; a tail jump at 0x0102b590). Evidence:
   0x0102b524 - 0x0102b594 (`str r0, [r4]`, `mov r1, #0xc` / `ldr r0, [r4, #4]` / `bl 0x01000474`, `cmn r0,
   #1` / `ldr r0, [r4, #0xc]` / `bl 0x01000474`, `str r0, [r4]`, `cmp r6, #0` / `bne 0x0102990c`; the
   literals 0x0102b598 - 0x0102b5a0). Verified against the binary under emulation (unicorn, callees
   stubbed): 1,000 cases with the other two, the same. */
Vec3Array::~Vec3Array()
{
  delete[] ((Vec3 *)items);
  if (count == -1)
    delete[] ((Vec3 *)capacity);
}

/* ==== 0x0102B5A4  (file offset 0x2B5A4)  swvVertexStageEntryArray_Destroy ============================ */
/* GUESS: name. A routine Ghidra has no function for, and which swv21brew.c lacked until now
   (CreateHandWrittenFunctions.java makes it), slot +0x0 of the engine vtable 0x010024F0: the destructor of
   a renderer vertex stage's array of 0x50-byte entries (the stage's +0xe0; swvVertexStage_Construct builds
   it, swvVertexStage_Destroy, the stage's destructor, tears it down inline; slot +0xc
   swvVertexStageEntryArray_Allocate allocates and constructs them with swvVertexStageEntry_Construct;
   nothing is destroyed per entry). The same body as swvWordArray_Destroy: its vtable stored again, the
   items (+4) freed and, when the count (+8) is -1 (swvArray_Reserve's move under way), the new buffer at
   +0xc; then the root table 0x0100203C and, when deleting is set, the array freed (helper_free's second
   entry, 0x0102990c; a tail jump at 0x0102b5ec). Evidence: 0x0102b5a4 - 0x0102b5f0 (`str r0, [r4]`, `ldr
   r0, [r4, #4]` / `bl 0x01029908`, `cmn r0, #1` / `ldreq r0, [r4, #0xc]` / `bleq 0x01029908`, `str r0,
   [r4]`, `cmp r5, #0` / `bne 0x0102990c`; the literals 0x0102b5f4 / 0x0102b5f8). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,000 cases with the other nine, the same. */
VertexStageEntryArray::~VertexStageEntryArray()
{
  operator delete(items);
  if (count == -1)
    operator delete((void *)capacity);
}

/* ==== 0x0102B5FC  (file offset 0x2B5FC)  swvReferenceArray_Destroy =================================== */
/* GUESS: name. Reached only through slot +0x0 of the engine vtable 0x01002504: the destructor of the
   temporary array of native object pointers that swvObject3D_GetReferences builds (swv_New_2(0x10)) for
   swvObject3D_References and deletes through this slot (the other slots: +0x8 swvReferenceArray_Move
   moves, +0xc swvReferenceArray_Allocate allocates, +0x10 swvReferenceArray_Free frees). Its vtable stored
   again; the items (+4) freed and, when the count (+8) is -1 (swvArray_Reserve's move under way), the new
   buffer at +0xc; then the root table 0x0100203C and, when deleting is set, the array freed (helper_free's
   second entry, 0x0102990c; a tail jump at 0x0102b644). Evidence: 0x0102b5fc - 0x0102b648 (`str r0, [r4]`,
   `ldr r0, [r4, #4]` / `bl 0x01029908`, `cmn r0, #1` / `ldreq r0, [r4, #0xc]` / `bleq 0x01029908`, `str
   r0, [r4]`, `cmp r5, #0` / `bne 0x0102990c`). Verified against the binary under emulation (unicorn,
   callees stubbed): 5,500 cases with the other 54 functions of its round, the same. */
ReferenceArray::~ReferenceArray()
{
  operator delete(items);
  if (count == -1)
    operator delete((void *)capacity);
}

/* ==== 0x0102B654  (file offset 0x2B654)  swvClipVertexArray_Destroy ================================== */
/* GUESS: name. Reached only through slot +0x0 of the engine vtable 0x01002518: the destructor of the
   renderer's clip vertices (+0x10c: 0x44-byte vertices, swvClipVertex_Construct constructs them,
   swvClipVertex_Destroy destroys them; the renderer's constructor swvRenderer_Construct builds it,
   swvRenderer_Destroy tears it down inline) (the other slots: +0x8 swvClipVertexArray_Move moves, +0xc
   swvClipVertexArray_Allocate allocates, +0x10 swvClipVertexArray_Free frees). Its vtable stored again;
   the elements destroyed and their buffer freed (swv_vec_delete with the element size and
   swvClipVertex_Destroy, deleting 0) and, when the count (+8) is -1 (swvArray_Reserve's move under way),
   the new buffer at +0xc the same way; then the root table 0x0100203C and, when deleting is set, the array
   freed (helper_free's second entry, 0x0102990c; a tail jump at 0x0102b6c0). Evidence: 0x0102b654 -
   0x0102b6c4 (`str r0, [r4]`, `mov r1, #0x44` / `bl 0x01000474` on +4, `cmn r0, #1` and the same call
   under eq on +0xc, `str r0, [r4]`, `cmp r6, #0` / `bne 0x0102990c`). Verified against the binary under
   emulation (unicorn, callees stubbed): 5,500 cases with the other 54 functions of its round, the
   same. */
ClipVertexArray::~ClipVertexArray()
{
  delete[] ((ClipVertex *)items);
  if (count == -1)
    delete[] ((ClipVertex *)capacity);
}

/* ==== 0x0102B6D4  (file offset 0x2B6D4)  swvAppearanceArray_Destroy ================================== */
/* GUESS: name. Reached only through slot +0x0 of the engine vtable 0x0100252C: the destructor of the
   Mesh's appearances (+0x9c: an Appearance pointer per submesh; swvMesh_Construct and the Init functions
   of Mesh, MorphingMesh and SkinnedMesh build it, swvMesh_Destroy releases the appearances and tears it
   down inline) (the other slots: +0x8 swvAppearanceArray_Move moves, +0xc swvAppearanceArray_Allocate
   allocates, +0x10 swvAppearanceArray_Free frees). Its vtable stored again; the items (+4) freed and, when
   the count (+8) is -1 (swvArray_Reserve's move under way), the new buffer at +0xc; then the root table
   0x0100203C and, when deleting is set, the array freed (helper_free's second entry, 0x0102990c; a tail
   jump at 0x0102b71c). Evidence: 0x0102b6d4 - 0x0102b720 (`str r0, [r4]`, `ldr r0, [r4, #4]` / `bl
   0x01029908`, `cmn r0, #1` / `ldreq r0, [r4, #0xc]` / `bleq 0x01029908`, `str r0, [r4]`, `cmp r5, #0` /
   `bne 0x0102990c`). Verified against the binary under emulation (unicorn, callees stubbed): 5,500 cases
   with the other 54 functions of its round, the same. */
AppearanceArray::~AppearanceArray()
{
  operator delete(items);
  if (count == -1)
    operator delete((void *)capacity);
}

/* ==== 0x0102B72C  (file offset 0x2B72C)  swvCleanupObjectArray_Destroy =============================== */
/* GUESS: name. Reached only through slot +0x0 of the engine vtable 0x01002540: the destructor of a cleanup
   frame's objects (the frame's +4; swvCleanupFrame_Construct builds it, swvCleanupFrame_Destroy and
   swvCleanupFrame_Destroy_2 tear it down inline) (the other slots: +0x8 swvCleanupObjectArray_Move moves,
   +0xc swvCleanupObjectArray_Allocate allocates, +0x10 swvCleanupObjectArray_Free frees). Its vtable
   stored again; the items (+4) freed and, when the count (+8) is -1 (swvArray_Reserve's move under way),
   the new buffer at +0xc; then the root table 0x0100203C and, when deleting is set, the array freed
   (helper_free's second entry, 0x0102990c; a tail jump at 0x0102b774). Evidence: 0x0102b72c - 0x0102b778
   (`str r0, [r4]`, `ldr r0, [r4, #4]` / `bl 0x01029908`, `cmn r0, #1` / `ldreq r0, [r4, #0xc]` / `bleq
   0x01029908`, `str r0, [r4]`, `cmp r5, #0` / `bne 0x0102990c`). Verified against the binary under
   emulation (unicorn, callees stubbed): 5,500 cases with the other 54 functions of its round, the same. */
CleanupObjectArray::~CleanupObjectArray()
{
  operator delete(items);
  if (count == -1)
    operator delete((void *)capacity);
}

/* ==== 0x0102B90C  (file offset 0x2B90C)  swvIndexBufferArray_Destroy ================================= */
/* GUESS: name. Reached only through slot +0x0 of the engine vtable 0x0100255C: the destructor of the
   Mesh's index buffers (+0x8c: an IndexBuffer pointer per submesh; swvMesh_Construct and the Init
   functions of Mesh, MorphingMesh and SkinnedMesh build it, swvMesh_Destroy releases the buffers and tears
   it down inline) (the other slots: +0x8 swvIndexBufferArray_Move moves, +0xc swvIndexBufferArray_Allocate
   allocates, +0x10 swvIndexBufferArray_Free frees). Its vtable stored again; the items (+4) freed and,
   when the count (+8) is -1 (swvArray_Reserve's move under way), the new buffer at +0xc; then the root
   table 0x0100203C and, when deleting is set, the array freed (helper_free's second entry, 0x0102990c; a
   tail jump at 0x0102b954). Evidence: 0x0102b90c - 0x0102b958 (`str r0, [r4]`, `ldr r0, [r4, #4]` / `bl
   0x01029908`, `cmn r0, #1` / `ldreq r0, [r4, #0xc]` / `bleq 0x01029908`, `str r0, [r4]`, `cmp r5, #0` /
   `bne 0x0102990c`). Verified against the binary under emulation (unicorn, callees stubbed): 5,500 cases
   with the other 54 functions of its round, the same. */
IndexBufferArray::~IndexBufferArray()
{
  operator delete(items);
  if (count == -1)
    operator delete((void *)capacity);
}

/* ==== 0x0102B964  (file offset 0x2B964)  swvVertexStageVectorArray_Destroy =========================== */
/* GUESS: name. The destructor of the vertex stage's arrays of 12-byte vectors (slot +0x0 of their engine
   vtable 0x01002570; +8 swvVertexStageVectorArray_Move moves them, +0xc swvVertexStageVectorArray_Allocate
   allocates, +0x10 swvVertexStageVectorArray_Free frees; the stage's +0x90 and +0xa0, built by
   swvVertexStage_Construct, torn down inline by swvVertexStage_Destroy). Its vtable stored again; the
   items (+4) destroyed and freed (swv_vec_delete with the element size 12 and
   swvVertexStageVector_Destroy, deleting 0) and, when the count (+8) is -1 (swvArray_Reserve's move under
   way), the new buffer at +0xc the same way; then the root table 0x0100203C and, when deleting is set, the
   array freed (helper_free's second entry, 0x0102990c; a tail jump at 0x0102b9d0). Evidence: 0x0102b964 -
   0x0102b9d4 (`str r0, [r4]`, `mov r1, #0xc` / `ldr r0, [r4, #4]` / `bl 0x01000474`, `cmn r0, #1` / `bne`,
   the same on `[r4, #0xc]`, `str r0, [r4]`, `cmp r6, #0` / `bne 0x0102990c`; the literal 0x0102b9dc is
   swvVertexStageVector_Destroy's PC-relative offset, not an integer). Verified against the binary under
   emulation (unicorn, callees stubbed): 4,000 cases with the other eleven, the same. */
VertexStageVectorArray::~VertexStageVectorArray()
{
  delete[] ((VertexStageVector *)items);
  if (count == -1)
    delete[] ((VertexStageVector *)capacity);
}

/* ==== 0x0102B9E4  (file offset 0x2B9E4)  swvMorphTargetArray_Destroy ================================= */
/* GUESS: name. A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached
   only through slot +0x0 of the engine vtable 0x01002584: the destructor of a morph target array (a word
   each, the targets' native VertexBuffers): a MorphingMesh's own (+0xc4, items +0xc8, count +0xcc;
   swv_types.h, Mesh; made by its constructor swvMorphingMesh_Construct) and the temporary ones
   swvMorphingMesh_Init and swvMorphingMesh_InitSingle build and release through swvCleanupHolder_Destroy;
   the other slots: +0x8 swvMorphTargetArray_Move moves, +0xc swvMorphTargetArray_Allocate allocates, +0x10
   swvMorphTargetArray_Free frees. The same body as swvWordArray_Destroy: its vtable stored again, the
   items (+4) freed and, when the count (+8) is -1 (swvArray_Reserve's move under way), the new buffer at
   +0xc; then the root table 0x0100203C and, when deleting is set, the array freed (helper_free's second
   entry, 0x0102990c; a tail jump at 0x0102ba2c). Evidence: 0x0102b9e4 - 0x0102ba30 (`str r0, [r4]`, `ldr
   r0, [r4, #4]` / `bl 0x01029908`, `cmn r0, #1` / `ldreq r0, [r4, #0xc]` / `bleq 0x01029908`, `str r0,
   [r4]`, `cmp r5, #0` / `movne r0, r4` / `bne 0x0102990c`). Verified against the binary under emulation
   (unicorn, helper_free stubbed): 1,000 cases, the same. */
MorphTargetArray::~MorphTargetArray()
{
  operator delete(items);
  if (count == -1)
    operator delete((void *)capacity);
}

/* ==== 0x0102BA3C  (file offset 0x2BA3C)  swvM3GObjectTable_Destroy =================================== */
/* GUESS: name. A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached
   only through slot +0x0 of the engine vtable 0x01002598: the destructor of the M3G reader's object table
   (+0xa0; swv_types.h, the M3G reader; a word for each object, the Header's first, M3G file format section
   10.1; made by swvM3GReader_Construct; the other slots: +0x8 swvM3GObjectTable_Move moves, +0xc
   swvM3GObjectTable_Allocate allocates, +0x10 swvM3GObjectTable_Free frees). The same body as
   swvWordArray_Destroy: its vtable stored again, the items (+4) freed and, when the count (+8) is -1
   (swvArray_Reserve's move under way), the new buffer at +0xc; then the root table 0x0100203C and, when
   deleting is set, the array freed (helper_free's second entry, 0x0102990c; a tail jump at 0x0102ba84).
   Not called directly: the reader's destructor swvM3GReader_Destroy releases the objects and tears the
   table down inline. Evidence: 0x0102ba3c - 0x0102ba88 (`str r0, [r4]`, `ldr r0, [r4, #4]` / `bl
   0x01029908`, `cmn r0, #1` / `ldreq r0, [r4, #0xc]` / `bleq 0x01029908`, `str r0, [r4]`, `cmp r5, #0` /
   `movne r0, r4` / `bne 0x0102990c`). Verified against the binary under emulation (unicorn, helper_free
   stubbed): 1,000 cases, the same. */
M3GObjectTable::~M3GObjectTable()
{
  operator delete(items);
  if (count == -1)
    operator delete((void *)capacity);
}

/* ==== 0x0102BBA0  (file offset 0x2BBA0)  swvAnimationTrackArray_Destroy ============================== */
/* GUESS: name. Reached only through slot +0x0 of the engine vtable 0x010025AC: the destructor of GUESS: an
   object's animation tracks (pointers; swvObject3D_AddAnimationTrackValue builds it,
   swvAnimationTrackList_Destroy releases the tracks and tears it down inline) (the other slots: +0x8
   swvAnimationTrackArray_Move moves, +0xc swvAnimationTrackArray_Allocate allocates, +0x10
   swvAnimationTrackArray_Free frees). Its vtable stored again; the items (+4) freed and, when the count
   (+8) is -1 (swvArray_Reserve's move under way), the new buffer at +0xc; then the root table 0x0100203C
   and, when deleting is set, the array freed (helper_free's second entry, 0x0102990c; a tail jump at
   0x0102bbe8). Evidence: 0x0102bba0 - 0x0102bbec (`str r0, [r4]`, `ldr r0, [r4, #4]` / `bl 0x01029908`,
   `cmn r0, #1` / `ldreq r0, [r4, #0xc]` / `bleq 0x01029908`, `str r0, [r4]`, `cmp r5, #0` / `bne
   0x0102990c`). Verified against the binary under emulation (unicorn, callees stubbed): 5,500 cases with
   the other 54 functions of its round, the same. */
AnimationTrackArray::~AnimationTrackArray()
{
  operator delete(items);
  if (count == -1)
    operator delete((void *)capacity);
}

/* ==== 0x0102BBF8  (file offset 0x2BBF8)  swvRendererLightArray_Destroy =============================== */
/* GUESS: name. Reached only through slot +0x0 of the engine vtable 0x010025C0: the destructor of the
   renderer's light list (+0x98c: 0x90-byte lights, swvRendererLight_Construct constructs them,
   swvRendererLight_Destroy destroys them; swvRenderer_Construct builds it, swvRenderer_Destroy tears it
   down inline) (the other slots: +0x8 swvRendererLightArray_Move moves, +0xc
   swvRendererLightArray_Allocate allocates, +0x10 swvRendererLightArray_Free frees). Its vtable stored
   again; the elements destroyed and their buffer freed (swv_vec_delete with the element size and
   swvRendererLight_Destroy, deleting 0) and, when the count (+8) is -1 (swvArray_Reserve's move under
   way), the new buffer at +0xc the same way; then the root table 0x0100203C and, when deleting is set, the
   array freed (helper_free's second entry, 0x0102990c; a tail jump at 0x0102bc64). Evidence: 0x0102bbf8 -
   0x0102bc68 (`str r0, [r4]`, `mov r1, #0x90` / `bl 0x01000474` on +4, `cmn r0, #1` and the same call
   under eq on +0xc, `str r0, [r4]`, `cmp r6, #0` / `bne 0x0102990c`). Verified against the binary under
   emulation (unicorn, callees stubbed): 5,500 cases with the other 54 functions of its round, the same. */
RendererLightArray::~RendererLightArray()
{
  delete[] ((RendererLight *)items);
  if (count == -1)
    delete[] ((RendererLight *)capacity);
}

/* ==== 0x0102BC78  (file offset 0x2BC78)  swvCleanupFrameArray_Destroy ================================ */
/* GUESS: name. A routine Ghidra has no function for, and which swv21brew.c lacked until now
   (CreateHandWrittenFunctions.java makes it), slot +0x0 of the engine vtable 0x010025D4: the destructor of
   the cleanup stack's frame array (the stack's +4; swvCleanupStack_Create builds it,
   swvCleanupStack_Destroy deletes the frames and tears it down inline; the elements are frame pointers).
   The same body as swvWordArray_Destroy: its vtable stored again, the items (+4) freed and, when the count
   (+8) is -1 (swvArray_Reserve's move under way), the new buffer at +0xc; then the root table 0x0100203C
   and, when deleting is set, the array freed (helper_free's second entry, 0x0102990c; a tail jump at
   0x0102bcc0). Evidence: 0x0102bc78 - 0x0102bcc4 (`str r0, [r4]`, `ldr r0, [r4, #4]` / `bl 0x01029908`,
   `cmn r0, #1` / `ldreq r0, [r4, #0xc]` / `bleq 0x01029908`, `str r0, [r4]`, `cmp r5, #0` / `bne
   0x0102990c`; the literals 0x0102bcc8 / 0x0102bccc). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases with the other nine, the same. */
CleanupFrameArray::~CleanupFrameArray()
{
  operator delete(items);
  if (count == -1)
    operator delete((void *)capacity);
}

/* ==== 0x0102BCD0  (file offset 0x2BCD0)  swvRaySegmentArray_Destroy ================================== */
/* GUESS: name. A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached
   only through slot +0x0 of the engine vtable 0x010025E8: the destructor of the pick state's array of
   0x18-byte ray segments (the segment stack's +4, pick state +8; swvPickState_Destroy and
   swvRaySegmentStack_Destroy tear it down inline; the other slots: +0x8 swvRaySegmentArray_Move moves,
   +0xc swvRaySegmentArray_Allocate allocates, +0x10 swvRaySegmentArray_Free destroys and frees). Its
   vtable stored again; the segments destroyed and their buffer freed (swv_vec_delete with 0x18 and
   swvRaySegment_Destroy, deleting 0) and, when the count (+8) is -1 (swvArray_Reserve's move under way),
   the new buffer at +0xc the same way; then the root table 0x0100203C and, when deleting is set, the array
   freed (helper_free's second entry, 0x0102990c; a tail jump at 0x0102bd38). Evidence: 0x0102bcd0 -
   0x0102bd3c (`str r0, [r4]`, `mov r2, r5` / `mov r1, #0x18` / `ldr r0, [r4, #4]` / `bl 0x01000474`, `cmn
   r0, #1` and the same call under eq on +0xc, `str r0, [r4]`, `cmp r6, #0` / `bne 0x0102990c`). Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the other nine, the
   same. */
RaySegmentArray::~RaySegmentArray()
{
  delete[] ((RaySegment *)items);
  if (count == -1)
    delete[] ((RaySegment *)capacity);
}

/* ==== 0x0102BDD0  (file offset 0x2BDD0)  swvSkinBoneArray_Destroy ==================================== */
/* GUESS: name. A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached
   only through slot +0x0 of the engine vtable 0x01002600: the destructor of the SkinnedMesh's bone table
   (+0xc0: 12-byte SwvSkinBone; swvSkinnedMesh_New builds it, swvSkinnedMesh_Destroy tears it down inline)
   (the other slots: +0x8 swvSkinBoneArray_Move moves, +0xc swvSkinBoneArray_Allocate allocates, +0x10
   swvSkinBoneArray_Free frees). Its vtable stored again; the items (+4) freed and, when the count (+8) is
   -1 (swvArray_Reserve's move under way), the new buffer at +0xc; then the base array destructor
   (swvArray_Destroy, deleting 0) and, when deleting is set, the array freed (helper_free's second entry,
   0x0102990c; a tail jump at 0x0102be18). Evidence: 0x0102bdd0 - 0x0102be1c (`str r0, [r4]`, `ldr r0, [r4,
   #4]` / `bl 0x01029908`, `cmn r0, #1` / `ldreq r0, [r4, #0xc]` / `bleq 0x01029908`, `bl 0x01029c00`, `cmp
   r5, #0` / `bne 0x0102990c`). Verified against the binary under emulation (unicorn, callees stubbed):
   5,500 cases with the other 54 functions of its round, the same. */
SkinBoneArray::~SkinBoneArray()
{
  operator delete(items);
  if (count == -1)
    operator delete((void *)capacity);
}

/* ==== 0x0102BE24  (file offset 0x2BE24)  swvSkinBoneEntryArray_Destroy =============================== */
/* GUESS: name. A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached
   only through slot +0x0 of the engine vtable 0x01002614: the destructor of the SkinnedMesh's bone entries
   (+0xb0: 0x90 bytes, swvSkinBoneEntry_Construct constructs them, swvSkinBoneEntry_Copy copies them,
   swvSkinBoneEntry_Destroy destroys them; swvSkinnedMesh_New builds it, swvSkinnedMesh_Destroy tears it
   down inline) (the other slots: +0x8 swvSkinBoneEntryArray_Move moves, +0xc
   swvSkinBoneEntryArray_Allocate allocates, +0x10 swvSkinBoneEntryArray_Free frees). Its vtable stored
   again; the elements destroyed and their buffer freed (swv_vec_delete with the element size and
   swvSkinBoneEntry_Destroy, deleting 0) and, when the count (+8) is -1 (swvArray_Reserve's move under
   way), the new buffer at +0xc the same way; then the base array destructor (swvArray_Destroy, deleting 0)
   and, when deleting is set, the array freed (helper_free's second entry, 0x0102990c; a tail jump at
   0x0102be8c). Evidence: 0x0102be24 - 0x0102be90 (`str r0, [r4]`, `mov r1, #0x90` / `bl 0x01000474` on +4,
   `cmn r0, #1` and the same call under eq on +0xc, `bl 0x01029c00`, `cmp r6, #0` / `bne 0x0102990c`).
   Verified against the binary under emulation (unicorn, callees stubbed): 5,500 cases with the other 54
   functions of its round, the same. */
SkinBoneEntryArray::~SkinBoneEntryArray()
{
  delete[] ((SkinBoneEntry *)items);
  if (count == -1)
    delete[] ((SkinBoneEntry *)capacity);
}

/* ==== 0x0102BE9C  (file offset 0x2BE9C)  swvUserParameterArray_Destroy =============================== */
/* GUESS: name. A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached
   only through slot +0x0 of the engine vtable 0x01002628: the destructor of an Object3D's user parameter
   array (+0x14; swv_types.h, Object3D; 12-byte entries: parameterID +0, the bytes +4, their length +8, M3G
   file format section 11.19; made by swvM3G_ReadObject3D, swvObject3D_SetUserParameterValue and the
   duplicate swvObject3D_CopyFrom; the other slots: +0x8 swvUserParameterArray_Move moves, +0xc
   swvUserParameterArray_Allocate allocates, +0x10 swvUserParameterArray_Free frees). The same body as
   swvWordArray_Destroy: its vtable stored again, the items (+4) freed and, when the count (+8) is -1
   (swvArray_Reserve's move under way), the new buffer at +0xc; then the root table 0x0100203C and, when
   deleting is set, the array freed (helper_free's second entry, 0x0102990c; a tail jump at 0x0102bee4).
   The entries' bytes are not freed here: swvObject3D_ClearUserParametersValue frees them first, then
   reaches this routine through its virtual call (deleting 1). Evidence: 0x0102be9c - 0x0102bee8 (`str r0,
   [r4]`, `ldr r0, [r4, #4]` / `bl 0x01029908`, `cmn r0, #1` / `ldreq r0, [r4, #0xc]` / `bleq 0x01029908`,
   `str r0, [r4]`, `cmp r5, #0` / `movne r0, r4` / `bne 0x0102990c`). Verified against the binary under
   emulation (unicorn, helper_free stubbed): 1,000 cases, the same. */
UserParameterArray::~UserParameterArray()
{
  operator delete(items);
  if (count == -1)
    operator delete((void *)capacity);
}

/* ==== 0x0102BF50  (file offset 0x2BF50)  swvSkinBoneSetArray_Destroy ================================= */
/* GUESS: name. Reached only through slot +0x0 of the engine vtable 0x0100263C: the destructor of the
   SkinnedMesh's bone sets (+0xd0: 0x4c-byte SwvSkinBoneSet, swvSkinBoneSet_Construct constructs them,
   swvSkin_CopyBoneSet copies them, swvSkinBoneSet_Destroy destroys them; swvSkinnedMesh_New builds it,
   swvSkinnedMesh_Destroy tears it down inline) (the other slots: +0x8 swvSkinBoneSetArray_Move moves, +0xc
   swvSkinBoneSetArray_Allocate allocates, +0x10 swvSkinBoneSetArray_Free frees). Its vtable stored again;
   the elements destroyed and their buffer freed (swv_vec_delete with the element size and
   swvSkinBoneSet_Destroy, deleting 0) and, when the count (+8) is -1 (swvArray_Reserve's move under way),
   the new buffer at +0xc the same way; then the base array destructor (swvArray_Destroy, deleting 0) and,
   when deleting is set, the array freed (helper_free's second entry, 0x0102990c; a tail jump at
   0x0102bfb8). Evidence: 0x0102bf50 - 0x0102bfbc (`str r0, [r4]`, `mov r1, #0x4c` / `bl 0x01000474` on +4,
   `cmn r0, #1` and the same call under eq on +0xc, `bl 0x01029c00`, `cmp r6, #0` / `bne 0x0102990c`).
   Verified against the binary under emulation (unicorn, callees stubbed): 5,500 cases with the other
   54 functions of its round, the same. */
SkinBoneSetArray::~SkinBoneSetArray()
{
  delete[] ((SkinBoneSet *)items);
  if (count == -1)
    delete[] ((SkinBoneSet *)capacity);
}

/* ==== 0x0102BFC8  (file offset 0x2BFC8)  swvRenderList_Destroy ======================================= */
/* GUESS: name. Reached only through slot +0x0 of the engine vtable 0x01002650: the destructor of the
   renderer's render list (+0x10: 0x14-byte items, swvRenderer_BuildRenderList fills it;
   swvRenderer_Construct builds it, swvRenderer_Destroy tears it down inline) (the other slots: +0x8
   swvRenderList_Move moves, +0xc swvRenderList_Allocate allocates, +0x10 swvRenderList_Free frees). Its
   vtable stored again; the items (+4) freed and, when the count (+8) is -1 (swvArray_Reserve's move under
   way), the new buffer at +0xc; then the root table 0x0100203C and, when deleting is set, the array freed
   (helper_free's second entry, 0x0102990c; a tail jump at 0x0102c010). Evidence: 0x0102bfc8 - 0x0102c014
   (`str r0, [r4]`, `ldr r0, [r4, #4]` / `bl 0x01029908`, `cmn r0, #1` / `ldreq r0, [r4, #0xc]` / `bleq
   0x01029908`, `str r0, [r4]`, `cmp r5, #0` / `bne 0x0102990c`). Verified against the binary under
   emulation (unicorn, callees stubbed): 5,500 cases with the other 54 functions of its round, the same. */
RenderList::~RenderList()
{
  operator delete(items);
  if (count == -1)
    operator delete((void *)capacity);
}

/* ==== 0x0102C020  (file offset 0x2C020)  swvAlignmentTrackerArray_Destroy ============================ */
/* GUESS: name. A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached
   only through slot +0x0 of the engine vtable 0x01002664: the destructor of the engine pointer array
   inside the alignment tracker list (swvAlignment_Trackers, list +4; swv_types.h, the alignment reference
   trackers; the other slots: +0x8 swvAlignmentTrackerArray_Move moves, +0xc
   swvAlignmentTrackerArray_Allocate allocates, +0x10 swvAlignmentTrackerArray_Free frees, the elements
   being plain pointers). The same body as swvWordArray_Destroy: its vtable stored again, the items (+4)
   freed and, when the count (+8) is -1 (swvArray_Reserve's move under way), the new buffer at +0xc; then
   the root table 0x0100203C and, when deleting is set, the array freed (helper_free's second entry,
   0x0102990c; a tail jump at 0x0102c068). Not called directly: swvAlignmentTrackerList_Destroy, the list's
   destructor, tears the array down inline. Evidence: 0x0102c020 - 0x0102c06c (`str r0, [r4]`, `ldr r0,
   [r4, #4]` / `bl 0x01029908`, `cmn r0, #1` / `ldreq r0, [r4, #0xc]` / `bleq 0x01029908`, `str r0, [r4]`,
   `cmp r5, #0` / `movne r0, r4` / `bne 0x0102990c`). Verified against the binary under emulation (unicorn,
   helper_free stubbed): 1,000 cases, the same. */
AlignmentTrackerArray::~AlignmentTrackerArray()
{
  operator delete(items);
  if (count == -1)
    operator delete((void *)capacity);
}

/* ==== 0x0102C4D0  (file offset 0x2C4D0)  swvAnimationTrackList_Destroy =============================== */
/* GUESS: name. The deleting destructor of an object's animation track list (the Object3D's +0x10,
   swv_types.h; swvObject3D_AddAnimationTrackValue makes it), called by swvObject3D_Destroy and
   swvObject3D_CopyFrom with 1; the list has no vtable of its own. Each track (the array at +0: items +4,
   count +8, reloaded each time) released (swv_NativeRelease on its +4, no NULL test); the int array at
   +0x10 (vtable 0x01001EE8, swvIntArray_Destroy's body) and the track array (vtable 0x010025AC,
   swvAnimationTrackArray_Destroy's body) torn down inline (helper_free on the items and, when the count is
   -1, on the new buffer), each ending with the root table 0x0100203C; then, when deleting is set, the list
   freed (helper_free's third entry, 0x01029910; a tail jump at 0x0102c570). Evidence: 0x0102c4d0 -
   0x0102c574 (the loop `ldr r0, [r4, #4]` / `add r0, r0, r5, lsl #2` / `ldr r0, [r0]` / `add r0, r0, #4` /
   `bl 0x01019f28` to `ldr r0, [r4, #8]` / `bgt`, `str r0, [r4, #0x10]`, `str r6, [r5]`, `str r0, [r4]`,
   each with `bl 0x01029908` / `bleq 0x01029908`, `str r6, [r4]`, `cmp r7, #0` / `bne 0x01029910`).
   Verified against the binary under emulation (unicorn, callees stubbed): 5,000 cases with the other nine
   of its round, the same. */
AnimationTrackList::~AnimationTrackList()
{
  int32 i;

  for (i = 0; i < count; i++)
    swv_NativeRelease(static_cast<RootInterface *>(((((AnimationTrack * *)items))[i])));

  /* the group counts and the tracks' array: ~IntArray and ~AnimationTrackArray, run after this body */
}

/* ==== 0x0102CC80  (file offset 0x2CC80)  swvSkin_BoneSetAt =========================================== */
/* GUESS: name. Returns the address of the bone set index in the list list (a SkinnedMesh's +0xd0:
   vtable +0, items +4, count +8, capacity +0xc; swv_types.h, SkinnedMesh): items + index * 0x4c, the
   size of SwvSkinBoneSet, with no bounds test. Its only caller is swvSkin_AppendBoneSet (the new entry,
   at the old count); swvSkin_FindOrAddBoneSet and swvSkinnedMesh_BoneSetMatrix do the same indexing
   inline. Evidence: 0x0102cc80 - 0x0102cc90 (`mov r2, #0x13` / `mul r1, r2, r1`, `ldr r0, [r0, #4]` /
   `add r0, r0, r1, lsl #2`, `bx lr`). */
SkinBoneSet *SkinBoneSetArray::boneSetAt(int32 index) const
{
  return ((SkinBoneSet *)items) + index;
}

/* ==== 0x01002A58  (file offset 0x02A58)  swvAnimationTrackArray_Construct ========================== */
/* The constructor of AnimationTrackArray: inlined by the compiler into swvObject3D_AddAnimationTrackValue (0x01002A58), the 0x20 bytes it allocates;
   written out here as the class constructor the C++ needs (the factory calls it). */
AnimationTrackArray::AnimationTrackArray()
{
}


/* ==== 0x01006518  (file offset 0x06518)  swvUserParameterArray_Construct ======================================== */
/* The constructor of UserParameterArray: inlined by the compiler into swvObject3D_CopyFrom (0x01006518), the 0x10 bytes it allocates;
   written out here as the class constructor the C++ needs (the factory calls it). */
UserParameterArray::UserParameterArray()
{
}


/* ==== 0x01018460  (file offset 0x18460)  swvFixedArray_Construct ================================= */
/* The constructor of FixedArray: inlined by the compiler into swvProceduralImage_Generate (0x01018460), the 0x10 bytes it allocates;
   written out here as the class constructor the C++ needs (the factory calls it). */
FixedArray::FixedArray()
{
  items = 0;
  count = 0;
  capacity = 0;
}


/* ==== 0x01033EC4  (file offset 0x33EC4)  swvIndexBufferArray_Construct ================================================ */
/* The constructor of IndexBufferArray: inlined by the compiler into swvMesh_Init (0x01033EC4), the 0x10 bytes it allocates;
   written out here as the class constructor the C++ needs (the factory calls it). */
IndexBufferArray::IndexBufferArray()
{
}


/* ==== 0x01033EC4  (file offset 0x33EC4)  swvAppearanceArray_Construct ================================================ */
/* The constructor of AppearanceArray: inlined by the compiler into swvMesh_Init (0x01033EC4), the 0x10 bytes it allocates;
   written out here as the class constructor the C++ needs (the factory calls it). */
AppearanceArray::AppearanceArray()
{
}


/* ==== 0x010343F4  (file offset 0x343F4)  swvMorphTargetArray_Construct ======================================== */
/* The constructor of MorphTargetArray: inlined by the compiler into swvMorphingMesh_Init (0x010343F4), the 0x10 bytes it allocates;
   written out here as the class constructor the C++ needs (the factory calls it). */
MorphTargetArray::MorphTargetArray()
{
}


/* ==== 0x01034F94  (file offset 0x34F94)  swvReferenceArray_Construct =================================== */
/* The constructor of ReferenceArray: inlined by the compiler into swvObject3D_GetReferences (0x01034F94), the 0x10 bytes it allocates;
   written out here as the class constructor the C++ needs (the factory calls it). */
ReferenceArray::ReferenceArray()
{
  items = 0;
  count = 0;
  capacity = 0;
}


}   /* namespace swv */
