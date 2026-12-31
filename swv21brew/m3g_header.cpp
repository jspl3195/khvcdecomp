/* m3g_header.cpp - M3GHeader */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x0101EA94  (file offset 0x1EA94)  swvM3G_ReadHeader =========================================== */
/* M3G file format section 10.1, the Header object (ObjectType 0): reads the record into the native header
   (swvM3GHeader_Construct; slot +4 of its vtable 0x010021AC, called by swvM3GReader_ReadHeaderObject):
   VersionNumber (two Bytes, swvM3G_ReadByte), error -1202 (the file is bad) unless it is 1.0 (both bytes
   are read first), hasExternalReferences (+0xc, a Boolean, swvM3G_ReadBoolean), TotalFileSize (+0x10) and
   ApproximateContentSize (+0x14) (UInt32s, swvM3G_ReadUInt32), then the AuthoringField (a String:
   swvM3G_ReadString reads the UTF-8 bytes into the engine string at +0x18; a tail jump). Evidence:
   0x0101ea94 - 0x0101eaf4 (`cmp r6, #1` / `cmpeq r0, #0` / `blne`, `add r1, r5, #0x18` / `ldmia` / `b
   0x01019afc`: Ghidra had pasted swvM3G_ReadString's code here and read its stack slots as the parameters
   param_3 and param_4, which the code never reads). */
void M3GHeader::read(M3GRecord *stream)
{
  int32 major;
  int32 minor;

  major = stream->readByte();
  minor = stream->readByte();
  if (major != 1 || minor != 0)
    swv::throwError(SWVE_BAD_FILE);
  hasExternalReferences = stream->readBoolean();
  totalFileSize = stream->readUInt32();
  approximateContentSize = stream->readUInt32();
  stream->readString(&authoringField);
}

/* ==== 0x01028758  (file offset 0x28758)  swvM3GHeader_Construct ====================================== */
/* GUESS: name. Constructs the native M3G Header object (M3G file format section 10.1, ObjectType 0; 0x28
   bytes, swv_types.h), everything inline: the root tables 0x0100203C / 0x01001E5C first (the root
   constructor's work, overwritten at once; kept), then the class's pair 0x010021AC (+0
   swvM3GHeader_Destroy, +4 swvM3G_ReadHeader) and, at +4, 0x010021B4 (+4 swvObject3D_GetType, 0: the
   Header's ObjectType); the reference count (+8; as the Object3D's), hasExternalReferences (+0xc),
   TotalFileSize (+0x10) and ApproximateContentSize (+0x14) 0; and the AuthoringField at +0x18, an engine
   byte array (swvArray_Construct's work: the base vtable 0x01001EAC, items, count and capacity 0; then the
   byte array's vtable 0x01001FAC). VersionNumber is not kept: swvM3G_ReadHeader only checks it. Its one
   caller, swvM3GReader_ReadHeaderObject, keeps it at the M3G reader's +0xe0. r0 is left the header,
   unread, hence void. Evidence: 0x01028758 - 0x010287b4 (`stm r0, {r1, r2}`, `str r1, [r0]` / `add r1, r1,
   #8` / `stmib r0, {r1, r2}`, `str r2` at #0xc, #0x10, #0x14, `str r3, [r0, #0x18]`, `str r2` at #0x1c,
   #0x20, #0x24, `str r2, [r0, #0x18]`, `bx lr`). */
M3GHeader::M3GHeader()
{
  refCount = 0;
  hasExternalReferences = 0;
  totalFileSize = 0;
  approximateContentSize = 0;
  authoringField.items = 0;
  authoringField.count = 0;
  authoringField.capacity = 0;
}

/* ==== 0x0102A534  (file offset 0x2A534)  swvM3GHeader_Destroy ======================================== */
/* A routine Ghidra has no function for, reached only through slot +0x0 of the M3G Header's vtable
   0x010021AC; written from its disassembly. GUESS: name. The Header's destructor, everything inline:
   its vtables (0x010021AC, 0x010021B4) stored again; the AuthoringField byte array (+0x18) torn down as
   swvByteArray_Destroy does (its vtable 0x01001FAC, the items +0x1c freed and, when the count +0x20 is
   -1, the new buffer +0x24; then the root table 0x0100203C); the root tables 0x0100203C / 0x01001E5C
   stored back and, when deleting is set, the header freed (helper_free's second entry, 0x0102990c; a
   tail jump). Evidence: 0x0102a534 - 0x0102a5a4 (`str r0, [r4]` / `add r0, r0, #8` / `str r0, [r4,
   #4]`, `add r5, r4, #0x18` / `str r0, [r4, #0x18]`, `ldr r0, [r4, #0x1c]` / `bl 0x01029908`, `cmn r0,
   #1` / `ldreq r0, [r5, #0xc]` / `bleq 0x01029908`, `str r0, [r5]` / `stm r4, {r0, r2}`, `cmp r6, #0` /
   `movne r0, r4` / `bne 0x0102990c`). */
M3GHeader::~M3GHeader()
{
}

}   /* namespace swv */
