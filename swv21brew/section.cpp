/* section.cpp - Section */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x0100806C  (file offset 0x0806C)  swvSection_SetSink ========================================== */
/* GUESS: name. Sets a section reader's sink (+4), the object its bytes go to (the M3G record reader):
   `str r1, [r0, #4]` / `bx lr` (0x0100806c - 0x01008070). Shared by both section readers
   (swvSection_CreateStored; swvSectionZlib_Init). */
void Section::setSink(Loader *sink)
{
  this->sink = sink;
}

/* ==== 0x01009944  (file offset 0x09944)  swvSection_CreateStored ===================================== */
/* GUESS: name. Creates the M3G loader's reader for a section stored uncompressed (CompressionScheme 0, M3G
   file format section 6.1): a 0xc-byte object (swv_New_2; r1 = 0, not read) built by
   swvSectionStored_Construct and kept on the engine's cleanup stack while it is set up
   (swvCleanupStack_Push on swv_CleanupStack, then swvCleanupStack_Pop; r1 is the object for that one too,
   which reads only r0), its sink (where the section's bytes go, the M3G reader sink) set by
   swvSection_SetSink. Returns the section reader (NULL when there is none). Its vtable (0x010022D4): 0
   swvSectionStored_Destroy, 1 swvSectionStored_Feed, 2 swvSectionStored_Get08. swvM3GReader_Feed calls
   it with the reader itself. Evidence: 0x01009944 - 0x010099a0 (r0 the sink kept in r5: Ghidra had
   given it four parameters; `mov r0, #0` / `cmp r4, #0` / `beq` the result). */
Section *Section::createStored(Loader *sink)
{
  SectionStored *section;
  SectionStored *created = NULL;

  section = new SectionStored;
  swv::cleanupStack()->push(section);
  section->setSink(sink);
  if (section != NULL) {
    swv::cleanupStack()->pop(section);
    created = section;
  }
  return created;
}

/* ==== 0x010099A4  (file offset 0x099A4)  swvSection_CreateZlib ======================================= */
/* GUESS: name. Creates the M3G loader's reader for a zlib-compressed section (CompressionScheme 1, zlib
   with a 32 k buffer, M3G file format section 6.1), like swvSection_CreateStored: a 0x10-byte object
   (swv_New_2) built by swvSectionZlib_Construct, kept on the engine's cleanup stack while it is set up
   (swvCleanupStack_Push, swvCleanupStack_Pop), its sink and zlib stream set by swvSectionZlib_Init (its
   result not read). Returns the section reader (NULL when there is none). Its vtable (0x010022E0): 0
   swvSectionZlib_Destroy, 1 swvSectionZlib_Feed, 2 swvSectionZlib_Get0c. Evidence: 0x010099a4 -
   0x01009a00 (the same code as swvSection_CreateStored's, `bl 0x0100835c` in place of `bl 0x0100806c`). */
Section *Section::createZlib(Loader *sink)
{
  SectionZlib *section;
  SectionZlib *created = NULL;

  section = new SectionZlib;
  swv::cleanupStack()->push(section);
  section->init(sink);
  if (section != NULL) {
    swv::cleanupStack()->pop(section);
    created = section;
  }
  return created;
}

/* ==== 0x01027EC0  (file offset 0x27EC0)  swvSection_Construct ======================================== */
/* GUESS: name. The M3G section reader's base constructor (swv_types.h, the M3G reader, +0x10): only the
   base vtable 0x0100200C stored, an abstract class (+0 swvSection_Destroy; +4 and +8 the pure virtual
   trap 0x01000128, which each reader fills). Its two subclasses are the file format's two compression
   schemes (M3G file format section 6.1, CompressionScheme 0 and 1): swvSectionStored_Construct (vtable
   0x010022D4) and swvSectionZlib_Construct (0x010022E0), its only callers. r0 is left the reader; both
   reload r0 straight after, hence void. Evidence: 0x01027ec0 - 0x01027ecc (`ldr r1, [pc, #8]` / `add
   r1, pc, r1` / `str r1, [r0]`, `bx lr`). */
Section::Section()
{
}

/* ==== 0x01029FC8  (file offset 0x29FC8)  swvSection_Destroy ========================================== */
/* A routine Ghidra has no function for, reached only through slot +0x0 of the M3G section reader's base
   vtable 0x0100200C; written from its disassembly. GUESS: name. The base destructor: the root table
   0x0100203C stored back. freeIt is not read (the subclass destructors, swvSectionStored_Destroy and
   swvSectionZlib_Destroy, call it with 0 and free the reader themselves). Evidence: 0x01029fc8 -
   0x01029fd4 (`ldr r1, [pc, #8]` / `add r1, pc, r1` / `str r1, [r0]`, `bx lr`). */
Section::~Section()
{
}

}   /* namespace swv */
