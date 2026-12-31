/* skin_bone_set.cpp - SkinBoneSet */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01027B40  (file offset 0x27B40)  swvSkin_CopyBoneSet ========================================= */
/* GUESS: name. Copies the SkinnedMesh bone set source (SwvSkinBoneSet, 0x4c bytes) into destination: the
   two bone indices (one word), the 0x44-byte transform (swv_Matrix4Assign) and the weight scale; returns
   destination. Ghidra had no function here: only swvSkin_AppendBoneSet reaches it, by a tail jump, and
   Ghidra took it into that function's body. Evidence: 0x01027b40 - 0x01027b68 (`ldr r0, [r1], #4` / `str
   r0, [r4]`, `add r0, r4, #4` / `bl 0x01027acc` with r1 = source + 4, `ldr r0, [r5, #0x48]` / `str r0,
   [r4, #0x48]`, `mov r0, r4`). */
SkinBoneSet *SkinBoneSet::copyBoneSet(const SkinBoneSet *source)
{
  this->bones[0] = source->bones[0];
  this->bones[1] = source->bones[1];
  swv::matrix4Assign(&this->transform, &source->transform);
  this->weightScale = source->weightScale;
  return this;
}

/* ==== 0x010298E0  (file offset 0x298E0)  swvSkinBoneSet_Construct ==================================== */
/* GUESS: name. The constructor of the SkinnedMesh's bone sets (SwvSkinBoneSet, 0x4c bytes;
   swvSkinBoneSet_Destroy is the destructor, swvSkin_CopyBoneSet the copy), reached only by address:
   swvSkinBoneSetArray_Allocate hands it to swv_vec_new. With set NULL a new one is allocated
   (helper_malloc(0x4c); NULL returned when that fails); its transform constructed inline, as
   swv_Matrix4Construct does: the classification word (transform[16], +0x44) set to 0x20 and set returned.
   Ghidra had made it void. Evidence: `cmp r0, #0` / `bne`, `mov r0, #0x4c` / `bl 0x0102cbf8` / `cmp r0,
   #0` / `beq` the return, `mov r2, #0x20` / `str r2, [r0, #0x44]`, r0 kept: 0x010298e0 - 0x01029904.
   Verified against the binary under emulation (unicorn, callees stubbed): 5,000 cases with the other
   nine of its round, the same. */
SkinBoneSet::SkinBoneSet()   /* 0x4c bytes */
{
  transform.flags = 0x20;
}

/* ==== 0x0102C59C  (file offset 0x2C59C)  swvSkinBoneSet_Destroy ====================================== */
/* GUESS: name. A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached
   only by address: the element destructor swvSkinBoneSetArray_Free hands swv_vec_delete for a
   SkinnedMesh's bone-set list (+0xd0, engine vtable 0x0100263C; SwvSkinBoneSet, 0x4c bytes). The same
   three instructions as swvSkinBoneEntry_Destroy: nothing to clean up, the set freed when deleting is set
   (helper_free's third entry, 0x01029910, a tail jump at 0x0102c5a0). Evidence: 0x0102c59c - 0x0102c5a4
   (`cmp r1, #0` / `bne 0x01029910` / `bx lr`). Verified with swvSkinBoneEntry_Destroy (see there). */
SkinBoneSet::~SkinBoneSet()
{
}

}   /* namespace swv */
