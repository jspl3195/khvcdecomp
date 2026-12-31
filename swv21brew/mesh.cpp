/* mesh.cpp - Mesh */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01006C1C  (file offset 0x06C1C)  swvMesh_CopyFrom ============================================ */
/* GUESS: name. Makes a Mesh a copy of source (JSR-184 1.1, Object3D.duplicate, the Mesh part): the Node
   part by swvNode_CopyFrom, then the VertexBuffer reference (+0x88, the object's +4 part handed to
   swv_AssignReference, which releases the old one and takes the new), and the two reference arrays (+0x8c
   the IndexBuffers, swvIndexBufferArray; +0x9c the Appearances, swvAppearanceArray; items +4, count +8):
   each old item released (swv_NativeRelease on its +4 part), the array resized to source's count
   (swvArray_SetCount), source's items copied in by the array's Move (engine vtable slot +8), and each new
   item's count of references (+8) up. The arrays are written out one after the other, as the binary has
   them. Returns mesh. Called by swvSkinnedMesh_CopyFrom, swvMorphingMesh_CopyFrom and swvMesh_Clone.
   Evidence: 0x01006c1c - 0x01006da0 (`bl 0x01006da4`, `ldr r0, [r4, #0x88]` / `ldr r1, [r5, #0x88]` /
   `addne #4` / `bl 0x01004848` / `subne r0, r0, #4` / `str r0, [r4, #0x88]`, `ldr r7, [r4, #0x94]` / `blne
   0x01019f28`, `add r6, r4, #0x8c` / `bl 0x01023184`, `ldr r2, [r1, #8]` / `blx ip`, `ldrne r2, [r1, #4]`
   / `addne` / `strne` the counts, the same for +0x9c, `mov r0, r4`). Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases, the same. */
Mesh *Mesh::copyFrom(Mesh *source)
{
  RootInterface *buffer;
  Appearance *object;
  AppearanceArray *array;
  int32 count;
  int32 i;

  Node::copyFrom(source);
  buffer = swv::assignReference((RootInterface *)(vertexBuffer != NULL ? (uint8 *)vertexBuffer + 4 : NULL), (RootInterface *)(source->vertexBuffer != NULL ? (uint8 *)source->vertexBuffer + 4 : NULL));
  vertexBuffer = static_cast<VertexBuffer *>(buffer);
  count = indexBuffers.count;
  for (i = 0; i < count; i++) {
    object = (Appearance *)((((IndexBuffer * *)indexBuffers.items))[i]);
    if (object != NULL)
      swv_NativeRelease(static_cast<RootInterface *>(object));
  }
  array = (AppearanceArray *)(&indexBuffers);
  array->setCount(source->indexBuffers.count);
  if (source->indexBuffers.count > 0) {
    /* engine virtual call, slot +0x8: the array's Move (source items, destination items, count) */
    array->move(source->indexBuffers.items, indexBuffers.items, source->indexBuffers.count);
  }
  count = indexBuffers.count;
  for (i = 0; i < count; i++) {
    object = (Appearance *)((((IndexBuffer * *)indexBuffers.items))[i]);
    if (object != NULL)
      object->refCount = object->refCount + 1;
  }
  count = appearances.count;
  for (i = 0; i < count; i++) {
    object = (((Appearance * *)appearances.items))[i];
    if (object != NULL)
      swv_NativeRelease(static_cast<RootInterface *>(object));
  }
  array = &appearances;
  array->setCount(source->appearances.count);
  if (source->appearances.count > 0) {
    /* engine virtual call, slot +0x8: the array's Move (source items, destination items, count) */
    array->move(source->appearances.items, appearances.items, source->appearances.count);
  }
  count = appearances.count;
  for (i = 0; i < count; i++) {
    object = (((Appearance * *)appearances.items))[i];
    if (object != NULL)
      object->refCount = object->refCount + 1;
  }
  return this;
}

/* ==== 0x01007A0C  (file offset 0x07A0C)  swvMesh_Clone =============================================== */
/* GUESS: name. The Mesh's duplicate (JSR-184 1.1, Object3D.duplicate), slot +0x10 of its engine vtable
   0x010026B0: a new Mesh (swv_New_2(0xac), swvMesh_Construct) held on the cleanup stack while
   swvMesh_CopyFrom fills it and swvNode_RemapAlignment points the copied subtree's alignment references at
   its own nodes; then taken off (swv_CleanupPop) and returned. Ghidra had given it three phantom
   parameters. Evidence: 0x01007a0c - 0x01007a78 (`mov r0, #0xac` / `bl 0x0102cbe0`, `blne 0x01029304`, `bl
   0x0100f8e8` / `bl 0x0101807c`, `bl 0x01006c1c`, `mov r0, r4` / `mov r3, r4` / `mov r2, r5` / `mov r1,
   r5` / `bl 0x0100f030`, `bl 0x010171a0`, `mov r0, r4`). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases, the same. */
Object3D *Mesh::clone()
{
  Mesh *copy = (Mesh *)(operator new(0xac));

  if (copy != NULL)
    new (copy) Mesh();
  if (copy != NULL)
    swv::cleanupStack()->push(copy);
  copy->copyFrom(this);
  remapAlignment(copy, this, copy);
  if (copy != NULL)
    swv::cleanupPop(copy);
  return copy;
}

/* ==== 0x010085E8  (file offset 0x085E8)  swvMesh_InitSingleValue ===================================== */
/* GUESS: name. The native side of the one-submesh Mesh constructor (JSR-184 1.1, Mesh(VertexBuffer,
   IndexBuffer, Appearance)): swvMesh_InitValue, the general one, with one submesh: the index buffer's and
   the appearance's +4 parts (NULL kept) as one-item arrays on the stack. Called by swvMesh_InitSingle and
   by the SkinnedMesh constructor swvSkinnedMesh_InitSingleValue (which passes r1 - r3 through). Evidence:
   0x010085e8 - 0x01008620 (`addne r2, r2, #4` / `str r2, [sp, #0x10]`, `addne r2, r3, #4` / `str r2, [sp,
   #0xc]`, `mov r2, #1`, `add r3, sp, #0xc` / `stm sp, {r2, r3}`, `add r3, sp, #0x10`, `bl
   swvMesh_InitValue`; Ghidra had dropped all the arguments). */
