/* transformable.cpp - Transformable */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01003604  (file offset 0x03604)  swvTransformable_UnshareComponents ========================== */
/* GUESS: name. Gives a Transformable (its flags byte +0x1c bit 1 set: GUESS: its component block, +0x20,
   still a shared default) a component block of its own (swv_types.h, Transformable): a new 0x70-byte block
   (swv_New) with the translation 0, the orientation the identity quaternion (+0x24 1.0), the scale 1.0
   (+0xc .. +0x14), the old block's generic matrix pointer (+0x28) and the composite matrix (+0x2c) the
   identity (swv_Matrix4SetIdentity; its classification word +0x6c already 0x20), then the flags byte set
   to 4. A NULL block (no memory) is stored and written through all the same (as the binary). The new block
   is read once: the binary reloads it from +0x20 before each store, and nothing between changes it. Ghidra
   had added three arguments (r1 .. r3, not read). Callers: the Transformable setters
   (swvTransformable_PostRotateQuaternion, swvTransformable_PreRotateQuaternion, swvTransformable_CopyFrom,
   swvTransformable_ScaleValue, swvTransformable_SetMatrix, swvTransformable_SetOrientationQuaternion,
   swvLight_SetAnimatedValue (twice), swvTransformable_SetScaleValue, swvTransformable_SetTranslationValue,
   swvTransformable_TranslateValue). Evidence: 0x01003604 - 0x0100369c (`ldr r0, [r0, #0x20]` / `ldr r5,
   [r0, #0x28]`, `mov r0, #0x70` / `bl 0x0102cc00` / `movs r3, r0` / `beq`, the nine `str r1, [r3, #N]` of
   0, `str r1, [r3, #0x24]` (1.0), `str r1, [r0, #0x6c]` (0x20), `str r3, [r4, #0x20]`, the three 1.0 at
   +0xc .. +0x14, `str r5, [r0, #0x28]`, `add r0, r0, #0x2c` / `bl 0x01012568`, `mov r0, #4` / `strb r0,
   [r4, #0x1c]`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with
   the others of its round, the same. */
void Transformable::unshareComponents()
{
  uint32 generic = (uint32)components->generic;
  TransformComponents *block = (TransformComponents *)(operator new(0x70));
  int32 i;

  if (block != NULL) {
    for (i = 0; i < 9; i++)
      ((uint32 *)block)[i] = 0;
    block->orientation[3] = 1.0f;
    block->composite.flags = 0x20;
  }
  components = block;
  block->scale.x = 1.0f;
  block->scale.y = 1.0f;
  block->scale.z = 1.0f;
  block->generic = (Matrix4 *)generic;
  swv::matrix4SetIdentity(&block->composite);
  flags = 4;
}

/* ==== 0x01006B38  (file offset 0x06B38)  swvTransformable_CopyFrom =================================== */
/* GUESS: name. Makes a Transformable a copy of source (JSR-184 1.1, Object3D.duplicate, the Transformable
   part; Node and Texture2D build on it): the Object3D part (swvObject3D_CopyFrom); then, unless source's
   component block is shared (flags +0x1c, 0x2; the block is then taken as it is with the flags), the
   copy's own block made unshared first (swvTransformable_UnshareComponents) and source's translation,
   scale (swv_Vec3Copy), orientation (swv_Vec4Copy) and the matrix at +0x2c (swv_Matrix4Assign) copied into
   it; the generic matrix (+0x28, a 0x44-byte matrix) freed when the copy owned one (0x4 clear;
   helper_free) and then either shared with source (source's 0x4 set) or copied into a new one
   (swv_New(0x44), swv_Matrix4Copy). The flags byte is copied last. Returns transformable. Ghidra had
   dropped the arguments of the first call (restored). Called by swvNode_CopyFrom and the Texture2D
   duplicate (swvTexture2D_Clone). Evidence: 0x01006b38 - 0x01006c18 (`bl 0x01006518`, `ldrb r0, [r5,
   #0x1c]` / `tst r0, #2` / `bne`, `blne 0x01003604`, `bl 0x010279d0` twice, `bl 0x01027a30`, `bl
   0x01027acc` on +0x2c, `tst r0, #4` / `blne 0x01029910`, `ldrne` / `strne` +0x28, `mov r0, #0x44` / `bl
   0x0102cc00` / `blne 0x010296e8`, `strb r0, [r4, #0x1c]`, `mov r0, r4`; r1 = 0 for swv_New, not read).
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
Transformable *Transformable::copyFrom(Transformable *source)
{
  Matrix4 *matrix;

  Object3D::copyFrom(source);
  if ((source->flags & 2) == 0) {
    if ((flags & 2) != 0)
      unshareComponents();
    swv::vec3Copy((Vec3 *)components, (const Vec3 *)source->components);
    swv::vec3Copy(&components->scale, &source->components->scale);
    swv::vec4Copy(components->orientation, source->components->orientation);
    swv::matrix4Assign(&components->composite, &source->components->composite);
    if ((flags & 4) == 0 && components->generic != NULL)
      operator delete(components->generic);
    if ((source->flags & 4) != 0)
      components->generic = source->components->generic;
    else {
      matrix = (Matrix4 *)(operator new(0x44));
      if (matrix != NULL)
        swv::matrix4Copy(matrix, source->components->generic);
      components->generic = matrix;
    }
  }
  flags = source->flags;
  return this;
}

/* ==== 0x0100F654  (file offset 0x0F654)  swvTransformable_ToTransform ================================ */
/* GUESS: name. A Transformable's composite transform (JSR-184 1.1, Transformable.getCompositeTransform: C
   = T R S M) built into a Transform's matrix (+0xc) from its component block (+0x20; swv_types.h,
   Transformable): the translation T (the block's +0, swv_Matrix4ConstructTranslation in a stack matrix)
   copied in (swv_Matrix4Assign), then post-multiplied (swv_Matrix4PostMultiply) by the orientation R (the
   quaternion at +0x18, swv_QuaternionToMatrix into the same stack matrix, its classification word set to
   0x20 first), the scale S (+0xc .. +0x14, swv_Matrix4ConstructScale in a second one) and the generic
   matrix M (the block's +0x28 points to it). Unlike swvTransformable_UpdateComposite the rotation is made
   even for w 1.0 or -1.0 (swv_QuaternionToMatrix then makes the identity). The block pointer is read once:
   the binary reloads it, and no callee changes it. Only swvTransformable_GetCompositeTransform calls it.
   Evidence: 0x0100f654 - 0x0100f6d4 (`add r4, r1, #0xc`, `ldr r1, [r0, #0x20]` / `add r0, sp, #0x48` / `bl
   0x01029650`, `bl 0x01027acc`, `mov r0, #0x20` / `str r0, [sp, #0x88]`, `add r0, r0, #0x18` / `bl
   0x010148c8`, `bl 0x010275fc`, `add r0, r0, #0xc` / `ldm r0, {r1, r2, r3}` / `add r0, sp, #4` / `bl
   0x01029724`, `bl 0x010275fc`, `ldr r1, [r0, #0x28]` / `bl 0x010275fc`). Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
void Transformable::toTransform(uint8 *transform)
{
  Matrix4 scaling;
  Matrix4 matrix;
  TransformComponents *block = components;
  Matrix4 *composite = (Matrix4 *)(transform + 0xc);

  swv::matrix4ConstructTranslation(&matrix, (const Vec3 *)block);
  swv::matrix4Assign(composite, &matrix);
  matrix.flags = 0x20;
  swv::quaternionToMatrix(block->orientation, &matrix);
  swv::matrix4PostMultiply(composite, &matrix);
  swv::matrix4ConstructScale(&scaling, block->scale.x, block->scale.y, block->scale.z);
  swv::matrix4PostMultiply(composite, &scaling);
  swv::matrix4PostMultiply(composite, block->generic);
}

/* ==== 0x0100F8F8  (file offset 0x0F8F8)  swvTransformable_CompositeMatrix ============================ */
/* GUESS: name. A Transformable's composite matrix (T R S M), brought up to date
   (swvTransformable_UpdateComposite; Ghidra had dropped its argument) and returned: its component block's
   (+0x20) +0x2c. swvTransformable_GetCompositeMatrix is the same with the update made twice. Callers:
   swvNode_TransformTo (each node's transform on the way to the common ancestor). Evidence: 0x0100f8f8 -
   0x0100f90c (`mov r4, r0` / `bl 0x010183b0`, `ldr r0, [r4, #0x20]` / `add r0, r0, #0x2c`). Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its
   round, the same. */
