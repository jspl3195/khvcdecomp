/* vertex_array.cpp - VertexArray */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x0100748C  (file offset 0x0748C)  swvVertexArray_Clone ======================================== */
/* GUESS: name. The VertexArray's duplicate (JSR-184 1.1, Object3D.duplicate), slot +0x10 of its engine
   vtable 0x01002174: a new VertexArray (swv_New_2(0x58), swvVertexArray_Construct) held on the cleanup
   stack while the Object3D part (swvObject3D_CopyFrom), the vertex count, components per vertex and bytes
   per component (+0x1c .. +0x24) and the values (the engine array at +0x28: items +0x2c, count +0x30;
   resized and filled by its Move, engine vtable slot +8) are copied; the changed flag set (+0x38 = 1, so
   the bounds are made again: the per-component maximum and minimum are not copied) and the largest
   magnitude (+0x3c) copied; then taken off and returned. Ghidra had dropped the Move's count. Evidence:
   0x0100748c - 0x01007550 (`mov r0, #0x58` / `bl 0x0102cbe0`, `blne 0x010286dc`, `bl 0x0100f8e8` / `bl
   0x0101807c`, `bl 0x01006518`, the +0x1c .. +0x24 copies, `ldr r1, [r5, #0x30]` / `bl 0x01023184`, `ldr
   r3, [r7, #8]` / `blx ip`, `mov r0, #1` / `str r0, [r4, #0x38]`, the +0x3c copy, `popeq`, `bl
   0x0101715c`, `mov r0, r8`). Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases, the same. */
Object3D *VertexArray::clone()
{
  VertexArray *copy = (VertexArray *)(operator new(0x58));
  ByteArray *values;
  const ByteArray *sourceValues;

  if (copy != NULL)
    new (copy) VertexArray();
  if (copy != NULL)
    swv::cleanupStack()->push(copy);
  copy->copyFrom(this);
  values = &copy->field_28;
  sourceValues = &field_28;
  copy->vertexCount = vertexCount;
  copy->componentsPerVertex = componentsPerVertex;
  copy->bytesPerComponent = bytesPerComponent;
  values->setCount(field_28.count);
  if (sourceValues->count > 0) {
    /* engine virtual call, slot +0x8: the this's Move (source items, destination items, count) */
    values->move(sourceValues->items, values->items, sourceValues->count);
  }
  copy->field_38 = 1;
  copy->largestMagnitude = largestMagnitude;
  if (copy != NULL)
    swv::cleanupStack()->pop(copy);
  return copy;
}

/* ==== 0x01008144  (file offset 0x08144)  swvVertexArray_InitValue ==================================== */
/* GUESS: name. The native side of the VertexArray constructor (JSR-184 1.1, VertexArray(numVertices,
   numComponents, componentSize)): the three stored (+0x1c, +0x20, +0x24), the data array (+0x28, items at
   +0x2c, count at +0x30) sized to their product (bytes) and, when not empty, zeroed, and the array marked
   changed (+0x38 = 1). The range checks are the caller's (swvVertexArray_Init, the BREW slot). Called also
   by swvMorphingMesh_BlendAttribute and swvSkinnedMesh_SkinnedBuffer for their work arrays. Evidence:
   0x01008144 - 0x01008180 (`stm ip, {r1, r2, r3}` at +0x1c, `mul r0, r2, r1` / `mul r1, r3, r0`, `add r0,
   r4, #0x28` / `bl 0x01023184`, `ldr r2, [r4, #0x30]` / `cmp r2, #0` / `blgt 0x01039df0`: Ghidra had
   dropped that size, `str r0, [r4, #0x38]` with 1). */
void VertexArray::init(int32 vertexCount, int32 componentCount, int32 componentSize)
{
  this->vertexCount = vertexCount;
  componentsPerVertex = componentCount;
  bytesPerComponent = componentSize;
  field_28.setCount(componentSize * (componentCount * vertexCount));
  if (field_28.count > 0)
    memset(field_28.items, 0, field_28.count);
  field_38 = 1;
}

/* ==== 0x0100E490  (file offset 0x0E490)  swvVertexArray_GetComponent ================================= */
/* GUESS: name. Reads one component of one vertex of a native VertexArray (class 29), sign-extended: the
   element vertex * components + component of its values, a signed byte when the component size is 1, a
   signed 16-bit word otherwise (JSR-184 1.1, VertexArray(numVertices, numComponents, componentSize):
   componentSize 1 or 2; M3G file format section 11.28). The array: +0x1c the vertex count, +0x20 the
   components per vertex, +0x24 the component size, +0x2c the values. Evidence: 0x0100e490 - 0x0100e4b4
   (mla, mul, ldrsbeq / ldrshne; Ghidra's (char) cast is that signed byte, wrong where char is unsigned).
   Every caller (swvSkinnedMesh_SkinnedBuffer, swvMesh_Pick, swvTransform_TransformArrayValue) converts the
   result straight to float (swv_fflt), as x, y and z. swvVertexArray_SetComponent is its writer. */
