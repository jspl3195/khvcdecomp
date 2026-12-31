/* transform.cpp - Transform */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x0100E6DC  (file offset 0x0E6DC)  swvTransform_New ============================================ */
/* GUESS: name. The type factory's routine for type 27, the Transform (swvFactoryTable_RegisterTypes
   registers it; swvFactory_New(27) jumps to it): a native Transform, swv_New_2(0x50) (r1 set to 0, which
   swv_New_2 does not read) and, when that is not NULL, its constructor swvTransform_Construct; returns it.
   Ghidra had typed it int. Evidence: 0x0100e6dc - 0x0100e6fc (`mov r1, #0` / `mov r0, #0x50` / `bl
   0x0102cbe0`, `movs r4, r0` / `movne r0, r4` / `blne 0x01027d68`, `mov r0, r4`). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,600 cases with the others of its round, the same.
   */
Transform *Transform::create()
{
  Transform *object = (Transform *)(operator new(0x50));

  if (object != NULL)
    new (object) Transform();
  return object;
}

/* ==== 0x01011A20  (file offset 0x11A20)  swvTransform_GetValue ======================================= */
/* JSR-184 1.1, Transform.get(float[] matrix), native: error -1301 (IllegalArgumentException; swv_Throw,
   which does not return) for a length under 16, as the spec says; then, for a matrix (and a length of 16
   or more: the binary tests both again), the 4x4 matrix (+0xc, stored a column at a time, 16 bytes a
   column) written row by row, the spec's row-major order. Evidence: 0x01011a20 - 0x01011a7c (`cmp r1,
   #0x10` / `bllt 0x0102f7e0`, `cmp r4, #0` / `popeq`, `cmp r5, #0x10` / `poplt`, `add r2, r3, r1, lsl #4`
   / `ldr r2, [r2, r0, lsl #2]` / `str r2, [r4], #4` with r1 the inner index). Verified against the binary
   under emulation (see swvTransform_TransformVectorValue). */
void Transform::get(int32 length, uint32 *matrix)
{
  int32 row;
  int32 column;

  if (length < 16)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  if (matrix != NULL && length >= 16) {
    for (row = 0; row < 4; row++)
      for (column = 0; column < 4; column++)
        *(float *)matrix++ = this->matrix.m[column * 4 + row];
  }
}

/* ==== 0x01013744  (file offset 0x13744)  swvTransform_InvertValue ==================================== */
/* JSR-184 1.1, Transform.invert, native: the matrix (+0xc) inverted in place (swv_Matrix4Invert); error
   -41 (GUESS: the spec's ArithmeticException; swv_Throw, which does not return) when it cannot be; then
   classified again (swv_Matrix4Classify, a tail jump, whose word is returned). Ghidra had pasted
   swv_Matrix4Invert's code here. Evidence: 0x01013744 - 0x01013768 (`add r0, r0, #0xc` / `bl 0x0101376c`,
   `cmp r0, #0` / `mvneq r0, #0x28` / `bleq 0x0102f7e0`, `mov r0, r4` / `b 0x0101d674`). Verified against
   the binary under emulation (see swvQuaternion_SetAngleAxis). */
int32 Transform::invert()
{
  if (swv::matrix4Invert(&matrix) == 0)
    swv::throwError((int32)0xffffffd7);
  return swv::matrix4Classify(&matrix);
}

/* ==== 0x010171EC  (file offset 0x171EC)  swvTransform_PostMultiplyValue ============================== */
/* JSR-184 1.1, Transform.postMultiply, native: the transform's matrix (+0xc) post-multiplied by the
   other's (+0xc) through swv_Matrix4PostMultiply, a tail jump whose result (its first argument) is
   returned. Ghidra had pasted swv_Matrix4PostMultiply's code here. Evidence: 0x010171ec - 0x010171f4 (`add
   r1, r1, #0xc`, `add r0, r0, #0xc`, `b 0x010275fc`). Verified against the binary under emulation (see
   swvQuaternion_SetAngleAxis). */
uint32 *Transform::postMultiply(const uint8 *other)
{
  return (uint32 *)swv::matrix4PostMultiply(&matrix, (const Matrix4 *)(other + 0xc));
}

/* ==== 0x010171F8  (file offset 0x171F8)  swvTransform_PostRotateQuatValue ============================ */
/* JSR-184 1.1, Transform.postRotate / postRotateQuat, native: the quaternion copied, normalized
   (swv_QuaternionNormalize) and made a rotation matrix (swv_QuaternionToMatrix, into a local 4x4 matrix
   whose classification word, the 17th, is set to 0x20 first), which then post-multiplies the Transform's
   matrix (+0xc, swv_Matrix4PostMultiply). Called by swvTransform_PostRotate and
   swvTransform_PostRotateQuat (slots 10 and 11) and by swvMesh_Pick. Evidence: 0x010171f8 - 0x01017250
   (the four `ldr` / `str [sp, #0x48]` .. `[sp, #0x54]`, `mov r0, #0x20` / `str r0, [sp, #0x44]`, `bl
   0x01015128`, `add r1, sp, #4` / `bl 0x010148c8`, `add r0, r4, #0xc` / `bl 0x010275fc`). Verified against
   the binary under emulation (see swvTransform_TransformVectorValue). */
