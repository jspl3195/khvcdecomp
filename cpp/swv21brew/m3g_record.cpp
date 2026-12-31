/* m3g_record.cpp - M3GRecord */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01019618  (file offset 0x19618)  swvM3G_ReadBoolean ========================================== */
/* GUESS: name. M3G file format section 2.2: a Boolean, one byte that must be 0 or 1 (else error -1101,
   SWVE_INDEX_OUT_OF_BOUNDS as the binary has it); returns 0 or 1. Evidence: 0x01019618 - 0x01019638 (`and
   r4, r0, #0xff` / `bics r0, r4, #1` / `ldrne r0, =-1101` / `blne 0x0102f7e0`, `movs r0, r4` / `movne r0,
   #1`). Verified against the binary under emulation (unicorn, callees stubbed): 7,000 cases with the
   others of its round, the same. */
int32 M3GRecord::readBoolean()
{
  uint32 value = nextByte() & 0xff;

  if ((value & ~1u) != 0)
    swv::throwError(SWVE_INDEX_OUT_OF_BOUNDS);
  return value != 0;
}

/* ==== 0x01019640  (file offset 0x19640)  swvM3G_ReadByte ============================================= */
/* GUESS: name. M3G file format section 2.2: a Byte, swvM3GRecord_ReadByte's, masked to 8 bits (`and r0,
   r0, #0xff`). Evidence: 0x01019640 - 0x0101964c. Verified against the binary under emulation (unicorn,
   callees stubbed): 7,000 cases with the others of its round, the same. */
uint8 M3GRecord::readByte()
{
  return (uint8)(nextByte() & 0xff);
}

/* ==== 0x01019650  (file offset 0x19650)  swvM3G_ReadColor ============================================ */
/* GUESS: name. M3G file format section 2.2: a ColorRGB (withAlpha 0) or ColorRGBA, the bytes red, green,
   blue (and alpha) stored at colour[2], [1], [0] (and [3]): the engine's 0xAARRGGBB word in memory. No
   result (r0 is the last byte): void. Evidence: 0x01019650 - 0x01019694 (`strb r0, [r4, #2]`, `[r4, #1]`,
   `[r4]`, `cmp r6, #0` / `popeq`, `strb r0, [r4, #3]`). Verified against the binary under emulation
   (unicorn, callees stubbed): 7,000 cases with the others of its round, the same. */
void M3GRecord::readColor(uint8 *colour, int32 withAlpha)
{
  colour[2] = nextByte();
  colour[1] = nextByte();
  colour[0] = nextByte();
  if (withAlpha == 0)
    return;
  colour[3] = nextByte();
}

/* ==== 0x01019698  (file offset 0x19698)  swvM3G_ReadCount ============================================ */
/* GUESS: name. An array's element count (a UInt32, swvM3G_ReadUInt32), checked against the record: error
   -1200 (SWVE_END_OF_DATA) when count * elementSize (32-bit) is at least the record's Length (+0xc).
   Returns the count. Ghidra had shown three more arguments at its callers. Evidence: 0x01019698 -
   0x010196c4 (`bl 0x01019abc`, `mul r0, r6, r0`, `ldr r1, [r5, #0xc]` / `cmp r1, r0` / `ldrls r0, =-1200`
   / `blls 0x0102f7e0`). Verified against the binary under emulation (unicorn, callees stubbed): 7,000
   cases with the others of its round, the same. */
uint32 M3GRecord::readCount(int32 elementSize)
{
  uint32 count = readUInt32();

  if (field_04.count <= (uint32)elementSize * count)
    swv::throwError(SWVE_END_OF_DATA);
  return count;
}

/* ==== 0x010196CC  (file offset 0x196CC)  swvM3G_ReadByteInRange ====================================== */
/* GUESS: name. A Byte that must lie strictly between above and below (an enumeration's values: error
   -1202, SWVE_BAD_FILE, otherwise). Returns it. Evidence: 0x010196cc - 0x010196fc (`and r4, r0, #0xff` /
   `cmp r4, r5` / `bls`, `cmp r4, r6` / `blo`, `ldr r0, =-1202` / `bl 0x0102f7e0`). Verified against the
   binary under emulation (unicorn, callees stubbed): 7,000 cases with the others of its round, the
   same. */
