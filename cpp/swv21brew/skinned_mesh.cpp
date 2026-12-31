/* skinned_mesh.cpp - SkinnedMesh */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01002C70  (file offset 0x02C70)  swvSkinnedMesh_FindOrAddBone ================================ */
/* GUESS: name. Returns the index of bone's entry in the SkinnedMesh's bone entries (the engine dynamic
   array at +0xb0, vtable 0x01002614: items +0xb4, 0x90 bytes each, the bone node at +0, count +0xb8,
   capacity +0xbc; the count read once), or adds one and returns the old count, its index: bone and each of
   its ancestors up to the skeleton (+0x38; the parent at +0x30) get the transform-reference flag (+0x3d
   bit 2, which swvGroup_RemoveChildValue refuses to break); a new entry is built on the stack (the bone;
   the two matrices, at-rest +4 and current +0x48, only their classification words +0x44 and +0x88 set,
   0x20; +0x8c 1), the array grown when full (its vtable +4 with swv_GrowCapacity(count + 1, capacity) and
   the count), the entry copied to the end (swvSkinBoneEntry_Copy) and the stack one destroyed
   (swvSkinBoneEntry_Destroy, 0). Only swvSkinnedMesh_AddTransformValue calls it (SkinnedMesh.addTransform;
   its at-rest matrix is filled there). As swvSkin_FindOrAddBoneSet does for the bone sets. Evidence:
   0x01002c70 - 0x01002d5c (`ldr r5, [r0, #0xb8]`, `add ip, r2, r2, lsl #3` / `add r3, r3, ip, lsl #4` /
   `ldr r3, [r3]` / `cmp r3, r1`, `str r2, [sp, #0x48]` / `str r2, [sp, #0x8c]` / `str r2, [sp, #0x90]` /
   `str r1, [sp, #4]`, `orr r2, r2, #4` / `strb r2, [r1, #0x3d]`, `ldr r3, [r0, #0x38]` / `ldrne r1, [r1,
   #0x30]`, `bl 0x0102df78` / `blx r3`, `bl 0x01027b08`, `bl 0x0102c590`, `mov r0, r5`). Verified against
   the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
int32 SkinnedMesh::findOrAddBone(Node *bone)
{
  uint32 entry[0x24];
  SkinBoneEntryArray *list = &field_b0;
  uint8 *node = (uint8 *)bone;
  int32 count = field_b0.count;
  int32 capacity;
  int32 i;

  for (i = 0; i < count; i++) {
    if (((SkinBoneEntry *)field_b0.items)[i].bone == bone)
      return i;
  }
  entry[0x11] = 0x20;
  entry[0x22] = 0x20;
  entry[0x23] = 1;
  *(uint8 **)(entry) = (uint8 *)bone;
  node[0x3d] |= 4;
  while (node != (uint8 *)firstChild) {
    node = *(uint8 **)(node + 0x30);
    node[0x3d] |= 4;
  }
  if (list->count == list->capacity) {
    capacity = swv::growCapacity(list->count + 1, list->capacity);
    list->reserve(capacity, list->count);
  }
  i = list->count;
  list->count = i + 1;
  ((SkinBoneEntry *)(list->items + i * 0x90))->copy((const uint8 *)entry);
  ((SkinBoneEntry *)entry)->~SkinBoneEntry();
  return count;
}

/* ==== 0x01003234  (file offset 0x03234)  swvSkinnedMesh_AddTransformValue ============================ */
/* GUESS: name. JSR-184 1.1, SkinnedMesh.addTransform(bone, weight, firstVertex, numVertices) on the mesh
   mesh: error -1302 (NullPointerException) for a NULL bone; -1301 (IllegalArgumentException) for a weight
   below 1, a bone that is neither the skeleton (+0x38) nor under it (swvNode_HasAncestor), or numVertices
   below 1; -1101 (IndexOutOfBoundsException) for a negative firstVertex or firstVertex + numVertices above
   0xffff (65535; a signed compare of the wrapped sum); then a 10-byte record (the weight, the two 16-bit
   vertex numbers, the bone's 16-bit index from swvSkinnedMesh_FindOrAddBone; 12 bytes zeroed on the stack)
   appended to the engine dynamic array at +0xc0 (+0xc4 the items, 12 bytes each, +0xc8 the count, +0xcc
   the capacity; when full, its vtable +4 called with the new capacity from swv_GrowCapacity(count + 1,
   capacity) and the count), the bone's at-rest matrix (+4 in its 0x90-byte entry of +0xb4) set by
   swvNode_TransformTo (this.getTransformTo(bone); -1000 ArithmeticException when it cannot be inverted,
   its result not read here) with its +0xc, +0x1c, +0x2c cleared and +0x3c 1.0, +0xac raised to the last
   vertex, +0xf0 cleared (to be rebuilt). No result: Ghidra's 64-bit one was the saved r0 (the mesh) and a
   stack word, restored by the `ldmia` (r0 - r3 pushed as the record's room). Evidence: 0x01003234 -
   0x01003394 (`movs r5, r1` / `bleq`, `cmp r10, #0x0` / `blle`, `ldr r1, [r4, #0x38]` / `cmp r1, r5` / `bl
   0x01013ac8` with r1 the skeleton, `cmp r6, #0x0` / `blle`, `add r9, r7, r6`, `cmp r7, #0x0` / `blt`,
   `subs r12, r9, #0xff00` / `subges r12, r12, #0xff` / `ble`, `stmia r0!, {r1, r2}` / `str r1`, the three
   `strh`, `ldr r1, [r4, #0xcc]` kept as swv_GrowCapacity's r1 (Ghidra had dropped it), `blx r3`, `mov r2,
   #0xa` / `bl 0x01000188`, `str r2, [r6, #0xc]!` / `str r1, [r6, #0x30]`, `strcc r0, [r4, #0xac]`). */
void SkinnedMesh::addTransform(Node *bone, int32 weight, int32 firstVertex, int32 numVertices)
{
  uint32 record[3];
  uint16 *halves = (uint16 *)record;
  SkinBoneArray *list = &field_c0;
  Matrix4 *restMatrix;
  int32 last;
  uint32 lastVertex;
  uint32 boneIndex;
  int32 capacity;
  int32 count;

  if (bone == NULL)
    swv::throwError(SWVE_NULL_POINTER);
  if (weight <= 0)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  if (firstChild != bone && bone->hasAncestor(firstChild) == 0)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  if (numVertices <= 0)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  last = (int32)((uint32)firstVertex + (uint32)numVertices);
  if (firstVertex < 0 || last > 0xffff)
    swv::throwError(SWVE_INDEX_OUT_OF_BOUNDS);
  boneIndex = (uint32)findOrAddBone(bone);
  record[0] = 0;
  record[1] = 0;
  record[2] = 0;
  record[0] = (uint32)weight;
  halves[2] = (uint16)firstVertex;
  halves[3] = (uint16)numVertices;
  halves[4] = (uint16)boneIndex;
  if (list->count == list->capacity) {
    capacity = swv::growCapacity(list->count + 1, list->capacity);
    list->reserve(capacity, list->count);
  }
  count = list->count;
  list->count = count + 1;
  memcpy(list->items + count * 0xc, record, 10);
  restMatrix = (Matrix4 *)(field_b0.items + boneIndex * 0x90 + 4);
  transformTo(bone, restMatrix);
  restMatrix->m[11] = 0;
  restMatrix->m[7] = 0;
  restMatrix->m[3] = 0;
  restMatrix->m[15] = 1.0f;
  lastVertex = ((uint32)last - 1) & 0xffff;
  if (field_ac < lastVertex)
    field_ac = lastVertex;
  field_f0 = 0;
}

