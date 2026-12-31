/* polygon_mode.cpp - PolygonMode */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x010073C8  (file offset 0x073C8)  swvPolygonMode_Clone ======================================== */
/* GUESS: name. The PolygonMode's duplicate (JSR-184 1.1, Object3D.duplicate), slot +0x10 of its engine
   vtable 0x010020BC: a new PolygonMode (swv_New_2(0x20), swvPolygonMode_Construct) held on the cleanup
   stack while the Object3D part (swvObject3D_CopyFrom) and the flags word (+0x1c: culling, winding,
   shading and the three lighting flags) are copied; then taken off and returned. Ghidra had given it three
   phantom parameters. Evidence: 0x010073c8 - 0x0100742c (`mov r0, #0x20` / `bl 0x0102cbe0`, `blne
   0x010285fc`, `bl 0x0100f8e8` / `bl 0x0101807c`, `bl 0x01006518`, `ldr r0, [r5, #0x1c]` / `str r0, [r4,
   #0x1c]`, `bl 0x0100f8e8` / `bl 0x0101715c`, `mov r0, r4`). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases, the same. */
Object3D *PolygonMode::clone()
{
  PolygonMode *copy = (PolygonMode *)(operator new(0x20));

  if (copy != NULL)
    new (copy) PolygonMode();
  if (copy != NULL)
    swv::cleanupStack()->push(copy);
  copy->copyFrom(this);
  copy->field_1c = field_1c;
  if (copy != NULL)
    swv::cleanupStack()->pop(copy);
  return copy;
}

/* ==== 0x0100E4B8  (file offset 0x0E4B8)  swvPolygonMode_SetLocalCameraLightingValue ================== */
/* GUESS: name. A routine Ghidra had no function for (only slot 24,
   swvPolygonMode_SetLocalCameraLightingEnable, reaches it, by a tail jump, and Ghidra took it into that
   function's body), written from its disassembly (0x0100e4b8 - 0x0100e4cc): sets the flag 0x200 (GUESS:
   local camera lighting, JSR-184 1.1 PolygonMode.setLocalCameraLightingEnable) of a native PolygonMode's
   +0x1c when enable is not 0, else clears it. Evidence: `movs r2, r1`, `ldr r1, [r0, #0x1c]`, `biceq r1,
   r1, #0x200` / `orrne r1, r1, #0x200`, `str r1, [r0, #0x1c]`, `bx lr` (r0 left the mode: no result). */
void PolygonMode::setLocalCameraLighting(int32 enable)
{
  if (enable == 0)
    field_1c &= ~(uint32)0x200;
  else
    field_1c |= 0x200;
}

/* ==== 0x0100E4D0  (file offset 0x0E4D0)  swvPolygonMode_SetPerspectiveCorrectionValue ================ */
/* GUESS: name. A routine Ghidra had no function for (only slot 25,
   swvPolygonMode_SetPerspectiveCorrectionEnable, reaches it, by a tail jump, and Ghidra took it into that
   function's body), written from its disassembly (0x0100e4d0 - 0x0100e4e4): sets the flag 0x400 (GUESS:
   perspective correction, JSR-184 1.1 PolygonMode.setPerspectiveCorrectionEnable) of a native
   PolygonMode's +0x1c when enable is not 0, else clears it. Evidence: `movs r2, r1`, `ldr r1, [r0,
   #0x1c]`, `biceq r1, r1, #0x400` / `orrne r1, r1, #0x400`, `str r1, [r0, #0x1c]`, `bx lr` (r0 left the
   mode: no result). */
void PolygonMode::setPerspectiveCorrection(int32 enable)
{
  if (enable == 0)
    field_1c &= ~(uint32)0x400;
  else
    field_1c |= 0x400;
}