uint8 M3GRecord::readByteInRange(uint32 above, uint32 below)
{
  uint32 value = nextByte() & 0xff;

  if (value <= above || value >= below)
    swv::throwError(SWVE_BAD_FILE);
  return (uint8)value;
}

/* ==== 0x01019704  (file offset 0x19704)  swvM3G_ReadUInt32ArrayAsHalfwords =========================== */
/* GUESS: name. Reads count UInt32 (a count below 0: swvM3G_ReadCount's, 4 bytes each, first) into the
   engine halfword array array (swvArray_SetCount sizes it; +4 its items), each kept as its low 16 bits:
   the TriangleStripArray's stripLengths (M3G file format section 11.21). No result: void. Evidence:
   0x01019704 - 0x01019760 (`cmp r2, #0` / `bge`, `mov r1, #4` / `bl 0x01019698`, `bl 0x01023184`, `bl
   0x01019abc` / `ldr r1, [r6, #4]` / `add r1, r1, r4, lsl #1` / `strh r0, [r1]`). Verified against the
   binary under emulation (unicorn, callees stubbed): 7,000 cases with the others of its round, the same.
   */
void M3GRecord::readUInt32ArrayAsHalfwords(Array *array, int32 count)
{
  int32 i;

  if (count < 0)
    count = (int32)readCount(4);
  array->setCount(count);
  for (i = 0; i < count; i++)
    ((uint16 *)array->items)[i] = (uint16)readUInt32();
}

/* ==== 0x01019764  (file offset 0x19764)  swvM3G_ReadInt16 ============================================ */
/* GUESS: name. M3G file format section 2.2: an Int16, swvM3G_ReadUInt16's sign-extended (`lsl` / `asr`
   16). Evidence: 0x01019764 - 0x01019774. Verified against the binary under emulation (unicorn, callees
   stubbed): 7,000 cases with the others of its round, the same. */
int16 M3GRecord::readInt16()
{
  return (int16)readUInt16();
}

/* ==== 0x01019778  (file offset 0x19778)  swvM3G_ReadInt32 ============================================ */
/* GUESS: name. M3G file format section 2.2: an Int32, the same four bytes as a UInt32: a tail jump to
   swvM3G_ReadUInt32. Evidence: 0x01019778 (`b 0x01019abc`). Verified against the binary under emulation
   (unicorn, callees stubbed): 7,000 cases with the others of its round, the same. */
int32 M3GRecord::readInt32()
{
  /* a tail jump */
  return (int32)readUInt32();
}

/* ==== 0x0101977C  (file offset 0x1977C)  swvM3G_ReadMatrix =========================================== */
/* GUESS: name. M3G file format section 2.2: a Matrix, 16 Float32 in row-major order, stored column-major
   (element (row i, column j) at [4j + i]: the file's j-th word of row i to matrix[4 * i + j], i the inner
   loop), then classified: returns swv_Matrix4Classify(matrix) (a tail jump). Evidence: 0x0101977c -
   0x010197c0 (`bl 0x01019a0c` / `add r1, r6, r4, lsl #4` / `str r0, [r1, r5, lsl #2]`, the two `cmp #4` /
   `blt`, `b 0x0101d674`). Verified against the binary under emulation (unicorn, callees stubbed):
   7,000 cases with the others of its round, the same. */
int32 M3GRecord::readMatrix(Matrix4 *matrix)
{
  int32 i;
  int32 j;

  for (j = 0; j < 4; j++)
    for (i = 0; i < 4; i++)
      matrix->m[4 * i + j] = readFloat32();
  /* a tail jump */
  return swv::matrix4Classify(matrix);
}

/* ==== 0x010197C4  (file offset 0x197C4)  swvM3G_ReadImageReference =================================== */
/* GUESS: name. An ObjectIndex (swvM3G_ReadObjectIndex) that must name an image: its engine type (its +4
   part's vtable slot +4) Image2D (SWVT_IMAGE2D) or the procedural image (SWVT_UNUSED23), or with
   allowDepth the depth image (SWVT_DEPTHIMAGE); else error -1202 (SWVE_BAD_FILE). NULL passes. Returns the
   object. Evidence: 0x010197c4 - 0x01019814 (`bl 0x010198c8` / `movs r4, r0` / `beq`, `ldr r1, [r4, #4]` /
   `ldr r2, [r1, #4]` / `blx r1`, `cmp r0, #0xa` / `cmpne r0, #0x17`, `cmp r5, #0` / `cmp r0, #0x18`, `ldr
   r0, =-1202` / `bl 0x0102f7e0`). Verified against the binary under emulation (unicorn, callees stubbed):
   7,000 cases with the others of its round, the same. */
