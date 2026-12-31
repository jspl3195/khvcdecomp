/* fog.cpp - Fog */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01007984  (file offset 0x07984)  swvFog_Clone ================================================ */
/* GUESS: name. The Fog's duplicate (JSR-184 1.1, Object3D.duplicate), slot +0x10 of its engine vtable
   0x01002678: a new Fog (swv_New_2(0x30), swvFog_Construct) held on the cleanup stack while the Object3D
   part (swvObject3D_CopyFrom), the colour (+0x1c), density (+0x20), near and far (+0x24, +0x28; floats as
   uint32 bits) and the mode (+0x2c) are copied; then taken off and returned. Ghidra had given it three
   phantom parameters. Evidence: 0x01007984 - 0x01007a08 (`mov r0, #0x30` / `bl 0x0102cbe0`, `blne
   0x010292b8`, `bl 0x0100f8e8` / `bl 0x0101807c`, `bl 0x01006518`, the five word copies +0x1c .. +0x2c,
   `bl 0x0100f8e8` / `bl 0x0101715c`, `mov r0, r4`). Verified against the binary under emulation (unicorn,
   callees stubbed): 3,000 cases, the same. */
Object3D *Fog::clone()
{
  Fog *copy = (Fog *)(operator new(0x30));

  if (copy != NULL)
    new (copy) Fog();
  if (copy != NULL)
    swv::cleanupStack()->push(copy);
  copy->copyFrom(this);
  copy->colour = colour;
  copy->density = density;
  copy->nearDistance = nearDistance;
  copy->farDistance = farDistance;
  copy->mode = mode;
  if (copy != NULL)
    swv::cleanupStack()->pop(copy);
  return copy;
}

/* ==== 0x0100EAEC  (file offset 0x0EAEC)  swvFog_New ================================================== */
/* GUESS: name. The type factory's routine for type 7, the Fog (swvFactoryTable_RegisterTypes registers it;
   swvFactory_New(7) jumps to it): a native Fog, swv_New_2(0x30) (r1 set to 0, which swv_New_2 does not
   read) and, when that is not NULL, its constructor swvFog_Construct; returns it. Ghidra had typed it int.
   Evidence: 0x0100eaec - 0x0100eb0c (`mov r1, #0` / `mov r0, #0x30` / `bl 0x0102cbe0`, `movs r4, r0` /
   `movne r0, r4` / `blne 0x010292b8`, `mov r0, r4`). Verified against the binary under emulation (unicorn,
   callees stubbed): 3,600 cases with the others of its round, the same. */
Fog *Fog::create()
{
  Fog *object = (Fog *)(operator new(0x30));

  if (object != NULL)
    new (object) Fog();
  return object;
}

/* ==== 0x01012410  (file offset 0x12410)  swvFog_IsAnimatable ========================================= */
/* GUESS: name. A Fog's IsAnimatable(property), its engine vtable +0x20
   (swvObject3D_AddAnimationTrackValue, JSR-184 1.1, Object3D.addAnimationTrack, asks it): 1 for the
   properties it adds, SWV_ANIMATED_FOG (COLOR, DENSITY, FAR_DISTANCE, NEAR_DISTANCE), else its base
   class's answer, swvObject3D_IsAnimatable (1 when that is not 0). The bit is 1 << (property - 0xff), a
   register shift: 0 from 32 up. The mask is the properties JSR-184 1.1, AnimationTrack's fields give Fog.
   Evidence: 0x01012410 - 0x0101243c (`sub r2, r1, #0xff` / `mov r2, r3, lsl r2`, `ldr r3, [0x01012420]` /
   `tst r2, r3`, `bl` the base at 0x0101242c with r0 and r1 as they came; Ghidra had dropped them). */
int32 Fog::isAnimatable(int32 property) const
{
  uint32 shift = ((uint32)property - 0xff) & 0xff;
  int32 animatable;

  if (shift < 32 && ((uint32)1 << shift & SWV_ANIMATED_FOG) != 0)
    animatable = 1;
  else
    animatable = Object3D::isAnimatable(property) != 0;
  return animatable;
}

