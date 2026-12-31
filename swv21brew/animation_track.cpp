/* animation_track.cpp - AnimationTrack */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01007624  (file offset 0x07624)  swvAnimationTrack_Clone ===================================== */
/* GUESS: name. The AnimationTrack's duplicate (JSR-184 1.1, Object3D.duplicate), slot +0x10 of its engine
   vtable 0x0100229C: a new AnimationTrack (swv_New_2(0x28), swvAnimationTrack_Construct) held on the
   cleanup stack while the Object3D part (swvObject3D_CopyFrom), the keyframe sequence (+0x1c) and the
   animation controller (+0x20; both by reference through swv_AssignReference, shared) and the target
   property (+0x24) are copied; then taken off and returned. Evidence: 0x01007624 - 0x010076dc (`mov r0,
   #0x28` / `bl 0x0102cbe0`, `blne 0x01028abc`, `bl 0x0100f8e8` / `bl 0x0101807c`, `bl 0x01006518`, two `bl
   0x01004848` blocks for +0x1c and +0x20, the +0x24 copy, `popeq`, `bl 0x0101715c`, `mov r0, r6`).
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
Object3D *AnimationTrack::clone()
{
  AnimationTrack *copy = (AnimationTrack *)(operator new(0x28));
  Object3D *old;
  Object3D *object;
  Object3D *kept;

  if (copy != NULL)
    new (copy) AnimationTrack();
  if (copy != NULL)
    swv::cleanupStack()->push(copy);
  copy->copyFrom(this);
  /* the keyframe sequence */
  old = copy->keyframeSequence;
  object = keyframeSequence;
  kept = static_cast<Object3D *>(swv::assignReference(old, object));
  copy->keyframeSequence = static_cast<KeyframeSequence *>(kept);
  /* the animation controller */
  old = copy->controller;
  object = controller;
  kept = static_cast<Object3D *>(swv::assignReference(old, object));
  copy->controller = static_cast<AnimationController *>(kept);
  copy->targetProperty = targetProperty;
  if (copy != NULL)
    swv::cleanupStack()->pop(copy);
  return copy;
}

/* ==== 0x010082F0  (file offset 0x082F0)  swvAnimationTrack_InitValue ================================= */
/* GUESS: name. The engine half of JSR-184 1.1, AnimationTrack(KeyframeSequence sequence, int property),
   called by swvAnimationTrack_Init after its checks: keeps the sequence (+0x1c, by reference through
   swv_AssignReference) and the property (+0x24), then raises -1301 (IllegalArgumentException, swv_Throw)
   when the sequence's component count (+0x34, swv_types.h SwvKeyframeSequence) is not one the property
   accepts (swvAnimationTrack_ComponentCounts; the register shift takes its low byte, 32 or more giving 0).
   No return value (r0 is the mask, or what swv_Throw leaves). The throw is a tail jump (`beq 0x0102f7e0`
   at 0x01008350). Evidence: 0x010082f0 - 0x01008354 (`movs r5, r1` / `addne r1, r1, #4`, `bl 0x01004848` /
   `subne r0, r0, #4`, `str r6, [r4, #0x24]` / `str r0, [r4, #0x1c]`, `bl 0x01010dac`, `cmn r0, #1` /
   `popeq`, `mov r2, #1` / `ldr r1, [r5, #0x34]` / `tst r0, r2, lsl r1`, `ldreq r0` -1301 / `beq
   0x0102f7e0`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases,
   the same. */
void AnimationTrack::init(KeyframeSequence *sequence, int32 property)
{
  KeyframeSequence *old = keyframeSequence;
  KeyframeSequence *kept;
  uint32 counts;
  uint32 shift;

  kept = static_cast<KeyframeSequence *>(swv::assignReference(old, sequence));
  targetProperty = property;
  keyframeSequence = kept;
  counts = AnimationTrack::componentCounts(this, property);
  if (counts != 0xffffffff) {
    shift = sequence->componentCount & 0xff;
    if ((counts & (shift < 32 ? (uint32)1 << shift : 0)) == 0)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  }
}

