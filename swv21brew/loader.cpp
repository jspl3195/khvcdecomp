/* loader.cpp - Loader */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01003408  (file offset 0x03408)  swvM3GReader_CollectRoots =================================== */
/* GUESS: name. The M3G reader's engine vtable 0x01002410 slot +0x20: when the record reader is between
   records (+0x70 0; 1 or more: 0), appends to the list at +0xc0 the object-table index of each object from
   1 on (0 is the Header) whose referenced flag (+0xb4) is 0, the root-level objects (JSR-184 1.1, Loader:
   "those objects that are not referenced by any other objects"; the flags are set by
   swvM3G_ReadObjectIndex, the ObjectIndex read). The count (+0xa8) is read once, the flags at each step.
   Returns 1 when it collected, else 0. Evidence: 0x01003408 - 0x01003470 (`rsbs r6, r0, #1` / `movlo r6,
   #0`, `ldr r5, [r4, #0xa8]`, the index at sp from 1, `ldr r1, [r4, #0xb4]` / `ldr r0, [r0]` / `cmp r0,
   #0` / `bleq 0x0100406c` with r7 = +0xc0 and sp, `cmp r0, r5` / `blt`). */
int32 Loader::collectRoots()
{
  uint32 state = recordReaderState;
  int32 idle = state <= 1 ? (int32)(1 - state) : 0;
  int32 count;
  int32 index;

  if (idle != 0) {
    count = objectTable.count;
    for (index = 1; index < count; index++)
      if (((uint32 *)referencedFlagsBeside.items)[index] == 0)
        ((IntArray *)(&rootLevelObjectsIndices[0]))->append((const uint32 *)&index);
  }
  return idle;
}

/* ==== 0x0100486C  (file offset 0x0486C)  swvM3GReader_InitObjectTable ================================ */
/* GUESS: name. The M3G reader's slot +0x1c (vtable 0x01002410; swvM3GReader_Feed calls it in state 2, a
   section's CompressionScheme): while the reader is idle (its state +0x70 is 0 or 1; the result, 1 - the
   state, else 0) and the object table +0xa0 is still empty (its count +0xa8 is 0), sizes the object table
   and the referenced flags +0xb0 for 32 entries each (swvArray_SetCapacity) and appends the null entry,
   index 0 (M3G file format section 10.1: ObjectIndex 0 is the null reference): 0 to the table
   (swvM3GObjectTable_Append) and the 0 at 0x01040138 to the flags (swvReferencedFlagArray_Append). Its r1
   .. r3 are not read: Ghidra had added them (the 0 it stores went into the stack slot of r3, pushed for
   alignment). Evidence: 0x0100486c - 0x010048dc (`ldr r0, [r0, #0x70]` / `rsbs r5, r0, #1` / `movlo r5,
   #0`, `ldr r0, [r4, #0xa8]` / `cmp r0, #0` / `bne`, `mov r1, #0x20` / `bl 0x0101d554` twice, `mov r0, #0`
   / `str r0, [sp, #4]` / `bl 0x0100412c`, `add r1, pc, r1` / `bl 0x0100400c`, `mov r0, r5`). Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round,
   the same. */
int32 Loader::initObjectTable()
{
  uint32 state = recordReaderState;
  int32 idle = state <= 1 ? (int32)(1 - state) : 0;
  uint32 entry;

  if (idle != 0 && objectTable.count == 0) {
    objectTable.setCapacity(0x20);
    referencedFlagsBeside.setCapacity(0x20);
    entry = 0;
    objectTable.append(&entry);
    referencedFlagsBeside.append((REFERENCED_FLAG_VALUES + 1));
  }
  return idle;
}

/* ==== 0x01009B80  (file offset 0x09B80)  swvM3GReader_New ============================================ */
/* GUESS: name. Makes an M3G reader: 0xe8 bytes (swv_New_2; r1 = 0, not read), constructed by
   swvM3GReader_Construct when there are any (it cannot fail: swv_New_2 checks). The Loader's creation
   (swv_Create_Loader) calls it. Evidence: 0x01009b80 - 0x01009ba0 (`movs r4, r0` / `blne 0x01029010`,
   `mov r0, r4`). */
Loader *Loader::create()
{
  Loader *reader = (Loader *)(operator new(0xe8));

  if (reader != NULL)
    new (reader) Loader();
  return reader;
}

/* ==== 0x01010820  (file offset 0x10820)  swvM3GReader_State ========================================== */
/* GUESS: name. The M3G reader's state (its slot +0x14, engine vtable 0x01002410), the word at +0x64:
   0 new (its constructor swvM3GReader_Construct), 1 begun (swvM3GReader_Begin, +0x04), 2 reading
   (swvM3GReader_Feed, +0x08, which wants 1 or 2), 3 ended (swvM3GReader_End, +0x0c, which wants 2), 4
   failed (swvM3GReader_Fail, +0x10). Written from its disassembly (0x01010820 - 0x01010824: `ldr r0, [r0,
   #0x64]` / `bx lr`), which Ghidra had left without a function. */
int32 Loader::state() const
{
  return field_64;
}

/* ==== 0x010119A8  (file offset 0x119A8)  swvM3GReader_LastExternalReferenceURI ======================= */
/* GUESS: name. The URI of the last External Reference the M3G reader reader has read (M3G file format
   section 10.2): -1 when it has read none (+0xd8, swvM3GReader_HasExternalReferences), else the
   object-table (+0xa4) entry of the last index in its list (+0xd4) handed to
   swvExternalReference_CopyURI with size and buffer, a tail jump (0x010119d4 `b 0x0100fdb8`; Ghidra had
   pasted its code here), whose result, the URI's length, it returns. Called by
   swvLoader_LastExternalReferenceURI. Evidence: 0x010119a8 - 0x010119d4 (`ldr r3, [r0, #0xd8]` / `cmp
   r3, #0` / `mvnle r0, #0` / `bxle lr`, `ldr ip, [r0, #0xd4]` / `sub r3, r3, #1`, `ldr r0, [r0, #0xa4]`
   / `add r0, r0, r3, lsl #2` / `ldr r0, [r0]`, r1 and r2 untouched). */
int32 Loader::lastExternalReferenceURI(int32 size, VertexBuffer *buffer) const
{
  int32 count = rootLevelObjectsIndices[1].count;
  const int32 *indices;
  uint8 *const *objects;

  if (count <= 0)
    return -1;
  indices = ((const int32 *)rootLevelObjectsIndices[1].items);
  objects = (uint8 **)objectTable.items;
  return ((ExternalReference *)(objects[indices[count - 1]]))->copyURI(size, buffer);
}

/* ==== 0x01015220  (file offset 0x15220)  swvM3GReader_End ============================================ */
/* GUESS: name. The M3G reader's slot +0x0c: ends a read: error -1103 (SWVE_READER_STATE; swv_Throw,
   which does not return) when an error is already kept (+0xc not -1), unless the state (+0x64) is 1 or 2
   (begun or reading), and unless the file parser (+0x24) waits for a section's compression byte (2), i.e.
   the data ended between two sections (M3G file format section 9: a file cut inside a section is an
   error); then the state set to 3 (see swvM3GReader_State); -1, or -10 when the virtual slot +0x20
   refuses (0; the -10 handed to the slot +0x10, swvM3GReader_Fail); the section reader (+0x10), if any,
   destroyed (its slot 0, with 1). Evidence: 0x01015220 - 0x010152d0 (`ldr r5, [0x10152d4]` the -1103 of
   all three, `mvn r5, #0` / `mvn r5, #9` the result, the vtable read from +0 for each call). */
int32 Loader::end()
{
  int32 result;
  uint8 *section;

  if (field_0c != -1)
    swv::throwError(SWVE_READER_STATE);
  if (field_64 != 1 && field_64 != 2)
    swv::throwError(SWVE_READER_STATE);
  if (field_24 != 2)
    swv::throwError(SWVE_READER_STATE);
  field_64 = 3;
  result = -1;
  /* engine virtual call, slot +0x20: the M3G this's own (0x01002410), swvM3GReader_CollectRoots */
  if (this->collectRoots() == 0) {
    result = -10;
    this->fail(-10);
  }
  section = field_10;
  if (section != NULL) {
    /* engine virtual call, slot +0x0: the section this's destructor */
    delete (RootObject *)section;
    field_10 = NULL;
  }
  return result;
}

/* ==== 0x010152D8  (file offset 0x152D8)  swvM3GReader_Begin ========================================== */
/* GUESS: name. The M3G reader's slot +0x04: begins a read: error -1103 (SWVE_READER_STATE; swv_Throw,
   which does not return) when an error is already kept (+0xc not -1); allowSwerve kept at +0x18
   (non-zero: Swerve's own file identifier and types 23, 24 allowed, see swv_types.h); then -5 when the
   file identifier has been begun (+0x20, the bytes of it matched, not 0), else -1, the state (+0x64) set
   to 1 (see swvM3GReader_State) and the section reader at +0x10, if any, destroyed (its slot 0, with 1).
   Evidence: 0x010152d8 - 0x01015340 (`mvn r5, #0` / `mvnne r5, #4` the result, `blx r2` with r1 = 1). */
int32 Loader::begin(int32 allowSwerve)
{
  int32 result = -1;
  uint8 *section;

  if (field_0c != -1)
    swv::throwError(SWVE_READER_STATE);
  field_18 = allowSwerve;
  if (field_20 != 0)
    result = -5;
  else {
    field_64 = 1;
    section = field_10;
    if (section != NULL) {
      /* engine virtual call, slot +0x0: the section this's destructor (swvSectionStored_Destroy or
         swvSectionZlib_Destroy) */
      delete (RootObject *)section;
      field_10 = NULL;
    }
  }
  return result;
}

/* ==== 0x01015348  (file offset 0x15348)  swvM3GReader_Feed =========================================== */
/* GUESS: name. The M3G reader's slot +0x8 (engine vtable 0x01002410); written from its disassembly
   (0x01015348 - 0x010157e0). Feeds length bytes (data + offset; the fifth argument is on the stack; array,
   r1, is not read: GUESS, the byte array the data belongs to) to the M3G file reader (GUESS: the Loader's
   stream parser). +0x24 is the state: 1 the file identifier (M3G file format section 5), a byte at a time
   (swvByteArray_Get gives each) against one of two 12-byte strings: +0x48 the M3G one (0x010427a8: AB
   'JSR184' BB 0D 0A 1A 0A; +0x14 = 0) or, when +0x18 allows it, +0x54 Swerve's own (0x0104279c: BB
   'SWERVE' AB 0D 0A 1A 0A; +0x14 = 1); 2 a section's CompressionScheme (section 6.1: 0 or 1, the section
   reader swvSection_CreateStored / swvSection_CreateZlib at +0x10, after the virtual slot +0x1c agrees;
   the Adler-32 at +0x3c starts; +0x28 counts the sections); 3 to 6 the TotalSectionLength (section 6.2,
   +0x30; below 13 is an error, less 13 it is the Objects' length, kept in +0x40) and 7 to 10 the
   UncompressedLength (section 6.3, +0x34), least significant byte first, both checksummed
   (swvM3GReader_UpdateChecksum adds them to +0x3c); 11 the Objects (section 6.4, checksummed in their
   stored form by thunk_adler32 and fed to the section reader's virtual slot +4; at the end the bytes the
   record reader took, +0x44, must equal +0x34, and the section reader is deleted); 12 to 15 the section's
   Checksum (section 6.5), which must match +0x3c, then the virtual slot +0x24 can end the file. +0x2c
   counts the bytes read, +0x1c the header's TotalFileSize (section 10.1; -1 until the header is read).
   Errors: swv_Throw (-1103 SWVE_READER_STATE when called in the wrong state, -1201 SWVE_BAD_LENGTH for bad
   lengths) and the results -7 (bad identifier), -8 (bad CompressionScheme, or the section reader refused),
   -9 (bad checksum), -10 (the slot +0x1c refused) and -11 (data past TotalFileSize), handed to the virtual
   slot +0x10 (swvM3GReader_Fail; -11 is returned without it). Returns -1 while it needs more, the bytes
   used when the file ended, or the error. */
