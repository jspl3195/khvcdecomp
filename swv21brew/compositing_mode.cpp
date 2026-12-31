/* compositing_mode.cpp - CompositingMode */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x010076E0  (file offset 0x076E0)  swvCompositingMode_Clone ==================================== */
/* GUESS: name. The CompositingMode's duplicate (JSR-184 1.1, Object3D.duplicate), slot +0x10 of its engine
   vtable 0x010022EC: a new CompositingMode (swv_New_2(0x3c), swvCompositingMode_Construct) held on the
   cleanup stack while the Object3D part (swvObject3D_CopyFrom) and its words are copied: the colour and
   alpha write enables (+0x1c, +0x20), the depth test and depth write enables (+0x24, +0x28), the blending
   (+0x2c), the alpha threshold (+0x30) and the depth offset factor and units (+0x34, +0x38; floats as
   uint32 bits); then taken off and returned. Ghidra had given it three phantom parameters. Evidence:
   0x010076e0 - 0x0100777c (`mov r0, #0x3c` / `bl 0x0102cbe0`, `blne 0x01028b58`, `bl 0x0100f8e8` / `bl
   0x0101807c`, `bl 0x01006518`, the eight word copies +0x1c .. +0x38, `bl 0x0100f8e8` / `bl 0x0101715c`,
   `mov r0, r4`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases,
   the same. */
Object3D *CompositingMode::clone()
{
  CompositingMode *copy = (CompositingMode *)(operator new(0x3c));

  if (copy != NULL)
    new (copy) CompositingMode();
  if (copy != NULL)
    swv::cleanupStack()->push(copy);
  copy->copyFrom(this);
  copy->colorWrite = colorWrite;
  copy->alphaWrite = alphaWrite;
  copy->depthTest = depthTest;
  copy->depthWrite = depthWrite;
  copy->blending = blending;
  copy->alphaThreshold = alphaThreshold;
  copy->depthOffsetFactor = depthOffsetFactor;
  copy->depthOffsetUnits = depthOffsetUnits;
  if (copy != NULL)
    swv::cleanupStack()->pop(copy);
  return copy;
}

/* ==== 0x0100E990  (file offset 0x0E990)  swvCompositingMode_New ====================================== */
/* GUESS: name. The type factory's routine for type 6, the CompositingMode (swvFactoryTable_RegisterTypes
   registers it; swvFactory_New(6) jumps to it): a native CompositingMode, swv_New_2(0x3c) (r1 set to 0,
   which swv_New_2 does not read) and, when that is not NULL, its constructor swvCompositingMode_Construct;
   returns it. Ghidra had typed it int. Evidence: 0x0100e990 - 0x0100e9b0 (`mov r1, #0` / `mov r0, #0x3c` /
   `bl 0x0102cbe0`, `movs r4, r0` / `movne r0, r4` / `blne 0x01028b58`, `mov r0, r4`). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,600 cases with the others of its round, the same.
   */
CompositingMode *CompositingMode::create()
{
  CompositingMode *object = (CompositingMode *)(operator new(0x3c));

  if (object != NULL)
    new (object) CompositingMode();
  return object;
}

/* ==== 0x0101F024  (file offset 0x1F024)  swvM3G_ReadCompositingMode ================================== */
/* GUESS: name. M3G file format section 11.6, CompositingMode (ObjectType 6): reads the record into the
   native CompositingMode mode, in the spec's order: the Object3D part (swvM3G_ReadObject3D), the Booleans
   (swvM3G_ReadBoolean) depthTestEnabled (+0x24), depthWriteEnabled (+0x28), colorWriteEnabled (+0x1c) and
   alphaWriteEnabled (+0x20), the blending (+0x2c: ALPHA 0x40 .. REPLACE 0x44, swvM3G_ReadByteInRange: a
   byte strictly between its bounds, else -1202, the file is bad), the alphaThreshold (+0x30: the Byte,
   swvM3G_ReadByte, as a float divided by 255, so 0xff is 1.0; swv_fflt, swv_fdiv), depthOffsetFactor
   (+0x34) and depthOffsetUnits (+0x38) (Float32s, swvM3G_ReadFloat32). The class's M3G reader: slot +0x4
   of its engine vtable 0x010022EC (constructor swvCompositingMode_Construct, made by
   swvCompositingMode_New through the factory swvFactory_New), called by swvM3GReader_ReadObject for each
   record of the type. A routine Ghidra has no function for, reached only through that vtable, written from
   its disassembly (0x0101f024 - 0x0101f0a8). Evidence: `mov r2, #0x45` / `mov r1, #0x3f` / `bl
   0x010196cc`; `bl 0x01019640` / `bl 0x0103f500` / `ldr r1, [pc, #0x20]` (0x437f0000, 255.0, at
   0x0101f0ac) / `bl 0x0103f250`. */