Object3D *M3GRecord::readImageReference(int32 allowDepth)
{
  Object3D *object = readObjectIndex();
  int32 type;

  if (object != NULL) {
    type = object->getType();
    if (type != SWVT_IMAGE2D && type != SWVT_UNUSED23 && (allowDepth == 0 || type != SWVT_DEPTHIMAGE))
      swv::throwError(SWVE_BAD_FILE);
  }
  return object;
}

/* ==== 0x0101981C  (file offset 0x1981C)  swvM3G_ReadNodeReference ==================================== */
/* GUESS: name. An ObjectIndex (swvM3G_ReadObjectIndex) that must name a node: its engine type Camera,
   Group, Light, Mesh, MorphingMesh, SkinnedMesh or Sprite3D, or with allowWorld World; else error -1202
   (SWVE_BAD_FILE). NULL passes. Returns the object. Evidence: 0x0101981c - 0x01019880 (`bl 0x010198c8`,
   the slot +4 call, `cmp r0, #5` / `cmpne r0, #9`, `cmp r5, #0` / `cmp r0, #0x16`, `cmp r0, #0xc` /
   `cmpne` 0xe, 0xf, 0x10, 0x12 / `ldrne r0, =-1202` / `blne 0x0102f7e0`). Verified against the binary
   under emulation (unicorn, callees stubbed): 7,000 cases with the others of its round, the same. */
Node *M3GRecord::readNodeReference(int32 allowWorld)
{
  Object3D *object = readObjectIndex();
  int32 type;

  if (object != NULL) {
    type = object->getType();
    if (type != SWVT_CAMERA && type != SWVT_GROUP && (allowWorld == 0 || type != SWVT_WORLD) &&
        type != SWVT_LIGHT && type != SWVT_MESH && type != SWVT_MORPHINGMESH && type != SWVT_SKINNEDMESH &&
        type != SWVT_SPRITE3D)
      swv::throwError(SWVE_BAD_FILE);
  }
  return (Node *)object;
}

/* ==== 0x01019888  (file offset 0x19888)  swvM3G_ReadObjectReference ================================== */
/* GUESS: name. An ObjectIndex (swvM3G_ReadObjectIndex) that must name an object of the engine type type
   (swv_types.h, SWVT_*; its +4 part's vtable slot +4); else error -1202 (SWVE_BAD_FILE). NULL passes.
   Returns the object. Evidence: 0x01019888 - 0x010198c0 (`bl 0x010198c8` / `movs r4, r0` / `beq`, `blx
   r1`, `cmp r0, r5` / `ldrne r0, =-1202` / `blne 0x0102f7e0`). Verified against the binary under emulation
   (unicorn, callees stubbed): 7,000 cases with the others of its round, the same. */
Object3D *M3GRecord::readObjectReference(int32 type)
{
  Object3D *object = readObjectIndex();

  if (object != NULL) {
    if (object->getType() != type)
      swv::throwError(SWVE_BAD_FILE);
  }
  return object;
}

/* ==== 0x010198C8  (file offset 0x198C8)  swvM3G_ReadObjectIndex ====================================== */
/* GUESS: name. M3G file format section 2.2: an ObjectIndex (a UInt32): 0 is null, 1 (the Header) and the
   indices not yet loaded (at least the object table's count) error -1202 (SWVE_BAD_FILE). The object is
   the reader's object table entry (the record stream's +0x1c: +4 the items, +8 the count) and its
   referenced flag (+0x20: +4 the items) is set to 1 (the null index's entry 0, the Header's, too). Returns
   the object (NULL for 0). Evidence: 0x010198c8 - 0x01019918 (`bl 0x01019abc` / `movs r4, r0` / `beq`,
   `cmp r4, #1` / `ldrhi r0, [r5, #0x1c]` / `ldrhi r0, [r0, #8]` / `cmphi r0, r4` / `ldrls r0, =-1202` /
   `blls 0x0102f7e0`, `ldr r0, [r0, #4]` / `add r0, r0, r4, lsl #2` / `ldr r0, [r0]`, `mov r2, #1` / `str
   r2, [r1]`). Verified against the binary under emulation (unicorn, callees stubbed): 7,000 cases with
   the others of its round, the same. */