int32 VertexArray::getComponent(int32 vertex, int32 component)
{
  int32 size = bytesPerComponent;
  uint8 *element = field_28.items + size * (componentsPerVertex * vertex + component);
  int32 value;

  if (size == 1)
    value = *(int8 *)element;
  else
    value = *(int16 *)element;
  return value;
}

/* ==== 0x0100E900  (file offset 0x0E900)  swvVertexArray_New ========================================== */
/* GUESS: name. The type factory's routine for type 20, the VertexArray (swvFactoryTable_RegisterTypes
   registers it; swvFactory_New(20) jumps to it): a native VertexArray, swv_New_2(0x58) (r1 set to 0, which
   swv_New_2 does not read) and, when that is not NULL, its constructor swvVertexArray_Construct; returns
   it. Ghidra had typed it int. Evidence: 0x0100e900 - 0x0100e920 (`mov r1, #0` / `mov r0, #0x58` / `bl
   0x0102cbe0`, `movs r4, r0` / `movne r0, r4` / `blne 0x010286dc`, `mov r0, r4`). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,600 cases with the others of its round, the same.
   */
VertexArray *VertexArray::create()
{
  VertexArray *object = (VertexArray *)(operator new(0x58));

  if (object != NULL)
    new (object) VertexArray();
  return object;
}

/* ==== 0x0100F3CC  (file offset 0x0F3CC)  swvVertexArray_ScaledMax ==================================== */
/* GUESS: name. The high corner of a VertexBuffer's positions in their float space: the VertexArray
   positions' per-component maximum (swvVertexArray_UpdateBounds, +0x40 .. +0x48) as floats (swv_fflt),
   times the positions' scale (swv_Vec3ScaleFloat) plus their bias (swv_Vec3Add; JSR-184 1.1,
   VertexBuffer.setPositions: v' = v * scale + bias), into corner. The bias is copied to the stack first,
   so corner may alias it. Called by swvMesh_Pick with the VertexBuffer's scale (+0x44) and bias (+0x38).
   Evidence: 0x0100f3cc - 0x0100f44c (`ldr r0, [r3]` / `str r0, [sp, #0x1c]` and the next two, `bl
   0x0100f9f8`, `ldr r0, [r4, #0x40]` / `bl 0x0103f500` and the next two, `bl 0x0102c820`, `bl
   0x0102cc18`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases
   with the others of its round, the same. */
void VertexArray::scaledMax(Vec3 *corner, float scale, const float *bias)
{
  float offset[3];
  float bounds[3];
  float scaled[3];

  offset[0] = bias[0];
  offset[1] = bias[1];
  offset[2] = bias[2];
  updateBounds();
  bounds[0] = (float)componentMaximum[0];
  bounds[1] = (float)componentMaximum[1];
  bounds[2] = (float)componentMaximum[2];
  swv::vec3ScaleFloat((Vec3 *)scaled, (const Vec3 *)bounds, scale);
  swv::vec3Add(corner, (const Vec3 *)scaled, (const Vec3 *)offset);
}

/* ==== 0x0100F450  (file offset 0x0F450)  swvVertexArray_ScaledMin ==================================== */
/* GUESS: name. The low corner of a VertexBuffer's positions in their float space: the VertexArray
   positions' per-component minimum (swvVertexArray_UpdateBounds, +0x4c .. +0x54) as floats (swv_fflt),
   times the positions' scale (swv_Vec3ScaleFloat) plus their bias (swv_Vec3Add; JSR-184 1.1,
   VertexBuffer.setPositions: v' = v * scale + bias), into corner. The bias is copied to the stack first,
   so corner may alias it. Called by swvMesh_Pick with the VertexBuffer's scale (+0x44) and bias (+0x38).
   Evidence: 0x0100f450 - 0x0100f4d0 (`ldr r0, [r3]` / `str r0, [sp, #0x1c]` and the next two, `bl
   0x0100f9f8`, `ldr r0, [r4, #0x4c]` / `bl 0x0103f500` and the next two, `bl 0x0102c820`, `bl
   0x0102cc18`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases
   with the others of its round, the same. */