/* ==== 0x0100E7EC  (file offset 0x0E7EC)  swvPolygonMode_New ========================================== */
/* GUESS: name. The type factory's routine for type 8, the PolygonMode (swvFactoryTable_RegisterTypes
   registers it; swvFactory_New(8) jumps to it): a native PolygonMode, swv_New_2(0x20) (r1 set to 0, which
   swv_New_2 does not read) and, when that is not NULL, its constructor swvPolygonMode_Construct; returns
   it. Ghidra had typed it int. Evidence: 0x0100e7ec - 0x0100e80c (`mov r1, #0` / `mov r0, #0x20` / `bl
   0x0102cbe0`, `movs r4, r0` / `movne r0, r4` / `blne 0x010285fc`, `mov r0, r4`). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,600 cases with the others of its round, the same.
   */
PolygonMode *PolygonMode::create()
{
  PolygonMode *object = (PolygonMode *)(operator new(0x20));

  if (object != NULL)
    new (object) PolygonMode();
  return object;
}

/* ==== 0x0100F6D8  (file offset 0x0F6D8)  swvPolygonMode_Culling ====================================== */
/* GUESS: name. The culling of a native PolygonMode (JSR-184 1.1, PolygonMode.getCulling), from its flags
   word (+0x1c): CULL_BACK (0xa0) when bit 0 is set, else CULL_FRONT (0xa1) when bit 1 is, else CULL_NONE
   (0xa2, the field's 4). Evidence: 0x0100f6d8 - 0x0100f6f4 (`tst r0, #1` / `movne r0, #0xa0` / `bxne
   lr`, `tst r0, #2` / `moveq r0, #0xa2` / `movne r0, #0xa1`). Only swvPolygonMode_GetCulling (slot 18)
   calls it. */
int32 PolygonMode::culling() const
{
  uint32 flags = field_1c;
  int32 culling;

  if ((flags & 1) != 0)
    culling = 0xa0;
  else if ((flags & 2) != 0)
    culling = 0xa1;
  else
    culling = 0xa2;
  return culling;
}

/* ==== 0x010106F8  (file offset 0x106F8)  swvPolygonMode_Shading ====================================== */
/* GUESS: name. The shading of a native PolygonMode (JSR-184 1.1, PolygonMode.getShading), from its flags
   word (+0x1c): SHADE_FLAT (0xa4) when bit 0x20 is set, else SHADE_SMOOTH (0xa5; the field's 0x40).
   Evidence: 0x010106f8 - 0x01010708 (`tst r0, #0x20` / `moveq r0, #0xa5` / `movne r0, #0xa4`). Only
   swvPolygonMode_GetShading (slot 20) calls it. */
int32 PolygonMode::shading() const
{
  int32 shading;

  if ((field_1c & 0x20) != 0)
    shading = 0xa4;
  else
    shading = 0xa5;
  return shading;
}

/* ==== 0x01011980  (file offset 0x11980)  swvPolygonMode_Winding ====================================== */
/* GUESS: name. The winding of a native PolygonMode (JSR-184 1.1, PolygonMode.getWinding), from its flags
   word (+0x1c): WINDING_CCW (0xa8) when bit 0x8 is set, else WINDING_CW (0xa9; the field's 0x10).
   Evidence: 0x01011980 - 0x01011990 (`tst r0, #8` / `moveq r0, #0xa9` / `movne r0, #0xa8`). Only
   swvPolygonMode_GetWinding (slot 22) calls it. */
int32 PolygonMode::winding() const
{
  int32 winding;

  if ((field_1c & 0x8) != 0)
    winding = 0xa8;
  else
    winding = 0xa9;
  return winding;
}

/* ==== 0x01011AA8  (file offset 0x11AA8)  swvPolygonMode_TwoSidedLighting ============================= */
/* GUESS: name. Whether a native PolygonMode has two-sided lighting on (JSR-184 1.1,
   PolygonMode.isTwoSidedLightingEnabled): bit 0x100 of its flags word (+0x1c; the field 0x180 is 0x80
   off, 0x100 on), as 0 or 1. Evidence: 0x01011aa8 - 0x01011ab4 (`ldr r0, [r0, #0x1c]`, `mov r1, #1`,
   `and r0, r1, r0, lsr #8`). Only swvPolygonMode_IsTwoSidedLightingEnabled (slot 26) calls it. */