Object3D *M3GRecord::readObjectIndex()
{
  uint32 index = readUInt32();
  uint8 *object;

  if (index != 0 && (index <= 1 || *(uint32 *)(field_1c + 8) <= index))
    swv::throwError(SWVE_BAD_FILE);
  object = (*(uint8 ***)(field_1c + 4))[index];
  (*(uint32 **)(field_20 + 4))[index] = 1;
  return (Object3D *)object;
}

/* ==== 0x01019920  (file offset 0x19920)  swvM3G_ReadPixel ============================================ */
/* GUESS: name. M3G file format section 11.10: reads one pixel specifier of the format format from the
   M3G stream: swvImage2D_BytesPerPixel bytes (1 ALPHA / LUMINANCE, 2 LUMINANCE_ALPHA, 3 RGB, 4 RGBA;
   swvM3G_ReadByte, one byte each, in the file's order) into a 4-byte buffer on the stack, which
   swvImage2D_ConvertPixel converts into the RGB565 colour *colour and the alpha *alpha. The buffer is
   the slot of the r3 it saved on entry: the bytes not read keep that, and swvImage2D_ConvertPixel never
   reads them. Its one caller, swvM3G_ReadImage2D, calls it for each pixel and each palette colour.
   Evidence: 0x01019920 - 0x010199a8 (`push {r2, r3, ...}` / `add r4, sp, #4` the buffer, `bl
   0x01011ab8` / `cmp r0, #1 .. #4` / `beq` into the fall-through reads, `bl 0x01019640` / `strb r0,
   [r4], #1` each, `add r0, sp, #4` / `bl 0x01025bc4` with r1 - r3 as passed; Ghidra had added a phantom
   fifth argument to that call). */
void M3GRecord::readPixel(int32 format, uint16 *colour, uint8 *alpha)
{
  uint8 pixel[4];
  int32 i = 0;

  switch (Image2D::bytesPerPixel(format)) {
  case 4:
    pixel[i++] = (uint8)readByte();
    /* falls through */
  case 3:
    pixel[i++] = (uint8)readByte();
    /* falls through */
  case 2:
    pixel[i++] = (uint8)readByte();
    /* falls through */
  case 1:
    pixel[i] = (uint8)readByte();
    break;
  }
  Image2D::convertPixel(pixel, format, colour, alpha);
}

/* ==== 0x010199AC  (file offset 0x199AC)  swvM3G_ReadFloat32Array ===================================== */
/* GUESS: name. Reads count Float32 (a count below 0: swvM3G_ReadCount's, 4 bytes each, first) into the
   engine word array array (swvArray_SetCount sizes it; +4 its items). No result: void. Callers: the
   VertexArray's and KeyframeSequence's bias / scale. Evidence: 0x010199ac - 0x01019a08 (`cmp r2, #0` /
   `bge`, `mov r1, #4` / `bl 0x01019698`, `bl 0x01023184`, `bl 0x01019a0c` / `ldr r1, [r6, #4]` / `add r1,
   r1, r4, lsl #2` / `str r0, [r1]`). Verified against the binary under emulation (unicorn, callees
   stubbed): 7,000 cases with the others of its round, the same. */
void M3GRecord::readFloat32Array(WordArray *array, int32 count)
{
  int32 i;

  if (count < 0)
    count = (int32)readCount(4);
  array->setCount(count);
  for (i = 0; i < count; i++)
    ((float *)array->items)[i] = readFloat32();
}