int32 Loader::feed(int32 array, const uint8 *data, int32 offset, int32 length)
{
  const uint8 *p;
  int32 left;
  int32 status;
  int32 done;
  int32 state;
  int32 next;
  int32 n;
  Section *section;

  if (field_0c != -1)
    swv::throwError(0xfffffbb1);
  if (field_64 != 1 && field_64 != 2)
    swv::throwError(0xfffffbb1);
  field_64 = 2;
  p = data + offset;
  left = length;
  status = -1;
  done = 0;
  while (left != 0 && status == -1) {
    if (field_2c == field_1c)
      return -0xb;
    state = field_24;
    next = state;
    switch (state) {
    case 1:
      if (field_60 == NULL) {
        if (((ByteArray *)(&m3gIdentifier))->get(0) == *p) {
          field_14 = 0;
          field_60 = (uint8 * ) & m3gIdentifier;
        }
        else if (((ByteArray *)(&swerveIdentifier))->get(0) == *p && field_18 != 0) {
          field_14 = 1;
          field_60 = (uint8 * ) & swerveIdentifier;
        }
        else
          status = -7;
      }
      else if (((ByteArray *)field_60)->get(field_20) != *p)
        status = -7;
      if (status != -7) {
        field_20 += 1;
        if (*(int32 *)(field_60 + 8) == field_20)
          next = 2;
      }
      break;
    case 2:
      /* engine virtual call, slot +0x1c: by the object's class, from the static engine vtables:
         SetAnimatedValue (swv_types.h lists each class's); the renderer's (0x01002398)
         swvRenderer_BindLights, the M3G this's (0x01002410) swvM3GReader_InitObjectTable */
      if (this->initObjectTable() == 0)
        status = -10;
      else {
        field_28 += 1;
        field_3c = 1;
        field_3c = adler32(1, p, 1);
        if (*p == 0)
          field_10 = (uint8 *)Section::createStored(this);
        else if (*p == 1)
          field_10 = (uint8 *)Section::createZlib(this);
        else
          status = -8;
      }
      next = 3;
      break;
    case 3:
      field_30 = *p;
      next = 4;
      break;
    case 4:
      field_30 |= (uint32) * p << 8;
      next = 5;
      break;
    case 5:
      field_30 |= (uint32) * p << 0x10;
      next = 6;
      break;
    case 6:
      field_30 |= (uint32) * p << 0x18;
      updateChecksum(p - 3, 4);
      field_40 = field_30;
      if (field_40 < 0xd)
        swv::throwError(SWVE_BAD_LENGTH);
      field_40 -= 0xd;
      next = 7;
      break;
    case 7:
      field_34 = *p;
      next = 8;
      break;
    case 8:
      field_34 |= (uint32) * p << 8;
      next = 9;
      break;
    case 9:
      field_34 |= (uint32) * p << 0x10;
      next = 10;
      break;
    case 10:
      field_34 |= (uint32) * p << 0x18;
      field_44 = 0;
      updateChecksum(p - 3, 4);
      next = 0xb;
      break;
    case 0xb:
      n = (uint32)left <= field_40 ? left : field_40;
      if (n != 0) {
        field_3c = adler32(field_3c, p, n);
        section = (Section *)field_10;
        /* engine virtual call, slot +0x4: one of the 18 functions the static engine vtables put there (by
           the object's class); here the section this's swvSectionStored_Feed or swvSectionZlib_Feed */
        if (section->feed(p, n) == 0) {
          status = -8;
          break;
        }
      }
      left -= n;
      field_40 -= n;
      field_2c += n;
      p += n;
      if (field_40 == 0) {
        if (field_34 != field_44)
          swv::throwError(SWVE_BAD_LENGTH);
        next = 0xc;
        section = (Section *)field_10;
        if (section != NULL)
          /* engine virtual call, slot +0x0: one of the 65 functions the static engine vtables put there
             (by the object's class); slot 0 is the destructor (here swvSectionStored_Destroy or
             swvSectionZlib_Destroy) */
          delete section;
        field_10 = NULL;
      }
      break;
    case 0xc:
      field_38 = *p;
      next = 0xd;
      break;
    case 0xd:
      field_38 |= (uint32) * p << 8;
      next = 0xe;
      break;
    case 0xe:
      field_38 |= (uint32) * p << 0x10;
      next = 0xf;
      break;
    case 0xf:
      field_38 |= (uint32) * p << 0x18;
      if (field_3c != field_38)
        status = -9;
      /* engine virtual call, slot +0x24: by the object's class, from the static engine vtables: the Node
         classes' (Group, World, Mesh, SkinnedMesh, MorphingMesh, Light, Camera, Sprite3D) 0x01021ea8,
         Texture2D's 0x01021e94, Image2D's and DepthImage's swvImage2D_Width, ProceduralImage's
         swvProceduralImage_Width, the getType of Material, Appearance, Background, PolygonMode,
         VertexArray, VertexBuffer, AnimationTrack, CompositingMode, KeyframeSequence, TriangleStripArray,
         AnimationController, Fog; the renderer's (0x01002398) swvRenderer_RenderNode, the M3G this's
         (0x01002410) swvM3GReader_HasExternalReferences */
      else if (this->hasExternalReferences() != 0)
        done = 1;
      next = 2;
      break;
    default:
      status = -8;
      break;
    }
    if (state != 0xb) {
      field_2c += 1;
      left--;
      p++;
    }
    field_24 = next;
    if (done != 0)
      break;
  }
  if (status != -1) {
    /* engine virtual call, slot +0x10: one of the 35 functions the static engine vtables put there (by the
       object's class); here swvM3GReader_Fail */
    this->fail(status);
    return status;
  }
  if (done != 0)
    status = length - left;
  return status;
}

/* ==== 0x010157E8  (file offset 0x157E8)  swvM3GReader_ReadRecords ==================================== */
/* GUESS: name. The M3G reader's slot +0x18 (engine vtable 0x01002410): the sink a section reader (+0x10)
   hands a section's Objects to (swvSectionStored_Feed passes them on unchanged, swvSectionZlib_Feed
   inflated), length bytes at data, cut into records (M3G file format section 7: ObjectType, a byte;
   Length, 32 bits least significant byte first; then Length bytes of data) however they arrive. The state
   +0x70: 0 the ObjectType (kept at +0x78; first the section reader's virtual slot +8,
   swvSectionStored_Get08 / swvSectionZlib_Get0c, is asked for its word, kept at +0xe4), 1 to 4 the Length
   (+0x74; it must be below the section's UncompressedLength +0x34, and the record +0x7c is started with
   it, swvM3GRecord_Begin with the object table +0xa0 and the referenced flags +0xb0), 5 the data
   (swvM3GRecord_Append, +0x74 counting what is still missing). A whole record goes to
   swvM3GReader_ReadHeaderObject in the first section (+0x28, the section count, 0), to
   swvM3GReader_ReadExternalReferenceObject in the second (1) when the header's +0xc (the reader's +0xe0,
   GUESS: hasExternalReferences) is set, else to swvM3GReader_ReadObject; the handler must have read the
   whole record (the record's position +0x14, reader +0x90, not below its Length +0xc, reader +0x88); then
   the state starts over. Returns 1, the bytes taken added to +0x44 (which swvM3GReader_Feed checks against
   +0x34 at the section's end), or 0 when a step fails (the Length too big, a handler failed or left bytes
   unread), without adding. Evidence: 0x010157e8 - 0x010159c8 (`cmp r0, #5` / `addls pc, pc, r0, lsl #2`,
   `ldr r0, [r4, #0x10]` / `ldr r2, [r1, #8]` / `blx r1` / `str r0, [r4, #0xe4]`, `ldr r0, [r4, #0x34]` /
   `cmp r0, r1` / `movls r7, #0` / `blne 0x0101d8e8`, `cmp r2, r6` / `bhi`, `bl 0x01026d30`, `bl
   0x01017b00` / `bl 0x01017ccc` / `bl 0x01017bc4`, `ldr r0, [r4, #0x88]` / `ldr r1, [r4, #0x90]` / `movhi
   r7, #0`, `subne r0, fp, r6` / `strne r0, [r4, #0x44]`). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases, the same. */
int32 Loader::readRecords(const uint8 *data, uint32 length)
{
  Section *section;
  uint32 left = length;
  uint32 size;
  int32 ok = 1;

  while (left != 0 && ok != 0) {
    switch (recordReaderState) {
    case 0:
      section = (Section *)field_10;
      field_e4 = section->dataWord();
      field_78 = *data++;
      left--;
      recordReaderState = 1;
      break;
    case 1:
      field_74 = *data++;
      left--;
      recordReaderState = 2;
      break;
    case 2:
      field_74 |= (uint32) * data++ << 8;
      left--;
      recordReaderState = 3;
      break;
    case 3:
      field_74 |= (uint32) * data++ << 16;
      left--;
      recordReaderState = 4;
      break;
    case 4:
      field_74 |= (uint32) * data++ << 24;
      left--;
      ok = field_74 < field_34;
      if (ok != 0)
        recordStream.begin(field_74, (uint8 * ) & objectTable, (uint8 * ) & referencedFlagsBeside);
      recordReaderState = 5;
      break;
    case 5:
      size = field_74;
      if (size > left) {
        recordStream.append(data, left);
        field_74 -= left;
        left = 0;
        break;
      }
      recordStream.append(data, size);
      if (field_28 == 0)
        ok = readHeaderObject();
      else if (nativeHeaderObject->hasExternalReferences != 0 && field_28 == 1)
        ok = readExternalReferenceObject();
      else
        ok = readObject();
      if (ok != 0 && recordStream.field_14 < recordStream.field_04.count)
        ok = 0;
      if (ok != 0) {
        recordReaderState = 0;
        size = field_74;
        field_74 = 0;
        left -= size;
        data += size;
      }
      break;
    }
  }
  if (ok != 0)
    field_44 += length - left;
  return ok;
}

/* ==== 0x010159CC  (file offset 0x159CC)  swvM3GReader_Fail =========================================== */
/* GUESS: name. The M3G reader's slot +0x10 (engine vtable 0x01002410; Ghidra had no function); written
   from its disassembly (0x010159cc - 0x010159e0: `mov r2, #4` / `str r2, [r0, #0x64]`, `cmn r2, #1` /
   `streq r1, [r0, #0xc]`). Marks the read failed (the state +0x64 = 4, see swvM3GReader_State) and keeps
   error as the first error code (+0xc) when none is kept yet (-1). swvM3GReader_Feed and
   swvM3GReader_End call it through the slot with their negative results. */
void Loader::fail(int32 error)
{
  field_64 = 4;
  if (field_0c == -1)
    field_0c = error;
}