void Mesh::initSingle(VertexBuffer *vertexBuffer, IndexBuffer *indexBuffer, Appearance *appearance)
{
  uint8 *indexPart = (uint8 *)indexBuffer;
  uint8 *appearancePart = (uint8 *)appearance;

  if (indexPart != NULL)
    indexPart += 4;
  if (appearancePart != NULL)
    appearancePart += 4;
  init(vertexBuffer, 1, &indexPart, 1, &appearancePart);
}

/* ==== 0x01008624  (file offset 0x08624)  swvMesh_InitValue =========================================== */
/* GUESS: name. The native side of the Mesh constructors (JSR-184 1.1, Mesh(VertexBuffer, IndexBuffer[],
   Appearance[])): error -1301 (IllegalArgumentException) when there is no submesh, or when the appearances
   are given and fewer than the submeshes; the vertex buffer stored (+0x88) and its reference count (+8)
   raised; the index buffer array (+0x8c, items at +0x90) and the appearance array (+0x9c, items at +0xa0)
   sized to submeshCount and zeroed; then for each submesh error -1302 (NullPointerException) for a NULL
   index buffer, its reference count (+4 of its +4 part) raised and it stored as a native (-4); when the
   appearances are given, each stored as a native (-4, NULL kept) and, when not NULL, its reference count
   raised. Called by swvMesh_Init, swvMesh_InitSingleValue, swvMorphingMesh_InitValue and the SkinnedMesh
   constructor swvSkinnedMesh_InitValue. Evidence: 0x01008624 - 0x01008738 (`cmp r2, #0` / `blle
   swv_Throw`, `cmp r7, #0` / `cmpne r8, r5` / `bllt swv_Throw`, `str sl, [r4, #0x88]` / `ldr r1, [sl,
   #8]`, the two `bl 0x01023184` / `movgt r2, r8` / `blgt 0x01039df0`: Ghidra had dropped the sizes, the
   loop `bleq swv_Throw`, `ldr r1, [r0, #4]` / `add` / `str`, `subne r0, r0, #4`, `cmp r7, #0` / `beq`). */
