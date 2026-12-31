/* camera.cpp - Camera */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01007C50  (file offset 0x07C50)  swvCamera_Clone ============================================= */
/* GUESS: name. The Camera's duplicate (JSR-184 1.1, Object3D.duplicate), slot +0x10 of its engine vtable
   0x01002810: a new Camera (swv_New_2(0xec), swvCamera_Construct) held on the cleanup stack while the Node
   part (swvNode_CopyFrom), the projection type (+0x88), the matrix-stale flag (+0x8c), the projection
   matrix (+0x94, swv_Matrix4Assign) and fovy, height, aspect ratio, near and far (+0xd8 .. +0xe8, floats
   as uint32 bits) are copied (+0x90, the changed flag, is not); swvNode_RemapAlignment points the copied
   subtree's alignment references at its own nodes; then taken off (swv_CleanupPop) and returned. Ghidra
   had given it three phantom parameters. Evidence: 0x01007c50 - 0x01007d00 (`mov r0, #0xec` / `bl
   0x0102cbe0`, `blne 0x010295ac`, `bl 0x0100f8e8` / `bl 0x0101807c`, `bl 0x01006da4`, the +0x88 / +0x8c
   copies, `add r0, r5, #0x94` / `bl 0x01027acc`, the copies +0xd8 .. +0xe8, `bl 0x0100f030`, `bl
   0x010171a0`, `mov r0, r5`). Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases, the same. */
Object3D *Camera::clone()
{
  Camera *copy = (Camera *)(operator new(0xec));

  if (copy != NULL)
    new (copy) Camera();
  if (copy != NULL)
    swv::cleanupStack()->push(copy);
  copy->copyFrom(this);
  copy->projectionType = projectionType;
  copy->matrixStale = matrixStale;
  swv::matrix4Assign(&copy->projectionMatrix, &projectionMatrix);
  copy->fovy = fovy;
  copy->height = height;
  copy->aspectRatio = aspectRatio;
  copy->near = near;
  copy->far = far;
  remapAlignment(copy, this, copy);
  if (copy != NULL)
    swv::cleanupPop(copy);
  return copy;
}

/* ==== 0x0100EC1C  (file offset 0x0EC1C)  swvCamera_New =============================================== */
/* GUESS: name. The type factory's routine for type 5, the Camera (swvFactoryTable_RegisterTypes registers
   it; swvFactory_New(5) jumps to it): a native Camera, swv_New_2(0xec) (r1 set to 0, which swv_New_2 does
   not read) and, when that is not NULL, its constructor swvCamera_Construct; returns it. Ghidra had typed
   it int. Evidence: 0x0100ec1c - 0x0100ec3c (`mov r1, #0` / `mov r0, #0xec` / `bl 0x0102cbe0`, `movs r4,
   r0` / `movne r0, r4` / `blne 0x010295ac`, `mov r0, r4`). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,600 cases with the others of its round, the same. */
Camera *Camera::create()
{
  Camera *object = (Camera *)(operator new(0xec));

  if (object != NULL)
    new (object) Camera();
  return object;
}

/* ==== 0x0100F910  (file offset 0x0F910)  swvCamera_ProjectionMatrix ================================== */
/* GUESS: name. A Camera's projection matrix (+0x94, 16 floats), brought up to date
   (swvCamera_UpdateProjection) first; error -1000 (ArithmeticException, swv_Throw) when |far - near|
   (+0xe8, +0xe4) is at most 0x377BA882 (about 1.5e-5), as swvCamera_GetProjectionTransformValue tests
   (JSR-184 1.1, Camera.getProjection: near == far). Only swvGroup_PickCameraValue calls it, for the
   inverse projection of the pick ray. Evidence: 0x0100f910 - 0x0100f944 (`bl 0x0103f064` / `bic r0, r0,
   #0x80000000` / `bl 0x0103f534` / `ldrls r0` -1000 / `blls 0x0102f7e0`, `bl 0x01019cc0`, `add r0, r4,
   #0x94`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the
   same. */
Matrix4 *Camera::getProjectionMatrix()
{
  float span = Math::fabsf((far - near));

  if ((span <= 1.5e-05f))
    swv::throwError(SWVE_ARITHMETIC);
  updateProjection();
  return (Matrix4 *)(&projectionMatrix);
}

/* ==== 0x0100F9E4  (file offset 0x0F9E4)  swvCamera_UpdatedProjectionMatrix =========================== */
/* GUESS: name. A Camera's projection matrix (+0x94) after swvCamera_UpdateProjection, without
   swvCamera_ProjectionMatrix's near == far check. Only swvRenderer_BindCamera calls it. Evidence:
   0x0100f9e4 - 0x0100f9f4 (`bl 0x01019cc0`, `add r0, r4, #0x94`). Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases, the same. */