Matrix4 *Transformable::compositeMatrix()
{
  updateComposite();
  return (Matrix4 *)(&components->composite);
}

/* ==== 0x01010924  (file offset 0x10924)  swvTransformable_GetMatrix ================================== */
/* GUESS: name. A Transformable's generic matrix (JSR-184 1.1, Transformable.getTransform: M, the matrix
   setTransform gives) copied into a native Transform: the component block's (+0x20) matrix pointer (+0x28)
   copied into the Transform's matrix (+0xc) by swv_Matrix4Assign (a tail jump in the binary). Returns the
   Transform's matrix (swv_Matrix4Assign's value). Called by swvTransformable_GetTransform. Evidence:
   0x01010924 - 0x01010934 (`ldr r0, [r0, #0x20]`, `ldr r1, [r0, #0x28]`, `add r0, r2, #0xc`, `b
   0x01027acc`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases,
   the same. */
Matrix4 *Transformable::getMatrix(uint8 *transform) const
{
  return swv::matrix4Assign((Matrix4 *)(transform + 0xc), components->generic);
}

/* ==== 0x010123DC  (file offset 0x123DC)  swvTransformable_IsAnimatable =============================== */
/* GUESS: name. A Transformable's IsAnimatable(property), its engine vtable +0x20
   (swvObject3D_AddAnimationTrackValue, JSR-184 1.1, Object3D.addAnimationTrack, asks it): 1 for the
   properties it adds, SWV_ANIMATED_TRANSFORMABLE (ORIENTATION, SCALE, TRANSLATION), else its base class's
   answer, swvObject3D_IsAnimatable (1 when that is not 0). The bit is 1 << (property - 0xff), a register
   shift: 0 from 32 up. The mask is the properties JSR-184 1.1, AnimationTrack's fields give Transformable.
   Evidence: 0x010123dc - 0x01012408 (`sub r2, r1, #0xff` / `mov r2, r3, lsl r2`, `ldr r3, [0x010123ec]` /
   `tst r2, r3`, `bl` the base at 0x010123f8 with r0 and r1 as they came; Ghidra had dropped them). */
int32 Transformable::isAnimatable(int32 property) const
{
  uint32 shift = ((uint32)property - 0xff) & 0xff;
  int32 animatable;

  if (shift < 32 && ((uint32)1 << shift & SWV_ANIMATED_TRANSFORMABLE) != 0)
    animatable = 1;
  else
    animatable = Object3D::isAnimatable(property) != 0;
  return animatable;
}

/* ==== 0x01017254  (file offset 0x17254)  swvTransformable_PostRotateQuaternion ======================= */
/* GUESS: name. A Transformable's orientation R (its component block's quaternion, +0x18; swv_types.h,
   Transformable) made R Q (JSR-184 1.1, Transformable.postRotate, the quaternion Q made from the angle and
   axis by its caller): a shared block made its own first (swvTransformable_UnshareComponents, when the
   flags byte +0x1c has bit 1), the product (swv_QuaternionMultiply) normalized (swv_QuaternionNormalize),
   then the object's engine virtual call slot +0x24 (for the Node classes 0x01021ea8: GUESS: the
   transform-changed notice, which sets the dirty bit, +0x1c bit 0, and goes on to
   swvNode_MarkTransformChanged unless the node's +0x3d bit 3 is set) as a tail jump. Its r0 is whatever
   that slot leaves, which the callers do not read: void. The block pointer is read again after each call.
   Only swvTransformable_PostRotate calls it. Evidence: 0x01017254 - 0x010172a4 (`ldrb r0, [r0, #0x1c]` /
   `tst r0, #2` / `blne 0x01003604`, `ldr r0, [r4, #0x20]` / `add r0, r0, #0x18` / `bl 0x010272f4`, `bl
   0x01015128`, `ldr r1, [r4]` / `ldr r2, [r1, #0x24]` / `add r1, r2, r1` / `bx r1`). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same.
   */
void Transformable::postRotateQuaternion(const float *quaternion)
{
  if ((flags & 2) != 0)
    unshareComponents();
  swv::quaternionMultiply((components->orientation), quaternion);
  swv::quaternionNormalize((components->orientation));
  this->transformChanged();
}

/* ==== 0x01017840  (file offset 0x17840)  swvTransformable_PreRotateQuaternion ======================== */
/* GUESS: name. A Transformable's orientation R (its component block's quaternion, +0x18; swv_types.h,
   Transformable) made Q R (JSR-184 1.1, Transformable.preRotate, the quaternion Q made from the angle and
   axis by its caller): a shared block made its own first (swvTransformable_UnshareComponents, when the
   flags byte +0x1c has bit 1), the product (swv_QuaternionPreMultiply) normalized
   (swv_QuaternionNormalize), then the object's engine virtual call slot +0x24 (for the Node classes
   0x01021ea8: GUESS: the transform-changed notice, which sets the dirty bit, +0x1c bit 0, and goes on to
   swvNode_MarkTransformChanged unless the node's +0x3d bit 3 is set) as a tail jump. Its r0 is whatever
   that slot leaves, which the callers do not read: void. The block pointer is read again after each call.
   Only swvTransformable_PreRotate calls it. Evidence: 0x01017840 - 0x01017890 (`ldrb r0, [r0, #0x1c]` /
   `tst r0, #2` / `blne 0x01003604`, `ldr r0, [r4, #0x20]` / `add r0, r0, #0x18` / `bl 0x010172fc`, `bl
   0x01015128`, `ldr r1, [r4]` / `ldr r2, [r1, #0x24]` / `add r1, r2, r1` / `bx r1`). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same.
   */
void Transformable::preRotateQuaternion(const float *quaternion)
{
  if ((flags & 2) != 0)
    unshareComponents();
  swv::quaternionPreMultiply((components->orientation), quaternion);
  swv::quaternionNormalize((components->orientation));
  this->transformChanged();
}

