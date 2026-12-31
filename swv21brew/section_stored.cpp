/* section_stored.cpp - SectionStored */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01007D60  (file offset 0x07D60)  swvSectionStored_Get08 ====================================== */
/* A routine Ghidra has no function for, reached only through the engine vtable at 0x010022D4 +0x8; written
   from its disassembly (0x01007d60 - 0x01007d64: `ldr r0, [r0, #8]` / `bx lr`). GUESS: name (what the word
   means is not known). Slot 2 of the M3G loader's stored-section reader (compression byte 0;
   swvSection_CreateStored, 0xc bytes: vtable, the sink at +4, this word at +8): returns its +8, which only
   its constructor writes (0), so it is 0 for every stored section. Its zlib twin, swvSectionZlib_Get0c
   (0x01007d68), returns +0xc. The record reader swvM3GReader_ReadRecords calls slot 2 at each record's
   start and keeps the result at the reader's +0xe4. */
int32 SectionStored::dataWord() const
{
  return field_08;
}

/* ==== 0x01009BA4  (file offset 0x09BA4)  swvSectionStored_Feed ======================================= */
/* GUESS: name. A routine Ghidra has no function for, reached only through the engine vtable at 0x010022D4
   +0x4 (slot 1 of the stored-section reader, swvSection_CreateStored); written from its disassembly
   (0x01009ba4 - 0x01009bb4: `ldr r0, [r0, #4]`, `ldr r12, [r3, #0x18]` / `add r3, r12, r3` / `bx r3`).
   Passes the section's bytes on unchanged: a tail jump to its sink's (+4, the M3G reader, see
   swvSection_SetSink) virtual slot +0x18 with data and length as they came (r1, r2), the result returned.
   Of the static engine vtables 0x01002410, the M3G reader's, has swvM3GReader_ReadRecords (the record
   reader) there. swvM3GReader_Feed calls it through the section reader's slot +4. */
int32 SectionStored::feed(const uint8 *data, int32 length)
{
  Loader *theSink = sink;
  int32 taken;

  taken = theSink->readRecords(data, length);
  return taken;
}

/* ==== 0x01028AFC  (file offset 0x28AFC)  swvSectionStored_Construct ================================== */
/* GUESS: name. The stored-section reader's constructor (swvSection_CreateStored calls it): the base
   constructor swvSection_Construct (base vtable 0x0100200C), then its own vtable (0x010022D4) and +8 = 0;
   returns section. Evidence: 0x01028afc - 0x01028b20 (`mov r4, r0` / `bl 0x01027ec0`, r0 the object:
   Ghidra had dropped it; `str r0, [r4, #0]`, `str r0, [r4, #8]`, `mov r0, r4`). */
SectionStored::SectionStored()
{
  field_08 = 0;
}

/* ==== 0x0102A974  (file offset 0x2A974)  swvSectionStored_Destroy ==================================== */
/* A routine Ghidra has no function for, reached only through the engine vtable at 0x010022D4 +0x0; written
   from its disassembly (0x0102a974 - 0x0102a9a8). The stored-section reader's destructor (GUESS): its
   class's vtable back, then the base destructor swvSection_Destroy (with 0) and, when freeIt is set, frees
   the object (helper_free's second entry, 0x0102990c; a tail jump: `ldmiane` / `bne`). The M3G reader
   destroys its section reader through slot 0 with 1 (swvM3GReader_Feed, swvM3GReader_End,
   swvM3GReader_Begin). */
SectionStored::~SectionStored()
{
}

}   /* namespace swv */
