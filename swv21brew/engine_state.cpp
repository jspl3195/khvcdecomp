/* engine_state.cpp - EngineState */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01009C20  (file offset 0x09C20)  swvEngineState_FreeErrorFrames ============================== */
/* GUESS: name. Frees the engine's error frame list (the engine state's, swv_EngineState, +0xc;
   helper_free's third entry, 0x01029910) and clears the pointer; nothing when there is none. Caller:
   swvEngineState_FreeErrorHandling. Evidence: 0x01009c20 - 0x01009c44 (`bl 0x0102ecec` / `add r4, r0,
   #0xc` / `ldr r0, [r0, #0xc]` / `cmp r0, #0` / `popeq`, `bl 0x01029910`, `mov r0, #0` / `str r0, [r4]`).
   Verified against the binary under emulation (unicorn, callees stubbed): 7,500 cases with the others
   of its round, the same. */
void EngineState::freeErrorFrames()
{
  EngineState *engine = swv::engineState();

  if (engine->errorFrameList != NULL) {
    operator delete(engine->errorFrameList);
    engine->errorFrameList = NULL;
  }
}

/* ==== 0x01009C48  (file offset 0x09C48)  swvEngineState_DestroyCleanupStack ========================== */
/* GUESS: name. Destroys the engine's cleanup stack (the engine state's, swv_EngineState, +0x10: its
   destructor swvCleanupStack_Destroy, the engine vtable's slot +0, deleting 1) and clears the pointer;
   nothing when there is none. Caller: swvEngineState_FreeErrorHandling. Evidence: 0x01009c48 - 0x01009c7c
   (`bl 0x0102ecec` / `add r4, r0, #0x10` / `ldr r0, [r0, #0x10]` / `cmp r0, #0` / `popeq`, `ldr r1, [r0]`
   / `ldr r2, [r1]` / `add r2, r2, r1` / `mov r1, #1` / `blx r2`, `mov r0, #0` / `str r0, [r4]`). Verified
   against the binary under emulation (unicorn, callees stubbed): 7,500 cases with the others of its
   round, the same. */
void EngineState::destroyCleanupStack()
{
  EngineState *engine = swv::engineState();
  CleanupStack *stack = engine->cleanupStack;

  if (stack != NULL) {
    /* engine virtual call, slot +0x0: the cleanup stack's destructor (swvCleanupStack_Destroy), deleting
       (1) */
    delete stack;
    engine->cleanupStack = NULL;
  }
}

/* ==== 0x01009CB0  (file offset 0x09CB0)  swvEngineState_DestroyFactoryTable ========================== */
/* GUESS: name. Destroys the engine's type factory table (the engine state's +0: 0x7c bytes, engine vtable
   0x01002268, swvFactoryTable_Destroy; at +4 + 4 * type the "new" routine of the M3G object types 0 ..
   0x1c, at +0x78 the one of type 0xff, the external reference) (its destructor, the engine vtable's slot
   +0, deleting 1), the pointer cleared either way; nothing without an engine state (swv_GetGlobal00, not
   checked as swv_EngineState would). Caller: swv_EngineShutdown. Evidence: 0x01009cb0 - 0x01009ce4 (`bl
   0x0102f464` / `cmp r0, #0` / `popeq`, `ldr r0, [r0]` / `cmp r0, #0`, the `ldrne` / `ldrne` / `addne` /
   `movne r1, #1` / `blxne r2` call, `mov r0, #0` / `str r0, [r4]`). Verified against the binary under
   emulation (unicorn, callees stubbed): 7,500 cases with the others of its round, the same. */
void EngineState::destroyFactoryTable()
{
  EngineState *engine = swv_GetGlobal00();
  FactoryTable *object;

  if (engine != NULL) {
    object = engine->factoryTable;
    if (object != NULL) {
      /* engine virtual call, slot +0x0: the type factory table's destructor (swvFactoryTable_Destroy),
         deleting (1) */
      delete (RootObject *)object;
    }
    engine->factoryTable = NULL;
  }
}