/* ==== 0x010033A4  (file offset 0x033A4)  swvSkin_FindOrAddBoneSet ==================================== */
/* GUESS: name. Returns the index of the SkinnedMesh's bone set (the list at +0xd0: array +0xd4, count
   +0xd8, SwvSkinBoneSet) equal to boneSet (swvSkin_BoneSetsEqual), searching from 1 (0 is the no-bone
   template), or appends it (swvSkin_AppendBoneSet) and returns the old count, its index. Only
   swvSkin_BuildBoneSets calls it. Evidence: 0x010033a4 - 0x01003404 (`mov r4, #1`, `ldr r6, [r0, #0xd8]`
   read once (+0xd4 at each step: BoneSetsEqual writes neither), `mov r8, #0x13` / `mul` / `lsl #2` the
   0x4c-byte sets, `cmp r4, r6` / `blt`, `add r0, r5, #0xd0` / `bl 0x0100418c`, `mov r0, r6`). */
int32 SkinnedMesh::findOrAddBoneSet(const SkinBoneSet *boneSet)
{
  /* sets[index] below: swvSkin_BoneSetAt's indexing, inline in the binary */
  const SkinBoneSet *sets = ((const SkinBoneSet *)field_d0.items);
  int32 count = field_d0.count;
  int32 index = 1;

  while (index < count && boneSetsEqual(sets[index].bones, boneSet->bones) == 0)
    index++;
  if (index >= count) {
    field_d0.appendBoneSet(boneSet);
    index = count;
  }
  return index;
}

/* ==== 0x010047B0  (file offset 0x047B0)  swvSkin_BoneSetsEqual ======================================= */
/* GUESS: name. Whether two of a SkinnedMesh's bone sets (SwvSkinBoneSet: a stored one, a, and a new
   one, b) are the same: for each slot, the same index into the mesh's bone table (+0xc4, SwvSkinBone),
   or neither 0xffff (no bone) and both entries with the same weight and bone. Returns 1 or 0. Evidence
   (0x010047b0 - 0x01004844): r12 the result, r3 the slot, `ldrh` of both indices, `sub #0xff00` /
   `subs #0xff` for 0xffff (Ghidra's `uVar6 - 0xff00 ... != 0xff`), entries of 12 bytes (`add r12, r4,
   r4, lsl #1` / `lsl #2`), `ldr` +0 and `ldrh` +8 compared. A quirk: it compares 4 slots, but a bone
   set holds 2 (swvSkin_BuildBoneSets writes 2, swvSkin_VertexBones keeps the 2 heaviest); slots 2 and
   3 are the two halves of the transform's first float, the template's identity (1.0, 0x3f800000) in
   every set when they are compared, so they always match (GUESS: left from a limit of 4 bones per
   vertex). Only swvSkin_FindOrAddBoneSet calls it. */
int32 SkinnedMesh::boneSetsEqual(const uint16 *a, const uint16 *b)
{
  const SwvSkinBone *bones = ((const SwvSkinBone *)field_c0.items);
  int32 equal = 1;
  int32 i;

  for (i = 0; i < 4 && equal; i++) {
    if (a[i] != b[i]) {
      if (a[i] == 0xffff || b[i] == 0xffff)
        equal = 0;
      else
        equal = bones[a[i]].weight == bones[b[i]].weight && bones[a[i]].bone == bones[b[i]].bone;
    }
  }
  return equal;
}

/* ==== 0x01006810  (file offset 0x06810)  swvSkinnedMesh_CopyFrom ===================================== */
/* GUESS: name. Makes a SkinnedMesh a copy of source (JSR-184 1.1, Object3D.duplicate, the SkinnedMesh
   part): the Mesh part (swvMesh_CopyFrom), then source's skeleton (its first child, +0x38) duplicated by
   its engine vtable slot +0x10 and unlinked (swvNode_Detach), and set as the skeleton
   (swvSkinnedMesh_SetSkeleton; NULL without one); the four bone arrays (+0xb0, +0xc0, +0xd0, +0xe0)
   emptied (swvSkinBoneArray, swvSkinBoneEntryArray, swvSkinBoneSetArray and +0xe0), and each of source's
   bone transforms (+0xc0: 12-byte entries, the weight, the first vertex and vertex count halfwords, the
   bone index into +0xb0's 0x90-byte records, whose first word is the bone node) added again
   (swvSkinnedMesh_AddTransformValue) with the copy's bone, found in the mesh's own subtree
   (swvNode_FindCopy from source's +0x38 to the copy's); then +0xf0 cleared, +0xf4 and +0xf8 set (GUESS:
   stale), +0xac copied. Returns mesh. Ghidra had dropped the arguments of the first call. Called by
   swvSkinnedMesh_Clone. Evidence: 0x01006810 - 0x01006914 (`bl 0x01006c1c`, `ldr r0, [r6, #0x38]` / `movs
   r1, r0` / `beq`, `ldr r2, [r1, #0x10]` / `blx r1` / `bl 0x010261f0`, `bl 0x010231c4`, four `bl
   0x01023184` with 0, the loop on `[r7, #8]` (+0xc8): `ldrh r0, [r0, #8]` / `add r0, r0, r0, lsl #3` /
   `add r0, r3, r0, lsl #4`, `bl 0x0100ed84`, `ldr r2, [r3]` / `ldrh r0, [r3, #4]` / `ldrh r3, [r3, #6]` /
   `bl 0x01003234`, the stores to +0xf0 .. +0xf8 and +0xac). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases, the same. */
SkinnedMesh *SkinnedMesh::copyFrom(SkinnedMesh *source)
{
  Group *skeleton;
  Group *copy = NULL;
  uint8 *entry;
  World *bone;
  int32 i;

  Mesh::copyFrom(source);
  skeleton = static_cast<Group *>(source->firstChild);
  if (skeleton != NULL) {
    /* engine virtual call, slot +0x10: the skeleton's duplicate (GUESS) */
    copy = static_cast<Group *>((skeleton->clone()));
    copy->detach();
  }
  setSkeleton(copy);
  field_c0.setCount(0);
  field_b0.setCount(0);
  field_d0.setCount(0);
  field_e0.setCount(0);
  for (i = 0; i < source->field_c0.count; i++) {
    entry = source->field_c0.items + i * 0xc;
    bone = ((Node *)(*(uint8 **)(source->field_b0.items + *(uint16 *)(entry + 8) * 0x90)))->findCopy(source->firstChild, firstChild);
    entry = source->field_c0.items + i * 0xc;
    addTransform(bone, *(int32 *)entry, *(uint16 *)(entry + 4), *(uint16 *)(entry + 6));
  }
  field_f0 = 0;
  field_f4 = 1;
  field_f8 = 1;
  field_ac = source->field_ac;
  return this;
}

/* ==== 0x01007430  (file offset 0x07430)  swvSkinnedMesh_Clone ======================================== */
/* GUESS: name. The SkinnedMesh's duplicate (JSR-184 1.1, Object3D.duplicate), slot +0x10 of its engine
   vtable 0x0100212C: a new SkinnedMesh (swvSkinnedMesh_New) held on the cleanup stack while
   swvSkinnedMesh_CopyFrom fills it and swvNode_RemapAlignment points the copied subtree's alignment
   references at its own nodes (the mesh is the subtree root on both sides); then taken off
   (swv_CleanupPop) and returned. Ghidra had given it three phantom parameters and the remap a fifth
   argument. Evidence: 0x01007430 - 0x01007488 (`bl 0x0100e810`, `movs r4, r0` / `beq`, `bl 0x0100f8e8` /
   `bl 0x0101807c`, `bl 0x01006810`, `mov r0, r4` / `mov r3, r4` / `mov r2, r5` / `mov r1, r5` / `bl
   0x0100f030`, `bl 0x010171a0`, `mov r0, r4`). Verified against the binary under emulation (unicorn,
   callees stubbed): 3,000 cases, the same. */
Object3D *SkinnedMesh::clone()
{
  SkinnedMesh *copy = SkinnedMesh::create();

  if (copy != NULL)
    swv::cleanupStack()->push(copy);
  copy->copyFrom(this);
  remapAlignment(copy, this, copy);
  if (copy != NULL)
    swv::cleanupPop(copy);
  return copy;
}

