/* vertex_buffer.cpp - VertexBuffer */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01006A10  (file offset 0x06A10)  swvVertexBuffer_CopyFrom ==================================== */
/* GUESS: name. Makes a VertexBuffer a copy of source (JSR-184 1.1, Object3D.duplicate, the VertexBuffer
   part): the Object3D part (swvObject3D_CopyFrom), the vertex count (+0x1c) and default colour (+0x20),
   the vertex arrays taken by reference (swv_AssignReference on the +4 parts, which releases the copy's old
   ones; shared with source as the spec's duplicate has them): positions (+0x24), normals (+0x28), colours
   (+0x2c); then for the two texture units, in one loop, the texture coordinates (+0x30, +0x34), their bias
   (3 floats, swv_Vec3Copy at +0x58 + unit * 0xc) and scale (+0x70, +0x74); last the positions' bias and
   scale (+0x38 .. +0x44) and the normals' (+0x48 .. +0x54). Returns buffer. Called by the VertexBuffer
   duplicate (swvVertexBuffer_Clone). Evidence: 0x01006a10 - 0x01006b34 (`bl 0x01006518`, the +0x1c / +0x20
   copies, three `bl 0x01004848` blocks for +0x24 .. +0x2c, the loop: `bl 0x01004848` / `str r0, [r7,
   #0x30]`, `add r0, r6, r6, lsl #1` / `add #0x58` / `bl 0x010279d0`, `ldr r0, [r8, #0x70]` / `str r0, [r7,
   #0x70]`, `cmp r6, #2`; `bl 0x010279d0` on +0x38 and +0x48 with the +0x44 and +0x54 copies, `mov r0,
   r4`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
VertexBuffer *VertexBuffer::copyFrom(VertexBuffer *source)
{
  VertexArray *old;
  VertexArray *object;
  VertexArray *kept;
  int32 unit;

  Object3D::copyFrom(source);
  vertexCount = source->vertexCount;
  defaultColor = source->defaultColor;
  /* the positions */
  old = positions;
  object = source->positions;
  kept = static_cast<VertexArray *>(swv::assignReference(old, object));
  positions = kept;
  /* the normals */
  old = normals;
  object = source->normals;
  kept = static_cast<VertexArray *>(swv::assignReference(old, object));
  normals = kept;
  /* the colours */
  old = colours;
  object = source->colours;
  kept = static_cast<VertexArray *>(swv::assignReference(old, object));
  colours = kept;
  for (unit = 0; unit < 2; unit++) {
    /* the texture coordinates of the unit, their bias and scale */
    old = (VertexArray *)((uint8 *)texCoords[unit]);
    object = (VertexArray *)(((uint8 **)(source->texCoords))[unit]);
    kept = static_cast<VertexArray *>(swv::assignReference(old, object));
    texCoords[unit] = kept;
    swv::vec3Copy((Vec3 *)(&textureCoordinatesBias[0] + unit * 3), (const Vec3 *)(&source->textureCoordinatesBias[0] + unit * 3));
    ((uint32 *)((uint8 *)this + 0x70))[unit] = ((const uint32 *)((uint8 *)source + 0x70))[unit];
  }
  swv::vec3Copy((Vec3 *)(&positionsBias), (const Vec3 *)(&source->positionsBias));
  field_44 = source->field_44;
  swv::vec3Copy(&normalsBiasAnd, &source->normalsBiasAnd);
  field_54 = source->field_54;
  return this;
}

/* ==== 0x010075C4  (file offset 0x075C4)  swvVertexBuffer_Clone ======================================= */
/* GUESS: name. The VertexBuffer's duplicate (JSR-184 1.1, Object3D.duplicate), slot +0x10 of its engine
   vtable 0x01002210: a new VertexBuffer (swv_New_2(0x78), swvVertexBuffer_Construct) held on the cleanup
   stack while swvVertexBuffer_CopyFrom fills it; then taken off (swvCleanupStack_Pop) and returned. Ghidra
   had given it three phantom parameters. Evidence: 0x010075c4 - 0x01007620 (`mov r0, #0x78` / `bl
   0x0102cbe0`, `blne 0x01028898`, `bl 0x0100f8e8` / `bl 0x0101807c`, `bl 0x01006a10`, `bl 0x0100f8e8` /
   `bl 0x0101715c`, `mov r0, r4`). Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases, the same. */
Object3D *VertexBuffer::clone()
{
  VertexBuffer *copy = (VertexBuffer *)(operator new(0x78));

  if (copy != NULL)
    new (copy) VertexBuffer();
  if (copy != NULL)
    swv::cleanupStack()->push(copy);
  copy->copyFrom(this);
  if (copy != NULL)
    swv::cleanupStack()->pop(copy);
  return copy;
}

/* ==== 0x0100E948  (file offset 0x0E948)  swvVertexBuffer_New ========================================= */
/* GUESS: name. The type factory's routine for type 21, the VertexBuffer (swvFactoryTable_RegisterTypes
   registers it; swvFactory_New(21) jumps to it): a native VertexBuffer, swv_New_2(0x78) (r1 set to 0,
   which swv_New_2 does not read) and, when that is not NULL, its constructor swvVertexBuffer_Construct;
   returns it. Ghidra had typed it int. Evidence: 0x0100e948 - 0x0100e968 (`mov r1, #0` / `mov r0, #0x78` /
   `bl 0x0102cbe0`, `movs r4, r0` / `movne r0, r4` / `blne 0x01028898`, `mov r0, r4`). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,600 cases with the others of its round, the same.
   */
VertexBuffer *VertexBuffer::create()
{
  VertexBuffer *object = (VertexBuffer *)(operator new(0x78));

  if (object != NULL)
    new (object) VertexBuffer();
  return object;
}

/* ==== 0x010100F0  (file offset 0x100F0)  swvVertexBuffer_GetPositionsValue =========================== */
/* JSR-184 1.1, VertexBuffer.getPositions(scaleBias) on the VertexBuffer buffer: error -1301
   (IllegalArgumentException; swv_Throw, which does not return) for a scaleBias of fewer than 4 floats
   (length); with positions (+0x24) and a scaleBias, scaleBias = the scale (+0x44) then the 3 bias floats
   (+0x38 .. +0x40); the positions (NULL: none) returned. Only swvVertexBuffer_GetPositions (slot 25) calls
   it. Evidence: 0x010100f0 - 0x01010140 (`cmp r2, #0x0` / `cmpne r1, #0x4` / `bllt`, `cmpne r5, #0x0` /
   `beq`, the four `ldr` / `str`, `ldr r0, [r4, #0x24]`). */
