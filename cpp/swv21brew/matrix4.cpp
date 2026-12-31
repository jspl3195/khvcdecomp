/* matrix4.cpp - Matrix4 */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01029850  (file offset 0x29850)  swv_Matrix4Construct ======================================== */
/* GUESS: name. The constructor of the engine float matrices (0x44 bytes: 16 float bits and the
   classification word, swv_types.h; swv_Matrix4Destroy is the destructor), reached only by address:
   swvGraphics3DLightTransformArray_Allocate hands it to swv_vec_new. With matrix NULL a new one is
   allocated (helper_malloc(0x44); NULL returned when that fails); only the classification word (+0x40) is
   set, to 0x20 (GUESS: the identity bit alone, as swv_Matrix4Invert sets it; the 16 elements are left as
   they are) and matrix returned. Ghidra had made it void. Evidence: `cmp r0, #0` / `bne`, `mov r0, #0x44`
   / `bl 0x0102cbf8` / `cmp r0, #0` / `beq` the return, `mov r1, #0x20` / `str r1, [r0, #0x40]`, r0 kept:
   0x01029850 - 0x01029874. Verified against the binary under emulation (unicorn, callees stubbed):
   5,000 cases with the other nine of its round, the same. */
Matrix4::Matrix4()   /* 0x44 bytes */
{
  flags = 0x20;
}

/* ==== 0x0102C460  (file offset 0x2C460)  swv_Matrix4Destroy ========================================== */
/* GUESS: name. A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached
   only by address: the element destructor swv_vec_delete is handed for arrays of engine float matrices
   (0x44 bytes: 16 float bits and the classification word; swv_Matrix4Assign copies one), the Graphics3D's
   light transforms (vtable 0x010023E4: swvGraphics3DLightTransformArray_Free,
   swvGraphics3DLightTransformArray_Destroy, and inline in the Graphics3D destructor
   swvGraphics3D_Destroy). A matrix has nothing to clean up: it is freed when deleting is set
   (helper_free's third entry, 0x01029910, a tail jump at 0x0102c464). The same three instructions as
   swvRaySegment_Destroy and swvSkinBoneEntry_Destroy. Evidence: 0x0102c460 - 0x0102c468 (`cmp r1, #0` /
   `bne 0x01029910` / `bx lr`). Verified against the binary under emulation (unicorn, helper_free stubbed):
   1,500 cases with the other two, the same. */
Matrix4::~Matrix4()
{
}

}   /* namespace swv */
