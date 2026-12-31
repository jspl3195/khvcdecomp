/* animation_controller.cpp - AnimationController */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x010078F4  (file offset 0x078F4)  swvAnimationController_Clone ================================ */
/* GUESS: name. The AnimationController's duplicate (JSR-184 1.1, Object3D.duplicate), slot +0x10 of its
   engine vtable 0x0100248C: a new AnimationController (swv_New_2(0x34), swvAnimationController_Construct)
   held on the cleanup stack while the Object3D part (swvObject3D_CopyFrom), the active interval (+0x1c,
   +0x20), the reference sequence and world times (+0x24, +0x28), the speed (+0x2c) and the weight (+0x30;
   the floats as uint32 bits) are copied; then taken off and returned. Ghidra had given it three phantom
   parameters. Evidence: 0x010078f4 - 0x01007980 (`mov r0, #0x34` / `bl 0x0102cbe0`, `blne 0x010291bc`, `bl
   0x0100f8e8` / `bl 0x0101807c`, `bl 0x01006518`, the six word copies +0x1c .. +0x30, `bl 0x0100f8e8` /
   `bl 0x0101715c`, `mov r0, r4`). Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases, the same. */
Object3D *AnimationController::clone()
{
  AnimationController *copy = (AnimationController *)(operator new(0x34));

  if (copy != NULL)
    new (copy) AnimationController();
  if (copy != NULL)
    swv::cleanupStack()->push(copy);
  copy->copyFrom(this);
  copy->activeIntervalStart = activeIntervalStart;
  copy->activeIntervalEnd = activeIntervalEnd;
  copy->referenceSequenceTime = referenceSequenceTime;
  copy->referenceWorldTime = referenceWorldTime;
  copy->speed = speed;
  copy->weight = weight;
  if (copy != NULL)
    swv::cleanupStack()->pop(copy);
  return copy;
}

/* ==== 0x0100EAC8  (file offset 0x0EAC8)  swvAnimationController_New ================================== */
/* GUESS: name. The type factory's routine for type 1, the AnimationController
   (swvFactoryTable_RegisterTypes registers it; swvFactory_New(1) jumps to it): a native
   AnimationController, swv_New_2(0x34) (r1 set to 0, which swv_New_2 does not read) and, when that is not
   NULL, its constructor swvAnimationController_Construct; returns it. Ghidra had typed it int. Evidence:
   0x0100eac8 - 0x0100eae8 (`mov r1, #0` / `mov r0, #0x34` / `bl 0x0102cbe0`, `movs r4, r0` / `movne r0,
   r4` / `blne 0x010291bc`, `mov r0, r4`). Verified against the binary under emulation (unicorn, callees
   stubbed): 3,600 cases with the others of its round, the same. */
AnimationController *AnimationController::create()
{
  AnimationController *object = (AnimationController *)(operator new(0x34));

  if (object != NULL)
    new (object) AnimationController();
  return object;
}

/* ==== 0x01010094  (file offset 0x10094)  swvAnimationController_Position ============================= */
/* JSR-184 1.1, AnimationController.getPosition, native: the AnimationController's sequence time at the
   world time worldTime, ts = tsref + s (tw - twref): its reference sequence time (+0x24, a float) +
   (worldTime - its reference world time, +0x28) * its speed (+0x2c), the multiply skipped when |speed -
   1.0| is at most 0x377ba882 (about 1.5e-5); floats through the soft-float routines (swv_fflt, swv_fsub,
   swv_fcmp_c, swv_fmul, swv_fadd; Ghidra had pasted in swv_fadd, which the code tail-jumps to). The
   swv_fcmp_c result is in the flags (`bls`): written as the bit test it amounts to, for two non-negative
   finite floats swv_fcmp_c does `cmp r0, r1` (an infinite or NaN difference, from a speed setSpeed's
   swv_CheckFloat would have refused, takes fplib's exception path, 0x0103daa8, instead). Callers:
   swvAnimationController_GetPosition (slot 24) and swvAnimationTrack_Sample (an AnimationTrack's sample).
   Evidence: 0x01010094 - 0x010100e8 (`sub r0, r1, r0` / `bl` 0x0103f500, `mov r1, #0x3f800000` / `bl`
   0x0103f064, `bic r0, r0, #0x80000000` / `bl` 0x0103f59c, `movls r1, r6` / `ldrls r0, [r4, #0x24]`, else
   `bl` 0x0103f604 / `ldr r1, [r4, #0x24]`, `b` 0x0103eee8; Ghidra had read r2 / r3 as two more
   parameters). */
