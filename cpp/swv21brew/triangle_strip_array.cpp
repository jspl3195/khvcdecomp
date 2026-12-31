/* triangle_strip_array.cpp - TriangleStripArray */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01007864  (file offset 0x07864)  swvTriangleStripArray_Clone ================================= */
/* GUESS: name. The TriangleStripArray's duplicate (JSR-184 1.1, Object3D.duplicate), slot +0x10 of its
   engine vtable 0x01002454: a new TriangleStripArray (swv_New_2(0x48), swvTriangleStripArray_Construct)
   held on the cleanup stack while the Object3D part (swvObject3D_CopyFrom), the words +0x1c and +0x20, the
   halfword +0x24 and the two halfword arrays (+0x28, +0x38; GUESS: the indices and the strip lengths) are
   copied (swvArray_Assign); then taken off and returned. Ghidra had given it three phantom parameters.
   Evidence: 0x01007864 - 0x010078f0 (`mov r0, #0x48` / `bl 0x0102cbe0`, `blne 0x010290c4`, `bl 0x0100f8e8`
   / `bl 0x0101807c`, `bl 0x01006518`, the +0x1c / +0x20 copies, `ldrh r0, [r5, #0x24]` / `strh r0, [r4,
   #0x24]`, two `bl 0x010279ec` on +0x28 and +0x38, `bl 0x0100f8e8` / `bl 0x0101715c`, `mov r0, r4`).
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
Object3D *TriangleStripArray::clone()
{
  TriangleStripArray *copy = (TriangleStripArray *)(operator new(0x48));

  if (copy != NULL)
    new (copy) TriangleStripArray();
  if (copy != NULL)
    swv::cleanupStack()->push(copy);
  copy->copyFrom(this);
  copy->field_1c = field_1c;
  copy->implicit = implicit;
  copy->firstIndex = firstIndex;
  copy->indices.assign((const uint8 * ) & indices);
  copy->stripLengths.assign((const uint8 * ) & stripLengths);
  if (copy != NULL)
    swv::cleanupStack()->pop(copy);
  return copy;
}

/* ==== 0x0100844C  (file offset 0x0844C)  swvTriangleStripArray_InitExplicitValue ===================== */
/* JSR-184 1.1, TriangleStripArray(int[] indices, int[] stripLengths), native: error -1301
   (IllegalArgumentException; swv_Throw, which does not return) for no strips; the array marked explicit
   (+0x20 = 0); the index array (+0x28, an engine dynamic array: items +0x2c) sized to indexCount
   (swvArray_SetCount) and each index stored as 16 bits, error -1101 (IndexOutOfBoundsException) for one
   above 65535 (unsigned, so a negative one too), the largest kept at +0x1c (from 0); the strip-length
   array (+0x38, items +0x3c) sized to stripCount and each length stored as 16 bits, error -1301 for one
   under 3; last error -1301 when the lengths add up to more than indexCount (a tail jump in the binary,
   here a call). All as the spec says. Evidence: 0x0100844c - 0x01008534 (`cmp r3, #0` / `blle 0x0102f7e0`,
   `str r4, [r5, #0x20]`, `add r0, r5, #0x28` / `bl 0x01023184`, `subs ip, r0, #0xff00` / `subshs ip, ip,
   #0xff` / `blhi 0x0102f7e0`, `strhi r0, [r5, #0x1c]`, `strh r1, [r0]`, `add r0, r5, #0x38` / `bl
   0x01023184`, `cmp r0, #3` / `bllt`, `cmp r7, r8` / `bgt 0x0102f7e0`). Verified against the binary under
   emulation (see swvTriangleStripArray_InitImplicitValue). */
