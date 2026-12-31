/* renderer_vertex.cpp - RendererVertex */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01027DBC  (file offset 0x27DBC)  swvRendererVertex_Construct ================================= */
/* GUESS: name. Constructs a renderer vertex (0x5c bytes; swv_types.h, the renderer's clipping, +0x9c4):
   allocated (helper_malloc) when block is NULL, and nothing done when that fails (NULL returned); its
   first twelve words (+0 .. +0x2c) set to 0, the rest left. Its address is the element constructor
   swvRenderer_Construct hands swv_vec_ctor for the renderer's three (no branch to it);
   swvRendererVertex_Destroy undoes it. Returns the object (r0). Evidence: 0x01027dbc - 0x01027e0c (`cmp
   r0, #0` / `bne`, `mov r0, #0x5c` / `bl 0x0102cbf8` / `popeq`, the twelve `str r2` of 0, `pop {r3, pc}`).
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
RendererVertex::RendererVertex()   /* 0x5c bytes */
{
  int32 i;

  for (i = 0; i < 12; i++)
    ((uint32 *)this)[i] = 0;
}

/* ==== 0x01029E04  (file offset 0x29E04)  swvRendererVertex_Destroy =================================== */
/* GUESS: name. A routine Ghidra has no function for, and which swv21brew.c lacked until now
   (CreateHandWrittenFunctions.java makes it), reached only by address: the element destructor
   swvRenderer_Destroy hands swv_vec_dtor for the renderer's three 0x5c-byte renderer vertices (+0x9c4,
   +0xa20, +0xa7c; swv_types.h, the renderer's clipping). A vertex has nothing to clean up: it is freed
   when deleting is set (helper_free's third entry, 0x01029910; a tail jump at 0x01029e08), as
   swv_Matrix4Destroy. Evidence: 0x01029e04 - 0x01029e0c (`cmp r1, #0` / `bne 0x01029910` / `bx lr`).
   Verified against the binary under emulation (unicorn, callees stubbed): 4,000 cases with the other
   six, the same. */
RendererVertex::~RendererVertex()
{
}

}   /* namespace swv */
