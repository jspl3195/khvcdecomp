/* error_frames.cpp - ErrorFrames */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01012758  (file offset 0x12758)  swvErrorFrames_Create ======================================= */
/* GUESS: name. Makes the engine's error frame list (swv_types.h, the error frames and the cleanup stack)
   and stores it at the engine state's (swv_GetGlobal00) +0xc, where swv_ErrorFrames reads it: 0x18 bytes
   (helper_malloc), the count (+0x14) and the five frame words zeroed. Nothing without an engine state.
   Returns the list (NULL without an engine state or memory); swvEngineState_InitErrorHandling tests it
   (Ghidra had made it void). Evidence: 0x01012758 - 0x010127a0 (`bl 0x0102f464` / `cmp r0, #0` / `popeq`
   with r0 0, `add r4, r0, #0xc`, `mov r0, #0x18` / `bl 0x0102cbfc`, `str r2, [r0, #0x14]`, the loop `str
   r2, [r0, r1, lsl #2]` while r1 < 5, `str r0, [r4]` with r0 left the result). Verified against the binary
   under emulation (unicorn, callees stubbed): 7,500 cases with the others of its round, the same. */
ErrorFrames *ErrorFrames::create()
{
  EngineState *engine = swv_GetGlobal00();
  ErrorFrames *theFrames;
  int32 i;

  if (engine == NULL)
    return NULL;
  theFrames = (ErrorFrames *)(operator new(0x18));
  if (theFrames != NULL) {
    theFrames->count = 0;
    for (i = 0; i < 5; i++)
      theFrames->frames[i] = 0;
  }
  engine->errorFrameList = theFrames;
  return (ErrorFrames *)theFrames;
}

/* ==== 0x01013C1C  (file offset 0x13C1C)  swvErrorFrames_Throw ======================================== */
/* A routine Ghidra has no function for (swv_Throw reaches it by a tail jump, and Ghidra took it into that
   function's body and those of the functions that tail-jump to swv_Throw), written from its disassembly
   (0x01013c1c - 0x01013c54). GUESS: name. Throws the engine error error to the error frame list frames
   (swv_types.h, the cleanup stack and the error frames): swvErrorFrame_Throw on the last frame (its count
   +0x14, the frames the words from +0); when that frame was not active (swvErrorFrame_Throw came back)
   and frames are left, on the new last one; when none takes it, the applet is closed (swv_CloseApplet; a
   tail jump), whose result is returned. Evidence: `ldr r0, [r0, #0x14]` / `add r0, r4, r0, lsl #2` / `ldr
   r0, [r0, #-4]` / `bl 0x01013bcc`, the count reloaded / `cmp r0, #0` / `blne 0x01013bcc` with r1 the
   error, `b 0x010398a4`. */
int32 ErrorFrames::throw_(int32 error)
{
  uint8 *const *list = (uint8 **)this;

  ((ErrorFrame *)(list[count - 1]))->throw_(error);
  if (count != 0)
    ((ErrorFrame *)(list[count - 1]))->throw_(error);
  return swv_CloseApplet();
}

/* ==== 0x01017190  (file offset 0x17190)  swvErrorFrames_Pop ========================================== */
/* GUESS: name. Pops the last frame off the error frame list frames (swv_ErrorFrames): its count (+0x14)
   less one. Called by swv_TryPop and swvErrorFrame_Throw. Evidence: 0x01017190 - 0x0101719c (`ldr r1,
   [r0, #0x14]` / `sub r1, r1, #1` / `str r1, [r0, #0x14]`). */
void ErrorFrames::pop()
{
  count = count - 1;
}

/* ==== 0x01018170  (file offset 0x18170)  swvErrorFrames_Push ========================================= */
/* GUESS: name. Pushes the error frame frame on the error frame list frames (swv_ErrorFrames): stored at
   the count (+0x14) as an index from the list's start (the frames are the words before the count), then
   the count one more. Called by swv_TryPush. Evidence: 0x01018170 - 0x01018184 (`ldr r2, [r0, #0x14]` /
   `str r1, [r0, r2, lsl #2]`, the count reloaded, `add r1, r1, #1` / `str`). */
void ErrorFrames::push(ErrorFrame *frame)
{
  frames[count] = frame;
  count = count + 1;
}

}   /* namespace swv */
