/* morphing_mesh.cpp - MorphingMesh */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01002EF8  (file offset 0x02EF8)  swvMorphingMesh_AddWeighted ================================= */
/* GUESS: name. Adds count components of the VertexArray array (its items +0x2c, bytes or 16-bit words by
   componentSize), weighted by weight (a float), into the MorphingMesh mesh's work buffer (+0xb8, an int32
   each, x.8 fixed point): each component, offset by offset and wrapped to its size, scaled (<< 8), times
   the weight and made an integer, less the offset scaled the same way, added to the sum (all soft-float:
   swv_fflt, swv_fmul, swv_ffix, swv_fsub, swv_fadd). Called by swvMorphingMesh_BlendAttribute. The word
   case's `bic r0, r0, #0xff0000` / `lsl #8` keeps the low 16 bits (bits 24 - 31 are shifted out). r0 is
   left the last sum: void. Evidence: 0x01002ef8 - 0x01003008 (`ldr r5, [r0, #0xb8]`, `lsl r0, r6, #8` /
   `bl 0x0103f500` / `bl 0x0103f604` / `bl 0x0103f490` / `bl 0x0103f500`, `ldr r0, [sl, #0x2c]`, `cmp r4,
   #1`, each loop `ldr r0, [r5, r4, lsl #2]` / `bl 0x0103f500` first, then `ldrb` (`add r0, r0, r6` / `lsl
   #0x18` / `lsr #0x10`) or `ldrsh` (`bic r0, r0, #0xff0000` / `lsl #8`), `bl 0x0103f500` / `bl 0x0103f604`
   / `bl 0x0103f490` / `bl 0x0103f500` / `bl 0x0103f064` / `bl 0x0103eee8` / `bl 0x0103f490` / `str r0,
   [r5, r4, lsl #2]`). Verified against the binary under emulation (unicorn, the soft-float routines
   compiled, the other callees stubbed): 3,000 cases with the other of its round, the same. */
void MorphingMesh::addWeighted(const VertexArray *array, int32 count, float weight, int32 offset, int32 componentSize)
{
  int32 *sums = ((int32 *)field_b4.items);
  float base = (float)(static_cast<int32>(((float)(offset << 8) * weight)));
  const uint8 *data = array->field_28.items;
  int32 component;
  float sum;
  float term;
  int32 i;

  if (componentSize == 1)
    for (i = 0; i < count; i++) {
      sum = (float)sums[i];
      component = (int32)(((uint32)data[i] + offset & 0xff) << 8);
      term = (float)(static_cast<int32>(((float)component * weight)));
      sums[i] = static_cast<int32>(((term - base) + sum));
    }
  else
    for (i = 0; i < count; i++) {
      sum = (float)sums[i];
      component = (int32)(((uint32)(((const int16 *)data)[i] + offset) & 0xffff) << 8);
      term = (float)(static_cast<int32>(((float)component * weight)));
      sums[i] = static_cast<int32>(((term - base) + sum));
    }
}

/* ==== 0x01006918  (file offset 0x06918)  swvMorphingMesh_CopyFrom ==================================== */
/* GUESS: name. Makes a MorphingMesh a copy of source (JSR-184 1.1, Object3D.duplicate, the MorphingMesh
   part): the Mesh part (swvMesh_CopyFrom); the morph targets (+0xc4, a word array: items +0xc8, count
   +0xcc) as swvMesh_CopyFrom does its arrays: each old target released (swv_NativeRelease on its +4 part),
   the array resized (swvArray_SetCount) and filled by its Move (engine vtable slot +8), each new target's
   count of references (+8) up (the targets are shared with source); then the weights (+0xd4, floats as
   uint32 bits: items +0xd8, count +0xdc) resized and moved in the same way. Returns mesh. Called by the
   MorphingMesh duplicate (swvMorphingMesh_Clone). Ghidra had dropped the arguments of the first call and
   the second Move's count, and given this function two phantom parameters. Evidence: 0x01006918 -
   0x01006a0c (`bl 0x01006c1c`, `ldr r6, [r4, #0xcc]` / `blne 0x01019f28`, `add r5, r4, #0xc4` / `bl
   0x01023184` / `ldr r3, [r6, #8]` / `blx ip`, the `addne` / `ldrne r2, [r1, #4]` / `strne` loop, `add r5,
   r4, #0xd4` / `bl 0x01023184` / `ldr r3, [r6, #8]` / `blx ip`, `mov r0, r4`). Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
MorphingMesh *MorphingMesh::copyFrom(MorphingMesh *source)
{
  uint8 *target;
  WordArray *array;
  const WordArray *sourceArray;
  int32 count;
  int32 i;

  Mesh::copyFrom(source);
  count = field_c4.count;
  for (i = 0; i < count; i++) {
    target = (uint8 *)((((VertexBuffer * *)field_c4.items))[i]);
    if (target != NULL)
      swv_NativeRelease((RootInterface *)(target + 4));
  }
  array = (WordArray *)(&field_c4);
  sourceArray = (WordArray *)(&source->field_c4);
  array->setCount(source->field_c4.count);
  if (sourceArray->count > 0) {
    /* engine virtual call, slot +0x8: the array's Move (source items, destination items, count) */
    array->move(sourceArray->items, array->items, sourceArray->count);
  }
  count = field_c4.count;
  for (i = 0; i < count; i++) {
    target = (uint8 *)((((VertexBuffer * *)field_c4.items))[i]);
    if (target != NULL)
      *(int32 *)(target + 8) = *(int32 *)(target + 8) + 1;
  }
  array = &field_d4;
  sourceArray = &source->field_d4;
  array->setCount(source->field_d4.count);
  if (sourceArray->count > 0) {
    /* engine virtual call, slot +0x8: the array's Move (source items, destination items, count) */
    array->move(sourceArray->items, array->items, sourceArray->count);
  }
  return this;
}

