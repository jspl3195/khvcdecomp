/* index_buffer.cpp - IndexBuffer */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01028430  (file offset 0x28430)  swvIndexBuffer_Construct ==================================== */
/* GUESS: name. The IndexBuffer constructor (JSR-184 1.1, IndexBuffer, the base of TriangleStripArray;
   swvTriangleStripArray_Construct calls it): the Object3D part (swvObject3D_Construct), the tables
   0x01002040 at +0 and 8 bytes on at +4, +0x1c 0. Evidence: 0x01028430 - 0x0102845c (`mov r4, r0` / `bl
   0x01027c34`, the literal 0x01028460, `mov r0, #0` / `str r0, [r4, #0x1c]`, `mov r0, r4`). Returns the
   object (r0; the callers do not read it). Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases with the others of its round, the same. */
IndexBuffer::IndexBuffer()
{
  uint32 *words = (uint32 *)this;

  words[7] = 0;
}

/* ==== 0x0102A154  (file offset 0x2A154)  swvIndexBuffer_Destroy ====================================== */
/* GUESS: name. A routine Ghidra has no function for, and which swv21brew.c lacked until now
   (CreateHandWrittenFunctions.java makes it), slot +0x0 of the engine vtable 0x01002040: the index
   buffer's destructor (GUESS: JSR-184 1.1's abstract IndexBuffer, TriangleStripArray's base class: its
   constructor swvIndexBuffer_Construct, Object3D's then these tables and +0x1c = 0, is the base
   swvTriangleStripArray_Construct, TriangleStripArray's constructor, builds on; no object of this class is
   made by itself). Its two tables stored again (0x01002040 at +0, 8 bytes on at +4), then the Object3D
   destructor (swvObject3D_Destroy, deleting 0: the user parameters, the animation tracks, the root tables)
   and, when deleting is set, the object freed (helper_free's second entry, 0x0102990c; a tail jump at
   0x0102a18c). Evidence: 0x0102a154 - 0x0102a190 (`str r0, [r4]` / `add r0, r0, #8` / `str r0, [r4, #4]`,
   `mov r1, #0` / `bl 0x01029a54`, `cmp r5, #0` / `movne r0, r4` / `bne 0x0102990c`; the literal
   0x0102a194). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with
   the other nine, the same. */
IndexBuffer::~IndexBuffer()
{
}

}   /* namespace swv */