/* ==== 0x010183B0  (file offset 0x183B0)  swvTransformable_UpdateComposite ============================ */
/* GUESS: name. Rebuilds a Transformable's composite matrix (JSR-184 1.1,
   Transformable.getCompositeTransform: C = T R S M) while its dirty bit (+0x1c bit 0) is set, into its
   component block (+0x20; swv_types.h, Transformable) at +0x2c: the generic matrix M (the block's +0x28
   points to it) copied in (swv_Matrix4Assign), the scale S (+0xc .. +0x14) applied (swv_Matrix4Scale), the
   orientation R (the quaternion at +0x18, made a matrix by swv_QuaternionToMatrix in a stack matrix whose
   classification word is 0x20) multiplied in (swv_Matrix4PreMultiply) unless its w (+0x24) is 1.0 or -1.0
   (no rotation; swv_fcmp_a, common.h's FLOAT_EQ), and the translation T (+0 .. +8) applied
   (swv_Matrix4Translate); then the bit cleared. The block pointer is read once: the binary reloads it
   before each step, and no callee changes it. Callers: swvTransformable_CompositeMatrix,
   swvNode_WorldMatrix, swvTransformable_GetCompositeMatrix and the pick (swvPicker_PickNode). Evidence:
   0x010183b0 - 0x01018458 (`ldrb r0, [r0, #0x1c]` / `tst r0, #1` / `beq`, `ldr r1, [r0, #0x28]!` / `add
   r0, r0, #4` / `bl 0x01027acc`, `add r0, r0, #0xc` / `ldm r0!, {r1, r2, r3}` / `add r0, r0, #0x14` / `bl
   0x0101da90`, `mov r1, #0x3f800000` / `bl 0x0103f428` / `blne 0x0103f428` (-1.0, the literal 0x0101845c)
   / `beq`, `mov r0, #0x20` / `str r0, [sp, #0x44]`, `bl 0x010148c8`, `bl 0x0101749c`, `ldm r0!, {r1, r2,
   r3}` / `add r0, r0, #0x20` / `bl 0x01025d38`, `bic r0, r0, #1`). Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
void Transformable::updateComposite()
{
  Matrix4 rotation;
  TransformComponents *block;

  if ((flags & 1) == 0)
    return;
  block = components;
  swv::matrix4Assign(&block->composite, block->generic);
  swv::matrix4Scale(&block->composite, block->scale.x, block->scale.y, block->scale.z);
  if (!(block->orientation[3] == 1.0f) &&
      !(block->orientation[3] == -1.0f)) {
    rotation.flags = 0x20;
    swv::quaternionToMatrix(block->orientation, &rotation);
    swv::matrix4PreMultiply(&block->composite, &rotation);
  }
  swv::matrix4Translate(&block->composite, block->translation.x, block->translation.y, block->translation.z);
  flags &= 0xfe;
}

/* ==== 0x0101D974  (file offset 0x1D974)  swvTransformable_ScaleValue ================================= */
/* JSR-184 1.1, Transformable.scale, native (GUESS: name): multiplies the scale S (the component block's
   +0xc .. +0x14) by vector, unless each component within the epsilon of 1.0 (|s - 1|, swv_fsub) (the
   epsilon 0x377ba882, about 1.5e-5; swv_fcmp_b, a NaN counting as within): a shared component block made
   its own first (swvTransformable_UnshareComponents, the flags byte +0x1c bit 1), each component scaled
   (swv_fmul), then the object's engine vtable +0x24 (the transform-changed notice, a tail jump). Its
   caller is swvTransformable_Scale. Returns nothing. Evidence: 0x0101d974 - 0x0101da40 (`mov r6,
   #0x3f800000`, `ldr r7, [pc, #0xb0]` the epsilon, three `bl 0x0103f064` / `bic r0, r0, #0x80000000` / `bl
   0x0103f534` / `bhi`, `bls` out, `blne 0x01003604`, `add r6, r0, #0xc`, three `bl 0x0103f604` / `str`,
   `ldr r2, [r1, #0x24]` / `bx r1`). Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases, the same. */
void Transformable::scale(const float *vector)
{
  float epsilon = 1.5e-05f;
  float value;
  float *block;
  int32 i;

  for (i = 0; i < 3; i++)
    if ((value = Math::fabsf((vector[i] - 1.0f)), Math::floatBits(value) <= 0x7f800000 && value > epsilon))
      break;
  if (i == 3)
    return;
  if ((flags & 2) != 0)
    unshareComponents();
  block = (float *)((uint32 * ) & components->scale);
  for (i = 0; i < 3; i++)
    block[i] = (vector[i] * block[i]);
  /* engine virtual call, slot +0x24, a tail jump: the transform-changed notice (the Node classes'
     0x01021ea8) */
  this->transformChanged();
}

/* ==== 0x0101EE08  (file offset 0x1EE08)  swvM3G_ReadTransformable ==================================== */
/* M3G file format section 11.26, Transformable (no ObjectType of its own): reads the Transformable part of
   a record into the native object: the Object3D part (swvM3G_ReadObject3D); with hasComponentTransform (a
   Boolean, swvM3G_ReadBoolean) the translation (swvTransformable_SetTranslationValue) and the scale
   (swvTransformable_SetScaleValue) (Vector3Ds, swvM3G_ReadVector3D, into one zeroed stack vector), the
   orientation angle (Float32, swvM3G_ReadFloat32, times 0x3C8EFA35, pi / 180: degrees to radians) and axis
   (a zeroed Vector3D), error -1301 (IllegalArgumentException, as Transformable.setOrientation) for a
   non-zero angle about a zero axis, turned into a quaternion (swvQuaternion_SetAngleAxis) and set
   (swvTransformable_SetOrientationQuaternion); with hasGeneralTransform the transform (a Matrix,
   swvM3G_ReadMatrix, which also classifies it in its word 16; set by swvTransformable_SetMatrix).
   Last the object's virtual slot +0x24 (a tail jump; what it returns, if anything, is left in r0, which
   the callers do not read). Called for their Transformable part by swvM3G_ReadNode and
   swvM3G_ReadTexture2D. Evidence: 0x0101ee08 - 0x0101ef38 (r0 and r1 kept for swvM3G_ReadObject3D: Ghidra
   had dropped them; the 0x44-byte frame: the matrix at sp, the quaternion at sp + 0x1c, the axis at sp +
   0x2c, the vector at sp + 0x38, the matrix's word 16 being the vector's last; `bl 0x0103f428`
   (swv_fcmp_a) / `beq` past the axis tests, `moveq` / `bleq` for each; `bx r1` the slot). */
void Transformable::read(M3GRecord *stream)
{
  Matrix4 matrix;
  float orientation[4];
  float axis[3];
  float vector[3];
  float angle;

  Object3D::read(stream);
  if (stream->readBoolean() != 0) {
    vector[0] = 0;
    vector[1] = 0;
    vector[2] = 0;
    stream->readVector3D(vector);
    setTranslation((const Vec3 *)vector);
    stream->readVector3D(vector);
    setScale((const Vec3 *)vector);
    angle = (stream->readFloat32() * 0.0174532924f);
    axis[0] = 0;
    axis[1] = 0;
    axis[2] = 0;
    stream->readVector3D(axis);
    if (!(angle == 0) &&
        (axis[0] == 0) &&
        (axis[1] == 0) &&
        (axis[2] == 0))
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    swv::quaternionSetAngleAxis(orientation, angle, axis);
    setOrientationQuaternion(orientation);
  }
  if (stream->readBoolean() != 0) {
    matrix.flags = 0x20;
    stream->readMatrix(&matrix);
    setMatrix(&matrix);
  }
  /* engine virtual call, slot +0x24 (a tail jump) */
  this->transformChanged();
}

/* ==== 0x01020D0C  (file offset 0x20D0C)  swvTransformable_SetMatrix ================================== */
/* GUESS: name. Sets the generic matrix M of a Transformable (JSR-184 1.1, Transformable.setTransform; M is
   the component block's +0x28; swv_types.h, Transformable): with shared components (the flags byte +0x1c
   bit 1) nothing when the new matrix's classification (+0x40) has 0x20 (GUESS: the identity's bit: a
   shared block keeps the shared identity), else the block made its own first
   (swvTransformable_UnshareComponents); then without a matrix of its own yet (bit 2) a new one allocated
   (swv_New(0x44)), copied from matrix (swv_Matrix4Copy) and stored, bit 2 cleared, else the matrix
   assigned (swv_Matrix4Assign); last the object's engine vtable +0x24 (the transform-changed notice, a
   tail jump). Callers: swvM3G_ReadTransformable (the matrix it read) and
   swvTransformable_SetTransformValue (a tail jump: the Transform's matrix or the identity). Returns
   nothing. Evidence: 0x01020d0c - 0x01020d9c (`ldrb r0, [r0, #0x1c]` / `tst r0, #2`, `ldr r0, [r6, #0x40]`
   / `tst r0, #0x20` / `popne`, `bl 0x01003604`, `tst r0, #4`, `mov r0, #0x44` / `bl 0x0102cc00` / `blne
   0x010296e8`, `str r5, [r0, #0x28]`, `bic r0, r0, #4`, `ldr r0, [r0, #0x28]` / `bl 0x01027acc`, `ldr r2,
   [r1, #0x24]` / `bx r1`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000
   cases, the same. */