/* ==== 0x01017B00  (file offset 0x17B00)  swvM3GReader_ReadHeaderObject =============================== */
/* GUESS: name. The M3G reader's record handler for section 0 (the reader's +0x28 is 0;
   swvM3GReader_ReadRecords calls it once a whole record is in the record buffer +0x7c): M3G file format
   section 10.1, "There must be exactly one Header object in a file, and it must be the only object in the
   first section". It takes the record only when its ObjectType (+0x78) is 0 and no header was read yet
   (+0xe0 NULL); otherwise it returns 0, which fails the load. Inside a try frame (swv_TryPush / swv_setjmp
   / swv_TryArm; an error thrown returns 0): makes the native header (swv_New_2(0x28),
   swvM3GHeader_Construct), keeps it at +0xe0, appends 0 to the object table +0xa0 (the Header is no
   Object3D, yet it holds the first index, 1: section 10.1) and the word at 0x01040134 (1) to the list
   +0xb0 of referenced flags (swvM3GReader_ReadObject and swvM3GReader_ReadExternalReferenceObject append
   the 0 at 0x01040138; swvM3G_ReadObjectIndex sets an object's to 1 when an ObjectIndex names it; JSR-184
   1.1, Loader: the root level objects returned are "those objects that are not referenced by any other
   objects", so the Header is never one), reads the record with the header's virtual slot +4
   (swvM3G_ReadHeader) from the record stream +0x7c and keeps the TotalFileSize (the header's +0x10) at
   +0x1c. Returns 1 when the header was read. r1 is set to 0 for swv_New_2, which reads only r0. Evidence:
   0x01017b00 - 0x01017bbc (`ldr r0, [r0, #0x78]` / `cmp r0, #0` / `ldreq r0, [r4, #0xe0]` / `cmpeq r0, #0`
   / `moveq r6, #1`, `add r0, sp, #8` / `bl 0x01025e98` / `bl 0x01000500` / `movne r6, #0`, `mov r0, #0x28`
   / `bl 0x0102cbe0` / `blne 0x01028758`, `str r5, [r4, #0xe0]`, `ldr r2, [r1, #4]` / `blx r2`, `ldr r0,
   [r0, #0x10]` / `str r0, [r4, #0x1c]`, `bl 0x01026298`). */
int32 Loader::readHeaderObject()
{
  int32 ok = field_78 == 0 && nativeHeaderObject == NULL;
  M3GHeader *header;
  uint32 entry;
  ErrorFrame frame;

  if (ok) {
    if (swv_setjmp(swv::tryPush(&frame)->env) == 0) {
      swv::tryArm(&frame);
      header = (M3GHeader *)(operator new(0x28));
      if (header != NULL)
        new (header) M3GHeader();
      nativeHeaderObject = header;
      entry = 0;
      objectTable.append(&entry);
      referencedFlagsBeside.append(REFERENCED_FLAG_VALUES);
      /* engine virtual call, slot +0x4: the Header's M3G record this, swvM3G_ReadHeader (vtable
         0x010021AC), given the record stream +0x7c */
      (nativeHeaderObject)->read(&recordStream);
      field_1c = nativeHeaderObject->totalFileSize;
      swv::tryPop();
    }
    else
      ok = 0;
  }
  return ok;
}

/* ==== 0x01017BC4  (file offset 0x17BC4)  swvM3GReader_ReadObject ===================================== */
/* GUESS: name. The M3G reader's record handler for an object record (swvM3GReader_ReadRecords calls it
   once a whole record is in the record buffer +0x7c, after the header's section and the external
   references'). It takes the record only when its ObjectType (+0x78) is 1 .. 22, or 1 .. 24 with Swerve's
   types allowed (+0x18, swvM3GReader_Begin), and no External Reference was read (+0xd8, the count of the
   list +0xd0, is 0); otherwise it returns 0, which fails the load. Inside a try frame (swv_TryPush /
   swv_setjmp / swv_TryArm; an error thrown returns 0): the native object of that type made
   (swvFactory_New), kept in a cleanup holder and pushed on the engine's cleanup stack when not NULL
   (swv_CleanupStack, swvCleanupStack_Push); the word at +8 incremented (the reference count of its BREW
   interface +4, released by swv_NativeRelease in swvM3GReader_Destroy; not checked for NULL); appended to
   the object table +0xa0 (swvM3GObjectTable_Append) and the 0 at 0x01040138 to the referenced flags +0xb0
   (swvReferencedFlagArray_Append, after the holder lets it go, swvCleanupHolder_Release_2); the record
   read with its virtual slot +4 from the record stream +0x7c; the holder destroyed
   (swvCleanupHolder_Destroy_5) and the frame popped (swv_TryPop). Returns 1 when the object was read.
   Evidence: 0x01017bc4 - 0x01017cc4 (`ldr r1, [r0, #0x78]` / `cmp r1, #0` / `ble`, `ldr r0, [r4, #0x18]` /
   `moveq r0, #0x17` / `movne r0, #0x19` / `cmp r1, r0` / `bge`, `ldr r0, [r4, #0xd8]` / `moveq r5, #1`,
   `add r0, sp, #8` / `bl 0x01025e98` / `bl 0x01000500` / `movne r5, #0`, `ldr r0, [r4, #0x78]` / `bl
   0x01009860`, `add r0, r0, #4` / `ldr r1, [r0, #4]` / `add r1, r1, #1`, `bl 0x0100412c`, `bl 0x01038760`,
   `bl 0x0100400c`, `ldr r2, [r1, #4]` / `blx r2`, `bl 0x0102bb44` / `bl 0x01026298`). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same.
   */
int32 Loader::readObject()
{
  int32 type = field_78;
  int32 ok = type > 0 && type < (field_18 == 0 ? 0x17 : 0x19) && rootLevelObjectsIndices[1].count == 0;
  CleanupHolder<Object3D> holder;
  Object3D *entry;
  Object3D *object;
  ErrorFrame frame;

  if (ok) {
    if (swv_setjmp(swv::tryPush(&frame)->env) == 0) {
      swv::tryArm(&frame);
      holder = swv::factoryNew(field_78);
      if (holder != NULL)
        swv::cleanupStack()->push(holder);
      holder->refCount += 1;
      entry = holder;
      objectTable.append((const uint32 * ) & entry);
      object = (Object3D *)(holder.release());
      referencedFlagsBeside.append((REFERENCED_FLAG_VALUES + 1));
      /* engine virtual call, slot +0x4: the class's M3G record this, given the record stream +0x7c
         (swvM3G_Read<Class> by ObjectType 1 .. 22: e.g. swvM3G_ReadAnimationController, vtable
         0x0100248C; swvM3G_ReadCompositingMode, 0x010022EC; swvM3G_ReadFog, 0x01002678;
         swvM3G_ReadMorphingMesh, 0x010021C4; swvM3G_ReadVertexBuffer, 0x01002210) */
      object->read(&recordStream);
      holder.destroy();
      swv::tryPop();
    }
    else
      ok = 0;
  }
  return ok;
}

/* ==== 0x01017CCC  (file offset 0x17CCC)  swvM3GReader_ReadExternalReferenceObject ==================== */
/* GUESS: name. The M3G reader's record handler for section 1 when the header says the file has external
   references (the header's +0xc; M3G file format section 10.2: they must be the only objects in the second
   section). It takes the record only when its ObjectType (+0x78) is 255 (External Reference); otherwise it
   returns 0, which fails the load. Inside a try frame (swv_TryPush / swv_setjmp / swv_TryArm; an error
   thrown returns 0): the native External Reference made (swvFactory_New(0xff)), kept in a cleanup holder
   and pushed on the engine's cleanup stack when not NULL (swv_CleanupStack, swvCleanupStack_Push); the
   word at +8 incremented (the reference count of its BREW interface +4, released by swv_NativeRelease in
   swvM3GReader_Destroy; not checked for NULL); appended to the object table +0xa0
   (swvM3GObjectTable_Append) and the 0 at 0x01040138 to the referenced flags +0xb0
   (swvReferencedFlagArray_Append, after the holder lets it go, swvCleanupHolder_Release_2); the record
   read with its virtual slot +4 from the record stream +0x7c; its object index (the table's count +0xa8 -
   1) appended to the list +0xd0 of external references (swvIntArray_Append;
   swvM3GReader_LastExternalReferenceURI reads it); the holder destroyed (swvCleanupHolder_Destroy_5) and
   the frame popped (swv_TryPop). Returns 1 when it was read. Evidence: 0x01017ccc - 0x01017dbc (`ldr r0,
   [r0, #0x78]` / `cmp r0, #0xff` / `moveq r5, #1`, `add r0, sp, #8` / `bl 0x01025e98` / `bl 0x01000500` /
   `movne r5, #0`, `mov r0, #0xff` / `bl 0x01009860`, `add r0, r0, #4` / `ldr r1, [r0, #4]` / `add r1, r1,
   #1`, `bl 0x0100412c`, `bl 0x01038760`, `bl 0x0100400c`, `ldr r2, [r1, #4]` / `blx r2`, `ldr r0, [r4,
   #0xa8]` / `sub r0, r0, #1` / `bl 0x0100406c`, `bl 0x0102bb44` / `bl 0x01026298`). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the
   same. */
int32 Loader::readExternalReferenceObject()
{
  int32 ok = field_78 == 0xff;
  CleanupHolder<Object3D> holder;
  Object3D *entry;
  Object3D *object;
  int32 index;
  ErrorFrame frame;

  if (ok) {
    if (swv_setjmp(swv::tryPush(&frame)->env) == 0) {
      swv::tryArm(&frame);
      holder = swv::factoryNew(0xff);
      if (holder != NULL)
        swv::cleanupStack()->push(holder);
      holder->refCount += 1;
      entry = holder;
      objectTable.append((const uint32 * ) & entry);
      object = (Object3D *)(holder.release());
      referencedFlagsBeside.append((REFERENCED_FLAG_VALUES + 1));
      /* engine virtual call, slot +0x4: the External Reference's M3G record this,
         swvM3G_ReadExternalReference (vtable 0x0100272C), given the record stream +0x7c */
      object->read(&recordStream);
      index = objectTable.count - 1;
      ((IntArray *)(&rootLevelObjectsIndices[1]))->append((const uint32 *)&index);
      holder.destroy();
      swv::tryPop();
    }
    else
      ok = 0;
  }
  return ok;
}

/* ==== 0x0101D8F4  (file offset 0x1D8F4)  swvM3GReader_SetExternalReference =========================== */
/* GUESS: name. A routine Ghidra has no function for, reached only by swvLoader_SetExternalReference's
   tail jump (0x010339a0). Resolves the reader's last pending External Reference (M3G file format
   section 10.2): its object index, the last of the word array at +0xd0 (items +0xd4, count +0xd8),
   names the object table's (+0xa0, items +0xa4) entry that object replaces: the new object's reference
   count (its +4 part's +4) taken, the old entry's dropped (swv_NativeRelease of its +4 part), then the
   pending list shortened by one (its last item moved into the removed place, itself). Evidence:
   0x0101d8f4 - 0x0101d970 (`ldr r0, [r0, #0xd8]` / `sub r7, r0, #1`, `ldr r0, [r4, #0xd4]` / `ldr r6`,
   `ldr r0, [r4, #0xa4]`, `addne r0, r0, #4`, `addne r5, r1, #4` / `ldrne r1, [r5, #4]` / `addne r1, r1,
   #1`, `blne swv_NativeRelease`, `subne r0, r5, #4` / `str r0, [r1]`, `str r0, [r4, #0xd8]`, `str r0,
   [r1, r7, lsl #2]`). */