VertexArray *VertexBuffer::getPositions(int32 length, float *scaleBias) const
{
  VertexArray *thePositions;

  if (scaleBias != NULL && length < 4)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  if (positions != NULL && scaleBias != NULL) {
    scaleBias[0] = field_44;
    scaleBias[1] = positionsBias;
    scaleBias[2] = field_3c;
    scaleBias[3] = field_40;
  }
  thePositions = positions;
  return thePositions;
}

/* ==== 0x01010828  (file offset 0x10828)  swvVertexBuffer_GetTexCoordsValue =========================== */
/* JSR-184 1.1, VertexBuffer.getTexCoords(index, scaleBias) on the VertexBuffer buffer: error -1101
   (IndexOutOfBoundsException) for a unit index above 1 (an unsigned compare: a negative one too); with a
   scaleBias, -1301 (IllegalArgumentException) for fewer floats (length) than the unit's components + 1;
   with the unit's array (+0x30 + 4 * index) and a scaleBias, scaleBias = the scale (+0x70 + 4 * index)
   then the bias (+0x58 + 0xc * index: 2 floats, the third only for 3 components); the array (NULL: none)
   returned. Without an array the check is skipped for a length of 3 or more; below 3 the binary reads the
   components from address 0x20 (from the NULL array), kept here. Only swvVertexBuffer_GetTexCoords (slot
   27) calls it. Evidence: 0x01010828 - 0x010108c8 (`cmp r1, #0x2` / `blcs`, `cmp r6, #0x0` / `beq`, `cmp
   r0, #0x0` / `bne`, `cmp r8, #0x3` / `bge` 0x010108c4, `ldr r0, [r0, #0x20]` / `add r0, r0, #0x1` / `cmp
   r0, r8` / `blgt`, `ldr r2, [r1, #0x58]!`, `cmp r0, #0x2` / `ldrgt` / `strgt`). */
uint8 *VertexBuffer::getTexCoords(const VertexBuffer *buffer, uint32 index, int32 length, uint32 *scaleBias)
{
  const uint8 *unit = (uint8 *)buffer + index * 4;
  const uint8 *bias = (uint8 *)buffer + index * 0xc;
  uint8 *theTexCoords;

  if (index > 1)
    swv::throwError(SWVE_INDEX_OUT_OF_BOUNDS);
  if (scaleBias != NULL && (*(uint8 **)(unit + 0x30) != NULL || length < 3) &&
      *(const int32 *)(*(uint8 **)(unit + 0x30) + 0x20) + 1 > length)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  theTexCoords = *(uint8 **)(unit + 0x30);
  if (theTexCoords != NULL && scaleBias != NULL) {
    scaleBias[0] = *(const uint32 *)(unit + 0x70);
    scaleBias[1] = *(const uint32 *)(bias + 0x58);
    scaleBias[2] = *(const uint32 *)(bias + 0x5c);
    if (*(const int32 *)(theTexCoords + 0x20) > 2)
      scaleBias[3] = *(const uint32 *)(bias + 0x60);
  }
  return theTexCoords;
}

/* ==== 0x01010F60  (file offset 0x10F60)  swvVertexBuffer_Array ======================================= */
/* GUESS: name. One of a native VertexBuffer's arrays (VertexArrays, swvVertexArray_GetComponent's object;
   NULL when it has none), by attribute: 0 the positions (+0x24), 1 the colours (+0x2c), 2 the normals
   (+0x28), 3 and up the texture coordinates of unit attribute - 3 (+0x30, +0x34). There is no range check.
   Evidence: 0x01010f60 - 0x01010f8c (`cmp r1, #0` / `ldreq r0, [r0, #0x24]` / `bxeq lr`, then #1 / +0x2c,
   #2 / +0x28, else `sub r1, r1, #3` / `add r0, r0, r1, lsl #2` / `ldr r0, [r0, #0x30]`); the fields from
   the BREW-facing slots (swvVertexBuffer_GetNormals +0x28, GetColors +0x2c) and the setters' rules
   (swvVertexBuffer_SetNormalsValue normals, swvVertexBuffer_SetColorsValue colours). Only the MorphingMesh
   blend swvMorphingMesh_BlendAttribute calls it. */
VertexArray *VertexBuffer::array(int32 attribute) const
{
  VertexArray *array;

  if (attribute == 0)
    array = positions;
  else if (attribute == 1)
    array = colours;
  else if (attribute == 2)
    array = normals;
  else
    array = texCoords[attribute - 3];
  return array;
}

/* ==== 0x01011DE0  (file offset 0x11DE0)  swvVertexBuffer_Reference =================================== */
/* GUESS: name. A VertexBuffer's reference(index) (engine vtable +0x18, walked by swvObject3D_References /
   swvObject3D_AnimateReferences: -1 past the last, -2 meaning the next index gives an engine dynamic array
   of objects (+4 items, +8 count)): its positions, normals, colours and two texture coordinate
   VertexArrays (+0x24 .. +0x34; JSR-184 1.1, VertexBuffer) in a zeroed stack array (rt_memclr_w) for
   indices 0 - 4, then swvObject3D_Reference(index - 5). Evidence: 0x01011de0 - 0x01011e40 (`mov r1, #0x14`
   / `bl 0x01000130`, the five `ldr` / `str`, `cmp r5, #5` / `ldrlt r0, [sp, r5, lsl #2]`, `sub r1, r5, #5`
   / `bl 0x01011bfc`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000
   cases, the same. */
int32 VertexBuffer::reference(int32 index) const
{
  int32 own[5];
  int32 reference;
  int32 k;

  memset(own, 0, 0x14);
  for (k = 0; k < 5; k++)
    own[k] = ((const int32 *)&positions)[k];
  if (index < 5)
    reference = own[index];
  else
    reference = Object3D::reference(index - 5);
  return reference;
}

/* ==== 0x010123B0  (file offset 0x123B0)  swvVertexBuffer_IsAnimatable ================================ */
/* GUESS: name. A VertexBuffer's IsAnimatable(property), its engine vtable +0x20
   (swvObject3D_AddAnimationTrackValue, JSR-184 1.1, Object3D.addAnimationTrack, asks it): 1 for the
   properties it adds, SWV_ANIMATED_VERTEXBUFFER (ALPHA, COLOR), else its base class's answer,
   swvObject3D_IsAnimatable (1 when that is not 0). The bit is 1 << (property - 0xff), a register shift: 0
   from 32 up. The mask is the properties JSR-184 1.1, AnimationTrack's fields give VertexBuffer. Evidence:
   0x010123b0 - 0x010123d8 (`sub r2, r1, #0xff` / `mov r2, r3, lsl r2`, `tst r2, #0x0a`, `bl` the base at
   0x010123c8 with r0 and r1 as they came; Ghidra had dropped them). */