void Transform::postRotateQuat(const float *quaternion)
{
  Matrix4 rotation;
  float normalized[4];

  normalized[0] = quaternion[0];
  normalized[1] = quaternion[1];
  normalized[2] = quaternion[2];
  normalized[3] = quaternion[3];
  rotation.flags = 0x20;
  swv::quaternionNormalize(normalized);
  swv::quaternionToMatrix(normalized, &rotation);
  swv::matrix4PostMultiply(&matrix, &rotation);
}

/* ==== 0x010172A8  (file offset 0x172A8)  swvTransform_PostScaleValue ================================= */
/* JSR-184 1.1, Transform.postScale, native: a scale matrix (swv_Matrix4ConstructScale, a local 4x4 matrix
   with its classification word) from the three factors post-multiplies the Transform's matrix (+0xc,
   swv_Matrix4PostMultiply). Evidence: 0x010172a8 - 0x010172d0 (`ldm r1, {r1, r2, r3}` / `bl 0x01029724`,
   `add r0, r4, #0xc` / `bl 0x010275fc`). Verified against the binary under emulation (see
   swvTransform_TransformVectorValue). */
void Transform::postScale(const float *scale)
{
  Matrix4 scaling;

  swv::matrix4ConstructScale(&scaling, scale[0], scale[1], scale[2]);
  swv::matrix4PostMultiply(&matrix, &scaling);
}

/* ==== 0x010172D4  (file offset 0x172D4)  swvTransform_PostTranslateValue ============================= */
/* JSR-184 1.1, Transform.postTranslate, native: a translation matrix (swv_Matrix4ConstructTranslation, a
   local 4x4 matrix with its classification word) from the vector post-multiplies the Transform's matrix
   (+0xc, swv_Matrix4PostMultiply). Ghidra had dropped the vector (r1, passed through). Evidence:
   0x010172d4 - 0x010172f8 (`add r0, sp, #4` / `bl 0x01029650` with r1 untouched, `add r0, r4, #0xc` / `bl
   0x010275fc`). Verified against the binary under emulation (see swvTransform_TransformVectorValue). */
void Transform::postTranslate(const Vec3 *translation)
{
  Matrix4 translating;

  swv::matrix4ConstructTranslation(&translating, translation);
  swv::matrix4PostMultiply(&matrix, &translating);
}

/* ==== 0x0101E284  (file offset 0x1E284)  swvM3G_ReadTransform ======================================== */
/* Reached only through the Transform's engine vtable (0x01001F50, slot +0x4, the Read slot every class
   table has); written from its disassembly. GUESS: name. Reads nothing: the M3G file format has no
   Transform object (JSR-184 1.1, Transform is not an Object3D), so the slot returns at once (`bx lr`),
   transform and stream unread. Ghidra had no function here (the instruction between swvM3G_ReadTexture2D's
   last literal and swvM3G_ReadAppearance; ghidra_scripts/CreateHandWrittenFunctions.java creates it).
   Evidence: 0x0101e284 (`bx lr`). */
void Transform::read(uint8 *stream)
{
}

/* ==== 0x01021AB4  (file offset 0x21AB4)  swvTransform_SetIdentityValue =============================== */
/* A routine Ghidra has no function for (ghidra_scripts/CreateHandWrittenFunctions.java creates it; it
   follows swvRaster_SetDepthBufferEnabled's `bx lr`), reached only by swvTransform_SetIdentity's tail
   jump; written from its disassembly (0x01021ab4 - 0x01021ab8). GUESS: name. JSR-184 1.1,
   Transform.setIdentity on the native Transform transform: its matrix (+0xc, swv_types.h) made the
   identity (swv_Matrix4SetIdentity, a tail jump: 1.0 on the diagonal, the classification word 0x3f).
   Evidence: `add r0, r0, #0xc` / `b 0x01012568`. */
void Transform::setIdentity()
{
  /* the binary: a tail jump */
  swv::matrix4SetIdentity(&matrix);
}

/* ==== 0x01023F30  (file offset 0x23F30)  swvTransform_SetValue ======================================= */
/* JSR-184 1.1, Transform.set(Transform transform), native: the source's matrix (+0xc) copied into the
   transform's (swv_Matrix4Assign) and classified again (swv_Matrix4Classify, a tail jump, whose
   classification word is returned; no caller reads it). Ghidra had pasted swv_Matrix4Classify's code here.
   Called by swvTransform_Set (slot 6) and, through thunk_swvTransform_SetValue, swvTransform_InitCopy
   (slot 3). Evidence: 0x01023f30 - 0x01023f4c (`add r0, r0, #0xc` / `add r1, r1, #0xc` / `bl 0x01027acc`,
   `mov r0, r4` / `b 0x0101d674`). Verified against the binary under emulation (see
   swvQuaternion_SetAngleAxis). */
int32 Transform::set(const uint8 *source)
{
  swv::matrix4Assign(&matrix, (const Matrix4 *)(source + 0xc));
  return swv::matrix4Classify(&matrix);
}