/* ==== 0x010080E4  (file offset 0x080E4)  swvSkinnedMesh_InitSingleValue ============================== */
/* GUESS: name. The native side of the one-submesh SkinnedMesh constructor (JSR-184 1.1,
   SkinnedMesh(VertexBuffer, IndexBuffer, Appearance, Group)): the Mesh part by swvMesh_InitSingleValue (r1
   - r3 passed through), then the skeleton (the fifth argument, on the stack) set by
   swvSkinnedMesh_SetSkeleton (a tail jump). Called by swvSkinnedMesh_InitSingle. Evidence: 0x010080e4 -
   0x01008100 (`ldr r5, [sp, #0x10]`, `bl 0x010085e8`, `mov r1, r5` / `mov r0, r4` / `b 0x010231c4`; Ghidra
   had pasted the target's code here). */
void SkinnedMesh::initSingle(VertexBuffer *vertexBuffer, IndexBuffer *indexBuffer, Appearance *appearance, Group *skeleton)
{
  Mesh::initSingle(vertexBuffer, indexBuffer, appearance);
  setSkeleton(skeleton);
}

/* ==== 0x01008104  (file offset 0x08104)  swvSkinnedMesh_InitValue ==================================== */
/* GUESS: name. The native side of the SkinnedMesh constructor (JSR-184 1.1, SkinnedMesh(VertexBuffer,
   IndexBuffer[], Appearance[], Group)): the Mesh part by swvMesh_InitValue (the counts and the item
   arrays), then the skeleton (the seventh argument) set by swvSkinnedMesh_SetSkeleton (a tail jump).
   Called by swvSkinnedMesh_Init. Evidence: 0x01008104 - 0x01008140 (`add r5, sp, #0x18` / `ldm r5, {r2,
   r3, r5}` / `stm sp, {r2, r3}`, `bl 0x01008624` with six arguments: Ghidra had added a seventh, `mov r1,
   r5` / `b 0x010231c4`; Ghidra had pasted the target's code here). */
void SkinnedMesh::init(VertexBuffer *vertexBuffer, int32 submeshCount, uint8 **indexBuffers, int32 appearanceCount, uint8 **appearances, Group *skeleton)
{
  Mesh::init(vertexBuffer, submeshCount, indexBuffers, appearanceCount, appearances);
  setSkeleton(skeleton);
}

/* ==== 0x0100E810  (file offset 0x0E810)  swvSkinnedMesh_New ========================================== */
/* GUESS: name. The type factory's routine for type 16, the SkinnedMesh (swvFactory_New(16) jumps to it):
   swv_New_2(0x114) (r1 set to 0, which swv_New_2 does not read) and, when that gives an object, its
   constructor written inline: the Mesh part (swvMesh_Construct, as swvMesh_New), its two engine vtables
   stored, the second 8 bytes past the first (the object's +4, the interface sub-object's) (0x0100212C,
   0x01002134), +0xac 0 (GUESS: the skeleton), then its engine arrays, each constructed
   (swvArray_Construct) and given its vtable: +0xb0 the bone entries (swvSkinBoneEntryArray, 0x01002614),
   +0xc0 the bones (swvSkinBoneArray, 0x01002600), +0xd0 the bone sets (swvSkinBoneSetArray, 0x0100263C),
   +0xe0 a halfword array (0x01001FC0); +0xf0 0, +0xf4 and +0xf8 1, +0x100 0, and +0x104 a Vec3 array
   (0x010024DC). The three extra parameters Ghidra had given it are not read. The object (NULL too) is
   returned. Ghidra had typed it int *. Evidence: 0x0100e810 - 0x0100e8e4 (`mov r0, #0x114` / `bl
   0x0102cbe0` / `movs r4, r0` / `beq`, `bl 0x01029304`, the two vtable stores, `str r0, [r4, #0xac]`, for
   each array `add r5, r4, #..` / `bl 0x01027cb4` / the vtable `str r0, [r5]`, the stores at +0xf0 ..
   +0x100). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the
   others of its round, the same. */
SkinnedMesh *SkinnedMesh::create()
{
  SkinnedMesh *mesh = new SkinnedMesh;

  return (SkinnedMesh *)mesh;
}

/* ==== 0x0100EDD4  (file offset 0x0EDD4)  swvSkin_VertexBones ========================================= */
/* GUESS: name. The bones of a SkinnedMesh that move vertex vertex: of the bone table's entries (+0xc4,
   count +0xc8, SwvSkinBone) whose range (firstVertex, vertexCount) covers it, at most 2, their table
   indices into bones (an int32[2]); returns how many. An entry whose range is empty or past the vertex
   count (the skin's VertexBuffer, +0x88, its +0x1c) is an error (swv_Throw, -1300, which does not
   return), whether it covers the vertex or not. While fewer than 2 are kept a covering entry is added;
   after that one heavier (weight +0) than the heaviest weight kept so far replaces the lighter of the two
   kept (GUESS, a quirk: compared with the heaviest, not the lighter one, so a bone between the two is
   dropped). Evidence: 0x0100edd4 - 0x0100eee8 (r8 the count, r9 the heaviest, r10 the vertex count; `cmp
   r0, r10` / `blge` and `beq` / `ble` the two errors, `bhi` / `bls` (unsigned) the range, `mvn r1, #0` /
   `cmp r8, #2` / `movlt r1, r8` / `addlt`, `cmp r0, r9` / `ble` skip, the 2-step `bge` loop, `cmn r1, #1`
   / `strne r5` / `cmpne r0, r9` / `movgt r9, r0`). */
int32 SkinnedMesh::vertexBones(uint32 vertex, int32 *bones) const
{
  int32 vertexCount = vertexBuffer->vertexCount;
  int32 count = 0;
  int32 heaviest = 0;
  int32 i;

  for (i = 0; i < field_c0.count; i++) {
    const SwvSkinBone *table = ((const SwvSkinBone *)field_c0.items);
    const SwvSkinBone *bone = &table[i];
    int32 slot = -1;
    int32 j;

    if (bone->firstVertex >= vertexCount)
      swv::throwError(SWVE_ILLEGAL_STATE);
    if (bone->vertexCount == 0 || bone->firstVertex + bone->vertexCount > vertexCount)
      swv::throwError(SWVE_ILLEGAL_STATE);
    if (bone->firstVertex <= vertex && vertex < (uint32)(bone->firstVertex + bone->vertexCount)) {
      if (count < 2)
        slot = count++;
      else if (bone->weight > heaviest) {
        for (j = 0; j < 2; j++)
          if (slot < 0 || table[bones[j]].weight < table[bones[slot]].weight)
            slot = j;
      }
      if (slot != -1) {
        bones[slot] = i;
        if (bone->weight > heaviest)
          heaviest = bone->weight;
      }
    }
  }
  return count;
}

/* ==== 0x0100F4DC  (file offset 0x0F4DC)  swvSkinnedMesh_BoneMatrix =================================== */
/* GUESS: name. The current matrix of a bone of the SkinnedMesh mesh, for the bone record bone (its +8 the
   bone's index in the entries at +0xb4, 0x90 bytes each; swv_types.h, SkinnedMesh): when the entry is out
   of date (+0x8c, swvSkinnedMesh_MarkMovedBones) it is made again, the transform from the bone node (+0)
   to the mesh (swvNode_TransformTo, Node.getTransformTo) into +0x48, times the at-rest matrix +4
   (swv_Matrix4PostMultiply), and the flag cleared; returns entry +0x48 (M B of JSR-184 1.1, SkinnedMesh).
   Two arguments: Ghidra's other two were phantoms. Called by swvSkinnedMesh_BoneSetMatrix. Evidence:
   0x0100f4dc - 0x0100f52c (`ldrh r1, [r1, #8]`, `add r1, r1, r1, lsl #3` / `add r4, r2, r1, lsl #4`, `ldr
   r1, [r4, #0x8c]` / `beq`, `add r2, r4, #0x48` / `mov r1, r0` / `ldr r3, [r4]` / `mov r0, r3` / `bl
   0x010048e4`, `add r1, r4, #4` / `bl 0x010275fc`, `str r0, [r4, #0x8c]` with 0, `add r0, r4, #0x48`).
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of
   its round, the same. */