void VertexArray::scaledMin(Vec3 *corner, float scale, const float *bias)
{
  float offset[3];
  float bounds[3];
  float scaled[3];

  offset[0] = bias[0];
  offset[1] = bias[1];
  offset[2] = bias[2];
  updateBounds();
  bounds[0] = (float)componentMinimum[0];
  bounds[1] = (float)componentMinimum[1];
  bounds[2] = (float)componentMinimum[2];
  swv::vec3ScaleFloat((Vec3 *)scaled, (const Vec3 *)bounds, scale);
  swv::vec3Add(corner, (const Vec3 *)scaled, (const Vec3 *)offset);
}

/* ==== 0x0100F9F8  (file offset 0x0F9F8)  swvVertexArray_UpdateBounds ================================= */
/* GUESS: name. Brings a VertexArray's cached bounds up to date when it was changed (+0x38 set by its
   setters, cleared here): the largest magnitude of all its values (+0x3c, from 0) and, for a 3-component
   array, each component's maximum (+0x40 .. +0x48, from -65535) and minimum (+0x4c .. +0x54, from 65535;
   the component the remainder of the value index by 3, swv_rt_sdiv). The values are signed bytes (+0x24 is
   1) or signed 16-bit words, +0x1c vertices of +0x20 components at +0x2c. Returns the largest magnitude
   (swvVertexStage_BuildMatrices fits the fixed-point matrices to it). Called also by
   swvVertexArray_ScaledMax / swvVertexArray_ScaledMin. Evidence: 0x0100f9f8 - 0x0100fab8 (`ldr r0, [r0,
   #0x38]` / `beq`, `ldr r0, =0xffff0001` / `str r0, [r4, #0x48]` .. `[r4, #0x40]` / `lsr r0, r0, #0x10` /
   `str r0, [r4, #0x54]` .. `[r4, #0x4c]`, `ldrshne r5` / `ldrsbeq r5`, `cmp r0, #3` / `bl 0x010001f4` /
   `add r0, r4, r1, lsl #2` / `strlt r5, [r0, #0x40]` / `strgt r5, [r0, #0x4c]`, `rsblt r5, r5, #0` /
   `strlt r5, [r4, #0x3c]`, `mul r1, r0, r1` / `cmp r1, r6` / `bgt`, `str r7, [r4, #0x38]`). Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its
   round, the same. */
int32 VertexArray::updateBounds()
{
  int32 i;
  int32 value;
  int32 component;

  if (field_38 != 0) {
    largestMagnitude = 0;
    componentMaximum[2] = -65535;
    componentMaximum[1] = -65535;
    componentMaximum[0] = -65535;
    componentMinimum[2] = -65535 >> 16;
    componentMinimum[1] = -65535 >> 16;
    componentMinimum[0] = -65535 >> 16;
    for (i = 0; i < componentsPerVertex * vertexCount; i++) {
      if (bytesPerComponent == 1)
        value = ((const int8 *)field_28.items)[i];
      else
        value = ((const int16 *)field_28.items)[i];
      if (componentsPerVertex == 3) {
        component = (i % 3);
        if (componentMaximum[component] < value)
          componentMaximum[component] = value;
        if (componentMinimum[component] > value)
          componentMinimum[component] = value;
      }
      if (value < 0)
        value = -value;
      if (largestMagnitude < value)
        largestMagnitude = value;
    }
    field_38 = 0;
  }
  return largestMagnitude;
}

/* ==== 0x0101E8EC  (file offset 0x1E8EC)  swvM3G_ReadVertexArray ====================================== */
/* M3G file format section 11.28, VertexArray (ObjectType 20): reads the record into the native VertexArray
   array: the Object3D part (swvM3G_ReadObject3D), componentSize (+0x24, 1 or 2) and componentCount (+0x20,
   2 .. 4) (Bytes, swvM3G_ReadByte; else -1202, the file is bad), the encoding (0 raw, 1 deltas; above 1
   -1202) and vertexCount (+0x1c, UInt16, swvM3G_ReadUInt16); the data array (+0x28, its bytes +0x2c) sized
   (swvArray_SetCount) to vertexCount * componentCount components of componentSize bytes, then each
   component read (Bytes, swvM3G_ReadByte, or Int16s, swvM3G_ReadInt16); with encoding 1 each is the
   previous one plus the value read (the sums kept to 8 / 16 bits). Last +0x38 = 1. Evidence: 0x0101e8ec -
   0x0101ea8c (r0 and r1 kept for swvM3G_ReadObject3D: Ghidra had dropped them; `cmp r0, #1` / `movhi` the
   encoding; the `bgt` loops recomputing [+0x20] * [+0x1c], `strb r7, [r0, r6]!`, `strh r7`; the 16-bit
   data pointer loaded once, r8). */