/* ==== 0x01019A0C  (file offset 0x19A0C)  swvM3G_ReadFloat32 ========================================== */
/* GUESS: name. M3G file format section 2.2: a Float32 (IEEE single, little-endian; its bits returned), the
   four bytes read into a stack buffer first. An exponent of all zeros or all ones (the bits of byte 3's
   low 7 and byte 2's top 1, as (b3 & 0x7f) | (b2 & 0x80), 0 or 0xff) passes only for the word 0 (+0.0):
   -0.0, denormals, infinities and NaNs are error -1202 (SWVE_BAD_FILE; the format forbids the last two).
   Evidence: 0x01019a0c - 0x01019a90 (`bl 0x01019bd4` / `strb r0, [sp, r4]` four times, `and r0, r0, #0x7f`
   / `and r1, r1, #0x80` / `orrs` / `cmpne r0, #0xff` / `bne`, the four `orr` / `ldrne r0, =-1202` / `blne
   0x0102f7e0`, the little-endian word). Verified against the binary under emulation (unicorn, callees
   stubbed): 7,000 cases with the others of its round, the same. */
float M3GRecord::readFloat32()
{
  uint8 bytes[4];
  uint32 exponent;
  int32 i;

  for (i = 0; i < 4; i++)
    bytes[i] = nextByte();
  exponent = (uint32)(bytes[3] & 0x7f) | (uint32)(bytes[2] & 0x80);
  if ((exponent == 0 || exponent == 0xff) && (bytes[3] | bytes[2] | bytes[1] | bytes[0]) != 0)
    swv::throwError(SWVE_BAD_FILE);
  return Math::floatFromBits((uint32)bytes[3] << 24 | (uint32)bytes[2] << 16 | (uint32)bytes[1] << 8 | bytes[0]);
}

/* ==== 0x01019A98  (file offset 0x19A98)  swvM3G_ReadUInt16 =========================================== */
/* GUESS: name. M3G file format section 2.2: a UInt16, little-endian. Evidence: 0x01019a98 - 0x01019ab8
   (`and r5, r0, #0xff`, `and r0, r0, #0xff` / `orr r0, r5, r0, lsl #8`). Verified against the binary under
   emulation (unicorn, callees stubbed): 7,000 cases with the others of its round, the same. */
uint16 M3GRecord::readUInt16()
{
  uint32 low = nextByte() & 0xff;

  return (uint16)(low | (nextByte() & 0xff) << 8);
}

/* ==== 0x01019ABC  (file offset 0x19ABC)  swvM3G_ReadUInt32 =========================================== */
/* GUESS: name. M3G file format section 2.2: a UInt32, little-endian. Evidence: 0x01019abc - 0x01019af8
   (the four `bl 0x01019bd4`, `orr r5, r5, r0, lsl #8` / `#16`, `orr r0, r5, r0, lsl #24`). Verified
   against the binary under emulation (unicorn, callees stubbed): 7,000 cases with the others of its
   round, the same. */
uint32 M3GRecord::readUInt32()
{
  uint32 value = nextByte() & 0xff;

  value |= (nextByte() & 0xff) << 8;
  value |= (nextByte() & 0xff) << 16;
  return value | (uint32)nextByte() << 24;
}

/* ==== 0x01019AFC  (file offset 0x19AFC)  swvM3G_ReadString =========================================== */
/* GUESS: name. M3G file format section 2.2: a String, UTF-8 bytes up to a 0 byte, appended to the engine
   byte array string (swvByteArray_Append; the 0 not kept). Each sequence is checked: a byte 10xxxxxx as a
   lead is error -1101 (SWVE_INDEX_OUT_OF_BOUNDS, as the binary has it) and dropped; a lead 11xxxxxx is
   followed by as many continuation bytes as it has leading ones after the first (the lead shifted left
   until bit 7 clears), each 10xxxxxx (else the same error, the byte kept). The lead and the continuation
   are stack bytes (the slots of the r2 / r1 it saved). No result: void. Callers: the Header's
   AuthoringField, the External Reference's URI, the user parameters. Evidence: 0x01019afc - 0x01019b9c
   (`ldr r6, =-1101`, `bl 0x01019bd4` / `ands r0, r0, #0xff` / `strb r0, [sp, #8]` / `bne`, `tst r0, #0x80`
   / `beq`, `bics r0, r7, r0` with r7 0xc0, `and r0, r0, #0xc0` / `cmp r0, #0x80`, `bl 0x010040cc`, `lsl
   r0, r0, #1` / `strb r0, [sp, #8]` / `tst r0, #0x80`). Verified against the binary under emulation
   (unicorn, callees stubbed): 7,000 cases with the others of its round, the same. */
