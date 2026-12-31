/* engine_marker.cpp - EngineMarker */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01028A6C  (file offset 0x28A6C)  swvEngineMarker_Construct =================================== */
/* GUESS: name. The constructor of the engine state's +8 object (swvEngineState_InitErrorHandling makes it,
   swvEngineState_FreeErrorHandling frees it): an empty class, 1 byte as C++ sizes one, so nothing is set;
   nothing else reads it (GUESS: a marker that the error handling is up). With marker NULL a new one is
   allocated and returned (helper_malloc(1), a tail jump); otherwise marker is returned as it is. Ghidra
   had made it void. Evidence: 0x01028a6c - 0x01028a78 (`cmp r0, #0` / `moveq r0, #1` / `beq 0x0102cbf8` /
   `bx lr`). Verified against the binary under emulation (unicorn, callees stubbed): 7,500 cases with
   the others of its round, the same. */
EngineMarker::EngineMarker()   /* 1 bytes */
{
}

}   /* namespace swv */