void Mesh::init(VertexBuffer *vertexBuffer, int32 submeshCount, uint8 **indexBuffers, int32 appearanceCount, uint8 **appearances)
{
  int32 i;
  uint8 *native;

  if (submeshCount < 1)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  if (appearances != NULL && appearanceCount < submeshCount)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  this->vertexBuffer = vertexBuffer;
  vertexBuffer->refCount += 1;
  this->indexBuffers.setCount(submeshCount);
  if (submeshCount > 0)
    memset(this->indexBuffers.items, 0, (uint32)submeshCount << 2);
  this->appearances.setCount(submeshCount);
  if (submeshCount > 0)
    memset(this->appearances.items, 0, (uint32)submeshCount << 2);
  for (i = 0; i < submeshCount; i++) {
    if (indexBuffers[i] == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    *(int32 *)(indexBuffers[i] + 4) += 1;
    native = indexBuffers[i];
    if (native != NULL)
      native -= 4;
    (((IndexBuffer * *)this->indexBuffers.items))[i] = (IndexBuffer *)native;
    if (appearances != NULL) {
      native = appearances[i];
      if (native != NULL)
        native -= 4;
      (((Appearance * *)this->appearances.items))[i] = (Appearance *)native;
      if (native != NULL)
        *(int32 *)(native + 8) += 1;
    }
  }
}

/* ==== 0x0100EB10  (file offset 0x0EB10)  swvMesh_New ================================================= */
/* GUESS: name. The type factory's routine for type 14, the Mesh (swvFactoryTable_RegisterTypes registers
   it; swvFactory_New(14) jumps to it): a native Mesh, swv_New_2(0xac) (r1 set to 0, which swv_New_2 does
   not read) and, when that is not NULL, its constructor swvMesh_Construct (the SkinnedMesh's
   swvSkinnedMesh_New builds on the same constructor); returns it. Ghidra had typed it int. Evidence:
   0x0100eb10 - 0x0100eb30 (`mov r1, #0` / `mov r0, #0xac` / `bl 0x0102cbe0`, `movs r4, r0` / `movne r0,
   r4` / `blne 0x01029304`, `mov r0, r4`). Verified against the binary under emulation (unicorn, callees
   stubbed): 3,600 cases with the others of its round, the same. */
Mesh *Mesh::create()
{
  Mesh *object = (Mesh *)(operator new(0xac));

  if (object != NULL)
    new (object) Mesh();
  return object;
}

/* ==== 0x0100F1C8  (file offset 0x0F1C8)  swvMesh_AppearanceValue ===================================== */
/* GUESS: name. A native Mesh's index-th submesh Appearance (JSR-184 1.1, Mesh.getAppearance(int)): error
   -1101 (IndexOutOfBoundsException, swv_Throw) unless 0 <= index < the submesh count (+0xa4); then the
   appearances' table (+0xa0) entry (NULL when it has none). Called by swvMesh_GetAppearance,
   swvRenderer_CollectNode, swvRenderer_DrawRenderList and swvMesh_Pick. Evidence: 0x0100f1c8 - 0x0100f1f4
   (`cmp r1, #0` / `ldrge r0, [r5, #0xa4]` / `cmpge r0, r4` / `ldrle r0` -1101 / `blle 0x0102f7e0`, `ldr
   r0, [r5, #0xa0]` / `add r0, r0, r4, lsl #2`). Verified against the binary under emulation (unicorn,
   callees stubbed): 3,000 cases, the same. */
Appearance *Mesh::appearance(int32 index) const
{
  if (index < 0 || appearances.count <= index)
    swv::throwError(SWVE_INDEX_OUT_OF_BOUNDS);
  return (((Appearance * *)appearances.items))[index];
}

/* ==== 0x0100F734  (file offset 0x0F734)  swvMesh_IndexBufferValue ==================================== */
/* GUESS: name. A native Mesh's index-th submesh IndexBuffer (JSR-184 1.1, Mesh.getIndexBuffer(int)): error
   -1101 (IndexOutOfBoundsException, swv_Throw) unless 0 <= index < the count (+0x94); then the index
   buffers' table (+0x90) entry. Called by swvMesh_GetIndexBuffer, swvRenderer_CollectNode,
   swvRenderer_DrawRenderList and swvMesh_Pick. Evidence: 0x0100f734 - 0x0100f760 (`cmp r1, #0` / `ldrge
   r0, [r5, #0x94]` / `cmpge r0, r4` / `ldrle r0` -1101 / `blle 0x0102f7e0`, `ldr r0, [r5, #0x90]` / `add
   r0, r0, r4, lsl #2`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000
   cases, the same. */
IndexBuffer *Mesh::indexBuffer(int32 index) const
{
  if (index < 0 || indexBuffers.count <= index)
    swv::throwError(SWVE_INDEX_OUT_OF_BOUNDS);
  return (((IndexBuffer * *)indexBuffers.items))[index];
}

/* ==== 0x010106D0  (file offset 0x106D0)  swvMesh_CheckedVertexBuffer ================================= */
/* Reached only through the engine vtables (slot +0x34 of the Mesh's and the SkinnedMesh's, 0x010026B0 and
   0x0100212C; the MorphingMesh's holds swvMorphingMesh_MorphedBuffer there); written from its
   disassembly. GUESS: name. The mesh's own VertexBuffer (+0x88, as swvMesh_VertexBuffer) for rendering,
   after checking it has positions (+0x24): error -1300 (IllegalStateException, swv_Throw) when it has
   none, as swvMorphingMesh_MorphedBuffer checks its base buffer. Ghidra had no function here (between
   swvMorphingMesh_MorphedBuffer's last literal and swvPolygonMode_Shading; ghidra_scripts/
   CreateHandWrittenFunctions.java creates it). Evidence: 0x010106d0 - 0x010106f4 (`ldr r0, [r0, #0x88]` /
   `ldr r0, [r0, #0x24]` / `cmp r0, #0` / `ldreq r0, [pc, #8]` = 0xfffffaec / `bleq 0x0102f7e0`, `ldr r0,
   [r4, #0x88]`). */
uint8 *Mesh::checkedVertexBuffer()
{
  if (vertexBuffer->positions == NULL)
    swv::throwError(SWVE_ILLEGAL_STATE);
  return (uint8 *)vertexBuffer;
}

/* ==== 0x01010F90  (file offset 0x10F90)  swvMesh_VertexBuffer ======================================== */
/* GUESS: name. A native Mesh's own VertexBuffer (+0x88; JSR-184 Mesh.getVertexBuffer), the one it was
   made with: a MorphingMesh blends it into its morphed buffer (+0xb0), a SkinnedMesh skins it into
   +0x100. Evidence: 0x01010f90 - 0x01010f94 (`ldr r0, [r0, #0x88]` / `bx lr`). The BREW-facing
   swvMesh_GetVertexBuffer does not call it: it asks the mesh's engine vtable +0x2c instead. Used by
   swvMorphingMesh_MorphedBuffer and swvSkinnedMesh_SkinnedBuffer. */
VertexBuffer *Mesh::getVertexBuffer() const
{
  return vertexBuffer;
}

/* ==== 0x01011E84  (file offset 0x11E84)  swvMesh_Reference =========================================== */
/* GUESS: name. A Mesh's reference(index) (engine vtable +0x18, walked by swvObject3D_References /
   swvObject3D_AnimateReferences: -1 past the last, -2 meaning the next index gives an engine dynamic array
   of objects (+4 items, +8 count)): from the word template at 0x01042b10 ({0, -2, 0, -2, 0}, copied by
   swv_memcpy_word_aligned): its VertexBuffer (+0x88), -2 and the list at +0x8c (GUESS: its IndexBuffers),
   -2 and the list at +0x9c (GUESS: its Appearances), for indices 0 - 4, then swvObject3D_Reference(index -
   5). Evidence: 0x01011e84 - 0x01011edc (`add r1, pc, r1` = 0x01042b10 / `mov r2, #0x14` / `bl
   0x01000188`, `ldr r0, [r4, #0x88]` / `str r0, [sp]`, `add r0, r4, #0x8c` / `str r0, [sp, #8]`, `add r0,
   r4, #0x9c` / `str r0, [sp, #0x10]`, `cmp r5, #5` / `ldrlt`, `sub r1, r5, #5` / `bl 0x01011bfc`).
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
int32 Mesh::reference(int32 index) const
{
  int32 own[5];
  int32 reference;

  memcpy(own, (void *)(MESH_REFERENCE_TEMPLATE + 2), 0x14);
  own[0] = (int32)vertexBuffer;
  own[2] = (int32)(&indexBuffers);
  own[4] = (int32)(&appearances);
  if (index < 5)
    reference = own[index];
  else
    reference = Object3D::reference(index - 5);
  return reference;
}

/* ==== 0x01015CE8  (file offset 0x15CE8)  swvMesh_Pick ================================================ */
/* GUESS: name. Picks a Mesh, MorphingMesh or SkinnedMesh (JSR-184 1.1, Group.pick; swvPicker_PickNode's
   types 14 - 16): nothing when out of the pick scope (+0x2c and the pick state's +0x38). Its VertexBuffer
   (a SkinnedMesh's skinned one, swvSkinnedMesh_SkinnedBuffer; else the engine vtable +0x34, a
   MorphingMesh's morphed one) needs positions (+0x24; -1300 IllegalStateException without, swv_Throw); the
   pick state's segment must meet the positions' scaled bounds (swvVertexArray_ScaledMin /
   swvVertexArray_ScaledMax with the scale +0x44 and bias +0x38; swvPicker_SegmentHitsBox). Then the
   segment pushed and taken into the positions' own space (the inverse of scale and bias: the identity,
   swv_Matrix4TranslateVector by -bias, swv_Matrix4ScaleUniform by 1 / scale; swvPicker_TransformSegment),
   its direction (end - start), and each submesh (+0x94 of them) with an Appearance
   (swvMesh_AppearanceValue): its PolygonMode's flags (+0x28's +0x1c, low 11 bits; 0xc9 without one:
   CULL_BACK, WINDING_CCW, SHADE_SMOOTH), its TriangleStripArray (swvMesh_IndexBufferValue; -1300 when the
   buffer's vertex count, +0x1c, is not above the array's +0x1c, GUESS its largest index), whose indices
   are explicit (+0x2c, halfwords, when +0x20 is 0) or run from +0x24, strip after strip (+0x38 the strip
   lengths, +0x3c / +0x40 their halfwords and count). Each strip's triangles in turn (the winding flipped
   for WINDING_CW, 0x10, every other triangle; degenerate ones, two equal explicit indices, skipped), their
   corners (swvVertexArray_GetComponent, swv_fflt; three Vec3s, swv_vec_ctor / swv_vec_dtor) relative to
   the segment's start (swv_Vec3SubtractFrom), tested with swv_RayTriangleIntersect (with the culling of
   the flags); a hit nearer than the record's (+0x34's +0x14; swv_fcmp_b) is recorded:
   swvRayIntersection_SetIntersected, the submesh, the distance, texture S and T 0 for both units (stored
   twice), then for each unit with a Texture2D that has an image (+0x30 + 4 unit, its +0x2c) and texture
   coordinates (the buffer's +0x30 + 4 unit) the coordinates at the hit: each corner's (2 or 3 components)
   by the unit's scale and bias (+0x70 + 4 unit, +0x58 + 12 unit) and the texture's transform
   (swvTransformable_GetCompositeMatrix, swv_Matrix4PreMultiply; swv_Matrix4TransformPointW, with w),
   interpolated by the weights and divided by the interpolated w (swv_fdiv; a bounds check of the unit,
   -1101, can not fail); the normal: the normals' (+0x28; each normalised, swv_Vec3NormalizeFloat)
   interpolated, else the face's (swv_Vec3Cross of two edges), normalised (JSR-184 1.1,
   RayIntersection.getNormalX). Then the segment popped (swvPicker_PopSegment). Returns nothing. Evidence:
   0x01015ce8 - 0x01016680 (`ldr r0, [r0, #0x2c]` / `tst r0, r1`, `ldr r2, [r1, #0x30]` / `blx r1` / `cmp
   r0, #0x10` / `bl 0x01010938`, `ldr r2, [r1, #0x34]`, `ldr r0, [r0, #0x94]`, `ldr r0, [r0, #0x24]` /
   `bleq 0x0102f7e0`, `bl 0x0100f450` / `bl 0x0100f3cc` / `bl 0x01015a40`, `bl 0x01018018`, `bl 0x01029620`
   / `bl 0x0102c7a8` / `bl 0x01025d30` / `bl 0x0103f240` / `bl 0x0101da48` / `bl 0x010257a8`, `bl
   0x0100f1c8`, `lslne r0, r0, #0x15` / `moveq r0, #0xc9`, `bl 0x0100f734` / `blls 0x0102f7e0`, `tst r0,
   #0x10`, the loops 0x01015ff0 - 0x01016074, 0x01016098 - 0x01016610, 0x01016224 - 0x0101645c, `bl
   0x01025ec8`, `bl 0x0103f534` / `bls`, `bl 0x01021b7c`, `bl 0x01024eac`, `bl 0x0103f250`, `bl
   0x010263e8`, `bl 0x0102c6b4`, `bl 0x010003cc` with -12, `bl 0x01017120`). Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void Mesh::pick(PickState *state)
{
  float minimum[3];
  float maximum[3];
  Matrix4 matrix;
  float negated[3];
  float direction[3];
  float corners[9];
  float coords[9];
  float normals[9];
  float w[3];
  float point[3];
  float delta[3];
  float scaled[3];
  float partial[3];
  float edge[3];
  float normal[3];
  int32 triangle[3];
  const uint16 *indices;
  uint8 *buffer;
  VertexArray *positions;
  Appearance *appearance;
  IndexBuffer *strips;
  Texture2D *texture;
  VertexArray *texCoords;
  VertexArray *normalArray;
  uint32 mode;
  float distance;
  float weight0;
  float weight1;
  float value;
  float x;
  float y;
  float z;
  int32 submeshCount;
  int32 submesh;
  int32 stripCount;
  int32 strip;
  int32 first;
  int32 flip;
  int32 count;
  int32 slot;
  int32 unit;
  int32 i;
  int32 k;

  if ((scope & state->scope) == 0)
    return;
  /* engine virtual calls, slots +0x30 / +0x34: the this's getType, and the VertexBuffer to pick */
  if (this->getType() == SWVT_SKINNEDMESH && this != NULL)
    buffer = (uint8 *)(static_cast<SkinnedMesh *>(this)->skinnedBuffer());
  else {
    buffer = (uint8 *)this->checkedVertexBuffer();
  }
  submeshCount = indexBuffers.count;
  positions = (VertexArray *)(*(uint8 **)(buffer + 0x24));
  if (positions == NULL)
    swv::throwError(SWVE_ILLEGAL_STATE);
  if (buffer == NULL)
    return;
  positions->scaledMin((Vec3 *)minimum, *(float *)(buffer + 0x44), (const float *)(buffer + 0x38));
  positions->scaledMax((Vec3 *)maximum, *(float *)(buffer + 0x44), (const float *)(buffer + 0x38));
  if (Picker::segmentHitsBox(state, minimum, maximum) == 0)
    return;
  Picker::pushSegment(state);
  swv::matrix4ConstructIdentity(&matrix);
  swv::vec3Negate((Vec3 *)negated, (const Vec3 *)(buffer + 0x38));
  swv::matrix4TranslateVector(&matrix, (const Vec3 *)negated);
  swv::matrix4ScaleUniform(&matrix, (1.0f / *(float *)(buffer + 0x44)));
  Picker::transformSegment(state, &matrix);
  swv::vec3Subtract((Vec3 *)direction, &state->segment.end, &state->segment.origin);
  for (submesh = 0; submesh < submeshCount; submesh++) {
    appearance = this->appearance(submesh);
    if (appearance != NULL) {
      mode = 0xc9;
      if (appearance->polygonMode != NULL)
        mode = appearance->polygonMode->field_1c & 0x7ff;
      strips = indexBuffer(submesh);
      if (*(uint32 *)(buffer + 0x1c) <= static_cast<TriangleStripArray *>(strips)->field_1c)
        swv::throwError(SWVE_ILLEGAL_STATE);
      stripCount = (int32)static_cast<TriangleStripArray *>(strips)->stripLengths.count;
      indices = static_cast<TriangleStripArray *>(strips)->implicit == 0 ? ((const uint16 *)static_cast<TriangleStripArray *>(strips)->indices.items) : NULL;
      first = indices == NULL ? static_cast<TriangleStripArray *>(strips)->firstIndex : 0;
      for (strip = 0; strip < stripCount; strip++) {
        flip = (mode & 0x10) != 0;
        triangle[flip] = first;
        triangle[2] = first + 1;
        if (indices != NULL) {
          triangle[flip] = indices[triangle[flip]];
          triangle[2] = indices[triangle[2]];
        }
        for (k = flip; k < 3; k += 2 - flip) {
          x = (float)(positions->getComponent(triangle[k], 0));
          y = (float)(positions->getComponent(triangle[k], 1));
          z = (float)(positions->getComponent(triangle[k], 2));
          point[0] = x;
          point[1] = y;
          point[2] = z;
          swv::vec3Copy((Vec3 *)(corners + k * 3), (const Vec3 *)point);
          swv::vec3SubtractFrom((Vec3 *)(corners + k * 3), &state->segment.origin);
        }
        count = (((const uint16 *)static_cast<TriangleStripArray *>(strips)->stripLengths.items))[strip];
        for (i = 2; i < count; i++) {
          slot = (i ^ flip ^ 1) & 1;
          triangle[slot] = triangle[2];
          triangle[2] = first + i;
          if (indices != NULL)
            triangle[2] = indices[triangle[2]];
          if (indices == NULL || (triangle[2] != triangle[0] && triangle[2] != triangle[1] &&
                                  triangle[1] != triangle[0])) {
            swv::vec3Copy((Vec3 *)(corners + slot * 3), (const Vec3 *)(corners + 6));
            x = (float)(positions->getComponent(triangle[2], 0));
            y = (float)(positions->getComponent(triangle[2], 1));
            z = (float)(positions->getComponent(triangle[2], 2));
            point[0] = x;
            point[1] = y;
            point[2] = z;
            swv::vec3Copy((Vec3 *)(corners + 6), (const Vec3 *)point);
            swv::vec3SubtractFrom((Vec3 *)(corners + 6), &state->segment.origin);
            if (swv::rayTriangleIntersect((const Vec3 *)direction, (const Vec3 *)corners, (const Vec3 *)(corners + 3), (const Vec3 *)(corners + 6), mode, &distance, &weight0, &weight1) != 0 &&
                (value = state->intersection->distance, (value > distance))) {
              state->intersection->setIntersected(this);
              state->intersection->submeshIndex = submesh;
              state->intersection->distance = distance;
              state->intersection->textureS[0] = 0;
              state->intersection->textureT[0] = 0;
              state->intersection->textureS[0] = 0;
              state->intersection->textureT[0] = 0;
              for (unit = 0; unit < 2; unit++) {
                if (unit >= 2)
                  swv::throwError(SWVE_INDEX_OUT_OF_BOUNDS);
                texture = appearance->texture[unit];
                texCoords = (VertexArray *)(*(uint8 **)(buffer + 0x30 + unit * 4));
                if (texture != NULL && texture->image != NULL && texCoords != NULL) {
                  swv::matrix4ConstructIdentity(&matrix);
                  swv::matrix4ScaleUniform(&matrix, *(float *)(buffer + 0x70 + unit * 4));
                  swv::matrix4TranslateVector(&matrix, (const Vec3 *)(buffer + 0x58 + unit * 12));
                  swv::matrix4PreMultiply(&matrix, texture->getCompositeMatrix());
                  for (k = 0; k < 3; k++) {
                    x = (float)(texCoords->getComponent(triangle[k], 0));
                    y = (float)(texCoords->getComponent(triangle[k], 1));
                    z = texCoords->componentsPerVertex > 2 ? (float)(texCoords->getComponent(triangle[k], 2)) : 0;
                    point[0] = x;
                    point[1] = y;
                    point[2] = z;
                    swv::vec3Copy((Vec3 *)(coords + k * 3), (const Vec3 *)point);
                    swv::matrix4TransformPointW((Vec3 *)point, &matrix, (const Vec3 *)(coords + k * 3), w + k);
                    swv::vec3Copy((Vec3 *)(coords + k * 3), (const Vec3 *)point);
                  }
                  swv::vec3Subtract((Vec3 *)delta, (const Vec3 *)coords, (const Vec3 *)(coords + 6));
                  swv::vec3ScaleFloat((Vec3 *)scaled, (const Vec3 *)delta, weight0);
                  swv::vec3Add((Vec3 *)partial, (const Vec3 *)(coords + 6), (const Vec3 *)scaled);
                  swv::vec3Subtract((Vec3 *)delta, (const Vec3 *)(coords + 3), (const Vec3 *)(coords + 6));
                  swv::vec3ScaleFloat((Vec3 *)scaled, (const Vec3 *)delta, weight1);
                  swv::vec3Add((Vec3 *)point, (const Vec3 *)partial, (const Vec3 *)scaled);
                  value = (((w[0] - w[2]) * weight0) + w[2]);
                  value = (((w[1] - w[2]) * weight1) + value);
                  *(float *)(state->intersection->textureS + unit * 4) = (point[0] / value);
                  *(float *)(state->intersection->textureT + unit * 4) = (point[1] / value);
                }
              }
              normalArray = (VertexArray *)(*(uint8 **)(buffer + 0x28));
              normal[0] = 0;
              normal[1] = 0;
              normal[2] = 0;
              if (normalArray != NULL) {
                for (k = 0; k < 3; k++) {
                  x = (float)(normalArray->getComponent(triangle[k], 0));
                  y = (float)(normalArray->getComponent(triangle[k], 1));
                  z = (float)(normalArray->getComponent(triangle[k], 2));
                  point[0] = x;
                  point[1] = y;
                  point[2] = z;
                  swv::vec3Copy((Vec3 *)(normals + k * 3), (const Vec3 *)point);
                  swv::vec3NormalizeFloat((Vec3 *)(normals + k * 3));
                }
                swv::vec3Subtract((Vec3 *)delta, (const Vec3 *)normals, (const Vec3 *)(normals + 6));
                swv::vec3ScaleFloat((Vec3 *)scaled, (const Vec3 *)delta, weight0);
                swv::vec3Add((Vec3 *)partial, (const Vec3 *)(normals + 6), (const Vec3 *)scaled);
                swv::vec3Subtract((Vec3 *)delta, (const Vec3 *)(normals + 3), (const Vec3 *)(normals + 6));
                swv::vec3ScaleFloat((Vec3 *)scaled, (const Vec3 *)delta, weight1);
                swv::vec3Add((Vec3 *)point, (const Vec3 *)partial, (const Vec3 *)scaled);
                swv::vec3Copy((Vec3 *)normal, (const Vec3 *)point);
              }
              else {
                swv::vec3Subtract((Vec3 *)delta, (const Vec3 *)corners, (const Vec3 *)(corners + 6));
                swv::vec3Subtract((Vec3 *)edge, (const Vec3 *)(corners + 3), (const Vec3 *)(corners + 6));
                swv::vec3Cross((Vec3 *)point, (const Vec3 *)delta, (const Vec3 *)edge);
                swv::vec3Copy((Vec3 *)normal, (const Vec3 *)point);
              }
              swv::vec3NormalizeFloat((Vec3 *)normal);
              swv::vec3Copy(&state->intersection->normal, (const Vec3 *)normal);
            }
          }
        }
        first += count;
      }
    }
  }
  Picker::popSegment(state);
}