Matrix4 *Camera::updatedProjectionMatrix()
{
  updateProjection();
  return (Matrix4 *)(&projectionMatrix);
}

/* ==== 0x010102C8  (file offset 0x102C8)  swvCamera_GetProjectionTransformValue ======================= */
/* JSR-184 1.1, Camera.getProjection(Transform): -1000 (ArithmeticException; swv_Throw) when |far - near|
   (+0xe8, +0xe4; swv_fsub) is not above 0x377BA882 (about 1.5e-5; swv_fcmp_b), the spec's near == far;
   this is tested for every type, GENERIC too, where the spec has nothing to refuse (GUESS: harmless, if
   the constructor sets near and far apart). Then, for a transform, swvCamera_UpdateProjection and the
   matrix (+0x94) copied to its +0xc (swv_Matrix4Assign); returns the projection type (+0x88). Two
   arguments (Ghidra's third and fourth do not exist). Callers: swvCamera_GetProjectionTransform and
   swvSprite3D_Pick. Evidence: 0x010102c8 - 0x01010314 (`bl 0x0103f064` / `bic r0, r0, #0x80000000` / `bl
   0x0103f534` / `blls 0x0102f7e0`, `cmp r5, #0` / `beq`, `bl 0x01019cc0`, `add r1, r4, #0x94` / `add r0,
   r5, #0xc` / `bl 0x01027acc`, `ldr r0, [r4, #0x88]`). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases, the same. */
int32 Camera::getProjectionTransform(Transform *transform)
{
  float gap = Math::fabsf((far - near));

  if (!(gap > 1.5e-05f))
    swv::throwError(SWVE_ARITHMETIC);
  if (transform != NULL) {
    updateProjection();
    swv::matrix4Assign(&transform->matrix, &projectionMatrix);
  }
  return projectionType;
}

/* ==== 0x01010320  (file offset 0x10320)  swvCamera_GetProjectionParamsValue ========================== */
/* JSR-184 1.1, Camera.getProjection(float[]): -1301 (IllegalArgumentException, as the spec) for params !=
   NULL with length < 4; for a type (+0x88) other than GENERIC and params, the four parameters in the
   setters' order (fovy +0xd8 for PERSPECTIVE, else the height +0xdc; the aspect ratio +0xe0, near +0xe4,
   far +0xe8; GENERIC leaves params untouched, as the spec); returns the type (read again). Called by
   swvCamera_GetProjectionParams (Camera slot 43). Evidence: 0x01010320 - 0x0101037c (`cmp r2, #0` / `cmpne
   r1, #4` / `bllt 0x0102f7e0`, `cmp r1, #0x30` / `cmpne r5, #0` / `beq`, `cmp r1, #0x32` / `ldrne r1, [r4,
   #0xdc]` / `ldreq r1, [r4, #0xd8]`, `ldr r0, [r4, #0x88]`). Verified against the binary under emulation
   (unicorn, callees stubbed): 4,000 cases with the others of its round, the same. */
int32 Camera::getProjectionParams(int32 length, float *params) const
{
  int32 type;

  if (params != NULL && length < 4)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  type = projectionType;
  if (type != 0x30 && params != NULL) {
    params[0] = type == 0x32 ? fovy : height;
    params[1] = aspectRatio;
    params[2] = near;
    params[3] = far;
  }
  return projectionType;
}

/* ==== 0x010124B0  (file offset 0x124B0)  swvCamera_IsAnimatable ====================================== */
/* Reached only through an engine vtable (a scene object's, not static); written from its disassembly.
   GUESS: name. A Camera's IsAnimatable(property), its engine vtable +0x20
   (swvObject3D_AddAnimationTrackValue, JSR-184 1.1, Object3D.addAnimationTrack, asks it): 1 for the
   properties it adds, SWV_ANIMATED_CAMERA (FAR_DISTANCE, FIELD_OF_VIEW, NEAR_DISTANCE), else its base
   class's answer, swvNode_IsAnimatable (1 when that is not 0); the bit as in the others (0 from a shift of
   32 up). The mask is the properties JSR-184 1.1, AnimationTrack's fields give Camera. Evidence:
   0x010124b0 - 0x010124d8 (`sub r2, r1, #0xff` / `mov r2, r3, lsl r2`, `tst r2, #0x1300`, `bl 0x01012444`
   at 0x010124c8 with r0 and r1 as they came). */