void VertexArray::read(M3GRecord *stream)
{
  uint32 encoding;
  int32 i;
  int32 sum;
  int16 *values;

  Object3D::read(stream);
  bytesPerComponent = stream->readByte();
  if (bytesPerComponent < 1 || bytesPerComponent > 2)
    swv::throwError(SWVE_BAD_FILE);
  componentsPerVertex = stream->readByte();
  if (componentsPerVertex < 2 || componentsPerVertex > 4)
    swv::throwError(SWVE_BAD_FILE);
  encoding = stream->readByte();
  if (encoding > 1)
    swv::throwError(SWVE_BAD_FILE);
  vertexCount = stream->readUInt16();
  if (bytesPerComponent == 1) {
    field_28.setCount(vertexCount * componentsPerVertex);
    sum = 0;
    for (i = 0; i < componentsPerVertex * vertexCount; i++) {
      if (encoding == 1) {
        sum += stream->readByte();
        (field_28.items)[i] = (uint8)sum;
      }
      else
        (field_28.items)[i] = stream->readByte();
    }
  }
  else {
    field_28.setCount(vertexCount * (componentsPerVertex << 1));
    values = ((int16 *)field_28.items);
    sum = 0;
    for (i = 0; i < componentsPerVertex * vertexCount; i++) {
      if (encoding == 1) {
        sum += stream->readInt16();
        values[i] = (int16)sum;
      }
      else
        values[i] = (int16)stream->readInt16();
    }
  }
  field_38 = 1;
}

/* ==== 0x0101FDC4  (file offset 0x1FDC4)  swvVertexArray_SetShortsValue =============================== */
/* JSR-184 1.1, VertexArray.set(firstVertex, numVertices, short[] values) on the VertexArray array: error
   -1300 (IllegalStateException) unless it holds 16-bit components (+0x24 is 2); -1301
   (IllegalArgumentException) for fewer values (length) than numVertices * its components (+0x20); -1101
   (IndexOutOfBoundsException) for a negative firstVertex, one not below the vertex count (+0x1c), or
   firstVertex + numVertices above it (differs from 1.1, whose only limits are firstVertex < 0 and
   firstVertex + numVertices > the count); then the values copied (thunk_swv_memcpy) into the array's
   values (+0x2c) from firstVertex on, and +0x38 set (GUESS: changed). The BREW wrapper
   swvVertexArray_SetShorts checks numVertices < 0 (-1301) and NULL values (-1302). swvVertexArray_SetFixed
   is the engine's own, unchecked form (x.8 values; the MorphingMesh's morphed arrays). Evidence:
   0x0101fdc4 - 0x0101fe4c (`cmp r0, #0x2` / `blne`, `mul r0, r6, r0` / `cmp r0, r8` / `ldrgt r0,
   [0x101fe54]` -1301, the argument Ghidra had dropped, `cmp r5, #0x0` / `cmpge r0, r5` / `ble`, `cmp r1,
   r0` / `ble`, `add r0, r2, r0, lsl #0x1`, `str r0, [r4, #0x38]`). */
void VertexArray::setShorts(int32 firstVertex, int32 numVertices, int32 length, const int16 *values)
{
  int32 components;

  if (bytesPerComponent != 2)
    swv::throwError(SWVE_ILLEGAL_STATE);
  if (numVertices * componentsPerVertex > length)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  if (firstVertex < 0 || vertexCount <= firstVertex ||
      firstVertex + numVertices > vertexCount)
    swv::throwError(SWVE_INDEX_OUT_OF_BOUNDS);
  components = componentsPerVertex;
  memcpy((field_28.items + firstVertex * components * 2), values, (uint32)(numVertices * components * 2));
  field_38 = 1;
}

/* ==== 0x0101FE5C  (file offset 0x1FE5C)  swvVertexArray_SetFixed ===================================== */
/* GUESS: name. The engine's own form of VertexArray.set (swvVertexArray_SetShortsValue,
   swvVertexArray_SetBytesValue): numVertices vertices of the VertexArray array, from firstVertex on, set
   from 32-bit values with 8 fraction bits (x.8 fixed point), each rounded, (value + 0x7f) >> 8 (the shift
   logical), and stored in the array's component size (+0x24: 1 bytes, else 16-bit words; +0x2c the values,
   +0x20 the components): bytes wrapped to 8 bits, or, when clamp is set, saturated at 0xff (a negative
   value too: shifted logically it is large); words always wrapped to 16 bits. Then +0x38 set (GUESS:
   changed), as the two setters do. Nothing is checked: length is not read, and firstVertex is not
   multiplied by the components (it is a component index; the one caller passes 0). The MorphingMesh blend
   swvMorphingMesh_BlendAttribute is the caller: its work buffer (+0xb4, x.8 sums; length its count, values
   its items) into the morphed VertexArray, clamp for the colours (attribute 1). JSR-184 1.1, MorphingMesh
   (Morphing equation) leaves results outside [0, 255] / [0, 65535] undefined; colours saturating and the
   rest wrapping is the engine's choice. Evidence: 0x0101fe5c - 0x0101fef8 (`ldr r3, [sp, #8]` over r3,
   `mul r2, ip, lr`, `cmp lr, #1`, `add lr, ip, r1` / `add lr, ip, r1, lsl #1`, `add ip, ip, #0x7f` / `lsr
   ip, ip, #8` / `andeq ip, ip, #0xff` / `cmp ip, #0xff` / `movhi ip, #0xff` / `strb`, `lsl ip, ip, #8` /
   `lsr ip, ip, #0x10` / `strh`, `str r1, [r0, #0x38]`). */
