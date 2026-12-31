/* vertex_stage_entry.cpp - VertexStageEntry */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01027CFC  (file offset 0x27CFC)  swvVertexStageEntry_Construct =============================== */
/* GUESS: name. The constructor of a vertex stage's 0x50-byte entries (nothing destroys them:
   swvVertexStageEntryArray_Free only frees), reached only by address: swvVertexStageEntryArray_Allocate
   hands it to swv_vec_new. With entry NULL a new one is allocated and returned (helper_malloc(0x50), a
   tail jump); otherwise entry is returned as it is: nothing is set. Ghidra had made it void. Evidence:
   0x01027cfc - 0x01027d08 (`cmp r0, #0` / `moveq r0, #0x50` / `beq 0x0102cbf8` / `bx lr`). Verified
   against the binary under emulation (unicorn, callees stubbed): 5,000 cases with the other nine of
   its round, the same. */
VertexStageEntry::VertexStageEntry()   /* 0x50 bytes */
{
}

}   /* namespace swv */