Matrix4 *SkinnedMesh::boneMatrix(const SwvSkinBone *bone)
{
  uint32 *entry = (uint32 *)(field_b0.items + bone->bone * 0x90);

  if (entry[0x23] != 0) {
    ((Node *)entry[0])->transformTo(this, (Matrix4 *)(entry + 0x12));
    swv::matrix4PostMultiply((Matrix4 *)(entry + 0x12), (const Matrix4 *)(entry + 1));
    entry[0x23] = 0;
  }
  return (Matrix4 *)(entry + 0x12);
}

/* ==== 0x0100FE8C  (file offset 0x0FE8C)  swvSkinnedMesh_BoneSetMatrix ================================ */
/* GUESS: name. The matrix of bone set set of the SkinnedMesh mesh (its +0xd4 list, +0xd8 of them, 0x4c
   bytes a set; swv_types.h, SwvSkinBoneSet): the skinning data built first (swvSkin_BuildBoneSets); when
   the bone sets are out of date (+0xf4, swvSkinnedMesh_MarkMovedBones) and set is above 0 (set 0 is the
   no-bone template), each set from 1 gets the weighted sum of its (at most 2) bones' matrices
   (swvSkinnedMesh_BoneMatrix of its bone records, +0xc4, 0xc bytes each: each times its weight, swv_fflt,
   times the set's weight scale +0x48, swv_Matrix4ScaleUniform; the second added, swv_Matrix4Add), its
   elements 11, 7 and 3 set to 0 and 15 to 1.0 (the projective part) and its flags made again
   (swv_Matrix4Classify); a set whose first bone is 0xffff (its record's matrix still copied) ends the
   walk; then +0xf4 cleared. Returns the set's matrix (+4). Called by swvSkinnedMesh_SkinnedBuffer (the
   skinned positions) and swvVertexStage_BuildMatrices. Evidence: 0x0100fe8c - 0x0100ffe0 (`bl 0x0101790c`,
   `cmp fp, #0` / `ble`, `ldr r0, [r4, #0xf4]` / `beq`, `mov r2, #0x13` / `mul r1, r2, sb`, `ldrh r0, [r6]`
   / `add r0, r0, r0, lsl #1` / `add r7, r1, r0, lsl #2`, `bl 0x0100f4dc` / `bl 0x01027acc`, `subs ip, ip,
   #0xff` / `beq 0x0100ffc4`, `bl 0x0103f500` / `ldr r1, [r6, #0x48]` / `bl 0x0103f604` / `bl 0x0101da48`,
   the inner loop `bl 0x0100f4dc` / `bl 0x010296e8` / `bl 0x0101da48` / `bl 0x01027970` / `cmp r7, #2` /
   `blt`, `str sl, [r5, #0x2c]` / `str sl, [r5, #0x1c]` / `str r1, [r5, #0x3c]` / `str sl, [r5, #0xc]`, `bl
   0x0101d674`, `str sl, [r4, #0xf4]`). Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases with the others of its round, the same. Its 0xffff end-of-set path too: 3,000 more
   cases with swvSkinnedMesh_BoneMatrix stubbed, the same. */
Matrix4 *SkinnedMesh::boneSetMatrix(int32 set)
{
  SkinBoneSet *entry;
  const SwvSkinBone *bone;
  Matrix4 scaled;
  int32 i;
  int32 k;

  buildBoneSets();
  if (set > 0 && field_f4 != 0) {
    for (i = 1; i < field_d0.count; i++) {
      entry = (SkinBoneSet *)((SkinBoneSet *)(field_d0.items + i * 0x4c));
      bone = (const SwvSkinBone *)(field_c0.items + entry->bones[0] * 0xc);
      swv::matrix4Assign(&entry->transform, boneMatrix(bone));
      if (entry->bones[0] == 0xffff)
        break;
      swv::matrix4ScaleUniform(&entry->transform, ((float)bone->weight * entry->weightScale));
      for (k = 1; k < 2 && entry->bones[k] != 0xffff; k++) {
        bone = (const SwvSkinBone *)(field_c0.items + entry->bones[k] * 0xc);
        swv::matrix4Copy(&scaled, boneMatrix(bone));
        swv::matrix4ScaleUniform(&scaled, ((float)bone->weight * entry->weightScale));
        swv::matrix4Add(&entry->transform, &scaled);
      }
      entry->transform.m[11] = 0;
      entry->transform.m[7] = 0;
      entry->transform.m[15] = 1.0f;
      entry->transform.m[3] = 0;
      swv::matrix4Classify(&entry->transform);
    }
    field_f4 = 0;
  }
  return &((SkinBoneSet *)(field_d0.items + set * 0x4c))->transform;
}

/* ==== 0x01010938  (file offset 0x10938)  swvSkinnedMesh_SkinnedBuffer ================================ */
/* GUESS: name. A SkinnedMesh's skinned VertexBuffer (+0x100, returned), its positions made again when
   +0xf8 is set: error -1300 when its own buffer (swvMesh_VertexBuffer) has no positions (+0x24); the first
   time a new VertexBuffer (0x78 bytes, swvVertexBuffer_Construct; its +8 counted up, not checked for NULL)
   with a new 16-bit positions array (0x58 bytes, swvVertexArray_Construct, pushed on the cleanup stack;
   swvVertexArray_InitValue with component size 2; popped, swv_CleanupPop, and handed over to
   swvVertexBuffer_SetPositionsValue with the source's scale and bias); the test after it, an inlined
   reference holder's release, is dead code (the array was moved out of it just before): kept. Then the
   default colour (+0x20) copied from the mesh's buffer (+0x88); the bone sets (swvSkin_BuildBoneSets); the
   matrix placing the source positions (a matrix of flags 0x20, scaled by the positions' scale +0x44 and
   moved by their bias +0x38) after each vertex's bone set matrix (swvSkinnedMesh_BoneSetMatrix by the
   vertex's set, +0xe4, made again when it changes); each vertex's position read as floats
   (swvVertexArray_GetComponent, swv_fflt), transformed (swv_Matrix4TransformPoint) into the work buffer
   (+0x104, its items +0x108: x, y, z floats a vertex; JSR-184 1.1, SkinnedMesh: v' = sum w M B v). Then
   made 16-bit again: the scale the largest magnitude over 32767.0 (0x46FFFE00, swv_fdiv), each value times
   its inverse (swv_frdiv) made an integer (swv_ffix) and stored (swvVertexArray_SetComponent), the
   buffer's position scale (+0x44) set to it and its bias (+0x38) to 0, 0, 0 (the engine's choice: the spec
   leaves the result's form open); +0xf8 cleared. Ghidra had dropped the dead code. Evidence: 0x01010938 -
   0x01010cbc (`ldr r0, [r0, #0xf8]` / `beq`, `bl 0x01010f90` / `ldr r7, [r0, #0x24]` / `bleq 0x0102f7e0`,
   `mov r0, #0x78` / `bl 0x0102cbe0` / `blne 0x01028898` / `str r6, [r4, #0x100]` / `add r1, r1, #1`, `mov
   r0, #0x58` / `bl 0x0102cbe0` / `blne 0x010286dc` / `bl 0x0101807c`, `mov r3, #2` / `bl 0x01008144`, `bl
   0x010171a0` / `mov r6, r8`, `bl 0x0102234c`, the dead `bl 0x010171a0` / `blxne r2` at 0x01010a1c -
   0x01010a40, `bl 0x0101790c`, `mvn sb, #0`, `bl 0x0100fe8c` / `bl 0x010296e8`, `mov r0, #0x20` / `str r0,
   [sp, #0x60]` / `bl 0x0101da48` / `bl 0x01025d30`, `bl 0x01023184`, the vertex loop (`ldrh` / `cmp r0,
   sb` / `bl 0x0100fe8c` / `bl 0x01027acc` / `bl 0x010275fc`, three `bl 0x0100e490` / `bl 0x0103f500`, `bl
   0x0102c8bc` / `bl 0x010279d0`, `bic r1, r1, #0x80000000` / `cmp r6, r1` / `movge r1, r6`), `bl
   0x0103f250` / `bl 0x0103f240`, the store loop (three `bl 0x0103f604`, three `bl 0x0103f490` / `bl
   0x01020c60`), `str sb, [r0, #0x44]`, `bl 0x010279d0`, `str r0, [r4, #0xf8]`). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same.
   */