/* ==== 0x0101F760  (file offset 0x1F760)  swvM3G_ReadMesh ============================================= */
/* M3G file format section 11.16, Mesh (ObjectType 14): reads the record into the native Mesh mesh: the
   Node part (swvM3G_ReadNode), the vertex buffer (+0x88, a VertexBuffer, swvM3G_ReadObjectReference with
   21; error -1202, the file is bad, for none), then submeshCount submeshes (swvM3G_ReadCount with 8 bytes
   an element): for a count above 0 the index-buffer array (+0x8c, its data +0x90) and the appearance array
   (+0x9c, its data +0xa0) sized (swvArray_SetCount) and zeroed (thunk_swv_memset); each submesh's index
   buffer (a TriangleStripArray, type 11; -1202 for none) and appearance (type 3, or null), each kept by
   swv_AssignReference (a reference assignment on the interface pointers, +4). swvM3G_ReadSkinnedMesh reads
   its Mesh part with it. Evidence: 0x0101f760 - 0x0101f8a4 (r0 and r1 kept for swvM3G_ReadNode: Ghidra had
   dropped them; `ble` past the sizing, `mov r5, r7, lsl #2` the bytes zeroed, the `blt` loop reloading
   +0x90 / +0xa0 after each swv_AssignReference). */
void Mesh::read(M3GRecord *stream)
{
  VertexBuffer *old;
  VertexBuffer *object;
  int32 count;
  int32 i;

  Node::read(stream);
  old = vertexBuffer;
  object = static_cast<VertexBuffer *>((stream->readObjectReference(0x15)));
  object = static_cast<VertexBuffer *>(swv::assignReference(old, object));
  vertexBuffer = object;
  if (object == NULL)
    swv::throwError(SWVE_BAD_FILE);
  count = stream->readCount(8);
  if (count > 0) {
    indexBuffers.setCount(count);
    memset(indexBuffers.items, 0, count << 2);
    appearances.setCount(count);
    memset(appearances.items, 0, count << 2);
  }
  for (i = 0; i < count; i++) {
    old = (VertexBuffer *)(*(uint8 **)(indexBuffers.items + i * 4));
    object = static_cast<VertexBuffer *>((stream->readObjectReference(0xb)));
    object = static_cast<VertexBuffer *>(swv::assignReference(old, object));
    *(uint8 **)(indexBuffers.items + i * 4) = (uint8 *)object;
    if (object == NULL)
      swv::throwError(SWVE_BAD_FILE);
    old = (VertexBuffer *)(*(uint8 **)(appearances.items + i * 4));
    object = static_cast<VertexBuffer *>((stream->readObjectReference(3)));
    object = static_cast<VertexBuffer *>(swv::assignReference(old, object));
    *(uint8 **)(appearances.items + i * 4) = (uint8 *)object;
  }
}