void CompositingMode::read(M3GRecord *stream)
{
  Object3D::read(stream);
  depthTest = stream->readBoolean();
  depthWrite = stream->readBoolean();
  colorWrite = stream->readBoolean();
  alphaWrite = stream->readBoolean();
  blending = stream->readByteInRange(0x3f, 0x45);
  alphaThreshold = ((float)(int32)(stream->readByte()) / 255.0f);
  depthOffsetFactor = stream->readFloat32();
  depthOffsetUnits = stream->readFloat32();
}

/* ==== 0x01026180  (file offset 0x26180)  swvCompositingMode_GetType ================================== */
/* A routine Ghidra has no function for, reached only through the this-adjusting thunk at 0x0100231C (`sub
   r0, r0, #4` / `b`), slot +0x4 of the CompositingMode's second engine vtable 0x010022F4 (the object's +4;
   its first, 0x010022EC: the destructor swvCompositingMode_Destroy, slot +0x4 swvM3G_ReadCompositingMode;
   the tables stored by swvCompositingMode_Construct); written from its disassembly (0x01026180 -
   0x01026184). GUESS: name. The CompositingMode's getType: returns 6 (SWVT_COMPOSITINGMODE,
   SwerveObjectType; the M3G ObjectType of the class, M3G file format section 12). object is not read.
   Evidence: `mov r0, #0x6` / `bx lr`. */
int32 CompositingMode::getType() const
{
  return SWVT_COMPOSITINGMODE;
}

/* ==== 0x01028B58  (file offset 0x28B58)  swvCompositingMode_Construct ================================ */
/* GUESS: name. The CompositingMode constructor (swv_types.h, CompositingMode): the Object3D part
   (swvObject3D_Construct), the tables 0x010022EC at +0 and 8 bytes on at +4; then JSR-184 1.1,
   CompositingMode()'s defaults: colour and alpha write, depth test and depth write enabled (+0x1c .. +0x28
   1), the blending (+0x2c) REPLACE 0x44, the alpha threshold and the depth offset factor and units (+0x30
   .. +0x38) 0.0. Evidence: 0x01028b58 - 0x01028ba8 (`mov r4, r0` / `bl 0x01027c34`, the literal
   0x01028bac, four stores of 1, `mov r0, #0x44` / `str r0, [r4, #0x2c]`, three stores of 0, `mov r0, r4`).
   Returns the object (r0; the callers do not read it). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
CompositingMode::CompositingMode()
{
  colorWrite = 1;
  alphaWrite = 1;
  depthTest = 1;
  depthWrite = 1;
  blending = 0x44;
  alphaThreshold = 0;
  depthOffsetFactor = 0;
  depthOffsetUnits = 0;
}

/* ==== 0x0102AA04  (file offset 0x2AA04)  swvCompositingMode_Destroy ================================== */
/* GUESS: name. A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), slot +0x0
   of the CompositingMode's first engine vtable, 0x010022EC (and, through the thunk at 0x01002314, of its
   second, 0x010022F4): the CompositingMode's destructor (its tables stored by
   swvCompositingMode_Construct). Its two tables stored again (0x010022EC at +0, 8 bytes on at +4); it
   holds no objects, so then the Object3D part (swvObject3D_Destroy, deleting 0) and, when deleting is set,
   the mode freed (helper_free's second entry, 0x0102990c; a tail jump at 0x0102aa3c). Evidence: 0x0102aa04
   - 0x0102aa40 (`str r0, [r4]` / `add r0, r0, #8` / `str r0, [r4, #4]`, `bl 0x01029a54` with r1 0, `cmp
   r5, #0` / `bne 0x0102990c`; the literal 0x0102aa44). Verified against the binary under emulation
   (unicorn, callees stubbed): 4,000 cases with the other eleven, the same. */