/* ==== 0x0101F6C4  (file offset 0x1F6C4)  swvM3G_ReadFog ============================================== */
/* GUESS: name. M3G file format section 11.7, Fog (ObjectType 7): reads the record into the native Fog fog:
   the Object3D part (swvM3G_ReadObject3D), the colour (+0x1c, ColorRGB, swvM3G_ReadColor), the mode
   (+0x2c: EXPONENTIAL 0x50 or LINEAR 0x51, swvM3G_ReadByteInRange: a byte strictly between its bounds,
   else -1202, the file is bad); EXPONENTIAL: the density (+0x20, Float32, swvM3G_ReadFloat32; no check
   that it is not negative); LINEAR: near (+0x24) and far (+0x28), then -1202 (swv_Throw, a tail jump) when
   |near - far| (swv_fsub, the sign bit cleared) is at most 0x377ba882 (about 1.5e-5) or a NaN: the
   engine's near == far. The class's M3G reader: slot +0x4 of its engine vtable 0x01002678 (constructor
   swvFog_Construct, made by swvFog_New through the factory swvFactory_New), called by
   swvM3GReader_ReadObject for each record of the type. A routine Ghidra had no function for, reached only
   through that vtable, written from its disassembly (0x0101f6c4 - 0x0101f754). Evidence: `mov r2, #0x52` /
   `mov r1, #0x4f` / `bl 0x010196cc`; `cmp r0, #0x50` / `beq 0x0101f748` (the EXPONENTIAL read laid out
   after the return), `cmp r0, #0x51` / `bne`; `bl 0x0103f064` / `bic r0, r0, #0x80000000` / `ldr r1`
   (0x0101f758) / `bl 0x0103f534` (swv_fcmp_b: unordered leaves C and Z clear) / `ldrls r0` (-1202,
   0x0101f75c) / `popls` / `bls 0x0102f7e0`. */
void Fog::read(M3GRecord *stream)
{
  uint32 theMode;
  float farPlane;
  float distance;

  Object3D::read(stream);
  stream->readColor((uint8 * ) & colour, 0);
  theMode = stream->readByteInRange(0x4f, 0x52);
  mode = theMode;
  if (theMode == 0x50)
    density = stream->readFloat32();
  else if (theMode == 0x51) {
    nearDistance = stream->readFloat32();
    farPlane = stream->readFloat32();
    farDistance = farPlane;
    distance = Math::fabsf((nearDistance - farPlane));
    if (!(distance > 1.5e-05f))
      swv::throwError(SWVE_BAD_FILE);
  }
}

/* ==== 0x01021E58  (file offset 0x21E58)  swvFog_SetLinearValue ======================================= */
/* JSR-184 1.1, Fog.setLinear: stores the linear fog near (+0x24) and far (+0x28) distances (floats'
   bits) of the Fog fog, unchecked: the spec refuses nothing (near need not be below far). No changed
   flag is set (the Fog has none; compare the Light's +0xa8). Its only caller, swvFog_SetLinear (BREW
   slot 26), runs swv_CheckFloat on both first; swvM3G_ReadFog stores the two itself, and refuses near
   and far too close (-1202). Evidence: 0x01021e58 - 0x01021e60 (`str r1, [r0, #0x24]`, `str r2, [r0,
   #0x28]`, `bx lr`). */
void Fog::setLinear(float nearDistance, float farDistance)
{
  this->nearDistance = nearDistance;
  this->farDistance = farDistance;
}

/* ==== 0x010226FC  (file offset 0x226FC)  swvFog_SetAnimatedValue ===================================== */
/* GUESS: name. The Fog's SetAnimatedValue (as swvObject3D_SetAnimatedValue): COLOR 0x102 to
   swv_ColourFromFloats (the colour bytes +0x1c; a tail jump), DENSITY 0x104 into +0x20 with one below 0
   made 0 (JSR-184 1.1, AnimationTrack.DENSITY: negative values clamped to zero), FAR_DISTANCE 0x107 into
   +0x28, NEAR_DISTANCE 0x10b into +0x24 (not clamped); any other property to swvObject3D_SetAnimatedValue
   (a tail jump). Evidence: 0x010226fc - 0x01022778 (`subs ip, ip, #2` / `addeq r0, r5, #0x1c` / `beq
   0x01022acc`, `cmp r1, #0x104` / `bl 0x0103f59c` / `ldrhs r6, [r4]` / `str r6, [r5, #0x20]`, `subs ip,
   ip, #7` / `streq r0, [r5, #0x28]`, `subs ip, ip, #0xb` / `streq r0, [r5, #0x24]` / `bne 0x010224fc`).
   Verified against the binary under emulation (unicorn, callees stubbed): 6,000 cases, the same. */
