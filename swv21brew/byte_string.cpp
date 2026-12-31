/* byte_string.cpp - ByteString, M3GIdentifier, SwerveIdentifier */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01027ED4  (file offset 0x27ED4)  swvByteString_Construct ===================================== */
/* GUESS: name. Constructs a constant byte string (0xc bytes): +4 bytes, +8 length, then +0 the vtable
   0x01002018 (one slot, +0 swvByteString_Destroy). The bytes are not copied. Its two users are the M3G
   reader's file identifiers (swv_types.h, the M3G reader, +0x48 and +0x54), each a subclass with a
   one-slot vtable of its own: swvM3GIdentifier_Construct (the 12 bytes "\xabJSR184\xbb\r\n\x1a\n" at
   0x010427A8: M3G file format section 5, FileIdentifier) and swvSwerveIdentifier_Construct (Swerve's
   own, "\xbbSWERVE\xab\r\n\x1a\n" at 0x0104279C). r0 is left the string; both callers keep it in r4,
   hence void. Evidence: 0x01027ed4 - 0x01027ee4 (`ldr r3, [pc, #0xc]` / `add r3, pc, r3`, `stmib r0,
   {r1, r2}`, `str r3, [r0]`, `bx lr`). */
ByteString::ByteString(const uint8 *bytes, int32 length)
{
  field_04 = (uint8 *)bytes;
  field_08 = length;
}

/* ==== 0x01028948  (file offset 0x28948)  swvM3GIdentifier_Construct ================================== */
/* GUESS: name. Constructs the M3G file identifier, the M3G reader's +0x48: a constant byte string
   (swvByteString_Construct) of the 12 bytes at 0x010427A8, "\xabJSR184\xbb\r\n\x1a\n" (JSR-184 1.1, M3G
   file format section 5: "Byte[12] FileIdentifier = { 0xAB, 0x4A, 0x53, 0x52, 0x31, 0x38, 0x34, 0xBB,
   0x0D, 0x0A, 0x1A, 0x0A }"), then its vtable 0x01002260 (+0 swvM3GIdentifier_Destroy); returns
   identifier. Evidence: 0x01028948 - 0x01028970 (`mov r4, r0`, `ldr r1, [pc, #0x1c]` / `mov r2, #0xc` /
   `add r1, pc, r1` / `bl 0x01027ed4`, `str r0, [r4]`, `mov r0, r4`). */
M3GIdentifier::M3GIdentifier() : ByteString(JSR184_IDENTIFIER, 0xc)
{
}

/* ==== 0x0102897C  (file offset 0x2897C)  swvSwerveIdentifier_Construct =============================== */
/* GUESS: name. Constructs Swerve's own file identifier, the M3G reader's +0x54: a constant byte string
   (swvByteString_Construct) of the 12 bytes at 0x0104279C, "\xbbSWERVE\xab\r\n\x1a\n" (the M3G one's
   pattern with the guillemets swapped; accepted when swvM3GReader_Begin's argument is set), then its
   vtable 0x01002264 (+0 swvSwerveIdentifier_Destroy); returns identifier. Evidence: 0x0102897c -
   0x010289a4 (as swvM3GIdentifier_Construct's, `bl 0x01027ed4`, `str r0, [r4]`, `mov r0, r4`). */
SwerveIdentifier::SwerveIdentifier() : ByteString(SWERVE_IDENTIFIER, 0xc)
{
}

/* ==== 0x01029FDC  (file offset 0x29FDC)  swvByteString_Destroy ======================================= */
/* GUESS: name. The constant byte string's destructor (slot +0 of its vtable 0x01002018): the root table
   0x0100203C stored back and, when deleting is set, the string freed (helper_free's second entry,
   0x0102990c; a tail jump). The bytes are not freed (not owned). Its callers, the identifier
   destructors, pass 0. Evidence: 0x01029fdc - 0x01029ff0 (`ldr r2, [pc, #0x10]` / `add r2, pc, r2`,
   `cmp r1, #0`, `str r2, [r0]`, `bne 0x0102990c`, `bx lr`). */
ByteString::~ByteString()
{
}

/* ==== 0x0102A7C8  (file offset 0x2A7C8)  swvM3GIdentifier_Destroy ==================================== */
/* GUESS: name. The M3G file identifier's destructor (slot +0 of its vtable 0x01002260): its vtable
   stored again, swvByteString_Destroy with 0 and, when deleting is set, the identifier freed
   (helper_free's second entry, 0x0102990c; a tail jump). Ghidra had given it and the base call phantom
   arguments. Evidence: 0x0102a7c8 - 0x0102a7fc (`str r0, [r4]`, `mov r0, r4` / `mov r1, #0` / `bl
   0x01029fdc`, `cmp r5, #0` / `movne r0, r4` / `bne 0x0102990c`). */
M3GIdentifier::~M3GIdentifier()
{
}

/* ==== 0x0102A804  (file offset 0x2A804)  swvSwerveIdentifier_Destroy ================================= */
/* A routine Ghidra has no function for, reached only through slot +0x0 of Swerve's file identifier's
   vtable 0x01002264; written from its disassembly. GUESS: name. Its destructor: its vtable stored
   again, swvByteString_Destroy with 0 and, when deleting is set, the identifier freed (helper_free's
   second entry, 0x0102990c; a tail jump). Evidence: 0x0102a804 - 0x0102a838 (`str r0, [r4]`, `mov r0,
   r4` / `mov r1, #0` / `bl 0x01029fdc`, `cmp r5, #0` / `movne r0, r4` / `bne 0x0102990c`). */
SwerveIdentifier::~SwerveIdentifier()
{
}

}   /* namespace swv */