/* ==== 0x010201DC  (file offset 0x201DC)  swvMesh_SetAppearanceValue ================================== */
/* JSR-184 1.1, Mesh.setAppearance(int index, Appearance appearance), native (its BREW-facing caller
   swvMesh_SetAppearance): error -1101 (IndexOutOfBoundsException; swv_Throw, which does not return) for an
   index below 0 or not below the submesh count (+0xa4); then the appearance (NULL allowed) kept by
   reference in the appearances (+0xa0, a word each) through swv_AssignReference on the interface parts
   (+4, the result - 4), as the engine's other reference setters do. Returns nothing (r0 the stored value).
   Evidence: 0x010201dc - 0x01020234 (`cmp r1, #0` / `ldrge r0, [r5, #0xa4]` / `cmpge r0, r4` / `ldrle r0,
   [pc, #0x3c]` -1101 / `blle 0x0102f7e0`, `ldr r0, [r5, #0xa0]` / `add r0, r0, r4, lsl #2`, `addne r1, r6,
   #4`, `addne r0, r0, #4`, `bl 0x01004848`, `subne r0, r0, #4` / `str r0, [r1]`). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void Mesh::setAppearance(int32 index, Appearance *appearance)
{
  Appearance *old;
  Appearance *kept;

  if (index < 0 || appearances.count <= index)
    swv::throwError(SWVE_INDEX_OUT_OF_BOUNDS);
  old = (((Appearance * *)appearances.items))[index];
  kept = static_cast<Appearance *>(swv::assignReference(old, appearance));
  (((Appearance * *)appearances.items))[index] = kept;
}

/* ==== 0x010261B8  (file offset 0x261B8)  swvMesh_GetType ============================================= */
/* A routine Ghidra has no function for, reached only through the this-adjusting thunk at 0x010026F0 (`sub
   r0, r0, #4` / `b`), slot +0x4 of the Mesh's second engine vtable 0x010026B8 (the object's +4; its first,
   0x010026B0: the destructor swvMesh_Destroy, slot +0x4 swvM3G_ReadMesh; the tables stored by
   swvMesh_Construct); written from its disassembly (0x010261b8 - 0x010261bc). GUESS: name. The Mesh's
   getType: returns 14 (SWVT_MESH, SwerveObjectType; the M3G ObjectType of the class, M3G file format
   section 12). object is not read. Evidence: `mov r0, #0xe` / `bx lr`. */