/* ==== 0x0100E96C  (file offset 0x0E96C)  swvAnimationTrack_New ======================================= */
/* GUESS: name. The type factory's routine for type 2, the AnimationTrack (swvFactoryTable_RegisterTypes
   registers it; swvFactory_New(2) jumps to it): a native AnimationTrack, swv_New_2(0x28) (r1 set to 0,
   which swv_New_2 does not read) and, when that is not NULL, its constructor swvAnimationTrack_Construct;
   returns it. Ghidra had typed it int. Evidence: 0x0100e96c - 0x0100e98c (`mov r1, #0` / `mov r0, #0x28` /
   `bl 0x0102cbe0`, `movs r4, r0` / `movne r0, r4` / `blne 0x01028abc`, `mov r0, r4`). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,600 cases with the others of its round, the same.
   */
AnimationTrack *AnimationTrack::create()
{
  AnimationTrack *object = (AnimationTrack *)(operator new(0x28));

  if (object != NULL)
    new (object) AnimationTrack();
  return object;
}

/* ==== 0x01010DAC  (file offset 0x10DAC)  swvAnimationTrack_ComponentCounts =========================== */
/* GUESS: name. The keyframe component counts an AnimationTrack target property accepts (JSR-184 1.1,
   AnimationTrack(KeyframeSequence, int): 'sequence is not compatible with property'), a mask with bit n
   set for n components, or 0xffffffff for any: the 22-word table at 0x0104013C (copied to the stack first,
   swv_memcpy_word_aligned), indexed by property - 0xff (0xff .. 0x114: 0; ALPHA 2, i.e. 1 component;
   AMBIENT_COLOR 8 (3); COLOR 8; CROP 0x14 (2 or 4); DENSITY 2; DIFFUSE_COLOR 8; EMISSIVE_COLOR 8;
   FAR_DISTANCE 2; FIELD_OF_VIEW 2; INTENSITY 2; MORPH_WEIGHTS any; NEAR_DISTANCE 2; ORIENTATION 0x10 (4);
   PICKABILITY 2; SCALE 0xa (1 or 3); SHININESS 2; SPECULAR_COLOR 8; SPOT_ANGLE 2; SPOT_EXPONENT 2;
   TRANSLATION 8; VISIBILITY 2: the spec's table). track is passed but not read. Called by
   swvAnimationTrack_InitValue and swvM3G_ReadAnimationTrack. Evidence: 0x01010dac - 0x01010dd8 (`sub sp,
   sp, #0x58` / `mov r2, #0x58` / `add r1, pc, r1` / `bl 0x01000188`, `add r0, sp, r4, lsl #2` / `ldr r0,
   [r0, #-0x3fc]`). Verified against the binary under emulation (unicorn, the real copy): every property
   0xff .. 0x114 returns the table word. */
uint32 AnimationTrack::componentCounts(const AnimationTrack *track, int32 property)
{
  uint32 counts[22];

  memcpy(counts, (void *)ANIMATION_TRACK_COMPONENT_COUNTS, 0x58);
  return counts[property - 0xff];
}

/* ==== 0x01010DE0  (file offset 0x10DE0)  swvAnimationTrack_Sample ==================================== */
/* GUESS: name. An AnimationTrack's sample (track: +0x1c its KeyframeSequence, +0x20 its
   AnimationController) at the world time worldTime, its count components added into value with weight:
   0x7fffffff (valid for ever, the maximum JSR-184 1.1, Object3D.animate recommends) when the controller is
   not active (swvAnimationController_IsActive); else the sequence sampled (swvKeyframeSequence_Sample) at
   the controller's position (swvAnimationController_Position, AnimationController.getPosition; with no
   controller r0's 0, the NULL, is the position), and the time that returns (GUESS: until the next
   keyframe, in sequence time) 0x7fffffff when it is the largest float (0x7f7fffff, swv_fcmp_a), else
   divided by the controller's speed (swvAnimationController_Speed, unless 1.0; swv_fdiv) and made an
   integer (swv_ffix): the validity interval, in world time, that Object3D.animate returns
   (swvObject3D_AnimateValue keeps the smallest). The controller is not checked before
   swvAnimationController_IsActive nor swvAnimationController_Speed, though it is between them: GUESS a
   latent engine bug (a track without a controller would read from 0x1c / 0x20, which on BREW does not
   fault). Evidence: 0x01010de0 - 0x01010e7c (`ldr r0, [r0, #0x20]` / `bl 0x01013a80` / `beq`, `cmp r0, #0`
   / `beq` / `bl 0x01010094`, `str r6, [sp]` / `bl 0x01010f98`, `ldr r1, =0x7f7fffff` / `bl 0x0103f428` /
   `beq`, `bl 0x01010818`, `mov r1, #0x3f800000` / `bl 0x0103f428` / `beq`, `bl 0x0103f250`, `bl
   0x0103f490`, `mvn r0, #0x80000000`). Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases, the same. */