/* ==== 0x01023F50  (file offset 0x23F50)  swvTransform_SetMatrixValue ================================= */
/* JSR-184 1.1, Transform.set(float[] matrix), native: error -1301 (IllegalArgumentException; swv_Throw,
   which does not return) for a length under 16, as the spec says; the classification word (+0x4c) set to 1
   (general), then the 16 floats, each checked by swv_CheckFloat (error -1001 for a denormal, infinite or
   NaN float), read row by row (the spec's row-major order) into the matrix (+0xc, a column at a time, 16
   bytes a column), which is classified again (swv_Matrix4Classify, a tail jump, whose word is returned).
   Ghidra had pasted swv_Matrix4Classify's code here. Evidence: 0x01023f50 - 0x01023fac (`cmp r1, #0x10` /
   `bllt 0x0102f7e0`, `mov r0, #1` / `str r0, [r4, #0x4c]`, `ldr r0, [r6], #4` / `bl 0x0102ed04`, `add r1,
   r7, r4, lsl #4` / `str r0, [r1, r5, lsl #2]` with r4 the inner index, `b 0x0101d674`). Verified against
   the binary under emulation (see swvQuaternion_SetAngleAxis). */
int32 Transform::setMatrix(int32 length, const float *matrix)
{
  int32 row;
  int32 column;

  if (length < 16)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  this->matrix.flags = 1;
  for (row = 0; row < 4; row++)
    for (column = 0; column < 4; column++)
      this->matrix.m[column * 4 + row] = swv::checkFloat(*matrix++);
  return swv::matrix4Classify(&this->matrix);
}

/* ==== 0x01025A50  (file offset 0x25A50)  swvTransform_TransformArrayValue ============================ */
/* JSR-184 1.1, Transform.transform(VertexArray in, float[] out, boolean W), native: error -1301
   (IllegalArgumentException; swv_Throw, which does not return) when out has fewer than 4 floats a vertex
   (+0x1c the vertex count) or the array's components (+0x20) are not 2 or 3, as the spec says; then each
   vertex's components (swvVertexArray_GetComponent, z first, 0 for two components, then y, x) made floats
   (swv_fflt) and, with w 1.0 for W and 0 otherwise, transformed by the matrix (+0xc,
   swv_Matrix4TransformVector4) into the next 4 floats of out. Evidence: 0x01025a50 - 0x01025b28 (`ldr sb,
   [r1, #0x1c]` / `cmp r2, sb, lsl #2` / `bllt 0x0102f7e0`, `ldr sl, [r1, #0x20]` / `sub r0, sl, #2` / `cmp
   r0, #1` / `blhi`, `movne r1, #0x3f800000`, `cmp sl, #2` / `movle r0, #0`, the three `bl 0x0100e490` /
   `bl 0x0103f500`, `stm sp, {r2, r6}` / `bl 0x0101471c`, `add r6, r6, #0x10`). Verified against the binary
   under emulation (see swvTransform_TransformVectorValue). */
void Transform::transformArray(VertexArray *vertexArray, int32 outLength, Matrix4 *out, int32 w)
{
  int32 count = vertexArray->vertexCount;
  int32 components = vertexArray->componentsPerVertex;
  float x;
  float y;
  float z;
  float vertexW;
  int32 i;

  if (outLength < count * 4)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  if ((uint32)(components - 2) > 1)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  vertexW = w != 0 ? 1.0f : 0;
  for (i = 0; i < count; i++) {
    z = components <= 2 ? 0 : (float)(vertexArray->getComponent(i, 2));
    y = (float)(vertexArray->getComponent(i, 1));
    x = (float)(vertexArray->getComponent(i, 0));
    swv::matrix4TransformVector4(&matrix, x, y, z, vertexW, out);
    out += 4;
  }
}

/* ==== 0x01025B30  (file offset 0x25B30)  swvTransform_TransformVectorValue =========================== */
/* JSR-184 1.1, Transform.transform(float[] vectors), native: error -1301 (IllegalArgumentException;
   swv_Throw, which does not return) for a length not a multiple of 4, as the spec says; then each 4-float
   vector, its floats checked by swv_CheckFloat (error -1001 for a denormal, infinite or NaN float; w
   first), transformed in place by the matrix (+0xc, swv_Matrix4TransformVector4). Evidence: 0x01025b30 -
   0x01025b9c (`tst r1, #3` / `blne 0x0102f7e0`, the `asr` / `add` / `asr #2` count, the four `bl
   0x0102ed04` from `[r4, #0xc]` down, `bl 0x0101471c`, `add r4, r4, #0x10`). Verified with the twelve
   Transform slots and the five other natives against the binary under emulation (unicorn, every callee
   stubbed but swv_fcmp_a, error frames entered and failed): 12,000 cases, every call, its arguments, the
   stores and the result the same, 0 mismatches. */
void Transform::transformVector(int32 length, Matrix4 *vectors)
{
  int32 count;
  float x;
  float y;
  float z;
  float w;

  if ((length & 3) != 0)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  for (count = length / 4; count > 0; count--) {
    w = swv::checkFloat(vectors->m[3]);
    z = swv::checkFloat(vectors->m[2]);
    y = swv::checkFloat(vectors->m[1]);
    x = swv::checkFloat(vectors->m[0]);
    swv::matrix4TransformVector4(&matrix, x, y, z, w, vectors);
    vectors += 4;
  }
}

