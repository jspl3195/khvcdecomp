/* root.cpp - RootInterface, RootObject */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01026110  (file offset 0x26110)  swvObject3D_GetType ========================================= */
/* A routine Ghidra has no function for, reached only directly, at +0x4 of the second engine vtables of the
   base classes (0x01001E5C, the one every constructor stores first, and 0x01001E34, 0x01002048,
   0x010021B4, 0x01002250, 0x01002274, 0x01002700); written from its disassembly (0x01026110 - 0x01026114).
   GUESS: name. The base class's getType (GUESS: Object3D's): returns 0, no type. object is not read.
   Evidence: `mov r0, #0x0` / `bx lr`. */
int32 RootInterface::getType() const
{
  return 0;
}

/* ==== 0x01029B58  (file offset 0x29B58)  swvRootInterface_Destroy ==================================== */
/* GUESS: name. Slot +0 of the second root table 0x01001E5C (the one every constructor stores at +4 first;
   its slot +4 is swvObject3D_GetType): the base destructor of that table's class. Stores the table back at
   +0 and, when deleting is set, frees the object (helper_free's third entry, 0x01029910; a tail jump at
   0x01029b68). No direct caller: the class destructors store the table inline. Evidence: 0x01029b58 -
   0x01029b6c (`ldr r2, [pc, #0x10]` / `add r2, pc, r2` / `str r2, [r0]`, `cmp r1, #0` / `bne 0x01029910` /
   `bx lr`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the
   same. */
RootInterface::~RootInterface()
{
}

/* ==== 0x0102A138  (file offset 0x2A138)  swvRootTable_Destroy ======================================== */
/* GUESS: name. Slot +0 of the root table 0x0100203C (the base table every class's destructor ends with,
   and every engine dynamic array's, swvArray_Destroy): the root class's destructor. Stores the table back
   at +0 and, when deleting is set, frees the object (helper_free's second entry, 0x0102990c; a tail jump
   at 0x0102a148). No direct caller: the destructors store the table inline. Evidence: 0x0102a138 -
   0x0102a14c (`ldr r2, [pc, #0x10]` / `add r2, pc, r2` / `str r2, [r0]`, `cmp r1, #0` / `bne 0x0102990c` /
   `bx lr`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the
   same. */
RootObject::~RootObject()
{
}

}   /* namespace swv */