int32 AnimationTrack::sample(int32 worldTime, int32 count, float *value, float weight) const
{
  const AnimationController *theController;
  float position;
  float time;
  float speed;

  if (controller->isActive(worldTime) == 0)
    return 0x7fffffff;
  theController = controller;
  position = 0;
  if (theController != NULL)
    position = theController->position(worldTime);
  time = keyframeSequence->sample(position, count, value, weight);
  if ((time == (3.4028235e+38f)))
    return 0x7fffffff;
  speed = controller->getSpeed();
  if (!(speed == 1.0f))
    time = (time / speed);
  return static_cast<int32>(time);
}

/* ==== 0x01011E44  (file offset 0x11E44)  swvAnimationTrack_Reference ================================= */
/* GUESS: name. An AnimationTrack's reference(index). Its own references (+0x1c, +0x20) for indices 0
   and 1, then swvObject3D_Reference(index - 2). Evidence: 0x01011e44 - 0x01011e80 (both words stored
   on the stack, `cmp r1, #2` / `ldrlt r0, [r0, r1, lsl #2]`, else `sub r1, r1, #2` / `bl`, r0 returned
   by `ldmia ..., pc`; Ghidra had made it void and had read the saved registers as three more
   arguments). */
int32 AnimationTrack::reference(int32 index) const
{
  int32 own[2];
  int32 reference;

  own[0] = (int32)keyframeSequence;
  own[1] = (int32)controller;
  if (index < 2)
    reference = own[index];
  else
    reference = Object3D::reference(index - 2);
  return reference;
}

/* ==== 0x0101EF44  (file offset 0x1EF44)  swvM3G_ReadAnimationTrack =================================== */
/* M3G file format section 11.2, AnimationTrack (ObjectType 2): reads the record into the native
   AnimationTrack track: the Object3D part (swvM3G_ReadObject3D), the keyframe sequence (+0x1c, a
   KeyframeSequence, swvM3G_ReadObjectReference with 19; error -1202, the file is bad, for none) and the
   animation controller (+0x20, type 1, or null), each kept by swv_AssignReference (a reference assignment
   on the interface pointers, +4); the property (+0x24, UInt32, swvM3G_ReadUInt32): -1202 unless ALPHA
   0x100 .. VISIBILITY 0x114; then swvAnimationTrack_ComponentCounts gives the property's mask of allowed
   component counts (-1: any) and -1202 when the sequence's componentCount is not among them
   (AnimationTrack(sequence, property): IllegalArgumentException; a tail jump to swv_Throw, whose code
   Ghidra had pasted here). Evidence: 0x0101ef44 - 0x0101f01c (r0 and r1 kept for swvM3G_ReadObject3D:
   Ghidra had dropped them; `cmp r0, #0xff` / `ble`, `subs r12, r0, #0x100` / `subges r12, r12, #0x15` /
   `blt` past the error; `cmn r0, #1` / `beq`, `tst r0, r2, lsl r1` with r1 the componentCount (a register
   shift: its low byte, 32 or more giving 0) / `beq 0x0102f7e0`). */
void AnimationTrack::read(M3GRecord *stream)
{
  Object3D *old;
  Object3D *object;
  int32 property;
  uint32 counts;
  uint32 shift;

  Object3D::read(stream);
  old = keyframeSequence;
  object = stream->readObjectReference(0x13);
  object = static_cast<Object3D *>(swv::assignReference(old, object));
  keyframeSequence = static_cast<KeyframeSequence *>(object);
  if (object == NULL)
    swv::throwError(SWVE_BAD_FILE);
  old = controller;
  object = stream->readObjectReference(1);
  object = static_cast<Object3D *>(swv::assignReference(old, object));
  controller = static_cast<AnimationController *>(object);
  property = stream->readUInt32();
  targetProperty = property;
  if (property < 0x100 || property >= 0x115)
    swv::throwError(SWVE_BAD_FILE);
  counts = AnimationTrack::componentCounts(this, targetProperty);
  if (counts != 0xffffffff) {
    shift = (uint32)(keyframeSequence)->componentCount & 0xff;
    if ((counts & (shift < 32 ? (uint32)1 << shift : 0)) == 0)
      swv::throwError(SWVE_BAD_FILE);
  }
}