float AnimationController::position(int32 worldTime) const
{
  float theSpeed = speed;
  float elapsed;
  float difference;
  float position;

  elapsed = (float)((uint32)(worldTime - referenceWorldTime));
  difference = Math::fabsf((theSpeed - 1.0f));
  if ((difference <= 1.5e-05f))
    position = (referenceSequenceTime + elapsed);
  else
    position = ((theSpeed * elapsed) + referenceSequenceTime);
  return position;
}

/* ==== 0x01010818  (file offset 0x10818)  swvAnimationController_Speed ================================ */
/* JSR-184 1.1, AnimationController.getSpeed, native: the speed, a float (its bits; 1.0 is 0x3f800000) at
   +0x2c. Evidence: 0x01010818 - 0x0101081c (`ldr r0, [r0, #0x2c]` / `bx lr`);
   swvAnimationController_Position multiplies the world time since +0x28 by it, swvAnimationTrack_Sample
   divides a sequence time by it. Used by swvAnimationController_GetSpeed (slot 22) and
   swvAnimationTrack_Sample. */
float AnimationController::getSpeed() const
{
  return speed;
}

/* ==== 0x01013A80  (file offset 0x13A80)  swvAnimationController_IsActive ============================= */
/* GUESS: name. Whether an AnimationController is active at the world time worldTime (JSR-184 1.1,
   AnimationController.setActiveInterval): always when its active interval's start (+0x1c) and end (+0x20)
   are equal, else when start <= worldTime < end (signed). Callers: swvObject3D_AnimateValue (the native
   Object3D.animate, which skips a track whose controller is not active) and swvAnimationTrack_Sample (an
   AnimationTrack's sample). Evidence: 0x01013a80 - 0x01013aac (`ldr r2, [r0, #0x1c]` / `ldr r0, [r0,
   #0x20]`, `cmp r2, r0` / `beq` 1, `cmp r2, r1` / `bgt` 0, `cmp r0, r1` / `bgt` 1, else 0). */
int32 AnimationController::isActive(int32 worldTime) const
{
  int32 start = activeIntervalStart;
  int32 end = activeIntervalEnd;
  int32 active;

  if (start == end)
    active = 1;
  else
    active = start <= worldTime && worldTime < end;
  return active;
}

/* ==== 0x0101F640  (file offset 0x1F640)  swvM3G_ReadAnimationController ============================== */
/* GUESS: name. M3G file format section 11.1, AnimationController (ObjectType 1): reads the record into the
   native AnimationController controller: the Object3D part (swvM3G_ReadObject3D), the speed (+0x2c) and
   weight (+0x30) (Float32s, swvM3G_ReadFloat32), error -1202 (the file is bad; swv_Throw, which does not
   return) for a weight below 0 or a NaN (AnimationController.setWeight's IllegalArgumentException),
   activeIntervalStart (+0x1c) and activeIntervalEnd (+0x20) (Int32s, swvM3G_ReadInt32), -1202 when the
   start is after the end (signed; setActiveInterval's check), then referenceSequenceTime (+0x24, Float32)
   and referenceWorldTime (+0x28, Int32): the spec's fields in its order, at the offsets
   swvAnimationController_SetSpeedValue, _SetWeightValue, _SetActiveIntervalValue and _SetPositionValue
   use. The class's M3G reader: slot +0x4 of its engine vtable 0x0100248C (constructor
   swvAnimationController_Construct, made by swvAnimationController_New through the factory
   swvFactory_New), called by swvM3GReader_ReadObject for each record of the type. A routine Ghidra had no
   function for, reached only through that vtable, written from its disassembly (0x0101f640 - 0x0101f6bc).
   Evidence: `ldr r6, [pc, #0x6c]` (-1202, 0x0101f6c0), `mov r1, #0` / `bl 0x0103f534` (swv_fcmp_b:
   unordered leaves C clear) / `bllo` the error; `ldr r1, [r4, #0x1c]` / `cmp r1, r0` / `blgt`. */