uint8 *SkinnedMesh::skinnedBuffer()
{
  VertexBuffer *source;
  VertexArray *positions;
  VertexBuffer *buffer;
  VertexArray *array;
  VertexArray *held;
  VertexArray *skinned;
  Vec3 *point;
  int32 count;
  int32 largest;
  uint32 last;
  uint32 set;
  float scale;
  float inverse;
  int32 i;
  int32 k;
  float transformed[3];
  float vertex[3];
  Matrix4 place;
  Matrix4 current;

  if (field_f8 != 0) {
    source = Mesh::getVertexBuffer();
    positions = source->positions;
    if (positions == NULL)
      swv::throwError(SWVE_ILLEGAL_STATE);
    if (field_100 == NULL) {
      buffer = (VertexBuffer *)(operator new(0x78));
      if (buffer != NULL)
        new (buffer) VertexBuffer();
      field_100 = buffer;
      buffer->refCount += 1;
      array = new VertexArray;
      swv::cleanupStack()->push(array);
      array->init(positions->vertexCount, positions->componentsPerVertex, 2);
      held = NULL;
      if (array != NULL) {
        swv::cleanupPop(array);
        held = array;
        array = NULL;
      }
      field_100->setPositions(held, source->field_44, 3, &source->positionsBias);
      if (array != NULL) {
        /* dead code: array is NULL here */
        swv::cleanupPop(array);
        /* engine virtual call, slot +0x0: the array's destructor, deleting (1) */
        delete array;
      }
    }
    field_100->defaultColor = vertexBuffer->defaultColor;
    skinned = field_100->positions;
    count = vertexBuffer->vertexCount;
    buildBoneSets();
    last = 0xffffffff;
    swv::matrix4Copy(&current, boneSetMatrix(0));
    place.flags = 0x20;
    swv::matrix4ScaleUniform(&place, source->field_44);
    swv::matrix4TranslateVector(&place, (const Vec3 *)(&source->positionsBias));
    field_104.setCount(count);
    largest = 0;
    for (i = 0; i < count; i++) {
      set = ((const uint16 *)field_e0.items)[i];
      if (set != last) {
        last = set;
        swv::matrix4Assign(&current, boneSetMatrix((int32)set));
        swv::matrix4PostMultiply(&current, &place);
      }
      point = (Vec3 *)(field_104.items + i * 12);
      vertex[0] = (float)(positions->getComponent(i, 0));
      vertex[1] = (float)(positions->getComponent(i, 1));
      vertex[2] = (float)(positions->getComponent(i, 2));
      swv::matrix4TransformPoint((Vec3 *)transformed, &current, (const Vec3 *)vertex);
      swv::vec3Copy(point, (const Vec3 *)transformed);
      for (k = 0; k < 3; k++)
        if ((int32)Math::floatBits((Math::fabsf((&point->x)[k]))) > largest)
          largest = (int32)Math::floatBits((Math::fabsf((&point->x)[k])));
    }
    scale = (Math::floatFromBits((uint32)largest) / 32767.0f);
    inverse = (1.0f / scale);
    for (i = 0; i < count; i++) {
      point = (Vec3 *)(field_104.items + i * 12);
      point->x = (point->x * inverse);
      point->y = (point->y * inverse);
      point->z = (point->z * inverse);
      skinned->setComponent(i, 0, static_cast<int32>(point->x));
      skinned->setComponent(i, 1, static_cast<int32>(point->y));
      skinned->setComponent(i, 2, static_cast<int32>(point->z));
    }
    field_100->field_44 = scale;
    vertex[0] = 0;
    vertex[1] = 0;
    vertex[2] = 0;
    swv::vec3Copy((Vec3 *)(&field_100->positionsBias), (const Vec3 *)vertex);
    field_f8 = 0;
  }
  return (uint8 *)field_100;
}

/* ==== 0x01011CE8  (file offset 0x11CE8)  swvSkinnedMesh_Reference ==================================== */
/* GUESS: name. A SkinnedMesh's reference(index) (engine vtable +0x18, walked by swvObject3D_References /
   swvObject3D_AnimateReferences: -1 past the last, -2 meaning the next index gives an engine dynamic array
   of objects (+4 items, +8 count)): its skeleton Group (+0x38; JSR-184 1.1, SkinnedMesh.getSkeleton) for
   index 0; then the Mesh part, written inline as swvMesh_Reference has it (from the word template at
   0x01042b10 ({0, -2, 0, -2, 0}, copied by swv_memcpy_word_aligned): its VertexBuffer (+0x88), -2 and the
   list at +0x8c (GUESS: its IndexBuffers), -2 and the list at +0x9c (GUESS: its Appearances)), for indices
   1 - 5; then swvObject3D_Reference(index - 6). Evidence: 0x01011ce8 - 0x01011d4c (`cmp r1, #0` / `ldreq
   r0, [r4, #0x38]`, `sub r5, r1, #1`, `add r1, pc, r1` = 0x01042b10 / `mov r2, #0x14` / `bl 0x01000188`,
   the three stores at sp, sp + 8, sp + 0x10, `cmp r5, #5` / `ldrlt`, `sub r1, r5, #5` / `bl 0x01011bfc`).
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
int32 SkinnedMesh::reference(int32 index) const
{
  int32 own[5];
  int32 reference;

  if (index == 0)
    reference = (int32)firstChild;
  else {
    index -= 1;
    memcpy(own, (void *)(MESH_REFERENCE_TEMPLATE + 2), 0x14);
    own[0] = (int32)vertexBuffer;
    own[2] = (int32)(&indexBuffers);
    own[4] = (int32)(&appearances);
    if (index < 5)
      reference = own[index];
    else
      reference = Object3D::reference(index - 5);
  }
  return reference;
}

/* ==== 0x0101790C  (file offset 0x1790C)  swvSkin_BuildBoneSets ======================================= */
/* GUESS: name. Builds a SkinnedMesh's skinning data once (+0xf0 still 0), when it has a vertex buffer
   (+0x88; its +0x1c the vertex count, its +0x24 GUESS: the positions, which must be set) and +0x38 is set
   (GUESS: its bones): empties the bone-set list (+0xd0, swvArray_SetCount with 0) and adds the template
   (index 0: no bones, 0xffff, 0xffff; an identity transform, swv_Matrix4SetIdentity, its flags word first
   set to 0x20 and then overwritten; weight scale 1.0); sizes the per-vertex list (+0xe0) to the vertex
   count and zeroes it; then for each vertex starts from a copy of the template, takes its bones
   (swvSkin_VertexBones; each one's range checked again, error -1300 through swv_Throw, which does not
   return), their indices and a weight scale of 1 / the sum of their weights (swv_fflt, swv_frdiv) when the
   sum is positive, and stores the index of the matching set (swvSkin_FindOrAddBoneSet; 0 with no bones)
   into the uint16 array at +0xe4. Sets +0xf0, +0xf4 and +0xf8 to 1. Only the mesh is passed (r0; Ghidra's
   second and third parameters were register leftovers). Evidence: 0x0101790c - 0x01017af4 (the 0xac-byte
   frame: the template at sp+0x58, the vertex's set at sp+4, the bones at sp+0x50; `ldrne r2, [r0, #0x24]`
   / `cmpne r2, #0` / `movne r1, r2`, `ldr r2, [r5, #0xf0]`, `ldrne r1, [r5, #0x38]`, `str r0, [sp, #0x9c]`
   0x20, the `strh` loop of INTEGER_65535, `str r4, [sp, #0xa0]` 1.0, `mov r1, r10, lsl #16` / `lsr #16`,
   `ldr r0, [sp, #0x58]` / `str r0, [sp, #4]`, `bl 0x010296e8`, `blge` / `bl 0x0102f7e0`, `strh r9`, `bl
   0x0103f500` / `bl 0x0103f240` with 0x3f800000, `moveq r0, #0` / `bl 0x010033a4`, `strh r0, [r1]`). */