/* ==== 0x01020B34  (file offset 0x20B34)  swvAnimationTrack_SetControllerValue ======================== */
/* A routine Ghidra has no function for (ghidra_scripts/CreateHandWrittenFunctions.java creates it; it
   follows swvRaster_SetCompositingMode), reached only by swvAnimationTrack_SetController's tail jump;
   written from its disassembly. GUESS: name. Sets the native AnimationTrack track's controller (+0x20) to
   controller (NULL for none) through swv_AssignReference, the reference assignment on the objects' +4
   parts (the new one's reference count taken, the old one released by swv_NativeRelease), the result kept
   less 4. r0 is left the kept controller, which no caller reads, hence void. Evidence: 0x01020b34 -
   0x01020b60 (`ldr r0, [r0, #0x20]`, `addne r1, r1, #4`, `addne r0, r0, #4`, `bl 0x01004848`, `subne r0,
   r0, #4` / `str r0, [r4, #0x20]`). */
void AnimationTrack::setController(AnimationController *controller)
{
  AnimationController *old = this->controller;
  AnimationController *kept;

  kept = static_cast<AnimationController *>(swv::assignReference(old, controller));
  this->controller = kept;
}

/* ==== 0x01026178  (file offset 0x26178)  swvAnimationTrack_GetType =================================== */
/* A routine Ghidra has no function for, reached only through the this-adjusting thunk at 0x010022CC (`sub
   r0, r0, #4` / `b`), slot +0x4 of the AnimationTrack's second engine vtable 0x010022A4 (the object's +4;
   its first, 0x0100229C: the destructor swvAnimationTrack_Destroy, slot +0x4 swvM3G_ReadAnimationTrack;
   the tables stored by swvAnimationTrack_Construct); written from its disassembly (0x01026178 -
   0x0102617c). GUESS: name. The AnimationTrack's getType: returns 2 (SWVT_ANIMATIONTRACK,
   SwerveObjectType; the M3G ObjectType of the class, M3G file format section 12). object is not read.
   Evidence: `mov r0, #0x2` / `bx lr`. */
int32 AnimationTrack::getType() const
{
  return SWVT_ANIMATIONTRACK;
}

/* ==== 0x01028ABC  (file offset 0x28ABC)  swvAnimationTrack_Construct ================================= */
/* GUESS: name. The AnimationTrack constructor (swv_types.h, AnimationTrack): the Object3D part
   (swvObject3D_Construct), the tables 0x0100229C at +0 and 8 bytes on at +4; no keyframe sequence or
   controller (+0x1c, +0x20 NULL) and the target property (+0x24) 0xff (none yet: JSR-184 1.1,
   AnimationTrack's constructor takes both, the M3G reader and the BREW Init set them). Evidence:
   0x01028abc - 0x01028af4 (`mov r4, r0` / `bl 0x01027c34`, the literal 0x01028af8, `str r0, [r4, #0x1c]` /
   `str r0, [r4, #0x20]` with 0, `mov r0, #0xff` / `str r0, [r4, #0x24]`, `mov r0, r4`). Returns the object
   (r0; the callers do not read it). Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases with the others of its round, the same. */
AnimationTrack::AnimationTrack()
{
  keyframeSequence = 0;
  controller = 0;
  targetProperty = 0xff;
}