void AnimationController::read(M3GRecord *stream)
{
  float theWeight;

  Object3D::read(stream);
  speed = stream->readFloat32();
  theWeight = stream->readFloat32();
  weight = theWeight;
  if (!(theWeight >= 0))
    swv::throwError(SWVE_BAD_FILE);
  activeIntervalStart = stream->readInt32();
  activeIntervalEnd = stream->readInt32();
  if (activeIntervalStart > activeIntervalEnd)
    swv::throwError(SWVE_BAD_FILE);
  referenceSequenceTime = stream->readFloat32();
  referenceWorldTime = stream->readInt32();
}

/* ==== 0x0101FF90  (file offset 0x1FF90)  swvAnimationController_SetActiveIntervalValue =============== */
/* JSR-184 1.1, AnimationController.setActiveInterval, native: error -1301 (IllegalArgumentException;
   swv_Throw, which does not return) when start > end, as the spec says; then the interval's start at
   +0x1c and its end at +0x20 (world times; start == end: always active, swvAnimationController_IsActive).
   Only swvAnimationController_SetActiveInterval (slot 23) calls it. Evidence: 0x0101ff90 - 0x0101ffb4
   (`cmp r1, r2` / `ldrgt` / `blgt` the error, `str r5, [r4, #0x1c]`, `str r6, [r4, #0x20]`). */
void AnimationController::setActiveInterval(int32 start, int32 end)
{
  if (start > end)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  activeIntervalStart = start;
  activeIntervalEnd = end;
}

/* ==== 0x01022340  (file offset 0x22340)  swvAnimationController_SetPositionValue ===================== */
/* JSR-184 1.1, AnimationController.setPosition, native: the reference point (tsref, twref) set to the
   sequence time (a float, its bits) at +0x24 and the world time at +0x28, from which
   swvAnimationController_Position counts. Only swvAnimationController_SetPosition (slot 25) calls it.
   Evidence: 0x01022340 - 0x01022348 (`str r1, [r0, #0x24]`, `str r2, [r0, #0x28]`). */
void AnimationController::setPosition(float sequenceTime, int32 worldTime)
{
  referenceSequenceTime = sequenceTime;
  referenceWorldTime = worldTime;
}

/* ==== 0x01023244  (file offset 0x23244)  swvAnimationController_SetSpeedValue ======================== */
/* JSR-184 1.1, AnimationController.setSpeed, native: as the spec, the reference point moves to the world
   time first so the sequence time does not jump: tsref (+0x24) = the position at worldTime, tsref + s
   (worldTime - twref), worked out with the old speed (swv_fflt / swv_fmul / swv_fadd, the multiply never
   skipped, unlike swvAnimationController_Position); then twref (+0x28) = worldTime and the speed (+0x2c, a
   float, its bits) = speed, the three stored by one `stmia`. Only swvAnimationController_SetSpeed (slot
   26) calls it. Evidence: 0x01023244 - 0x01023278 (`sub r0, r2, r0`, the elapsed world time, `bl`
   0x0103f500 / 0x0103f604 / 0x0103eee8, `add r1, r4, #0x24` / `stmia r1, {r0, r5, r6}`). */
void AnimationController::setSpeed(float speed, int32 worldTime)
{
  float position;

  position = (float)((uint32)(worldTime - referenceWorldTime));
  position = (position * this->speed);
  position = (position + referenceSequenceTime);
  referenceSequenceTime = position;
  referenceWorldTime = worldTime;
  this->speed = speed;
}

/* ==== 0x01023C88  (file offset 0x23C88)  swvAnimationController_SetWeightValue ======================= */
/* JSR-184 1.1, AnimationController.setWeight, native: stores the weight (a float, its bits) at +0x30; the
   check that it is not negative (-1301, IllegalArgumentException) is the caller's,
   swvAnimationController_SetWeight (slot 19, kh_types.h SwerveAnimationControllerVtbl), its only caller.
   Evidence: 0x01023c88 - 0x01023c8c (`str r1, [r0, #0x30]` / `bx lr`). */
void AnimationController::setWeight(float weight)
{
  this->weight = weight;
}

