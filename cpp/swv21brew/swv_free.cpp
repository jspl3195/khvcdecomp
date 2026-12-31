/* swv_free.cpp - free functions */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01004848  (file offset 0x04848)  swv_AssignReference ========================================= */
/* GUESS: name. The engine's reference assignment, on the objects' interface parts (a native object + 4,
   whose +4, the native's +8, is the reference count): the new object's count taken (+1) when it is not
   NULL, the old one released (swv_NativeRelease, which Ghidra had given no argument) when it is not NULL;
   returns the new one. Every reference field of the engine is set through it (the setters such as
   swvGraphics3D_SetCameraValue and swvAppearance_SetCompositingModeValue, the M3G readers,
   swvGraphics3D_BindWorld), its callers turning the result back into the native object (- 4). Evidence:
   0x01004848 - 0x01004868 (`movs r4, r1` / `ldrne r1, [r4, #4]` / `addne` / `strne`, `cmp r0, #0` / `blne
   0x01019f28`, `mov r0, r4`). Verified against the binary under emulation (unicorn, callees stubbed):
   5,000 cases with the others of its round, the same. */
RootInterface *assignReference(RootInterface *old, RootInterface *object)
{
  if (object != NULL)
    object->refCount += 1;
  if (old != NULL)
    swv_NativeRelease(old);
  return object;
}

/* ==== 0x0100500C  (file offset 0x0500C)  swv_TryArm ================================================== */
/* GUESS: name. Marks the error frame armed (+0x84 = 1) after swv_setjmp returned 0, first entering a new
   level of the engine's cleanup stack (swvCleanupStack_Enter on swv_CleanupStack). Evidence: 0x0100500c -
   0x01005024 (`bl 0x0100f8e8` whose result stays in r0 for `bl 0x01018094`: Ghidra had dropped that
   argument; `mov r0, #1` / `str r0, [r4, #0x84]`). */
void tryArm(ErrorFrame *frame)
{
  swv::cleanupStack()->enter();
  frame->armed = 1;
}

/* ==== 0x01009860  (file offset 0x09860)  swvFactory_New ============================================== */
/* GUESS: name. Makes a new object of an M3G object type through the type factory table (the engine state's
   +0; swvFactoryTable_RegisterAll fills it): for a type below 0x1d its routine at +4 + 4 * type, for 0xff
   (the external reference) the one at +0x78, each a tail jump, its result returned; any other type gives
   NULL. A type below 0x1d without a routine (0, the header, and the types not registered) would jump to 0.
   Callers: every swv_Create_<Class> (swvFactory_New(1) the AnimationController ..) and the M3G reader's
   swvM3GReader_ReadObject (a record's type, and 0xff). Ghidra had made it void. Evidence: 0x01009860 -
   0x010098a0 (`bl 0x0102ecec` / `mov r1, r0` / `mov r0, #0`, `cmp r4, #0x1d` / `ldrlt r0, [r1]` / `addlt
   r0, r0, r4, lsl #2` / `ldrlt r0, [r0, #4]` / `bxlt r0`, `cmp r4, #0xff` / `ldreq r0, [r1]` / `ldreq r0,
   [r0, #0x78]` / `bxeq r0`, `pop {r4, pc}` with r0 0). Verified against the binary under emulation
   (unicorn, callees stubbed): 4,000 cases with the others of its round, the same. */
Object3D *factoryNew(int32 type)
{
  FactoryTable *table = (FactoryTable *)(*(uint8 **)swv::engineState());

  if (type < 0x1d)
    /* a jump through the type factory table: the type's "new" routine (e.g. swvAnimationController_New),
       whose object's engine vtable slot +0x4 is its M3G reader (swvM3G_Read<Class>) */
    return (Object3D *)(*table->creators[type])();
  if (type == 0xff)
    /* the type 0xff entry: swvExternalReference_New (its reader swvM3G_ReadExternalReference) */
    return (Object3D *)(*table->creators[29])();
  return NULL;
}