int32 Camera::isAnimatable(int32 property) const
{
  uint32 shift = ((uint32)property - 0xff) & 0xff;
  int32 animatable;

  if (shift < 32 && ((uint32)1 << shift & SWV_ANIMATED_CAMERA) != 0)
    animatable = 1;
  else
    animatable = Node::isAnimatable(property) != 0;
  return animatable;
}

/* ==== 0x01019CC0  (file offset 0x19CC0)  swvCamera_UpdateProjection ================================== */
/* GUESS: name. Rebuilds the Camera camera's projection matrix (+0x94, 0x44 bytes) when it is stale: only
   for a projection type (+0x88) other than GENERIC 0x30 with +0x8c set. PARALLEL 0x31: the spec's matrix,
   2/w, 2/h, -2/d, -(near+far)/d (h the height +0xdc, w h * the aspect ratio +0xe0, d far - near, +0xe8 -
   +0xe4), classification +0xd4 3; PERSPECTIVE: h = tan(fovy / 2) (+0xd8 * pi/180, times 2^29 and 2^-30,
   through swv_f2d, math_tan and double_to_float_checked), 1/w, 1/h, -(near+far)/d, -2*near*far/d, -1 (as
   the spec). Each matrix built on the stack (swv_Matrix4ConstructElements) and copied in
   (swv_Matrix4Assign). Then +0x8c cleared. One argument (Ghidra's param_2 is r1, loaded from +0x8c).
   Evidence: 0x01019cc0 - 0x01019eb0 (`ldr r0, [r0, #0x88]` / `cmp r0, #0x30` / `ldrne r1, [r4, #0x8c]` /
   `cmpne r1, #0` / `beq`, `cmp r0, #0x31` / `bne`, PARALLEL `bl 0x0103f240` / `bl 0x0103f604` / `bl
   0x0103f250`, `bl 0x0103eee8` / `eor fp, r0, #0x80000000`, `bl 0x0103f064`, two `bl 0x0103f240`, the
   stores / `bl 0x010297d4` / `bl 0x01027acc` / `str r0, [r4, #0xd4]` with 3; PERSPECTIVE three `bl
   0x0103f604` (0x3c8efa35, 0x4e000000, 0x30800000), `bl 0x0103ee80` / `bl 0x01000880` / `bl 0x0100062c`,
   `bl 0x0103f240` / `bl 0x0103f250`, two `bl 0x0103f604`, `bl 0x0103f064`, `bl 0x0103f240`, `bl
   0x0103eee8` / `eor r1, r0, #0x80000000` / `bl 0x0103f240`, `ldr r3, [pc, #0x60]` (-1.0) / `bl
   0x010297d4` / `bl 0x01027acc`; `str sb, [r4, #0x8c]`). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
void Camera::updateProjection()
{
  int32 type = projectionType;
  float xScale;
  float yScale;
  float nearDistance;
  float farDistance;
  float sum;
  float theDepth;
  float zScale;
  float zOffset;
  Matrix4 matrix;

  if (type != 0x30 && matrixStale != 0) {
    if (type == 0x31) {
      yScale = ((1.0f / height) * 2.0f);
      xScale = (yScale / aspectRatio);
      farDistance = far;
      nearDistance = near;
      sum = -(nearDistance + farDistance);
      theDepth = (farDistance - nearDistance);
      zOffset = (sum / theDepth);
      zScale = (-2.0f / theDepth);
      swv::matrix4ConstructElements(&matrix, xScale, 0.0f, 0.0f, 0.0f, 0.0f, yScale, 0.0f, 0.0f, 0.0f, 0.0f, zScale, 0.0f, 0.0f, 0.0f, zOffset, 1.0f);
      swv::matrix4Assign(&projectionMatrix, &matrix);
      projectionMatrix.flags = 3;
    }
    else {
      yScale = (fovy * 0.0174532924f);
      yScale = ((yScale * 536870912.0f) * 9.313226e-10f);
      yScale = (1.0f / (float)Math::tan((double)yScale));
      xScale = (yScale / aspectRatio);
      farDistance = far;
      nearDistance = near;
      zOffset = ((nearDistance * farDistance) * -2.0f);
      theDepth = (farDistance - nearDistance);
      zOffset = (zOffset / theDepth);
      zScale = (-(nearDistance + farDistance) / theDepth);
      swv::matrix4ConstructElements(&matrix, xScale, 0.0f, 0.0f, 0.0f, 0.0f, yScale, 0.0f, 0.0f, 0.0f, 0.0f, zScale, -1.0f, 0.0f, 0.0f, zOffset, 0.0f);
      swv::matrix4Assign(&projectionMatrix, &matrix);
    }
    matrixStale = 0;
  }
}

/* ==== 0x0101FBA8  (file offset 0x1FBA8)  swvM3G_ReadCamera =========================================== */
/* M3G file format section 11.5, Camera (ObjectType 5): reads the record into the native Camera camera: the
   Node part (swvM3G_ReadNode), the projection type (+0x88: GENERIC 0x30, PARALLEL 0x31, PERSPECTIVE 0x32,
   swvM3G_ReadByteInRange). GENERIC: the projection matrix (+0x94, swvM3G_ReadMatrix, which also classifies
   it in its word 16, +0xd4; a tail jump, whose code Ghidra had pasted here). Otherwise (Float32s,
   swvM3G_ReadFloat32) the height for PARALLEL (+0xdc, above 0) or fovy for PERSPECTIVE (+0xd8, above 0 and
   below 180), then the aspect ratio (+0xe0, above 0), near (+0xe4) and far (+0xe8), whose difference must
   pass 0x377BA882 (about 1.5e-5) either way; for PERSPECTIVE both near and far above 0
   (Camera.setPerspective / setParallel: IllegalArgumentException); else -1202 (the file is bad; the last a
   tail jump to swv_Throw, whose code Ghidra had pasted here). Evidence: 0x0101fba8 - 0x0101fcb8 (r0 and r1
   kept for swvM3G_ReadNode: Ghidra had dropped them; `addeq r1, r4, #0x94` / `beq 0x0101977c`; `bl
   0x0103f534` (swv_fcmp_b) / `bhi` past the error and `bls` / `blls` to it, `bl 0x0103f59c` (swv_fcmp_c)
   with the float 180.0 (HIGH_WORD_OF_DOUBLE_5_POINT_629499534_TIMES_TEN_TO_THE_15, 0x43340000) / `bcc`
   past it; `bl 0x0103f064` (swv_fsub) / `bic r0, r0, #0x80000000`; GUESS: an unordered compare sets the
   carry, as __aeabi_cfcmple; swvM3G_ReadFloat32 refuses NaNs anyway). */