/* ==== 0x010261A8  (file offset 0x261A8)  swvAnimationController_GetType ============================== */
/* A routine Ghidra has no function for, reached only through the this-adjusting thunk at 0x010024BC (`sub
   r0, r0, #4` / `b`), slot +0x4 of the AnimationController's second engine vtable 0x01002494 (the object's
   +4; its first, 0x0100248C: the destructor swvAnimationController_Destroy, slot +0x4
   swvM3G_ReadAnimationController; the tables stored by swvAnimationController_Construct); written from its
   disassembly (0x010261a8 - 0x010261ac). GUESS: name. The AnimationController's getType: returns 1
   (SWVT_ANIMATIONCONTROLLER, SwerveObjectType; the M3G ObjectType of the class, M3G file format section
   12). object is not read. Evidence: `mov r0, #0x1` / `bx lr`. */
int32 AnimationController::getType() const
{
  return SWVT_ANIMATIONCONTROLLER;
}

/* ==== 0x010291BC  (file offset 0x291BC)  swvAnimationController_Construct ============================ */
/* GUESS: name. The AnimationController constructor (swv_types.h, AnimationController): the Object3D part
   (swvObject3D_Construct), the tables 0x0100248C at +0 and 8 bytes on at +4; then JSR-184 1.1,
   AnimationController()'s defaults: the active interval (+0x1c, +0x20) 0, 0 (always active), the reference
   sequence and world times (+0x24, +0x28) 0, the speed and the weight (+0x2c, +0x30) 1.0. Evidence:
   0x010291bc - 0x01029200 (`mov r4, r0` / `bl 0x01027c34`, the literal 0x01029204, four stores of 0, `mov
   r0, #0x3f800000` / two stores, `mov r0, r4`). Returns the object (r0; the callers do not read it).
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the others
   of its round, the same. */
AnimationController::AnimationController()
{
  activeIntervalStart = 0;
  activeIntervalEnd = 0;
  referenceSequenceTime = 0;
  referenceWorldTime = 0;
  speed = 1.0f;
  weight = 1.0f;
}

/* ==== 0x0102B38C  (file offset 0x2B38C)  swvAnimationController_Destroy ============================== */
/* GUESS: name. Slot +0x0 of the engine vtable 0x0100248C: the AnimationController's destructor (its tables
   stored by its constructor). Its two tables stored again (0x0100248C at +0, 8 bytes on at +4); the
   Object3D part (swvObject3D_Destroy, deleting 0; Ghidra had added three arguments); then, when deleting
   is set, the object freed (helper_free's second entry, 0x0102990c; a tail jump at 0x0102b3c4). Returns
   nothing. Evidence: 0x0102b38c - 0x0102b3c4 (`str r0, [r4]` / `add r0, r0, #8` / `str r0, [r4, #4]`, `mov
   r1, #0` / `bl 0x01029a54`, `cmp r5, #0` / `bne 0x0102990c`; the literal 0x0102b3cc). Verified against
   the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
AnimationController::~AnimationController()
{
}

/* ==== 0x0102CE5C  (file offset 0x2CE5C)  swvAnimationController_GetActiveIntervalEnd ================= */
/* JSR-184 1.1, AnimationController.getActiveIntervalEnd: ISwerveObject slot 21 (+0x54) of
   AnimationController (kh_types.h SwerveAnimationControllerVtbl): *pEnd = the native object
   (po->pNative, +4, less 4)'s active interval end (+0x20). Evidence: 0x0102ce5c - 0x0102ce70 (`ldr r0,
   [r0, #4]` / `subne r0, r0, #4`, `ldr r0, [r0, #0x20]` / `str r0, [r1]`). */
void api::AnimationController_GetActiveIntervalEnd(ISwerveObject *po, int32 *pEnd)
{
  const AnimationController *controller = static_cast<AnimationController *>((RootInterface *)po->pNative);
  *pEnd = controller->activeIntervalEnd;
}