uint32 PolygonMode::twoSidedLighting() const
{
  return field_1c >> 8 & 1;
}

/* ==== 0x0101E778  (file offset 0x1E778)  swvM3G_ReadPolygonMode ====================================== */
/* M3G file format section 11.20, PolygonMode (ObjectType 8): reads the record into the native PolygonMode
   mode, in the file format's order: the Object3D part (swvM3G_ReadObject3D), the culling (CULL_BACK 0xa0
   .. CULL_NONE 0xa2), shading (SHADE_FLAT 0xa4, SHADE_SMOOTH 0xa5) and winding (WINDING_CCW 0xa8,
   WINDING_CW 0xa9), each read as one of its constants (swvM3G_ReadByteInRange: a byte strictly between its
   bounds, else -1202), then three Booleans (swvM3G_ReadBoolean): twoSidedLightingEnabled
   (swvPolygonMode_SetTwoSidedLightingValue), localCameraLightingEnabled (flag 0x200) and
   perspectiveCorrectionEnabled (flag 0x400) in the flags word +0x1c. Evidence: 0x0101e778 - 0x0101e81c (r0
   and r1 kept for swvM3G_ReadObject3D: Ghidra had dropped them). */
void PolygonMode::read(M3GRecord *stream)
{
  Object3D::read(stream);
  setCulling(stream->readByteInRange(0x9f, 0xa3));
  setShading(stream->readByteInRange(0xa3, 0xa6));
  setWinding(stream->readByteInRange(0xa7, 0xaa));
  setTwoSidedLighting(stream->readBoolean());
  if (stream->readBoolean() != 0)
    field_1c |= 0x200;
  if (stream->readBoolean() != 0)
    field_1c |= 0x400;
}

/* ==== 0x01020C1C  (file offset 0x20C1C)  swvPolygonMode_SetCullingValue ============================== */
/* GUESS: name. Sets a native PolygonMode's culling (JSR-184 1.1, PolygonMode.setCulling): CULL_BACK
   (0xa0) 1, CULL_FRONT (0xa1) 2, CULL_NONE (0xa2) 4 into the field 0x7 (swvPolygonMode_SetFlags, a tail
   jump in the binary: 0x01020c40); any other value is ignored (the callers check it first). Evidence:
   0x01020c1c - 0x01020c40. Called by swvPolygonMode_SetCulling (slot 19) and the M3G reader
   swvM3G_ReadPolygonMode. */
void PolygonMode::setCulling(int32 culling)
{
  uint32 value;

  if (culling == 0xa0)
    value = 1;
  else if (culling == 0xa1)
    value = 2;
  else if (culling == 0xa2)
    value = 4;
  else
    return;
  setFlags(value);
}

/* ==== 0x01021ED8  (file offset 0x21ED8)  swvPolygonMode_SetFlags ===================================== */
/* GUESS: name. Sets a field of a native PolygonMode's flags word (+0x1c): each field the value
   touches, culling 0x7, winding 0x18, shading 0x60, two-sided lighting 0x180 (GUESS), is cleared,
   then the value ORed in. Evidence: 0x01021ed8 - 0x01021f24 (a `tst` / `ldrne` / `bicne` / `strne`
   for each field, then `orr`); the setters swvPolygonMode_SetCullingValue / SetShadingValue /
   SetWindingValue / SetTwoSidedLightingValue tail-jump here (Ghidra had pasted it into them; its
   function was created by ghidra_scripts/SwvPolygonModeSetFlags.java). */
void PolygonMode::setFlags(uint32 value)
{
  uint32 *flags = &field_1c;

  if ((value & 0x7) != 0)
    *flags &= ~0x7u;
  if ((value & 0x18) != 0)
    *flags &= ~0x18u;
  if ((value & 0x60) != 0)
    *flags &= ~0x60u;
  if ((value & 0x180) != 0)
    *flags &= ~0x180u;
  *flags |= value;
}