void Fog::setAnimated(int32 property, int32 components, const float *valuesFloats)
{
  float *values = (float *)valuesFloats;
  if (property == 0x102)
    swv::colourFromFloats((uint8 * ) & colour, values[0], values[1], values[2]);
  else if (property == 0x104)
    density = !(values[0] < 0) ? values[0] : 0;
  else if (property == 0x107)
    farDistance = values[0];
  else if (property == 0x10b)
    nearDistance = values[0];
  else
    Object3D::setAnimated(property, components, valuesFloats);
}

/* ==== 0x010261B0  (file offset 0x261B0)  swvFog_GetType ============================================== */
/* A routine Ghidra has no function for, reached only through the this-adjusting thunk at 0x010026A8 (`sub
   r0, r0, #4` / `b`), slot +0x4 of the Fog's second engine vtable 0x01002680 (the object's +4; its first,
   0x01002678: the destructor swvFog_Destroy, slot +0x4 swvM3G_ReadFog; the tables stored by
   swvFog_Construct); written from its disassembly (0x010261b0 - 0x010261b4). GUESS: name. The Fog's
   getType: returns 7 (SWVT_FOG, SwerveObjectType; the M3G ObjectType of the class, M3G file format section
   12). object is not read. Evidence: `mov r0, #0x7` / `bx lr`. */
int32 Fog::getType() const
{
  return SWVT_FOG;
}

/* ==== 0x010292B8  (file offset 0x292B8)  swvFog_Construct ============================================ */
/* GUESS: name. The Fog constructor (swv_types.h, Fog): the Object3D part (swvObject3D_Construct), the
   tables 0x01002678 at +0 and 8 bytes on at +4; then JSR-184 1.1, Fog()'s defaults: the density (+0x20)
   1.0, the colour (+0x1c) 0, far (+0x28) 1.0, the mode (+0x2c) LINEAR 0x51, near (+0x24) 0.0. Evidence:
   0x010292b8 - 0x010292fc (`mov r4, r0` / `bl 0x01027c34`, the literal 0x01029300, the stores in this
   order, `mov r0, #0x51`, `mov r0, r4`). Returns the object (r0; the callers do not read it). Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its
   round, the same. */
Fog::Fog()
{
  density = 1.0f;
  colour = 0;
  farDistance = 1.0f;
  mode = 0x51;
  nearDistance = 0;
}

/* ==== 0x0102C078  (file offset 0x2C078)  swvFog_Destroy ============================================== */
/* GUESS: name. A routine Ghidra has no function for, and which swv21brew.c lacked until now
   (CreateHandWrittenFunctions.java makes it), slot +0x0 of the engine vtable 0x01002678: the Fog's
   destructor (JSR-184 1.1, Fog; its tables stored by swvFog_Construct). Its two tables stored again
   (0x01002678 at +0, 8 bytes on at +4), then the Object3D destructor (swvObject3D_Destroy, deleting 0: the
   user parameters, the animation tracks, the root tables) and, when deleting is set, the object freed
   (helper_free's second entry, 0x0102990c; a tail jump at 0x0102c0b0). Evidence: 0x0102c078 - 0x0102c0b4
   (`str r0, [r4]` / `add r0, r0, #8` / `str r0, [r4, #4]`, `mov r1, #0` / `bl 0x01029a54`, `cmp r5, #0` /
   `movne r0, r4` / `bne 0x0102990c`; the literal 0x0102c0b8). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases with the other nine, the same. */
Fog::~Fog()
{
}

/* ==== 0x0102EA40  (file offset 0x2EA40)  swvFog_GetColor ============================================= */
/* JSR-184 1.1, Fog.getColor: ISwerveObject slot 18 (+0x48) of Fog (kh_types.h SwerveFogVtbl): *pRGB = the
   native object's (po->pNative, less 4 when not NULL) colour (+0x1c), 0x00RRGGBB (& 0xffffff). No error
   frame: it cannot fail. Evidence: 0x0102ea40 - 0x0102ea58 (`ldr r0, [r0, #4]` / `subne r0, r0, #4`, `ldr
   r0, [r0, #0x1c]` / `bic r0, r0, #0xff000000` / `str r0, [r1]`). Verified against the binary under
   emulation (unicorn, callees stubbed): 4,000 cases with the others of its round, the same. */
void api::Fog_GetColor(ISwerveObject *po, uint32 *pRGB)
{
  const Fog *fog = static_cast<Fog *>((RootInterface *)po->pNative);
  *pRGB = fog->colour & 0xffffff;
}