void Loader::setExternalReference(Object3D *object)
{
  int32 last = rootLevelObjectsIndices[1].count - 1;
  int32 index = ((int32 *)rootLevelObjectsIndices[1].items)[last];
  Object3D *previous = (((Object3D * *)objectTable.items))[index];

  if (object != NULL)
    object->refCount++;
  if (previous != NULL)
    swv_NativeRelease(previous);
  (((Object3D * *)objectTable.items))[index] = object;
  rootLevelObjectsIndices[1].count = rootLevelObjectsIndices[1].count - 1;
  ((int32 *)rootLevelObjectsIndices[1].items)[last] = ((int32 *)rootLevelObjectsIndices[1].items)[rootLevelObjectsIndices[1].count];
}

/* ==== 0x01026198  (file offset 0x26198)  swvLoader_GetType =========================================== */
/* A routine Ghidra has no function for, reached only through the this-adjusting thunk at 0x0100244C (`sub
   r0, r0, #4` / `b`), slot +0x4 of the Loader's second engine vtable 0x01002438 (the object's +4; its
   first, 0x01002430: the destructor 0x01003428, slot +0x4 0x0102DA88; the tables stored by
   swvM3GReader_Construct); written from its disassembly (0x01026198 - 0x0102619c). GUESS: name. The
   Loader's getType: returns 28 (SWVT_LOADER, SwerveObjectType; one of Swerve's own types). object is not
   read. Evidence: `mov r0, #0x1c` / `bx lr`. */
int32 Loader::getType() const
{
  return SWVT_LOADER;
}

/* ==== 0x010265FC  (file offset 0x265FC)  swvM3GReader_UpdateChecksum ================================= */
/* GUESS: name. Adds length bytes at data to the M3G reader's running Adler-32 checksum (+0x3c; the file's
   checksum, JSR-184 1.1 file format, section 6.3 checksum): thunk_adler32 (zlib 1.1.4 adler32), data and
   length passed on in r1 and r2 untouched (Ghidra had dropped them). Callers: swvM3GReader_Feed (a
   section's length words). Returns the new checksum (r0 after the store). Evidence: 0x010265fc -
   0x01026610 (`ldr r0, [r0, #0x3c]`, `bl 0x01039594`, `str r0, [r4, #0x3c]`, `pop {r4, pc}`). Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
uint32 Loader::updateChecksum(const uint8 *data, uint32 length)
{
  uint32 checksum = adler32(field_3c, data, length);

  field_3c = checksum;
  return checksum;
}

/* ==== 0x01029010  (file offset 0x29010)  swvM3GReader_Construct ====================================== */
/* GUESS: name. Constructs an M3G reader (swvM3GReader_New calls it): its base (swvM3GParser_Construct),
   its vtables (0x01002410 at +0, 0x01002438 at +4), the record reader's state +0x70 .. +0x78 = 0, and its
   containers: +0x7c (swvM3GRecord_Construct), then four engine arrays (swvArray_Construct each, then its
   vtable): +0xa0 (0x01002598), +0xb0 (0x01001EC0), +0xc0 and +0xd0 (both 0x01001EE8); +0xe0 = 0. Returns
   reader. Evidence: 0x01029010 - 0x010290ac (`mov r4, r0` / `bl 0x01028630`, r0 the object: Ghidra had
   dropped it; `ldr r7, [0x10290c0]` / `add r7, pc, r7` kept for both last arrays). */
Loader::Loader()
{
  recordReaderState = 0;
  field_74 = 0;
  field_78 = 0;
  nativeHeaderObject = 0;
}

/* ==== 0x0102B204  (file offset 0x2B204)  swvM3GReader_Destroy ======================================== */
/* GUESS: name. A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached
   only through slot +0x0 of the engine vtable 0x01002410: the M3G reader's destructor (swv_types.h, the
   M3G reader; swvM3GReader_Construct builds what it tears down). Its two tables stored again (0x01002410
   at +0, 0x28 bytes on, 0x01002438, at +4); the native Header object (+0xe0) deleted (its slot +0,
   swvM3GHeader_Destroy, deleting 1) when set; each loaded object of the object table (+0xa0: items +0xa4,
   count +0xa8, reloaded each time) released (swv_NativeRelease on its +4) when set; the External
   References' and root-level indices (+0xd0, +0xc0: vtable 0x01001EE8, its slot +0 swvIntArray_Destroy
   called directly, deleting 0); the referenced flags (+0xb0, vtable 0x01001EC0) and the object table
   (vtable 0x01002598, swvM3GObjectTable_Destroy's body) torn down inline (helper_free on the items and,
   when the count is -1, on the new buffer), each ending with the root table 0x0100203C; the record stream
   (+0x7c, swvM3GRecord_Destroy, deleting 0) and the base class's part (swvM3GParser_Destroy, deleting 0;
   swvM3GReader_Construct's swvM3GParser_Construct builds it); then, when deleting is set, the reader freed
   (helper_free's second entry, 0x0102990c; a tail jump at 0x0102b30c). Evidence: 0x0102b204 - 0x0102b310
   (`str r0, [r4]` / `add r0, r0, #0x28` / `str r0, [r4, #4]`, `ldr r0, [r4, #0xe0]` / `blxne r2` with r1
   1, `addne r0, r0, #4` / `blne 0x01019f28` in the loop (count `ldr r0, [r4, #0xa8]` at the test), `bl
   0x01029cc4` on +0xd0 then +0xc0, `str r0, [r4, #0xb0]`, `str r0, [r4, #0xa0]`, each with `bl 0x01029908`
   / `bleq 0x01029908`, `bl 0x0102b83c` on +0x7c, `bl 0x0102a280` on r4, `cmp r7, #0` / `bne 0x0102990c`).
   Verified against the binary under emulation (unicorn, callees stubbed): 2,500 cases with the other five,
   the same. */
Loader::~Loader()
{
  M3GHeader *header;
  Object3D *object;
  int32 i;

  header = nativeHeaderObject;
  if (header != NULL) {
    /* engine virtual call, slot +0x0: the Header's destructor (swvM3GHeader_Destroy), deleting (1) */
    delete header;
  }
  for (i = 0; i < objectTable.count; i++) {
    object = (((Object3D * *)objectTable.items))[i];
    if (object != NULL)
      swv_NativeRelease(static_cast<RootInterface *>(object));
  }
}

/* ==== 0x0102DA68  (file offset 0x2DA68)  swvM3GReader_HasExternalReferences ========================== */
/* GUESS: name. The M3G reader's engine vtable 0x01002410 slot +0x24 (its last): 1 when reader has read
   any External Reference (M3G file format section 10.2: the count, +0xd8, of its list at +0xd0 of their
   object-table indices, which the record reader swvM3GReader_ReadObject appends to after
   swvM3G_ReadExternalReference), else 0. swvM3GReader_Feed asks it once a section's checksum is good
   (state 0xf) and stops there when it gives 1, so the Loader can fetch the referenced files before the
   rest (the external references have a section of their own after the header, M3G file format section
   4; the URI: swvM3GReader_LastExternalReferenceURI). Evidence: 0x0102da68 - 0x0102da78 (`ldr r0, [r0,
   #0xd8]` / `cmp r0, #0` / `movle r0, #0` / `movgt r0, #1`). */
int32 Loader::hasExternalReferences() const
{
  return rootLevelObjectsIndices[1].count > 0;
}

/* ==== 0x01033338  (file offset 0x33338)  swvLoader_ReadBuffer ======================================== */
/* GUESS: name. Loads an M3G (or, with allowSwerve, Swerve) file held in memory (length bytes at data) into
   the BREW Loader object po, swvLoader_LoadStream's counterpart for a buffer: swvLoader_Begin; when the
   reader wants data (-1), swvLoader_Feed of the whole buffer; when it stops part-way (the External
   References' section read, a result >= 0) the referenced files are fetched
   (swvLoader_FetchExternalReferences, no base name: only absolute names) and the rest fed, or on a failed
   fetch swvLoader_Fail(-10); then swvLoader_End when the reader still reads (-1) or had data past the
   file's end (-11, taken as the end); when the reader ended cleanly +0x10 is set (loaded), else
   swvLoader_DecodePng, the PNG decoder, may still make an Image2D of the buffer at +0xc (JSR-184 1.1,
   Loader: PNG files load as an Image2D; then +0x10 set and 0), otherwise the error, or the reader's
   result. The second swvLoader_Feed passes 0 and -offset where the first passed length twice (as the
   binary does). Called by swvLoader_LoadBuffer (Loader slot 3). Evidence: 0x01033338 - 0x01033470 (`and
   r1, r1, #0xff`, `bl swvLoader_Begin`, `str r6, [sp]` / `mov r1, r6` the first `bl swvLoader_Feed`, `mov
   r1, #0` / `bl swvLoader_FetchExternalReferences`, `rsb r2, r8, #0` / `mov r1, sl` the second, `cmn r0,
   #0xb` / `mvneq r0, #0`, `bl swvLoader_End`, `mvn r1, #9` / `bl swvLoader_Fail`, `streq fp, [r5, #0x10]`,
   `mov r0, r6` / `mov r1, r7` / `bl swvLoader_DecodePng`; Ghidra had passed three phantom arguments to
   swvLoader_Begin and made the result 64 bits). */
int32 api::Loader_ReadBuffer(ISwerveObject *po, uint8 allowSwerve, int32 length, const uint8 *data)
{
  int32 result;
  int32 state;
  int32 offset;

  result = api::Loader_Begin(po, allowSwerve, &state);
  if (result == 0 && state == -1) {
    result = api::Loader_Feed(po, length, data, 0, length, &state);
    if (result == 0 && state >= 0) {
      offset = state;
      result = api::Loader_FetchExternalReferences(po, NULL);
      if (result != 0)
        api::Loader_Fail(po, -10);
      else
        result = api::Loader_Feed(po, 0, data, offset, -offset, &state);
    }
  }
  if (result == 0 && (state == -11 || state == -1)) {
    state = -1;
    result = api::Loader_End(po, &state);
  }
  if (result == 0 && state == -1)
    ((LoaderObject *)po)->loaded = 1;
  else if (Loader::decodePng((int32)length, data, (void **)(&((LoaderObject *)po)->image)) == 0 &&
           ((LoaderObject *)po)->image != NULL) {
    ((LoaderObject *)po)->loaded = 1;
    result = 0;
  }
  else if (result == 0)
    result = state;
  return result;
}