/* ==== 0x01023108  (file offset 0x23108)  swvPolygonMode_SetShadingValue ============================== */
/* GUESS: name. Sets a native PolygonMode's shading (JSR-184 1.1, PolygonMode.setShading): SHADE_FLAT
   (0xa4) 0x20, SHADE_SMOOTH (0xa5) 0x40 into the field 0x60 (swvPolygonMode_SetFlags, a tail jump:
   0x01023120); any other value is ignored. Evidence: 0x01023108 - 0x01023120. Called by slot 21
   (swvPolygonMode_SetShading) and swvM3G_ReadPolygonMode. */
void PolygonMode::setShading(int32 shading)
{
  uint32 value;

  if (shading == 0xa4)
    value = 0x20;
  else if (shading == 0xa5)
    value = 0x40;
  else
    return;
  setFlags(value);
}

/* ==== 0x01023CE4  (file offset 0x23CE4)  swvPolygonMode_SetWindingValue ============================== */
/* GUESS: name. Sets a native PolygonMode's winding (JSR-184 1.1, PolygonMode.setWinding): WINDING_CCW
   (0xa8) 8, WINDING_CW (0xa9) 0x10 into the field 0x18 (swvPolygonMode_SetFlags, a tail jump:
   0x01023cfc); any other value is ignored. Evidence: 0x01023ce4 - 0x01023cfc. Called by slot 23
   (swvPolygonMode_SetWinding) and swvM3G_ReadPolygonMode. */
void PolygonMode::setWinding(int32 winding)
{
  uint32 value;

  if (winding == 0xa8)
    value = 8;
  else if (winding == 0xa9)
    value = 0x10;
  else
    return;
  setFlags(value);
}

/* ==== 0x01023FB4  (file offset 0x23FB4)  swvPolygonMode_SetTwoSidedLightingValue ===================== */
/* GUESS: name. Sets a native PolygonMode's field 0x180 (GUESS: two-sided lighting; it is what slot 27,
   swvPolygonMode_SetTwoSidedLightingEnable, sets, and the fourth value of the M3G record
   swvM3G_ReadPolygonMode reads, twoSidedLightingEnabled in M3G file format 11.20): 0x80 when enable is 0,
   else 0x100 (swvPolygonMode_SetFlags, a tail jump: 0x01023fc0). Evidence: 0x01023fb4 - 0x01023fc0 (`cmp
   r1, #0` / `moveq r1, #0x80` / `movne r1, #0x100`). Called by slot 27
   (swvPolygonMode_SetTwoSidedLightingEnable) and swvM3G_ReadPolygonMode. */
void PolygonMode::setTwoSidedLighting(int32 enable)
{
  uint32 value;

  if (enable == 0)
    value = 0x80;
  else
    value = 0x100;
  setFlags(value);
}

/* ==== 0x01026150  (file offset 0x26150)  swvPolygonMode_GetType ====================================== */
/* A routine Ghidra has no function for, reached only through the this-adjusting thunk at 0x010020EC (`sub
   r0, r0, #4` / `b`), slot +0x4 of the PolygonMode's second engine vtable 0x010020C4 (the object's +4; its
   first, 0x010020BC: the destructor swvPolygonMode_Destroy, slot +0x4 swvM3G_ReadPolygonMode; the tables
   stored by swvPolygonMode_Construct); written from its disassembly (0x01026150 - 0x01026154). GUESS:
   name. The PolygonMode's getType: returns 8 (SWVT_POLYGONMODE, SwerveObjectType; the M3G ObjectType of
   the class, M3G file format section 12). object is not read. Evidence: `mov r0, #0x8` / `bx lr`. */
int32 PolygonMode::getType() const
{
  return SWVT_POLYGONMODE;
}