void SkinnedMesh::buildBoneSets()
{
  const VertexBuffer *theVertexBuffer = vertexBuffer;
  int32 positions = 0;
  SkinBoneSet set;
  int32 bones[2];
  SkinBoneSet template_;
  int32 vertexCount;
  int32 vertex;
  int32 count;
  int32 weights;
  int32 i;
  uint16 index;

  if (theVertexBuffer != NULL && theVertexBuffer->positions != 0)
    positions = (int32)theVertexBuffer->positions;
  if (field_f0 == 0 && positions != 0 && firstChild != 0) {
    vertexCount = theVertexBuffer->vertexCount;
    field_d0.setCount(0);
    template_.transform.flags = 0x20;
    for (i = 0; i < 2; i++)
      template_.bones[i] = (uint16)65535;
    template_.weightScale = 1.0f;
    swv::matrix4SetIdentity(&template_.transform);
    field_d0.appendBoneSet(&template_);
    field_e0.setCount(vertexCount);
    memset(field_e0.items, 0, field_e0.count << 1);
    for (vertex = 0; vertex < vertexCount; vertex++) {
      bones[0] = 0;
      bones[1] = 0;
      count = vertexBones((uint32)vertex & 0xffff, bones);
      weights = 0;
      set.bones[0] = template_.bones[0];
      set.bones[1] = template_.bones[1];
      swv::matrix4Copy(&set.transform, &template_.transform);
      set.weightScale = template_.weightScale;
      for (i = 0; i < count; i++) {
        const SwvSkinBone *bone = (const SwvSkinBone *)(((const SwvSkinBone *)field_c0.items) + bones[i]);

        if (bone->firstVertex >= vertexCount)
          swv::throwError(SWVE_ILLEGAL_STATE);
        if (bone->vertexCount == 0 || bone->firstVertex + bone->vertexCount > vertexCount)
          swv::throwError(SWVE_ILLEGAL_STATE);
        set.bones[i] = (uint16)bones[i];
        weights += bone->weight;
      }
      if (weights > 0)
        set.weightScale = (1.0f / (float)((uint32)weights));
      if (count == 0)
        index = 0;
      else
        index = (uint16)findOrAddBoneSet(&set);
      ((uint16 *)field_e0.items)[vertex] = index;
    }
    field_f0 = 1;
    field_f4 = 1;
    field_f8 = 1;
  }
}

/* ==== 0x0101D598  (file offset 0x1D598)  swvSkinnedMesh_MarkMovedBones =============================== */
/* GUESS: name. Marks what of the SkinnedMesh mesh its moved bones make out of date, before the draw
   (swvRenderer_CollectNode, for a SkinnedMesh, then the skeleton): for each bone entry (+0xb4, 0x90 bytes
   each, +0xb8 their count; swv_types.h, SkinnedMesh) its out-of-date flag (+0x8c) is set when its bone
   node (+0) has its transform-changed bit (node +0x3d bit 3, which swvNode_MarkTransformChanged sets on a
   node and its descendants) and stays set until swvSkinnedMesh_BoneMatrix makes the bone's matrix again;
   then the bone sets' flag (mesh +0xf4, swvSkinnedMesh_BoneSetMatrix) and the skinned buffer's (+0xf8,
   swvSkinnedMesh_SkinnedBuffer) are set with it. The matrix it keeps current is M B of JSR-184 1.1,
   SkinnedMesh (v' = sum w M B v: B the at-rest transformation from the mesh to the bone, M the bone's to a
   reference system, here the mesh's own); the out-of-date flags are engine behaviour. Evidence: 0x0101d598
   - 0x0101d61c (`ldr r1, [r0, #0xb4]`, `add r3, r2, r2, lsl #3` / `add r3, r1, r3, lsl #4`, `ldr lr, [r3,
   #0x8c]`, `ldrb r1, [r1, #0x3d]` / `tst ip, r1, lsr #3`, `str r1, [r3, #0x8c]`, `str r1, [r0, #0xf4]`,
   `str r1, [r0, #0xf8]`, `ldr r1, [r0, #0xb8]` / `cmp r1, r2` / `bgt`). */
void SkinnedMesh::markMovedBones()
{
  int32 i;

  for (i = 0; i < field_b0.count; i++) {
    uint8 *entry = field_b0.items + i * 0x90;
    int32 moved = *(int32 *)(entry + 0x8c) != 0 || (*(*(uint8 **)entry + 0x3d) >> 3 & 1) != 0;
    int32 setsDue;

    *(int32 *)(entry + 0x8c) = moved;
    setsDue = field_f4 != 0 || moved != 0;
    field_f4 = setsDue;
    field_f8 = field_f8 != 0 || setsDue != 0;
  }
}

/* ==== 0x0101E824  (file offset 0x1E824)  swvM3G_ReadSkinnedMesh ====================================== */
/* M3G file format section 11.22, SkinnedMesh (ObjectType 16): reads the record into the native SkinnedMesh
   mesh: the Mesh part (swvM3G_ReadMesh), the skeleton (a Group, swvM3G_ReadObjectReference with 9; set by
   swvSkinnedMesh_SetSkeleton), then transformReferenceCount bone references (swvM3G_ReadCount with 16
   bytes an element; swvArray_SetCapacity makes room in the bone array +0xc0), each a transformNode (a
   Node, swvM3G_ReadNodeReference with 0), firstVertex and vertexCount (UInt32s, swvM3G_ReadUInt32; each at
   most 0x80000000) and the weight (Int32, swvM3G_ReadInt32), added by swvSkinnedMesh_AddTransformValue
   (SkinnedMesh.addTransform(node, weight, firstVertex, numVertices)); +0xac keeps the highest firstVertex
   + vertexCount - 1 (unsigned). Evidence: 0x0101e824 - 0x0101e8e8 (r0 and r1 kept for swvM3G_ReadMesh:
   Ghidra had dropped them; `cmp r6, #0x80000000` / `movhi`, `cmp r1, r0` / `strcc r0, [r7, #0xac]`, `str
   r5, [sp]` the fifth argument). */
void SkinnedMesh::read(M3GRecord *stream)
{
  int32 count;
  int32 i;
  Node *bone;
  uint32 firstVertex;
  uint32 vertexCount;

  Mesh::read(stream);
  setSkeleton(static_cast<Group *>((stream->readObjectReference(9))));
  count = stream->readCount(0x10);
  field_c0.setCapacity(count);
  for (i = 0; i < count; i++) {
    bone = stream->readNodeReference(0);
    firstVertex = stream->readUInt32();
    vertexCount = stream->readUInt32();
    if (firstVertex > 0x80000000)
      firstVertex = 0x80000000;
    if (vertexCount > 0x80000000)
      vertexCount = 0x80000000;
    if (field_ac < firstVertex + vertexCount - 1)
      field_ac = firstVertex + vertexCount - 1;
    addTransform(bone, stream->readInt32(), firstVertex, vertexCount);
  }
}