void Camera::read(M3GRecord *stream)
{
  int32 projection;
  float difference;
  float epsilon = 1.5e-05f;

  Node::read(stream);
  projection = stream->readByteInRange(0x2f, 0x33);
  projectionType = projection;
  if (projection == 0x30)
    stream->readMatrix(&projectionMatrix);
  else {
    if (projection == 0x31) {
      height = stream->readFloat32();
      if ((height) <= 0)
        swv::throwError(SWVE_BAD_FILE);
    }
    else {
      fovy = stream->readFloat32();
      if (((fovy) <= 0) ||
          !((fovy) < HIGH_WORD_OF_DOUBLE_5_POINT_629499534_TIMES_TEN_TO_THE_15))
        swv::throwError(SWVE_BAD_FILE);
    }
    aspectRatio = stream->readFloat32();
    if ((aspectRatio) <= 0)
      swv::throwError(SWVE_BAD_FILE);
    near = stream->readFloat32();
    far = stream->readFloat32();
    difference = Math::fabsf((near - far));
    if (difference <= epsilon)
      swv::throwError(SWVE_BAD_FILE);
    if (projectionType == 0x32 &&
        (((near) <= 0) ||
         ((far) <= 0)))
      swv::throwError(SWVE_BAD_FILE);
  }
}

/* ==== 0x01020DA0  (file offset 0x20DA0)  swvCamera_SetGenericValue =================================== */
/* JSR-184 1.1, Camera.setGeneric: -1301 (IllegalArgumentException) unless the native Transform
   transform's matrix can be inverted (swvTransform_IsInvertible; differs from 1.1, which throws only
   NullPointerException for null: GUESS: 1.0 behaviour), then the projection type (+0x88) GENERIC 0x30
   (48), the matrix copied in (swv_Matrix4Assign, the 0x44 bytes from +0xc to +0x94: 16 floats and the
   classification word +0xd4), +0x8c 0 (the matrix is current: nothing to rebuild) and +0x90 1 (GUESS:
   changed). Its caller swvCamera_SetGeneric (BREW slot 45) raises -1302 (NullPointerException, as the
   spec) for NULL first. Evidence: 0x01020da0 - 0x01020de4 (`bl 0x0102da44` / `cmp r0, #0` / `ldreq` /
   `bleq 0x0102f7e0`, `mov r0, #0x30` / `str r0, [r4, #0x88]`, `add r0, r4, #0x94` / `add r1, r5, #0xc`
   / `bl 0x01027acc`, `str r0, [r4, #0x8c]` with 0, `str r0, [r4, #0x90]` with 1). */
void Camera::setGeneric(const Transform *transform)
{
  if (transform->isInvertible() == 0)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  projectionType = 0x30;
  swv::matrix4Assign(&projectionMatrix, &transform->matrix);
  matrixStale = 0;
  field_90 = 1;
}