/* ==== 0x010285FC  (file offset 0x285FC)  swvPolygonMode_Construct ==================================== */
/* GUESS: name. The PolygonMode constructor (swv_types.h, PolygonMode): the Object3D part
   (swvObject3D_Construct), the tables 0x010020BC at +0 and 8 bytes on at +4, the flags word (+0x1c) 0xc9:
   CULL_BACK 1, WINDING_CCW 8, SHADE_SMOOTH 0x40, two-sided lighting off 0x80, local camera lighting and
   perspective correction off: JSR-184 1.1, PolygonMode()'s defaults. Evidence: 0x010285fc - 0x01028628
   (`mov r4, r0` / `bl 0x01027c34`, the literal 0x0102862c, `mov r0, #0xc9` / `str r0, [r4, #0x1c]`, `mov
   r0, r4`). Returns the object (r0; the callers do not read it). Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
PolygonMode::PolygonMode()
{
  field_1c = 0xc9;
}

/* ==== 0x0102A23C  (file offset 0x2A23C)  swvPolygonMode_Destroy ====================================== */
/* GUESS: name. A routine Ghidra has no function for, and which swv21brew.c lacked until now
   (CreateHandWrittenFunctions.java makes it), slot +0x0 of the engine vtable 0x010020BC: the PolygonMode's
   destructor (JSR-184 1.1, PolygonMode; its tables stored by swvPolygonMode_Construct). Its two tables
   stored again (0x010020BC at +0, 8 bytes on at +4), then the Object3D destructor (swvObject3D_Destroy,
   deleting 0: the user parameters, the animation tracks, the root tables) and, when deleting is set, the
   object freed (helper_free's second entry, 0x0102990c; a tail jump at 0x0102a274). Evidence: 0x0102a23c -
   0x0102a278 (`str r0, [r4]` / `add r0, r0, #8` / `str r0, [r4, #4]`, `mov r1, #0` / `bl 0x01029a54`, `cmp
   r5, #0` / `movne r0, r4` / `bne 0x0102990c`; the literal 0x0102a27c). Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases with the other nine, the same. */
PolygonMode::~PolygonMode()
{
}

/* ==== 0x01037FA0  (file offset 0x37FA0)  swvPolygonMode_GetCulling =================================== */
/* ISwerveObject slot 18 (+0x48) of PolygonMode (JSR-184 1.1, PolygonMode.getCulling; kh_types.h
   SwervePolygonModeVtbl): *pCulling = swvPolygonMode_Culling of the native object (po->pNative, +4,
   less 4). Evidence: 0x01037fa0 - 0x01037fbc (`ldr r0, [r0, #4]` / `subne r0, r0, #4`, `bl 0x0100f6d8`,
   `str r0, [r4]`). */
void api::PolygonMode_GetCulling(ISwerveObject *po, int32 *pCulling)
{
  PolygonMode *mode = static_cast<PolygonMode *>((RootInterface *)po->pNative);
  *pCulling = mode->culling();
}

/* ==== 0x01037FC0  (file offset 0x37FC0)  swvPolygonMode_GetShading =================================== */
/* ISwerveObject slot 20 (+0x50) of PolygonMode (JSR-184 1.1, PolygonMode.getShading; kh_types.h
   SwervePolygonModeVtbl): *pShading = swvPolygonMode_Shading of the native object (po->pNative, +4,
   less 4). Evidence: 0x01037fc0 - 0x01037fdc (`ldr r0, [r0, #4]` / `subne r0, r0, #4`, `bl 0x010106f8`,
   `str r0, [r4]`). */
void api::PolygonMode_GetShading(ISwerveObject *po, int32 *pShading)
{
  PolygonMode *mode = static_cast<PolygonMode *>((RootInterface *)po->pNative);
  *pShading = mode->shading();
}

/* ==== 0x01037FE0  (file offset 0x37FE0)  swvPolygonMode_GetWinding =================================== */
/* ISwerveObject slot 22 (+0x58) of PolygonMode (JSR-184 1.1, PolygonMode.getWinding; kh_types.h
   SwervePolygonModeVtbl): *pWinding = swvPolygonMode_Winding of the native object (po->pNative, +4,
   less 4). Evidence: 0x01037fe0 - 0x01037ffc (`ldr r0, [r0, #4]` / `subne r0, r0, #4`, `bl 0x01011980`,
   `str r0, [r4]`). */