/* ==== 0x0102A910  (file offset 0x2A910)  swvAnimationTrack_Destroy =================================== */
/* GUESS: name. The AnimationTrack's destructor (slot +0x0 of its engine vtable 0x0100229C; its tables
   stored by swvAnimationTrack_Construct). Its two tables stored again (0x0100229C at +0, 8 bytes on at
   +4); its keyframe sequence (+0x1c) and its animation controller (+0x20) released (swv_NativeRelease on
   their +4) when set; then the Object3D part (swvObject3D_Destroy, deleting 0) and, when deleting is set,
   the object freed (helper_free's second entry, 0x0102990c; a tail jump at 0x0102a968). Evidence:
   0x0102a910 - 0x0102a96c (`str r0, [r4]` / `add r0, r0, #8` / `str r0, [r4, #4]`, `ldr r0, [r4, #0x1c]`
   and `ldr r0, [r4, #0x20]`, each `addne r0, r0, #4` / `blne 0x01019f28`, `bl 0x01029a54`, `cmp r5, #0` /
   `bne 0x0102990c`; the literal 0x0102a970). Verified against the binary under emulation (unicorn, callees
   stubbed): 4,000 cases with the other eleven, the same. */
AnimationTrack::~AnimationTrack()
{
  KeyframeSequence *sequence;
  AnimationController *theController;

  sequence = keyframeSequence;
  if (sequence != NULL)
    swv_NativeRelease(static_cast<RootInterface *>(sequence));
  theController = controller;
  if (theController != NULL)
    swv_NativeRelease(static_cast<RootInterface *>(theController));
}

/* ==== 0x0102D1C0  (file offset 0x2D1C0)  swvAnimationTrack_GetController ============================= */
/* JSR-184 1.1, AnimationTrack.getController: ISwerveObject slot 19 (+0x4c) of AnimationTrack
   (kh_types.h SwerveAnimationTrackVtbl): in an error frame, the native object's (po->pNative, less 4
   when not NULL) animation controller, or NULL (+0x20; swv_types.h, AnimationTrack) wrapped for BREW by
   swv_WrapObject into *ppController (the pointer passed as its +4 part, NULL kept); returns
   swv_WrapObject's result, or on an error its result code (swv_ErrorToResult). The game calls it
   (kh_mod.c). Evidence: 0x0102d1c0 - 0x0102d228 (the frame at sp + 4, `ldr r0, [r4, #4]` / `subne r0,
   r0, #4`, `ldr r0, [r0, #0x20]` / `addne r0, r0, #4`, `bl 0x01039fb4`; Ghidra had dropped the
   swv_TryPush and swv_ErrorToResult arguments). */
