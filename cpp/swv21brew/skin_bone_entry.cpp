/* skin_bone_entry.cpp - SkinBoneEntry */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01027B08  (file offset 0x27B08)  swvSkinBoneEntry_Copy ======================================= */
/* GUESS: name. Copies the skin bone entry source (0x90 bytes: SwvSkinBone-like word at +0, two engine
   float matrices at +4 and +0x48, a word at +0x8c) into destination, the matrices through
   swv_Matrix4Assign; returns destination. The element copy of the bone entry array
   (swvSkinBoneEntryArray_Move) and of swvSkinnedMesh_FindOrAddBone. Ghidra had given it two phantom
   parameters. Evidence: 0x01027b08 - 0x01027b3c (`ldr r0, [r1], #4` / `str r0, [r4]`, `bl 0x01027acc` on
   +4 and +0x48, `ldr r0, [r5, #0x8c]` / `str r0, [r4, #0x8c]`, `mov r0, r4`). Verified against the binary
   under emulation (unicorn, callees stubbed): 5,500 cases with the other 54 functions of its round, the
   same. */
SkinBoneEntry *SkinBoneEntry::copy(const uint8 *source)
{
  bone = (Node *)(*(const uint32 *)source);
  swv::matrix4Assign(&field_04[0], (const Matrix4 *)(source + 4));
  swv::matrix4Assign(&field_04[1], (const Matrix4 *)(source + 0x48));
  field_8c = *(const uint32 *)(source + 0x8c);
  return this;
}

/* ==== 0x010298B4  (file offset 0x298B4)  swvSkinBoneEntry_Construct ================================== */
/* GUESS: name. The constructor of the SkinnedMesh's 0x90-byte bone entries (swvSkinBoneEntry_Destroy is
   the destructor, swvSkinBoneEntry_Copy the copy), reached only by address: swvSkinBoneEntryArray_Allocate
   hands it to swv_vec_new. With entry NULL a new one is allocated (helper_malloc(0x90); NULL returned when
   that fails); its two matrices (+4, +0x48) constructed inline, as swv_Matrix4Construct does: their
   classification words (+0x44, +0x88) set to 0x20 and entry returned. Ghidra had made it void. Evidence:
   `cmp r0, #0` / `bne`, `mov r0, #0x90` / `bl 0x0102cbf8` / `cmp r0, #0` / `beq` the return, `mov r2,
   #0x20` / `str r2, [r0, #0x44]` / `str r2, [r0, #0x88]`, r0 kept: 0x010298b4 - 0x010298dc. Verified
   against the binary under emulation (unicorn, callees stubbed): 5,000 cases with the other nine of
   its round, the same. */
SkinBoneEntry::SkinBoneEntry()   /* 0x90 bytes */
{
  field_04[0].flags = 0x20;
  field_04[1].flags = 0x20;
}

/* ==== 0x0102C590  (file offset 0x2C590)  swvSkinBoneEntry_Destroy ==================================== */
/* GUESS: name. The destructor of a SkinnedMesh's bone entries (0x90 bytes: the bone node, its at-rest and
   current matrices; the array at +0xb0, engine vtable 0x01002614; swv_types.h, SkinnedMesh skinning data):
   the class has nothing to clean up, so it only frees the entry when deleting is set (helper_free's third
   entry, 0x01029910, a tail jump at 0x0102c594). r0 at the end is the entry, which nobody reads. Reached
   by address through swv_vec_delete (GUESS: the array destructor helper, the element size and this routine
   given) from that array's element destructors, swvSkinBoneEntryArray_Free (vtable +0x10) and
   swvSkinBoneEntryArray_Destroy (vtable +0x0); called once directly, with deleting 0, on the temporary
   entry swvSkinnedMesh_FindOrAddBone builds on the stack and copies into the array (a no-op the compiler
   kept). Ghidra read the jump to helper_free as a jump table and lost the argument. Its twin,
   swvSkinBoneSet_Destroy (0x0102c59c), follows. Evidence: 0x0102c590 - 0x0102c598 (`cmp r1, #0` / `bne
   0x01029910` / `bx lr`). Verified against the binary under emulation (unicorn, helper_free stubbed; both
   routines): 1,000 cases, the same. */
SkinBoneEntry::~SkinBoneEntry()
{
}

}   /* namespace swv */