int32 Mesh::getType() const
{
  return SWVT_MESH;
}

/* ==== 0x01029304  (file offset 0x29304)  swvMesh_Construct =========================================== */
/* GUESS: name. The Mesh constructor (swv_types.h, Mesh), also the base of the MorphingMesh
   (swvMorphingMesh_Construct) and SkinnedMesh (swvSkinnedMesh_New): the Node part (swvNode_Construct;
   Ghidra had dropped its argument), the tables 0x010026B0 at +0 and 8 bytes on at +4; no VertexBuffer
   (+0x88 NULL); the index buffers (+0x8c) and the appearances (+0x9c), two engine arrays
   (swvArray_Construct, then their tables 0x0100255C and 0x0100252C). Evidence: 0x01029304 - 0x01029360
   (`mov r4, r0` / `bl 0x01029370`, the literal 0x01029364, `str r0, [r4, #0x88]`, `add r5, r4, #0x8c` /
   `bl 0x01027cb4` / the literal 0x01029368 / `str r0, [r5]`, the same at #0x9c with 0x0102936c, `mov r0,
   r4`). Returns the object (r0; the callers do not read it). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
Mesh::Mesh()
{
  vertexBuffer = 0;
}

/* ==== 0x0102C0BC  (file offset 0x2C0BC)  swvMesh_Destroy ============================================= */
/* GUESS: name. A routine Ghidra has no function for, and which swv21brew.c lacked until now
   (CreateHandWrittenFunctions.java makes it), slot +0x0 of the engine vtable 0x010026B0: the Mesh's
   destructor (swv_types.h, Mesh; its tables stored by swvMesh_Construct; swvSkinnedMesh_Destroy calls it
   for its Mesh part). Its two tables stored again; its VertexBuffer (+0x88) released (swv_NativeRelease on
   its +4) when set, then each submesh's index buffer (the array +0x8c: items +0x90, count +0x94) and each
   appearance (the array +0x9c: items +0xa0, count +0xa4), the counts reloaded each time; the appearance
   array (vtable 0x0100252C) and the index buffer array (vtable 0x0100255C) torn down inline (helper_free
   on the items and, when the count is -1, on the new buffer), each ending with the root table 0x0100203C;
   then the Node part (swvNode_Destroy, the Node destructor, deleting 0) and, when deleting is set, the
   mesh freed (helper_free's second entry, 0x0102990c; a tail jump at 0x0102c1c4). Evidence: 0x0102c0bc -
   0x0102c1c8 (`str r0, [r4]` / `add r0, r0, #8` / `str r0, [r4, #4]`, `ldr r0, [r4, #0x88]` / `addne r0,
   r0, #4` / `blne 0x01019f28`, the two loops on +0x90 / +0x94 and +0xa0 / +0xa4, `str r0, [r4, #0x9c]`,
   `str r6, [r5]`, `str r0, [r4, #0x8c]`, each with `bl 0x01029908` / `bleq 0x01029908`, `bl 0x0102c1dc`,
   `cmp r7, #0` / `bne 0x0102990c`; the literals 0x0102c1cc - 0x0102c1d8). Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases with the other nine, the same. */