void TriangleStripArray::initExplicit(int32 indexCount, const int32 *indices, int32 stripCount, const int32 *stripLengths)
{
  int32 i;
  int32 total;

  if (stripCount <= 0)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  implicit = 0;
  this->indices.setCount(indexCount);
  field_1c = 0;
  for (i = 0; i < indexCount; i++) {
    if ((uint32)indices[i] > 0xffff)
      swv::throwError(SWVE_INDEX_OUT_OF_BOUNDS);
    if ((uint32)indices[i] > field_1c)
      field_1c = (uint32)indices[i];
    ((uint16 *)this->indices.items)[i] = (int16)indices[i];
  }
  this->stripLengths.setCount(stripCount);
  total = 0;
  for (i = 0; i < stripCount; i++) {
    if (stripLengths[i] < 3)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    ((uint16 *)this->stripLengths.items)[i] = (int16)stripLengths[i];
    total += stripLengths[i];
  }
  if (total > indexCount)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
}

/* ==== 0x01008540  (file offset 0x08540)  swvTriangleStripArray_InitImplicitValue ===================== */
/* JSR-184 1.1, TriangleStripArray(int firstIndex, int[] stripLengths), native: error -1101
   (IndexOutOfBoundsException; swv_Throw, which does not return) for a negative firstIndex, -1301
   (IllegalArgumentException) for no strips; the array marked implicit (+0x20 = 1), firstIndex kept as 16
   bits (+0x24); the strip-length array (+0x38, an engine dynamic array: items +0x3c) sized to stripCount
   (swvArray_SetCount) and each length stored as 16 bits, error -1301 for one under 3; then the last index
   (firstIndex plus the lengths, less 1) error -1101 above 65535 (unsigned), else kept at +0x1c. Differs
   from the spec by one: it throws for firstIndex + sum(stripLengths) > 65535, here only above 65536.
   Evidence: 0x01008540 - 0x010085dc (`cmp r1, #0` / `bllt 0x0102f7e0`, `cmp r7, #0` / `blle`, `mov r0, #1`
   / `str r0, [r5, #0x20]`, `strh r6, [r5, #0x24]`, `add r0, r5, #0x38` / `bl 0x01023184`, `add r6, r0, r6`
   / `cmp r0, #3` / `bllt`, `strh r1, [r0]`, `sub r4, r6, #1`, `subs ip, r4, #0xff00` / `subshs ip, ip,
   #0xff` / `blhi`, `str r4, [r5, #0x1c]`). Verified with swvSkinnedMesh_GetSkeleton, the
   TriangleStripArray slots and swvTriangleStripArray_InitExplicitValue against the binary under emulation
   (unicorn, every callee stubbed, error frames entered and failed): 8,000 cases, every call, its
   arguments, the stores and the result the same, 0 mismatches. */
void TriangleStripArray::initImplicit(int32 firstIndex, int32 stripCount, const int32 *stripLengths)
{
  int32 i;
  int32 end = firstIndex;

  if (firstIndex < 0)
    swv::throwError(SWVE_INDEX_OUT_OF_BOUNDS);
  if (stripCount <= 0)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  implicit = 1;
  this->firstIndex = (int16)firstIndex;
  this->stripLengths.setCount(stripCount);
  for (i = 0; i < stripCount; i++) {
    end += stripLengths[i];
    if (stripLengths[i] < 3)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    ((uint16 *)this->stripLengths.items)[i] = (int16)stripLengths[i];
  }
  if ((uint32)(end - 1) > 0xffff)
    swv::throwError(SWVE_INDEX_OUT_OF_BOUNDS);
  field_1c = (uint32)(end - 1);
}