/* ==== 0x010221DC  (file offset 0x221DC)  swvCamera_SetParallelValue ================================== */
/* JSR-184 1.1, Camera.setParallel: PARALLEL, an orthographic (glOrtho-style) projection. Stores the
   height (+0xdc), the aspect ratio (+0xe0), near (+0xe4) and far (+0xe8) of the Camera camera (floats'
   bits), unchecked, then the projection type (+0x88) PARALLEL 0x31 (49, as the spec's constant), +0x8c
   1 (the matrix stale: swvCamera_UpdateProjection rebuilds +0x94 from these before it is next used,
   2/w, 2/h, -2/d and -(near+far)/d as the spec) and +0x90 1 (GUESS: changed; every projection setter
   sets it, no reader found). Its caller swvCamera_SetParallel (BREW slot 46) refuses height <= 0 or
   aspectRatio <= 0 first (-1301, IllegalArgumentException, as the spec); near == far is not refused
   here (the spec: nothing is rendered; swvCamera_GetProjectionTransformValue raises -1000 for it,
   swvM3G_ReadCamera -1202). Evidence: 0x010221dc - 0x01022200 (`ldr ip, [sp, #4]` the fifth argument,
   `add r0, r0, #0xdc` / `stm r0, {r1, r2, r3, ip}`, `str r1, [r0, #-0x50]!` with 1, `str lr, [r0,
   #-4]!` with 0x31, `str r1, [r0, #8]`). */
void Camera::setParallel(float height, float aspectRatio, float nearDistance, float farDistance)
{
  this->height = height;
  this->aspectRatio = aspectRatio;
  near = nearDistance;
  far = farDistance;
  matrixStale = 1;
  projectionType = 0x31;
  field_90 = 1;
}

/* ==== 0x01022204  (file offset 0x22204)  swvCamera_SetPerspectiveValue =============================== */
/* JSR-184 1.1, Camera.setPerspective: stores the vertical field of view (+0xd8, degrees), the aspect
   ratio (+0xe0), near (+0xe4) and far (+0xe8) of the Camera camera (floats' bits), unchecked, then the
   projection type (+0x88) PERSPECTIVE 0x32 (50), +0x8c 1 (the matrix stale, as
   swvCamera_SetParallelValue) and +0x90 1 (GUESS: changed). Its caller swvCamera_SetPerspective (BREW
   slot 47) refuses any argument <= 0 or fovy >= 180 first (-1301, IllegalArgumentException, as the
   spec). Evidence: 0x01022204 - 0x01022230 (`str r1, [r0, #0xd8]`, `str r1, [r0, #0x8c]` with 1, `str
   r2, [r0, #0xe0]`, `str r3, [r0, #0xe4]`, `str ip, [r0, #0xe8]` the fifth argument, `mov lr, #0x32` /
   `str lr, [r0, #0x88]`, `str r1, [r0, #0x90]`). */
void Camera::setPerspective(float fovy, float aspectRatio, float nearDistance, float farDistance)
{
  this->fovy = fovy;
  matrixStale = 1;
  this->aspectRatio = aspectRatio;
  near = nearDistance;
  far = farDistance;
  projectionType = 0x32;
  field_90 = 1;
}

/* ==== 0x01022904  (file offset 0x22904)  swvCamera_SetAnimatedValue ================================== */
/* A routine Ghidra had no function for (ghidra_scripts/CreateHandWrittenFunctions.java creates it),
   reached through slot +0x1c of the Camera's first engine vtable, 0x01002810; written from its disassembly
   (0x01022904 - 0x010229e0). GUESS: name. The Camera's SetAnimatedValue (as swvObject3D_SetAnimatedValue):
   FAR_DISTANCE 0x107 into +0xe8 and NEAR_DISTANCE 0x10b into +0xe4, for a PERSPECTIVE camera (+0x88 0x32)
   one <= 0 made 0x00800000 (the smallest normal float; JSR-184 1.1, AnimationTrack.FAR_DISTANCE: the
   smallest representable positive number), for the others not clamped (as the spec); FIELD_OF_VIEW 0x108,
   for PARALLEL 0x31 the height +0xdc, one not above 0 made 0x377BA882 (about 1.5e-5), otherwise fovy +0xd8
   kept within (0, 180): one <= 0 made 0x377BA882, one >= 180 0x4333FFFF (the largest float below 180; the
   spec: clamped to (0, 180) for a perspective Camera, and for a parallel one non-positive values to the
   smallest positive number: the engine's smallest is its epsilon). Then +0x8c (the projection matrix
   stale) and +0x90 set. Any other property to the Node's (swvNode_SetAnimatedValue, a tail jump).
   Evidence: `subs ip, ip, #7` / `beq`, `cmp r1, #0x108` / `beq`, `subs ip, ip, #0xb` / `bne 0x0102277c`,
   `cmp r1, #0x32` / `bl 0x0103f59c` (swv_fcmp_c) / `strls r6` with r6 0x800000, `cmp r0, #0x31` / `ldrhi
   r6, [r5]`, `ldrlo` / `ldrhs` after `bl 0x0103f534` (swv_fcmp_b) with 180.0, `str r0, [r4, #0x8c]` / `str
   r0, [r4, #0x90]`; the literals 0x010229e4 - 0x010229ec. */