void VertexArray::setFixed(int32 firstVertex, int32 numVertices, int32 length, const int32 *values, int32 clamp)
{
  int32 count = numVertices * componentsPerVertex;
  uint8 *data = field_28.items;
  uint32 value;
  int32 i;

  if (bytesPerComponent == 1) {
    for (i = 0; i < count; i++) {
      value = (uint32)(values[i] + 0x7f) >> 8;
      if (clamp == 0)
        value &= 0xff;
      else if (value > 0xff)
        value = 0xff;
      data[firstVertex + i] = (uint8)value;
    }
  }
  else {
    for (i = 0; i < count; i++)
      ((uint16 *)data)[firstVertex + i] = (uint16)((uint32)(values[i] + 0x7f) << 8 >> 16);
  }
  field_38 = 1;
}

/* ==== 0x0101FEFC  (file offset 0x1FEFC)  swvVertexArray_SetBytesValue ================================ */
/* JSR-184 1.1, VertexArray.set(firstVertex, numVertices, byte[] values) on the VertexArray array: as
   swvVertexArray_SetShortsValue for 8-bit components (error -1300, IllegalStateException, unless +0x24 is
   1; -1301 for fewer values, length, than numVertices * the components; -1101 for the vertex range, with
   the same extra firstVertex < the count), the values copied a byte each; +0x38 set (GUESS: changed). The
   BREW wrapper swvVertexArray_SetBytes checks numVertices < 0 (-1301) and NULL values (-1302). Evidence:
   0x0101fefc - 0x0101ff80 (`cmp r0, #0x1` / `blne`, `mul` / `cmp r0, r8` / `ldrgt r0, [0x101ff88]` -1301,
   the argument Ghidra had dropped, `cmp r5, #0x0` / `cmpge r0, r5` / `ble`, `add r0, r2, r0`, `str r0,
   [r4, #0x38]`). */
void VertexArray::setBytes(int32 firstVertex, int32 numVertices, int32 length, const int8 *values)
{
  int32 components;

  if (bytesPerComponent != 1)
    swv::throwError(SWVE_ILLEGAL_STATE);
  if (numVertices * componentsPerVertex > length)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  if (firstVertex < 0 || vertexCount <= firstVertex ||
      firstVertex + numVertices > vertexCount)
    swv::throwError(SWVE_INDEX_OUT_OF_BOUNDS);
  components = componentsPerVertex;
  memcpy((field_28.items + firstVertex * components), values, (uint32)(numVertices * components));
  field_38 = 1;
}

/* ==== 0x01020C60  (file offset 0x20C60)  swvVertexArray_SetComponent ================================= */
/* GUESS: name. Writes one component of one vertex of a native VertexArray, the counterpart of
   swvVertexArray_GetComponent: the element vertex * components (+0x20) + component of its values (+0x2c),
   a byte when the component size (+0x24) is 1, a 16-bit word otherwise (JSR-184 1.1, VertexArray:
   component size 1 or 2), value's low 8 or 16 bits (wrapped, not clamped); then +0x38 set (GUESS:
   changed), as the setters do. Nothing is checked. The one caller, swvSkinnedMesh_SkinnedBuffer, stores
   the skinned positions with it (always 16-bit), each a float made an integer (swv_ffix): value is a full
   word (Ghidra had read only its low half). Evidence: 0x01020c60 - 0x01020c8c (`mla r1, ip, r1, r2`, `mul
   r1, r2, r1`, `cmp r2, #1` / `strhne r3, [r1]` / `strbeq r3, [r1]`, `mov r1, #1` / `str r1, [r0,
   #0x38]`). */
void VertexArray::setComponent(int32 vertex, int32 component, int32 value)
{
  int32 size = bytesPerComponent;
  uint8 *element = field_28.items + size * (componentsPerVertex * vertex + component);

  if (size == 1)
    *element = (uint8)value;
  else
    *(int16 *)element = (int16)value;
  field_38 = 1;
}