/* ==== 0x0100EAA4  (file offset 0x0EAA4)  swvTriangleStripArray_New =================================== */
/* GUESS: name. The type factory's routine for type 11, the TriangleStripArray
   (swvFactoryTable_RegisterTypes registers it; swvFactory_New(11) jumps to it): a native
   TriangleStripArray, swv_New_2(0x48) (r1 set to 0, which swv_New_2 does not read) and, when that is not
   NULL, its constructor swvTriangleStripArray_Construct; returns it. Ghidra had typed it int. Evidence:
   0x0100eaa4 - 0x0100eac4 (`mov r1, #0` / `mov r0, #0x48` / `bl 0x0102cbe0`, `movs r4, r0` / `movne r0,
   r4` / `blne 0x010290c4`, `mov r0, r4`). Verified against the binary under emulation (unicorn, callees
   stubbed): 3,600 cases with the others of its round, the same. */
TriangleStripArray *TriangleStripArray::create()
{
  TriangleStripArray *object = (TriangleStripArray *)(operator new(0x48));

  if (object != NULL)
    new (object) TriangleStripArray();
  return object;
}

/* ==== 0x0101F3E4  (file offset 0x1F3E4)  swvM3G_ReadTriangleStripArray =============================== */
/* M3G file format section 11.27, TriangleStripArray (ObjectType 11): reads the record into the native
   TriangleStripArray strips: the Object3D part (the IndexBuffer's superclass data;
   thunk_swvM3G_ReadObject3D), the encoding (a Byte: 0 .. 2 or 0x80 .. 0x82, else -1202, the file is bad;
   +0x20 = 1 for the implicit ones, bit 7 clear), the highest index +0x1c (0 first); implicit: startIndex
   (+0x24, 16 bits) as a UInt32 (error -1101 above 0xffff), a Byte or a UInt16; explicit: the indices array
   (+0x28, its data +0x2c, 16-bit entries; swvM3G_ReadCount with 4, 1 or 2 bytes an element, sized by
   swvArray_SetCount), each a UInt32 (-1101 above 0xffff), a Byte or a UInt16, +0x1c the highest. Then the
   stripLengths (UInt32[] into the 16-bit array +0x38, its data +0x3c and count +0x40;
   swvM3G_ReadUInt32ArrayAsHalfwords with -1: the count read first): -1202 for a strip shorter than 3, or
   when the lengths add up to fewer than the explicit indices (+0x30, the indices' count); for implicit
   indices the highest is startIndex + the sum - 1. Evidence: 0x0101f3e4 - 0x0101f634 (r0 and r1 kept for
   the thunk: Ghidra had dropped them; `subhi r0, r6, #0x80` / `cmphi r0, #2` / `blhi`, `bic r0, r0, r6,
   lsr #7`; `subs r12, r0, #0xff00` / `subcss r12, r12, #0xff` / `blhi` the -1101; `strcc` / `strhi` the
   highest; `cmp r0, #3` / `blcc`, `cmp r0, r6` / `blgt`). */
void TriangleStripArray::read(M3GRecord *stream)
{
  uint32 encoding;
  uint32 index;
  int32 count;
  int32 i;
  int32 sum;

  Object3D::read(stream);
  encoding = stream->readByte();
  if (encoding > 2 && encoding - 0x80 > 2)
    swv::throwError(SWVE_BAD_FILE);
  implicit = ~(encoding >> 7) & 1;
  field_1c = 0;
  if (encoding == 0x80) {
    count = stream->readCount(4);
    indices.setCount(count);
    for (i = 0; i < count; i++) {
      index = stream->readUInt32();
      if (index > 0xffff)
        swv::throwError(SWVE_INDEX_OUT_OF_BOUNDS);
      if (field_1c < index)
        field_1c = index;
      ((uint16 *)indices.items)[i] = (uint16)index;
    }
  }
  else if (encoding == 0x81) {
    count = stream->readCount(1);
    indices.setCount(count);
    for (i = 0; i < count; i++) {
      index = stream->readByte();
      ((uint16 *)indices.items)[i] = (uint16)index;
      if (index > field_1c)
        field_1c = index;
    }
  }
  else if (encoding == 0x82) {
    count = stream->readCount(2);
    indices.setCount(count);
    for (i = 0; i < count; i++) {
      index = stream->readUInt16();
      ((uint16 *)indices.items)[i] = (uint16)index;
      if (index > field_1c)
        field_1c = index;
    }
  }
  else if (encoding == 0) {
    index = stream->readUInt32();
    if (index > 0xffff)
      swv::throwError(SWVE_INDEX_OUT_OF_BOUNDS);
    firstIndex = (uint16)index;
  }
  else if (encoding == 1)
    firstIndex = stream->readByte();
  else if (encoding == 2)
    firstIndex = (uint16)stream->readUInt16();
  stream->readUInt32ArrayAsHalfwords(&stripLengths, -1);
  sum = 0;
  count = stripLengths.count;
  for (i = 0; i < count; i++) {
    if (((uint16 *)stripLengths.items)[i] < 3)
      swv::throwError(SWVE_BAD_FILE);
    sum += ((uint16 *)stripLengths.items)[i];
  }
  if (indices.count > sum)
    swv::throwError(SWVE_BAD_FILE);
  if (implicit != 0)
    field_1c = firstIndex + sum - 1;
}

