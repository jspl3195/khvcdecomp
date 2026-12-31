/* m3g_parser.cpp - M3GParser */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01028630  (file offset 0x28630)  swvM3GParser_Construct ====================================== */
/* GUESS: name. Constructs the M3G reader's base class, the M3G parser (swv_types.h, the M3G reader, fields
   +0x0c .. +0x6c; its destructor swvM3GParser_Destroy): first the root tables (0x0100203C at +0,
   0x01001E5C at +4, +8 0; one `stm`), then its own, 0x010020F4 at +0 and 0x28 bytes on at +4; +0x0c -1 (no
   error), +0x10 no section reader, +0x14 1, +0x18 1, +0x1c -1 (no TotalFileSize yet), +0x20 0, +0x24 1
   (the parser's state: the file identifier first), +0x28 -1 (before the first section), +0x2c .. +0x44 0,
   the two file identifiers (+0x48 swvM3GIdentifier_Construct, +0x54 swvSwerveIdentifier_Construct), +0x60
   .. +0x6c 0. Returns parser. Its caller is swvM3GReader_Construct. Evidence: 0x01028630 - 0x010286cc
   (`add r0, pc, r0` / `add r1, pc, r1` / `stm r4, {r0, r1, r5}`, the literal 0x010286d8 / `str r0, [r4]` /
   `add r0, r0, #0x28` / `str r0, [r4, #4]`, `mvn r0, #0` and `mov r1, #1` stored, `add r0, r4, #0x48` /
   `bl 0x01028948`, `add r0, r4, #0x54` / `bl 0x0102897c`, `mov r0, r4`). Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases, the same. */
M3GParser::M3GParser()
{
  uint32 *words = (uint32 *)this;
  int32 i;

  refCount = 0;
  field_0c = 0xffffffff;
  field_10 = 0;
  field_14 = 1;
  field_1c = 0xffffffff;
  field_20 = 0;
  field_18 = 1;
  field_28 = 0xffffffff;
  field_2c = 0;
  field_24 = 1;
  for (i = 12; i < 18; i++)
    words[i] = 0;
  for (i = 24; i < 28; i++)
    words[i] = 0;
}

/* ==== 0x0102A280  (file offset 0x2A280)  swvM3GParser_Destroy ======================================== */
/* GUESS: name. A routine Ghidra has no function for, and which swv21brew.c lacked until now
   (CreateHandWrittenFunctions.java makes it), slot +0x0 of the engine vtable 0x010020F4: the destructor of
   the M3G reader's base class (the M3G parser: swvM3GParser_Construct constructs it, tables 0x010020F4 at
   +0 and 0x0100211C at +4; swv_types.h, the M3G reader, fields +0x0c .. +0x6c). Its two tables stored
   again; the current section reader (+0x10) deleted (its slot +0, swvSection_Destroy and the subclasses',
   deleting 1) when set; the two file identifiers destroyed, Swerve's (+0x54, swvSwerveIdentifier_Destroy)
   then the M3G one (+0x48, swvM3GIdentifier_Destroy), both deleting 0; then the root table 0x0100203C at
   +0 and the base second table 0x01001E5C at +4 (one `stm`). deleting is not read: this slot never frees
   the object (its only caller, swvM3GReader_Destroy, passes 0 and frees the reader itself). Evidence:
   0x0102a280 - 0x0102a2e4 (`str r0, [r4]` / `add r0, r0, #0x28` / `str r0, [r4, #4]`, `ldr r0, [r4,
   #0x10]` / `blxne r2` with r1 1, `add r0, r4, #0x54` / `bl 0x0102a804`, `add r0, r4, #0x48` / `bl
   0x0102a7c8`, `stm r4, {r0, r1}`, `pop {r4, pc}`; the literals 0x0102a2e8 - 0x0102a2f0). Verified against
   the binary under emulation (unicorn, callees stubbed): 2,500 cases with the other five, the same. */
M3GParser::~M3GParser()
{
  uint8 *section;

  section = field_10;
  if (section != NULL) {
    /* engine virtual call, slot +0x0: the section reader's destructor (swvSection_Destroy,
       swvSectionStored_Destroy or swvSectionZlib_Destroy), deleting (1) */
    delete (RootObject *)section;
  }
}

}   /* namespace swv */