/* ==== 0x01033474  (file offset 0x33474)  swvLoader_LoadStream ======================================== */
/* GUESS: name. Loads an M3G (or, with allowSwerve, Swerve) file into the BREW Loader object po through its
   read callback (+0x18, with its stream object at +0x14: swvLoader_ReadFile on an IFileMgr for files or
   swvLoader_ReadArchiveEntry on an Ext100 stream, set by swvLoader_Load / swvLoader_LoadBuffer):
   swvLoader_Begin; then, while the reader wants more (-1), reads up to 0x400 bytes into a stack buffer
   (name passed to the first read only) and feeds them with swvLoader_Feed; when the reader stops part-way
   (the External References' section read, a result >= 0) fetches the referenced files
   (swvLoader_FetchExternalReferences) and feeds the rest of the buffer. Then the callback once more with
   nothing (closing the stream), swvLoader_End when still reading, swvLoader_Fail(-10) after a failed read
   or fetch; when the reader ended cleanly +0x10 is set (loaded), else swvLoader_ReadImageStream(po, name,
   +0xc) may still supply the objects (then +0x10 set and 0), otherwise the error, or the reader's result.
   Callers: swvLoader_Load (Loader slot 4) and swvLoader_FetchExternalReferences (the child Loader, with
   swvLoader_IsSwerveFile's kind). Evidence: 0x01033474 - 0x01033630 (`sub sp, sp, #0x400` / `#0x14`, `and
   r1, r1, #0xff`, `bl swvLoader_Begin`, `cmp r8, #1` / `movne r1, #0` / `moveq r1, r7`, `mov r2, #0x400` /
   `blx ip`, the two `bl swvLoader_Feed`, `bl swvLoader_FetchExternalReferences`, the closing `blx ip` with
   0s, `bl swvLoader_End`, `mvnne r1, #9` / `blne swvLoader_Fail`, `streq r6, [r5, #0x10]`, `bl
   swvLoader_ReadImageStream`). */
int32 api::Loader_LoadStream(ISwerveObject *po, uint8 allowSwerve, const char *name)
{
  int32 result;
  int32 state;
  int32 length = 0;
  int32 reads = 0;
  int32 failed = 0;
  int32 offset;
  uint8 buffer[0x400];

  result = api::Loader_Begin(po, allowSwerve, &state);
  while (result == 0 && state == -1) {
    reads++;
    /* the read callback (+0x18): swvLoader_ReadFile or swvLoader_ReadArchiveEntry */
    result = (*((LoaderObject *)po)->read)(po,reads == 1 ? name : NULL,0x400,buffer,&length);
    if (result != 0) {
      failed = 1;
      break;
    }
    if (state != -1 || length == 0)
      break;
    result = api::Loader_Feed(po, length, buffer, 0, length, &state);
    if (result != 0)
      break;
    offset = state;
    if (offset >= 0) {
      result = api::Loader_FetchExternalReferences(po, name);
      if (result != 0) {
        failed = 1;
        break;
      }
      result = api::Loader_Feed(po, length, buffer, offset, length - offset, &state);
      if (result != 0)
        break;
    }
    if (length == 0)
      break;
  }
  /* the read callback with nothing: closes the stream */
  (*((LoaderObject *)po)->read)(po,NULL,0,NULL,&length);
  if (result == 0 && state == -1)
    result = api::Loader_End(po, &state);
  if (failed)
    api::Loader_Fail(po, -10);
  if (result == 0 && state == -1)
    ((LoaderObject *)po)->loaded = 1;
  else if (api::Loader_ReadImageStream(po, name, (void **)(&((LoaderObject *)po)->image)) == 0 &&
           ((LoaderObject *)po)->image != NULL) {
    ((LoaderObject *)po)->loaded = 1;
    result = 0;
  }
  else if (result == 0)
    result = state;
  return result;
}

/* ==== 0x01033690  (file offset 0x33690)  swvLoader_GetReaderObject =================================== */
/* GUESS: name. swvLoader_GetObject's path once the Loader read a file: the index-th of the loaded root
   objects (JSR-184 1.1, Loader.load: the returned array), i.e. the object table's (+0xa4) entry that
   the reader's root index list (+0xc4) names, wrapped as a BREW object in *ppo (swv_WrapObject; its
   native +4 part, NULL kept). Inside an error frame: an engine error becomes the result
   (swv_ErrorToResult). Evidence: 0x01033690 - 0x01033710 (`bl swv_TryPush` / `bl swv_setjmp`, `bl
   swv_TryArm`, `ldr r0, [r5, #4]` / `subne r0, r0, #4`, `ldr r1, [r0, #0xc4]` / `ldr r0, [r0, #0xa4]`,
   `addne r0, r0, #4`, `bl swv_WrapObject`, `bl swv_TryPop`, `bl swv_ErrorToResult`). */