/* ==== 0x010261A0  (file offset 0x261A0)  swvTriangleStripArray_GetType =============================== */
/* A routine Ghidra has no function for, reached only through the this-adjusting thunk at 0x01002484 (`sub
   r0, r0, #4` / `b`), slot +0x4 of the TriangleStripArray's second engine vtable 0x0100245C (the object's
   +4; its first, 0x01002454: the destructor swvTriangleStripArray_Destroy, slot +0x4
   swvM3G_ReadTriangleStripArray; the tables stored by swvTriangleStripArray_Construct); written from its
   disassembly (0x010261a0 - 0x010261a4). GUESS: name. The TriangleStripArray's getType: returns 11
   (SWVT_TRIANGLESTRIPARRAY, SwerveObjectType; the M3G ObjectType of the class, M3G file format section
   12). object is not read. Evidence: `mov r0, #0xb` / `bx lr`. */
int32 TriangleStripArray::getType() const
{
  return SWVT_TRIANGLESTRIPARRAY;
}

/* ==== 0x010290C4  (file offset 0x290C4)  swvTriangleStripArray_Construct ============================= */
/* GUESS: name. The TriangleStripArray constructor: the IndexBuffer part (swvIndexBuffer_Construct), the
   tables 0x01002454 at +0 and 8 bytes on at +4; +0x20 1 (implicit: swvTriangleStripArray_InitExplicitValue
   sets 0), the halfword +0x24 0, and the two halfword arrays +0x28 (the indices) and +0x38 (the strip
   lengths; swvHalfwordArray_Construct). Evidence: 0x010290c4 - 0x01029108 (`mov r4, r0` / `bl 0x01028430`,
   the literal 0x0102910c, `mov r0, #1` / `str r0, [r4, #0x20]`, `strh r0, [r4, #0x24]`, `add r0, r4,
   #0x28` / `bl 0x01027e6c`, `add r0, r4, #0x38` / `bl 0x01027e6c`, `mov r0, r4`). Returns the object (r0;
   the callers do not read it). Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases with the others of its round, the same. */
TriangleStripArray::TriangleStripArray()
{
  implicit = 1;
  firstIndex = 0;
}

/* ==== 0x0102B324  (file offset 0x2B324)  swvTriangleStripArray_Destroy =============================== */
/* GUESS: name. A routine Ghidra has no function for, and which swv21brew.c lacked until now
   (CreateHandWrittenFunctions.java makes it), slot +0x0 of the engine vtable 0x01002454: the
   TriangleStripArray's destructor (constructor swvTriangleStripArray_Construct). Its two tables stored
   again; its two halfword arrays destroyed, the strip lengths (+0x38) then the indices (+0x28;
   swvHalfwordArray_Destroy, deleting 0); the index buffer part (swvIndexBuffer_Destroy, 0) and, when
   deleting is set, the array freed (helper_free's second entry, 0x0102990c; a tail jump at 0x0102b374).
   Evidence: 0x0102b324 - 0x0102b378 (`str r0, [r4]` / `str r0, [r4, #4]`, `add r0, r4, #0x38` / `bl
   0x01029f10`, `add r0, r4, #0x28` / `bl 0x01029f10`, `bl 0x0102a154`, `cmp r5, #0` / `bne 0x0102990c`;
   the literal 0x0102b37c). Verified against the binary under emulation (unicorn, callees stubbed): 3,000
   cases with the other nine, the same. */