int32 VertexBuffer::isAnimatable(int32 property) const
{
  uint32 shift = ((uint32)property - 0xff) & 0xff;
  int32 animatable;

  if (shift < 32 && ((uint32)1 << shift & SWV_ANIMATED_VERTEXBUFFER) != 0)
    animatable = 1;
  else
    animatable = Object3D::isAnimatable(property) != 0;
  return animatable;
}

/* ==== 0x01013B34  (file offset 0x13B34)  swvVertexBuffer_HasOnlyArray ================================ */
/* GUESS: name. Whether the VertexBuffer buffer has no vertex array but, at most, array: its five (+0x24
   the positions, +0x28 the normals, +0x2c the colours, +0x30 / +0x34 the texture coordinates) counted, 1
   when there are none, or one and it is array; else 0. swvVertexBuffer_SetArray, the array setter, asks it
   with the slot's current array: when other arrays are there, the new one must have the buffer's vertex
   count. Evidence: 0x01013b34 - 0x01013bb0 (`ldr r3, [r0, #0x24]` .. `#0x2c` and the loop over +0x30 /
   +0x34 (`cmp r3, #2`), each `movne r12` (the last found) / `addne r2, r2, #1`, then `cmp r2, #0` / `beq`
   1, `cmp r2, #1` / `cmpeq r12, r1`, `movne r0, #0`). */
int32 VertexBuffer::hasOnlyArray(const VertexArray *array) const
{
  const VertexArray *last = NULL;
  int32 count = 0;
  int32 i;
  int32 only;

  for (i = 0; i < 5; i++) {
    const VertexArray *each = (VertexArray *)(*(const uint8 **)((uint8 *)&positions + i * 4));

    if (each != NULL) {
      last = each;
      count++;
    }
  }
  only = count == 0 || (count == 1 && last == array);
  return only;
}

/* ==== 0x0101EBC8  (file offset 0x1EBC8)  swvM3G_ReadVertexBuffer ===================================== */
/* GUESS: name. M3G file format section 11.29, VertexBuffer (ObjectType 21): reads the record into the
   native VertexBuffer buffer: the Object3D part (swvM3G_ReadObject3D), the defaultColor (+0x20, ColorRGBA,
   swvM3G_ReadColor), the positions (+0x24, a VertexArray, swvM3G_ReadObjectReference with 20, or null;
   kept by swv_AssignReference, a reference assignment on the interface pointers, +4) giving the vertex
   count (+0x1c, the array's +0x1c), positionBias (+0x38 .. +0x40) and positionScale (+0x44) (Float32s,
   swvM3G_ReadFloat32), the normals (or null; swvVertexBuffer_SetNormalsValue, which checks the component
   count), the colors (+0x2c, or null; kept by swv_AssignReference), then texcoordArrayCount
   (swvM3G_ReadInt32) arrays: each texCoords (error -1202, the file is bad, for none: the spec never
   serialises a null one), its texCoordBias (Float32[3], into a stack buffer zeroed before the loop) and
   texCoordScale; only the first two (the engine's texturing units) are kept: +0x30 + 4i
   (swv_AssignReference), the bias +0x58 + 12i (swv_Vec3Copy) and the scale +0x70 + 4i; the others are read
   and dropped (the spec asks for an error). Each array after the first one set must have the same vertex
   count, else -1202. Positions, colours and texture coordinates are stored directly, without the
   swvVertexBuffer_Set*Value checks. The class's M3G reader: slot +0x4 of its engine vtable 0x01002210
   (constructor swvVertexBuffer_Construct, made by swvVertexBuffer_New through the factory swvFactory_New),
   called by swvM3GReader_ReadObject for each record of the type. A routine Ghidra had no function for,
   reached only through that vtable, written from its disassembly (0x0101ebc8 - 0x0101ee00). Evidence:
   `push {r1-r3, ...}` the bias buffer at sp (`str r0, [sp]`, `[sp, #4]`, `[sp, #8]` with 0 before the
   loop), `mov r1, sp` / `bl 0x010279d0`; `cmp r7, #1` / `bne` before each count check (r7: the vertex
   count set); `cmp r6, #2` / `bge` past the kept part. */
void VertexBuffer::read(M3GRecord *stream)
{
  VertexArray *old;
  VertexArray *array;
  int32 counted;
  int32 count;
  int32 i;
  float scale;
  float bias[3];

  Object3D::read(stream);
  counted = 0;
  stream->readColor((uint8 * ) & defaultColor, 1);
  old = positions;
  array = static_cast<VertexArray *>((stream->readObjectReference(0x14)));
  array = static_cast<VertexArray *>(swv::assignReference(old, array));
  positions = array;
  if (array != NULL) {
    counted = 1;
    vertexCount = array->vertexCount;
  }
  positionsBias = stream->readFloat32();
  field_3c = stream->readFloat32();
  field_40 = stream->readFloat32();
  field_44 = stream->readFloat32();
  array = static_cast<VertexArray *>((stream->readObjectReference(0x14)));
  if (array != NULL) {
    if (counted == 1 && array->vertexCount != vertexCount)
      swv::throwError(SWVE_BAD_FILE);
    vertexCount = array->vertexCount;
    counted = 1;
    setNormals(array);
  }
  old = colours;
  array = static_cast<VertexArray *>((stream->readObjectReference(0x14)));
  array = static_cast<VertexArray *>(swv::assignReference(old, array));
  colours = array;
  if (array != NULL) {
    if (counted == 1 && array->vertexCount != vertexCount)
      swv::throwError(SWVE_BAD_FILE);
    counted = 1;
    vertexCount = array->vertexCount;
  }
  count = (int32)stream->readInt32();
  bias[0] = 0;
  bias[1] = 0;
  bias[2] = 0;
  for (i = 0; i < count; i++) {
    array = static_cast<VertexArray *>((stream->readObjectReference(0x14)));
    if (array == NULL)
      swv::throwError(SWVE_BAD_FILE);
    bias[0] = stream->readFloat32();
    bias[1] = stream->readFloat32();
    bias[2] = stream->readFloat32();
    scale = stream->readFloat32();
    if (i < 2) {
      old = texCoords[i];
      array = static_cast<VertexArray *>(swv::assignReference(old, array));
      texCoords[i] = array;
      if (array != NULL) {
        if (counted == 1 && array->vertexCount != vertexCount)
          swv::throwError(SWVE_BAD_FILE);
        counted = 1;
        vertexCount = array->vertexCount;
      }
      swv::vec3Copy(&textureCoordinatesBias[i], (const Vec3 *)bias);
      *(float *)((uint8 *)this + 0x70 + i * 4) = scale;
    }
  }
}