/* ==== 0x0102EA5C  (file offset 0x2EA5C)  swvFog_GetDensity =========================================== */
/* JSR-184 1.1, Fog.getDensity: ISwerveObject slot 20 (+0x50) of Fog (kh_types.h SwerveFogVtbl): *pDensity
   = the native object's (po->pNative, less 4 when not NULL) density (+0x20, a float, its bits). No error
   frame: it cannot fail. Evidence: 0x0102ea5c - 0x0102ea70 (`ldr r0, [r0, #0x20]` / `str r0, [r1]`).
   Verified against the binary under emulation (unicorn, callees stubbed): 4,000 cases with the others of
   its round, the same. */
void api::Fog_GetDensity(ISwerveObject *po, uint32 *pDensity)
{
  const Fog *fog = static_cast<Fog *>((RootInterface *)po->pNative);
  *pDensity = Math::floatBits(fog->density);
}

/* ==== 0x0102EA74  (file offset 0x2EA74)  swvFog_GetFarDistance ======================================= */
/* JSR-184 1.1, Fog.getFarDistance: ISwerveObject slot 25 (+0x64) of Fog (kh_types.h SwerveFogVtbl): *pFar
   = the native object's (po->pNative, less 4 when not NULL) far distance (+0x28, a float, its bits). No
   error frame: it cannot fail. Evidence: 0x0102ea74 - 0x0102ea88 (`ldr r0, [r0, #0x28]` / `str r0, [r1]`).
   Verified against the binary under emulation (unicorn, callees stubbed): 4,000 cases with the others of
   its round, the same. */
void api::Fog_GetFarDistance(ISwerveObject *po, uint32 *pFar)
{
  const Fog *fog = static_cast<Fog *>((RootInterface *)po->pNative);
  *pFar = Math::floatBits(fog->farDistance);
}

/* ==== 0x0102EA8C  (file offset 0x2EA8C)  swvFog_GetMode ============================================== */
/* JSR-184 1.1, Fog.getMode: ISwerveObject slot 22 (+0x58) of Fog (kh_types.h SwerveFogVtbl): *pMode = the
   native object's (po->pNative, less 4 when not NULL) mode (+0x2c: EXPONENTIAL 0x50, LINEAR 0x51). No
   error frame: it cannot fail. Evidence: 0x0102ea8c - 0x0102eaa0 (`ldr r0, [r0, #0x2c]` / `str r0, [r1]`).
   Verified against the binary under emulation (unicorn, callees stubbed): 4,000 cases with the others of
   its round, the same. */
void api::Fog_GetMode(ISwerveObject *po, int32 *pMode)
{
  const Fog *fog = static_cast<Fog *>((RootInterface *)po->pNative);
  *pMode = fog->mode;
}

/* ==== 0x0102EAA4  (file offset 0x2EAA4)  swvFog_GetNearDistance ====================================== */
/* JSR-184 1.1, Fog.getNearDistance: ISwerveObject slot 24 (+0x60) of Fog (kh_types.h SwerveFogVtbl):
   *pNear = the native object's (po->pNative, less 4 when not NULL) near distance (+0x24, a float, its
   bits). No error frame: it cannot fail. Evidence: 0x0102eaa4 - 0x0102eab8 (`ldr r0, [r0, #0x24]` / `str
   r0, [r1]`). Verified against the binary under emulation (unicorn, callees stubbed): 4,000 cases with the
   others of its round, the same. */
void api::Fog_GetNearDistance(ISwerveObject *po, uint32 *pNear)
{
  const Fog *fog = static_cast<Fog *>((RootInterface *)po->pNative);
  *pNear = Math::floatBits(fog->nearDistance);
}

/* ==== 0x0102EB5C  (file offset 0x2EB5C)  swvFog_SetColor ============================================= */
/* JSR-184 1.1, Fog.setColor: ISwerveObject slot 19 (+0x4c) of Fog (kh_types.h SwerveFogVtbl): the colour &
   0xffffff (as the spec, the high 8 bits are ignored) stored at +0x1c of the native object (po->pNative,
   less 4 when not NULL), inline: no engine setter, no error frame, nothing to refuse. Evidence: 0x0102eb5c
   - 0x0102eb70 (`bic r1, r1, #0xff000000`, `subne r0, r0, #4`, `str r1, [r0, #0x1c]`). Verified against
   the binary under emulation (unicorn, callees stubbed): 4,000 cases with the others of its round, the
   same. */