CompositingMode::~CompositingMode()
{
}

/* ==== 0x0102E4AC  (file offset 0x2E4AC)  swvCompositingMode_GetAlphaThreshold ======================== */
/* JSR-184 1.1, CompositingMode.getAlphaThreshold: ISwerveObject slot 18 (+0x48) of CompositingMode
   (kh_types.h SwerveCompositingModeVtbl): *pThreshold = the native object's (po->pNative, less 4 when
   not NULL) alpha threshold (a float, 0.0 .. 1.0), its bits (+0x30). No error frame: it cannot fail. r0
   is left the value, not a result code, hence void. Evidence: 0x0102e4ac - 0x0102e4c0 (`ldr r0, [r0,
   #4]` / `subne r0, r0, #4`, `ldr r0, [r0, #0x30]` / `str r0, [r1]`). */
void api::CompositingMode_GetAlphaThreshold(ISwerveObject *po, uint32 *pThreshold)
{
  const CompositingMode *mode = static_cast<CompositingMode *>((RootInterface *)po->pNative);
  *pThreshold = Math::floatBits(mode->alphaThreshold);
}

/* ==== 0x0102E4C4  (file offset 0x2E4C4)  swvCompositingMode_GetBlending ============================== */
/* JSR-184 1.1, CompositingMode.getBlending: ISwerveObject slot 20 (+0x50) of CompositingMode
   (kh_types.h SwerveCompositingModeVtbl): *pMode = the native object's (po->pNative, less 4 when not
   NULL) blending mode (+0x2c: ALPHA 0x40, ALPHA_ADD 0x41, MODULATE 0x42, MODULATE_X2 0x43, REPLACE
   0x44). No error frame; r0 is left the mode, hence void. Evidence: 0x0102e4c4 - 0x0102e4d8 (`ldr r0,
   [r0, #0x2c]` / `str r0, [r1]`). */
void api::CompositingMode_GetBlending(ISwerveObject *po, int32 *pMode)
{
  const CompositingMode *mode = static_cast<CompositingMode *>((RootInterface *)po->pNative);
  *pMode = mode->blending;
}

/* ==== 0x0102E4DC  (file offset 0x2E4DC)  swvCompositingMode_GetDepthOffsetFactor ===================== */
/* JSR-184 1.1, CompositingMode.getDepthOffsetFactor: ISwerveObject slot 30 (+0x78) of CompositingMode
   (kh_types.h SwerveCompositingModeVtbl): *pFactor = the native object's (po->pNative, less 4 when not
   NULL) depth offset factor (a float), its bits (+0x34). No error frame: it cannot fail. r0 is left the
   value, not a result code, hence void. Evidence: 0x0102e4dc - 0x0102e4f0 (`ldr r0, [r0, #4]` / `subne
   r0, r0, #4`, `ldr r0, [r0, #0x34]` / `str r0, [r1]`). */
void api::CompositingMode_GetDepthOffsetFactor(ISwerveObject *po, uint32 *pFactor)
{
  const CompositingMode *mode = static_cast<CompositingMode *>((RootInterface *)po->pNative);
  *pFactor = Math::floatBits(mode->depthOffsetFactor);
}

/* ==== 0x0102E4F4  (file offset 0x2E4F4)  swvCompositingMode_GetDepthOffsetUnits ====================== */
/* JSR-184 1.1, CompositingMode.getDepthOffsetUnits: ISwerveObject slot 31 (+0x7c) of CompositingMode
   (kh_types.h SwerveCompositingModeVtbl): *pUnits = the native object's (po->pNative, less 4 when not
   NULL) depth offset units (a float), its bits (+0x38). No error frame: it cannot fail. r0 is left the
   value, not a result code, hence void. Evidence: 0x0102e4f4 - 0x0102e508 (`ldr r0, [r0, #4]` / `subne
   r0, r0, #4`, `ldr r0, [r0, #0x38]` / `str r0, [r1]`). */