void Camera::setAnimated(int32 property, int32 components, const float *valuesFloats)
{
  Vec3 *values = (Vec3 *)valuesFloats;
  if (property == 0x107) {
    far = values->x;
    if (projectionType == 0x32 && (values->x <= 0))
      far = 1.1754944e-38f;
  }
  else if (property == 0x108) {
    if (projectionType == 0x31) {
      if (!(values->x <= 0))
        height = values->x;
      else
        height = 1.5e-05f;
    }
    else if ((values->x <= 0))
      fovy = 1.5e-05f;
    else if (!(values->x >= 180.0f))
      fovy = values->x;
    else
      fovy = 179.99998f;
  }
  else if (property == 0x10b) {
    near = values->x;
    if (projectionType == 0x32 && (values->x <= 0))
      near = 1.1754944e-38f;
  }
  else {
    Node::setAnimated(property, components, (const float *)valuesFloats);
    return;
  }
  matrixStale = 1;
  field_90 = 1;
}

/* ==== 0x010261E0  (file offset 0x261E0)  swvCamera_GetType =========================================== */
/* A routine Ghidra has no function for, reached only through the this-adjusting thunk at 0x01002848 (`sub
   r0, r0, #4` / `b`), slot +0x4 of the Camera's second engine vtable 0x01002818 (the object's +4; its
   first, 0x01002810: the destructor swvCamera_Destroy, slot +0x4 swvM3G_ReadCamera; the tables stored by
   swvCamera_Construct); written from its disassembly (0x010261e0 - 0x010261e4). GUESS: name. The Camera's
   getType: returns 5 (SWVT_CAMERA, SwerveObjectType; the M3G ObjectType of the class, M3G file format
   section 12). object is not read. Evidence: `mov r0, #0x5` / `bx lr`. */
int32 Camera::getType() const
{
  return SWVT_CAMERA;
}

/* ==== 0x010295AC  (file offset 0x295AC)  swvCamera_Construct ========================================= */
/* GUESS: name. The Camera constructor (swv_types.h, Camera): the Node part (swvNode_Construct; Ghidra had
   dropped its argument), the tables 0x01002810 at +0 and 8 bytes on at +4; the projection type (+0x88)
   PARALLEL 0x31 with the matrix stale (+0x8c 1) and +0x90 1, the projection matrix (+0x94) the identity
   (swv_Matrix4ConstructIdentity), fovy (+0xd8) 57.29578 (one radian in degrees), the height (+0xdc) 2.0,
   the aspect ratio (+0xe0) 1.0, near 1.0 and far -1.0 (+0xe4, +0xe8). JSR-184 1.1, Camera() wants GENERIC
   with the identity; a parallel projection of height 2, aspect 1, near 1 and far -1 is that identity (the
   z scale -2 / (far - near) = 1, the offset 0), so the two agree. Evidence: 0x010295ac - 0x01029614 (`mov
   r4, r0` / `bl 0x01029370`, the literal 0x01029618, `mov r0, #0x31` / `str r0, [r4, #0x88]`, `mov r0, #1`
   at #0x8c and #0x90, `add r0, r4, #0x94` / `mov r1, #0x3f` (not read) / `bl 0x01029620`, the literal
   0x0102961c 0x42652EE1 at #0xd8, `mov r0, #64, #8` (0x40000000) at #0xdc, 0x3f800000 at #0xe0 and #0xe4,
   `orr r0, r0, r0, lsl #8` (0xbf800000) at #0xe8, `mov r0, r4`). Returns the object (r0; the callers do
   not read it). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases
   with the others of its round, the same. */
Camera::Camera()
{
  projectionType = 0x31;
  matrixStale = 1;
  field_90 = 1;
  swv::matrix4ConstructIdentity(&projectionMatrix);
  fovy = 57.29578f;
  height = 2.0f;
  aspectRatio = 1.0f;
  near = 1.0f;
  far = -1.0f;
}