/* ==== 0x010257FC  (file offset 0x257FC)  swvVertexArray_TransformVertex ============================== */
/* GUESS: name. Transforms vertex index of the VertexArray array (+0x20 its components, 2 or 3; +0x24 the
   bytes per component, 1 or 2; +0x2c the values) by the engine fixed-point matrix (swv_types.h) into out
   (x, y, z) and, when w is not NULL, *w. Without w and with 3 components: swvFixedMatrix_TransformByte3 /
   swvFixedMatrix_TransformShort3 (tail jumps). Otherwise 2 components: out[2] = 0 and
   swvFixedMatrix_TransformByte2 / swvFixedMatrix_TransformShort2 (tail jumps; they write *w, so a NULL w
   with 2 components would write at address 0: no caller does it, GUESS); 3 components:
   swvFixedMatrix_TransformBytes3 / swvFixedMatrix_TransformShorts3 with a count of 1. Ghidra had pasted
   the four tail-jumped routines in and dropped the count. Callers: the mesh vertex routines
   swvVertexStage_Normal, swvVertexStage_TexCoord, swvVertexStage_EyeVertex and swvVertexStage_Vertex (each
   with the mesh's VertexArray, +4; out +0x94 + index * 12; w +0xb4 + index * 4 or NULL). Evidence:
   0x010257fc - 0x010258cc (`cmp lr, #0` / `cmpeq r4, #3` / `bne`, `cmp ip, #1` / `addne r1, r1, r2, lsl
   #1` / `addeq r1, r1, r2`, `bne 0x01025270` / `beq 0x010251ec`; `add r6, r3, #8` / `streq r5, [r6]` /
   `beq 0x01024d84`, `beq 0x01024e18`; `mov r3, #1` / `str r3, [sp]` / `bl 0x0102501c`, `bl 0x01025104`).
   */
void VertexArray::transformVertex(int32 index, const int32 *matrix, int32 *out, int32 *w) const
{
  int32 components = componentsPerVertex;
  int32 offset = index * components;
  const uint8 *values = field_28.items;

  if (w == NULL && components == 3) {
    if (bytesPerComponent == 1)
      swv::fixedMatrixTransformByte3(matrix, (const int8 *)(values + offset), out);
    else
      swv::fixedMatrixTransformShort3(matrix, (const int16 *)(values + offset * 2), out);
  }
  else if (bytesPerComponent == 1) {
    if (components == 2) {
      out[2] = 0;
      swv::fixedMatrixTransformByte2(matrix, (const int8 *)(values + offset), out, w);
    }
    else
      swv::fixedMatrixTransformBytes3(matrix, (const int8 *)(values + offset), out, w, 1);
  }
  else {
    if (components == 2) {
      out[2] = 0;
      swv::fixedMatrixTransformShort2(matrix, (const int16 *)(values + offset * 2), out, w);
    }
    else
      swv::fixedMatrixTransformShorts3(matrix, (const int16 *)(values + offset * 2), out, w, 1);
  }
}

/* ==== 0x010258D0  (file offset 0x258D0)  swvVertexArray_TransformRange =============================== */
/* GUESS: name. Transforms the vertices first .. end - 1 of a VertexArray array (+0x20 components, +0x24
   bytes a component, +0x2c the values; swv_types.h) by the engine fixed-point matrix matrix into the
   12-byte vectors out (from out + first * 3) and, with w, the w words (from w + first). No w and 3
   components: x, y, z only, a vertex at a time (swvFixedMatrix_TransformByte3 /
   swvFixedMatrix_TransformShort3). Otherwise 2 components a vertex at a time with z cleared first
   (swvFixedMatrix_TransformByte2 / swvFixedMatrix_TransformShort2), else the whole run in one call
   (swvFixedMatrix_TransformBytes3 / swvFixedMatrix_TransformShorts3 with the count end - first); w is
   offset even when NULL, as the binary does. Called by swvVertexStage_TransformAll (all at once, or one
   vertex per call with its bone set's matrix). Evidence: 0x010258d0 - 0x01025a4c (`add ip, r1, r1, lsl #1`
   / `add r4, r2, ip, lsl #2`, `cmp r3, #0` / `cmpeq r2, #3`, `mul lr, r1, r2`, `add r5, ip, lr` / `addne
   r5, ip, lr, lsl #1`, `bl 0x010251ec` / `bl 0x01025270` with `add r5, r5, #3` / `#6`, `add r5, r3, r1,
   lsl #2`, `sub r3, r7, r1`, `str sl, [r4, #8]` / `bl 0x01024d84` / `bl 0x01024e18`, `str r3, [sp]` / `bl
   0x0102501c` / `bl 0x01025104`). Verified against the binary under emulation (unicorn, callees stubbed):
   4,000 cases, the same. */