/* ==== 0x010231C4  (file offset 0x231C4)  swvSkinnedMesh_SetSkeleton ================================== */
/* GUESS: name. Sets the skeleton of a SkinnedMesh (JSR-184 1.1, the SkinnedMesh constructors): error -1302
   (NullPointerException) for a NULL skeleton; error -1301 (IllegalArgumentException) unless it is a Group
   (its engine vtable +0x2c gives 9, so not a World) without a parent (+0x30), and when it is an ancestor
   of the mesh (swvNode_IsAncestorOf); then swvNode_InsertFirstChild (GUESS: attached as the mesh's child,
   the spec's getSkeleton().getParent() == this) and +0xf0 cleared. Reached by tail jumps from
   swvSkinnedMesh_InitSingleValue and swvSkinnedMesh_InitValue, called by swvM3G_ReadSkinnedMesh and
   swvSkinnedMesh_CopyFrom. Evidence: 0x010231c4 - 0x01023238 (`movs r4, r1` / `bleq swv_Throw`, `ldr r2,
   [r1, #0x2c]` / `blx r1`, `cmp r0, #9` / `blne`, `ldr r0, [r4, #0x30]` / `blne`, `bl 0x01013ab0` /
   `blne`, `bl 0x0101456c`, `str r0, [r5, #0xf0]` with 0). */
void SkinnedMesh::setSkeleton(Group *skeleton)
{
  int32 type;

  if (skeleton == NULL)
    swv::throwError(SWVE_NULL_POINTER);
  /* engine virtual call, slot +0x2c: the object's type (9 for a Group) */
  type = (int32)skeleton->getType();
  if (type != SWVT_GROUP)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  if (skeleton->parent != 0)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  if (isAncestorOf(skeleton) != 0)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  skeleton->insertFirstChild(this);
  field_f0 = 0;
}

/* ==== 0x01026158  (file offset 0x26158)  swvSkinnedMesh_GetType ====================================== */
/* A routine Ghidra has no function for, reached only through the this-adjusting thunk at 0x0100216C (`sub
   r0, r0, #4` / `b`), slot +0x4 of the SkinnedMesh's second engine vtable 0x01002134 (the object's +4; its
   first, 0x0100212C: the destructor swvSkinnedMesh_Destroy, slot +0x4 swvM3G_ReadSkinnedMesh; the tables
   stored by swvSkinnedMesh_New); written from its disassembly (0x01026158 - 0x0102615c). GUESS: name. The
   SkinnedMesh's getType: returns 16 (SWVT_SKINNEDMESH, SwerveObjectType; the M3G ObjectType of the class,
   M3G file format section 12). object is not read. Evidence: `mov r0, #0x10` / `bx lr`. */
int32 SkinnedMesh::getType() const
{
  return SWVT_SKINNEDMESH;
}

/* ==== 0x0102A2F4  (file offset 0x2A2F4)  swvSkinnedMesh_Destroy ====================================== */
/* GUESS: name. A routine Ghidra has no function for, and which swv21brew.c lacked until now
   (CreateHandWrittenFunctions.java makes it), slot +0x0 of the engine vtable 0x0100212C: the SkinnedMesh's
   destructor (swv_types.h, Mesh and the SkinnedMesh skinning data; its tables stored by
   swvSkinnedMesh_New). Its two tables stored again; the skinned VertexBuffer (+0x100) released
   (swv_NativeRelease on its +4) when set; then its five engine arrays torn down inline, each with its
   vtable stored, its items destroyed (swv_vec_delete with the element size and destructor, deleting 0) or
   freed, the new buffer too when the count is -1 (swvArray_Reserve's move under way), and the base array
   destructor (swvArray_Destroy, 0): the work buffer (+0x104, vtable 0x010024DC, 12-byte x, y, z entries,
   swvVec3_Destroy), the vertices' bone-set indices (+0xe0, vtable 0x01001FC0, halfwords, freed), the bone
   sets (+0xd0, vtable 0x0100263C, 0x4c bytes, swvSkinBoneSet_Destroy), the bone table (+0xc0, vtable
   0x01002600, SwvSkinBone, freed) and the bone entries (+0xb0, vtable 0x01002614, 0x90 bytes,
   swvSkinBoneEntry_Destroy); then the Mesh part (swvMesh_Destroy, 0) and, when deleting is set, the mesh
   freed (helper_free's second entry, 0x0102990c; a tail jump at 0x0102a4a0). Evidence: 0x0102a2f4 -
   0x0102a4a4 (`str r0, [r4]` / `add r0, r0, #8` / `str r0, [r4, #4]`, `ldr r0, [r4, #0x100]` / `addne r0,
   r0, #4` / `blne 0x01019f28`, `str r0, [r4, #0x104]` / `mov r1, #0xc` / `bl 0x01000474`, `str r0, [r4,
   #0xe0]` / `bl 0x01029908`, `str r0, [r4, #0xd0]` / `mov r1, #0x4c`, `str r0, [r4, #0xc0]`, `str r0, [r4,
   #0xb0]` / `mov r1, #0x90`, each with its eq pair on +0xc and `bl 0x01029c00`, `bl 0x0102c0bc`, `cmp r7,
   #0` / `bne 0x0102990c`; the literals 0x0102a4a8 - 0x0102a4c8). Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases with the other nine, the same. */
SkinnedMesh::~SkinnedMesh()
{
  VertexBuffer *skinned;

  skinned = field_100;
  if (skinned != NULL)
    swv_NativeRelease(static_cast<RootInterface *>(skinned));
  delete[] ((Vec3 *)field_104.items);
  if (field_104.count == -1)
    delete[] ((Vec3 *)field_104.capacity);
  operator delete(field_e0.items);
  if (field_e0.count == -1)
    operator delete((void *)field_e0.capacity);
  delete[] ((Vec3 *)field_d0.items);
  if (field_d0.count == -1)
    delete[] ((Vec3 *)field_d0.capacity);
  operator delete(field_c0.items);
  if (field_c0.count == -1)
    operator delete((void *)field_c0.capacity);
  delete[] ((Vec3 *)field_b0.items);
  if (field_b0.count == -1)
    delete[] ((Vec3 *)field_b0.capacity);
}

/* ==== 0x01038794  (file offset 0x38794)  swvSkinnedMesh_AddTransform ================================= */
/* GUESS: name. ISwerveObject slot 53 (+0xd4) of SkinnedMesh (JSR-184 1.1,
   SkinnedMesh.addTransform(Node, int, int, int); kh_types.h SwerveSkinnedMeshVtbl.AddTransform): in an
   error frame, the native mesh (pNative less 4) and the bone's native object (NULL kept) handed with
   weight, firstVertex and numVertices to swvSkinnedMesh_AddTransformValue, which does the spec's
   checks. Returns 0, or on an error its result code (swv_ErrorToResult). Evidence: 0x01038794 -
   0x01038814 (`ldr r0, [sb, #4]` / `subne r0, r0, #4`, `movs r1, r5` / `ldrne r1, [r5, #4]` / `subne
   r1, r1, #4`, `str r6, [sp]` / `bl 0x01003234`). */