/* ==== 0x0100F768  (file offset 0x0F768)  swv_ErrorFramesIfAny ======================================== */
/* GUESS: name. The engine's error frame list (swv_ErrorFrames), the engine state's +0xc, or NULL without
   an engine state: it reads swv_GetGlobal00 itself, without the check swv_EngineState makes (which would
   throw), as the shutdown (swvEngineState_FreeErrorHandling, its only caller) needs. Evidence: 0x0100f768
   - 0x0100f77c (`bl 0x0102f464` / `cmp r0, #0` / `ldrne r0, [r0, #0xc]` / `moveq r0, #0`). Verified
   against the binary under emulation (unicorn, callees stubbed): 7,500 cases with the others of its
   round, the same. */
ErrorFrames *errorFramesIfAny()
{
  EngineState *engine = swv_GetGlobal00();

  return engine != NULL ? engine->errorFrameList : NULL;
}

/* ==== 0x0100F780  (file offset 0x0F780)  swv_EngineMarkerIfAny ======================================= */
/* GUESS: name. The engine's marker (swvEngineMarker_Construct), the engine state's +0x8, or NULL without
   an engine state: it reads swv_GetGlobal00 itself, without the check swv_EngineState makes (which would
   throw), as the shutdown (swvEngineState_FreeErrorHandling, its only caller) needs. Evidence: 0x0100f780
   - 0x0100f794 (`bl 0x0102f464` / `cmp r0, #0` / `ldrne r0, [r0, #8]` / `moveq r0, #0`). Verified against
   the binary under emulation (unicorn, callees stubbed): 7,500 cases with the others of its round, the
   same. */
uint8 *engineMarkerIfAny()
{
  EngineState *engine = swv_GetGlobal00();

  return engine != NULL ? (uint8 *)engine->byteMarker : NULL;
}

/* ==== 0x0100F798  (file offset 0x0F798)  swv_CleanupStackIfAny ======================================= */
/* GUESS: name. The engine's cleanup stack (swv_CleanupStack), the engine state's +0x10, or NULL without an
   engine state: it reads swv_GetGlobal00 itself, without the check swv_EngineState makes (which would
   throw), as the shutdown (swvEngineState_FreeErrorHandling, its only caller) needs. Evidence: 0x0100f798
   - 0x0100f7ac (`bl 0x0102f464` / `cmp r0, #0` / `ldrne r0, [r0, #0x10]` / `moveq r0, #0`). Verified
   against the binary under emulation (unicorn, callees stubbed): 7,500 cases with the others of its
   round, the same. */
CleanupStack *cleanupStackIfAny()
{
  EngineState *engine = swv_GetGlobal00();

  return engine != NULL ? engine->cleanupStack : NULL;
}

/* ==== 0x0100F7D0  (file offset 0x0F7D0)  swv_ErrorFrames ============================================= */
/* GUESS: name. The engine's error frame list: the engine state's (swv_EngineState) +0xc (swv_types.h, the
   cleanup stack and the error frames). Evidence: 0x0100f7d0 - 0x0100f7dc (`bl 0x0102ecec` / `ldr r0, [r0,
   #0xc]`). */
ErrorFrames *errorFrames()
{
  return swv::engineState()->errorFrameList;
}

/* ==== 0x0100F8E8  (file offset 0x0F8E8)  swv_CleanupStack ============================================ */
/* GUESS: name. The engine's cleanup stack: the engine state's (swv_EngineState) +0x10, made by
   swvCleanupStack_Create (swv_types.h, the cleanup stack and the error frames). Evidence: 0x0100f8e8 -
   0x0100f8f4 (`bl 0x0102ecec` / `ldr r0, [r0, #0x10]`). */
CleanupStack *cleanupStack()
{
  return swv::engineState()->cleanupStack;
}

/* ==== 0x01013BB4  (file offset 0x13BB4)  swv_CheckNotNull ============================================ */
/* GUESS: name. Raises engine error -4 (swv_Throw, which does not return: it unwinds to the API's
   swv_setjmp frame) when pointer is NULL; returns it. Evidence (0x01013bb4 - 0x01013bc8): `movs r4,
   r0` / `mvneq r0, #3` / `bleq 0x0102f7e0` / `mov r0, r4`. Every allocator calls it on helper_malloc's
   result (swv_New, swv_New_2, swv_NewArray), so they never return NULL and their callers' NULL tests
   are dead code (as after a C++ new); swv_EngineState uses it on swv_GetGlobal00's result. */