/* ==== 0x0102C41C  (file offset 0x2C41C)  swvCamera_Destroy =========================================== */
/* GUESS: name. A routine Ghidra has no function for, and which swv21brew.c lacked until now
   (CreateHandWrittenFunctions.java makes it), slot +0x0 of the engine vtable 0x01002810: the Camera's
   destructor (its tables stored by swvCamera_Construct). Its two tables stored again, then the Node part
   (swvNode_Destroy, the Node destructor, deleting 0) and, when deleting is set, the camera freed
   (helper_free's second entry, 0x0102990c; a tail jump at 0x0102c454). Evidence: 0x0102c41c - 0x0102c458
   (`str r0, [r4]` / `str r0, [r4, #4]`, `bl 0x0102c1dc`, `cmp r5, #0` / `bne 0x0102990c`; the literal
   0x0102c45c). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with
   the other nine, the same. */
Camera::~Camera()
{
}

/* ==== 0x0102E06C  (file offset 0x2E06C)  swvCamera_GetProjectionParams =============================== */
/* JSR-184 1.1, Camera.getProjection(float[]): ISwerveObject slot 43 (+0xac) of Camera (kh_types.h
   SwerveCameraVtbl): in an error frame, *pType = swvCamera_GetProjectionParamsValue (the projection type;
   params, of length floats, filled; -1301 when it is too short) on the native object (po->pNative, less 4
   when not NULL); returns 0, or on an error its result code (swv_ErrorToResult). Evidence: 0x0102e06c -
   0x0102e0d8 (the frame at sp, r1 / r2 kept for the `bl` 0x01010320, `str r0, [r7]`, `bl` 0x0103976c given
   setjmp's r0). Verified against the binary under emulation (unicorn, callees stubbed): 4,000 cases with
   the others of its round, the same. */