int32 api::SkinnedMesh_AddTransform(ISwerveObject *po, ISwerveObject *bone, int32 weight, int32 firstVertex, int32 numVertices)
{
  int32 result = 0;
  int32 error;
  SkinnedMesh *mesh;
  Node *node;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    mesh = static_cast<SkinnedMesh *>((RootInterface *)po->pNative);
    node = NULL;
    if (bone != NULL)
      node = static_cast<Node *>((RootInterface *)bone->pNative);
    mesh->addTransform(node, weight, firstVertex, numVertices);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01038878  (file offset 0x38878)  swvSkinnedMesh_GetSkeleton ================================== */
/* JSR-184 1.1, SkinnedMesh.getSkeleton: ISwerveObject slot 52 (+0xd0) of SkinnedMesh (kh_types.h
   SwerveSkinnedMeshVtbl.GetSkeleton): in an error frame, the native mesh's skeleton Group (+0x38, set by
   swvSkinnedMesh_SetSkeleton) wrapped (swv_WrapObject, the group's +4 part; NULL kept) into *ppo. Returns
   swv_WrapObject's result, or on an error its result code (swv_ErrorToResult). Evidence: 0x01038878 -
   0x010388e0 (`ldr r0, [r4, #4]` / `subne r0, r0, #4`, `ldr r0, [r0, #0x38]` / `addne r0, r0, #4`, `bl
   0x01039fb4`, `bl 0x0103976c`). Verified against the binary under emulation (see
   swvTriangleStripArray_InitImplicitValue). */
int32 api::SkinnedMesh_GetSkeleton(ISwerveObject *po, ISwerveObject **ppo)
{
  int32 result;
  int32 error;
  SkinnedMesh *mesh;
  Group *skeleton;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    mesh = static_cast<SkinnedMesh *>((RootInterface *)po->pNative);
    skeleton = static_cast<Group *>(mesh->firstChild);
    result = swv_WrapObject(skeleton, ppo);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01038934  (file offset 0x38934)  swvSkinnedMesh_Init ========================================= */
/* GUESS: name. ISwerveObject slot 50 (+0xc8) of SkinnedMesh (JSR-184 1.1, SkinnedMesh(VertexBuffer,
   IndexBuffer[], Appearance[], Group): the constructor's arguments; kh_types.h
   SwerveSkinnedMeshVtbl.Init), swvMesh_Init's code with a skeleton: in an error frame, the vertex buffer's
   native object (pNative less 4; error -1302 for NULL, as the spec's NullPointerException); two engine
   arrays (swv_New_2(0x10) / swvArray_Construct, their vtables set; each pushed on the cleanup stack,
   swvArray_SetCount to the count) filled with the native objects of the index buffers and of the
   appearances (NULL kept; error -1302 when the index array has no items, i.e. no submesh); the skeleton's
   native object (NULL kept); all handed with the counts to swvSkinnedMesh_InitValue on the native mesh,
   then both arrays popped off the cleanup stack and destroyed (engine slot 0 with 1), appearances first.
   Returns 0, or on an error its result code (swv_ErrorToResult). Evidence: 0x01038934 - 0x01038b44 (`ldrne
   r0, [r4, #4]` / `subne sl, r0, #4`, `bleq swv_Throw`, the two `bl swv_New_2` / `bl swvArray_Construct` /
   `str r0, [r4]` / `bl swvCleanupStack_Push` / `bl swvArray_SetCount` and `blo` loops, `ldrne r0, [r8,
   #4]` / `subne r3, r0, #4`, `bl 0x01008104` with seven arguments, the two `bl swvCleanupStack_Pop` /
   `blxne r2`). */
int32 api::SkinnedMesh_Init(ISwerveObject *po, ISwerveObject *vertexBuffer, uint32 submeshCount, ISwerveObject *const *indexBuffers, uint32 appearanceCount, ISwerveObject *const *appearances, ISwerveObject *skeleton)
{
  int32 result = 0;
  int32 error;
  uint32 i;
  VertexBuffer *buffer;
  uint8 *native;
  Group *bones;
  SkinnedMesh *mesh;
  IndexBufferArray *indexArray;
  AppearanceArray *appearanceArray;
  IndexBuffer**indexItems;
  Appearance**appearanceItems;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    buffer = NULL;
    if (vertexBuffer != NULL)
      buffer = static_cast<VertexBuffer *>((RootInterface *)vertexBuffer->pNative);
    if (buffer == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    indexArray = new IndexBufferArray;
    if (indexArray != NULL)
      swv::cleanupStack()->push(indexArray);
    indexArray->setCount((int)submeshCount);
    indexItems = ((IndexBuffer * *)indexArray->items);
    for (i = 0; i < submeshCount; i++) {
      native = NULL;
      if (indexBuffers[i] != NULL)
        native = (uint8 *)indexBuffers[i]->pNative;
      if (native != NULL)
        native -= 4;
      (((IndexBuffer * *)indexArray->items))[i] = (IndexBuffer *)native;
    }
    if (indexItems == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    appearanceArray = new AppearanceArray;
    if (appearanceArray != NULL)
      swv::cleanupStack()->push(appearanceArray);
    appearanceArray->setCount((int)appearanceCount);
    appearanceItems = ((Appearance * *)appearanceArray->items);
    for (i = 0; i < appearanceCount; i++) {
      native = NULL;
      if (appearances[i] != NULL)
        native = (uint8 *)appearances[i]->pNative;
      if (native != NULL)
        native -= 4;
      (((Appearance * *)appearanceArray->items))[i] = (Appearance *)native;
    }
    bones = NULL;
    if (skeleton != NULL)
      bones = static_cast<Group *>((RootInterface *)skeleton->pNative);
    mesh = static_cast<SkinnedMesh *>((RootInterface *)po->pNative);
    mesh->init(buffer, (int32)submeshCount, (uint8 **)indexItems, (int32)appearanceCount, (uint8 **)appearanceItems, bones);
    if (appearanceArray != NULL) {
      swv::cleanupStack()->pop(appearanceArray);
      /* delete: its own NULL check; engine virtual call, slot +0x0: the destructor */
      if (appearanceArray != NULL) {
        delete appearanceArray;
      }
    }
    if (indexArray != NULL) {
      swv::cleanupStack()->pop(indexArray);
      /* delete: its own NULL check; engine virtual call, slot +0x0: the destructor */
      if (indexArray != NULL) {
        delete indexArray;
      }
    }
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01038B54  (file offset 0x38B54)  swvSkinnedMesh_InitSingle =================================== */
/* GUESS: name. ISwerveObject slot 51 (+0xcc) of SkinnedMesh (JSR-184 1.1, SkinnedMesh(VertexBuffer,
   IndexBuffer, Appearance, Group): the one-submesh constructor's arguments; kh_types.h
   SwerveSkinnedMeshVtbl.InitSingle): in an error frame, the native objects (pNative less 4, NULL kept)
   of the vertex buffer and the index buffer (error -1302 for either NULL, as the spec's
   NullPointerException), of the appearance and of the skeleton (either may be NULL here: the skeleton's
   checks are swvSkinnedMesh_SetSkeleton's) handed to swvSkinnedMesh_InitSingleValue on the native mesh.
   Returns 0, or on an error its result code (swv_ErrorToResult). Evidence: 0x01038b54 - 0x01038c24 (the
   four `ldrne r0, [rN, #4]` / `subne`, `moveq r0, sb` / `bleq swv_Throw` twice, `str r3, [sp]` / `bl
   0x010080e4`). */
int32 api::SkinnedMesh_InitSingle(ISwerveObject *po, ISwerveObject *vertexBuffer, ISwerveObject *indexBuffer, ISwerveObject *appearance, ISwerveObject *skeleton)
{
  int32 result = 0;
  int32 error;
  VertexBuffer *buffer;
  IndexBuffer *indices;
  Appearance *look;
  Group *bones;
  SkinnedMesh *mesh;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    buffer = NULL;
    if (vertexBuffer != NULL)
      buffer = static_cast<VertexBuffer *>((RootInterface *)vertexBuffer->pNative);
    if (buffer == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    indices = NULL;
    if (indexBuffer != NULL)
      indices = static_cast<IndexBuffer *>((RootInterface *)indexBuffer->pNative);
    if (indices == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    look = NULL;
    if (appearance != NULL)
      look = static_cast<Appearance *>((RootInterface *)appearance->pNative);
    bones = NULL;
    if (skeleton != NULL)
      bones = static_cast<Group *>((RootInterface *)skeleton->pNative);
    mesh = static_cast<SkinnedMesh *>((RootInterface *)po->pNative);
    mesh->initSingle(buffer, indices, look, bones);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0100E810  (file offset 0x0E810)  swvSkinnedMesh_Construct ========================================== */
/* The constructor of SkinnedMesh: inlined by the compiler into swvSkinnedMesh_New (0x0100E810), the 0x114 bytes it allocates;
   written out here as the class constructor the C++ needs (the factory calls it). */
SkinnedMesh::SkinnedMesh()
{
  field_ac = 0;
  field_f0 = 0;
  field_f4 = 1;
  field_f8 = 1;
  field_100 = 0;
}


}   /* namespace swv */