void VertexArray::transformRange(int32 first, int32 end, const int32 *matrix, int32 *out, int32 *w) const
{
  int32 components = componentsPerVertex;
  const uint8 *values = field_28.items;
  int32 offset = first * components;
  const int8 *bytes;
  const int16 *shorts;
  int32 i;

  out += first * 3;
  if (w == NULL && components == 3) {
    if (bytesPerComponent == 1) {
      bytes = (const int8 *)values + offset;
      for (i = first; i < end; i++) {
        swv::fixedMatrixTransformByte3(matrix, bytes, out);
        bytes += 3;
        out += 3;
      }
    }
    else {
      shorts = (const int16 *)values + offset;
      for (i = first; i < end; i++) {
        swv::fixedMatrixTransformShort3(matrix, shorts, out);
        shorts += 3;
        out += 3;
      }
    }
  }
  else {
    w += first;
    if (bytesPerComponent == 1) {
      bytes = (const int8 *)values + offset;
      if (components == 2)
        for (i = first; i < end; i++) {
          out[2] = 0;
          swv::fixedMatrixTransformByte2(matrix, bytes, out, w);
          bytes += 2;
          out += 3;
          w++;
        }
      else
        swv::fixedMatrixTransformBytes3(matrix, bytes, out, w, end - first);
    }
    else {
      shorts = (const int16 *)values + offset;
      if (components == 2)
        for (i = first; i < end; i++) {
          out[2] = 0;
          swv::fixedMatrixTransformShort2(matrix, shorts, out, w);
          shorts += 2;
          out += 3;
          w++;
        }
      else
        swv::fixedMatrixTransformShorts3(matrix, shorts, out, w, end - first);
    }
  }
}

/* ==== 0x01026160  (file offset 0x26160)  swvVertexArray_GetType ====================================== */
/* A routine Ghidra has no function for, reached only through the this-adjusting thunk at 0x010021A4 (`sub
   r0, r0, #4` / `b`), slot +0x4 of the VertexArray's second engine vtable 0x0100217C (the object's +4; its
   first, 0x01002174: the destructor 0x0102A4CC, slot +0x4 swvM3G_ReadVertexArray; the tables stored by
   swvVertexArray_Construct); written from its disassembly (0x01026160 - 0x01026164). GUESS: name. The
   VertexArray's getType: returns 20 (SWVT_VERTEXARRAY, SwerveObjectType; the M3G ObjectType of the class,
   M3G file format section 12). object is not read. Evidence: `mov r0, #0x14` / `bx lr`. */
int32 VertexArray::getType() const
{
  return SWVT_VERTEXARRAY;
}

/* ==== 0x010286DC  (file offset 0x286DC)  swvVertexArray_Construct ==================================== */
/* GUESS: name. The VertexArray constructor (swv_types.h, VertexArray): the Object3D part
   (swvObject3D_Construct), the tables 0x01002174 at +0 and 0x0100217C at +4; the vertex count, components
   and bytes per component (+0x1c .. +0x24) 0; the values (+0x28, an embedded engine array: its base table
   0x01001EAC, then 0x01001FAC; +0x2c .. +0x34 0); +0x38 1 (changed) and +0x3c 0. Evidence: 0x010286dc -
   0x01028744 (`mov r4, r0` / `bl 0x01027c34`, the literals 0x01028748 / 0x0102874c / 0x01028750 /
   0x01028754, the stores in this order, `mov r0, #1` / `str r0, [r4, #0x38]`, `mov r0, r4`). Returns the
   object (r0; the callers do not read it). Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases with the others of its round, the same. */
VertexArray::VertexArray()
{
  vertexCount = 0;
  componentsPerVertex = 0;
  bytesPerComponent = 0;
  field_28.items = 0;
  field_28.count = 0;
  field_38 = 1;
  field_28.capacity = 0;
  largestMagnitude = 0;
}

/* ==== 0x0102A4CC  (file offset 0x2A4CC)  swvVertexArray_Destroy ====================================== */
/* GUESS: name. The VertexArray's destructor (slot +0 of its table 0x01002174; swv_types.h, VertexArray,
   class 29). Unlike the other class destructors it does not store its own tables first. The values (+0x28,
   a byte array, its items +0x2c) torn down inline as swvByteArray_Destroy does (its vtable 0x01001FAC, the
   items freed and, when the count +0x30 is -1, the new buffer +0x34; then the root table 0x0100203C); then
   the Object3D part (swvObject3D_Destroy, 0) and, when deleting is set, the array freed (helper_free's
   second entry, 0x0102990c; a tail jump at 0x0102a524). Evidence: 0x0102a4cc - 0x0102a528 (`add r4, r0,
   #0x28` / `str r0, [r4]`, `ldr r0, [r4, #4]` / `bl 0x01029908`, `cmn r0, #1` / `bleq 0x01029908`, `str
   r0, [r4]`, `bl 0x01029a54`, `cmp r6, #0` / `bne 0x0102990c`). Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases, the same. */