void api::CompositingMode_GetDepthOffsetUnits(ISwerveObject *po, uint32 *pUnits)
{
  const CompositingMode *mode = static_cast<CompositingMode *>((RootInterface *)po->pNative);
  *pUnits = Math::floatBits(mode->depthOffsetUnits);
}

/* ==== 0x0102E60C  (file offset 0x2E60C)  swvCompositingMode_IsAlphaWriteEnabled ====================== */
/* JSR-184 1.1, CompositingMode.isAlphaWriteEnabled: ISwerveObject slot 24 (+0x60) of CompositingMode
   (kh_types.h SwerveCompositingModeVtbl): *pEnabled = the low byte of the native object's (po->pNative,
   less 4 when not NULL) alpha write enable (+0x20, 0 or 1). No error frame; r0 is left the word, hence
   void. Evidence: 0x0102e60c - 0x0102e620 (`ldr r0, [r0, #0x20]` / `strb r0, [r1]`). */
void api::CompositingMode_IsAlphaWriteEnabled(ISwerveObject *po, uint8 *pEnabled)
{
  const CompositingMode *mode = static_cast<CompositingMode *>((RootInterface *)po->pNative);
  *pEnabled = (uint8)mode->alphaWrite;
}

/* ==== 0x0102E624  (file offset 0x2E624)  swvCompositingMode_IsColorWriteEnabled ====================== */
/* JSR-184 1.1, CompositingMode.isColorWriteEnabled: ISwerveObject slot 22 (+0x58) of CompositingMode
   (kh_types.h SwerveCompositingModeVtbl): *pEnabled = the low byte of the native object's (po->pNative,
   less 4 when not NULL) colour write enable (+0x1c, 0 or 1). No error frame; r0 is left the word, hence
   void. Evidence: 0x0102e624 - 0x0102e638 (`ldr r0, [r0, #0x1c]` / `strb r0, [r1]`). */
void api::CompositingMode_IsColorWriteEnabled(ISwerveObject *po, uint8 *pEnabled)
{
  const CompositingMode *mode = static_cast<CompositingMode *>((RootInterface *)po->pNative);
  *pEnabled = (uint8)mode->colorWrite;
}

/* ==== 0x0102E63C  (file offset 0x2E63C)  swvCompositingMode_IsDepthTestEnabled ======================= */
/* JSR-184 1.1, CompositingMode.isDepthTestEnabled: ISwerveObject slot 28 (+0x70) of CompositingMode
   (kh_types.h SwerveCompositingModeVtbl): *pEnabled = the low byte of the native object's (po->pNative,
   less 4 when not NULL) depth test enable (+0x24, 0 or 1). No error frame; r0 is left the word, hence
   void. Evidence: 0x0102e63c - 0x0102e650 (`ldr r0, [r0, #0x24]` / `strb r0, [r1]`). */
void api::CompositingMode_IsDepthTestEnabled(ISwerveObject *po, uint8 *pEnabled)
{
  const CompositingMode *mode = static_cast<CompositingMode *>((RootInterface *)po->pNative);
  *pEnabled = (uint8)mode->depthTest;
}

/* ==== 0x0102E654  (file offset 0x2E654)  swvCompositingMode_IsDepthWriteEnabled ====================== */
/* JSR-184 1.1, CompositingMode.isDepthWriteEnabled: ISwerveObject slot 26 (+0x68) of CompositingMode
   (kh_types.h SwerveCompositingModeVtbl): *pEnabled = the low byte of the native object's (po->pNative,
   less 4 when not NULL) depth write enable (+0x28, 0 or 1). No error frame; r0 is left the word, hence
   void. Evidence: 0x0102e654 - 0x0102e668 (`ldr r0, [r0, #0x28]` / `strb r0, [r1]`). */