Mesh::~Mesh()
{
  VertexBuffer *buffer;
  Object3D *item;
  int32 i;

  buffer = vertexBuffer;
  if (buffer != NULL)
    swv_NativeRelease(static_cast<RootInterface *>(buffer));
  for (i = 0; i < indexBuffers.count; i++) {
    item = (Object3D *)((((IndexBuffer * *)indexBuffers.items))[i]);
    if (item != NULL)
      swv_NativeRelease(static_cast<RootInterface *>(item));
  }
  for (i = 0; i < appearances.count; i++) {
    item = (Object3D *)((((Appearance * *)appearances.items))[i]);
    if (item != NULL)
      swv_NativeRelease(static_cast<RootInterface *>(item));
  }
}

/* ==== 0x01033CCC  (file offset 0x33CCC)  swvMesh_GetAppearance ======================================= */
/* GUESS: name. ISwerveObject slot 48 (+0xc0) of Mesh (JSR-184 1.1, Mesh.getAppearance; kh_types.h
   SwerveMeshVtbl.GetAppearance): in an error frame, the native mesh's (po->pNative, less 4 when not NULL)
   index-th submesh Appearance (swvMesh_AppearanceValue, which checks the index) wrapped as a BREW object
   in *ppo (swv_WrapObject; its +4 part, NULL kept). Returns its result, or on an error the error's result
   code (swv_ErrorToResult). The game calls GetAppearance (kh_mod.c). Evidence: 0x01033ccc - 0x01033d3c
   (`bl swv_TryPush` / `bl swv_setjmp`, `ldr r0, [r5, #4]` / `subne r0, r0, #4` / `mov r1, r4`, `bl
   swvMesh_AppearanceValue`, `addne r0, r0, #4`, `bl swv_WrapObject`, `bl swv_ErrorToResult`). */