VertexArray::~VertexArray()
{
}

/* ==== 0x0103CA64  (file offset 0x3CA64)  swvVertexArray_Init ========================================= */
/* GUESS: name. ISwerveObject slot 18 (+0x48) of VertexArray (JSR-184 1.1, VertexArray(numVertices,
   numComponents, componentSize): the constructor's arguments): in an error frame, error -1301
   (IllegalArgumentException) unless numVertices is in [1, 65535], numComponents in [2, 4] and
   componentSize in [1, 2], as the spec; then swvVertexArray_InitValue on the native object (pNative
   less 4). Returns 0, or on an error its result code (swv_ErrorToResult). Evidence: 0x0103ca64 -
   0x0103cb08 (`sub r0, r4, #1` / `subs ip, r0, #0xff00` / `subshs ip, ip, #0xfe` / `blhi swv_Throw`:
   numVertices - 1 above 0xfffe unsigned, `sub r0, r5, #2` / `cmp r0, #2` / `blhi`, `sub r0, r6, #1` /
   `cmp r0, #1` / `blhi`, `bl 0x01008144`). */
int32 api::VertexArray_Init(ISwerveObject *po, int32 vertexCount, int32 componentCount, int32 componentSize)
{
  int32 result = 0;
  int32 error;
  VertexArray *array;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    if ((uint32)(vertexCount - 1) > 0xfffe)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    if ((uint32)(componentCount - 2) > 2)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    if ((uint32)(componentSize - 1) > 1)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    array = static_cast<VertexArray *>((RootInterface *)po->pNative);
    array->init(vertexCount, componentCount, componentSize);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103CB10  (file offset 0x3CB10)  swvVertexArray_SetShorts ==================================== */
/* GUESS: name. ISwerveObject slot 19 (+0x4c) of VertexArray (JSR-184 1.1, VertexArray.set(int, int,
   short[])): in an error frame, error -1301 (IllegalArgumentException) for a negative numVertices and
   -1302 (NullPointerException) for a NULL values array, as the spec; then swvVertexArray_SetShortsValue
   on the native object (pNative less 4, NULL kept) with firstVertex, numVertices, the array's length
   and the values (the range checks against the vertex count are swvVertexArray_SetShortsValue's).
   Returns 0, or on an error its result code (swv_ErrorToResult). Evidence: 0x0103cb10 - 0x0103cba0
   (`ldr r0, [r8, #4]` / `subne r8, r0, #4`, `cmp r4, #0` / `bllt swv_Throw`, `cmp r5, #0` / `bleq
   swv_Throw`, `str r5, [sp]` / `bl 0x0101fdc4`). */
int32 api::VertexArray_SetShorts(ISwerveObject *po, int32 firstVertex, int32 numVertices, int32 length, const int16 *values)
{
  int32 result = 0;
  int32 error;
  VertexArray *array;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    array = static_cast<VertexArray *>((RootInterface *)po->pNative);
    if (numVertices < 0)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    if (values == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    array->setShorts(firstVertex, numVertices, length, values);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103CBAC  (file offset 0x3CBAC)  swvVertexArray_SetBytes ===================================== */
/* GUESS: name. ISwerveObject slot 20 (+0x50) of VertexArray (JSR-184 1.1, VertexArray.set(int, int,
   byte[])): in an error frame, error -1301 (IllegalArgumentException) for a negative numVertices and
   -1302 (NullPointerException) for a NULL values array, as the spec; then swvVertexArray_SetBytesValue
   on the native object (pNative less 4, NULL kept) with firstVertex, numVertices, the array's length
   and the values (the range checks against the vertex count are swvVertexArray_SetBytesValue's).
   Returns 0, or on an error its result code (swv_ErrorToResult). Evidence: 0x0103cbac - 0x0103cc3c
   (`ldr r0, [r8, #4]` / `subne r8, r0, #4`, `cmp r4, #0` / `bllt swv_Throw`, `cmp r5, #0` / `bleq
   swv_Throw`, `str r5, [sp]` / `bl 0x0101fefc`). */
int32 api::VertexArray_SetBytes(ISwerveObject *po, int32 firstVertex, int32 numVertices, int32 length, const int8 *values)
{
  int32 result = 0;
  int32 error;
  VertexArray *array;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    array = static_cast<VertexArray *>((RootInterface *)po->pNative);
    if (numVertices < 0)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    if (values == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    array->setBytes(firstVertex, numVertices, length, values);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

}   /* namespace swv */