/* ==== 0x010127A4  (file offset 0x127A4)  swvEngineState_InitErrorHandling ============================ */
/* GUESS: name. The engine's start-up (swv_EngineStartup) step that makes its error handling: the error
   frame list (swvErrorFrames_Create), then the cleanup stack (swvCleanupStack_Create), then a 1-byte
   marker object at the engine state's +8 (helper_malloc(1), swvEngineMarker_Construct when it was given).
   Returns the marker: NULL when a step fails (the earlier steps are left for
   swvEngineState_FreeErrorHandling, from swv_EngineShutdown) or without an engine state. Evidence:
   0x010127a4 - 0x010127f8 (`bl 0x01012758`, `bl 0x0101303c`, `bl 0x0102f464` each with `cmp r0, #0` /
   `beq` to `mov r0, #0`, `add r5, r0, #8`, `mov r0, #1` / `bl 0x0102cbfc`, `movs r4, r0` / `blne
   0x01028a6c`, `mov r0, r4` / `str r4, [r5]`). Verified against the binary under emulation (unicorn,
   callees stubbed): 7,500 cases with the others of its round, the same. */
EngineMarker *EngineState::initErrorHandling()
{
  EngineState *engine;
  EngineMarker *marker;

  if (ErrorFrames::create() == NULL || CleanupStack::create() == NULL)
    return NULL;
  engine = swv_GetGlobal00();
  if (engine == NULL)
    return NULL;
  marker = (EngineMarker *)(operator new(1));
  if (marker != NULL)
    new (marker) EngineMarker();
  engine->byteMarker = marker;
  return marker;
}

/* ==== 0x010262B0  (file offset 0x262B0)  swvEngineState_DestroyPickState ============================= */
/* GUESS: name. Destroys the engine's pick state (swvPickState_Destroy; swvPickState_Create made it), the
   engine state's +0x2c (its destructor, the engine vtable's slot +0, deleting 1), the pointer cleared
   either way; nothing without an engine state (swv_GetGlobal00, not checked as swv_EngineState would).
   Caller: swv_EngineShutdown. Evidence: 0x010262b0 - 0x010262e4 (`bl 0x0102f464` / `movs r4, r0` /
   `popeq`, `ldr r0, [r4, #0x2c]` / `cmp r0, #0`, the `ldrne` / `ldrne` / `addne` / `movne r1, #1` / `blxne
   r2` call, `mov r0, #0` / `str r0, [r4, #0x2c]`). Verified against the binary under emulation (unicorn,
   callees stubbed): 7,500 cases with the others of its round, the same. */
void EngineState::destroyPickState()
{
  EngineState *engine = swv_GetGlobal00();
  PickState *object;

  if (engine != NULL) {
    object = engine->pickState;
    if (object != NULL) {
      /* engine virtual call, slot +0x0: the pick state's destructor, deleting (1) */
      delete object;
    }
    engine->pickState = NULL;
  }
}

/* ==== 0x010262E8  (file offset 0x262E8)  swvEngineState_FreeErrorHandling ============================ */
/* GUESS: name. Undoes swvEngineState_InitErrorHandling at shutdown (swv_EngineShutdown): the cleanup stack
   destroyed when there is one (swv_CleanupStackIfAny, swvEngineState_DestroyCleanupStack), the error frame
   list freed when there is one (swv_ErrorFramesIfAny, swvEngineState_FreeErrorFrames), and the marker
   freed (swv_EngineMarkerIfAny; helper_free's third entry, 0x01029910, a tail jump; NULL too, and the
   engine state's +8 is not cleared). Ghidra had dropped helper_free's argument. Evidence: 0x010262e8 -
   0x0102630c (`bl 0x0100f798` / `cmp r0, #0` / `blne 0x01009c48`, `bl 0x0100f768` / `cmp r0, #0` / `blne
   0x01009c20`, `bl 0x0100f780`, `pop {r3, lr}` / `b 0x01029910`). Verified against the binary under
   emulation (unicorn, callees stubbed): 7,500 cases with the others of its round, the same. */