TriangleStripArray::~TriangleStripArray()
{
}

/* ==== 0x0103C8AC  (file offset 0x3C8AC)  swvTriangleStripArray_InitExplicit ========================== */
/* JSR-184 1.1, TriangleStripArray(int[] indices, int[] stripLengths), the explicit-index constructor:
   ISwerveObject slot 19 (+0x4c) of TriangleStripArray (kh_types.h SwerveTriangleStripArrayVtbl): in an
   error frame, error -1302 (NullPointerException, as the spec says; swv_Throw, which does not return) for
   NULL indices, then for NULL stripLengths, then swvTriangleStripArray_InitExplicitValue(the native array,
   indexCount, indices, stripCount, stripLengths). Returns 0, or on an error its result code
   (swv_ErrorToResult). Evidence: 0x0103c8ac - 0x0103c93c (`mov r6, #0` the result, `ldr r5, [sp, #0xb0]`
   stripLengths, `cmp r4, #0` / `bleq 0x0102f7e0`, `cmp r5, #0` / `bleq 0x0102f7e0`, `str r5, [sp]`, `bl
   0x0100844c`, `bl 0x0103976c` / `mov r6, r0`). Verified against the binary under emulation (see
   swvTriangleStripArray_InitImplicitValue). */
int32 api::TriangleStripArray_InitExplicit(ISwerveObject *po, int32 indexCount, const IndexBuffer *indices, int32 stripCount, const int32 *stripLengths)
{
  int32 result = 0;
  int32 error;
  TriangleStripArray *array;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    if (indices == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    if (stripLengths == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    array = static_cast<TriangleStripArray *>((RootInterface *)po->pNative);
    array->initExplicit(indexCount, (const int32 *)indices, stripCount, stripLengths);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103C944  (file offset 0x3C944)  swvTriangleStripArray_InitImplicit ========================== */
/* JSR-184 1.1, TriangleStripArray(int firstIndex, int[] stripLengths), the implicit-index constructor:
   ISwerveObject slot 18 (+0x48) of TriangleStripArray (kh_types.h SwerveTriangleStripArrayVtbl): in an
   error frame, error -1302 (NullPointerException, as the spec says; swv_Throw, which does not return) for
   NULL stripLengths, then swvTriangleStripArray_InitImplicitValue(the native array, firstIndex,
   stripCount, stripLengths). Returns 0, or on an error its result code (swv_ErrorToResult). Evidence:
   0x0103c944 - 0x0103c9bc (`mov r5, #0` the result, `cmp r4, #0` / `ldreq r0` -1302 / `bleq 0x0102f7e0`,
   `ldr r0, [r7, #4]` / `subne r0, r0, #4`, `bl 0x01008540`, `bl 0x0103976c` / `mov r5, r0`). Verified
   against the binary under emulation (see swvTriangleStripArray_InitImplicitValue). */
int32 api::TriangleStripArray_InitImplicit(ISwerveObject *po, int32 firstIndex, int32 stripCount, const int32 *stripLengths)
{
  int32 result = 0;
  int32 error;
  TriangleStripArray *array;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    if (stripLengths == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    array = static_cast<TriangleStripArray *>((RootInterface *)po->pNative);
    array->initImplicit(firstIndex, stripCount, stripLengths);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

}   /* namespace swv */