int32 api::Mesh_GetAppearance(ISwerveObject *po, int32 index, ISwerveObject **ppo)
{
  int32 result;
  Mesh *mesh;
  Appearance *native;
  ErrorFrame frame;

  result = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    mesh = static_cast<Mesh *>((RootInterface *)po->pNative);
    native = mesh->appearance(index);
    result = swv_WrapObject(native, ppo);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x01033D40  (file offset 0x33D40)  swvMesh_GetIndexBuffer ====================================== */
/* GUESS: name. ISwerveObject slot 47 (+0xbc) of Mesh (JSR-184 1.1, Mesh.getIndexBuffer; kh_types.h
   SwerveMeshVtbl.GetIndexBuffer): in an error frame, the native mesh's (po->pNative, less 4 when not NULL)
   index-th submesh IndexBuffer (swvMesh_IndexBufferValue, which checks the index) wrapped as a BREW object
   in *ppo (swv_WrapObject; its +4 part, NULL kept). Returns its result, or on an error the error's result
   code (swv_ErrorToResult). The game calls GetAppearance (kh_mod.c). Evidence: 0x01033d40 - 0x01033db0
   (`bl swv_TryPush` / `bl swv_setjmp`, `ldr r0, [r5, #4]` / `subne r0, r0, #4` / `mov r1, r4`, `bl
   swvMesh_IndexBufferValue`, `addne r0, r0, #4`, `bl swv_WrapObject`, `bl swv_ErrorToResult`). */
int32 api::Mesh_GetIndexBuffer(ISwerveObject *po, int32 index, ISwerveObject **ppo)
{
  int32 result;
  Mesh *mesh;
  IndexBuffer *native;
  ErrorFrame frame;

  result = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    mesh = static_cast<Mesh *>((RootInterface *)po->pNative);
    native = mesh->indexBuffer(index);
    result = swv_WrapObject(native, ppo);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x01033DB4  (file offset 0x33DB4)  swvMesh_GetSubmeshCount ===================================== */
/* GUESS: name. ISwerveObject slot 45 (+0xb4) of Mesh (JSR-184 1.1, Mesh.getSubmeshCount; kh_types.h
   SwerveMeshVtbl.GetSubmeshCount): *pCount = the native mesh's (po->pNative, less 4 when not NULL)
   submesh count (+0x94). The game calls it (kh_mod.c). Evidence: 0x01033db4 - 0x01033dc8 (`ldr r0, [r0,
   #0x94]` / `str r0, [r1]`). */
void api::Mesh_GetSubmeshCount(ISwerveObject *po, int32 *pCount)
{
  Mesh *mesh = static_cast<Mesh *>((RootInterface *)po->pNative);
  *pCount = mesh->indexBuffers.count;
}

/* ==== 0x01033DCC  (file offset 0x33DCC)  swvMesh_GetVertexBuffer ===================================== */
/* GUESS: name. ISwerveObject slot 46 (+0xb8) of Mesh and its subclasses (kh_types.h
   SwerveMeshVtbl.GetVertexBuffer; JSR-184 Mesh.getVertexBuffer): in an error frame, the mesh's own engine
   vtable +0x2c called with the mesh (not swvMesh_VertexBuffer; GUESS: the VertexBuffer it draws with, the
   morphed or skinned one when it has one), wrapped (swv_WrapObject, the buffer's +4 part) into *ppo; on an
   error its result code (swv_ErrorToResult). Evidence: 0x01033dcc - 0x01033e40 (`ldr r1, [r0, #0x0]` /
   `ldr r2, [r1, #0x2c]` / `add r1, r2, r1` / `blx r1` with r0 the mesh, `addne r0, r0, #0x4`, `bl
   0x01039fb4`). */
int32 api::Mesh_GetVertexBuffer(ISwerveObject *po, ISwerveObject **ppo)
{
  int32 result;
  int32 error;
  Mesh *mesh;
  VertexBuffer *theVertexBuffer;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    mesh = static_cast<Mesh *>((RootInterface *)po->pNative);
    theVertexBuffer = mesh->getVertexBuffer();
    result = swv_WrapObject(theVertexBuffer, ppo);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01033EC4  (file offset 0x33EC4)  swvMesh_Init ================================================ */
/* GUESS: name. ISwerveObject slot 43 (+0xac) of Mesh (JSR-184 1.1, Mesh(VertexBuffer, IndexBuffer[],
   Appearance[]): the constructor's arguments; kh_types.h SwerveMeshVtbl.Init): in an error frame, the
   vertex buffer's native object (its pNative less 4; error -1302 when the buffer or its native is NULL),
   then two engine arrays (swv_New_2(0x10), swvArray_Construct, class vtables 0x0100255C / 0x0100252C, each
   pushed on the cleanup stack) sized (swvArray_SetCount) and filled with the native objects of the index
   buffers and of the appearances (NULL kept; error -1302 when the index array has no items, i.e. no
   submesh), handed with their counts to swvMesh_InitValue on the native mesh (po->pNative less 4), then
   both popped off the cleanup stack and destroyed (engine slot 0 with 1), appearances first. JSR-184's
   checks (null items, lengths) are swvMesh_InitValue's. Returns 0, or on an error its result code
   (swv_ErrorToResult). Evidence: 0x01033ec4 - 0x010340c0 (`ldrne r0, [r4, #4]` / `subne sb, r0, #4`, `bleq
   swv_Throw`, the two `mov r0, #0x10` / `bl swv_New_2` / `bl swvArray_Construct` / `str r0, [r4]` / `bl
   swv_CleanupStack` / `bl swvCleanupStack_Push` / `bl swvArray_SetCount` and loops, `bl swvMesh_InitValue`
   with the counts and the arrays' items, the two `bl swvCleanupStack_Pop` / `blxne r2`). */
int32 api::Mesh_Init(ISwerveObject *po, ISwerveObject *vertexBuffer, uint32 submeshCount, ISwerveObject *const *indexBuffers, uint32 appearanceCount, ISwerveObject *const *appearances)
{
  int32 result = 0;
  int32 error;
  uint32 i;
  VertexBuffer *buffer;
  uint8 *native;
  Mesh *mesh;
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
    mesh = static_cast<Mesh *>((RootInterface *)po->pNative);
    mesh->init(buffer, (int32)submeshCount, (uint8 **)indexItems, (int32)appearanceCount, (uint8 **)appearanceItems);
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

/* ==== 0x010340D0  (file offset 0x340D0)  swvMesh_InitSingle ========================================== */
/* GUESS: name. ISwerveObject slot 44 (+0xb0) of Mesh (JSR-184 1.1, Mesh(VertexBuffer, IndexBuffer,
   Appearance): the one-submesh constructor's arguments; kh_types.h SwerveMeshVtbl.InitSingle): in an
   error frame, the native objects (pNative less 4, NULL kept) of the vertex buffer and the index buffer
   (error -1302 for either NULL, as the spec's NullPointerException) and of the appearance (may be NULL)
   handed to swvMesh_InitSingleValue on the native mesh. Returns 0, or on an error its result code
   (swv_ErrorToResult). Evidence: 0x010340d0 - 0x01034184 (the three `ldrne r0, [rN, #4]` / `subne`,
   `moveq r0, r8` / `bleq swv_Throw` twice, `bl 0x010085e8`). */
int32 api::Mesh_InitSingle(ISwerveObject *po, ISwerveObject *vertexBuffer, ISwerveObject *indexBuffer, ISwerveObject *appearance)
{
  int32 result = 0;
  int32 error;
  VertexBuffer *buffer;
  IndexBuffer *indices;
  Appearance *look;
  Mesh *mesh;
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
    mesh = static_cast<Mesh *>((RootInterface *)po->pNative);
    mesh->initSingle(buffer, indices, look);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103418C  (file offset 0x3418C)  swvMesh_SetAppearance ======================================= */
/* GUESS: name. ISwerveObject slot 49 (+0xc4) of Mesh (JSR-184 1.1, Mesh.setAppearance; kh_types.h
   SwerveMeshVtbl.SetAppearance): in an error frame, swvMesh_SetAppearanceValue(native mesh, index, the
   appearance's native object or NULL) (the index checked there). Returns 0, or on an error its result code
   (swv_ErrorToResult). The game calls it (kh_mod.c). Evidence: 0x0103418c - 0x010341fc (`ldr r0, [r7, #4]`
   / `subne r0, r0, #4`, `mov r1, r6`, `ldrne r2, [r5, #4]` / `subne r2, r2, #4`, `bl
   swvMesh_SetAppearanceValue`). */
int32 api::Mesh_SetAppearance(ISwerveObject *po, int32 index, ISwerveObject *appearance)
{
  int32 result = 0;
  int32 error;
  Mesh *mesh;
  Appearance *look;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    mesh = static_cast<Mesh *>((RootInterface *)po->pNative);
    look = NULL;
    if (appearance != NULL)
      look = static_cast<Appearance *>((RootInterface *)appearance->pNative);
    mesh->setAppearance(index, look);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

}   /* namespace swv */