int32 checkNotNull(int32 pointer)
{
  if (pointer == 0)
    swv::throwError(-4);
  return pointer;
}

/* ==== 0x010159E4  (file offset 0x159E4)  swvPng_ReadFromMemory ======================================= */
/* GUESS: name. The read callback (libpng's read_data_fn, png_ptr->read_data_fn) the engine's PNG decoder
   swvLoader_DecodePng installs with png_set_read_fn: reads length bytes from the PNG in memory its
   io_ptr (png_ptr +0x94) points at (a SwvPngMemoryReader, the next byte and the end), png_error "Read
   Error" (which does not return) when there is no reader or fewer than length bytes are left, else
   copies them to data and moves the reader on. Evidence: 0x010159e4 - 0x01015a38 (`ldr r4, [r0,
   #0x94]`, `cmp r4, #0` / `add r1, r1, r5` / `cmp r1, r2` / `bls` (unsigned), `bl png_error`, `bl
   thunk_swv_memcpy`, `add r0, r0, r5` / `str r0, [r4]`). Verified with swvLoader_DecodePng (see
   there). */
void pngReadFromMemory(uint8 *png_ptr, uint8 *data, uint32 length)
{
  SwvPngMemoryReader *reader = *(SwvPngMemoryReader **)(png_ptr + 0x94);   /* io_ptr */

  if (reader == NULL || reader->next + length > reader->end)
    png_error(png_ptr, STRING_READ_ERROR);
  memcpy(data, reader->next, length);
  reader->next += length;
}

/* ==== 0x010171A0  (file offset 0x171A0)  swv_CleanupPop ============================================== */
/* GUESS: name. Pops object, the last object swvCleanupStack_Push put on the engine's cleanup stack,
   once the caller has stored it: swvCleanupStack_Pop on swv_CleanupStack and object (a tail jump; Ghidra
   took swvCleanupStack_Pop's code in and read no parameter). Evidence: 0x010171a0 - 0x010171b4 (`mov r4,
   r0`, `bl 0x0100f8e8`, `mov r1, r4`, `b 0x0101715c`). */
void cleanupPop(RootObject *object)
{
  swv::cleanupStack()->pop(object);
}

/* ==== 0x01025E98  (file offset 0x25E98)  swv_TryPush ================================================= */
/* GUESS: name. Pushes a 136-byte error frame (buffer +0x80 = active, +0x84 = armed): both cleared, the
   frame appended to the engine's frame list (swvErrorFrames_Push on swv_ErrorFrames), then active = 1;
   returns the frame, for swv_setjmp (its first 0x2c bytes are the jmp_buf). Pattern: frame on the stack,
   swv_setjmp, swv_TryArm on the 0 path, swv_TryPop at the end; on error the code is mapped by
   swv_ErrorToResult. Evidence: 0x01025e98 - 0x01025ec4 (`str r0, [r4, #0x80]` / `[r4, #0x84]` with 0, `bl
   0x0100f7d0` its result in r0 and `mov r1, r4` for `bl 0x01018170`, `mov r0, #1` / `str r0, [r4, #0x80]`,
   `mov r0, r4`). */
ErrorFrame *tryPush(ErrorFrame *frame)
{
  frame->active = 0;
  frame->armed = 0;
  swv::errorFrames()->push(frame);
  frame->active = 1;
  return frame;
}

/* ==== 0x01026298  (file offset 0x26298)  swv_TryPop ================================================== */
/* GUESS: name. Pops the current error frame: swvErrorFrames_Pop on the frame list (swv_ErrorFrames), then
   a tail jump to swvCleanupStack_Leave on the cleanup stack (swv_CleanupStack: the level swv_TryArm
   entered). Evidence: 0x01026298 - 0x010262ac (`bl 0x0100f7d0` / `bl 0x01017190` and `bl 0x0100f8e8` /
   `b 0x01017174`, each with the first call's result left in r0: Ghidra had dropped both arguments and
   repeated swvCleanupStack_Leave's code here). */
void tryPop()
{
  swv::errorFrames()->pop();
  swv::cleanupStack()->leave();
}