/* ==== 0x01007554  (file offset 0x07554)  swvMorphingMesh_Clone ======================================= */
/* GUESS: name. The MorphingMesh's duplicate (JSR-184 1.1, Object3D.duplicate), slot +0x10 of its engine
   vtable 0x010021C4: a new MorphingMesh (swv_New_2(0xe4), swvMorphingMesh_Construct) held on the cleanup
   stack while swvMorphingMesh_CopyFrom fills it and swvNode_RemapAlignment points the copied subtree's
   alignment references at its own nodes; then taken off (swv_CleanupPop) and returned. Ghidra had given it
   three phantom parameters. Evidence: 0x01007554 - 0x010075c0 (`mov r0, #0xe4` / `bl 0x0102cbe0`, `blne
   0x010287cc`, `bl 0x0100f8e8` / `bl 0x0101807c`, `bl 0x01006918`, `mov r0, r4` / `mov r3, r4` / `mov r2,
   r5` / `mov r1, r5` / `bl 0x0100f030`, `bl 0x010171a0`, `mov r0, r4`). Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases, the same. */
Object3D *MorphingMesh::clone()
{
  MorphingMesh *copy = (MorphingMesh *)(operator new(0xe4));

  if (copy != NULL)
    new (copy) MorphingMesh();
  if (copy != NULL)
    swv::cleanupStack()->push(copy);
  copy->copyFrom(this);
  remapAlignment(copy, this, copy);
  if (copy != NULL)
    swv::cleanupPop(copy);
  return copy;
}

/* ==== 0x01008184  (file offset 0x08184)  swvMorphingMesh_InitSingleValue ============================= */
/* GUESS: name. The native side of the one-submesh MorphingMesh constructor (JSR-184 1.1,
   MorphingMesh(VertexBuffer, VertexBuffer[], IndexBuffer, Appearance)): swvMorphingMesh_InitValue, the
   general one, with one submesh: the index buffer's and the appearance's +4 parts (NULL kept) as one-item
   arrays on the stack. Called by swvMorphingMesh_InitSingle. Evidence: 0x01008184 - 0x010081e8 (`addne r0,
   r0, #4` / `str r0, [sp, #0x18]`, `addne r0, r1, #4` / `str r0, [sp, #0x14]`, `mov r0, #1` / `add r1, sp,
   #0x18` / `mov r2, #1` / `add r3, sp, #0x14` / `stm sp, {r0, r1, r2, r3}`, `bl
   swvMorphingMesh_InitValue`). */
void MorphingMesh::initSingle(VertexBuffer *vertexBuffer, uint32 targetCount, uint8 **targets, IndexBuffer *indexBuffer, Appearance *appearance)
{
  uint8 *indexPart = (uint8 *)indexBuffer;
  uint8 *appearancePart = (uint8 *)appearance;

  if (indexPart != NULL)
    indexPart += 4;
  if (appearancePart != NULL)
    appearancePart += 4;
  init(vertexBuffer, (int32)targetCount, targets, 1, &indexPart, 1, &appearancePart);
}

/* ==== 0x010081EC  (file offset 0x081EC)  swvMorphingMesh_InitValue =================================== */
/* GUESS: name. The native side of the MorphingMesh constructors (JSR-184 1.1,
   MorphingMesh(VertexBuffer, VertexBuffer[], IndexBuffer[], Appearance[])): error -1301
   (IllegalArgumentException) when there is no morph target; the Mesh part set up by swvMesh_InitValue
   (base vertex buffer, submeshes, appearances); the target array (+0xc4, items at +0xc8) sized to
   targetCount and zeroed, the weight array (+0xd4, items at +0xd8) sized to it; then for each target
   its +4 part made a native (-4, NULL kept), stored and, when not NULL, its reference count (+8)
   raised, error -1302 (NullPointerException) for a NULL one, and its weight set to 0. Called by
   swvMorphingMesh_Init and swvMorphingMesh_InitSingleValue. Evidence: 0x010081ec - 0x010082c0 (`cmp r2,
   #0` / `blle swv_Throw`, `stm sp, {sb, sl}` / `bl 0x01008624` with six arguments: Ghidra had added a
   seventh, `add r0, r4, #0xc4` / `bl 0x01023184`, `lsl r2, r5, #2` / `bl 0x01039df0`, `add r0, r4,
   #0xd4` / `bl 0x01023184`, the loop `subne r0, r0, #4` / `addne r0, r0, #4` / `ldrne r1, [r0, #4]`,
   `bleq swv_Throw`, `str r8, [r0]` with 0). */