void api::CompositingMode_IsDepthWriteEnabled(ISwerveObject *po, uint8 *pEnabled)
{
  const CompositingMode *mode = static_cast<CompositingMode *>((RootInterface *)po->pNative);
  *pEnabled = (uint8)mode->depthWrite;
}

/* ==== 0x0102E66C  (file offset 0x2E66C)  swvCompositingMode_SetAlphaThreshold ======================== */
/* JSR-184 1.1, CompositingMode.setAlphaThreshold: ISwerveObject slot 19 (+0x4c) of CompositingMode
   (kh_types.h SwerveCompositingModeVtbl): in an error frame, threshold checked by swv_CheckFloat (-1001
   for a NaN, an infinity or a denormal), then error -1301 (IllegalArgumentException, as the spec says)
   when it is below 0.0 (swv_fcmp_c of 0.0 and it, `bhi`) or, 1.0 checked only then, above 1.0
   (swv_fcmp_b of 1.0 and it, not `bhs`); 0.0 and 1.0 go through swv_CheckFloat too, as the binary does.
   Else the native object's (po->pNative, less 4 when not NULL) +0x30 = threshold; returns 0, or on an
   error its result code (swv_ErrorToResult). Evidence: 0x0102e66c - 0x0102e700 (the frame at sp, `bl
   0x0102ed04` on r4, on 0, `bl 0x0103f59c` / `bhi`, `mov r0, #0x3f800000` / `bl 0x0102ed04` / `bl
   0x0103f534` / `bhs`, `ldr r0` -1301 / `bl 0x0102f7e0`, `str r4, [r6, #0x30]`). */