int32 api::AnimationTrack_GetController(ISwerveObject *po, ISwerveObject **ppController)
{
  int32 result;
  const AnimationTrack *track;
  AnimationController *theController;
  ErrorFrame frame;

  result = swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    track = static_cast<AnimationTrack *>((RootInterface *)po->pNative);
    theController = track->controller;
    result = swv_WrapObject(theController, ppController);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x0102D22C  (file offset 0x2D22C)  swvAnimationTrack_GetKeyframeSequence ======================= */
/* JSR-184 1.1, AnimationTrack.getKeyframeSequence: ISwerveObject slot 21 (+0x54) of AnimationTrack
   (kh_types.h SwerveAnimationTrackVtbl): in an error frame, the native object's (po->pNative, less 4
   when not NULL) keyframe sequence (+0x1c; swv_types.h, AnimationTrack) wrapped for BREW by
   swv_WrapObject into *ppKeyframeSequence (the pointer passed as its +4 part, NULL kept); returns
   swv_WrapObject's result, or on an error its result code (swv_ErrorToResult). The game calls it
   (kh_mod.c). Evidence: 0x0102d22c - 0x0102d294 (the frame at sp + 4, `ldr r0, [r4, #4]` / `subne r0,
   r0, #4`, `ldr r0, [r0, #0x1c]` / `addne r0, r0, #4`, `bl 0x01039fb4`; Ghidra had dropped the
   swv_TryPush and swv_ErrorToResult arguments). */
int32 api::AnimationTrack_GetKeyframeSequence(ISwerveObject *po, ISwerveObject **ppKeyframeSequence)
{
  int32 result;
  const AnimationTrack *track;
  KeyframeSequence *sequence;
  ErrorFrame frame;

  result = swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    track = static_cast<AnimationTrack *>((RootInterface *)po->pNative);
    sequence = track->keyframeSequence;
    result = swv_WrapObject(sequence, ppKeyframeSequence);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x0102D298  (file offset 0x2D298)  swvAnimationTrack_GetTargetProperty ========================= */
/* JSR-184 1.1, AnimationTrack.getTargetProperty: ISwerveObject slot 22 (+0x58) of AnimationTrack
   (kh_types.h SwerveAnimationTrackVtbl): *pProperty = the native object's (po->pNative, less 4 when not
   NULL) target property (+0x24, a SwerveAnimTarget, 0x100 .. 0x114). No error frame: it cannot fail.
   Evidence: 0x0102d298 - 0x0102d2ac (`ldr r0, [r0, #4]` / `subne r0, r0, #4`, `ldr r0, [r0, #0x24]` /
   `str r0, [r1]`). */
void api::AnimationTrack_GetTargetProperty(ISwerveObject *po, int32 *pProperty)
{
  const AnimationTrack *track = static_cast<AnimationTrack *>((RootInterface *)po->pNative);
  *pProperty = track->targetProperty;
}

/* ==== 0x0102D310  (file offset 0x2D310)  swvAnimationTrack_Init ====================================== */
/* JSR-184 1.1, AnimationTrack(KeyframeSequence sequence, int property), the constructor's checks and
   set-up on a track swv_Create_AnimationTrack has made: ISwerveObject slot 18 (+0x48) of AnimationTrack
   (kh_types.h SwerveAnimationTrackVtbl; GUESS: the name Init). In an error frame: error -1302
   (NullPointerException) when the sequence is NULL (pSequence or its native object), error -1301
   (IllegalArgumentException) when property is not one of the spec's 0x100 .. 0x114 (ALPHA .. VISIBILITY,
   SwerveAnimTarget), then swvAnimationTrack_InitValue on the native track (po->pNative, less 4 when not
   NULL): keeps the sequence (+0x1c, its reference count taken), the property (+0x24), and raises -1301
   when the sequence is not compatible with the property (the spec's third IllegalArgumentException;
   swvAnimationTrack_ComponentCounts's mask against the sequence's +0x34). Returns 0, or on an error its
   result code (swv_ErrorToResult). Evidence: 0x0102d310 - 0x0102d3a0 (`movs r0, r6` / `ldrne r0, [r6, #4]`
   / `movs r6, r0` / `subne r6, r0, #4`, `ldreq` / `bleq 0x0102f7e0`, `sub r0, r4, #0x100` / `cmp r0,
   #0x14` / `ldrhi` / `blhi`, `bl 0x010082f0`; Ghidra had dropped the swv_TryPush and swv_ErrorToResult
   arguments). */
int32 api::AnimationTrack_Init(ISwerveObject *po, ISwerveObject *pSequence, int32 property)
{
  int32 result = 0;
  int32 error;
  KeyframeSequence *sequence;
  AnimationTrack *track;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    sequence = NULL;
    if (pSequence != NULL)
      sequence = static_cast<KeyframeSequence *>((RootInterface *)pSequence->pNative);
    if (sequence == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    if ((uint32)(property - 0x100) > 0x14)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    track = static_cast<AnimationTrack *>((RootInterface *)po->pNative);
    track->init(sequence, property);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0102D3AC  (file offset 0x2D3AC)  swvAnimationTrack_SetController ============================= */
/* JSR-184 1.1, AnimationTrack.setController: ISwerveObject slot 20 (+0x50) of AnimationTrack
   (kh_types.h SwerveAnimationTrackVtbl): the native track (po->pNative, less 4 when not NULL) and the
   native controller (pController's, less 4; NULL for none, which the spec allows: as an inactive
   controller) to swvAnimationTrack_SetControllerValue, a tail jump (0x0102d3c8 `b 0x01020b34`; Ghidra
   had pasted its code here). No error frame, no checks. r0 is left what SetControllerValue leaves (the
   controller kept), which no caller is known to read, hence void. Evidence: 0x0102d3ac - 0x0102d3c8. */
void api::AnimationTrack_SetController(ISwerveObject *po, ISwerveObject *pController)
{
  AnimationTrack *track = static_cast<AnimationTrack *>((RootInterface *)po->pNative);
  AnimationController *theController = NULL;

  if (pController != NULL)
    theController = static_cast<AnimationController *>((RootInterface *)pController->pNative);
  track->setController(theController);
}

}   /* namespace swv */