void api::Fog_SetColor(ISwerveObject *po, uint32 RGB)
{
  Fog *fog = static_cast<Fog *>((RootInterface *)po->pNative);
  fog->colour = RGB & 0xffffff;
}

/* ==== 0x0102EB74  (file offset 0x2EB74)  swvFog_SetDensity =========================================== */
/* JSR-184 1.1, Fog.setDensity: ISwerveObject slot 21 (+0x54) of Fog (kh_types.h SwerveFogVtbl): in an
   error frame, the density checked by swv_CheckFloat (error -1001 for a denormal, an infinity or a NaN),
   -1301 (IllegalArgumentException, as the spec) when it is below 0 (swv_fcmp_c against swv_CheckFloat(0),
   `hi`: !FLOAT_LE; -0.0 passes), then stored at +0x20 of the native object (po->pNative, less 4 when not
   NULL), inline (no engine setter); returns 0, or on an error its result code (swv_ErrorToResult).
   Evidence: 0x0102eb74 - 0x0102ebf0 (`bl 0x0102ed04` on r5, then on 0, `bl 0x0103f59c` / `ldrhi` / `blhi
   0x0102f7e0`, `str r5, [r6, #0x20]`). Verified against the binary under emulation (unicorn, callees
   stubbed): 4,000 cases with the others of its round, the same. */
int32 api::Fog_SetDensity(ISwerveObject *po, float density)
{
  int32 result = 0;
  int32 error;
  Fog *fog;
  float zero;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    fog = static_cast<Fog *>((RootInterface *)po->pNative);
    density = swv::checkFloat(density);
    zero = swv::checkFloat(0.0f);
    if (!(zero <= density))
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    fog->density = density;
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0102EBF8  (file offset 0x2EBF8)  swvFog_SetLinear ============================================ */
/* JSR-184 1.1, Fog.setLinear: ISwerveObject slot 26 (+0x68) of Fog (kh_types.h SwerveFogVtbl): in an error
   frame, near then far checked by swv_CheckFloat (error -1001 for a denormal, an infinity or a NaN; the
   spec refuses nothing), then swvFog_SetLinearValue on the native object (po->pNative, less 4 when not
   NULL); returns 0, or on an error its result code (swv_ErrorToResult). Evidence: 0x0102ebf8 - 0x0102ec74
   (`bl 0x0102ed04` on r6, then on r7, `mov r2, r0` / `mov r1, r6` / `bl 0x01021e58`). Verified against the
   binary under emulation (unicorn, callees stubbed): 4,000 cases with the others of its round, the same.
   */
int32 api::Fog_SetLinear(ISwerveObject *po, float nearDistance, float farDistance)
{
  int32 result = 0;
  int32 error;
  Fog *fog;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    fog = static_cast<Fog *>((RootInterface *)po->pNative);
    nearDistance = swv::checkFloat(nearDistance);
    farDistance = swv::checkFloat(farDistance);
    fog->setLinear(nearDistance, farDistance);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0102EC78  (file offset 0x2EC78)  swvFog_SetMode ============================================== */
/* JSR-184 1.1, Fog.setMode: ISwerveObject slot 23 (+0x5c) of Fog (kh_types.h SwerveFogVtbl): in an error
   frame, -1301 (IllegalArgumentException, as the spec) unless mode is EXPONENTIAL 0x50 or LINEAR 0x51
   (mode - 0x50 above 1, unsigned; so 0x4f, the engine's no fog, cannot be set from here), then stored at
   +0x2c of the native object (po->pNative, less 4 when not NULL), inline; returns 0, or on an error its
   result code (swv_ErrorToResult). Evidence: 0x0102ec78 - 0x0102ece0 (`sub r0, r4, #0x50` / `cmp r0, #1` /
   `ldrhi` / `blhi 0x0102f7e0`, `str r4, [r6, #0x2c]`). Verified against the binary under emulation
   (unicorn, callees stubbed): 4,000 cases with the others of its round, the same. */
int32 api::Fog_SetMode(ISwerveObject *po, int32 mode)
{
  int32 result = 0;
  int32 error;
  Fog *fog;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    fog = static_cast<Fog *>((RootInterface *)po->pNative);
    if ((uint32)(mode - 0x50) > 1)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    fog->mode = mode;
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

}   /* namespace swv */