/* ==== 0x01025E20  (file offset 0x25E20)  swvTransform_TransposeValue ================================= */
/* A routine Ghidra has no function for (ghidra_scripts/CreateHandWrittenFunctions.java creates it; it
   follows swv_Matrix4Translate's literal pool, the epsilon at 0x01025e1c), reached only by
   swvTransform_Transpose's tail jump; written from its disassembly (0x01025e20 - 0x01025e38). GUESS:
   name. JSR-184 1.1, Transform.transpose on the native Transform transform: its matrix (+0xc,
   swv_types.h) transposed (swv_Matrix4Transpose) and classified again (swv_Matrix4Classify, a tail
   jump, whose classification word is returned). Evidence: `push {r4, lr}`, `add r0, r0, #0xc` / `mov
   r4, r0` / `bl 0x01025e3c`, `mov r0, r4` / `pop {r4, lr}` / `b 0x0101d674`. */
int32 Transform::transpose()
{
  swv::matrix4Transpose(&matrix);
  return swv::matrix4Classify(&matrix);
}

/* ==== 0x01026128  (file offset 0x26128)  swvTransform_GetType ======================================== */
/* A routine Ghidra has no function for, reached only through the this-adjusting thunk at 0x01001F6C (`sub
   r0, r0, #4` / `b`), slot +0x4 of the Transform's second engine vtable 0x01001F58 (the object's +4; its
   first, 0x01001F50: the destructor swvTransform_Destroy, slot +0x4 0x0101E284; the tables stored by
   swvTransform_Construct); written from its disassembly (0x01026128 - 0x0102612c). GUESS: name. The
   Transform's getType: returns 27 (SWVT_TRANSFORM, SwerveObjectType; one of Swerve's own types). object is
   not read. Evidence: `mov r0, #0x1b` / `bx lr`. */
int32 Transform::getType() const
{
  return SWVT_TRANSFORM;
}

/* ==== 0x01027D68  (file offset 0x27D68)  swvTransform_Construct ====================================== */
/* GUESS: name. The Transform constructor (JSR-184 1.1, Transform, which is not an Object3D): the root
   tables first (0x0100203C at +0, 0x01001E5C at +4, as swvObject3D_Construct starts), then the Transform's
   own, 0x01001F50 and 8 bytes on; +8 0 and the matrix (+0xc) the identity (swv_Matrix4ConstructIdentity;
   Transform()'s default). Evidence: 0x01027d68 - 0x01027dac (`mov r4, r0`, the literals 0x01027db0 /
   0x01027db4 / `stm r4, {r0, r1}`, the literal 0x01027db8 / `str r0, [r4]` / `add r0, r0, #8` / `stmib r4,
   {r0, r1}` with r1 0, `mov r1, #0x3f` (not read) / `add r0, r4, #0xc` / `bl 0x01029620`, `mov r0, r4`).
   Returns the object (r0; the callers do not read it). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
Transform::Transform()
{
  refCount = 0;
  swv::matrix4ConstructIdentity(&matrix);
}

/* ==== 0x01029DC8  (file offset 0x29DC8)  swvTransform_Destroy ======================================== */
/* GUESS: name. A routine Ghidra has no function for, and which swv21brew.c lacked until now
   (CreateHandWrittenFunctions.java makes it), slot +0x0 of the engine vtable 0x01001F50: the Transform's
   destructor (its tables stored by swvTransform_Construct). A leaf: its own table stored at +0 (the second
   table's address, 8 bytes on, is formed but never stored), then the base tables, 0x0100203C at +0 and
   0x01001E5C at +4 (one `stm`; a Transform is not an Object3D, so no swvObject3D_Destroy) and, when
   deleting is set, the object freed (helper_free's second entry, 0x0102990c; a tail jump at 0x01029df0).
   Evidence: 0x01029dc8 - 0x01029df4 (`str r2, [r0]`, `add r2, r2, #8`, `stm r0, {r2, r3}`, `cmp r1, #0` /
   `bne 0x0102990c` / `bx lr`; the literals 0x01029df8 - 0x01029e00). Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases with the other nine, the same. */
Transform::~Transform()
{
}

/* ==== 0x0102DA44  (file offset 0x2DA44)  swvTransform_IsInvertible =================================== */
/* GUESS: name. Whether the native Transform transform's matrix (+0xc, 0x44 bytes: 16 floats and the
   classification word) can be inverted: a copy on the stack (swv_Matrix4Copy) is inverted
   (swv_Matrix4Invert) and its result returned, nonzero for invertible; the transform itself is left as it
   was. Callers: swvCamera_SetGenericValue (-1301 for a singular one) and swvGraphics3D_SetCameraValue
   (-1000). Evidence: 0x0102da44 - 0x0102da64 (`sub sp, sp, #0x44`, `add r1, r0, #0xc` / `mov r0, sp` / `bl
   0x010296e8`, `mov r0, sp` / `bl 0x0101376c`, r0 kept to `pop {pc}`: Ghidra had made it void). */