void MorphingMesh::init(VertexBuffer *vertexBuffer, int32 targetCount, uint8 **targets, int32 submeshCount, uint8 **indexBuffers, int32 appearanceCount, uint8 **appearances)
{
  int32 i;
  uint8 *target;

  if (targetCount < 1)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  Mesh::init(vertexBuffer, submeshCount, indexBuffers, appearanceCount, appearances);
  field_c4.setCount(targetCount);
  memset(field_c4.items, 0, (uint32)targetCount << 2);
  field_d4.setCount(targetCount);
  for (i = 0; i < targetCount; i++) {
    target = targets[i];
    if (target != NULL)
      target -= 4;
    (((VertexBuffer * *)field_c4.items))[i] = (VertexBuffer *)target;
    if (target != NULL)
      *(int32 *)(target + 8) += 1;
    if ((((VertexBuffer * *)field_c4.items))[i] == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    ((int32 *)field_d4.items)[i] = 0;
  }
}

/* ==== 0x0100E924  (file offset 0x0E924)  swvMorphingMesh_New ========================================= */
/* GUESS: name. The type factory's routine for type 15, the MorphingMesh (swvFactoryTable_RegisterTypes
   registers it; swvFactory_New(15) jumps to it): a native MorphingMesh, swv_New_2(0xe4) (r1 set to 0,
   which swv_New_2 does not read) and, when that is not NULL, its constructor swvMorphingMesh_Construct;
   returns it. Ghidra had typed it int. Evidence: 0x0100e924 - 0x0100e944 (`mov r1, #0` / `mov r0, #0xe4` /
   `bl 0x0102cbe0`, `movs r4, r0` / `movne r0, r4` / `blne 0x010287cc`, `mov r0, r4`). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,600 cases with the others of its round, the same.
   */
MorphingMesh *MorphingMesh::create()
{
  MorphingMesh *object = (MorphingMesh *)(operator new(0xe4));

  if (object != NULL)
    new (object) MorphingMesh();
  return object;
}

/* ==== 0x0100FB34  (file offset 0x0FB34)  swvMorphingMesh_BlendAttribute ============================== */
/* GUESS: name. A MorphingMesh's blend of one vertex attribute (as swvVertexBuffer_Array numbers them): the
   base VertexBuffer's array (+0x88) and each morph target's (+0xc8, +0xcc of them). With no base array
   every target must have none, else error -1300; NULL is returned. With no targets, or none for the first
   target, the base array is returned. Otherwise the work buffer (+0xb4, its items +0xb8) is sized to the
   base's vertices * components (+0x1c, +0x20) and cleared; each target of a weight (+0xd8) not 0 must have
   the array and match the base's component size (+0x24), components and vertex count, else error -1300,
   and (unless it is the base array itself) is added, weighted, by swvMorphingMesh_AddWeighted, the weights
   summed; the base last with weight 1 - their sum when that is not 1 (JSR-184 1.1, MorphingMesh: R = B +
   sum wi (Ti - B), the same; its targets' rules, the same arrays, vertex counts, components and component
   sizes, are the -1300 checks). The components are offset by half their range (1 << (8 * size - 1)) except
   for the colours (attribute 1), which are unsigned. The sums (x.8) go into the morphed VertexBuffer's
   array for the attribute (+0xb0; a new VertexArray, swv_New_2 / swvVertexArray_Construct /
   swvVertexArray_InitValue, held in a cleanup holder, when it has none) by swvVertexArray_SetFixed,
   saturated for the colours. Returns that array. Evidence: 0x0100fb34 - 0x0100fdb0 (`ldr r0, [r0, #0x88]`
   / `bl 0x01010f60` / `movs r5, r0` / `beq 0x0100fda0`, the -1300 loop 0x0100fd7c - 0x0100fda8, `ldr r0,
   [r4, #0xcc]` / `ble`, `ldr r0, [r0]` / `bl 0x01010f60` / `beq`, `mul r0, r1, r0` / `bl 0x01023184` / `bl
   0x01039df0`, `mvnne r0, #0` / `addne r0, r0, sl, lsl #3` / `lslne r0, r1, r0`, the loop: `bl 0x0103f428`
   / `beq`, four `blne 0x0102f7e0` (the first `bleq`), `cmp r5, r6` / `beq`, `bl 0x0103eee8` / `bl
   0x01002ef8`; `mov r1, #0x3f800000` / `bl 0x0103f428` / `beq`, `bl 0x0103f030` / `bl 0x01002ef8`, `ldr
   r0, [r4, #0xb0]` / `bl 0x01010f60` / `bne`, `mov r0, #0x58` / `bl 0x0102cbe0` / `blne 0x010286dc`, `bl
   0x0100f8e8` / `bl 0x0101807c`, `ldm r3, {r1, r2, r3}` / `bl 0x01008144`, `bl 0x01038730`, `bl
   0x0102baf0`, `bl 0x0101fe5c`). Verified against the binary under emulation (unicorn, the soft-float
   routines compiled, the other callees stubbed): 3,000 cases with the other of its round, the same. */
VertexArray *MorphingMesh::blendAttribute(int32 attribute)
{
  VertexArray *base = ((VertexBuffer *)((uint8 *)vertexBuffer))->array(attribute);
  VertexArray *target;
  VertexArray *morphed;
  CleanupHolder<VertexArray> holder;
  int32 count;
  int32 componentSize;
  int32 offset;
  float weight;
  float sum;
  int32 i;

  if (base == NULL) {
    for (i = 0; i < field_c4.count; i++)
      if (((VertexBuffer *)(((uint8 * const *)field_c4.items)[i]))->array(attribute) != NULL)
        swv::throwError(SWVE_ILLEGAL_STATE);
    return base;
  }
  if (field_c4.count <= 0 ||
      ((VertexBuffer *)(*(uint8 * const *)field_c4.items))->array(attribute) == NULL)
    return base;
  count = base->vertexCount * base->componentsPerVertex;
  field_b4.setCount(count);
  memset(((int32 *)field_b4.items), 0, (uint32)(count << 2));
  componentSize = base->bytesPerComponent;
  offset = attribute != 1 ? (int32)SHIFT_LEFT(1, componentSize * 8 - 1) : 0;
  sum = 0;
  for (i = 0; i < field_c4.count; i++) {
    weight = ((const float *)field_d4.items)[i];
    if (!(weight == 0)) {
      target = ((VertexBuffer *)(((uint8 * const *)field_c4.items)[i]))->array(attribute);
      if (target == NULL)
        swv::throwError(SWVE_ILLEGAL_STATE);
      if (target->bytesPerComponent != componentSize)
        swv::throwError(SWVE_ILLEGAL_STATE);
      if (target->componentsPerVertex != base->componentsPerVertex)
        swv::throwError(SWVE_ILLEGAL_STATE);
      if (target->vertexCount != base->vertexCount)
        swv::throwError(SWVE_ILLEGAL_STATE);
      if (base != target) {
        sum = (sum + weight);
        addWeighted(target, count, weight, offset, componentSize);
      }
    }
  }
  if (!(sum == 1.0f))
    addWeighted(base, count, (1.0f - sum), offset, componentSize);
  morphed = ((VertexBuffer *)((uint8 *)field_b0))->array(attribute);
  if (morphed == NULL) {
    holder = new VertexArray;
    swv::cleanupStack()->push(holder);
    holder->init(base->vertexCount, base->componentsPerVertex, base->bytesPerComponent);
    morphed = (VertexArray *)(holder.release());
    holder.destroy();
  }
  morphed->setFixed(0, base->vertexCount, field_b4.count, (const int32 *)field_b4.items, attribute == 1);
  return morphed;
}

/* ==== 0x010104F0  (file offset 0x104F0)  swvMorphingMesh_MorphedBuffer =============================== */
/* GUESS: name. A MorphingMesh's morphed VertexBuffer (+0xb0; JSR-184 1.1, MorphingMesh: the base buffer
   blended with the morph targets by the weights), made again when +0xac (GUESS: the weights or targets
   changed) is set: error -1300 (IllegalStateException, swv_Throw) when its own buffer
   (swvMesh_VertexBuffer) has no positions (+0x24); the first time a new VertexBuffer (swv_New_2(0x78),
   swvVertexBuffer_Construct) kept at +0xb0 with a reference (+8) taken; swvMorphingMesh_BlendDefaultColor
   on the mesh; then each attribute blended (swvMorphingMesh_BlendAttribute: 0 the positions, 2 the
   normals, 1 the colours, 3 and 4 the texture coordinates), held on the engine's cleanup stack while it is
   set (swvCleanupStack_Push on swv_CleanupStack, then swvCleanupHolder_Release) and set into the morphed
   buffer: the positions with the base's scale (+0x44) and bias (+0x38)
   (swvVertexBuffer_SetPositionsValue), the normals (swvVertexBuffer_SetNormalsValue), the colours
   (swvVertexBuffer_SetColorsValue) and each unit's coordinates with its scale (+0x70 + 4 a unit) and bias
   (+0x58 + 12 a unit) (swvVertexBuffer_SetTexCoordsValue); each holder then destroyed
   (swvCleanupHolder_Destroy_3, 0); +0xac cleared. Returns the morphed buffer. Evidence: 0x010104f0 -
   0x010106c8 (`ldr r0, [r0, #0xac]` / `beq`, `bl 0x01010f90`, `ldr r0, [r0, #0x24]` / `bleq 0x0102f7e0`,
   `mov r0, #0x78` / `bl 0x0102cbe0` / `blne 0x01028898` / `str r5, [r4, #0xb0]`, `ldr r1, [r5, #8]` /
   `add` / `str`, `bl 0x01021f28`, the `bl 0x0100fb34` / `bl 0x0100f8e8` / `bl 0x0101807c` triples, `bl
   0x0102234c`, `bl 0x010220b0`, `bl 0x010209ac`, the unit loop with `stm sp, {r2, r3}` / `bl 0x0102358c`,
   `bl 0x01038730` after each, `bl 0x0102baf0` x5, `str r8, [r4, #0xac]`). Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
uint8 *MorphingMesh::checkedVertexBuffer()
{
  VertexBuffer *base;
  VertexBuffer *morphed;
  CleanupHolder<VertexArray> positions;
  CleanupHolder<VertexArray> normals;
  CleanupHolder<VertexArray> colors;
  CleanupHolder<VertexArray> texCoords;
  int32 unit;

  if (field_ac != 0) {
    base = Mesh::getVertexBuffer();
    if (base->positions == 0)
      swv::throwError(SWVE_ILLEGAL_STATE);
    if (field_b0 == NULL) {
      morphed = (VertexBuffer *)(operator new(0x78));
      if (morphed != NULL)
        new (morphed) VertexBuffer();
      field_b0 = morphed;
      morphed->refCount += 1;
    }
    blendDefaultColor();
    positions = blendAttribute(0);
    if (positions != NULL)
      swv::cleanupStack()->push(positions);
    field_b0->setPositions(positions, base->field_44, 3, &base->positionsBias);
    positions.release();
    normals = blendAttribute(2);
    if (normals != NULL)
      swv::cleanupStack()->push(normals);
    field_b0->setNormals(normals);
    normals.release();
    colors = blendAttribute(1);
    if (colors != NULL)
      swv::cleanupStack()->push(colors);
    field_b0->setColors(colors);
    colors.release();
    for (unit = 0; unit < 2; unit++) {
      texCoords = blendAttribute(unit + 3);
      if (texCoords != NULL)
        swv::cleanupStack()->push(texCoords);
      field_b0->setTexCoords((uint32)unit, texCoords, *(float *)((uint8 *)base + 0x70 + unit * 4), 3, (const float *)(&base->textureCoordinatesBias[unit]));
      texCoords.release();
      texCoords.destroy();
    }
    field_ac = 0;
    colors.destroy();
    normals.destroy();
    positions.destroy();
  }
  return (uint8 *)field_b0;
}

/* ==== 0x01011900  (file offset 0x11900)  swvMorphingMesh_Weights ===================================== */
/* GUESS: name. A MorphingMesh's morph weights (the engine dynamic array at +0xd4): *pCount = their count
   (+0xdc), *pWeights = the array (+0xd8, floats as uint32 bits); a NULL pointer is skipped. Evidence:
   0x01011900 - 0x01011918 (`cmp r1, #0` / `ldrne r3, [r0, #0xdc]` / `strne r3, [r1]`, `cmp r2, #0` /
   `ldrne r0, [r0, #0xd8]` / `strne r0, [r2]`). Only swvObject3D_AnimateValue (Object3D.animate)
   calls it, for a track animating MORPH_WEIGHTS (0x10a, SWV_ANIM_MORPH_WEIGHTS). */
void MorphingMesh::weights(int32 *pCount, uint32 **pWeights) const
{
  if (pCount != NULL)
    *pCount = field_d4.count;
  if (pWeights != NULL)
    *pWeights = (uint32 *)((int32 *)field_d4.items);
}

/* ==== 0x0101191C  (file offset 0x1191C)  swvMorphingMesh_GetWeightsValue ============================= */
/* GUESS: name. The native side of MorphingMesh.getWeights (JSR-184 1.1): error -1301
   (IllegalArgumentException) when count is less than the morph target count (+0xcc), then the weights
   (+0xd8 items, float bits) copied out, one per target. Called by swvMorphingMesh_GetWeights. Evidence:
   0x0101191c - 0x01011958 (`ldr r5, [r0, #0xcc]` / `cmp r1, r5` / `ldrlt r0` / `bllt swv_Throw`, the
   loop `ldrlt r1, [r6, #0xd8]` / `strlt r1, [r4], #4`). */
void MorphingMesh::getWeights(int32 count, uint32 *weights)
{
  int32 targets = field_c4.count;
  int32 i;

  if (count < targets)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  for (i = 0; i < targets; i++)
    weights[i] = ((int32 *)field_d4.items)[i];
}

/* ==== 0x01011D54  (file offset 0x11D54)  swvMorphingMesh_Reference =================================== */
/* GUESS: name. A MorphingMesh's reference(index) (engine vtable +0x18, walked by swvObject3D_References /
   swvObject3D_AnimateReferences: -1 past the last, -2 meaning the next index gives an engine dynamic array
   of objects (+4 items, +8 count)): its morph targets first (index 0 the word at 0x01042b08, -2, index 1
   the list +0xc4; JSR-184 1.1, MorphingMesh.getMorphTarget), then the Mesh part, written inline as
   swvMesh_Reference has it (from the word template at 0x01042b10 ({0, -2, 0, -2, 0}, copied by
   swv_memcpy_word_aligned): its VertexBuffer (+0x88), -2 and the list at +0x8c (GUESS: its IndexBuffers),
   -2 and the list at +0x9c (GUESS: its Appearances)), for indices 2 - 6, then swvObject3D_Reference(index
   - 7). Evidence: 0x01011d54 - 0x01011dd4 (`add r0, pc, r0` = 0x01042b08 / `ldr r0, [r0]`, `add r0, r4,
   #0xc4`, `cmp r1, #2` / `ldrlt`, `sub r5, r1, #2`, `add r1, pc, r1` = 0x01042b10 / `bl 0x01000188`, `cmp
   r5, #5` / `ldrlt`, `sub r1, r5, #5` / `bl 0x01011bfc`). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases, the same. */
int32 MorphingMesh::reference(int32 index) const
{
  int32 targets[2];
  int32 own[5];
  int32 reference;

  targets[0] = MESH_REFERENCE_TEMPLATE[0];
  targets[1] = (int32)(&field_c4);
  if (index < 2)
    reference = targets[index];
  else {
    index -= 2;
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

/* ==== 0x01012384  (file offset 0x12384)  swvMorphingMesh_IsAnimatable ================================ */
/* GUESS: name. A MorphingMesh's IsAnimatable(property), its engine vtable +0x20
   (swvObject3D_AddAnimationTrackValue, JSR-184 1.1, Object3D.addAnimationTrack, asks it): 1 for the
   properties it adds, SWV_ANIMATED_MORPHINGMESH (MORPH_WEIGHTS), else its base class's answer,
   swvNode_IsAnimatable (1 when that is not 0). The bit is 1 << (property - 0xff), a register shift: 0 from
   32 up. The mask is the properties JSR-184 1.1, AnimationTrack's fields give MorphingMesh. Evidence:
   0x01012384 - 0x010123ac (`sub r2, r1, #0xff` / `mov r2, r3, lsl r2`, `tst r2, #0x800`, `bl` the base at
   0x0101239c with r0 and r1 as they came; Ghidra had dropped them). */
int32 MorphingMesh::isAnimatable(int32 property) const
{
  uint32 shift = ((uint32)property - 0xff) & 0xff;
  int32 animatable;

  if (shift < 32 && ((uint32)1 << shift & SWV_ANIMATED_MORPHINGMESH) != 0)
    animatable = 1;
  else
    animatable = Node::isAnimatable(property) != 0;
  return animatable;
}

/* ==== 0x0101EAFC  (file offset 0x1EAFC)  swvM3G_ReadMorphingMesh ===================================== */
/* GUESS: name. M3G file format section 11.17, MorphingMesh (ObjectType 15): reads the record into the
   native MorphingMesh mesh: the Mesh part (swvM3G_ReadMesh), morphTargetCount (swvM3G_ReadCount with 8
   bytes an element), the morph-target array (+0xc4, its data +0xc8) sized (swvArray_SetCount) and, for a
   count above 0, zeroed (thunk_swv_memset), the weight array (+0xd4, its data +0xd8;
   swvMorphingMesh_Weights) sized; then each target's morphTarget (a VertexBuffer,
   swvM3G_ReadObjectReference with 21; error -1202, the file is bad, for none), kept by swv_AssignReference
   (a reference assignment on the interface pointers, +4), and its initialWeight (Float32,
   swvM3G_ReadFloat32). The class's M3G reader: slot +0x4 of its engine vtable 0x010021C4 (constructor
   swvMorphingMesh_Construct on the Mesh constructor swvMesh_Construct, made by swvMorphingMesh_New through
   the factory swvFactory_New), called by swvM3GReader_ReadObject for each record of the type. A routine
   Ghidra has no function for, reached only through that vtable, written from its disassembly (0x0101eafc -
   0x0101ebc0). Evidence: `cmp r6, #0` / `lslgt r2, r6, #2` / `blgt 0x01039df0` (the weight array sized
   either way); the `blt` loop loading the target before swvM3G_ReadObjectReference and reloading +0xc8 /
   +0xd8 after the calls. */
void MorphingMesh::read(M3GRecord *stream)
{
  uint8 *old;
  Node *target;
  int32 count;
  int32 i;

  Mesh::read(stream);
  count = stream->readCount(8);
  field_c4.setCount(count);
  if (count > 0)
    memset(field_c4.items, 0, (uint32)count << 2);
  field_d4.setCount(count);
  for (i = 0; i < count; i++) {
    old = (uint8 *)((((VertexBuffer * *)field_c4.items))[i]);
    target = static_cast<Node *>((stream->readObjectReference(0x15)));
    target = static_cast<Node *>(swv::assignReference((RootInterface *)(old != NULL ? old + 4 : NULL), target));
    (((VertexBuffer * *)field_c4.items))[i] = (VertexBuffer *)target;
    if (target == NULL)
      swv::throwError(SWVE_BAD_FILE);
    ((float *)field_d4.items)[i] = stream->readFloat32();
  }
}

/* ==== 0x01021F28  (file offset 0x21F28)  swvMorphingMesh_BlendDefaultColor =========================== */
/* GUESS: name. Blends the MorphingMesh's default colour (JSR-184 1.1, VertexBuffer.setDefaultColor;
   MorphingMesh: the base blended with the targets by the weights) into its morphed VertexBuffer (+0xb0's
   +0x20): each of the four bytes of the base buffer's (+0x88's +0x20) plus, for each morph target (+0xc8,
   +0xcc of them) whose weight (+0xd8's floats) is not 0 (swv_fcmp_a), (target byte - base byte) times the
   weight (swv_fflt, swv_fmul, swv_ffix, truncated), then clamped to 0 .. 255. Its caller is
   swvMorphingMesh_MorphedBuffer. Returns nothing. Evidence: 0x01021f28 - 0x010220ac (`ldr r0, [r0, #0x88]`
   / `ldr r0, [r0, #0x20]`, the four `ldrb` / `str`, `ldr r0, [r6, #0xd8]` / `bl 0x0103f428` / `beq`, `ldr
   r0, [r6, #0xc8]` / `ldr r0, [r0, #0x20]`, the loop `ldrb` / `sub r0, r1, r0` / `bl 0x0103f500` / `bl
   0x0103f604` / `bl 0x0103f490` / `add`, `ldr r0, [r6, #0xcc]` / `bgt`, the four `movlt r0, #0` / `movgt
   r0, #0xff` / `strb`, `ldr r0, [r6, #0xb0]` / `str r1, [r0, #0x20]`). Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void MorphingMesh::blendDefaultColor()
{
  uint32 base = vertexBuffer->defaultColor;
  uint32 target;
  float weight;
  uint32 colour;
  int32 channel[4];
  int32 value;
  int32 i;
  int32 j;

  for (j = 0; j < 4; j++)
    channel[j] = (int32)(base >> j * 8 & 0xff);
  for (i = 0; i < field_c4.count; i++) {
    weight = ((float *)field_d4.items)[i];
    if (!(weight == 0)) {
      target = (((VertexBuffer * *)field_c4.items))[i]->defaultColor;
      for (j = 0; j < 4; j++)
        channel[j] += static_cast<int32>(((float)((int32)(target >> j * 8 & 0xff) - (int32)(base >> j * 8 & 0xff)) * weight));
    }
  }
  colour = 0;
  for (j = 0; j < 4; j++) {
    value = channel[j] < 0 ? 0 : channel[j] > 0xff ? 0xff : channel[j];
    colour |= (uint32)value << j * 8;
  }
  field_b0->defaultColor = colour;
}

/* ==== 0x010225DC  (file offset 0x225DC)  swvMorphingMesh_SetAnimatedValue ============================ */
/* A routine Ghidra had no function for (ghidra_scripts/CreateHandWrittenFunctions.java creates it),
   reached through slot +0x1c of the MorphingMesh's first engine vtable, 0x010021C4; written from its
   disassembly (0x010225dc - 0x010225fc). GUESS: name. The MorphingMesh's SetAnimatedValue (as
   swvObject3D_SetAnimatedValue): any property but MORPH_WEIGHTS 0x10a to the Node's
   (swvNode_SetAnimatedValue); then +0xac set, for every property (GUESS: the morphed vertices to be made
   again). The weights themselves are not stored here (swvObject3D_AnimateValue treats MORPH_WEIGHTS
   apart). Evidence: `subs ip, ip, #0xa` / `blne 0x0102277c`, `mov r0, #1` / `str r0, [r4, #0xac]`. */
void MorphingMesh::setAnimated(int32 property, int32 components, const float *valuesFloats)
{
  Vec3 *values = (Vec3 *)valuesFloats;
  if (property != 0x10a)
    Node::setAnimated(property, components, (const float *)valuesFloats);
  field_ac = 1;
}

/* ==== 0x01023C90  (file offset 0x23C90)  swvMorphingMesh_SetWeightsValue ============================= */
/* GUESS: name. The native side of MorphingMesh.setWeights (JSR-184 1.1): error -1301
   (IllegalArgumentException) when count is less than the morph target count (+0xcc), then each target's
   weight checked by swv_CheckFloat (-1001 for a denormal, an infinity or a NaN) and stored (+0xd8
   items), and the morphed vertices marked stale (+0xac = 1). Called by swvMorphingMesh_SetWeights.
   Evidence: 0x01023c90 - 0x01023cdc (`ldr r6, [r0, #0xcc]` / `cmp r1, r6` / `bllt swv_Throw`, `bl
   swv_CheckFloat` / `ldr r1, [r5, #0xd8]` / `str r0, [r1]`, `mov r0, #1` / `str r0, [r5, #0xac]`). */
void MorphingMesh::setWeights(int32 count, const float *weights)
{
  int32 targets = field_c4.count;
  int32 i;

  if (count < targets)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  for (i = 0; i < targets; i++)
    ((float *)field_d4.items)[i] = swv::checkFloat(weights[i]);
  field_ac = 1;
}

/* ==== 0x01026168  (file offset 0x26168)  swvMorphingMesh_GetType ===================================== */
/* A routine Ghidra has no function for, reached only through the this-adjusting thunk at 0x01002204 (`sub
   r0, r0, #4` / `b`), slot +0x4 of the MorphingMesh's second engine vtable 0x010021CC (the object's +4;
   its first, 0x010021C4: the destructor swvMorphingMesh_Destroy, slot +0x4 swvM3G_ReadMorphingMesh; the
   tables stored by swvMorphingMesh_Construct); written from its disassembly (0x01026168 - 0x0102616c).
   GUESS: name. The MorphingMesh's getType: returns 15 (SWVT_MORPHINGMESH, SwerveObjectType; the M3G
   ObjectType of the class, M3G file format section 12). object is not read. Evidence: `mov r0, #0xf` / `bx
   lr`. */
int32 MorphingMesh::getType() const
{
  return SWVT_MORPHINGMESH;
}

/* ==== 0x010287CC  (file offset 0x287CC)  swvMorphingMesh_Construct =================================== */
/* GUESS: name. The MorphingMesh constructor (swv_types.h, Mesh): the Mesh part (swvMesh_Construct; Ghidra
   had dropped its argument), the tables 0x010021C4 at +0 and 8 bytes on at +4; the morphed buffer due
   (+0xac 1), no morphed VertexBuffer (+0xb0 NULL); three engine arrays (swvArray_Construct, then each its
   own table): the work buffer (+0xb4, 0x01001EE8), the morph targets (+0xc4, 0x01002584) and their weights
   (+0xd4, 0x01001ED4). Evidence: 0x010287cc - 0x01028848 (`mov r4, r0` / `bl 0x01029304`, the literal
   0x0102884c, `mov r0, #1` / `str r0, [r4, #0xac]`, `str r0, [r4, #0xb0]`, three `mov r0, r5` / `bl
   0x01027cb4` / the literal / `str r0, [r5]`, `mov r0, r4`). Returns the object (r0; the callers do not
   read it). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with
   the others of its round, the same. */
MorphingMesh::MorphingMesh()
{
  field_ac = 1;
  field_b0 = 0;
}

/* ==== 0x0102A5B8  (file offset 0x2A5B8)  swvMorphingMesh_Destroy ===================================== */
/* GUESS: name. A routine Ghidra has no function for, and which swv21brew.c lacked until now
   (CreateHandWrittenFunctions.java makes it), slot +0x0 of the engine vtable 0x010021C4: the
   MorphingMesh's destructor (swv_types.h, Mesh; constructor swvMorphingMesh_Construct). Its two tables
   stored again; the morphed VertexBuffer (+0xb0) released (swv_NativeRelease on its +4) when set, then
   each morph target (+0xc8, count +0xcc, reloaded each time); its three arrays torn down inline
   (helper_free on the items and, when the count is -1, on the new buffer), each ending with the root table
   0x0100203C: the weights (+0xd4, a word array, vtable 0x01001ED4), the targets (+0xc4, vtable 0x01002584,
   swvMorphTargetArray_Destroy's body) and the work buffer (+0xb4, vtable 0x01001EE8, swvIntArray_Destroy's
   body); then the Mesh part (swvMesh_Destroy, 0) and, when deleting is set, the mesh freed (helper_free's
   second entry, 0x0102990c; a tail jump at 0x0102a6bc). Evidence: 0x0102a5b8 - 0x0102a6c0 (`str r0, [r4]`
   / `str r0, [r4, #4]`, `ldr r0, [r4, #0xb0]` / `blne 0x01019f28`, the loop on +0xc8 / +0xcc, `str r0,
   [r4, #0xd4]`, `str r0, [r4, #0xc4]`, `str r0, [r4, #0xb4]`, each with `bl 0x01029908` / `bleq
   0x01029908` and `str r6, [r5]`, `bl 0x0102c0bc`, `cmp r7, #0` / `bne 0x0102990c`; the literals
   0x0102a6c4 - 0x0102a6d4). Verified against the binary under emulation (unicorn, callees stubbed): 3,000
   cases with the other nine, the same. */
MorphingMesh::~MorphingMesh()
{
  VertexBuffer *morphed;
  uint8 *target;
  int32 i;

  morphed = field_b0;
  if (morphed != NULL)
    swv_NativeRelease(static_cast<RootInterface *>(morphed));
  for (i = 0; i < field_c4.count; i++) {
    target = (uint8 *)((((VertexBuffer * *)field_c4.items))[i]);
    if (target != NULL)
      swv_NativeRelease((RootInterface *)(target + 4));
  }
}

/* ==== 0x01034260  (file offset 0x34260)  swvMorphingMesh_GetMorphTarget ============================== */
/* GUESS: name. ISwerveObject slot 53 (+0xd4) of MorphingMesh (JSR-184 1.1,
   MorphingMesh.getMorphTarget): in an error frame, error -1101 (IndexOutOfBoundsException) unless 0 <=
   index < the native object's morph target count (+0xcc); the index-th morph target (+0xc8 items; its
   +4 part, NULL kept) wrapped as a BREW object in *ppo (swv_WrapObject). Returns its result, or on an
   error the error's result code (swv_ErrorToResult). Evidence: 0x01034260 - 0x010342e8 (`cmp r4, #0` /
   `ldrge r0, [r5, #0xcc]` / `cmpge r0, r4` / `ldrle` / `blle swv_Throw`, `ldr r0, [r5, #0xc8]`, `addne
   r0, r0, #4`, `bl swv_WrapObject`). */
int32 api::MorphingMesh_GetMorphTarget(ISwerveObject *po, int32 index, ISwerveObject **ppo)
{
  int32 result;
  MorphingMesh *mesh;
  RootInterface *target;
  ErrorFrame frame;

  result = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    mesh = static_cast<MorphingMesh *>((RootInterface *)po->pNative);
    if (index < 0 || mesh->field_c4.count <= index)
      swv::throwError(SWVE_INDEX_OUT_OF_BOUNDS);
    target = (RootInterface *)((((VertexBuffer * *)mesh->field_c4.items))[index]);
    result = swv_WrapObject(target, ppo);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x010342F0  (file offset 0x342F0)  swvMorphingMesh_GetMorphTargetCount ========================= */
/* GUESS: name. ISwerveObject slot 52 (+0xd0) of MorphingMesh (JSR-184 1.1,
   MorphingMesh.getMorphTargetCount): *pCount = the native object's (po->pNative, less 4 when not NULL)
   morph target count (+0xcc). Evidence: 0x010342f0 - 0x01034304 (`ldr r0, [r0, #0xcc]` / `str r0,
   [r1]`). */
void api::MorphingMesh_GetMorphTargetCount(ISwerveObject *po, int32 *pCount)
{
  MorphingMesh *mesh = static_cast<MorphingMesh *>((RootInterface *)po->pNative);
  *pCount = mesh->field_c4.count;
}

/* ==== 0x01034308  (file offset 0x34308)  swvMorphingMesh_GetWeights ================================== */
/* GUESS: name. ISwerveObject slot 54 (+0xd8) of MorphingMesh (JSR-184 1.1, MorphingMesh.getWeights): in
   an error frame, error -1302 (NullPointerException) for a NULL weights array, then
   swvMorphingMesh_GetWeightsValue(native object, count, weights) (error -1301 when count is less than
   the morph target count). Returns 0, or on an error its result code (swv_ErrorToResult). Evidence:
   0x01034308 - 0x0103437c (`cmp r4, #0` / `ldreq r0` / `bleq swv_Throw`, `mov r2, r4` / `mov r1, r7` /
   `bl 0x0101191c`). */
int32 api::MorphingMesh_GetWeights(ISwerveObject *po, int32 count, uint32 *weights)
{
  int32 result = 0;
  int32 error;
  MorphingMesh *mesh;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    mesh = static_cast<MorphingMesh *>((RootInterface *)po->pNative);
    if (weights == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    mesh->getWeights(count, weights);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x010343F4  (file offset 0x343F4)  swvMorphingMesh_Init ======================================== */
/* GUESS: name. ISwerveObject slot 50 (+0xc8) of MorphingMesh (JSR-184 1.1, MorphingMesh(VertexBuffer,
   VertexBuffer[], IndexBuffer[], Appearance[]): the constructor's arguments): as swvMesh_Init with a third
   engine array first: in an error frame, the base vertex buffer's native object (error -1302 when NULL),
   then the morph targets' (class vtable 0x01002584), the index buffers' (0x0100255C) and the appearances'
   (0x0100252C) native objects in engine arrays (swv_New_2(0x10), swvArray_Construct, pushed on the cleanup
   stack, swvArray_SetCount; error -1302 when the targets' or the index buffers' array has no items),
   handed with their counts to swvMorphingMesh_InitValue on the native mesh; the appearance and index
   arrays popped and destroyed (engine slot 0 with 1), the targets' array through
   swvCleanupHolder_Destroy(&array, 0) (pop, destroy, clear). Returns 0, or on an error its result code
   (swv_ErrorToResult). Evidence: 0x010343f4 - 0x010346a8 (`bleq swv_Throw` three times, the three `bl
   swv_New_2` / `bl swvArray_Construct` / `bl swvCleanupStack_Push` / `bl swvArray_SetCount` and loops,
   `str r8, [sp, #0x14]`, `bl swvMorphingMesh_InitValue` with eight arguments, the two `bl
   swvCleanupStack_Pop` / `blxne r2`, `add r0, sp, #0x14` / `bl swvCleanupHolder_Destroy`). */
int32 api::MorphingMesh_Init(ISwerveObject *po, ISwerveObject *vertexBuffer, uint32 targetCount, ISwerveObject *const *targets, uint32 submeshCount, ISwerveObject *const *indexBuffers, uint32 appearanceCount, ISwerveObject *const *appearances)
{
  int32 result = 0;
  int32 error;
  uint32 i;
  VertexBuffer *buffer;
  uint8 *native;
  MorphingMesh *mesh;
  CleanupHolder<MorphTargetArray> targetArray;
  IndexBufferArray *indexArray;
  AppearanceArray *appearanceArray;
  VertexBuffer**targetItems;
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
    targetArray = new MorphTargetArray;
    if (targetArray != NULL)
      swv::cleanupStack()->push(targetArray);
    targetArray->setCount((int)targetCount);
    targetItems = ((VertexBuffer * *)targetArray->items);
    for (i = 0; i < targetCount; i++) {
      native = NULL;
      if (targets[i] != NULL)
        native = (uint8 *)targets[i]->pNative;
      if (native != NULL)
        native -= 4;
      (((VertexBuffer * *)targetArray->items))[i] = (VertexBuffer *)native;
    }
    if (targetItems == NULL)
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
    mesh = static_cast<MorphingMesh *>((RootInterface *)po->pNative);
    mesh->init(buffer, (int32)targetCount, (uint8 **)targetItems, (int32)submeshCount, (uint8 **)indexItems, (int32)appearanceCount, (uint8 **)appearanceItems);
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
    targetArray.destroy();
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x010346BC  (file offset 0x346BC)  swvMorphingMesh_InitSingle ================================== */
/* GUESS: name. ISwerveObject slot 51 (+0xcc) of MorphingMesh (JSR-184 1.1, MorphingMesh(VertexBuffer,
   VertexBuffer[], IndexBuffer, Appearance): the one-submesh constructor's arguments): in an error frame,
   the base vertex buffer's native object (error -1302 when NULL), the morph targets' native objects in an
   engine array (swv_New_2(0x10), swvArray_Construct, class vtable 0x01002584, pushed on the cleanup stack,
   swvArray_SetCount; error -1302 when it has no items), the index buffer's native object (error -1302 when
   NULL) and the appearance's (may be NULL) handed to swvMorphingMesh_InitSingleValue on the native mesh;
   the array released through swvCleanupHolder_Destroy(&array, 0). Returns 0, or on an error its result
   code (swv_ErrorToResult). Evidence: 0x010346bc - 0x01034828 (`moveq r0, fp` / `bleq swv_Throw` three
   times, `bl swv_New_2` / `bl swvArray_Construct` / `str r4, [sp, #8]` / `bl swvCleanupStack_Push` / `bl
   swvArray_SetCount` and the loop, `bl 0x01008184` with six arguments, `add r0, sp, #8` / `bl
   swvCleanupHolder_Destroy`). */
int32 api::MorphingMesh_InitSingle(ISwerveObject *po, ISwerveObject *vertexBuffer, uint32 targetCount, ISwerveObject *const *targets, ISwerveObject *indexBuffer, ISwerveObject *appearance)
{
  int32 result = 0;
  int32 error;
  uint32 i;
  VertexBuffer *buffer;
  uint8 *native;
  IndexBuffer *indices;
  Appearance *look;
  MorphingMesh *mesh;
  CleanupHolder<MorphTargetArray> targetArray;
  VertexBuffer**targetItems;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    buffer = NULL;
    if (vertexBuffer != NULL)
      buffer = static_cast<VertexBuffer *>((RootInterface *)vertexBuffer->pNative);
    if (buffer == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    targetArray = new MorphTargetArray;
    if (targetArray != NULL)
      swv::cleanupStack()->push(targetArray);
    targetArray->setCount((int)targetCount);
    targetItems = ((VertexBuffer * *)targetArray->items);
    for (i = 0; i < targetCount; i++) {
      native = NULL;
      if (targets[i] != NULL)
        native = (uint8 *)targets[i]->pNative;
      if (native != NULL)
        native -= 4;
      (((VertexBuffer * *)targetArray->items))[i] = (VertexBuffer *)native;
    }
    if (targetItems == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    indices = NULL;
    if (indexBuffer != NULL)
      indices = static_cast<IndexBuffer *>((RootInterface *)indexBuffer->pNative);
    if (indices == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    look = NULL;
    if (appearance != NULL)
      look = static_cast<Appearance *>((RootInterface *)appearance->pNative);
    mesh = static_cast<MorphingMesh *>((RootInterface *)po->pNative);
    mesh->initSingle(buffer, targetCount, (uint8 **)targetItems, indices, look);
    targetArray.destroy();
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01034834  (file offset 0x34834)  swvMorphingMesh_SetWeights ================================== */
/* GUESS: name. ISwerveObject slot 55 (+0xdc) of MorphingMesh (JSR-184 1.1, MorphingMesh.setWeights): in
   an error frame, error -1302 (NullPointerException) for a NULL weights array, then
   swvMorphingMesh_SetWeightsValue(native object, count, weights). Returns 0, or on an error its result
   code (swv_ErrorToResult). Evidence: 0x01034834 - 0x010348a8 (`cmp r4, #0` / `ldreq r0` / `bleq
   swv_Throw`, `mov r2, r4` / `mov r1, r7` / `bl 0x01023c90`). */
int32 api::MorphingMesh_SetWeights(ISwerveObject *po, int32 count, const float *weights)
{
  int32 result = 0;
  int32 error;
  MorphingMesh *mesh;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    mesh = static_cast<MorphingMesh *>((RootInterface *)po->pNative);
    if (weights == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    mesh->setWeights(count, weights);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

}   /* namespace swv */