int32 api::Loader_GetReaderObject(ISwerveObject *po, int32 index, ISwerveObject **ppo)
{
  int32 result;
  Loader *reader;
  Object3D *native;
  ErrorFrame frame;

  result = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    reader = static_cast<Loader *>((RootInterface *)po->pNative);
    native = (Object3D *)((((Object3D * *)reader->objectTable.items))[((int32 *)reader->rootLevelObjectsIndices[0].items)[index]]);
    result = swv_WrapObject(native, ppo);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x01033714  (file offset 0x33714)  swvLoader_GetReaderObjectCount ============================== */
/* GUESS: name. A routine Ghidra has no function for, reached only by swvLoader_GetObjectCount's tail
   branch (0x01039a18): the number of root objects the Loader's native reader (po->pNative, less 4 when
   not NULL) read (+0xc8) into *pCount. The count is also left in r0, so it is returned. Evidence:
   0x01033714 - 0x01033728 (`ldr r0, [r0, #4]` / `subne r0, r0, #4`, `ldr r0, [r0, #0xc8]`, `str r0,
   [r1]`, `bx lr`). */
int32 api::Loader_GetReaderObjectCount(ISwerveObject *po, int32 *pCount)
{
  Loader *reader = static_cast<Loader *>((RootInterface *)po->pNative);
  return *pCount = reader->rootLevelObjectsIndices[0].count;
}

/* ==== 0x0103372C  (file offset 0x3372C)  swvLoader_LastExternalReferenceURI ========================== */
/* GUESS: name. On the BREW Loader object po (its native object, po->pNative less 4 when not NULL, is the
   M3G reader): *pLength = swvM3GReader_LastExternalReferenceURI(reader, size, buffer), the last External
   Reference's URI length (-1 for none), its bytes copied into buffer when it fits. Not in a vtable:
   swvLoader_FetchExternalReferences, the Loader's fetch of the referenced files (JSR-184 1.1, Loader; M3G
   file format section 10.2), calls it twice, first with no buffer for the length, then with a buffer of
   length + 1 and adds the 0. r0 is left the length, which neither call reads, hence void. Ghidra had
   dropped size and buffer at the inner call (r1 and r2 passed through). Evidence: 0x0103372c - 0x01033748
   (`mov r4, r3`, `ldr r0, [r0, #4]` / `subne r0, r0, #4`, `bl 0x010119a8`, `str r0, [r4]`). */
void api::Loader_LastExternalReferenceURI(ISwerveObject *po, int32 size, VertexBuffer *buffer, int32 *pLength)
{
  Loader *reader = static_cast<Loader *>((RootInterface *)po->pNative);
  *pLength = reader->lastExternalReferenceURI(size, buffer);
}

/* ==== 0x0103374C  (file offset 0x3374C)  swvLoader_IsSwerveFile ====================================== */
/* GUESS: name. On the BREW Loader object po: *pSwerve = its native M3G reader's (po->pNative, +4, less 4)
   file identifier kind (+0x14: 0 the M3G one, 1 Swerve's own; swv_types.h, the M3G reader). Not in the
   vtable: swvLoader_FetchExternalReferences, the Loader's fetch of an External Reference (M3G file format
   section 10.2), calls it on the parent Loader and loads the referenced file into a new Loader with
   swvLoader_LoadStream(child, swerve, uri), so a referenced file may use Swerve's identifier and object
   types only when the referencing one did. Evidence: 0x0103374c - 0x01033760 (`ldr r0, [r0, #4]` / `subne
   r0, r0, #4`, `ldr r0, [r0, #0x14]` / `str r0, [r1]`). */
void api::Loader_IsSwerveFile(ISwerveObject *po, int32 *pSwerve)
{
  const Loader *reader = static_cast<Loader *>((RootInterface *)po->pNative);
  *pSwerve = reader->field_14;
}

/* ==== 0x010337A8  (file offset 0x337A8)  swvLoader_Feed ============================================== */
/* GUESS: name. On the BREW Loader object po, in an error frame, the native M3G reader's (po->pNative,
   less 4 when not NULL) swvM3GReader_Feed(reader, array, data, offset, length), its result (-1 while it
   needs more, the bytes used when the file ended, or an error) kept in *pResult, through its engine
   vtable (slot +0x8, a self-relative entry); returns 0, or on an error its result code
   (swv_ErrorToResult). Called by swvLoader_ReadBuffer and swvLoader_LoadStream. Evidence: 0x010337a8 -
   0x01033830 (the frame at sp + 8, `ldr r6, [sp, #0xb4]` / `ldr r5, [sp, #0xb0]`, `str r5, [sp]`, `ldr
   r3, [r1, #8]` / `add ip, r3, r1`, `blx ip`, `str r0, [r6]`; Ghidra had dropped the swv_TryPush and
   swv_ErrorToResult arguments). */
int32 api::Loader_Feed(ISwerveObject *po, int32 array, const uint8 *data, int32 offset, int32 length, int32 *pResult)
{
  int32 result = 0;
  int32 error;
  Loader *reader;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    reader = static_cast<Loader *>((RootInterface *)po->pNative);
    /* engine virtual call, slot +0x8: swvM3GReader_Feed */
    *pResult = reader->feed(array, data, offset, length);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01033834  (file offset 0x33834)  swvLoader_End =============================================== */
/* GUESS: name. On the BREW Loader object po, in an error frame, the native M3G reader's (po->pNative,
   less 4 when not NULL) swvM3GReader_End(reader), its result (-1, or -10) kept in *pResult, through its
   engine vtable (slot +0xc, a self-relative entry); returns 0, or on an error its result code
   (swv_ErrorToResult). Called by swvLoader_ReadBuffer and swvLoader_LoadStream. Evidence: 0x01033834 -
   0x0103389c (the frame at sp, `ldr r0, [r5, #4]` / `subne r0, r0, #4`, `ldr r2, [r1, #0xc]` / `add r1,
   r2, r1`, `blx r1` with r0 the reader, `str r0, [r6]`; Ghidra had dropped the swv_TryPush and
   swv_ErrorToResult arguments, and the reader passed to the slot). */
int32 api::Loader_End(ISwerveObject *po, int32 *pResult)
{
  int32 result = 0;
  int32 error;
  Loader *reader;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    reader = static_cast<Loader *>((RootInterface *)po->pNative);
    /* engine virtual call, slot +0xc: swvM3GReader_End */
    *pResult = reader->end();
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x010338A0  (file offset 0x338A0)  swvLoader_Begin ============================================= */
/* GUESS: name. On the BREW Loader object po, in an error frame, the native M3G reader's (po->pNative, less
   4 when not NULL) swvM3GReader_Begin(reader, allowSwerve != 0), its result (-1 begun, -5 when a file
   identifier was already begun) kept in *pResult, through its engine vtable (slot +0x4, a self-relative
   entry); returns 0, or on an error its result code (swv_ErrorToResult). Called by swvLoader_ReadBuffer
   and swvLoader_LoadStream. Evidence: 0x010338a0 - 0x01033914 (the frame at sp + 4, `ldr r0, [r5, #4]` /
   `subne r0, r0, #4`, `ldr r3, [r2, #4]` / `add r2, r3, r2`, `movs r1, r6` / `movne r1, #1`, `blx r2`,
   `str r0, [r7]`; Ghidra had dropped the swv_TryPush and swv_ErrorToResult arguments;
   swvLoader_ReadBuffer's call had three phantom arguments). */
int32 api::Loader_Begin(ISwerveObject *po, int32 allowSwerve, int32 *pResult)
{
  int32 result = 0;
  int32 error;
  Loader *reader;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    reader = static_cast<Loader *>((RootInterface *)po->pNative);
    /* engine virtual call, slot +0x4: swvM3GReader_Begin */
    *pResult = reader->begin(allowSwerve != 0);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01033918  (file offset 0x33918)  swvLoader_Fail ============================================== */
/* GUESS: name. On the BREW Loader object po, in an error frame, the native M3G reader's (po->pNative, less
   4 when not NULL) swvM3GReader_Fail(reader, error), which marks the read failed and keeps error as the
   first error code, through its engine vtable (slot +0x10, a self-relative entry); returns 0, or on an
   error its result code (swv_ErrorToResult). Called by swvLoader_ReadBuffer and swvLoader_LoadStream.
   Evidence: 0x01033918 - 0x01033980 (the frame at sp, `mov r1, r5`, `ldr r3, [r2, #0x10]` / `add r2, r3,
   r2`, `blx r2`; Ghidra had dropped the swv_TryPush and swv_ErrorToResult arguments). */
int32 api::Loader_Fail(ISwerveObject *po, int32 error)
{
  int32 result = 0;
  int32 frameError;
  Loader *reader;
  ErrorFrame frame;

  frameError = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (frameError == 0) {
    swv::tryArm(&frame);
    reader = static_cast<Loader *>((RootInterface *)po->pNative);
    /* engine virtual call, slot +0x10: swvM3GReader_Fail */
    reader->fail(error);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(frameError);
  return result;
}

/* ==== 0x01033984  (file offset 0x33984)  swvLoader_SetExternalReference ============================== */
/* GUESS: name. On the BREW Loader object po: its native M3G reader's (po->pNative, less 4 when not
   NULL) last pending External Reference resolved to object's native one (object->pNative less 4; NULL
   for either NULL) by swvM3GReader_SetExternalReference, a tail jump (Ghidra had run that routine into
   this function). Called by swvLoader_FetchExternalReferences. Evidence: 0x01033984 - 0x010339a0 (`ldr
   r0, [r0, #4]` / `subne r0, r0, #4`, `cmp r1, #0` / `ldrne r1, [r1, #4]` / `subne r1, r1, #4`, `b
   0x0101d8f4`). */
void api::Loader_SetExternalReference(ISwerveObject *po, ISwerveObject *object)
{
  Loader *reader = static_cast<Loader *>((RootInterface *)po->pNative);
  Object3D *native = NULL;

  if (object != NULL)
    native = static_cast<Object3D *>((RootInterface *)object->pNative);
  reader->setExternalReference(native);
}

/* ==== 0x010399C4  (file offset 0x399C4)  swvLoader_GetObject ========================================= */
/* GUESS: name. Loader slot 6 (+0x18; kh_types.h SwerveLoaderVtbl GetObject; JSR-184 1.1, Loader.load:
   the returned array's elements): when a PNG made an Image2D (+0xc) that one, AddRef'd, in *ppo and 0
   (index not checked); otherwise swvLoader_GetReaderObject(po, index, ppo). Evidence: 0x010399c4 -
   0x01039a0c (`ldr r2, [r0, #0xc]`, `ldr r1, [r1]` / `blx r1`, `ldr r0, [r4, #0xc]` / `str r0, [r6]`,
   `bl swvLoader_GetReaderObject`). */
int32 api::Loader_GetObject(ISwerveObject *po, int32 index, ISwerveObject **ppo)
{
  int32 result = 0;
  ISwerveObject *image = (ISwerveObject *)(((LoaderObject *)po)->image);

  if (image != NULL) {
    (*image->pvt->AddRef)(image);
    *ppo = (ISwerveObject *)(((LoaderObject *)po)->image);
  }
  else
    result = api::Loader_GetReaderObject(po, index, ppo);
  return result;
}

/* ==== 0x01039A10  (file offset 0x39A10)  swvLoader_GetObjectCount ==================================== */
/* GUESS: name. Loader slot 5 (+0x14; kh_types.h SwerveLoaderVtbl GetObjectCount; JSR-184 1.1,
   Loader.load: the returned array's length): 1 when a PNG made an Image2D (+0xc), otherwise
   swvLoader_GetReaderObjectCount, a tail branch (Ghidra had run that routine into this function), in
   *pCount; the count is also left in r0. Evidence: 0x01039a10 - 0x01039a24 (`ldr r2, [r0, #0xc]`, `beq
   0x01033714`, `movne r0, #1` / `strne r0, [r1]`). */
int32 api::Loader_GetObjectCount(ISwerveObject *po, int32 *pCount)
{
  if (((LoaderObject *)po)->image == NULL)
    return api::Loader_GetReaderObjectCount(po, pCount);
  return *pCount = 1;
}

/* ==== 0x01039A28  (file offset 0x39A28)  swvLoader_LoadBuffer ======================================== */
/* GUESS: name. Loader slot 3 (+0xc; kh_types.h SwerveLoaderVtbl LoadBuffer; JSR-184 1.1,
   Loader.load(byte[], int)): an IFileMgr (ISHELL_CreateInstance on the applet's shell, AEECLSID_FILEMGR)
   becomes the Loader's stream object (+0x14) with the file read callback swvLoader_ReadFile (+0x18), for
   the External References a buffer may name, and swvLoader_ReadBuffer(po, 1, length, data) loads the
   buffer; the IFileMgr is released after. Returns its result, or CreateInstance's error. Evidence:
   0x01039a28 - 0x01039aa0 (`bl helper_GetAppInstance` / `ldr r0, [r0, #0xc]`, `ldr r3, [r1, #8]` / `blx
   r3`, `str r0, [r5, #0x14]`, `add r0, pc, r0` / `str r0, [r5, #0x18]`, `mov r1, #1` / `bl
   swvLoader_ReadBuffer`, `ldr r1, [r1, #4]` / `blx r1`; Ghidra had added two arguments to CreateInstance
   and a fourth parameter). */
int32 api::Loader_LoadBuffer(ISwerveObject *po, int32 length, const uint8 *data)
{
  IShell *shell;
  IFileMgr *fileMgr;
  int32 result;

  shell = ((AEEApplet *)helper_GetAppInstance())->m_pIShell;
  result = shell->CreateInstance(AEECLSID_FILEMGR_VALUE, (void * *) & fileMgr);
  if (result == 0) {
    ((LoaderObject *)po)->stream = fileMgr;
    /* the file read callback swvLoader_ReadFile */
    ((LoaderObject *)po)->read = api::Loader_ReadFile;
    result = api::Loader_ReadBuffer(po, 1, length, data);
    fileMgr->Release();
  }
  return result;
}

/* ==== 0x01039AAC  (file offset 0x39AAC)  swvLoader_Load ============================================== */
/* GUESS: name. Loader slot 4 (+0x10; kh_types.h SwerveLoaderVtbl Load; JSR-184 1.1, Loader.load(String)):
   a name "swvarc:archive!member" (strncmp with "swvarc:" (0x0103FA68), 7) is read from a SWVARC archive: a
   strdup of the name (error 2, ENOMEMORY, without), cut at the "!" (0x0103FA70, strstr; error 259 without
   it), an Ext100 archive (swv_Create_Ext100) opened on the archive's name (its slot 4, swvArchive_Open)
   becomes the stream object (+0x14) with the archive read callback swvLoader_ReadArchiveEntry (+0x18), and
   swvLoader_LoadStream(po, 1, member); the archive released (its slot 1, swvExt_Release) and the copy
   freed. Any other name is a file: an IFileMgr (ISHELL_CreateInstance, AEECLSID_FILEMGR) with the file
   read callback swvLoader_ReadFile and swvLoader_LoadStream(po, 1, name), the IFileMgr released after. The
   game calls it (kh_mod.c). Evidence: 0x01039aac - 0x01039c04 (`ldr r3, [r0, #0xcc]` / `mov r2, #7` / `blx
   r3`, `ldr r1, [r0, #0xf4]` / `blx r1`, `add r4, r0, #7` / `moveq r4, #2`, `ldr r2, [r0, #0xd8]` / `blx
   r2`, `ldreq r4` 259, `strb r1, [r0]` / `add r7, r0, #1`, `bl swv_Create_Ext100`, `ldr r2, [r1, #0x10]` /
   `blx r2`, the two `str` +0x14 / +0x18 and `bl swvLoader_LoadStream` of each branch, `ldr r1, [r1, #4]` /
   `blx r1`, `ldr r1, [r0, #0x6c]` / `blx r1`; Ghidra had dropped the archive's release receiver and added
   a third and fourth parameter). */
int32 api::Loader_Load(ISwerveObject *po, const char *name)
{
  int32 result;
  char *copy;
  char *member;
  ExtObject *archive;
  IShell *shell;
  IFileMgr *fileMgr;

  if ((*g_pHelperFuncs->strncmp)(STRING_SWVARC_COLON,name,7) == 0) {
    copy = (*g_pHelperFuncs->strdup)(name);
    if (copy == NULL)
      result = 2;
    else {
      member = (*g_pHelperFuncs->strstr)(copy,STRING_EXCLAMATION_MARK);
      if (member == NULL)
        result = 259;
      else {
        *member = 0;
        swv_Create_Ext100((void **)(&archive));
        /* the archive's slot 4: swvArchive_Open(archive, the archive's name) */
        result = (*((const Ext100Vtbl *)archive->pvt)->Open)(archive,copy + 7);
        if (result == 0) {
          ((LoaderObject *)po)->stream = archive;
          /* the archive read callback swvLoader_ReadArchiveEntry */
          ((LoaderObject *)po)->read = api::Loader_ReadArchiveEntry;
          result = api::Loader_LoadStream(po, 1, member + 1);
        }
        /* the archive's slot 1: swvExt_Release */
        (*((const Ext101Vtbl *)archive->pvt)->Release)(archive);
      }
      (*g_pHelperFuncs->free)(copy);
    }
  }
  else {
    shell = ((AEEApplet *)helper_GetAppInstance())->m_pIShell;
    result = shell->CreateInstance(AEECLSID_FILEMGR_VALUE, (void * *) & fileMgr);
    if (result == 0) {
      ((LoaderObject *)po)->stream = fileMgr;
      /* the file read callback swvLoader_ReadFile */
      ((LoaderObject *)po)->read = api::Loader_ReadFile;
      result = api::Loader_LoadStream(po, 1, name);
      fileMgr->Release();
    }
  }
  return result;
}

/* ==== 0x01039C24  (file offset 0x39C24)  swvLoader_FetchExternalReferences =========================== */
/* GUESS: name. Fetches the files the External References of the file being read name (M3G file format
   section 10.2), last first, while the reader holds any: the last one's URI
   (swvLoader_LastExternalReferenceURI, once for its length (-1: none left), then into a helper_malloc'd
   copy with a 0 added; 0x10001 without memory); a relative URI (swv_IsRelativePath) is joined to the
   directory of the loading file's name (swv_JoinPath; 0x1000E when there is no name, as for a buffer);
   then a new Loader (ISwerve CreateObject, SWV_LOADER) sharing the stream object and read callback (+0x14
   / +0x18) loads it with swvLoader_LoadStream, allowSwerve the referencing file's kind
   (swvLoader_IsSwerveFile; 1 before it is read), and its first object (swvLoader_GetObjectCount /
   swvLoader_GetObject, Loader slots 5 and 6) resolves the reference (swvLoader_SetExternalReference) and
   is released; no object makes the result 0x10001. The new Loader is released whether or not CreateObject
   made one (as the binary does). Stops at the first error. Called by swvLoader_LoadStream and
   swvLoader_ReadBuffer. Evidence: 0x01039c24 - 0x01039de4 (`ldr fp, [pc, #0x1a4]` 0x1000E / `sub sb, fp,
   #0xd`, `str r0, [sp, #0xc]` 1, the two `bl swvLoader_LastExternalReferenceURI`, `bl helper_malloc`,
   `strb sl, [r5, r0]`, `bl swv_IsRelativePath`, the two `bl swv_JoinPath`, `bl swv_GetSwerveObject` / `ldr
   r3, [r1, #0x10]` / `mov r1, #0xe`, `bl swvLoader_IsSwerveFile`, `bl swvLoader_LoadStream`, `bl
   swvLoader_GetObjectCount`, `bl swvLoader_GetObject`, the two Release `blx r1`, `bl
   swvLoader_SetExternalReference` with r1 the object, `bl helper_free`; Ghidra had dropped
   swvLoader_SetExternalReference's object). */
int32 api::Loader_FetchExternalReferences(ISwerveObject *po, const char *name)
{
  int32 result = 0;
  int32 length;
  int32 swerve = 1;
  int32 count;
  char *uri;
  char *path;
  ISwerve *swerveObject;
  ISwerveObject *loader;
  ISwerveObject *object;

  do {
    api::Loader_LastExternalReferenceURI(po, 0, NULL, &length);
    if (length != -1) {
      uri = (char *)operator new((uint32)(length + 1));
      if (uri == NULL)
        return 0x0001000e - 0xd;
      api::Loader_LastExternalReferenceURI(po, length, (VertexBuffer *)uri, &length);
      uri[length] = 0;
      if (swv::isRelativePath(uri) != 0) {
        if (name == NULL)
          result = 0x0001000e;
        else {
          path = (char *)operator new(swv::joinPath(name, uri, NULL));
          if (path == NULL)
            result = 0x0001000e - 0xd;
          else {
            swv::joinPath(name, uri, path);
            operator delete(uri);
            uri = path;
          }
        }
      }
      if (result == 0) {
        object = NULL;
        swerveObject = swv_GetSwerveObject();
        result = (*swerveObject->pvt->CreateObject)(swerveObject,SWV_LOADER,(void **)&loader);
        if (result == 0) {
          ((LoaderObject *)loader)->stream = ((LoaderObject *)po)->stream;
          ((LoaderObject *)loader)->read = ((LoaderObject *)po)->read;
          api::Loader_IsSwerveFile(po, &swerve);
          result = api::Loader_LoadStream(loader, (uint8)swerve, uri);
          if (result == 0) {
            api::Loader_GetObjectCount(loader, &count);
            if (count > 0)
              result = api::Loader_GetObject(loader, 0, &object);
          }
        }
        (*loader->pvt->Release)(loader);
        if (object == NULL)
          result = 0x0001000e - 0xd;
        else {
          api::Loader_SetExternalReference(po, object);
          (*object->pvt->Release)(object);
        }
      }
      operator delete(uri);
    }
  } while (result == 0 && length != -1);
  return result;
}

/* ==== 0x0103A77C  (file offset 0x3A77C)  swvLoader_DecodePng ========================================= */
/* GUESS: name. The engine's PNG decoder (JSR-184 1.1, Loader: a PNG file loads as an Image2D), over
   libpng 1.2.0: *ppImage = NULL; for data with the 8-byte PNG signature (png_sig_cmp), a png_struct
   ("1.2.0", the default error and warning handlers) and its info; under png_setjmp (swv_setjmp on the
   png_struct's jmpbuf, a longjmp from png_error coming back to the clean-up) reads the length bytes
   through swvPng_ReadFromMemory (png_set_read_fn), the header (png_read_info, png_get_IHDR), tRNS when
   valid (PNG_INFO_tRNS 0x10, png_get_tRNS), 16-bit samples stripped to 8 (png_set_strip_16) and
   1-, 2- and 4-bit ones unpacked to a byte (png_set_packing). The JSR-184 format and the bytes a row by
   the colour type: grey LUMINANCE (0x61, width) or, with a tRNS key and fewer than 16 bits,
   LUMINANCE_ALPHA (0x62, width * 2); RGB (0x63, width * 3) or, keyed, RGBA (0x64, width * 4); a
   palette's indices (width), the palette (png_get_PLTE) copied as RGB, or RGBA with each entry's tRNS
   alpha (0xff past num_trans), to a helper_malloc'd block; grey + alpha LUMINANCE_ALPHA, RGBA RGBA; other
   colour types fail (the binary tests a stack copy of result, 0 there). Then the pixels (height *
   row bytes) and a row pointer table (helper_malloc), png_read_image, png_read_end, and an Image2D from
   ISwerve's CreateObject (SWV_IMAGE2D 10) into *ppImage: a palette image through its slot +0x4c
   (swvImage2D_InitFromPalette: format, width, height, the index bytes, the palette bytes); else samples
   under 8 bits scaled up to 0 .. 0xff (the table at 0x0103FA74 by bit depth: 1 0xff, 2 0x55, 4 0x11, 8
   1), a keyed image expanded in place from its last pixel back to grey + alpha or RGBA (alpha 0 where
   the pixel is the tRNS colour, scaled like the samples, else 0xff), then slot +0x48
   (swvImage2D_InitFromPixels: format, width, height, the bytes). Frees the pixels, the palette and the
   rows and destroys the png_struct (png_destroy_read_struct). After a longjmp the pixels and rows are
   what they were at the setjmp, NULL (the binary keeps them in registers swv_setjmp restores), so a
   png_error from png_read_image or png_read_end leaks them; the palette copy, kept on the stack, is
   freed. Returns CreateObject's or the Init call's result; 0 when there is nothing to decode or the
   decode fails (*ppImage then NULL). Evidence: 0x0103a77c - 0x0103ad18 (`str r0, [r1]` *ppImage, `bl
   png_sig_cmp` (8), `bl png_create_read_struct` / `bl png_create_info_struct`, `mvn r5, #0`, `bl
   swv_memcpy_word_aligned` (0x24), `bl swv_setjmp` / `bne 0x0103ace8`, `bl png_set_read_fn`, `bl
   png_read_info`, `bl png_get_IHDR` (interlace, compression and filter NULL), `mov r2, #0x10` / `bl
   png_get_valid`, `bl png_get_tRNS`, `bleq png_set_strip_16`, `bllt png_set_packing`, `addls pc, pc,
   r0, lsl #2` the switch, `bl png_get_PLTE`, the palette loop 0x0103a9cc, `ldr r0, [sp, #0x74]` / `beq`,
   `mul r0, r1, r4` / `bl helper_malloc`, `lsl r0, r0, #2` / `bl helper_malloc`, `mlalt` the rows, `bl
   png_read_image`, `bl png_read_end`, `bl swv_GetSwerveObject` / `ldr r3, [r1, #0x10]` / `mov r1,
   #0xa` / `blx r3`, `ldr ip, [r1, #0x4c]` / `blx ip`, the scale loop 0x0103ab98, the grey key loop
   0x0103ac08, the RGB key loop 0x0103ac60, `ldr ip, [r1, #0x48]` / `blx ip`, the three `bl
   helper_free`, `bl png_destroy_read_struct`; Ghidra had passed InitFromPalette a 0 for the palette
   bytes and the palette, and helper_malloc a 0 for the palette's size). Verified against the binary
   under emulation (unicorn; the rewritten libpng 1.2.0 and zlib 1.1.4 under it on the host, CreateObject
   and the Init slots stubbed): 3,000 generated PNGs of every colour type and bit depth, with and without
   tRNS, interlaced, damaged and cut short, every allocation, free, Init call (its arguments and the
   pixel and palette bytes' CRC) and the result the same, 0 mismatches; in the 705 that end in a
   png_error the host frees the pixels and rows where the binary leaks them (the longjmp note above). */
int32 Loader::decodePng(int32 length, const uint8 *data, void **ppImage)
{
  int32 result = 0;
  int32 ok;
  uint8 *png_ptr;
  uint8 *info_ptr;
  SwvPngMemoryReader reader;
  uint32 width;
  uint32 height;
  int32 bit_depth;
  int32 color_type;
  uint8 *trans;
  int32 num_trans;
  uint8 *trans_values;   /* a png_color_16: index +0, red +2, green +4, blue +6, gray +8 */
  uint8 *palette;
  int32 num_palette;
  uint32 scale[9];
  int32 format;
  int32 rowBytes;
  int32 paletteSize;
  int32 hasKey;
  uint8 key[3];
  uint8 red;
  uint8 green;
  uint8 blue;
  uint32 imageSize;
  uint8 *pixels;
  uint8 *paletteCopy;
  uint8 **rows;
  uint8 *row;
  uint8 *out;
  const uint8 *in;
  int32 i;
  uint32 n;
  ISwerve *swerve;
  ISwerveObject *image;

  *ppImage = NULL;
  if (data != NULL && png_sig_cmp(data, 0, 8) == 0) {
    png_ptr = png_create_read_struct(STRING_1_DOT_2_DOT_0,
                                     NULL,NULL,NULL);
    info_ptr = png_create_info_struct(png_ptr);
    if (png_ptr != NULL && info_ptr != NULL) {
      format = -1;
      rowBytes = 0;
      pixels = NULL;
      paletteSize = 0;
      paletteCopy = NULL;
      memcpy(scale, (void *)PNG_SAMPLE_SCALE_TABLE, sizeof scale);
      bit_depth = 8;
      rows = NULL;
      hasKey = 0;
      if (swv_setjmp((uint32 *)png_ptr) == 0) {   /* png_setjmp: png_ptr->jmpbuf is at +0 */
        trans = NULL;
        trans_values = NULL;
        num_trans = 0;
        reader.next = data;
        reader.end = data + length;
        png_set_read_fn(png_ptr,&reader,(void (*)(uint8 *,uint8 *,uint32))
                                         (uint32)swv::pngReadFromMemory);
        png_read_info(png_ptr, info_ptr);
        png_get_IHDR(png_ptr, info_ptr, &width, &height, &bit_depth, &color_type, NULL, NULL, NULL);
        if (png_get_valid(png_ptr, info_ptr, 0x10) != 0)
          png_get_tRNS(png_ptr, info_ptr, &trans, &num_trans, &trans_values);
        if (bit_depth == 16)
          png_set_strip_16(png_ptr);
        if (bit_depth < 8)
          png_set_packing(png_ptr);
        ok = 1;
        switch (color_type) {
        case 0:   /* PNG_COLOR_TYPE_GRAY */
          format = SWV_IMAGE_LUMINANCE;
          rowBytes = (int32)width;
          if (num_trans > 0 && bit_depth != 16) {
            hasKey = 1;
            key[0] = (uint8)(scale[bit_depth] * *(uint16 *)(trans_values + 8));
            format = SWV_IMAGE_LUMINANCE_ALPHA;
            rowBytes = (int32)width * 2;
          }
          break;
        case 2:   /* PNG_COLOR_TYPE_RGB */
          format = SWV_IMAGE_RGB;
          rowBytes = (int32)width * 3;
          if (num_trans > 0 && bit_depth != 16) {
            rowBytes = (int32)width * 4;
            hasKey = 1;
            format = SWV_IMAGE_RGBA;
            key[0] = (uint8)(scale[bit_depth] * *(uint16 *)(trans_values + 2));
            key[1] = (uint8)(scale[bit_depth] * *(uint16 *)(trans_values + 4));
            key[2] = (uint8)(scale[bit_depth] * *(uint16 *)(trans_values + 6));
          }
          break;
        case 3:   /* PNG_COLOR_TYPE_PALETTE */
          png_get_PLTE(png_ptr, info_ptr, &palette, &num_palette);
          if (num_trans <= 0) {
            format = SWV_IMAGE_RGB;
            paletteSize = num_palette * 3;
          }
          else {
            format = SWV_IMAGE_RGBA;
            paletteSize = num_palette * 4;
          }
          paletteCopy = (uint8 *)operator new((uint32)paletteSize);
          rowBytes = (int32)width;
          if (paletteCopy == NULL)
            ok = 0;
          else {
            out = paletteCopy;
            for (i = 0; i < num_palette; i++) {
              *out++ = palette[0];
              *out++ = palette[1];
              *out++ = palette[2];
              if (num_trans > 0)
                *out++ = i < num_trans ? *trans++ : 0xff;
              palette += 3;
            }
          }
          break;
        case 4:   /* PNG_COLOR_TYPE_GRAY_ALPHA */
          format = SWV_IMAGE_LUMINANCE_ALPHA;
          rowBytes = (int32)width * 2;
          break;
        case 6:   /* PNG_COLOR_TYPE_RGB_ALPHA */
          format = SWV_IMAGE_RGBA;
          rowBytes = (int32)width * 4;
          break;
        default:
          if (result == 0)
            ok = 0;
          break;
        }
        if (ok != 0) {
          imageSize = height * (uint32)rowBytes;
          pixels = (uint8 *)operator new(imageSize);
          if (pixels != NULL)
            rows = (uint8 **)operator new(height << 2);
        }
        if (ok != 0 && pixels != NULL && rows != NULL) {
          for (i = 0; i < (int32)height; i++)
            rows[i] = pixels + rowBytes * i;
          png_read_image(png_ptr, rows);
          png_read_end(png_ptr, info_ptr);
          swerve = swv_GetSwerveObject();
          result = (*swerve->pvt->CreateObject)(swerve,SWV_IMAGE2D,ppImage);
          if (result == 0) {
            image = (ISwerveObject * ) * ppImage;
            if (paletteCopy != NULL)   /* slot +0x4c: swvImage2D_InitFromPalette */
              result = (*((const Image2DWrapperVtbl *)image->pvt)->InitFromPalette)(image,format,width,height,imageSize,pixels,paletteSize,paletteCopy);
            else {
              if (bit_depth < 8)
                for (out = pixels, n = imageSize; n-- != 0; out++)
                  *out = (uint8)(scale[bit_depth] * *out);
              if (hasKey != 0) {
                row = pixels;
                if (format == SWV_IMAGE_LUMINANCE_ALPHA)
                  for (i = 0; i < (int32)height; i++) {
                    in = row + width - 1;
                    row += rowBytes;
                    out = row - 1;
                    for (n = width; n-- != 0; ) {
                      *out-- = key[0] == *in ? 0 : 0xff;
                      *out-- = *in--;
                    }
                  }
                else if (format == SWV_IMAGE_RGBA)
                  for (i = 0; i < (int32)height; i++) {
                    in = row + width * 3 - 1;
                    row += rowBytes;
                    out = row - 1;
                    for (n = width; n-- != 0; ) {
                      red = in[-2];
                      green = in[-1];
                      blue = in[0];
                      in -= 3;
                      out[0] = red == key[0] && green == key[1] && blue == key[2] ? 0 : 0xff;
                      out[-1] = blue;
                      out[-2] = green;
                      out[-3] = red;
                      out -= 4;
                    }
                  }
              }
              /* slot +0x48: swvImage2D_InitFromPixels */
              result = (*((const Image2DWrapperVtbl *)image->pvt)->InitFromPixels)(image,format,width,height,imageSize,pixels);
            }
          }
        }
      }
      operator delete(pixels);
      operator delete(paletteCopy);
      operator delete(rows);
    }
    png_destroy_read_struct(&png_ptr, &info_ptr, NULL);
  }
  return result;
}

/* ==== 0x0103AD28  (file offset 0x3AD28)  swvLoader_ReadImageStream =================================== */
/* GUESS: name. swvLoader_LoadStream's fallback when the stream is not an M3G file: reads the whole stream
   again through the Loader's read callback (+0x18; name passed to the first read only) in blocks of up to
   0x400 bytes, each one growing a helper_malloc'd copy (0x10001 without memory), closes it (the callback
   with nothing) and, when every read succeeded, hands the bytes to swvLoader_DecodePng, the PNG decoder,
   for an Image2D in *ppImage (JSR-184 1.1, Loader: a PNG file loads as an Image2D); on a failed read
   *ppImage = NULL. Returns the read's error, 0x10001, or the decoder's result. Evidence: 0x0103ad28 -
   0x0103ae40 (`sub sp, sp, #0x400` / `#0xc`, `cmp r8, #1` / `movne r1, #0` / `moveq r1, sl`, `mov r2,
   #0x400` / `blx ip`, `add r0, r0, r4` / `bl helper_malloc`, `ldreq r7` 0x10001, `blne thunk_swv_memcpy`,
   `bl thunk_swv_memcpy`, `bl helper_free`, the closing `blx ip` with 0s, `strne r0, [fp]`, `bl
   swvLoader_DecodePng`, `bl helper_free`). */
int32 api::Loader_ReadImageStream(ISwerveObject *po, const char *name, void **ppImage)
{
  int32 result;
  int32 length = 0;
  int32 size = 0;
  int32 reads = 0;
  uint8 *data = NULL;
  uint8 *grown;
  uint8 buffer[0x400];

  do {
    reads++;
    /* the read callback (+0x18): swvLoader_ReadFile or swvLoader_ReadArchiveEntry */
    result = (*((LoaderObject *)po)->read)(po,reads == 1 ? name : NULL,0x400,buffer,&length);
    if (result != 0 || length == 0)
      break;
    grown = (uint8 *)operator new((uint32)(length + size));
    if (grown == NULL) {
      result = 0x00010001;
      break;
    }
    if (data != NULL)
      memcpy(grown, data, (uint32)size);
    memcpy(grown + size, buffer, (uint32)length);
    operator delete(data);
    size += length;
    data = grown;
  } while (length != 0);
  /* the read callback with nothing: closes the stream */
  (*((LoaderObject *)po)->read)(po,NULL,0,NULL,&length);
  if (result != 0)
    *ppImage = NULL;
  else
    result = Loader::decodePng(size, data, ppImage);
  operator delete(data);
  return result;
}

/* ==== 0x0103AFF8  (file offset 0x3AFF8)  swvLoader_ReadArchiveEntry ================================== */
/* GUESS: name. The Loader's read callback for SWVARC archive members (set at +0x18 by swvLoader_Load,
   the archive at +0x14): with a name, the member is opened (the archive's slot 5, swvArchive_OpenEntry,
   no size wanted) as the Loader's open stream (+0x1c; NULL when it failed), its error returned; then
   with a buffer up to size bytes are read (the entry's slot 2, swvArchiveEntry_Read) and the count put
   in *pLength, without one the open stream is released (slot 1, swvExt_Release) and +0x1c cleared.
   Returns 0 or the open's error. Evidence: 0x0103aff8 - 0x0103b0a0 (`str r2, [sp]` / `mov r3, sp`, `ldr
   ip, [r2, #0x14]` / `blx ip`, `streq r8, [r4, #0x1c]` / `strne r0, [r4, #0x1c]`, `ldr r1, [r1, #4]` /
   `blx r1`, `ldr r3, [r1, #8]` / `mov r1, r6` / `blx r3`, `str r0, [r7]`). */
int32 api::Loader_ReadArchiveEntry(ISwerveObject *po, const char *name, int32 size, uint8 *buffer, int32 *pLength)
{
  uint8 *loader = (uint8 *)po;
  int32 result = 0;
  ExtObject *archive;
  ExtObject *entry;

  if (name != NULL) {
    entry = NULL;
    archive = (ExtObject *)((ExtObject *)((LoaderObject *)po)->stream);
    /* the archive's slot 5: swvArchive_OpenEntry */
    result = (*((const Ext100Vtbl *)archive->pvt)->OpenEntry)(archive,name,NULL,&entry);
    if (entry == NULL)
      *(ExtObject **)(loader + 0x1c) = NULL;
    else
      *(ExtObject **)(loader + 0x1c) = (ExtObject *)entry;
  }
  if (result == 0) {
    entry = (ExtObject *)(*(ExtObject **)(loader + 0x1c));
    if (buffer == NULL) {
      if (entry != NULL) {
        /* the entry's slot 1: swvExt_Release */
        (*((const Ext101Vtbl *)entry->pvt)->Release)(entry);
        *(ExtObject **)(loader + 0x1c) = NULL;
      }
    }
    else
      /* the entry's slot 2: swvArchiveEntry_Read */
      *pLength = (*((const Ext101Vtbl *)entry->pvt)->Read)(entry,buffer,size);
  }
  return result;
}

/* ==== 0x0103B0A4  (file offset 0x3B0A4)  swvLoader_ReadFile ========================================== */
/* GUESS: name. The Loader's read callback for files (set at +0x18 by swvLoader_Load and
   swvLoader_LoadBuffer, the IFileMgr at +0x14): with a name, the file is opened for reading
   (IFILEMGR_OpenFile, _OFM_READ) as the Loader's open stream (+0x1c), or on failure +0x1c cleared and
   IFILEMGR_GetLastError returned when not 0; then with a buffer up to size bytes are read (IFILE_Read)
   and the count put in *pLength, without one the open file is released and +0x1c cleared. Returns 0 or
   the open's error. Evidence: 0x0103b0a4 - 0x0103b150 (`mov r2, #1` / `ldr r3, [r0, #8]` / `blx r3`,
   `strne r0, [r4, #0x1c]`, `str sb, [r4, #0x1c]` / `ldr r1, [r0, #0x24]` / `blx r1`, `ldr r1, [r1, #4]`
   / `blx r1`, `ldr r3, [r1, #0xc]` / `mov r1, r7` / `blx r3`, `str r0, [r8]`). */
int32 api::Loader_ReadFile(ISwerveObject *po, const char *name, int32 size, uint8 *buffer, int32 *pLength)
{
  uint8 *loader = (uint8 *)po;
  int32 result = 0;
  IFileMgr *fileMgr;
  IFile *file;

  if (name != NULL) {
    fileMgr = (IFileMgr *)((LoaderObject *)po)->stream;
    file = fileMgr->OpenFile(name, 1);
    if (file != NULL)
      *(IFile **)(loader + 0x1c) = file;
    else {
      *(IFile **)(loader + 0x1c) = NULL;
      result = fileMgr->GetLastError();
    }
  }
  if (result == 0) {
    file = *(IFile **)(loader + 0x1c);
    if (buffer == NULL) {
      if (file != NULL) {
        file->Release();
        *(IFile **)(loader + 0x1c) = NULL;
      }
    }
    else
      *pLength = file->Read(buffer, (uint32)size);
  }
  return result;
}

}   /* namespace swv */