/* ==== 0x0102CE74  (file offset 0x2CE74)  swvAnimationController_GetActiveIntervalStart =============== */
/* JSR-184 1.1, AnimationController.getActiveIntervalStart: ISwerveObject slot 20 (+0x50) of
   AnimationController (kh_types.h SwerveAnimationControllerVtbl): *pStart = the native object
   (po->pNative, +4, less 4)'s active interval start (+0x1c). Evidence: 0x0102ce74 - 0x0102ce88 (`ldr r0,
   [r0, #4]` / `subne r0, r0, #4`, `ldr r0, [r0, #0x1c]` / `str r0, [r1]`). */
void api::AnimationController_GetActiveIntervalStart(ISwerveObject *po, int32 *pStart)
{
  const AnimationController *controller = static_cast<AnimationController *>((RootInterface *)po->pNative);
  *pStart = controller->activeIntervalStart;
}

/* ==== 0x0102CE8C  (file offset 0x2CE8C)  swvAnimationController_GetPosition ========================== */
/* JSR-184 1.1, AnimationController.getPosition: ISwerveObject slot 24 (+0x60) of AnimationController
   (kh_types.h SwerveAnimationControllerVtbl): *pSequenceTime = the sequence time at the world time
   worldTime (swvAnimationController_Position, the native getPosition, on the native object: po->pNative,
   +4, less 4). Evidence: 0x0102ce8c - 0x0102cea8 (r1, the world time, left in place for the `bl`
   0x01010094; `str r0, [r4]`). */
void api::AnimationController_GetPosition(ISwerveObject *po, int32 worldTime, uint32 *pSequenceTime)
{
  const AnimationController *controller = static_cast<AnimationController *>((RootInterface *)po->pNative);
  *pSequenceTime = Math::floatBits(controller->position(worldTime));
}

/* ==== 0x0102CEAC  (file offset 0x2CEAC)  swvAnimationController_GetSpeed ============================= */
/* JSR-184 1.1, AnimationController.getSpeed: ISwerveObject slot 22 (+0x58) of AnimationController
   (kh_types.h SwerveAnimationControllerVtbl): *pSpeed = swvAnimationController_Speed of the native object
   (po->pNative, +4, less 4). Evidence: 0x0102ceac - 0x0102cec8 (`subne r0, r0, #4`, `bl` 0x01010818,
   `str r0, [r4]`). */
void api::AnimationController_GetSpeed(ISwerveObject *po, uint32 *pSpeed)
{
  const AnimationController *controller = static_cast<AnimationController *>((RootInterface *)po->pNative);
  *pSpeed = Math::floatBits(controller->getSpeed());
}

/* ==== 0x0102CECC  (file offset 0x2CECC)  swvAnimationController_GetWeight ============================ */
/* JSR-184 1.1, AnimationController.getWeight: ISwerveObject slot 18 (+0x48) of AnimationController
   (kh_types.h SwerveAnimationControllerVtbl): *pWeight = the native object (po->pNative, +4, less 4)'s
   weight (+0x30, a float, its bits). Evidence: 0x0102cecc - 0x0102cee0 (`ldr r0, [r0, #4]` / `subne r0,
   r0, #4`, `ldr r0, [r0, #0x30]` / `str r0, [r1]`). */
void api::AnimationController_GetWeight(ISwerveObject *po, uint32 *pWeight)
{
  const AnimationController *controller = static_cast<AnimationController *>((RootInterface *)po->pNative);
  *pWeight = Math::floatBits(controller->weight);
}

/* ==== 0x0102CF84  (file offset 0x2CF84)  swvAnimationController_SetActiveInterval ==================== */
/* JSR-184 1.1, AnimationController.setActiveInterval: ISwerveObject slot 23 (+0x5c) of
   AnimationController (kh_types.h SwerveAnimationControllerVtbl): in an error frame,
   swvAnimationController_SetActiveIntervalValue (start, end: error -1301, IllegalArgumentException, when
   start > end, else +0x1c / +0x20 stored) on the native object (po->pNative, less 4 when not NULL);
   returns 0, or on an error its result code (swv_ErrorToResult). Evidence: 0x0102cf84 - 0x0102cfe8 (the
   frame at sp + 4 for `bl` 0x01025e98 / 0x01000500 / 0x0100500c; r1 / r2 kept for the `bl` 0x0101ff90;
   `bl` 0x0103976c given setjmp's r0). */