/* ==== 0x010209AC  (file offset 0x209AC)  swvVertexBuffer_SetColorsValue ============================== */
/* JSR-184 1.1, VertexBuffer.setColors(colors) on the VertexBuffer buffer (swvVertexBuffer_SetColors, slot
   21, and swvMorphingMesh_MorphedBuffer call it): error -1301 (IllegalArgumentException) unless the array
   colors (NULL clears) has 1-byte components and 3 or 4 a vertex; then swvVertexBuffer_SetArray with the
   slot +0x2c (a tail jump in the binary; Ghidra had repeated its code here). Two arguments. Evidence:
   0x010209ac - 0x010209f0 (`movs r4, r1` / `beq`, `cmp r0, #0x1` / `bne`, `cmp r0, #0x3` / `cmpne r0,
   #0x4` / `beq`, `ldr r0, [0x10209f4]` -1301, `add r1, r5, #0x2c` / `b 0x01023b3c`). */
void VertexBuffer::setColors(VertexArray *colors)
{
  if (colors != NULL &&
      (colors->bytesPerComponent != 1 ||
       (colors->componentsPerVertex != 3 && colors->componentsPerVertex != 4)))
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  setArray(&colours, colors);
}

/* ==== 0x010220B0  (file offset 0x220B0)  swvVertexBuffer_SetNormalsValue ============================= */
/* JSR-184 1.1, VertexBuffer.setNormals(normals) on the VertexBuffer buffer (swvVertexBuffer_SetNormals,
   slot 19, and swvMorphingMesh_MorphedBuffer call it): error -1301 (IllegalArgumentException) unless the
   array normals (NULL clears) has 3 components a vertex; swvVertexBuffer_SetArray with the slot +0x28;
   then the normals' scale (+0x54: 1 / 127.5 for bytes, 1 / 32767.5 for 16-bit words, swv_frdiv; 1.0
   without normals) and bias (+0x48 .. +0x50, half the scale each, swv_fmul; 0 without normals;
   swv_Vec3Copy copies the three), mapping the stored values to -1 .. 1, the largest positive integer to +1
   and the most negative to -1, as the spec asks. Two arguments: the stack words Ghidra had taken for more
   (the `stmdb sp!, {r1, r2, r3, ...}`) are the bias's room. Evidence: 0x010220b0 - 0x01022130 (`movs r5,
   r1` / `ldrne r0, [r5, #0x20]` / `cmpne r0, #0x3` / `blne`, `add r1, r4, #0x28` / `bl 0x01023b3c`, `ldrne
   r0, [0x1022138]` / `ldreq r0, [0x102213c]` / `bl 0x0103f240`, `mov r1, #0x3f000000` / `bl 0x0103f604`,
   the three `str r0, [sp, ...]`, `bl 0x010279d0`). */
void VertexBuffer::setNormals(VertexArray *normals)
{
  float bias[3];
  float half = 0;
  float scale;

  if (normals != NULL && normals->componentsPerVertex != 3)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  setArray(&this->normals, normals);
  field_54 = 1.0f;
  if (this->normals != NULL) {
    scale = 32767.5f;
    if (this->normals->bytesPerComponent == 1)
      scale = 127.5f;
    scale = (1.0f / scale);
    field_54 = scale;
    half = (scale * 0.5f);
  }
  bias[0] = half;
  bias[1] = half;
  bias[2] = half;
  swv::vec3Copy(&normalsBiasAnd, (const Vec3 *)bias);
}

/* ==== 0x0102234C  (file offset 0x2234C)  swvVertexBuffer_SetPositionsValue =========================== */
/* JSR-184 1.1, VertexBuffer.setPositions(positions, scale, bias) on the VertexBuffer buffer: with an array
   positions (NULL clears), error -1301 (IllegalArgumentException) unless it has 3 components a vertex, and
   for a bias of fewer floats (length) than that (checked again as length < 3); +0x44 the scale, +0x38 ..
   +0x40 the bias (swv_CheckFloat each: -1001 for a denormal, infinite or NaN float; 0 without one); then
   swvVertexBuffer_SetArray with the slot +0x24 (a tail jump in the binary; Ghidra had repeated its code
   here). Callers: swvVertexBuffer_SetPositions (slot 26), swvMorphingMesh_MorphedBuffer and
   swvSkinnedMesh_SkinnedBuffer (the morphed and skinned buffers). Evidence: 0x0102234c - 0x010223e8 (`ldr
   r8, [0x10223ec]`, -1301 for every check; `cmp r5, #0x0` / `ldrne r0, [r6, #0x20]` / `cmpne r0, r7` /
   `blgt`, `str r9, [r4, #0x44]`, `streq` 0, `cmp r7, #0x3` / `bllt`, the three `bl 0x0102ed04`, `add r1,
   r4, #0x24` / `b 0x01023b3c`). */
void VertexBuffer::setPositions(VertexArray *positions, float scale, int32 length, const float *bias)
{
  if (positions != NULL) {
    if (positions->componentsPerVertex != 3)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    if (bias != NULL && positions->componentsPerVertex > length)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    field_44 = scale;
    if (bias == NULL) {
      positionsBias = 0;
      field_3c = 0;
      field_40 = 0;
    }
    else {
      if (length < 3)
        swv::throwError(SWVE_ILLEGAL_ARGUMENT);
      positionsBias = swv::checkFloat(bias[0]);
      field_3c = swv::checkFloat(bias[1]);
      field_40 = swv::checkFloat(bias[2]);
    }
  }
  setArray(&this->positions, positions);
}

/* ==== 0x01022600  (file offset 0x22600)  swvVertexBuffer_SetAnimatedValue ============================ */
/* GUESS: name. The VertexBuffer's SetAnimatedValue (slot +0x1c of its engine vtable 0x01002210; as
   swvObject3D_SetAnimatedValue): ALPHA 0x100 into the default colour's alpha byte (+0x23), the value
   clamped to [0, 1] (swv_fcmp_c / swv_fcmp_b), times 255.0, + 0.5, to an integer (swv_ffix); COLOR 0x102
   to swv_ColourFromFloats (the colour bytes +0x20; a tail jump); any other property to
   swvObject3D_SetAnimatedValue (a tail jump). JSR-184 1.1, AnimationTrack.ALPHA / COLOR on a VertexBuffer:
   its default color. Ghidra had taken the jumps for returns and the property tests for flags. Returns
   nothing. Evidence: 0x01022600 - 0x0102268c (`cmp r1, #0x100` / `beq`, `subs ip, ip, #2` / `addeq r0, r5,
   #0x20` / `beq 0x01022acc`, `bne 0x010224fc`, `bl 0x0103f59c` / `movlo r0, r6`, `bl 0x0103f534` / `ldrls
   r0, [r4]` / `movhi r0, r7`, `ldr r1, [pc, #0x14]` 255.0 / `bl 0x0103f604` / `bl 0x0103eee8` / `bl
   0x0103f490` / `strb r0, [r5, #0x23]`). Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases, the same (15 differ only in the logger's tag for the colour word, a stack or
   memory tag on one side and the same raw value on the other). */
