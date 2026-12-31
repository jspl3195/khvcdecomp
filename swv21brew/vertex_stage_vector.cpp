/* vertex_stage_vector.cpp - VertexStageVector */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01028A3C  (file offset 0x28A3C)  swvVertexStageVector_Construct ============================== */
/* GUESS: name. The constructor of a vertex stage's 12-byte vectors (swvVertexStageVector_Destroy is the
   destructor), reached only by address: swvVertexStageVectorArray_Allocate hands it to swv_vec_new. With
   vector NULL a new one is allocated (helper_malloc(0xc); NULL returned when that fails); its three words
   zeroed (last to first) and vector returned. Ghidra had made it void. Evidence: `cmp r0, #0` / `bne`,
   `mov r0, #0xc` / `bl 0x0102cbf8` / `cmp r0, #0` / `popeq`, `str r1, [r0, #8]` / `[r0, #4]` / `[r0]` with
   r1 0, r0 kept: 0x01028a3c - 0x01028a68. Verified against the binary under emulation (unicorn, callees
   stubbed): 5,000 cases with the other nine of its round, the same. */
VertexStageVector::VertexStageVector()   /* 0xc bytes */
{
  field_08 = 0;
  field_04 = 0;
  field_00 = 0;
}

/* ==== 0x0102A840  (file offset 0x2A840)  swvVertexStageVector_Destroy ================================ */
/* GUESS: name. A routine Ghidra has no function for, and which swv21brew.c lacked until now
   (CreateHandWrittenFunctions.java makes it), reached only by address: the element destructor of the
   vertex stage's two arrays of 12-byte vectors (its +0x90 and +0xa0, vtable 0x01002570;
   swvVertexStageVectorArray_Destroy, swvVertexStage_Destroy and the array's slot +0x10
   swvVertexStageVectorArray_Free hand it to swv_vec_delete). A vector (three 32-bit fixed-point words, x,
   y, z; swvVertexStage_Vertex) has nothing to clean up: it is freed when deleting is set (helper_free's
   third entry, 0x01029910; a tail jump at 0x0102a844), as swv_Matrix4Destroy. Evidence: 0x0102a840 -
   0x0102a848 (`cmp r1, #0` / `bne 0x01029910` / `bx lr`). Verified against the binary under emulation
   (unicorn, callees stubbed): 4,000 cases with the other eleven, the same. */
VertexStageVector::~VertexStageVector()
{
}

}   /* namespace swv */
