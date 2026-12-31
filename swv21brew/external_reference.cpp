/* external_reference.cpp - ExternalReference */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x0100EB34  (file offset 0x0EB34)  swvExternalReference_New ==================================== */
/* GUESS: name. The factory's type 255 entry (swvFactory_New jumps through its table's +0x78): makes a
   native External Reference, swv_New_2(0x24) (r1 set to 0, which swv_New_2 does not read) and, when that
   is not NULL, swvExternalReference_Construct; returns it. swvM3GReader_ReadExternalReferenceObject then
   reads its record with swvM3G_ReadExternalReference. Evidence: 0x0100eb34 - 0x0100eb54 (`mov r1, #0` /
   `mov r0, #0x24` / `bl 0x0102cbe0`, `movs r4, r0` / `blne 0x010293e4`, `mov r0, r4`). */
ExternalReference *ExternalReference::create()
{
  ExternalReference *reference = (ExternalReference *)(operator new(0x24));

  if (reference != NULL)
    new (reference) ExternalReference();
  return reference;
}

/* ==== 0x0100FDB8  (file offset 0x0FDB8)  swvExternalReference_CopyURI ================================ */
/* A routine Ghidra has no function for (ghidra_scripts/CreateHandWrittenFunctions.java creates it; it
   follows swvMorphingMesh_BlendAttribute), reached only by swvM3GReader_LastExternalReferenceURI's tail
   jump; written from its disassembly. GUESS: name. Copies the native External Reference reference's URI
   (M3G file format section 10.2; its byte array at +0xc: the bytes +0x10, the length +0x14) into buffer
   when buffer is not NULL and size is above 0 and at least the length (signed tests; no terminating 0
   added: the caller adds it), and returns the length either way, so a call with no buffer asks for the
   size. Evidence: 0x0100fdb8 - 0x0100fde8 (`cmp r2, #0` / `cmpne r1, #0` / `ble`, `ldr r4, [r3, #0x14]`,
   `cmp r1, r4` / `movge r2, r4` / `ldrge r1, [r3, #0x10]` / `blge 0x01039dec` with r0 the buffer, `mov r0,
   r4`). */
int32 ExternalReference::copyURI(int32 size, VertexBuffer *buffer) const
{
  int32 length = field_0c.count;

  if (buffer != NULL && size > 0 && size >= length)
    memcpy(buffer, field_0c.items, (uint32)length);
  return length;
}

/* ==== 0x0101F998  (file offset 0x1F998)  swvM3G_ReadExternalReference ================================ */
/* GUESS: name. M3G file format section 10.2, External Reference (ObjectType 255): reads the record into
   the native external reference reference: no superclass data (no Object3D part, as the spec says), only
   the URI (a String: swvM3G_ReadString reads the UTF-8 bytes into the engine string at +0xc, which the
   constructor swvExternalReference_Construct makes; a tail jump). The class's M3G reader: slot +0x4 of its
   engine vtable 0x0100272C (made by swvExternalReference_New, the factory swvFactory_New's type 255
   entry), called by swvM3GReader_ReadExternalReferenceObject for each record of the external-reference
   section. A routine Ghidra had no function for, reached only through that vtable, written from its
   disassembly (0x0101f998 - 0x0101f9a4: `mov r2, r0`, `mov r0, r1`, `add r1, r2, #0xc`, `b 0x01019afc`).
   */
void ExternalReference::read(M3GRecord *stream)
{
  stream->readString(&field_0c);
}

/* ==== 0x010261C0  (file offset 0x261C0)  swvExternalReference_GetType ================================ */
/* A routine Ghidra has no function for, reached only through the this-adjusting thunk at 0x01002748 (`sub
   r0, r0, #4` / `b`), slot +0x4 of the ExternalReference's second engine vtable 0x01002734 (the object's
   +4; its first, 0x0100272C: the destructor 0x0102C254, slot +0x4 swvM3G_ReadExternalReference; the tables
   stored by swvExternalReference_Construct); written from its disassembly (0x010261c0 - 0x010261c4).
   GUESS: name. The ExternalReference's getType: returns 255 (0xff, SwerveObjectType; the M3G ObjectType of
   an external reference, M3G file format section 12). object is not read. Evidence: `mov r0, #0xff` / `bx
   lr`. */
int32 ExternalReference::getType() const
{
  return 0xff;
}

/* ==== 0x010293E4  (file offset 0x293E4)  swvExternalReference_Construct ============================== */
/* GUESS: name. Constructs the native External Reference (M3G file format section 10.2, ObjectType 255;
   0x24 bytes, swv_types.h), everything inline: the root tables 0x0100203C / 0x01001E5C first (the root
   constructor's work, overwritten at once; kept), then the class's pair 0x0100272C (+0
   swvExternalReference_Destroy, +4 swvM3G_ReadExternalReference) and, at +4, 0x01002734 (+4
   swvExternalReference_GetType, 255); the reference count (+8) 0; the URI at +0xc, an engine byte array
   (swvArray_Construct's work: the base vtable 0x01001EAC, items, count and capacity 0; then the byte
   array's vtable 0x01001FAC); +0x1c (GUESS: unknown) and the object the reference stands for (+0x20) 0.
   No Object3D part: "Superclass data: none" (section 10.2). Its one caller is the factory
   swvExternalReference_New. r0 is left the reference, unread, hence void. Evidence: 0x010293e4 -
   0x01029438 (`stm r0, {r1, r2}`, `str r1, [r0]` / `add r1, r1, #8` / `stmib r0, {r1, r2, r3}`, `str
   r2` at #0x10, #0x14, #0x18, `str r3, [r0, #0xc]`, `str r2` at #0x1c, #0x20, `bx lr`). */
ExternalReference::ExternalReference()
{
  refCount = 0;
  field_0c.items = 0;
  field_0c.count = 0;
  field_0c.capacity = 0;
  field_1c = 0;
  field_20 = 0;
}

/* ==== 0x0102C254  (file offset 0x2C254)  swvExternalReference_Destroy ================================ */
/* GUESS: name. The External Reference's destructor (slot +0 of its vtable 0x0100272C), everything
   inline but the release: its vtables (0x0100272C, 0x01002734) stored again; the object it stands for
   (+0x20), when there is one, released (swv_NativeRelease on its +4 part); the URI byte array (+0xc)
   torn down as swvByteArray_Destroy does (its vtable 0x01001FAC, the items +0x10 freed and, when the
   count +0x14 is -1, the new buffer +0x18; then the root table 0x0100203C); the root tables 0x0100203C
   / 0x01001E5C stored back and, when deleting is set, the reference freed (helper_free's second entry,
   0x0102990c; a tail jump, which Ghidra had read as a jump through g_pHelperFuncs). Evidence:
   0x0102c254 - 0x0102c2d4 (`str r0, [r4]` / `add r0, r0, #8` / `str r0, [r4, #4]`, `ldr r0, [r4,
   #0x20]` / `cmp r0, #0` / `addne r0, r0, #4` / `blne 0x01019f28`, `add r5, r4, #0xc` / `str r0, [r4,
   #0xc]`, `ldr r0, [r4, #0x10]` / `bl 0x01029908`, `cmn r0, #1` / `ldreq r0, [r5, #0xc]` / `bleq
   0x01029908`, `str r0, [r5]` / `stm r4, {r0, r2}`, `cmp r6, #0` / `movne r0, r4` / `bne 0x0102990c`). */
ExternalReference::~ExternalReference()
{

  uint8 *target;

  target = field_20;
  if (target != NULL)
    swv_NativeRelease((RootInterface *)(target + 4));
}

}   /* namespace swv */