/* ==== 0x0102E968  (file offset 0x2E968)  swvSink_Write =============================================== */
/* GUESS: name. Hands count bytes at buffer to a section's sink (the M3G record reader: its engine vtable
   slot +0x18, swvM3GReader_ReadRecords(sink, buffer, count)) under a try frame (swv_TryPush, swv_setjmp,
   swv_TryArm, swv_TryPop): 1 when it returns non-zero, else 0; an error thrown in it is kept in the engine
   state's +0x24 (swv_EngineState) and gives 0. Its caller is swvInflater_Feed (each round's output).
   Evidence: 0x0102e968 - 0x0102e9d8 (`sub sp, sp, #0x88`, `mov r4, #1`, `bl 0x01025e98` / `bl 0x01000500`
   / `movs r5, r0` / `bne`, `bl 0x0100500c`, `ldr r2, [r1, #0x18]` / `mov r2, r7` / `mov r1, r8` / `blx
   r3`, `moveq r4, #0`, `bl 0x01026298`, `bl 0x0102ecec` / `str r5, [r0, #0x24]`). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
int32 sinkWrite(Loader *sink, uint32 count, const VertexBuffer *buffer)
{
  int32 written = 1;
  int32 error;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    /* engine virtual call, slot +0x18: the M3G reader's swvM3GReader_ReadRecords */
    if (sink->readRecords((const uint8 *)buffer, count) == 0)
      written = 0;
    swv::tryPop();
  }
  else {
    written = 0;
    swv::engineState()->inflateError = error;
  }
  return written;
}

/* ==== 0x0102ECEC  (file offset 0x2ECEC)  swv_EngineState ============================================= */
/* GUESS: name. The engine state (swv_types.h: +0xc the error frame list, +0x10 the cleanup stack, +0x2c
   the pick state): the global swv_GetGlobal00 gives, checked not NULL (swv_CheckNotNull, which throws),
   and returned. Kept uint32, as swv_GetGlobal00 returns it, for its 34 callers' arithmetic. Evidence:
   0x0102ecec - 0x0102ed00 (`bl 0x01039910` / `mov r4, r0`, `bl 0x01013bb4`, `mov r0, r4`). Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the other two of its
   round, the same. */
EngineState *engineState()
{
  uint32 state = (uint32)swv_GetGlobal00();

  swv::checkNotNull((int32)state);   /* Ghidra had dropped it */
  return (EngineState *)state;
}

/* ==== 0x0102F7E0  (file offset 0x2F7E0)  swv_Throw =================================================== */
/* GUESS: name. The engine's error throw: error (an engine error code, swv_types.h SwerveError) is thrown
   to the error frame list (swvErrorFrames_Throw on swv_ErrorFrames; a tail jump, which Ghidra took in):
   swv_longjmp back to the last active frame's swv_setjmp, so it does not return while an API entry's frame
   is active; with none, the applet is closed (swv_CloseApplet) and that result returned (Ghidra had made
   it void; swvRenderer_RenderWorld reads it). Evidence: 0x0102f7e0 - 0x0102f7f4 (`mov r4, r0` / `bl
   0x0100f7d0`, `mov r1, r4`, `pop {r4, lr}` / `b 0x01013c1c`). */
int32 throwError(int32 error)
{
  return swv::errorFrames()->throw_(error);
}

/* ==== 0x01038624  (file offset 0x38624)  swv_ReadLE32 ================================================ */
/* GUESS: name. Reads a little-endian 32-bit value from any address, a byte at a time (the SWVARC archive's
   directory, swvArchive_*). Evidence: 0x01038624 - 0x01038640 (four `ldrb`, `add ... lsl #8` / `lsl #16` /
   `lsl #24`). */
uint32 readLE32(const uint8 *bytes)
{
  return (uint32)bytes[0] + ((uint32)bytes[1] << 8) + ((uint32)bytes[2] << 16) + ((uint32)bytes[3] << 24);
}