int32 api::AnimationController_SetActiveInterval(ISwerveObject *po, int32 start, int32 end)
{
  int32 result = 0;
  int32 error;
  AnimationController *controller;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    controller = static_cast<AnimationController *>((RootInterface *)po->pNative);
    controller->setActiveInterval(start, end);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0102CFEC  (file offset 0x2CFEC)  swvAnimationController_SetPosition ========================== */
/* JSR-184 1.1, AnimationController.setPosition: ISwerveObject slot 25 (+0x64) of AnimationController
   (kh_types.h SwerveAnimationControllerVtbl): in an error frame, swvAnimationController_SetPositionValue
   on the native object (po->pNative, less 4 when not NULL) with the sequence time, a float checked by
   swv_CheckFloat (error -1001 for a denormal, an infinity or a NaN), and the world time: the reference
   point (twref, tsref), +0x28 / +0x24; returns 0, or on an error its result code (swv_ErrorToResult).
   Evidence: 0x0102cfec - 0x0102d05c (`bl` 0x0102ed04 on r7, the sequence time, `mov r1, r0`, `mov r2, r6`,
   `bl` 0x01022340). */
int32 api::AnimationController_SetPosition(ISwerveObject *po, float sequenceTime, int32 worldTime)
{
  int32 result = 0;
  int32 error;
  AnimationController *controller;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    controller = static_cast<AnimationController *>((RootInterface *)po->pNative);
    controller->setPosition(swv::checkFloat(sequenceTime), worldTime);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0102D060  (file offset 0x2D060)  swvAnimationController_SetSpeed ============================= */
/* JSR-184 1.1, AnimationController.setSpeed: ISwerveObject slot 26 (+0x68) of AnimationController
   (kh_types.h SwerveAnimationControllerVtbl): in an error frame, swvAnimationController_SetSpeedValue on
   the native object (po->pNative, less 4 when not NULL) with the speed, a float checked by swv_CheckFloat
   (error -1001 for a denormal, an infinity or a NaN), and the world time: tsref' = getPosition(worldTime),
   twref' = worldTime, s' = speed, as the spec; +0x24 / +0x28 / +0x2c; returns 0, or on an error its result
   code (swv_ErrorToResult). Evidence: 0x0102d060 - 0x0102d0d0 (`bl` 0x0102ed04 on r7, the speed, `mov r1,
   r0`, `mov r2, r6`, `bl` 0x01023244). */
int32 api::AnimationController_SetSpeed(ISwerveObject *po, float speed, int32 worldTime)
{
  int32 result = 0;
  int32 error;
  AnimationController *controller;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    controller = static_cast<AnimationController *>((RootInterface *)po->pNative);
    controller->setSpeed(swv::checkFloat(speed), worldTime);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0102D0D4  (file offset 0x2D0D4)  swvAnimationController_SetWeight ============================ */
/* JSR-184 1.1, AnimationController.setWeight: ISwerveObject slot 19 (+0x4c) of AnimationController
   (kh_types.h SwerveAnimationControllerVtbl): in an error frame, the weight checked by swv_CheckFloat
   (error -1001 for a denormal, an infinity or a NaN), error -1301 (IllegalArgumentException) for a
   negative weight, then swvAnimationController_SetWeightValue (stores it, +0x30) on the native object
   (po->pNative, less 4 when not NULL); returns 0, or on an error its result code (swv_ErrorToResult). The
   test is swv_fcmp_c(swv_CheckFloat(0), weight) and `hi` (0 > weight; the result is in the flags): written
   as the bit test it amounts to, the sign set and the magnitude not 0 (-0.0 passes; no NaN is left).
   Evidence: 0x0102d0d4 - 0x0102d158 (the frame at sp, `bl` 0x0102ed04 on r5, then on 0, `mov r1, r5` /
   `bl` 0x0103f59c, `ldrhi` / `blhi` the error; Ghidra had made the flags unrelated values). */
int32 api::AnimationController_SetWeight(ISwerveObject *po, float weight)
{
  int32 result = 0;
  int32 error;
  AnimationController *controller;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    controller = static_cast<AnimationController *>((RootInterface *)po->pNative);
    weight = swv::checkFloat(weight);
    if ((weight < 0))
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    controller->setWeight(weight);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

}   /* namespace swv */