void api::PolygonMode_GetWinding(ISwerveObject *po, int32 *pWinding)
{
  PolygonMode *mode = static_cast<PolygonMode *>((RootInterface *)po->pNative);
  *pWinding = mode->winding();
}

/* ==== 0x010380B0  (file offset 0x380B0)  swvPolygonMode_IsTwoSidedLightingEnabled ==================== */
/* ISwerveObject slot 26 (+0x68) of PolygonMode (JSR-184 1.1, PolygonMode.isTwoSidedLightingEnabled;
   kh_types.h SwervePolygonModeVtbl): *pEnabled (a byte) = swvPolygonMode_TwoSidedLighting of the native
   object (po->pNative, +4, less 4). Evidence: 0x010380b0 - 0x010380cc (`ldr r0, [r0, #4]` / `subne r0,
   r0, #4`, `bl 0x01011aa8`, `strb r0, [r4]`). */
void api::PolygonMode_IsTwoSidedLightingEnabled(ISwerveObject *po, uint8 *pEnabled)
{
  PolygonMode *mode = static_cast<PolygonMode *>((RootInterface *)po->pNative);
  *pEnabled = (uint8)mode->twoSidedLighting();
}

/* ==== 0x010380D0  (file offset 0x380D0)  swvPolygonMode_SetCulling =================================== */
/* ISwerveObject slot 19 (+0x4c) of PolygonMode (JSR-184 1.1, PolygonMode.setCulling; kh_types.h
   SwervePolygonModeVtbl): in an error frame, error -1301 (IllegalArgumentException; swv_Throw, which
   does not return) unless 0xa0 <= culling <= 0xa2 (CULL_BACK, CULL_FRONT, CULL_NONE), then
   swvPolygonMode_SetCullingValue on the native object (po->pNative, +4, less 4); returns 0, or on an
   error its result code (swv_ErrorToResult). Evidence: 0x010380d0 - 0x01038140 (`sub r0, r4, #0xa0` /
   `cmp r0, #2` / `blhi 0x0102f7e0`, `bl 0x01020c1c` with r0 the native object and r1 culling, r5 the
   result). */