void M3GRecord::readString(ByteArray *string)
{
  uint8 lead;
  uint8 next;

  while ((lead = (uint8)(nextByte() & 0xff)) != 0) {
    if ((lead & 0x80) == 0)
      string->append(&lead);
    else if ((0xc0 & ~(uint32)lead) != 0)
      swv::throwError(SWVE_INDEX_OUT_OF_BOUNDS);
    else {
      string->append(&lead);
      for (lead = (uint8)(lead << 1); (lead & 0x80) != 0; lead = (uint8)(lead << 1)) {
        next = nextByte();
        if ((next & 0xc0) != 0x80)
          swv::throwError(SWVE_INDEX_OUT_OF_BOUNDS);
        string->append(&next);
      }
    }
  }
}

/* ==== 0x01019BA4  (file offset 0x19BA4)  swvM3G_ReadVector3D ========================================= */
/* GUESS: name. M3G file format section 2.2: a Vector3D, three Float32 (swvM3G_ReadFloat32) into vector[0
   .. 2]. No result: void. Evidence: 0x01019ba4 - 0x01019bd0. Verified against the binary under emulation
   (unicorn, callees stubbed): 7,000 cases with the others of its round, the same. */
void M3GRecord::readVector3D(float *vector)
{
  vector[0] = readFloat32();
  vector[1] = readFloat32();
  vector[2] = readFloat32();
}

/* ==== 0x01019BD4  (file offset 0x19BD4)  swvM3GRecord_ReadByte ======================================= */
/* GUESS: name. The next byte of the M3G record stream (swv_types.h, the M3G reader: +8 the record's bytes,
   +0xc its Length, +0x14 the read position): error -1200 (SWVE_END_OF_DATA, swv_Throw) when the position
   has reached the Length; the position then incremented. The primitive every M3G reader below is built on
   (M3G file format section 2.2, Byte). Evidence: 0x01019bd4 - 0x01019c08 (`ldr r0, [r0, #0xc]` / `ldr r1,
   [r4, #0x14]` / `cmp r0, r1` / `ldrls r0, =-1200` / `blls 0x0102f7e0`, `add r1, r0, #1` / `str r1, [r4,
   #0x14]`, `ldr r1, [r4, #8]` / `ldrb r0, [r0]`). Verified against the binary under emulation (unicorn,
   callees stubbed): 7,000 cases with the others of its round, the same. */
uint8 M3GRecord::nextByte()
{
  uint32 position;

  if (field_04.count <= field_14)
    swv::throwError(SWVE_END_OF_DATA);
  position = field_14;
  field_14 = position + 1;
  return (field_04.items)[position];
}

/* ==== 0x0101D8C8  (file offset 0x1D8C8)  swvM3GRecord_Reset ========================================== */
/* GUESS: name. Readies the M3G record stream for a record of length bytes: the byte array at +4 resized to
   length (swvArray_SetCount; Ghidra had dropped length, which arrives in r1 and is passed on untouched),
   the read (+0x14) and write (+0x18) positions 0. Reached only by swvM3GRecord_Begin's tail jump. r0 is
   left 0, hence void. Evidence: 0x0101d8c8 - 0x0101d8e4 (`mov r4, r0` / `add r0, r0, #4` / `bl
   0x01023184`, `mov r0, #0` / `str r0, [r4, #0x14]` / `str r0, [r4, #0x18]`). */
void M3GRecord::reset(int32 length)
{
  field_04.setCount(length);
  field_14 = 0;
  field_18 = 0;
}

/* ==== 0x0101D8E8  (file offset 0x1D8E8)  swvM3GRecord_Begin ========================================== */
/* A routine Ghidra has no function for (it read it as the end of swvM3GRecord_Reset's), reached only by a
   call from the M3G reader's record reader swvM3GReader_ReadRecords; written from its disassembly. GUESS:
   name. Starts a record (M3G file format section 7) once its Length is read: the reader's object table
   (objects, its +0xa0) and referenced flags (referenced, its +0xb0) kept at +0x1c / +0x20 for the
   ObjectIndex reads (swvM3G_ReadObjectIndex), then swvM3GRecord_Reset(record, length), a tail jump.
   Evidence: 0x0101d8e8 - 0x0101d8f0 (`str r2, [r0, #0x1c]` / `str r3, [r0, #0x20]` / `b 0x0101d8c8`). */
