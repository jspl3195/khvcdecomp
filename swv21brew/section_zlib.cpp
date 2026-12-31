/* section_zlib.cpp - SectionZlib */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01007D68  (file offset 0x07D68)  swvSectionZlib_Get0c ======================================== */
/* GUESS: name. A routine Ghidra has no function for, reached only through the engine vtable at 0x010022E0
   +0x8 (slot 2 of the M3G loader's zlib-section reader, swvSection_CreateZlib); written from its
   disassembly (0x01007d68 - 0x01007d6c: `ldr r0, [r0, #0xc]` / `bx lr`). Returns the object's word at
   +0xc, which its constructor sets to 0 (swvSectionZlib_Construct). Its stored twin,
   swvSectionStored_Get08 (0x01007d60), returns +8. */
int32 SectionZlib::dataWord() const
{
  return field_0c;
}

/* ==== 0x0100835C  (file offset 0x0835C)  swvSectionZlib_Init ========================================= */
/* GUESS: name. Sets up the zlib-section reader section (swvSection_CreateZlib calls it): its sink
   (swvSection_SetSink, r0 and r1 passed through), then its zlib stream at +8 opened by swvInflater_Open
   (the tag "ZLIB", the sink, which the stream's state keeps at +4 for what it inflates, and the stream's
   address; 1 when it is set up, 0 when not); when it gives 0 the stream is torn down at once
   (thunk_swvInflater_Close, a tail jump, its result returned). Returns 1, or the tear-down's result.
   Evidence: 0x0100835c - 0x01008390 (`add r2, r4, #8` swvInflater_Open's third argument: Ghidra had
   dropped it; `moveq r0, r4` / `ldmiaeq` / `beq 0x010395b0`; Ghidra had pasted the target's code here). */
uint32 SectionZlib::init(Loader *sink)
{
  uint32 result;

  setSink(sink);
  result = Inflater::open(FOUR_CHARACTER_TAG_ZLIB, sink, (Inflater **)(&field_08));
  if (result == 0)
    result = Inflater::close((Inflater **)(&field_08));
  return result;
}

/* ==== 0x01009BB8  (file offset 0x09BB8)  swvSectionZlib_Feed ========================================= */
/* GUESS: name. Slot 1 of the zlib-section reader's vtable (0x010022E0 +0x4): clears the error word of the
   engine's globals (swv_EngineState, +0x24), then inflates length bytes at data through the section's zlib
   stream (+8; swvInflater_Feed, which hands what it inflates to the sink); on failure the stream is torn
   down (thunk_swvInflater_Close) and an error the inflate left in the globals, if any, raised (swv_Throw,
   which does not return). Returns 1, or 0 on failure. Evidence: 0x01009bb8 - 0x01009c1c (`add r2, r4, #8`
   the stream, swvInflater_Feed's third argument: Ghidra had dropped it; `movne r0, #1` / `ldmiane`, `mov
   r0, #0`). swvM3GReader_Feed calls it through the section reader's slot +4. */
int32 SectionZlib::feed(const uint8 *dataBytes, int32 length)
{
  const Inflater *data = (const Inflater *)dataBytes;
  int32 fed = 0;

  swv::engineState()->inflateError = 0;
  if (data->feed((uint32)length, (Inflater **)(&field_08)) != 0)
    fed = 1;
  else {
    Inflater::close((Inflater **)(&field_08));
    if (swv::engineState()->inflateError != 0)
      swv::throwError(swv::engineState()->inflateError);
  }
  return fed;
}

/* ==== 0x01028B28  (file offset 0x28B28)  swvSectionZlib_Construct ==================================== */
/* GUESS: name. The zlib-section reader's constructor (swvSection_CreateZlib calls it): the base
   constructor swvSection_Construct (base vtable 0x0100200C), then its own vtable (0x010022E0), +8 (the
   zlib stream) and +0xc = 0; returns section. Evidence: 0x01028b28 - 0x01028b50 (`mov r4, r0` / `bl
   0x01027ec0`, r0 the object: Ghidra had dropped it; the three `str`, `mov r0, r4`). */
SectionZlib::SectionZlib()
{
  field_08 = 0;
  field_0c = 0;
}

/* ==== 0x0102A9B0  (file offset 0x2A9B0)  swvSectionZlib_Destroy ====================================== */
/* A routine Ghidra has no function for, reached only through the engine vtable at 0x010022E0 +0x0; written
   from its disassembly (0x0102a9b0 - 0x0102a9fc). The zlib-section reader's destructor (GUESS): its
   class's vtable back; the zlib stream at +8 torn down by thunk_swvInflater_Close when swvInflater_Close
   says 0 (both free it and clear the word, so the second finds nothing); then the base destructor
   swvSection_Destroy (with 0) and, when freeIt is set, frees the object (helper_free's second entry,
   0x0102990c; a tail jump). Called through slot 0 with 1, like swvSectionStored_Destroy. */
SectionZlib::~SectionZlib()
{
  if (Inflater::close((Inflater **)(&field_08)) == 0)
    Inflater::close((Inflater **)(&field_08));
}

}   /* namespace swv */