void VertexBuffer::setAnimated(int32 property, int32 components, const float *valuesFloats)
{
  float *values = (float *)valuesFloats;
  float alpha = 0;

  if (property == 0x100) {
    if (!(values[0] < 0))
      alpha = (values[0] > 1.0f) ? 1.0f : values[0];
    ((uint8 *)&defaultColor)[3] = (uint8)static_cast<int32>(((alpha * 255.0f) + 0.5f));
  }
  else if (property == 0x102)
    swv::colourFromFloats((uint8 * ) & defaultColor, values[0], values[1], values[2]);
  else
    Object3D::setAnimated(property, components, valuesFloats);
}

/* ==== 0x0102358C  (file offset 0x2358C)  swvVertexBuffer_SetTexCoordsValue =========================== */
/* JSR-184 1.1, VertexBuffer.setTexCoords(index, texCoords, scale, bias) on the VertexBuffer buffer: error
   -1101 (IndexOutOfBoundsException) for a unit index above 1 (two units; an unsigned compare); with an
   array texCoords (NULL clears), -1301 (IllegalArgumentException) for other than 2 or 3 components a
   vertex or a bias of fewer floats (length) than that (checked twice); +0x70 + 4 * index the scale, +0x58
   + 0xc * index the bias (swv_CheckFloat each: -1001 for a denormal, infinite or NaN float; the third only
   for 3 components; 0 without one); then swvVertexBuffer_SetArray with the slot +0x30 + 4 * index (a tail
   jump in the binary; Ghidra had repeated its code here). Callers: swvVertexBuffer_SetTexCoords (slot 28)
   and swvMorphingMesh_MorphedBuffer. Evidence: 0x0102358c - 0x0102366c (`ldrcs r0, [0x1023670]` -1101 and
   `ldr r11, [0x1023674]` -1301, `cmp r6, #0x2` / `cmpne r6, #0x3`, `cmp r4, #0x0` / `cmpne r0, r10` /
   `blgt`, `str r0, [r9, #0x70]` from the saved r3, `streq` 0, `cmp r0, r10` / `blgt`, `cmp r6, #0x2` /
   `ble`, `add r1, r9, #0x30` / `b 0x01023b3c`). */
void VertexBuffer::setTexCoords(uint32 index, VertexArray *texCoords, float scale, int32 length, const float *bias)
{
  uint8 *unit = (uint8 *)this + index * 4;
  float *unitBias = (float *)((uint32 * ) & textureCoordinatesBias[index]);
  int32 components;

  if (index > 1)
    swv::throwError(SWVE_INDEX_OUT_OF_BOUNDS);
  if (texCoords != NULL) {
    components = texCoords->componentsPerVertex;
    if (components != 2 && components != 3)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    if (bias != NULL && texCoords->componentsPerVertex > length)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    *(float *)(unit + 0x70) = scale;
    if (bias == NULL) {
      unitBias[0] = 0;
      unitBias[1] = 0;
      unitBias[2] = 0;
    }
    else {
      if (texCoords->componentsPerVertex > length)
        swv::throwError(SWVE_ILLEGAL_ARGUMENT);
      unitBias[0] = swv::checkFloat(bias[0]);
      unitBias[1] = swv::checkFloat(bias[1]);
      if (components > 2)
        unitBias[2] = swv::checkFloat(bias[2]);
      else
        unitBias[2] = 0;
    }
  }
  setArray((VertexArray **)(unit + 0x30), texCoords);
}

/* ==== 0x01023B3C  (file offset 0x23B3C)  swvVertexBuffer_SetArray ==================================== */
/* GUESS: name. Sets one of the VertexBuffer's arrays (slot, one of +0x24 .. +0x34) to the VertexArray
   array (NULL: none): when the buffer has arrays besides the slot's current one
   (swvVertexBuffer_HasOnlyArray gives 0) and a vertex count (+0x1c), the new array must have that count
   (its +0x1c), else -1301 (swv_Throw; IllegalArgumentException; JSR-184 1.1, VertexBuffer.setPositions ..
   setColors: getVertexCount differs while at least one other VertexArray is set); then, unless it is the
   slot's array already, the array swapped in with the counts of references kept (swv_AssignReference, on
   the objects' +4 parts) and the buffer's vertex count the new array's, or
   swvVertexBuffer_ResetVertexCount (a tail jump) once the slot is empty.
   swvVertexBuffer_SetPositionsValue, swvVertexBuffer_SetColorsValue and swvVertexBuffer_SetTexCoordsValue
   end in a tail jump to it (Ghidra repeated its code in each); swvVertexBuffer_SetNormalsValue calls it.
   Returns nothing. Evidence: 0x01023b3c - 0x01023bc0 (`movs r4, r2` / `beq`, `ldr r1, [r6]` / `bl
   0x01013b34` / `bne`, `ldr r0, [r5, #0x1c]` / `ldrne r1, [r4, #0x1c]` / `cmpne r1, r0` / `blne
   0x0102f7e0`, `cmp r0, r4` / `popeq`, `addne r1, r4, #4`, `addne r0, r0, #4`, `bl 0x01004848` / `subne
   r0, r0, #4` / `str r0, [r6]`, `beq 0x01026650`, `ldrne r0, [r0, #0x1c]` / `strne r0, [r5, #0x1c]`).
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void VertexBuffer::setArray(VertexArray **slot, VertexArray *array)
{
  VertexArray *kept;

  if (array != NULL && hasOnlyArray(*slot) == 0 && vertexCount != 0 &&
      array->vertexCount != vertexCount)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  if (*slot == array)
    return;
  kept = static_cast<VertexArray *>(swv::assignReference(static_cast<RootInterface *>(*slot), array));
  *slot = kept;
  if (kept == NULL)
    resetVertexCount();
  else
    vertexCount = kept->vertexCount;
}

/* ==== 0x01026170  (file offset 0x26170)  swvVertexBuffer_GetType ===================================== */
/* A routine Ghidra has no function for, reached only through the this-adjusting thunk at 0x01002240 (`sub
   r0, r0, #4` / `b`), slot +0x4 of the VertexBuffer's second engine vtable 0x01002218 (the object's +4;
   its first, 0x01002210: the destructor swvVertexBuffer_Destroy, slot +0x4 swvM3G_ReadVertexBuffer; the
   tables stored by swvVertexBuffer_Construct); written from its disassembly (0x01026170 - 0x01026174).
   GUESS: name. The VertexBuffer's getType: returns 21 (SWVT_VERTEXBUFFER, SwerveObjectType; the M3G
   ObjectType of the class, M3G file format section 12). object is not read. Evidence: `mov r0, #0x15` /
   `bx lr`. */
