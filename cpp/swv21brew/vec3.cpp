/* vec3.cpp - Vec3 */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01027C84  (file offset 0x27C84)  swvVec3_Construct =========================================== */
/* GUESS: name. The constructor of the engine's 12-byte x, y, z vectors (swvVec3_Destroy is the
   destructor), reached only by address: swvVec3Array_Allocate hands it to swv_vec_new and swvMesh_Pick to
   swv_vec_ctor for its work vectors. With vector NULL a new one is allocated (helper_malloc(12); NULL
   returned when that fails); its three words are zeroed and the vector returned. Ghidra had made it void.
   Evidence: 0x01027c84 - 0x01027cb0 (`cmp r0, #0` / `bne`, `mov r0, #0xc` / `bl 0x0102cbf8` / `cmp r0, #0`
   / `popeq`, `str r1, [r0]` / `[r0, #4]` / `[r0, #8]` with r1 0, r0 kept). Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases with the other eight, the same. */
Vec3::Vec3()   /* 0xc bytes */
{
  x = 0;
  y = 0;
  z = 0;
}

/* ==== 0x01029BF4  (file offset 0x29BF4)  swvVec3_Destroy ============================================= */
/* GUESS: name. The element destructor of the engine's 12-byte x, y, z vectors (constructor
   swvVec3_Construct, which zeroes the three words): reached only by address, through swv_vec_delete
   (swvVec3Array_Destroy, its slot +0x10 swvVec3Array_Free, swvRenderer_Destroy's +0x97c,
   swvSkinnedMesh_Destroy's work buffer) and swv_vec_dtor (the VertexBuffer's texture coordinate biases,
   swvVertexBuffer_Destroy; swvMesh_Pick's work vectors). A vector has nothing to clean up: it is freed
   when deleting is set (helper_free's third entry, 0x01029910; a tail jump at 0x01029bf8), as
   swv_Matrix4Destroy. Evidence: 0x01029bf4 - 0x01029bfc (`cmp r1, #0` / `bne 0x01029910` / `bx lr`).
   Verified against the binary under emulation (unicorn, callees stubbed): 1,000 cases with the other two,
   the same. */
Vec3::~Vec3()
{
}

}   /* namespace swv */