void M3GRecord::begin(int32 length, uint8 *objects, uint8 *referenced)
{
  field_1c = objects;
  field_20 = referenced;
  reset(length);
}

/* ==== 0x01026D30  (file offset 0x26D30)  swvM3GRecord_Append ========================================= */
/* GUESS: name. Appends count bytes from bytes to the M3G record stream's record at its write position
   (+0x18), which then moves on: error -1200 (SWVE_END_OF_DATA) when they would pass the record's Length
   (the byte array's count, +0xc, set by swvM3GRecord_Begin), the comparison unsigned. Called twice by the
   record reader swvM3GReader_ReadRecords: a part of a record and the record's last bytes. r0 is left the
   new write position, which neither call site reads, hence void. Evidence: 0x01026d30 - 0x01026d7c (`ldr
   r0, [r0, #0xc]` / `ldr r1, [r4, #0x18]` / `add r1, r1, r2` / `cmp r0, r1` / `bllo 0x0102f7e0`, `ldr r0,
   [r4, #8]` / `add r0, r0, r1` / `bl 0x01039dec`, `add r0, r0, r5` / `str r0, [r4, #0x18]`). */
void M3GRecord::append(const uint8 *bytes, uint32 count)
{
  if (field_04.count < field_18 + count)
    swv::throwError(SWVE_END_OF_DATA);
  memcpy(field_04.items + field_18, bytes, count);
  field_18 += count;
}

/* ==== 0x01029268  (file offset 0x29268)  swvM3GRecord_Construct ====================================== */
/* GUESS: name. Constructs the M3G reader's record stream (its +0x7c; 0x24 bytes, swv_types.h), everything
   inline: its vtable 0x01002554 (+0 swvM3GRecord_Destroy), at +4 an engine byte array for the record's
   bytes (swvArray_Construct's work: the base vtable 0x01001EAC, items, count and capacity 0; then the byte
   array's vtable 0x01001FAC), and the read position (+0x14), the write position (+0x18) and the pointers
   to the reader's object table (+0x1c) and referenced flags (+0x20) 0. The record is M3G file format
   section 7's Data: swvM3GRecord_Begin sizes it to the record's Length, swvM3GRecord_Append fills it, the
   readers (swvM3GRecord_ReadByte a Byte, swvM3G_ReadObjectIndex an ObjectIndex, ...) take it in order. Its
   one caller is swvM3GReader_Construct. r0 is left the record, unread, hence void. Evidence: 0x01029268 -
   0x010292a8 (`stm r0, {r1, r2}`, `str r2` at #8, #0xc, #0x10, `str r3, [r0, #4]`, `str r2` at #0x14,
   #0x18, #0x1c, #0x20, `bx lr`). */
M3GRecord::M3GRecord()
{
  field_04.items = 0;
  field_04.count = 0;
  field_04.capacity = 0;
  field_14 = 0;
  field_18 = 0;
  field_1c = 0;
  field_20 = 0;
}

/* ==== 0x0102B83C  (file offset 0x2B83C)  swvM3GRecord_Destroy ======================================== */
/* GUESS: name. The M3G record stream's destructor (slot +0 of its vtable 0x01002554), everything inline:
   its vtable stored again; the byte array at +4 torn down as swvByteArray_Destroy does (its vtable
   0x01001FAC, the items +8 freed and, when the count +0xc is -1, the new buffer +0x10; then the root table
   0x0100203C); the root table stored at +0 too and, when deleting is set, the stream freed (helper_free's
   second entry, 0x0102990c; a tail jump, which Ghidra had read as a jump through g_pHelperFuncs). The
   objects +0x1c / +0x20 point to are the reader's, not freed. Called directly by the M3G reader's
   destructor swvM3GReader_Destroy (deleting 0). Evidence: 0x0102b83c - 0x0102b89c (`str r0, [r5]`, `add
   r4, r5, #4` / `str r0, [r5, #4]`, `ldr r0, [r5, #8]` / `bl 0x01029908`, `ldr r0, [r4, #8]` / `cmn r0,
   #1` / `ldreq r0, [r4, #0xc]` / `bleq 0x01029908`, `str r0, [r4]` / `str r0, [r5]`, `cmp r6, #0` / `movne
   r0, r5` / `bne 0x0102990c`). */
M3GRecord::~M3GRecord()
{
}

}   /* namespace swv */