void EngineState::freeErrorHandling()
{
  if (swv::cleanupStackIfAny() != NULL)
    EngineState::destroyCleanupStack();
  if (swv::errorFramesIfAny() != NULL)
    EngineState::freeErrorFrames();
  operator delete(swv::engineMarkerIfAny());
}

/* ==== 0x01026310  (file offset 0x26310)  swvEngineState_DestroyPickRecord ============================ */
/* GUESS: name. Destroys the engine's pick result record (swvRayIntersection_Destroy; swvPick_Record made
   it), the engine state's +0x30 (its destructor, the engine vtable's slot +0, deleting 1), the pointer
   cleared either way; nothing without an engine state (swv_GetGlobal00, not checked as swv_EngineState
   would). Caller: swv_EngineShutdown. Evidence: 0x01026310 - 0x01026344 (as
   swvEngineState_DestroyPickState, with `[r4, #0x30]`). Verified against the binary under emulation
   (unicorn, callees stubbed): 7,500 cases with the others of its round, the same. */
void EngineState::destroyPickRecord()
{
  EngineState *engine = swv_GetGlobal00();
  RayIntersection *object;

  if (engine != NULL) {
    object = engine->pickRecord;
    if (object != NULL) {
      /* engine virtual call, slot +0x0: the pick result record's destructor, deleting (1) */
      delete (RootObject *)object;
    }
    engine->pickRecord = NULL;
  }
}

/* ==== 0x01026348  (file offset 0x26348)  swvEngineState_DestroyAlignmentTrackers ===================== */
/* GUESS: name. Destroys the engine's alignment reference tracker list (swvAlignment_Trackers made it), the
   engine state's +0x28 (its destructor, the engine vtable's slot +0, deleting 1), the pointer cleared only
   when there was one; nothing without an engine state (swv_GetGlobal00, not checked as swv_EngineState
   would). Caller: swv_EngineShutdown. Evidence: 0x01026348 - 0x0102637c (`bl 0x0102f464` / `movs r4, r0` /
   `ldrne r0, [r4, #0x28]` / `cmpne r0, #0` / `popeq`, `ldr r1, [r0]` / `ldr r2, [r1]` / `add r2, r2, r1` /
   `mov r1, #1` / `blx r2`, `mov r0, #0` / `str r0, [r4, #0x28]`). Verified against the binary under
   emulation (unicorn, callees stubbed): 7,500 cases with the others of its round, the same. */
void EngineState::destroyAlignmentTrackers()
{
  EngineState *engine = swv_GetGlobal00();
  AlignmentTrackerList *object = NULL;

  if (engine != NULL)
    object = engine->alignmentReferenceTracker;
  if (engine != NULL && object != NULL) {
    /* engine virtual call, slot +0x0: the alignment reference tracker list's destructor, deleting (1) */
    delete object;
    engine->alignmentReferenceTracker = NULL;
  }
}

/* ==== 0x01029994  (file offset 0x29994)  swvEngineState_Destroy ====================================== */
/* GUESS: name. The engine state's destructor (0x3c bytes, made by swv_EngineStartup; no vtable, called
   directly by swv_EngineShutdown with deleting 1): nothing to tear down, the state freed when deleting is
   set (helper_free's third entry, 0x01029910, a tail jump). Ghidra had dropped helper_free's argument.
   Evidence: 0x01029994 - 0x0102999c (`cmp r1, #0` / `bne 0x01029910` / `bx lr`). Verified against the
   binary under emulation (unicorn, callees stubbed): 7,500 cases with the others of its round, the same.
   */
EngineState::~EngineState()
{
}

}   /* namespace swv */