int32 VertexBuffer::getType() const
{
  return SWVT_VERTEXBUFFER;
}

/* ==== 0x01026650  (file offset 0x26650)  swvVertexBuffer_ResetVertexCount ============================ */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached only by
   swvVertexBuffer_SetArray's tail jump (Ghidra had pasted its code there). GUESS: name. Sets the
   VertexBuffer's vertex count (+0x1c) to 0 when it has no array left: no positions (+0x24), colours
   (+0x2c) or normals (+0x28), and neither texture coordinate unit (+0x30, +0x34; JSR-184 1.1,
   VertexBuffer.getVertexCount: 0 when no arrays are set). Evidence: 0x01026650 - 0x010266ac (`ldr r1, [r0,
   #0x24]` / `ldreq r1, [r0, #0x2c]` / `ldreq r1, [r0, #0x28]`, `moveq r2, #1`, the loop `ldr r2, [r2,
   #0x30]` / `cmp r1, #2`, `strne r1, [r0, #0x1c]`, `bx lr`). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases, the same. */
void VertexBuffer::resetVertexCount()
{
  int32 empty;
  int32 i;

  empty = positions == NULL && colours == NULL && normals == NULL;
  for (i = 0; i < 2; i++)
    empty = empty && (uint8 *)texCoords[i] == NULL;
  if (empty)
    vertexCount = 0;
}

/* ==== 0x01028898  (file offset 0x28898)  swvVertexBuffer_Construct =================================== */
/* GUESS: name. The VertexBuffer constructor (swv_types.h, VertexBuffer; 0x78 bytes): the Object3D part
   (swvObject3D_Construct), the tables 0x01002210 at +0 and 8 bytes on at +4; the default colour (+0x20)
   0xff000000 first, then 0xffffffff (opaque white, as JSR-184 1.1 VertexBuffer()); the biases (+0x38 ..
   +0x40, +0x48 .. +0x50) 0; the texture coordinates' biases (+0x58 .. +0x6f), two 12-byte vectors made by
   swv_vec_ctor with swvVec3_Construct; no vertices or arrays (+0x1c .. +0x34 0, the two texture units in a
   loop); the scales (+0x44, +0x54, +0x70, +0x74) 1.0. Evidence: 0x01028898 - 0x0102893c (`mov r4, r0` /
   `bl 0x01027c34`, the literal 0x01028940, `mov r1, #0xff000000` / `str r1, [r4, #0x20]`, the stores of r5
   0, the literal 0x01028944 / `mov r2, #0xc` / `add r1, r4, #0x70` / `add r0, r4, #0x58` / `bl
   0x01000388`, `mvn r0, #0` / `str r0, [r4, #0x20]`, `mov r3, #0x3f800000`, the loop `str r2, [r1,
   #0x30]!` / `str r3, [r1, #0x40]` / `cmp r0, #2`, `mov r0, r4`). Returns the object (r0; the callers do
   not read it). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases
   with the others of its round, the same. */
VertexBuffer::VertexBuffer()
{
  uint32 *words = (uint32 *)this;
  int32 i;

  defaultColor = 0xff000000;
  positionsBias = 0;
  field_3c = 0;
  field_40 = 0;
  normalsBiasAnd.x = 0;
  normalsBiasAnd.y = 0;
  normalsBiasAnd.z = 0;
  vertexCount = 0;
  defaultColor = 0xffffffff;
  positions = 0;
  normals = 0;
  field_44 = 1.0f;
  colours = 0;
  field_54 = 1.0f;
  for (i = 0; i < 2; i++) {
    texCoords[i] = 0;
    words[i + 0x1c] = 0x3f800000;
  }
}

/* ==== 0x0102A6F4  (file offset 0x2A6F4)  swvVertexBuffer_Destroy ===================================== */
/* GUESS: name. A routine Ghidra has no function for, and which swv21brew.c lacked until now
   (CreateHandWrittenFunctions.java makes it), slot +0x0 of the engine vtable 0x01002210: the
   VertexBuffer's destructor (swv_types.h, VertexBuffer; constructor swvVertexBuffer_Construct). Its two
   tables stored again; its VertexArrays released (swv_NativeRelease on their +4) when set: the positions
   (+0x24), the normals (+0x28), the colours (+0x2c) and the two texture coordinate units (+0x30, +0x34, a
   loop of two); the texture coordinates' two biases (3 floats each, +0x58 and +0x64) destroyed from the
   last (swv_vec_dtor from +0x64 down to +0x4c, step -12, with swvVec3_Destroy); the Object3D part
   (swvObject3D_Destroy, 0) and, when deleting is set, the buffer freed (helper_free's second entry,
   0x0102990c; a tail jump at 0x0102a798). Evidence: 0x0102a6f4 - 0x0102a79c (`str r0, [r4]` / `str r0,
   [r4, #4]`, `ldr r0, [r4, #0x24]` / `#0x28` / `#0x2c` each with `addne r0, r0, #4` / `blne 0x01019f28`,
   the loop `ldr r0, [r0, #0x30]` to `cmp r5, #2` / `blt`, `mvn r2, #0xb` / `add r1, r4, #0x4c` / `add r0,
   r4, #0x64` / `bl 0x010003cc`, `bl 0x01029a54`, `cmp r6, #0` / `bne 0x0102990c`; the literals 0x0102a7a0
   / 0x0102a7a4). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with
   the other nine, the same. */
VertexBuffer::~VertexBuffer()
{
  VertexArray *array;
  int32 i;

  array = positions;
  if (array != NULL)
    swv_NativeRelease(static_cast<RootInterface *>(array));
  array = normals;
  if (array != NULL)
    swv_NativeRelease(static_cast<RootInterface *>(array));
  array = colours;
  if (array != NULL)
    swv_NativeRelease(static_cast<RootInterface *>(array));
  for (i = 0; i < 2; i++) {
    array = (VertexArray *)((uint8 *)texCoords[i]);
    if (array != NULL)
      swv_NativeRelease(static_cast<RootInterface *>(array));
  }
}

