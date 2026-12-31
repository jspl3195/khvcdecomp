/* error_frame.cpp - ErrorFrame */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01013BCC  (file offset 0x13BCC)  swvErrorFrame_Throw ========================================= */
/* GUESS: name. Throws the engine error error to the error frame frame (swv_TryPush's 136 bytes): nothing
   when the frame is not active (+0x80); otherwise it is popped off the error frame list
   (swvErrorFrames_Pop), the cleanup stack unwound (swvCleanupStack_Leave, the level swv_TryArm entered,
   for an armed frame, +0x84; swvCleanupStack_Unwind otherwise) and swv_longjmp makes the frame's
   swv_setjmp return error. The error raise (swv_Throw, through 0x01013c1c, which Ghidra took into it)
   calls it on the last frame, then on the one before when the first was not active. Ghidra had dropped
   every argument but swv_longjmp's. Evidence:
   0x01013bcc - 0x01013c18 (`ldr r0, [r0, #0x80]` / `cmp r0, #0` / `beq`, `bl 0x0100f7d0` / `bl
   0x01017190` with r0 kept, `ldr r0, [r4, #0x84]`, `bl 0x0100f8e8` / `bl 0x01017174` or `bl 0x01005028`,
   `mov r1, r5` / `mov r0, r4` / `bl 0x01000524`). */
void ErrorFrame::throw_(int32 error)
{
  if (active != 0) {
    swv::errorFrames()->pop();
    if (armed != 0)
      swv::cleanupStack()->leave();
    else
      swv::cleanupStack()->unwind();
    swv_longjmp((uint32 *)this, error);
  }
}

}   /* namespace swv */