int32 Transform::isInvertible() const
{
  Matrix4 theMatrix;

  swv::matrix4Copy(&theMatrix, &matrix);
  return swv::matrix4Invert(&theMatrix);
}

/* ==== 0x0103B6EC  (file offset 0x3B6EC)  swvTransform_Get ============================================ */
/* JSR-184 1.1, Transform.get(float[] matrix): ISwerveObject slot 4 (+0x10) of Transform (kh_types.h
   SwerveTransformVtbl.Get; the array as its length and its float bits): in an error frame, error -1302
   (NullPointerException, as the spec says; swv_Throw, which does not return) for a NULL matrix, then
   swvTransform_GetValue(the native Transform, length, matrix). Returns 0, or on an error its result code
   (swv_ErrorToResult). Evidence: 0x0103b6ec - 0x0103b764 (`ldr r0, [r6, #4]` / `subne`, `cmp r4, #0` /
   `bleq 0x0102f7e0`, `bl 0x01011a20`). Verified against the binary under emulation (see
   swvTransform_TransformVectorValue). */
int32 api::Transform_Get(ISwerveObject *po, int32 length, Matrix4 *matrix)
{
  int32 result = 0;
  int32 error;
  Transform *transform;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    transform = static_cast<Transform *>((RootInterface *)po->pNative);
    if (matrix == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    transform->get(length, (uint32 *)matrix);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103B84C  (file offset 0x3B84C)  swvTransform_InitCopy ======================================= */
/* JSR-184 1.1, Transform(Transform transform), the copy constructor: ISwerveObject slot 3 (+0x0c) of
   Transform (kh_types.h SwerveTransformVtbl.InitCopy): in an error frame, error -1302
   (NullPointerException, as the spec says; swv_Throw, which does not return) for a NULL source or one
   without a native object, then thunk_swvTransform_SetValue (the matrix copied, as by set(Transform), slot
   6)(the native Transform, the source's). Ghidra had given that thunk two phantom parameters. Returns 0,
   or on an error its result code (swv_ErrorToResult). Evidence: 0x0103b84c - 0x0103b8c4 (the source's
   `ldrne r0, [r5, #4]` / `subne` / `bleq 0x0102f7e0` before `ldr r0, [r6, #4]` / `subne r0, r0, #4`, `bl
   0x01008068`). Verified against the binary under emulation (see swvTransform_TransformVectorValue). */
int32 api::Transform_InitCopy(ISwerveObject *po, ISwerveObject *pSource)
{
  int32 result = 0;
  int32 error;
  Transform *transform;
  Object3D *source;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    source = (Object3D *)(pSource != NULL ? static_cast<Object3D *>((RootInterface *)pSource->pNative) : NULL);
    if (source == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    transform = static_cast<Transform *>((RootInterface *)po->pNative);
    transform->set((const uint8 *)source);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103B8CC  (file offset 0x3B8CC)  swvTransform_Invert ========================================= */
/* JSR-184 1.1, Transform.invert: ISwerveObject slot 8 (+0x20) of Transform (kh_types.h
   SwerveTransformVtbl.Invert): in an error frame, swvTransform_InvertValue (the matrix inverted, the
   spec's ArithmeticException for a singular one; Ghidra had given it three phantom parameters)(the native
   Transform). Returns 0, or on an error its result code (swv_ErrorToResult). Evidence: 0x0103b8cc -
   0x0103b920 (`ldr r0, [r5, #4]` / `subne`, `bl 0x01013744`). Verified against the binary under emulation
   (see swvTransform_TransformVectorValue). */
int32 api::Transform_Invert(ISwerveObject *po)
{
  int32 result = 0;
  int32 error;
  Transform *transform;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    transform = static_cast<Transform *>((RootInterface *)po->pNative);
    transform->invert();
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103B924  (file offset 0x3B924)  swvTransform_PostMultiply =================================== */
/* JSR-184 1.1, Transform.postMultiply(Transform transform): ISwerveObject slot 9 (+0x24) of Transform
   (kh_types.h SwerveTransformVtbl.PostMultiply): in an error frame, error -1302 (NullPointerException, as
   the spec says; swv_Throw, which does not return) for a NULL other or one without a native object, then
   swvTransform_PostMultiplyValue (this = this * other)(the native Transform, the other's). Returns 0, or
   on an error its result code (swv_ErrorToResult). Evidence: 0x0103b924 - 0x0103b9a4 (`ldr r0, [r6, #4]` /
   `subne`, `ldrne r0, [r5, #4]` / `subne` / `bleq 0x0102f7e0`, `bl 0x010171ec`). Verified against the
   binary under emulation (see swvTransform_TransformVectorValue). */
int32 api::Transform_PostMultiply(ISwerveObject *po, ISwerveObject *pOther)
{
  int32 result = 0;
  int32 error;
  Transform *transform;
  Object3D *other;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    transform = static_cast<Transform *>((RootInterface *)po->pNative);
    other = (Object3D *)(pOther != NULL ? static_cast<Object3D *>((RootInterface *)pOther->pNative) : NULL);
    if (other == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    transform->postMultiply((const uint8 *)other);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103B9A8  (file offset 0x3B9A8)  swvTransform_PostRotate ===================================== */
/* JSR-184 1.1, Transform.postRotate(angle, ax, ay, az): ISwerveObject slot 10 (+0x28) of Transform
   (kh_types.h SwerveTransformVtbl.PostRotate; the four floats as an array of their bits): in an error
   frame, each float checked by swv_CheckFloat (error -1001 for a denormal, infinite or NaN float), the
   angle turned to radians (swv_fmul by pi / 180, WORD_HEXADECIMAL_3C8EFA35), error -1301
   (IllegalArgumentException; swv_Throw, which does not return) for a zero axis with a nonzero angle, as
   the spec says (the comparisons swv_fcmp_a's); then swvQuaternion_SetAngleAxis (the axis-angle as a
   quaternion) and swvTransform_PostRotateQuatValue(the native Transform, that quaternion). The same test
   as swvM3G_ReadTransformable's orientation. Returns 0, or on an error its result code
   (swv_ErrorToResult). Evidence: 0x0103b9a8 - 0x0103ba9c (`str r7, [sp, #0x14]` .. `[sp, #0x1c]` the
   zeroed axis, `bl 0x0102ed04` / `ldr r1` pi / 180 / `bl 0x0103f604`, three `bl 0x0102ed04`, `bl
   0x0103f428` / `beq`, the `bleq 0x0103f428` chain / `bleq 0x0102f7e0`, `add r0, sp, #4` / `bl
   0x01028344`, `bl 0x010171f8`). Verified against the binary under emulation (see
   swvTransform_TransformVectorValue). */
int32 api::Transform_PostRotate(ISwerveObject *po, const float *angleAxis)
{
  int32 result = 0;
  int32 error;
  Transform *transform;
  float angle;
  float axis[3];
  float orientation[4];
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    transform = static_cast<Transform *>((RootInterface *)po->pNative);
    axis[0] = 0;
    axis[1] = 0;
    axis[2] = 0;
    angle = (swv::checkFloat(angleAxis[0]) * 0.0174532924f);
    axis[0] = swv::checkFloat(angleAxis[1]);
    axis[1] = swv::checkFloat(angleAxis[2]);
    axis[2] = swv::checkFloat(angleAxis[3]);
    if (!(angle == 0) &&
        (axis[0] == 0) &&
        (axis[1] == 0) &&
        (axis[2] == 0))
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    swv::quaternionSetAngleAxis(orientation, angle, axis);
    transform->postRotateQuat(orientation);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103BAA8  (file offset 0x3BAA8)  swvTransform_PostRotateQuat ================================= */
/* JSR-184 1.1, Transform.postRotateQuat(qx, qy, qz, qw): ISwerveObject slot 11 (+0x2c) of Transform
   (kh_types.h SwerveTransformVtbl.PostRotateQuat; the four floats as an array of their bits): in an error
   frame, a local identity quaternion (0, 0, 0, 1) overwritten (swv_Vec4Copy) by the four floats, each
   checked by swv_CheckFloat (error -1001 for a denormal, infinite or NaN float; w first), error -1301
   (IllegalArgumentException; swv_Throw, which does not return) for (0, 0, 0, 0), as the spec says (the
   comparisons swv_fcmp_a's, w first), then swvTransform_PostRotateQuatValue(the native Transform, the
   quaternion). Returns 0, or on an error its result code (swv_ErrorToResult). Evidence: 0x0103baa8 -
   0x0103bba0 (`mov r0, #0x3f800000` / `str r0, [sp, #0x1c]`, `str sl, [sp, #0x10]` .. `[sp, #0x18]`, `ldr
   r0, [r4, #0xc]` / `bl 0x0102ed04` first, `stm sp, {r7, r8}`, `bl 0x01027a30`, the `bleq 0x0103f428`
   chain from `[sp, #0x1c]`, `bne` / `bl 0x0102f7e0`, `bl 0x010171f8`). Verified against the binary under
   emulation (see swvTransform_TransformVectorValue). */
int32 api::Transform_PostRotateQuat(ISwerveObject *po, const float *quaternion)
{
  int32 result = 0;
  int32 error;
  Transform *transform;
  float value[4];
  float orientation[4];
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    transform = static_cast<Transform *>((RootInterface *)po->pNative);
    orientation[3] = 1.0f;
    orientation[0] = 0;
    orientation[1] = 0;
    orientation[2] = 0;
    value[3] = swv::checkFloat(quaternion[3]);
    value[0] = swv::checkFloat(quaternion[0]);
    value[1] = swv::checkFloat(quaternion[1]);
    value[2] = swv::checkFloat(quaternion[2]);
    swv::vec4Copy(orientation, value);
    if ((orientation[3] == 0) &&
        (orientation[0] == 0) &&
        (orientation[1] == 0) &&
        (orientation[2] == 0))
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    transform->postRotateQuat(orientation);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103BBA8  (file offset 0x3BBA8)  swvTransform_PostScale ====================================== */
/* JSR-184 1.1, Transform.postScale(sx, sy, sz): ISwerveObject slot 12 (+0x30) of Transform (kh_types.h
   SwerveTransformVtbl.PostScale; the three floats as an array of their bits): in an error frame, each
   checked by swv_CheckFloat (error -1001 for a denormal, infinite or NaN float), then
   swvTransform_PostScaleValue(the native Transform, the three). Returns 0, or on an error its result code
   (swv_ErrorToResult). Evidence: 0x0103bba8 - 0x0103bc3c (three `bl 0x0102ed04`, `bl 0x010172a8`).
   Verified against the binary under emulation (see swvTransform_TransformVectorValue). */
int32 api::Transform_PostScale(ISwerveObject *po, const float *scale)
{
  int32 result = 0;
  int32 error;
  Transform *transform;
  float factor[3];
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    transform = static_cast<Transform *>((RootInterface *)po->pNative);
    factor[0] = swv::checkFloat(scale[0]);
    factor[1] = swv::checkFloat(scale[1]);
    factor[2] = swv::checkFloat(scale[2]);
    transform->postScale(factor);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103BC40  (file offset 0x3BC40)  swvTransform_PostTranslate ================================== */
/* JSR-184 1.1, Transform.postTranslate(tx, ty, tz): ISwerveObject slot 13 (+0x34) of Transform (kh_types.h
   SwerveTransformVtbl.PostTranslate; the three floats as an array of their bits): in an error frame, each
   checked by swv_CheckFloat (error -1001 for a denormal, infinite or NaN float), then
   swvTransform_PostTranslateValue(the native Transform, the three; Ghidra had dropped them). Returns 0, or
   on an error its result code (swv_ErrorToResult). Evidence: 0x0103bc40 - 0x0103bcd4 (three `bl
   0x0102ed04`, `bl 0x010172d4` with r1 the local vector). Verified against the binary under emulation (see
   swvTransform_TransformVectorValue). */
int32 api::Transform_PostTranslate(ISwerveObject *po, const float *translation)
{
  int32 result = 0;
  int32 error;
  Transform *transform;
  float offset[3];
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    transform = static_cast<Transform *>((RootInterface *)po->pNative);
    offset[0] = swv::checkFloat(translation[0]);
    offset[1] = swv::checkFloat(translation[1]);
    offset[2] = swv::checkFloat(translation[2]);
    transform->postTranslate((const Vec3 *)offset);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103BCD8  (file offset 0x3BCD8)  swvTransform_SetIdentity ==================================== */
/* JSR-184 1.1, Transform.setIdentity ("Replaces this transformation with the 4x4 identity matrix."):
   ISwerveObject slot 7 (+0x1c) of Transform (swv_InitVtbl_Transform's pVtbl[7];
   SwerveTransformVtbl.SetIdentity). The native object (po->pNative, less 4 when not NULL) goes to
   swvTransform_SetIdentityValue by a tail jump, with no error frame (the spec lists no exception) and
   nothing returned. Ghidra had followed both tail jumps and pasted in swv_Matrix4SetIdentity's stores.
   Evidence: 0x0103bcd8 - 0x0103bce4 (`ldr r0, [r0, #4]` / `cmp r0, #0` / `subne r0, r0, #4` / `b
   0x01021ab4`). */
void api::Transform_SetIdentity(ISwerveObject *po)
{
  Transform *transform = static_cast<Transform *>((RootInterface *)po->pNative);
  /* the binary: a tail jump */
  transform->setIdentity();
}

/* ==== 0x0103BCE8  (file offset 0x3BCE8)  swvTransform_SetMatrix ====================================== */
/* JSR-184 1.1, Transform.set(float[] matrix): ISwerveObject slot 5 (+0x14) of Transform (kh_types.h
   SwerveTransformVtbl.SetMatrix; the array as its length and its float bits): in an error frame, error
   -1302 (NullPointerException, as the spec says; swv_Throw, which does not return) for a NULL matrix, then
   swvTransform_SetMatrixValue (the 16 floats stored, -1301 for fewer)(the native Transform, length,
   matrix). Returns 0, or on an error its result code (swv_ErrorToResult). Evidence: 0x0103bce8 -
   0x0103bd60 (`ldr r0, [r6, #4]` / `subne`, `cmp r4, #0` / `bleq 0x0102f7e0`, `bl 0x01023f50`). Verified
   against the binary under emulation (see swvTransform_TransformVectorValue). */
int32 api::Transform_SetMatrix(ISwerveObject *po, int32 length, const Matrix4 *matrix)
{
  int32 result = 0;
  int32 error;
  Transform *transform;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    transform = static_cast<Transform *>((RootInterface *)po->pNative);
    if (matrix == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    transform->setMatrix(length, (const float *)matrix);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103BD64  (file offset 0x3BD64)  swvTransform_Set ============================================ */
/* JSR-184 1.1, Transform.set(Transform transform): ISwerveObject slot 6 (+0x18) of Transform (kh_types.h
   SwerveTransformVtbl.Set): in an error frame, error -1302 (NullPointerException, as the spec says;
   swv_Throw, which does not return) for a NULL source or one without a native object, then
   swvTransform_SetValue (the matrix copied; Ghidra had given it two phantom parameters)(the native
   Transform, the source's). Returns 0, or on an error its result code (swv_ErrorToResult). Evidence:
   0x0103bd64 - 0x0103bde4 (`ldr r0, [r6, #4]` / `subne`, `ldrne r0, [r5, #4]` / `subne` / `bleq
   0x0102f7e0`, `bl 0x01023f30`). Verified against the binary under emulation (see
   swvTransform_TransformVectorValue). */
int32 api::Transform_Set(ISwerveObject *po, ISwerveObject *pSource)
{
  int32 result = 0;
  int32 error;
  Transform *transform;
  Object3D *source;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    transform = static_cast<Transform *>((RootInterface *)po->pNative);
    source = (Object3D *)(pSource != NULL ? static_cast<Object3D *>((RootInterface *)pSource->pNative) : NULL);
    if (source == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    transform->set((const uint8 *)source);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103BDE8  (file offset 0x3BDE8)  swvTransform_TransformArray ================================= */
/* JSR-184 1.1, Transform.transform(VertexArray in, float[] out, boolean W): ISwerveObject slot 14 (+0x38)
   of Transform (kh_types.h SwerveTransformVtbl.TransformArray; out as its length and its float bits): in
   an error frame, error -1302 (NullPointerException, as the spec says; swv_Throw, which does not return)
   for a NULL in (or one without a native object), then for a NULL out; then
   swvTransform_TransformArrayValue(the native Transform, the native VertexArray, outLength, out, W as 0 or
   1). Returns 0, or on an error its result code (swv_ErrorToResult). Evidence: 0x0103bde8 - 0x0103be94
   (`ldr r7, [sp, #0xb0]` W, `subne r8, r0, #4`, `ldrne r0, [r6, #4]` / `subne r6, r0, #4`, the two `bleq
   0x0102f7e0`, `movs r3, r7` / `movne r3, #1` / `str r3, [sp]`, `bl 0x01025a50`). Verified against the
   binary under emulation (see swvTransform_TransformVectorValue). */
int32 api::Transform_TransformArray(ISwerveObject *po, ISwerveObject *pIn, int32 outLength, Matrix4 *out, int32 w)
{
  int32 result = 0;
  int32 error;
  Transform *transform;
  VertexArray *in;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    transform = static_cast<Transform *>((RootInterface *)po->pNative);
    in = (VertexArray *)(pIn != NULL ? static_cast<VertexArray *>((RootInterface *)pIn->pNative) : NULL);
    if (in == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    if (out == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    transform->transformArray(in, outLength, out, w != 0);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103BE9C  (file offset 0x3BE9C)  swvTransform_TransformVector ================================ */
/* JSR-184 1.1, Transform.transform(float[] vectors): ISwerveObject slot 15 (+0x3c) of Transform
   (kh_types.h SwerveTransformVtbl.TransformVector; the array as its length and its float bits, transformed
   in place): in an error frame, error -1302 (NullPointerException, as the spec says; swv_Throw, which does
   not return) for NULL vectors, then swvTransform_TransformVectorValue(the native Transform, length,
   vectors). Returns 0, or on an error its result code (swv_ErrorToResult). Evidence: 0x0103be9c -
   0x0103bf14 (`ldr r0, [r6, #4]` / `subne`, `cmp r4, #0` / `bleq 0x0102f7e0`, `bl 0x01025b30`). Verified
   against the binary under emulation (see swvTransform_TransformVectorValue). */
int32 api::Transform_TransformVector(ISwerveObject *po, int32 length, Matrix4 *vectors)
{
  int32 result = 0;
  int32 error;
  Transform *transform;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    transform = static_cast<Transform *>((RootInterface *)po->pNative);
    if (vectors == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    transform->transformVector(length, vectors);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103BF18  (file offset 0x3BF18)  swvTransform_Transpose ====================================== */
/* JSR-184 1.1, Transform.transpose ("Transposes this matrix. The contents of this transformation are
   replaced with the result."): ISwerveObject slot 16 (+0x40) of Transform (swv_InitVtbl_Transform's
   pVtbl[0x10]; SwerveTransformVtbl.Transpose). The native object (po->pNative, +4, less 4) goes to
   swvTransform_TransposeValue by a tail jump, with no error frame (the spec lists no exception), so the
   slot returns that one's classification word (1 .. 0x3f, swv_Matrix4Classify), not a result code: not
   0 (GUESS: no caller reads it; kh.mod does not call this slot). Ghidra had pasted in
   swvTransform_TransposeValue and swv_Matrix4Classify, given the function three phantom parameters and
   called swv_Matrix4Transpose with none. Evidence: 0x0103bf18 - 0x0103bf24 (`ldr r0, [r0, #4]` / `cmp
   r0, #0` / `subne r0, r0, #4` / `b 0x01025e20`). */
int32 api::Transform_Transpose(ISwerveObject *po)
{
  Transform *transform = static_cast<Transform *>((RootInterface *)po->pNative);
  return transform->transpose();
}

}   /* namespace swv */