/* ==== 0x0103CCA8  (file offset 0x3CCA8)  swvVertexBuffer_GetColors =================================== */
/* JSR-184 1.1, VertexBuffer.getColors. ISwerveObject slot 20 (+0x50) of VertexBuffer (kh_types.h
   SwerveVertexBufferVtbl), on the native object (po->pNative, +4, less 4): in an error frame, its colours
   (+0x2c) wrapped (swv_WrapObject, the array's +4 part) into *ppo; on an error its result code
   (swv_ErrorToResult). The colours / normals names corrected (were swapped):
   swvVertexBuffer_SetColorsValue enforces VertexBuffer.setColors' rule on +0x2c,
   swvVertexBuffer_SetNormalsValue setNormals' on +0x28. Evidence: 0x0103cca8 - 0x0103cd10 (`bl 0x01025e98`
   / `bl 0x01000500` on sp + 4, `ldr r0, [r0, #0x2c]` / `addne r0, r0, #0x4`, `bl 0x01039fb4`, `bl
   0x0103976c` with the setjmp result). */
int32 api::VertexBuffer_GetColors(ISwerveObject *po, ISwerveObject **ppo)
{
  int32 result;
  int32 error;
  const VertexBuffer *buffer;
  VertexArray *colors;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    buffer = static_cast<VertexBuffer *>((RootInterface *)po->pNative);
    colors = buffer->colours;
    result = swv_WrapObject(colors, ppo);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103CD14  (file offset 0x3CD14)  swvVertexBuffer_GetDefaultColor ============================= */
/* JSR-184 1.1, VertexBuffer.getDefaultColor. ISwerveObject slot 22 (+0x58) of VertexBuffer (kh_types.h
   SwerveVertexBufferVtbl), on the native object (po->pNative, +4, less 4): *pArgb = its default colour
   (+0x20, 0xAARRGGBB). Evidence: 0x0103cd14 - 0x0103cd28 (`subne r0, r0, #0x4`, `ldr r0, [r0, #0x20]` /
   `str r0, [r1, #0x0]`). */
void api::VertexBuffer_GetDefaultColor(ISwerveObject *po, uint32 *pArgb)
{
  const VertexBuffer *buffer = static_cast<VertexBuffer *>((RootInterface *)po->pNative);
  *pArgb = buffer->defaultColor;
}

/* ==== 0x0103CD2C  (file offset 0x3CD2C)  swvVertexBuffer_GetNormals ================================== */
/* JSR-184 1.1, VertexBuffer.getNormals. ISwerveObject slot 18 (+0x48) of VertexBuffer (kh_types.h
   SwerveVertexBufferVtbl), on the native object (po->pNative, +4, less 4): in an error frame, its normals
   (+0x28) wrapped (swv_WrapObject, the array's +4 part) into *ppo; on an error its result code
   (swv_ErrorToResult). The colours / normals names corrected (were swapped):
   swvVertexBuffer_SetColorsValue enforces VertexBuffer.setColors' rule on +0x2c,
   swvVertexBuffer_SetNormalsValue setNormals' on +0x28. Evidence: 0x0103cd2c - 0x0103cd94 (as
   swvVertexBuffer_GetColors, `ldr r0, [r0, #0x28]`). */
int32 api::VertexBuffer_GetNormals(ISwerveObject *po, ISwerveObject **ppo)
{
  int32 result;
  int32 error;
  const VertexBuffer *buffer;
  VertexArray *theNormals;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    buffer = static_cast<VertexBuffer *>((RootInterface *)po->pNative);
    theNormals = buffer->normals;
    result = swv_WrapObject(theNormals, ppo);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103CD98  (file offset 0x3CD98)  swvVertexBuffer_GetPositions ================================ */
/* JSR-184 1.1, VertexBuffer.getPositions. ISwerveObject slot 25 (+0x64) of VertexBuffer (kh_types.h
   SwerveVertexBufferVtbl), on the native object (po->pNative, +4, less 4): in an error frame, its
   positions and their scale and bias (swvVertexBuffer_GetPositionsValue: the scale then the 3 bias floats;
   -1301, IllegalArgumentException, for a scaleBias shorter than 4), the array wrapped (swv_WrapObject)
   into *ppo; on an error its result code (swv_ErrorToResult). Evidence: 0x0103cd98 - 0x0103ce10 (r1, r2
   kept in r6, r4 for `bl 0x010100f0`, `addne r0, r0, #0x4`, `mov r1, r7` / `bl 0x01039fb4`). */
int32 api::VertexBuffer_GetPositions(ISwerveObject *po, int32 length, float *scaleBias, ISwerveObject **ppo)
{
  int32 result;
  int32 error;
  const VertexBuffer *buffer;
  VertexArray *thePositions;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    buffer = static_cast<VertexBuffer *>((RootInterface *)po->pNative);
    thePositions = buffer->getPositions(length, scaleBias);
    result = swv_WrapObject(thePositions, ppo);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103CE14  (file offset 0x3CE14)  swvVertexBuffer_GetTexCoords ================================ */
/* JSR-184 1.1, VertexBuffer.getTexCoords. ISwerveObject slot 27 (+0x6c) of VertexBuffer (kh_types.h
   SwerveVertexBufferVtbl), on the native object (po->pNative, +4, less 4): in an error frame, unit index
   (error -1101, IndexOutOfBoundsException, above 1; swvVertexBuffer_GetTexCoordsValue) and its scale and
   bias (-1301, IllegalArgumentException, for a scaleBias shorter than the components + 1), the array
   wrapped (swv_WrapObject) into *ppo; on an error its result code (swv_ErrorToResult). Evidence:
   0x0103ce14 - 0x0103ce94 (`ldr r4, [sp, #0xa0]` the fifth argument, `bl 0x01010828` with r1 - r3, `mov
   r1, r4` / `bl 0x01039fb4`). */
int32 api::VertexBuffer_GetTexCoords(ISwerveObject *po, uint32 index, int32 length, uint32 *scaleBias, ISwerveObject **ppo)
{
  int32 result;
  int32 error;
  const VertexBuffer *buffer;
  RootInterface *theTexCoords;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    buffer = static_cast<VertexBuffer *>((RootInterface *)po->pNative);
    theTexCoords = (RootInterface *)VertexBuffer::getTexCoords(buffer, index, length, scaleBias);
    result = swv_WrapObject(theTexCoords, ppo);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103CE98  (file offset 0x3CE98)  swvVertexBuffer_GetVertexCount ============================== */
/* JSR-184 1.1, VertexBuffer.getVertexCount. ISwerveObject slot 24 (+0x60) of VertexBuffer (kh_types.h
   SwerveVertexBufferVtbl), on the native object (po->pNative, +4, less 4): *pCount = its vertex count
   (+0x1c; 0 without arrays). No result (r0 is left as the count). Evidence: 0x0103ce98 - 0x0103ceac
   (`subne r0, r0, #0x4`, `ldr r0, [r0, #0x1c]` / `str r0, [r1, #0x0]`). */
void api::VertexBuffer_GetVertexCount(ISwerveObject *po, int32 *pCount)
{
  const VertexBuffer *buffer = static_cast<VertexBuffer *>((RootInterface *)po->pNative);
  *pCount = buffer->vertexCount;
}

/* ==== 0x0103CF70  (file offset 0x3CF70)  swvVertexBuffer_SetColors =================================== */
/* JSR-184 1.1, VertexBuffer.setColors. ISwerveObject slot 21 (+0x54) of VertexBuffer (kh_types.h
   SwerveVertexBufferVtbl), on the native object (po->pNative, +4, less 4): in an error frame,
   swvVertexBuffer_SetColorsValue with the array's native object (NULL clears); 0, or on an error its
   result code (swv_ErrorToResult). The colours / normals names corrected (were swapped):
   swvVertexBuffer_SetColorsValue enforces VertexBuffer.setColors' rule on +0x2c,
   swvVertexBuffer_SetNormalsValue setNormals' on +0x28. Evidence: 0x0103cf70 - 0x0103cfd8 (`movs r1, r5` /
   `ldrne r1, [r5, #0x4]` / `subne r1, r1, #0x4`, `bl 0x010209ac` with r0 and r1 only). */
int32 api::VertexBuffer_SetColors(ISwerveObject *po, ISwerveObject *colors)
{
  int32 result = 0;
  int32 error;
  VertexBuffer *buffer;
  VertexArray *array;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    buffer = static_cast<VertexBuffer *>((RootInterface *)po->pNative);
    array = NULL;
    if (colors != NULL)
      array = static_cast<VertexArray *>((RootInterface *)colors->pNative);
    buffer->setColors(array);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103CFDC  (file offset 0x3CFDC)  swvVertexBuffer_SetDefaultColor ============================= */
/* JSR-184 1.1, VertexBuffer.setDefaultColor. ISwerveObject slot 23 (+0x5c) of VertexBuffer (kh_types.h
   SwerveVertexBufferVtbl), on the native object (po->pNative, +4, less 4): its default colour (+0x20) =
   argb (0xAARRGGBB). Evidence: 0x0103cfdc - 0x0103cfec (`subne r0, r0, #0x4`, `str r1, [r0, #0x20]`). */
void api::VertexBuffer_SetDefaultColor(ISwerveObject *po, uint32 argb)
{
  VertexBuffer *buffer = static_cast<VertexBuffer *>((RootInterface *)po->pNative);
  buffer->defaultColor = argb;
}

/* ==== 0x0103CFF0  (file offset 0x3CFF0)  swvVertexBuffer_SetNormals ================================== */
/* JSR-184 1.1, VertexBuffer.setNormals. ISwerveObject slot 19 (+0x4c) of VertexBuffer (kh_types.h
   SwerveVertexBufferVtbl), on the native object (po->pNative, +4, less 4): in an error frame,
   swvVertexBuffer_SetNormalsValue with the array's native object (NULL clears); 0, or on an error its
   result code (swv_ErrorToResult). The colours / normals names corrected (were swapped):
   swvVertexBuffer_SetColorsValue enforces VertexBuffer.setColors' rule on +0x2c,
   swvVertexBuffer_SetNormalsValue setNormals' on +0x28. Evidence: 0x0103cff0 - 0x0103d058 (as
   swvVertexBuffer_SetColors, `bl 0x010220b0` with r0 and r1 only). */
int32 api::VertexBuffer_SetNormals(ISwerveObject *po, ISwerveObject *normals)
{
  int32 result = 0;
  int32 error;
  VertexBuffer *buffer;
  VertexArray *array;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    buffer = static_cast<VertexBuffer *>((RootInterface *)po->pNative);
    array = NULL;
    if (normals != NULL)
      array = static_cast<VertexArray *>((RootInterface *)normals->pNative);
    buffer->setNormals(array);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103D05C  (file offset 0x3D05C)  swvVertexBuffer_SetPositions ================================ */
/* JSR-184 1.1, VertexBuffer.setPositions. ISwerveObject slot 26 (+0x68) of VertexBuffer (kh_types.h
   SwerveVertexBufferVtbl), on the native object (po->pNative, +4, less 4): in an error frame, the scale
   checked (swv_CheckFloat: error -1001 for a denormal, infinite or NaN float) and
   swvVertexBuffer_SetPositionsValue (the array's native object, NULL clears; the scale; the bias and its
   length); 0, or on an error its result code (swv_ErrorToResult). Evidence: 0x0103d05c - 0x0103d0ec (`ldr
   r7, [sp, #0xa8]` the fifth argument, `mov r0, r8` / `bl 0x0102ed04`, `str r7, [sp, #0x0]` / `bl
   0x0102234c`). */
int32 api::VertexBuffer_SetPositions(ISwerveObject *po, ISwerveObject *positions, float scale, int32 length, const float *bias)
{
  int32 result = 0;
  int32 error;
  VertexBuffer *buffer;
  VertexArray *array;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    buffer = static_cast<VertexBuffer *>((RootInterface *)po->pNative);
    array = NULL;
    if (positions != NULL)
      array = static_cast<VertexArray *>((RootInterface *)positions->pNative);
    buffer->setPositions(array, swv::checkFloat(scale), length, bias);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103D0F0  (file offset 0x3D0F0)  swvVertexBuffer_SetTexCoords ================================ */
/* JSR-184 1.1, VertexBuffer.setTexCoords. ISwerveObject slot 28 (+0x70) of VertexBuffer (kh_types.h
   SwerveVertexBufferVtbl), on the native object (po->pNative, +4, less 4): in an error frame, the scale
   checked (swv_CheckFloat: error -1001 for a denormal, infinite or NaN float) and
   swvVertexBuffer_SetTexCoordsValue (the unit, the array's native object, NULL clears; the scale; the bias
   and its length); 0, or on an error its result code (swv_ErrorToResult). Evidence: 0x0103d0f0 -
   0x0103d188 (`ldr r9, [sp, #0xb0]` / `ldr r8, [sp, #0xb4]` the fifth and sixth arguments, `mov r0, r10` /
   `bl 0x0102ed04`, `str r8, [sp, #0x4]` / `str r9, [sp, #0x0]` / `bl 0x0102358c`). */
int32 api::VertexBuffer_SetTexCoords(ISwerveObject *po, uint32 index, ISwerveObject *texCoords, float scale, int32 length, const float *bias)
{
  int32 result = 0;
  int32 error;
  VertexBuffer *buffer;
  VertexArray *array;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    buffer = static_cast<VertexBuffer *>((RootInterface *)po->pNative);
    array = NULL;
    if (texCoords != NULL)
      array = static_cast<VertexArray *>((RootInterface *)texCoords->pNative);
    buffer->setTexCoords(index, array, swv::checkFloat(scale), length, bias);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

}   /* namespace swv */