int32 api::Camera_GetProjectionParams(ISwerveObject *po, int32 length, float *params, int32 *pType)
{
  int32 result = 0;
  int32 error;
  const Camera *camera;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    camera = static_cast<Camera *>((RootInterface *)po->pNative);
    *pType = camera->getProjectionParams(length, params);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0102E0DC  (file offset 0x2E0DC)  swvCamera_GetProjectionTransform ============================ */
/* JSR-184 1.1, Camera.getProjection(Transform): ISwerveObject slot 44 (+0xb0) of Camera (kh_types.h
   SwerveCameraVtbl): in an error frame, *pType = swvCamera_GetProjectionTransformValue on the native
   object (po->pNative, less 4 when not NULL) with the Transform's native object (NULL for no Transform,
   which only reads the type, as the spec); returns 0, or on an error its result code (swv_ErrorToResult).
   Evidence: 0x0102e0dc - 0x0102e14c (the frame at sp + 4, `movs r1, r5` / `ldrne r1, [r5, #4]` / `cmp r1,
   #0` / `subne r1, r1, #4`, `bl` 0x010102c8, `str r0, [r7]`). Verified against the binary under emulation
   (unicorn, callees stubbed): 4,000 cases with the others of its round, the same. */
int32 api::Camera_GetProjectionTransform(ISwerveObject *po, ISwerveObject *transform, int32 *pType)
{
  int32 result = 0;
  int32 error;
  Camera *camera;
  Transform *matrix;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    camera = static_cast<Camera *>((RootInterface *)po->pNative);
    matrix = (Transform *)(transform != NULL ? static_cast<Transform *>((RootInterface *)transform->pNative) : NULL);
    *pType = camera->getProjectionTransform(matrix);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0102E1B0  (file offset 0x2E1B0)  swvCamera_SetGeneric ======================================== */
/* JSR-184 1.1, Camera.setGeneric: ISwerveObject slot 45 (+0xb4) of Camera (kh_types.h SwerveCameraVtbl):
   in an error frame, -1302 (NullPointerException, as the spec) for no Transform (or one without a native
   object), then swvCamera_SetGenericValue (which also refuses a singular matrix, -1301) on the native
   object (po->pNative, less 4 when not NULL); returns 0, or on an error its result code
   (swv_ErrorToResult). Evidence: 0x0102e1b0 - 0x0102e22c (`movs r0, r5` / `ldrne r0, [r5, #4]` / `movs r5,
   r0` / `subne r5, r0, #4`, `cmp r5, #0` / `ldreq r0` / `bleq 0x0102f7e0`, `bl 0x01020da0`). Verified
   against the binary under emulation (unicorn, callees stubbed): 4,000 cases with the others of its round,
   the same. */
int32 api::Camera_SetGeneric(ISwerveObject *po, ISwerveObject *transform)
{
  int32 result = 0;
  int32 error;
  Camera *camera;
  const Transform *matrix;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    camera = static_cast<Camera *>((RootInterface *)po->pNative);
    matrix = (Transform *)(transform != NULL ? static_cast<Transform *>((RootInterface *)transform->pNative) : NULL);
    if (matrix == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    camera->setGeneric(matrix);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0102E234  (file offset 0x2E234)  swvCamera_SetParallel ======================================= */
/* JSR-184 1.1, Camera.setParallel: ISwerveObject slot 46 (+0xb8) of Camera (kh_types.h SwerveCameraVtbl):
   in an error frame, each float checked by swv_CheckFloat (error -1001 for a denormal, an infinity or a
   NaN), -1301 (IllegalArgumentException, as the spec) unless height > 0 and aspectRatio > 0 (swv_fcmp_c
   against swv_CheckFloat(0), `hs`: !FLOAT_LT), then swvCamera_SetParallelValue on the native object
   (po->pNative, less 4 when not NULL); returns 0, or on an error its result code (swv_ErrorToResult).
   Evidence: 0x0102e234 - 0x0102e310 (farDistance from the stack, `ldr r8, [sp, #0xb0]`; `bl 0x0102ed04` on
   r5, then on 0, `bl 0x0103f59c` / `movhs r0, sl` / `blhs 0x0102f7e0`, the same for r6; then on fp and r8,
   `str r0, [sp]` / `bl 0x010221dc`). Verified against the binary under emulation (unicorn, callees
   stubbed): 4,000 cases with the others of its round, the same. */
int32 api::Camera_SetParallel(ISwerveObject *po, float height, float aspectRatio, float nearDistance, float farDistance)
{
  int32 result = 0;
  int32 error;
  Camera *camera;
  float zero;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    camera = static_cast<Camera *>((RootInterface *)po->pNative);
    height = swv::checkFloat(height);
    zero = swv::checkFloat(0.0f);
    if (!(zero < height))
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    aspectRatio = swv::checkFloat(aspectRatio);
    zero = swv::checkFloat(0.0f);
    if (!(zero < aspectRatio))
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    nearDistance = swv::checkFloat(nearDistance);
    farDistance = swv::checkFloat(farDistance);
    camera->setParallel(height, aspectRatio, nearDistance, farDistance);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0102E318  (file offset 0x2E318)  swvCamera_SetPerspective ==================================== */
/* JSR-184 1.1, Camera.setPerspective: ISwerveObject slot 47 (+0xbc) of Camera (kh_types.h
   SwerveCameraVtbl): in an error frame, each float checked by swv_CheckFloat (error -1001 for a denormal,
   an infinity or a NaN), -1301 (IllegalArgumentException, as the spec) unless 0 < fovy < 180 (180.0
   checked too) and the aspect ratio, near and far are above 0 (swv_fcmp_c against swv_CheckFloat(0), `hs`:
   !FLOAT_LT; swv_fcmp_b against 180, `bhi`: FLOAT_GT), then swvCamera_SetPerspectiveValue on the native
   object (po->pNative, less 4 when not NULL); returns 0, or on an error its result code
   (swv_ErrorToResult). Evidence: 0x0102e318 - 0x0102e440 (`bl 0x0103f59c` / `bhs 0x0102e39c` (the throw),
   `ldr r0, [pc, #0xb8]` (0x43340000) / `bl 0x0102ed04` / `bl 0x0103f534` / `bhi 0x0102e3a4`, then three
   `bl 0x0102ed04` / `bl 0x0103f59c` / `blhs 0x0102f7e0`, `str r8, [sp]` / `bl 0x01022204`). Verified
   against the binary under emulation (unicorn, callees stubbed): 4,000 cases with the others of its round,
   the same. */
int32 api::Camera_SetPerspective(ISwerveObject *po, float fovy, float aspectRatio, float nearDistance, float farDistance)
{
  int32 result = 0;
  int32 error;
  Camera *camera;
  float limit;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    camera = static_cast<Camera *>((RootInterface *)po->pNative);
    fovy = swv::checkFloat(fovy);
    limit = swv::checkFloat(0.0f);
    if (!(limit < fovy) ||
        (limit = swv::checkFloat(180.0f), !(limit > fovy))) swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    aspectRatio = swv::checkFloat(aspectRatio);
    limit = swv::checkFloat(0.0f);
    if (!(limit < aspectRatio))
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    nearDistance = swv::checkFloat(nearDistance);
    limit = swv::checkFloat(0.0f);
    if (!(limit < nearDistance))
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    farDistance = swv::checkFloat(farDistance);
    limit = swv::checkFloat(0.0f);
    if (!(limit < farDistance))
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    camera->setPerspective(fovy, aspectRatio, nearDistance, farDistance);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

}   /* namespace swv */