int32 api::CompositingMode_SetAlphaThreshold(ISwerveObject *po, float threshold)
{
  int32 result = 0;
  int32 error;
  CompositingMode *mode;
  float zero;
  float one;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    mode = static_cast<CompositingMode *>((RootInterface *)po->pNative);
    threshold = swv::checkFloat(threshold);
    zero = swv::checkFloat(0.0f);
    if ((zero > threshold) ||
        (one = swv::checkFloat(1.0f), !(one >= threshold))) swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    mode->alphaThreshold = threshold;
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0102E708  (file offset 0x2E708)  swvCompositingMode_SetAlphaWriteEnable ====================== */
/* JSR-184 1.1, CompositingMode.setAlphaWriteEnable: ISwerveObject slot 25 (+0x64) of CompositingMode
   (kh_types.h SwerveCompositingModeVtbl): the native object's (po->pNative, less 4 when not NULL) alpha
   write enable (+0x20) = 1 when enable is not 0, else 0. No error frame. r0 is left the native object,
   hence void. Evidence: 0x0102e708 - 0x0102e720 (`cmp r1, #0` / `movne r1, #1`, `str r1, [r0, #0x20]`). */
void api::CompositingMode_SetAlphaWriteEnable(ISwerveObject *po, int32 enable)
{
  CompositingMode *mode = static_cast<CompositingMode *>((RootInterface *)po->pNative);
  mode->alphaWrite = enable != 0;
}

/* ==== 0x0102E724  (file offset 0x2E724)  swvCompositingMode_SetBlending ============================== */
/* JSR-184 1.1, CompositingMode.setBlending: ISwerveObject slot 21 (+0x54) of CompositingMode
   (kh_types.h SwerveCompositingModeVtbl): in an error frame, error -1301 (IllegalArgumentException, as
   the spec says) when mode is not ALPHA 0x40 .. REPLACE 0x44, else the native object's (po->pNative,
   less 4 when not NULL) +0x2c = mode; returns 0, or on an error its result code (swv_ErrorToResult).
   Evidence: 0x0102e724 - 0x0102e78c (the frame at sp, `sub r0, r4, #0x40` / `cmp r0, #4` / `ldrhi` /
   `blhi 0x0102f7e0`, `str r4, [r6, #0x2c]`). */
int32 api::CompositingMode_SetBlending(ISwerveObject *po, int32 blending)
{
  int32 result = 0;
  int32 error;
  CompositingMode *mode;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    mode = static_cast<CompositingMode *>((RootInterface *)po->pNative);
    if ((uint32)(blending - 0x40) > 4)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    mode->blending = blending;
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0102E794  (file offset 0x2E794)  swvCompositingMode_SetColorWriteEnable ====================== */
/* JSR-184 1.1, CompositingMode.setColorWriteEnable: ISwerveObject slot 23 (+0x5c) of CompositingMode
   (kh_types.h SwerveCompositingModeVtbl): the native object's (po->pNative, less 4 when not NULL)
   colour write enable (+0x1c) = 1 when enable is not 0, else 0. No error frame. r0 is left the native
   object, hence void. Evidence: 0x0102e794 - 0x0102e7ac (`cmp r1, #0` / `movne r1, #1`, `str r1, [r0,
   #0x1c]`). */
void api::CompositingMode_SetColorWriteEnable(ISwerveObject *po, int32 enable)
{
  CompositingMode *mode = static_cast<CompositingMode *>((RootInterface *)po->pNative);
  mode->colorWrite = enable != 0;
}

/* ==== 0x0102E7B0  (file offset 0x2E7B0)  swvCompositingMode_SetDepthOffset =========================== */
/* JSR-184 1.1, CompositingMode.setDepthOffset: ISwerveObject slot 32 (+0x80) of CompositingMode
   (kh_types.h SwerveCompositingModeVtbl): in an error frame, factor and units checked by swv_CheckFloat
   (-1001 for a NaN, an infinity or a denormal; the spec has no exception here, the engine is stricter),
   then the native object's (po->pNative, less 4 when not NULL) +0x34 = factor and +0x38 = units;
   returns 0, or on an error its result code (swv_ErrorToResult). Evidence: 0x0102e7b0 - 0x0102e824 (the
   frame at sp + 4, `bl 0x0102ed04` twice, `str r6, [r4, #0x34]!` / `str r0, [r4, #4]`). */
int32 api::CompositingMode_SetDepthOffset(ISwerveObject *po, float factor, float units)
{
  int32 result = 0;
  int32 error;
  CompositingMode *mode;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    mode = static_cast<CompositingMode *>((RootInterface *)po->pNative);
    factor = swv::checkFloat(factor);
    units = swv::checkFloat(units);
    mode->depthOffsetFactor = factor;
    mode->depthOffsetUnits = units;
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0102E828  (file offset 0x2E828)  swvCompositingMode_SetDepthTestEnable ======================= */
/* JSR-184 1.1, CompositingMode.setDepthTestEnable: ISwerveObject slot 29 (+0x74) of CompositingMode
   (kh_types.h SwerveCompositingModeVtbl): the native object's (po->pNative, less 4 when not NULL) depth
   test enable (+0x24) = 1 when enable is not 0, else 0. No error frame. r0 is left the native object,
   hence void. Evidence: 0x0102e828 - 0x0102e840 (`cmp r1, #0` / `movne r1, #1`, `str r1, [r0, #0x24]`). */
void api::CompositingMode_SetDepthTestEnable(ISwerveObject *po, int32 enable)
{
  CompositingMode *mode = static_cast<CompositingMode *>((RootInterface *)po->pNative);
  mode->depthTest = enable != 0;
}

/* ==== 0x0102E844  (file offset 0x2E844)  swvCompositingMode_SetDepthWriteEnable ====================== */
/* JSR-184 1.1, CompositingMode.setDepthWriteEnable: ISwerveObject slot 27 (+0x6c) of CompositingMode
   (kh_types.h SwerveCompositingModeVtbl): the native object's (po->pNative, less 4 when not NULL) depth
   write enable (+0x28) = 1 when enable is not 0, else 0. No error frame. r0 is left the native object,
   hence void. Evidence: 0x0102e844 - 0x0102e85c (`cmp r1, #0` / `movne r1, #1`, `str r1, [r0, #0x28]`). */
void api::CompositingMode_SetDepthWriteEnable(ISwerveObject *po, int32 enable)
{
  CompositingMode *mode = static_cast<CompositingMode *>((RootInterface *)po->pNative);
  mode->depthWrite = enable != 0;
}

}   /* namespace swv */