void Transformable::setMatrix(const Matrix4 *matrix)
{
  Matrix4 *copy;

  if ((flags & 2) != 0) {
    if ((matrix->flags & 0x20) != 0)
      return;
    unshareComponents();
  }
  if ((flags & 4) != 0) {
    copy = (Matrix4 *)(operator new(0x44));
    if (copy != NULL)
      swv::matrix4Copy(copy, matrix);
    components->generic = copy;
    flags = (uint8)(flags & ~4);
  }
  else
    swv::matrix4Assign(components->generic, matrix);
  /* engine virtual call, slot +0x24, a tail jump: the transform-changed notice (the Node classes'
     0x01021ea8) */
  this->transformChanged();
}

/* ==== 0x01021E94  (file offset 0x21E94)  swvTransformable_TransformChanged =========================== */
/* Reached only through the engine vtables (slot +0x24 of the Transformable's and the Texture2D's,
   0x0100226C and 0x01001F10); written from its disassembly. GUESS: name. The transform-changed notice
   the setters of the transform components (swvTransformable_SetOrientationValue and the others) give as
   a tail jump: sets the flags byte's (+0x1c) bit 0 (GUESS: the composite transform is stale) unless bit 1
   (GUESS: the components are shared) is set. swvNode_TransformChanged is the Node classes' version.
   Ghidra had no function here (after swvAppearance_SetMaterialValue; ghidra_scripts/
   CreateHandWrittenFunctions.java creates it). Evidence: 0x01021e94 - 0x01021ea4 (`ldrb r1, [r0, #0x1c]` /
   `tst r1, #2` / `orreq r1, r1, #1` / `strbeq r1, [r0, #0x1c]` / `bx lr`). */
void Transformable::transformChanged()
{
  if ((flags & 2) == 0)
    flags |= 1;
}

/* ==== 0x01022140  (file offset 0x22140)  swvTransformable_SetOrientationQuaternion =================== */
/* GUESS: name. Sets a Transformable's orientation (its component block's quaternion, +0x18; swv_types.h,
   Transformable) to quaternion: nothing when it is that already (swv_Vec4Equal, bit for bit); else a
   shared block made its own first (swvTransformable_UnshareComponents, when the flags byte +0x1c has bit
   1), the quaternion copied (swv_Vec4Copy), then the object's engine virtual call slot +0x24 (for the Node
   classes 0x01021ea8: GUESS: the transform-changed notice) as a tail jump (0x01022198). Its r0 is 0 or
   whatever that slot leaves, which the callers do not read: void. The block pointer is read again after
   each call. Called by swvNode_AlignOne, swvM3G_ReadTransformable (the orientation),
   swvLight_SetAnimatedValue (the animated ORIENTATION, 0x10c) and the other setters. Evidence: 0x01022140
   - 0x0102219c (`ldr r0, [r0, #0x20]` / `add r0, r0, #0x18` / `bl 0x0102c620` / `rsbs r0, r0, #1` / `beq`,
   `ldrb r0, [r4, #0x1c]` / `tst r0, #2` / `blne 0x01003604`, `bl 0x01027a30`, `ldr r2, [r1, #0x24]` / `add
   r1, r2, r1` / `bx r1`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000
   cases with the others of its round, the same. */
void Transformable::setOrientationQuaternion(const float *quaternion)
{
  if (swv::vec4Equal((components->orientation), quaternion) == 1)
    return;
  if ((flags & 2) != 0)
    unshareComponents();
  swv::vec4Copy((components->orientation), quaternion);
  /* engine virtual call, slot +0x24, a tail jump: the transform-changed notice (the Node classes'
     0x01021ea8) */
  this->transformChanged();
}

/* ==== 0x01022694  (file offset 0x22694)  swvTransformable_SetAnimatedValue =========================== */
/* A routine Ghidra had pasted into swvNode_SetAnimatedValue
   (ghidra_scripts/CreateHandWrittenFunctions.java creates it and marks that function's jump to it,
   0x010227bc, a tail call); written from its disassembly (0x01022694 - 0x010226f8). GUESS: name. The
   Transformable's SetAnimatedValue (as swvObject3D_SetAnimatedValue; the Transformable has no table of its
   own: Texture2D's and Node's pass to it): ORIENTATION 0x10c, swv_QuaternionNormalize on the values
   (GUESS: the quaternion normalized), then swvTransformable_SetOrientationQuaternion (GUESS: the
   orientation set); SCALE 0x10e to swvTransformable_SetScaleValue and TRANSLATION 0x113 to
   swvTransformable_SetTranslationValue (tail jumps); any other to swvObject3D_SetAnimatedValue (a tail
   jump). Evidence: `cmp r1, #0x10c` / `beq`, `bl 0x01015128`, `bl 0x01022140`, `subs ip, ip, #0xe` / `beq
   0x01022bfc`, `subs ip, ip, #0x13` / `beq 0x010239a4`, `bne 0x010224fc`. */
void Transformable::setAnimated(int32 property, int32 components, const float *valuesFloats)
{
  Vec3 *values = (Vec3 *)valuesFloats;
  if (property == 0x10c) {
    swv::quaternionNormalize((float *)values);
    setOrientationQuaternion((const float *)values);
  }
  else if (property == 0x10e)
    setScale(values);
  else if (property == 0x113)
    setTranslation(values);
  else
    Object3D::setAnimated(property, components, (const float *)valuesFloats);
}

/* ==== 0x01022BFC  (file offset 0x22BFC)  swvTransformable_SetScaleValue ============================== */
/* JSR-184 1.1, Transformable.setScale, native (GUESS: name): sets the scale S (the component block's +0xc,
   three floats; swv_types.h, Transformable) to vector: nothing when it does not differ (swv_Vec3Differs:
   within the epsilon); else a shared block made its own first (swvTransformable_UnshareComponents, the
   flags byte +0x1c bit 1), the vector copied (swv_Vec3Copy), then the object's engine vtable +0x24 (the
   transform-changed notice, a tail jump). Callers: swvM3G_ReadTransformable,
   swvTransformable_SetAnimatedValue (a tail jump) and its BREW-facing setter. Returns nothing. Evidence:
   0x01022bfc - 0x01022c58 (`ldr r0, [r0, #0x20]` / `add r0, r0, #0xc` / `bl 0x0102cb6c` / `beq`, `tst r0,
   #2` / `blne 0x01003604`, `add r0, r0, #0xc` / `bl 0x010279d0`, `ldr r2, [r1, #0x24]` / `bx r1`).
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void Transformable::setScale(const Vec3 *vector)
{
  if (swv::vec3Differs(&components->scale, vector) == 0)
    return;
  if ((flags & 2) != 0)
    unshareComponents();
  swv::vec3Copy(&components->scale, vector);
  /* engine virtual call, slot +0x24, a tail jump: the transform-changed notice (the Node classes'
     0x01021ea8) */
  this->transformChanged();
}

/* ==== 0x01023944  (file offset 0x23944)  swvTransformable_SetTransformValue ========================== */
/* JSR-184 1.1, Transformable.setTransform(Transform transform), native (GUESS: name): the matrix is
   transform's (its +0xc, 17 words with the classification) or, for NULL, the engine's identity (the engine
   state's +0x20; the spec: "If transform is null, the identity matrix is set"); a matrix without the
   affine bit (classification & 2) is refused with -1301 (swv_Throw; IllegalArgumentException) unless the
   object is a Texture2D (its getType, the +4 part's engine vtable slot +0x4, 17 SWVT_TEXTURE2D): the
   spec's rule that a Node's bottom row be 0 0 0 1. Then swvTransformable_SetMatrix (a tail jump). Its
   caller is swvTransformable_SetTransform. Returns nothing. Evidence: 0x01023944 - 0x010239a0 (`movs r5,
   r1` / `beq`, `ldr r1, [r4, #4]` / `add r0, r4, #4` / `ldr r2, [r1, #4]` / `blx r1`, `add r5, r5, #0xc`,
   `cmp r0, #0x11` / `beq`, `ldr r0, [r5, #0x40]` / `tst r0, #2` / `bleq 0x0102f7e0`, `bl 0x0102ecec` /
   `ldr r1, [r0, #0x20]`, `b 0x01020d0c`). Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases, the same. */