/* ==== 0x0103976C  (file offset 0x3976C)  swv_ErrorToResult =========================================== */
/* GUESS: name. Maps an internal (negative) engine error number (SwerveError) to the result code returned
   through the BREW interface: 0 for 0; 0x10001 .. 0x1000f for -4, -9, -39, -41, -1000, -1001
   (SWVE_BAD_FLOAT), -1101 (IndexOutOfBoundsException), -1103, -1200, -1201, -1202 (IOException), -1203,
   -1300 (IllegalStateException), -1301 (IllegalArgumentException), -1302 (NullPointerException); 0x10000
   for any other value (-2 among them). The binary is a compiled switch, a binary search (Ghidra's SCARRY4
   tests). Evidence: 0x0103976c - 0x01039868 (`adds r12, r1, #0x400` / `addles r12, r12, #0x4d` / `addeq
   r0, r0, #7`, the `cmn` / `adds` equality tests, `ldreq r0` of the literals 0x0103986c - 0x010398a0, `mov
   r0, #0x10000`, `cmp r1, #0` / `moveq r0, #0`). */
uint32 errorToResult(int32 error)
{
  uint32 result = 0x10000;

  switch (error) {
  case 0:
    result = 0;
    break;
  case -4:
    result = 0x00010001;
    break;
  case -9:
    result = 0x00010002;
    break;
  case -0x27:
    result = 0x00010003;
    break;
  case -0x29:
    result = 0x00010004;
    break;
  case SWVE_ARITHMETIC:
    result = 0x00010005;
    break;
  case SWVE_BAD_FLOAT:
    result = 0x00010006;
    break;
  case SWVE_INDEX_OUT_OF_BOUNDS:
    result = 0x10007;
    break;
  case SWVE_READER_STATE:
    result = 0x00010008;
    break;
  case SWVE_END_OF_DATA:
    result = 0x00010009;
    break;
  case SWVE_BAD_LENGTH:
    result = 0x0001000a;
    break;
  case SWVE_BAD_FILE:
    result = 0x0001000b;
    break;
  case -0x4b3:
    result = 0x0001000c;
    break;
  case SWVE_ILLEGAL_STATE:
    result = 0x0001000d;
    break;
  case SWVE_ILLEGAL_ARGUMENT:
    result = 0x0001000e;
    break;
  case SWVE_NULL_POINTER:
    result = 0x0001000f;
    break;
  }
  return result;
}

/* ==== 0x0103AFB4  (file offset 0x3AFB4)  swv_IsRelativePath ========================================== */
/* GUESS: name. 0 when path is absolute on BREW's file system, i.e. starts with a backslash; 1
   otherwise, an empty path included (strlen first). Called by swvLoader_FetchExternalReferences.
   Evidence: 0x0103afb4 - 0x0103aff0 (`ldr r1, [r0, #0x14]` / `blx r1` strlen, `ldrb r0, [r4]` / `cmp
   r0, #0x5c` / `moveq r0, #0`, `mov r0, #1`). */
int32 isRelativePath(const char *path)
{
  if ((*g_pHelperFuncs->strlen)(path) != 0 && path[0] == '\\')
    return 0;
  return 1;
}

/* ==== 0x0103B154  (file offset 0x3B154)  swv_JoinPath ================================================ */
/* GUESS: name. The size of (with out NULL), or writes into out, base's directory (base up to and with
   its last backslash; nothing when it has none) followed by path and its 0: the size is the directory's
   length + strlen(path) + 1. Called twice by swvLoader_FetchExternalReferences, first for the size.
   Evidence: 0x0103b154 - 0x0103b1fc (the two `ldr r1, [r0, #0x14]` / `blx r1` strlen, `ldrbne r0, [r0,
   #-1]` / `cmpne r0, #0x5c` / `sub r4, r4, #1`, `add sb, r0, #1`, `bl thunk_swv_memcpy` of the
   directory, the `bl thunk_swv_memcpy` of path both branches share). */
uint32 joinPath(const char *base, const char *path, char *out)
{
  uint32 directoryLength = (*g_pHelperFuncs->strlen)(base);
  uint32 pathLength = (*g_pHelperFuncs->strlen)(path);

  while (directoryLength != 0 && base[directoryLength - 1] != '\\')
    directoryLength--;
  if (out != NULL) {
    if (directoryLength != 0) {
      memcpy(out, base, directoryLength);
      out += directoryLength;
    }
    memcpy(out, path, pathLength + 1);
  }
  return directoryLength + pathLength + 1;
}

}   /* namespace swv */