int32 api::PolygonMode_SetCulling(ISwerveObject *po, int32 culling)
{
  int32 result = 0;
  int32 error;
  ErrorFrame frame;
  PolygonMode *mode;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    mode = static_cast<PolygonMode *>((RootInterface *)po->pNative);
    if ((uint32)culling - 0xa0 > 2)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    mode->setCulling(culling);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01038148  (file offset 0x38148)  swvPolygonMode_SetLocalCameraLightingEnable ================= */
/* ISwerveObject slot 24 (+0x60) of PolygonMode (JSR-184 1.1, PolygonMode.setLocalCameraLightingEnable;
   kh_types.h SwervePolygonModeVtbl): swvPolygonMode_SetLocalCameraLightingValue on the native object
   (po->pNative, +4, less 4) with enable made 0 or 1, a tail jump in the binary (it sets the flag 0x200 of
   the native object's +0x1c when enable is not 0, else clears it). Evidence: 0x01038148 - 0x0103815c
   (`ldr r0, [r0, #4]` / `subne r0, r0, #4`, `cmp r1, #0` / `movne r1, #1`, `b 0x0100e4b8`; Ghidra had
   pasted the setter in). */
void api::PolygonMode_SetLocalCameraLightingEnable(ISwerveObject *po, int32 enable)
{
  PolygonMode *mode = static_cast<PolygonMode *>((RootInterface *)po->pNative);
  mode->setLocalCameraLighting(enable != 0);
}

/* ==== 0x01038160  (file offset 0x38160)  swvPolygonMode_SetPerspectiveCorrectionEnable =============== */
/* ISwerveObject slot 25 (+0x64) of PolygonMode (JSR-184 1.1, PolygonMode.setPerspectiveCorrectionEnable;
   kh_types.h SwervePolygonModeVtbl): swvPolygonMode_SetPerspectiveCorrectionValue on the native object
   (po->pNative, +4, less 4) with enable made 0 or 1, a tail jump in the binary (it sets the flag 0x400 of
   the native object's +0x1c when enable is not 0, else clears it). Evidence: 0x01038160 - 0x01038174
   (`ldr r0, [r0, #4]` / `subne r0, r0, #4`, `cmp r1, #0` / `movne r1, #1`, `b 0x0100e4d0`; Ghidra had
   pasted the setter in). */
void api::PolygonMode_SetPerspectiveCorrectionEnable(ISwerveObject *po, int32 enable)
{
  PolygonMode *mode = static_cast<PolygonMode *>((RootInterface *)po->pNative);
  mode->setPerspectiveCorrection(enable != 0);
}

/* ==== 0x01038178  (file offset 0x38178)  swvPolygonMode_SetShading =================================== */
/* ISwerveObject slot 21 (+0x54) of PolygonMode (JSR-184 1.1, PolygonMode.setShading; kh_types.h
   SwervePolygonModeVtbl): in an error frame, error -1301 (IllegalArgumentException; swv_Throw, which
   does not return) unless the value is SHADE_FLAT (0xa4) or SHADE_SMOOTH (0xa5), then
   swvPolygonMode_SetShadingValue on the native object (po->pNative, +4, less 4); returns 0, or on an
   error its result code (swv_ErrorToResult). Evidence: 0x01038178 - 0x010381e8 (`sub r0, r4, #0xa4` /
   `cmp r0, #1` / `blhi`, `bl 0x01023108`, r5 the result). */
int32 api::PolygonMode_SetShading(ISwerveObject *po, int32 shading)
{
  int32 result = 0;
  int32 error;
  ErrorFrame frame;
  PolygonMode *mode;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    mode = static_cast<PolygonMode *>((RootInterface *)po->pNative);
    if ((uint32)shading - 0xa4 > 1)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    mode->setShading(shading);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x010381F0  (file offset 0x381F0)  swvPolygonMode_SetTwoSidedLightingEnable ==================== */
/* ISwerveObject slot 27 (+0x6c) of PolygonMode (JSR-184 1.1, PolygonMode.setTwoSidedLightingEnable;
   kh_types.h SwervePolygonModeVtbl): swvPolygonMode_SetTwoSidedLightingValue on the native object
   (po->pNative, +4, less 4) with enable made 0 or 1, a tail jump in the binary. Evidence: 0x010381f0 -
   0x01038204 (`ldr r0, [r0, #4]` / `subne r0, r0, #4`, `cmp r1, #0` / `movne r1, #1`, `b 0x01023fb4`;
   Ghidra had pasted the setter in). */
void api::PolygonMode_SetTwoSidedLightingEnable(ISwerveObject *po, int32 enable)
{
  PolygonMode *mode = static_cast<PolygonMode *>((RootInterface *)po->pNative);
  mode->setTwoSidedLighting(enable != 0);
}

/* ==== 0x01038208  (file offset 0x38208)  swvPolygonMode_SetWinding =================================== */
/* ISwerveObject slot 23 (+0x5c) of PolygonMode (JSR-184 1.1, PolygonMode.setWinding; kh_types.h
   SwervePolygonModeVtbl): in an error frame, error -1301 (IllegalArgumentException; swv_Throw, which
   does not return) unless the value is WINDING_CCW (0xa8) or WINDING_CW (0xa9), then
   swvPolygonMode_SetWindingValue on the native object (po->pNative, +4, less 4); returns 0, or on an
   error its result code (swv_ErrorToResult). Evidence: 0x01038208 - 0x01038278 (`sub r0, r4, #0xa8` /
   `cmp r0, #1` / `blhi`, `bl 0x01023ce4`, r5 the result). */
int32 api::PolygonMode_SetWinding(ISwerveObject *po, int32 winding)
{
  int32 result = 0;
  int32 error;
  ErrorFrame frame;
  PolygonMode *mode;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    mode = static_cast<PolygonMode *>((RootInterface *)po->pNative);
    if ((uint32)winding - 0xa8 > 1)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    mode->setWinding(winding);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

}   /* namespace swv */