void Transformable::setTransform(const uint8 *transform)
{
  const Matrix4 *matrix;
  int32 type;

  if (transform == NULL)
    matrix = swv::engineState()->identityMatrix;
  else {
    /* engine virtual call, slot +0x4: the object's getType */
    type = this->getType();
    matrix = (Matrix4 *)(transform + 0xc);
    if (type != SWVT_TEXTURE2D && (matrix->flags & 2) == 0)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  }
  setMatrix(matrix);
}

/* ==== 0x010239A4  (file offset 0x239A4)  swvTransformable_SetTranslationValue ======================== */
/* JSR-184 1.1, Transformable.setTranslation, native (GUESS: name): sets the translation T (the component
   block's +0x0, three floats; swv_types.h, Transformable) to vector: nothing when it does not differ
   (swv_Vec3Differs: within the epsilon); else a shared block made its own first
   (swvTransformable_UnshareComponents, the flags byte +0x1c bit 1), the vector copied (swv_Vec3Copy), then
   the object's engine vtable +0x24 (the transform-changed notice, a tail jump). Callers:
   swvM3G_ReadTransformable, swvTransformable_SetAnimatedValue (a tail jump) and its BREW-facing setter.
   Returns nothing. Evidence: 0x010239a4 - 0x010239f8 (`ldr r0, [r0, #0x20]` / `bl 0x0102cb6c` / `beq`,
   `tst r0, #2` / `blne 0x01003604`, `ldr r0, [r4, #0x20]` / `bl 0x010279d0`, `ldr r2, [r1, #0x24]` / `bx
   r1`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same.
   */
void Transformable::setTranslation(const Vec3 *vector)
{
  if (swv::vec3Differs((const Vec3 *)components, vector) == 0)
    return;
  if ((flags & 2) != 0)
    unshareComponents();
  swv::vec3Copy((Vec3 *)components, vector);
  /* engine virtual call, slot +0x24, a tail jump: the transform-changed notice (the Node classes'
     0x01021ea8) */
  this->transformChanged();
}

/* ==== 0x01025C8C  (file offset 0x25C8C)  swvTransformable_TranslateValue ============================= */
/* JSR-184 1.1, Transformable.translate, native (GUESS: name): adds to the translation T (the component
   block's +0 .. +8) vector, unless each component within the epsilon of 0 (the epsilon 0x377ba882, about
   1.5e-5; swv_fcmp_b, a NaN counting as within): a shared component block made its own first
   (swvTransformable_UnshareComponents, the flags byte +0x1c bit 1), each component added (swv_fadd), then
   the object's engine vtable +0x24 (the transform-changed notice, a tail jump). Its caller is
   swvTransformable_Translate. Returns nothing. Evidence: 0x01025c8c - 0x01025d28 (`ldr r4, [pc, #0x88]`
   the epsilon, three `bic r0, r0, #0x80000000` / `bl 0x0103f534` with `ls`, `popls`, `blne 0x01003604`,
   `ldr r4, [r6, #0x20]`, three `bl 0x0103eee8` / `str`, `ldr r2, [r1, #0x24]` / `bx r1`). Verified against
   the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void Transformable::translate(const float *vector)
{
  float epsilon = 1.5e-05f;
  float value;
  float *block;
  int32 i;

  for (i = 0; i < 3; i++)
    if ((value = Math::fabsf(vector[i]), Math::floatBits(value) <= 0x7f800000 && value > epsilon))
      break;
  if (i == 3)
    return;
  if ((flags & 2) != 0)
    unshareComponents();
  block = (float *)((uint32 * ) & components->translation);
  for (i = 0; i < 3; i++)
    block[i] = (vector[i] + block[i]);
  /* engine virtual call, slot +0x24, a tail jump: the transform-changed notice (the Node classes'
     0x01021ea8) */
  this->transformChanged();
}

/* ==== 0x01028A7C  (file offset 0x28A7C)  swvTransformable_Construct ================================== */
/* GUESS: name. The Transformable constructor (swv_types.h, Transformable), the base of the Node
   (swvNode_Construct) and Texture2D (swvTexture2D_Construct) constructors: the Object3D part
   (swvObject3D_Construct), the tables 0x0100226C at +0 and 8 bytes on at +4, the component block (+0x20)
   the engine state's shared default one (swv_EngineState + 0x1c: the identity T R S M of JSR-184 1.1,
   Transformable's defaults, until its first change) and the flags byte (+0x1c) 6. Ghidra had dropped the
   argument at its two call sites. Evidence: 0x01028a7c - 0x01028ab4 (`mov r4, r0` / `bl 0x01027c34`, the
   literal 0x01028ab8, `bl 0x0102ecec` / `ldr r0, [r0, #0x1c]` / `str r0, [r4, #0x20]`, `mov r0, #6` /
   `strb r0, [r4, #0x1c]`, `mov r0, r4`). Returns the object (r0; the callers do not read it). Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its
   round, the same. */
Transformable::Transformable()
{
  components = swv::engineState()->sharedDefaultTransform;
  flags = 6;
}

/* ==== 0x0102A898  (file offset 0x2A898)  swvTransformable_Destroy ==================================== */
/* GUESS: name. The Transformable's destructor (slot +0x0 of its engine vtable 0x0100226C; swv_types.h,
   Transformable; its tables stored by swvTransformable_Construct), the base part of the Node and Texture2D
   destructors (swvNode_Destroy, swvTexture2D_Destroy). Its two tables stored again (0x0100226C at +0, 8
   bytes on at +4); the component block's generic matrix (+0x20, its +0x28) freed when set, unless bit 4 of
   the flags byte (+0x1c; the matrix not yet allocated) is set; the component block itself freed when set,
   unless bit 2 is (GUESS: a block the object does not own; the block is read without a NULL test for the
   first); then the Object3D part (swvObject3D_Destroy, deleting 0) and, when deleting is set, the object
   freed (helper_free's second entry, 0x0102990c; a tail jump at 0x0102a904). Both frees go through
   helper_free's third entry, 0x01029910. Evidence: 0x0102a898 - 0x0102a908 (`str r0, [r4]` / `add r0, r0,
   #8` / `str r0, [r4, #4]`, `ldrb r0, [r4, #0x1c]` / `tst r0, #4`, `ldr r0, [r4, #0x20]` / `ldr r0, [r0,
   #0x28]` / `blne 0x01029910`, `tst r0, #2`, `ldr r0, [r4, #0x20]` / `blne 0x01029910`, `bl 0x01029a54`,
   `cmp r5, #0` / `bne 0x0102990c`; the literal 0x0102a90c). Verified against the binary under emulation
   (unicorn, callees stubbed): 4,000 cases with the other eleven, the same. */
Transformable::~Transformable()
{
  Matrix4 *matrix;

  if ((flags & 4) == 0) {
    matrix = components->generic;
    if (matrix != NULL)
      operator delete(matrix);
  }
  if ((flags & 2) == 0 && components != NULL)
    operator delete(components);
}

/* ==== 0x010339A4  (file offset 0x339A4)  swvTransformable_GetCompositeMatrix ========================= */
/* GUESS: name. The composite matrix of a Transformable (native object; JSR-184 1.1,
   Transformable.getCompositeTransform: T R S M) brought up to date (swvTransformable_UpdateComposite,
   which rebuilds it into its transform part (+0x20) at +0x2c only while its dirty bit (+0x1c bit 0) is
   set; called twice, as the binary does) and returned: the transform part's +0x2c. Called by the
   renderer's node walks (FUN_01016xxx / FUN_0101a8xx). Evidence: 0x010339a4 - 0x010339c0 (the two `bl
   0x010183b0` with r0 the object, `ldr r0, [r4, #0x20]` / `add r0, r0, #0x2c`; Ghidra had dropped the
   first call's argument). */
Matrix4 *Transformable::getCompositeMatrix()
{
  updateComposite();
  updateComposite();
  return (Matrix4 *)(&components->composite);
}

/* ==== 0x0103BF28  (file offset 0x3BF28)  swvTransformable_GetCompositeTransform ====================== */
/* JSR-184 1.1, Transformable.getCompositeTransform: ISwerveObject slot 29 (+0x74) of every Transformable
   (Node's and Texture2D's vtables, swv_InitVtbl_Transformable; kh_types.h
   SwerveTransformableVtbl.GetCompositeTransform): in an error frame, a NULL transform (its native object,
   pNative less 4) throws -1302 (NullPointerException, as the spec); then swvTransformable_ToTransform (T R
   S M into the Transform: the translation, the orientation, the scale and the generic matrix, multiplied
   in the spec's order)(the native Transformable's (po->pNative, less 4 when not NUL), the native
   Transform). Returns 0, or on an error its result code (swv_ErrorToResult). Evidence: 0x0103bf28 -
   0x0103bfa4 (`subne r6, r0, #4`, `movs r0, r5` / `ldrne r0, [r5, #4]` / `subne r5, r0, #4` / `cmp r5, #0`
   / `bleq 0x0102f7e0`, `bl 0x0100f654`). */
int32 api::Transformable_GetCompositeTransform(ISwerveObject *po, ISwerveObject *pTransform)
{
  int32 result = 0;
  int32 error;
  Transformable *transformable;
  Object3D *transform;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    transformable = static_cast<Transformable *>((RootInterface *)po->pNative);
    transform = (Object3D *)(pTransform != NULL ? static_cast<Object3D *>((RootInterface *)pTransform->pNative) : NULL);
    if (transform == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    transformable->toTransform((uint8 *)transform);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103BFAC  (file offset 0x3BFAC)  swvTransformable_GetOrientation ============================= */
/* JSR-184 1.1, Transformable.getOrientation: ISwerveObject slot 22 (+0x58) of every Transformable (Node's
   and Texture2D's vtables, swv_InitVtbl_Transformable; kh_types.h SwerveTransformableVtbl.GetOrientation):
   angleAxis[0] = the angle in degrees, angleAxis[1 .. 3] = the axis, of the native Transformable's
   (po->pNative, less 4 when not NULL) orientation (its component block, +0x20, at +0x18: a quaternion x,
   y, z, w, copied by swv_Vec4Copy over a stack identity (0, 0, 0, 1)): swv_QuaternionToAngleAxis (GUESS:
   the quaternion to angle and axis, in radians; (0, 0, 1) for no rotation) and the angle times 180 / pi
   (57.2958, 0x42652ee0). No error frame. Ghidra had given swv_QuaternionToAngleAxis a fourth parameter it
   does not take. Evidence: 0x0103bfac - 0x0103c034 (`str r0, [sp, #0x10]` .. `[sp, #8]` with 0, `mov r0,
   #0x3f800000` / `str r0, [sp, #0xc]`, `add r1, r0, #0x18` / `bl 0x01027a30`, `add r2, sp, #0x1c` / `add
   r1, sp, #0x10` / `bl 0x0100f1fc`, `bl 0x0103f604` with the constant, the four `str` to [r4]). */
void api::Transformable_GetOrientation(ISwerveObject *po, float *angleAxis)
{
  const Transformable *transformable = static_cast<Transformable *>((RootInterface *)po->pNative);
  float quaternion[4];
  float axis[3];
  float angle;

  axis[0] = 0;
  axis[1] = 0;
  axis[2] = 0;
  quaternion[0] = 0;
  quaternion[1] = 0;
  quaternion[2] = 0;
  quaternion[3] = 1.0f;
  swv::vec4Copy(quaternion, transformable->components->orientation);
  swv::quaternionToAngleAxis(quaternion, axis, &angle);
  angleAxis[0] = (angle * 57.295776f);
  angleAxis[1] = axis[0];
  angleAxis[2] = axis[1];
  angleAxis[3] = axis[2];
}

/* ==== 0x0103C03C  (file offset 0x3C03C)  swvTransformable_GetScale =================================== */
/* JSR-184 1.1, Transformable.getScale: ISwerveObject slot 20 (+0x50) of every Transformable (Node's and
   Texture2D's vtables, swv_InitVtbl_Transformable; kh_types.h SwerveTransformableVtbl.GetScale): xyz[0
   .. 2] = the native Transformable's (po->pNative, less 4 when not NULL) scale (its component block,
   +0x20, at +0xc: three floats, copied through a zeroed stack vector as in the binary). No error frame;
   the spec's NullPointerException and IllegalArgumentException (xyz.length < 3) are not checked here.
   Evidence: 0x0103c03c - 0x0103c090 (`str r0, [sp]` / `[sp, #4]` / `[sp, #8]` with 0, `ldr r0, [r2,
   #0x20]`, `ldr r2, [r0, #0xc]!`, the three `str` to [r1]). */
void api::Transformable_GetScale(ISwerveObject *po, uint32 *xyz)
{
  const Transformable *transformable = static_cast<Transformable *>((RootInterface *)po->pNative);
  const float *theComponents;
  float vector[3];

  vector[0] = 0;
  vector[1] = 0;
  vector[2] = 0;
  theComponents = (const float *)((const uint32 * ) & transformable->components->scale);
  vector[0] = theComponents[0];
  vector[1] = theComponents[1];
  vector[2] = theComponents[2];
  xyz[0] = Math::floatBits(vector[0]);
  xyz[1] = Math::floatBits(vector[1]);
  xyz[2] = Math::floatBits(vector[2]);
}

/* ==== 0x0103C094  (file offset 0x3C094)  swvTransformable_GetTransform =============================== */
/* JSR-184 1.1, Transformable.getTransform: ISwerveObject slot 28 (+0x70) of every Transformable (Node's
   and Texture2D's vtables, swv_InitVtbl_Transformable; kh_types.h SwerveTransformableVtbl.GetTransform):
   in an error frame, a NULL transform (its native object, pNative less 4) throws -1302
   (NullPointerException, as the spec); then swvTransformable_GetMatrix (the generic matrix, the component
   block's +0x28, copied into the Transform's +0xc)(the native Transformable's (po->pNative, less 4 when
   not NUL), the native Transform). Returns 0, or on an error its result code (swv_ErrorToResult).
   Evidence: 0x0103c094 - 0x0103c110 (`subne r6, r0, #4`, `movs r0, r5` / `ldrne r0, [r5, #4]` / `subne r5,
   r0, #4` / `cmp r5, #0` / `bleq 0x0102f7e0`, `bl 0x01010924`). */
int32 api::Transformable_GetTransform(ISwerveObject *po, ISwerveObject *pTransform)
{
  int32 result = 0;
  int32 error;
  Transformable *transformable;
  Object3D *transform;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    transformable = static_cast<Transformable *>((RootInterface *)po->pNative);
    transform = (Object3D *)(pTransform != NULL ? static_cast<Object3D *>((RootInterface *)pTransform->pNative) : NULL);
    if (transform == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    transformable->getMatrix((uint8 *)transform);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103C118  (file offset 0x3C118)  swvTransformable_GetTranslation ============================= */
/* JSR-184 1.1, Transformable.getTranslation: ISwerveObject slot 18 (+0x48) of every Transformable
   (Node's and Texture2D's vtables, swv_InitVtbl_Transformable; kh_types.h
   SwerveTransformableVtbl.GetTranslation): xyz[0 .. 2] = the native Transformable's (po->pNative, less
   4 when not NULL) translation (its component block, +0x20, at +0x0: three floats, copied through a
   zeroed stack vector as in the binary). No error frame; the spec's NullPointerException and
   IllegalArgumentException (xyz.length < 3) are not checked here. Evidence: 0x0103c118 - 0x0103c16c
   (`str r0, [sp]` / `[sp, #4]` / `[sp, #8]` with 0, `ldr r0, [r2, #0x20]`, `ldr r2, [r0]`, the three
   `str` to [r1]). */
void api::Transformable_GetTranslation(ISwerveObject *po, uint32 *xyz)
{
  const Transformable *transformable = static_cast<Transformable *>((RootInterface *)po->pNative);
  const float *theComponents;
  float vector[3];

  vector[0] = 0;
  vector[1] = 0;
  vector[2] = 0;
  theComponents = (const float *)((const uint32 * ) & transformable->components->translation);
  vector[0] = theComponents[0];
  vector[1] = theComponents[1];
  vector[2] = theComponents[2];
  xyz[0] = Math::floatBits(vector[0]);
  xyz[1] = Math::floatBits(vector[1]);
  xyz[2] = Math::floatBits(vector[2]);
}

/* ==== 0x0103C250  (file offset 0x3C250)  swvTransformable_PostRotate ================================= */
/* JSR-184 1.1, Transformable.postRotate: ISwerveObject slot 27 (+0x6c) of every Transformable (Node's and
   Texture2D's vtables, swv_InitVtbl_Transformable; kh_types.h SwerveTransformableVtbl.PostRotate): in an
   error frame, the angle (angleAxis[0], degrees) checked (swv_CheckFloat: -1001 for NaN, an infinity or a
   denormal) and made radians (times pi / 180, 0x3c8efa35), then the axis (angleAxis[1 .. 3]) checked into
   a zeroed stack vector; -1301 (IllegalArgumentException, as the spec: a zero axis with a non-zero angle)
   when the angle is not 0 and the axis is (0, 0, 0); swvQuaternion_SetAngleAxis makes the rotation a
   quaternion on the stack (GUESS: from the angle and the normalized axis) and
   swvTransformable_PostRotateQuaternion (the orientation R becomes R Q: swv_QuaternionMultiply multiplies
   the rotation on the right, then swv_QuaternionNormalize normalizes)(the native Transformable's
   (po->pNative, less 4 when not NUL), it). Returns 0, or on an error its result code (swv_ErrorToResult).
   Evidence: 0x0103c250 - 0x0103c344 (`str r7, [sp, #0x14..0x1c]` with 0, `bl 0x0102ed04` / `bl 0x0103f604`
   on [r4], `bl 0x0102ed04` on [r4, #4..0xc], `bl 0x0103f428` / `beq` past the checks, the three `bleq
   0x0103f428`, `bleq 0x0102f7e0`, `add r0, sp, #4` / `bl 0x01028344`, `bl 0x01017254`). */
int32 api::Transformable_PostRotate(ISwerveObject *po, const float *angleAxis)
{
  int32 result = 0;
  int32 error;
  Transformable *transformable;
  float quaternion[4];
  float axis[3];
  float angle;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    transformable = static_cast<Transformable *>((RootInterface *)po->pNative);
    axis[0] = 0;
    axis[1] = 0;
    axis[2] = 0;
    angle = (swv::checkFloat(angleAxis[0]) * 0.0174532924f);
    axis[0] = swv::checkFloat(angleAxis[1]);
    axis[1] = swv::checkFloat(angleAxis[2]);
    axis[2] = swv::checkFloat(angleAxis[3]);
    if (!(angle == 0) && (axis[0] == 0) &&
        (axis[1] == 0) && (axis[2] == 0))
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    swv::quaternionSetAngleAxis(quaternion, angle, axis);
    transformable->postRotateQuaternion(quaternion);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103C350  (file offset 0x3C350)  swvTransformable_PreRotate ================================== */
/* JSR-184 1.1, Transformable.preRotate: ISwerveObject slot 26 (+0x68) of every Transformable (Node's and
   Texture2D's vtables, swv_InitVtbl_Transformable; kh_types.h SwerveTransformableVtbl.PreRotate): in an
   error frame, the angle (angleAxis[0], degrees) checked (swv_CheckFloat: -1001 for NaN, an infinity or a
   denormal) and made radians (times pi / 180, 0x3c8efa35), then the axis (angleAxis[1 .. 3]) checked into
   a zeroed stack vector; -1301 (IllegalArgumentException, as the spec: a zero axis with a non-zero angle)
   when the angle is not 0 and the axis is (0, 0, 0); swvQuaternion_SetAngleAxis makes the rotation a
   quaternion on the stack (GUESS: from the angle and the normalized axis) and
   swvTransformable_PreRotateQuaternion (the orientation R becomes Q R: swv_QuaternionPreMultiply
   multiplies the rotation on the left, then swv_QuaternionNormalize normalizes)(the native Transformable's
   (po->pNative, less 4 when not NUL), it). Returns 0, or on an error its result code (swv_ErrorToResult).
   Evidence: 0x0103c350 - 0x0103c444 (`str r7, [sp, #0x14..0x1c]` with 0, `bl 0x0102ed04` / `bl 0x0103f604`
   on [r4], `bl 0x0102ed04` on [r4, #4..0xc], `bl 0x0103f428` / `beq` past the checks, the three `bleq
   0x0103f428`, `bleq 0x0102f7e0`, `add r0, sp, #4` / `bl 0x01028344`, `bl 0x01017840`). */
int32 api::Transformable_PreRotate(ISwerveObject *po, const float *angleAxis)
{
  int32 result = 0;
  int32 error;
  Transformable *transformable;
  float quaternion[4];
  float axis[3];
  float angle;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    transformable = static_cast<Transformable *>((RootInterface *)po->pNative);
    axis[0] = 0;
    axis[1] = 0;
    axis[2] = 0;
    angle = (swv::checkFloat(angleAxis[0]) * 0.0174532924f);
    axis[0] = swv::checkFloat(angleAxis[1]);
    axis[1] = swv::checkFloat(angleAxis[2]);
    axis[2] = swv::checkFloat(angleAxis[3]);
    if (!(angle == 0) && (axis[0] == 0) &&
        (axis[1] == 0) && (axis[2] == 0))
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    swv::quaternionSetAngleAxis(quaternion, angle, axis);
    transformable->preRotateQuaternion(quaternion);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103C450  (file offset 0x3C450)  swvTransformable_Scale ====================================== */
/* JSR-184 1.1, Transformable.scale: ISwerveObject slot 25 (+0x64) of every Transformable (Node's and
   Texture2D's vtables, swv_InitVtbl_Transformable; kh_types.h SwerveTransformableVtbl.Scale): in an error
   frame, each of xyz[0 .. 2] checked (swv_CheckFloat: -1001 for NaN, an infinity or a denormal) into a
   zeroed stack vector, then swvTransformable_ScaleValue (the scale multiplied by the vector, unless each
   component is within about 1.5e-5 of 1)(the native Transformable's (po->pNative, less 4 when not NUL),
   the vector). Returns 0, or on an error its result code (swv_ErrorToResult). Evidence: 0x0103c450 -
   0x0103c4e4 (the three `str r0, [sp, #4..0xc]` with 0, `bl 0x0102ed04` on [r4], [r4, #4], [r4, #8], `add
   r1, sp, #4` / `bl 0x0101d974`). */
int32 api::Transformable_Scale(ISwerveObject *po, const float *xyz)
{
  int32 result = 0;
  int32 error;
  Transformable *transformable;
  float vector[3];
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    transformable = static_cast<Transformable *>((RootInterface *)po->pNative);
    vector[0] = 0;
    vector[1] = 0;
    vector[2] = 0;
    vector[0] = swv::checkFloat(xyz[0]);
    vector[1] = swv::checkFloat(xyz[1]);
    vector[2] = swv::checkFloat(xyz[2]);
    transformable->scale(vector);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103C4E8  (file offset 0x3C4E8)  swvTransformable_SetOrientation ============================= */
/* JSR-184 1.1, Transformable.setOrientation: ISwerveObject slot 23 (+0x5c) of every Transformable (Node's
   and Texture2D's vtables, swv_InitVtbl_Transformable; kh_types.h SwerveTransformableVtbl.SetOrientation):
   in an error frame, the angle (angleAxis[0], degrees) checked (swv_CheckFloat: -1001 for NaN, an infinity
   or a denormal) and made radians (times pi / 180, 0x3c8efa35), then the axis (angleAxis[1 .. 3]) checked
   into a zeroed stack vector; -1301 (IllegalArgumentException, as the spec: a zero axis with a non-zero
   angle) when the angle is not 0 and the axis is (0, 0, 0); swvQuaternion_SetAngleAxis makes the rotation
   a quaternion on the stack (GUESS: from the angle and the normalized axis) and
   swvTransformable_SetOrientationQuaternion (GUESS: the orientation set: the component block +0x18, when
   it changes)(the native Transformable's (po->pNative, less 4 when not NUL), it). Returns 0, or on an
   error its result code (swv_ErrorToResult). Evidence: 0x0103c4e8 - 0x0103c5e4 (`str r7, [sp,
   #0x14..0x1c]` with 0, `bl 0x0102ed04` / `bl 0x0103f604` on [r4], `bl 0x0102ed04` on [r4, #4..0xc], `bl
   0x0103f428` / `beq` past the checks, the three `bleq 0x0103f428`, `bleq 0x0102f7e0`, `add r0, sp, #4` /
   `bl 0x01028344`, `bl 0x01022140`). */
int32 api::Transformable_SetOrientation(ISwerveObject *po, const float *angleAxis)
{
  int32 result = 0;
  int32 error;
  Transformable *transformable;
  float quaternion[4];
  float axis[3];
  float angle;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    transformable = static_cast<Transformable *>((RootInterface *)po->pNative);
    axis[0] = 0;
    axis[1] = 0;
    axis[2] = 0;
    angle = (swv::checkFloat(angleAxis[0]) * 0.0174532924f);
    axis[0] = swv::checkFloat(angleAxis[1]);
    axis[1] = swv::checkFloat(angleAxis[2]);
    axis[2] = swv::checkFloat(angleAxis[3]);
    if (!(angle == 0) && (axis[0] == 0) &&
        (axis[1] == 0) && (axis[2] == 0))
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    swv::quaternionSetAngleAxis(quaternion, angle, axis);
    transformable->setOrientationQuaternion(quaternion);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103C5E8  (file offset 0x3C5E8)  swvTransformable_SetScale =================================== */
/* JSR-184 1.1, Transformable.setScale: ISwerveObject slot 21 (+0x54) of every Transformable (Node's and
   Texture2D's vtables, swv_InitVtbl_Transformable; kh_types.h SwerveTransformableVtbl.SetScale): in an
   error frame, each of xyz[0 .. 2] checked (swv_CheckFloat: -1001 for NaN, an infinity or a denormal) into
   a zeroed stack vector, then swvTransformable_SetScaleValue (GUESS: the scale set: the component block
   +0x0c, when it changes)(the native Transformable's (po->pNative, less 4 when not NUL), the vector).
   Returns 0, or on an error its result code (swv_ErrorToResult). Evidence: 0x0103c5e8 - 0x0103c67c (the
   three `str r0, [sp, #4..0xc]` with 0, `bl 0x0102ed04` on [r4], [r4, #4], [r4, #8], `add r1, sp, #4` /
   `bl 0x01022bfc`). */
int32 api::Transformable_SetScale(ISwerveObject *po, const float *xyz)
{
  int32 result = 0;
  int32 error;
  Transformable *transformable;
  float vector[3];
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    transformable = static_cast<Transformable *>((RootInterface *)po->pNative);
    vector[0] = 0;
    vector[1] = 0;
    vector[2] = 0;
    vector[0] = swv::checkFloat(xyz[0]);
    vector[1] = swv::checkFloat(xyz[1]);
    vector[2] = swv::checkFloat(xyz[2]);
    transformable->setScale((const Vec3 *)vector);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103C680  (file offset 0x3C680)  swvTransformable_SetTransform =============================== */
/* JSR-184 1.1, Transformable.setTransform: ISwerveObject slot 30 (+0x78) of every Transformable (Node's
   and Texture2D's vtables, swv_InitVtbl_Transformable; kh_types.h SwerveTransformableVtbl.SetTransform):
   in an error frame, swvTransformable_SetTransformValue(the native Transformable's (po->pNative, less 4
   when not NUL), the native Transform or NULL): NULL sets the identity (the spec: "If transform is null,
   the identity matrix is set"); a non-affine matrix (its classification without bit 2) is refused with
   -1301 (IllegalArgumentException) unless the object is a Texture2D (type 17): the spec's Node rule that
   the bottom row be 0 0 0 1. Returns 0, or on an error its result code (swv_ErrorToResult). Evidence:
   0x0103c680 - 0x0103c6e8 (`subne r0, r0, #4`, `movs r1, r5` / `ldrne r1, [r5, #4]` / `subne r1, r1, #4`,
   no NULL check, `bl 0x01023944`). */
int32 api::Transformable_SetTransform(ISwerveObject *po, ISwerveObject *pTransform)
{
  int32 result = 0;
  int32 error;
  Transformable *transformable;
  Object3D *transform;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    transformable = static_cast<Transformable *>((RootInterface *)po->pNative);
    transform = (Object3D *)(pTransform != NULL ? static_cast<Object3D *>((RootInterface *)pTransform->pNative) : NULL);
    transformable->setTransform((const uint8 *)transform);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103C6EC  (file offset 0x3C6EC)  swvTransformable_SetTranslation ============================= */
/* JSR-184 1.1, Transformable.setTranslation: ISwerveObject slot 19 (+0x4c) of every Transformable (Node's
   and Texture2D's vtables, swv_InitVtbl_Transformable; kh_types.h SwerveTransformableVtbl.SetTranslation):
   in an error frame, each of xyz[0 .. 2] checked (swv_CheckFloat: -1001 for NaN, an infinity or a
   denormal) into a zeroed stack vector, then swvTransformable_SetTranslationValue (GUESS: the translation
   set: the component block +0x00, when it changes)(the native Transformable's (po->pNative, less 4 when
   not NUL), the vector). Returns 0, or on an error its result code (swv_ErrorToResult). Evidence:
   0x0103c6ec - 0x0103c780 (the three `str r0, [sp, #4..0xc]` with 0, `bl 0x0102ed04` on [r4], [r4, #4],
   [r4, #8], `add r1, sp, #4` / `bl 0x010239a4`). */
int32 api::Transformable_SetTranslation(ISwerveObject *po, const float *xyz)
{
  int32 result = 0;
  int32 error;
  Transformable *transformable;
  float vector[3];
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    transformable = static_cast<Transformable *>((RootInterface *)po->pNative);
    vector[0] = 0;
    vector[1] = 0;
    vector[2] = 0;
    vector[0] = swv::checkFloat(xyz[0]);
    vector[1] = swv::checkFloat(xyz[1]);
    vector[2] = swv::checkFloat(xyz[2]);
    transformable->setTranslation((const Vec3 *)vector);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103C784  (file offset 0x3C784)  swvTransformable_Translate ================================== */
/* JSR-184 1.1, Transformable.translate: ISwerveObject slot 24 (+0x60) of every Transformable (Node's and
   Texture2D's vtables, swv_InitVtbl_Transformable; kh_types.h SwerveTransformableVtbl.Translate): in an
   error frame, each of xyz[0 .. 2] checked (swv_CheckFloat: -1001 for NaN, an infinity or a denormal) into
   a zeroed stack vector, then swvTransformable_TranslateValue (the vector added to the translation, unless
   each component is within about 1.5e-5 of 0)(the native Transformable's (po->pNative, less 4 when not
   NUL), the vector). Returns 0, or on an error its result code (swv_ErrorToResult). Evidence: 0x0103c784 -
   0x0103c818 (the three `str r0, [sp, #4..0xc]` with 0, `bl 0x0102ed04` on [r4], [r4, #4], [r4, #8], `add
   r1, sp, #4` / `bl 0x01025c8c`). */
int32 api::Transformable_Translate(ISwerveObject *po, const float *xyz)
{
  int32 result = 0;
  int32 error;
  Transformable *transformable;
  float vector[3];
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    transformable = static_cast<Transformable *>((RootInterface *)po->pNative);
    vector[0] = 0;
    vector[1] = 0;
    vector[2] = 0;
    vector[0] = swv::checkFloat(xyz[0]);
    vector[1] = swv::checkFloat(xyz[1]);
    vector[2] = swv::checkFloat(xyz[2]);
    transformable->translate(vector);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

}   /* namespace swv */
