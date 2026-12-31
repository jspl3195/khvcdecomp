/* vertex_stage.cpp - VertexStage */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01006020  (file offset 0x06020)  swvVertexStage_Reset ======================================== */
/* GUESS: name. Empties a renderer vertex stage (0x114 bytes, see swvVertexStage_Destroy): its five work
   arrays sized to 0 (swvArray_SetCount: the transformed vertices +0x90, the w words +0xb0 and +0xc0, the
   vectors +0xa0, the done bytes +0xd0; the matrices +0xe0 kept), then its positions VertexArray (+4), skin
   (+0xf0) and +0x110 cleared, so the next swvVertexStage_SetPositions starts over. Only
   swvRenderer_ResetVertexStages calls it. Evidence: 0x01006020 - 0x01006074 (`add r0, r0, #0x90` / `#0xb0`
   / `#0xc0` / `#0xa0` / `#0xd0`, `mov r1, #0` / `bl 0x01023184` each, `str r0, [r4, #4]` / `[r4, #0xf0]` /
   `[r4, #0x110]`). Verified against the binary under emulation (unicorn, callees stubbed): 3,500 cases
   with the others of its round, the same. */
void VertexStage::reset()
{
  ((Array *)(&field_90[0]))->setCount(0);
  ((Array *)(&field_b0[0]))->setCount(0);
  ((Array *)(&field_b0[1]))->setCount(0);
  ((Array *)(&field_90[1]))->setCount(0);
  field_d0.setCount(0);
  field_04 = NULL;
  field_f0 = NULL;
  field_110 = 0;
}

/* ==== 0x01009EAC  (file offset 0x09EAC)  swvVertexStage_ProjectedVertex ============================== */
/* GUESS: name. One vertex of a vertex stage divided by its w (16.16 fixed point; the stage's vector +0x94
   and word +0xb4, swvVertexStage_Vertex's, 12 bytes and one word a vertex): the projected vectors (array
   +0xa0, data +0xa4) and the reciprocals (array +0xc0, data +0xc4) are first sized to the stage's vertex
   count (+0x98, swvArray_SetCount) when they are empty. A vertex already done (bit 1 of its done byte,
   +0xd4) gives its stored reciprocal; otherwise the bit is set and the vector copied; w 1.0 (0x10000) is
   left at that, *reciprocal 1.0 (and none stored at +0xc4). Else w is halved to 1.0 or below, the halvings
   counted (+0x10c), and its reciprocal taken (swv_FixedReciprocal, +0x108), both kept for the next vertex
   with the same w (+0x104); the vector is shifted right by the count, each coordinate multiplied by the
   reciprocal (signed 32 x 32 -> 64, MULTIPLY_SIGNED_WORDS, bits 16..47 kept), and 1/w (the reciprocal >>
   the count) stored and given. Returns the projected vector. Called by swvRenderer_DrawSubmesh for the
   raster vertices. Evidence: 0x01009eac - 0x0100a028 (`ldr r0, [r4, #0xa8]` / `bleq 0x01023184`, `ldr r0,
   [r4, #0xc8]` / `bleq 0x01023184`, `ldrb r2, [r1, r6]!` / `tst r2, #2`, `orr r2, r2, #2` / `strb`, the
   three copies, `cmp r0, #0x10000` / `streq r0, [r8]`, `ldr r1, [r4, #0x104]`, the halving loop 0x01009f78
   - 0x01009f8c, `bl 0x0102f080` / `str r0, [r4, #0x108]`, `asr r1, r1, r0` three times, `smull` / `lsr
   #0x10` / `orr lsl #16` three times, `asr r1, r1, r2` / `str r1, [r0]` / `str r1, [r8]`). Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
int32 *VertexStage::projectedVertex(int32 index, int32 *reciprocal)
{
  const int32 *vector = ((int32 *)field_90[0].items) + index * 3;
  int32 *projected;
  uint8 *done;
  int32 w;
  int32 shift;
  int32 scale;
  int64 product;
  int32 k;

  if (field_90[1].count == 0)
    ((Array *)(&field_90[1]))->setCount(field_90[0].count);
  if (field_b0[1].count == 0)
    ((Array *)(&field_b0[1]))->setCount(field_90[0].count);
  projected = ((int32 *)field_90[1].items) + index * 3;
  done = field_d0.items + index;
  if ((*done & 2) != 0) {
    *reciprocal = ((int32 *)field_b0[1].items)[index];
    return projected;
  }
  *done |= 2;
  for (k = 0; k < 3; k++)
    projected[k] = vector[k];
  w = ((int32 *)field_b0[0].items)[index];
  if (w == 0x10000) {
    *reciprocal = 0x10000;
    return projected;
  }
  if (w != field_104) {
    field_104 = w;
    field_10c = 0;
    for (; w > 0x10000; w >>= 1)
      field_10c += 1;
    field_108 = swv::fixedReciprocal(w);
  }
  shift = field_10c;
  for (k = 0; k < 3; k++)
    projected[k] >>= shift;
  scale = field_108;
  for (k = 0; k < 3; k++) {
    product = (int64)(int32)(scale) * (int32)(projected[k]);
    projected[k] = (int32)(product >> 16);
  }
  w = field_108 >> field_10c;
  ((int32 *)field_b0[1].items)[index] = w;
  *reciprocal = w;
  return projected;
}

/* ==== 0x0100A470  (file offset 0x0A470)  swvVertexStage_BuildMatrices ================================ */
/* GUESS: name. Makes a renderer vertex stage's fixed-point matrices for the float matrix matrix (see
   swvVertexStage_SetClipTransform for the stage's fields). The work arrays sized for the positions' vertex
   count (the VertexArray +4, its +0x1c; swvArray_SetCount): the transformed vectors +0x90, the w words
   +0xb0 and the done bytes +0xd0 (cleared, thunk_swv_memset) to it, the vectors +0xa0 and the w words
   +0xc0 to 0. The positions' own transform: a uniform scale by the scale +0xf4 times 65536 (0x47800000;
   swv_fmul, swv_Matrix4ScaleUniform), then the bias +0xf8 (swv_Matrix4TranslateVector); its classification
   word set to 0x20 first. swvVertexArray_UpdateBounds gives the positions' largest magnitude, and that + 1
   goes to swvFixedMatrix_FromFloat as the bits to fit. Without a skin (+0xf0 NULL): matrix applied
   (swv_Matrix4PreMultiply), one fixed matrix (+0xe0 sized to 1), the identity when the word is still 0x20
   (swv_Matrix4SetIdentity), and swvFixedMatrix_FromFloat with 1 (its value the result). With a
   SkinnedMesh: its bone sets made (swvSkin_BuildBoneSets), one fixed matrix per set (its +0xd8; +0xe0
   sized to it), each the scaled matrix copied (swv_Matrix4Copy), the set's matrix
   (swvSkinnedMesh_BoneSetMatrix) and matrix applied, and swvFixedMatrix_FromFloat on the set's 0x50-byte
   entry (+0xe4 + set * 0x50) with 0; the values OR-ed. wantVisible is swvFixedMatrix_FromFloat's
   testVisible (the clip volume test). +0x110 set to 1 (the matrices made). Returns the value (the caller's
   *visible). Called by swvVertexStage_SetClipTransform and swvVertexStage_EyeVertex (with 0, when +0x110
   is 0). Evidence: 0x0100a470 - 0x0100a61c (`ldr r0, [r0, #4]` / `ldr r5, [r0, #0x1c]`, five `bl
   0x01023184`, `bl 0x01039df0`, `mov r0, #0x20` / `str r0, [sp, #0x88]`, `ldr r1, =0x47800000` / `bl
   0x0103f604` / `bl 0x0101da48`, `add r1, r4, #0xf8` / `bl 0x01025d30`, `bl 0x0100f9f8`, `ldr r7, [r4,
   #0xf0]` / `beq`, `bl 0x0101790c` / `ldr r7, [r7, #0xd8]`, `bl 0x010296e8` / `bl 0x0100fe8c` / `bl
   0x0101749c` twice / `bl 0x01022c5c` / `orr r6, r0, r6`; `ldr r0, [sp, #0x88]` / `cmp r0, #0x20` / `bleq
   0x01012568`, `add r2, fp, #1` / `str r3, [sp]` 1, `str r0, [r4, #0x110]`). Its r3 is not read: Ghidra
   had added it at swvVertexStage_EyeVertex. Verified against the binary under emulation (unicorn, callees
   stubbed): 4,000 cases, the same. */
uint32 VertexStage::buildMatrices(const Matrix4 *matrix, int32 wantVisible)
{
  int32 count = field_04->vertexCount;
  uint32 visible = 0;
  Matrix4 scaled;
  Matrix4 product;
  int32 bits;
  SkinnedMesh *skin;
  int32 setCount;
  int32 i;

  ((Array *)(&field_90[0]))->setCount(count);
  ((Array *)(&field_b0[0]))->setCount(count);
  ((Array *)(&field_b0[1]))->setCount(0);
  ((Array *)(&field_90[1]))->setCount(0);
  field_d0.setCount(count);
  if (count != 0)
    memset(field_d0.items, 0, (uint32)count);
  scaled.flags = 0x20;
  swv::matrix4ScaleUniform(&scaled, (field_f4 * 65536.0f));
  swv::matrix4TranslateVector(&scaled, (const Vec3 *)(&field_f8));
  bits = field_04->updateBounds();
  skin = field_f0;
  if (skin == NULL) {
    swv::matrix4PreMultiply(&scaled, matrix);
    field_e0.setCount(1);
    if (scaled.flags == 0x20)
      swv::matrix4SetIdentity(&scaled);
    visible = (uint32)swv::fixedMatrixFromFloat(((uint32 *)field_e0.items), &scaled, bits + 1, wantVisible, 1);
  }
  else {
    skin->buildBoneSets();
    setCount = skin->field_d0.count;
    field_e0.setCount(setCount);
    for (i = 0; i < setCount; i++) {
      swv::matrix4Copy(&product, &scaled);
      swv::matrix4PreMultiply(&product, field_f0->boneSetMatrix(i));
      swv::matrix4PreMultiply(&product, matrix);
      visible |= (uint32)swv::fixedMatrixFromFloat((uint32 *)(field_e0.items + i * 0x50), &product, bits + 1, wantVisible, 0);
    }
  }
  field_110 = 1;
  return visible;
}

/* ==== 0x0100FDEC  (file offset 0x0FDEC)  swvVertexStage_Normal ======================================= */
/* GUESS: name. One vertex of a normal stage (the renderer's +0x630; layout as swvVertexStage_Vertex's):
   when not done yet (bit 0 of its done byte, +0xd4), transformed by the stage's matrix (+0xe4), or with a
   SkinnedMesh (+0xf0; swvSkin_BuildBoneSets first) by its bone set's (the set index from the skin's +0xe4
   halfwords, 0x50 bytes a matrix), with swvVertexArray_TransformVertex (no w) into the stage's vector
   (+0x94, 12 bytes a vertex), made unit length (swv_Vec3Normalize), and the done byte set to 1. Returns
   the vector. swvRenderer_DrawSubmesh takes each slot's normal from it. Evidence: 0x0100fdec - 0x0100fe88
   (`ldrb r0, [r0]` / `tst r0, #1` / `popne`, `bl 0x0101790c`, `ldrh r0, [r0]` / `add r2, r1, r0, lsl #4`,
   `mov r3, #0` / `str r3, [sp]` / `bl 0x010257fc`, `bl 0x01026468`, `strb r1, [r0, r5]!`). Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
int32 *VertexStage::normal(int32 index)
{
  SkinnedMesh *skin;
  const uint8 *matrix;

  if (((field_d0.items)[index] & 1) == 0) {
    skin = field_f0;
    matrix = field_e0.items;
    if (skin != NULL) {
      skin->buildBoneSets();
      matrix = field_e0.items + ((uint16 *)skin->field_e0.items)[index] * 0x50;
    }
    field_04->transformVertex(index, (const int32 *)matrix, ((int32 *)field_90[0].items) + index * 3, NULL);
    swv::vec3Normalize((Vec3 *)(((int32 *)field_90[0].items) + index * 3));
    (field_d0.items)[index] = 1;
  }
  return ((int32 *)field_90[0].items) + index * 3;
}

/* ==== 0x01010148  (file offset 0x10148)  swvVertexStage_TexCoord ===================================== */
/* GUESS: name. One vertex of a texture coordinate stage (the renderer's +0x744 + 0x114 a unit; layout as
   swvVertexStage_Vertex's): when not done yet (bit 0 of its done byte, +0xd4) and there is a matrix
   (+0xe4, or with a SkinnedMesh, +0xf0, its bone set's: swvSkin_BuildBoneSets, the skin's +0xe4 halfwords,
   0x50 bytes a matrix; none: nothing done, the flag left clear), transformed with
   swvVertexArray_TransformVertex into the stage's vector (+0x94) and word (+0xb4), the word also kept as
   the vector's third component; then s and t divided by it (the q of a projective texture transform)
   unless it is 1.0 (0x10000) or 0: when it is a power of two that the matrix's exponent (its +0x48; GUESS:
   the fixed-point matrix's scale shift) explains, 1.0 shifted by 16 less it, s and t shifted the same way
   (left, or right arithmetic); else times its reciprocal (swv_FixedReciprocal, kept for the next vertex
   with the same word: +0x104 the word, +0x108 the reciprocal; signed 32 x 32 -> 64, MULTIPLY_SIGNED_WORDS,
   bits 16..47 kept). The done byte then set to 1. Returns the vector. swvRenderer_DrawSubmesh takes each
   unit's coordinates from it. Ghidra had made it return 64 bits (r1 is not read). Evidence: 0x01010148 -
   0x010102c4 (`tst r0, #1` / `popne`, `bl 0x0101790c`, `cmp r7, #0` / `beq 0x010102bc`, `str r3, [sp]` /
   `bl 0x010257fc`, `cmp r0, #0x10000` / `cmpne r0, #0` / `str r0, [r5, #8]`, `ldr r1, [r7, #0x48]` / `rsb
   r1, r1, #0x10`, `lslge` / `cmpge` / `bne`, `asr r2, r0, r1` / `cmp r2, #0x10000`, `ldr r1, [r4, #0x104]`
   / `bl 0x0102f080` / `str r0, [r4, #0x108]`, `smull` / `lsr #0x10` / `orr lsl #16` twice, `strb sb, [r0,
   r6]!`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the
   same. */
int32 *VertexStage::texCoord(int32 index)
{
  SkinnedMesh *skin;
  const uint8 *matrix;
  int32 *vector;
  int32 w;
  int32 shift;
  int64 product;

  if (((field_d0.items)[index] & 1) == 0) {
    skin = field_f0;
    matrix = field_e0.items;
    if (skin != NULL) {
      skin->buildBoneSets();
      matrix = field_e0.items + ((uint16 *)skin->field_e0.items)[index] * 0x50;
    }
    if (matrix != NULL) {
      field_04->transformVertex(index, (const int32 *)matrix, ((int32 *)field_90[0].items) + index * 3, ((int32 *)field_b0[0].items) + index);
      w = ((int32 *)field_b0[0].items)[index];
      vector = ((int32 *)field_90[0].items) + index * 3;
      vector[2] = w;
      if (w != 0x10000 && w != 0) {
        shift = 0x10 - *(const int32 *)(matrix + 0x48);
        if (shift >= 0 && w << shift == 0x10000) {
          vector[0] <<= shift;
          vector[1] <<= shift;
        }
        else if (shift < 0 && w >> -shift == 0x10000) {
          vector[0] >>= -shift;
          vector[1] >>= -shift;
        }
        else {
          if (field_104 != w) {
            field_104 = w;
            field_108 = swv::fixedReciprocal(w);
          }
          product = (int64)(int32)(field_108) * (int32)(vector[0]);
          vector[0] = (int32)(product >> 16);
          product = (int64)(int32)(field_108) * (int32)(vector[1]);
          vector[1] = (int32)(product >> 16);
        }
      }
      (field_d0.items)[index] = 1;
    }
  }
  return ((int32 *)field_90[0].items) + index * 3;
}

/* ==== 0x0101070C  (file offset 0x1070C)  swvVertexStage_EyeVertex ==================================== */
/* GUESS: name. One vertex of the eye (model-view) stage (the renderer's +0x51c; layout as
   swvVertexStage_Vertex's), for the lighting and the fog: the stage's fixed-point matrices made first when
   they are not (+0x110 0: swvVertexStage_BuildMatrices with the stage's float matrix +8, no visible test);
   the matrix the stage's (+0xe4) or, with a SkinnedMesh (+0xf0; swvSkin_BuildBoneSets), its bone set's
   (the skin's +0xe4 halfwords, 0x50 bytes a matrix). When the vertex is not done (bit 0 of its done byte,
   +0xd4) it is transformed (swvVertexArray_TransformVertex into the vector +0x94 and word +0xb4) with the
   matrix's w shift (its +0x44, swvFixedMatrix_FromFloat's shiftA) cleared for the transform and put back
   after, and the done byte set to 1. *vector gets the vector's address, *w the word and *shift the w shift
   (swvRenderer_DrawSubmesh scales the eye position back by them). Returns nothing: the binary's r0 is a
   leftover (the shift). Evidence: 0x0101070c - 0x01010814 (`ldr r0, [r0, #0x110]` / `bne`, `add r1, r4,
   #8` / `bl 0x0100a470`, `bl 0x0101790c`, `ldrh r0, [r0]` / `add r6, r1, r0, lsl #4`, `tst r0, #1` /
   `beq`, `ldr r0, [r6, #0x44]` / `str r0, [sb]`, `ldr r8, [r6, #0x44]` / `str r0, [r6, #0x44]` / `bl
   0x010257fc` / `str r8, [r6, #0x44]`, `strb r1, [r0, r5]!`). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases, the same. */
void VertexStage::eyeVertex(int32 index, int32 **vector, int32 *w, int32 *shift)
{
  SkinnedMesh *skin;
  uint8 *matrix;
  int32 saved;

  if (field_110 == 0)
    buildMatrices(&field_08, 0);
  skin = field_f0;
  matrix = field_e0.items;
  if (skin != NULL) {
    skin->buildBoneSets();
    matrix = field_e0.items + ((uint16 *)skin->field_e0.items)[index] * 0x50;
  }
  if (((field_d0.items)[index] & 1) != 0) {
    *vector = ((int32 *)field_90[0].items) + index * 3;
    *w = ((int32 *)field_b0[0].items)[index];
    *shift = *(int32 *)(matrix + 0x44);
    return;
  }
  saved = *(int32 *)(matrix + 0x44);
  *(int32 *)(matrix + 0x44) = 0;
  field_04->transformVertex(index, (const int32 *)matrix, ((int32 *)field_90[0].items) + index * 3, ((int32 *)field_b0[0].items) + index);
  *(int32 *)(matrix + 0x44) = saved;
  (field_d0.items)[index] = 1;
  *vector = ((int32 *)field_90[0].items) + index * 3;
  *w = ((int32 *)field_b0[0].items)[index];
  *shift = saved;
}

/* ==== 0x01010E84  (file offset 0x10E84)  swvVertexStage_Vertex ======================================= */
/* GUESS: name. One vertex of a vertex stage, transformed when it is not done yet (bit 0 of its done byte,
   +0xd4): by the stage's fixed-point matrix (+0xe4), or with a SkinnedMesh (+0xf0; swvSkin_BuildBoneSets
   first) by its bone set's (the set index from the skin's +0xe4 halfwords, 0x50 bytes a matrix), with
   swvVertexArray_TransformVertex into the stage's vector (+0x94, 12 bytes a vertex) and word (+0xb4); its
   done byte then set to 1. *vector gets the vector's address and, when w is not NULL, *w the word.
   Evidence: 0x01010e84 - 0x01010f5c (`ldr r0, [r0, #0xd4]` / `ldrb r0, [r0]` / `tst r0, #1`, `add r7, r1,
   r1, lsl #1` / `add r0, r0, r7, lsl #2` / `str r0, [sb]`, `cmp r6, #0` / `popeq`, `ldr r0, [r4, #0xb4]` /
   `str r0, [r6]`, `bl 0x0101790c`, `ldrh r0, [r0]` / `add r2, r1, r0, lsl #4`, `bl 0x010257fc`, `strb r1,
   [r0, r5]!`). Verified against the binary under emulation (unicorn, every callee stubbed): 8,000 cases
   (with swvVertexStage_SetClipTransform), every call, its arguments and the stores the same, 0 mismatches.
   */
void VertexStage::vertex(int32 index, int32 **vector, int32 *w)
{
  SkinnedMesh *skin;
  const uint8 *matrix;

  if (((field_d0.items)[index] & 1) == 0) {
    skin = field_f0;
    matrix = field_e0.items;
    if (skin != NULL) {
      skin->buildBoneSets();
      matrix = field_e0.items + ((uint16 *)skin->field_e0.items)[index] * 0x50;
    }
    field_04->transformVertex(index, (const int32 *)matrix, ((int32 *)field_90[0].items) + index * 3, ((int32 *)field_b0[0].items) + index);
    (field_d0.items)[index] = 1;
  }
  *vector = ((int32 *)field_90[0].items) + index * 3;
  if (w != NULL)
    *w = ((int32 *)field_b0[0].items)[index];
}

/* ==== 0x010125E4  (file offset 0x125E4)  swvVertexStage_SetEyeTransform ============================== */
/* GUESS: name. Binds positions and an eye-space (model-view) matrix to a vertex stage
   (swvRenderer_PrepareVertices' second stage, GUESS: for the lighting). A vertex stage (0x114 bytes; the
   renderer has them at +0x408, +0x51c and +0x630, reset by swvVertexStage_Reset): +4 the VertexArray of
   positions, +8 the float matrix, +0x94 / +0xb4 / +0xd4 the items of its dynamic arrays +0x90 (12-byte
   transformed vectors), +0xb0 (words, GUESS: w) and +0xd0 (a done byte per vertex), +0xe4 the fixed-point
   matrices (0x50 bytes each, one per bone set), +0xf0 the SkinnedMesh or NULL, +0xf4 the positions' scale
   and +0xf8 .. +0x100 their bias. The bind is skipped when nothing changed: the same VertexArray (its
   +0x38 0, GUESS: not edited since), each bias component within 1.5e-5 of the kept one (swv_frsb, the
   absolute value, swv_fcmp_c, written with common.h's FLOAT_LE), the same scale (swv_fcmp_a, FLOAT_EQ) and
   the same matrix (swv_Matrix4Equal). Otherwise the array, the matrix (swv_Matrix4Assign), the bias and
   the scale are kept, and +0x110 cleared (GUESS: the stage's vertices out of date). Returns nothing: the
   binary's r0 is a leftover (swv_Matrix4Equal's value or 0). Evidence: 0x010125e4 - 0x010126c8 (`ldr r0,
   [r0, #4]` / `cmp r0, #0`, `cmp r0, r6` / `ldreq r0, [r6, #0x38]` / `cmpeq r0, #0`, three `bl 0x0103f030`
   / `bic` / `bl 0x0103f59c` / `bhi`, `blls 0x0103f428` / `bne`, `bl 0x0102c670` / `popne`, `str r6, [r4,
   #4]` / `bl 0x01027acc`, `str r8, [r4, #0xf4]!` / `str r1, [r4, #0xc]` / `str r0, [r4, #0x1c]`). Verified
   against the binary under emulation (unicorn, every callee stubbed): 8,000 cases (with
   swvVertexStage_SetClipTransform), every call, its arguments and the stores the same, 0 mismatches. */
void VertexStage::setEyeTransform(const VertexArray *positions, const Matrix4 *matrix, float scale, const float *bias)
{
  float difference;

  if (field_04 != NULL && field_04 == positions && positions->field_38 == 0 && (difference = Math::fabsf((field_f8 - bias[0])), (difference <= 1.5e-05f)) && (difference = Math::fabsf((field_fc - bias[1])), (difference <= 1.5e-05f)) && (difference = Math::fabsf((field_100 - bias[2])), (difference <= 1.5e-05f)) && ((field_f4) == scale) && swv::matrix4Equal((const uint32 * ) & field_08, (const uint32 *)matrix) != 0)
    return;
  field_04 = (VertexArray *)positions;
  swv::matrix4Assign(&field_08, matrix);
  field_f8 = bias[0];
  field_fc = bias[1];
  field_f4 = scale;
  field_100 = bias[2];
  field_110 = 0;
}

/* ==== 0x010127FC  (file offset 0x127FC)  swvVertexStage_SetClipTransform ============================= */
/* GUESS: name. Binds positions and a clip-space matrix to a vertex stage (swvRenderer_PrepareVertices'
   first stage, and swvRenderer_DrawSprite3D's). A vertex stage (0x114 bytes; the renderer has them at
   +0x408, +0x51c and +0x630, reset by swvVertexStage_Reset): +4 the VertexArray of positions, +8 the float
   matrix, +0x94 / +0xb4 / +0xd4 the items of its dynamic arrays +0x90 (12-byte transformed vectors), +0xb0
   (words, GUESS: w) and +0xd0 (a done byte per vertex), +0xe4 the fixed-point matrices (0x50 bytes each,
   one per bone set), +0xf0 the SkinnedMesh or NULL, +0xf4 the positions' scale and +0xf8 .. +0x100 their
   bias. The bind is skipped when nothing changed: the same VertexArray (its +0x38 0, GUESS: not edited
   since), each bias component within 1.5e-5 of the kept one (swv_frsb, the absolute value, swv_fcmp_c,
   written with common.h's FLOAT_LE), the same scale (swv_fcmp_a, FLOAT_EQ) and the same matrix
   (swv_Matrix4Equal). Otherwise the array, the matrix (swv_Matrix4Assign), the bias and the scale are kept
   (only when no visible flag is asked for; with one the bind always happens) and
   swvVertexStage_BuildMatrices makes the stage's fixed-point matrices (its third argument whether the flag
   is asked for); its value goes to *visible. Returns nothing: the binary's r0 is a leftover
   (swv_Matrix4Equal's or swvVertexStage_BuildMatrices's value). Evidence: 0x010127fc - 0x01012900 (`ldr
   r6, [sp, #0x2c]` / `cmp r6, #0` / `bne`, `ldr r0, [r4, #4]` / `cmp r0, r7` / `ldreq r0, [r7, #0x38]` /
   `cmpeq r0, #0`, three `bl 0x0103f030` / `bic r0, r0, #0x80000000` / `bl 0x0103f59c` / `bhi`, `blls
   0x0103f428` / `bne`, `bl 0x0102c670` / `popne`, `str r7, [r4, #4]` / `bl 0x01027acc`, the four stores,
   `movs r2, r6` / `movne r2, #1` / `bl 0x0100a470` / `strne r0, [r6]`). Verified against the binary under
   emulation (unicorn, every callee stubbed): 8,000 cases (the four stage functions, in three runs, one set
   up to reach the skipped bind), every call, its arguments and the stores the same, 0 mismatches. */
void VertexStage::setClipTransform(const VertexArray *positions, const Matrix4 *matrix, float scale, const float *bias, uint32 *visible)
{
  float difference;
  uint32 result;

  if (visible == NULL && field_04 != NULL && field_04 == positions && positions->field_38 == 0 && (difference = Math::fabsf((field_f8 - bias[0])), (difference <= 1.5e-05f)) && (difference = Math::fabsf((field_fc - bias[1])), (difference <= 1.5e-05f)) && (difference = Math::fabsf((field_100 - bias[2])), (difference <= 1.5e-05f)) && ((field_f4) == scale) && swv::matrix4Equal((const uint32 * ) & field_08, (const uint32 *)matrix) != 0)
    return;
  field_04 = (VertexArray *)positions;
  swv::matrix4Assign(&field_08, matrix);
  field_f8 = bias[0];
  field_fc = bias[1];
  field_100 = bias[2];
  field_f4 = scale;
  result = buildMatrices(matrix, visible != NULL);
  if (visible != NULL)
    *visible = result;
}

/* ==== 0x010254F0  (file offset 0x254F0)  swvVertexStage_TransformAll ================================= */
/* GUESS: name. Transforms all of a vertex stage's positions (its VertexArray, +4; count its +0x1c) at once
   (swvVertexArray_TransformRange, into the vectors +0x94 and words +0xb4) and marks each vertex done
   (+0xd4). One fixed-point matrix (+0xe4) for all, unless the stage has a SkinnedMesh (+0xf0) whose bone
   sets (swvSkin_BuildBoneSets brings them up to date; their count +0xd8) are more than one: then it is
   asked again and each vertex is done alone with its set's matrix (the set index from its +0xe4 halfwords,
   0x50 bytes a matrix). Returns nothing: the binary's r0 is a leftover (0, or the loop index). Evidence:
   0x010254f0 - 0x010255d8 (`ldr r0, [r0, #4]` / `ldr r5, [r0, #0x1c]`, `ldr r6, [r4, #0xf0]`, `bl
   0x0101790c` / `ldr r0, [r6, #0xd8]` / `cmp r0, #1` / `ble`, the second `bl 0x0101790c`, `ldrh r0, [r0]`
   / `add r0, r0, r0, lsl #2` / `add ip, ip, r0, lsl #4`, the two `bl 0x010258d0`, `strb r2, [r1, r0]!`).
   Verified against the binary under emulation (unicorn, every callee stubbed): 8,000 cases (with
   swvVertexStage_SetClipTransform), every call, its arguments and the stores the same, 0 mismatches. */
void VertexStage::transformAll()
{
  int32 count = field_04->vertexCount;
  SkinnedMesh *skin = field_f0;
  int32 index;

  if (skin != NULL && (skin->buildBoneSets(), skin->field_d0.count > 1)) {
    skin = field_f0;
    skin->buildBoneSets();
    for (index = 0; index < count; index++)
      field_04->transformRange(index, index + 1, (const int32 *)(field_e0.items + ((uint16 *)skin->field_e0.items)[index] * 0x50), ((int32 *)field_90[0].items), ((int32 *)field_b0[0].items));
  }
  else
    field_04->transformRange(0, count, ((const int32 *)field_e0.items), ((int32 *)field_90[0].items), ((int32 *)field_b0[0].items));
  for (index = 0; index < count; index++)
    (field_d0.items)[index] = 1;
}

/* ==== 0x01028BB0  (file offset 0x28BB0)  swvVertexStage_Construct ==================================== */
/* GUESS: name. Constructs a renderer vertex stage (0x114 bytes; allocated, helper_malloc, when stage is
   NULL, and NULL returned when that fails; the renderer constructor builds its +0x408, +0x51c and +0x630
   with it and swv_vec_ctor its array of two at +0x744): its vtable 0x0100235C (swvVertexStage_Destroy), +4
   (the positions) 0, the classification words of its two float matrices (+0x48 and +0x8c) 0x20; six engine
   dynamic arrays built inline (swvArray_Construct's stores: the base vtable 0x01001EAC, items, count and
   capacity 0, then the class's vtable): the transformed vectors +0x90 and projected vectors +0xa0
   (VertexStageVectorArray, 0x01002570), the w words +0xb0 and reciprocals +0xc0 (FixedArray, 0x01001EFC),
   the done bytes +0xd0 (the byte array, 0x01001FAC) and the fixed-point matrices +0xe0
   (VertexStageEntryArray, 0x010024F0); +0xf0 (the SkinnedMesh) and +0xf8 .. +0x110 0 (+0xf4, the scale, is
   left). Returns the stage. Evidence: 0x01028bb0 - 0x01028cac (`mov r0, #0x114` / `bl 0x0102cbf8` /
   `popeq`, the vtable store, `mov r3, #0x20` / `str r3, [r0, #0x48]` / `str r3, [r0, #0x8c]`, the
   interleaved base and class vtable stores with the literals 0x01028cb0 - 0x01028cc4, the `str r1` of 0).
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
VertexStage::VertexStage()   /* 0x114 bytes */
{
  int32 i;

  field_04 = 0;
  field_08.flags = 0x20;
  field_8c = 0x20;

  field_f0 = 0;
  for (i = 0xf8; i <= 0x110; i += 4)
    *(uint32 *)((uint8 *)this + i) = 0;
}

/* ==== 0x0102AB04  (file offset 0x2AB04)  swvVertexStage_Destroy ====================================== */
/* GUESS: name. A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), slot +0x0
   of the engine vtable 0x0100235C (one slot): the destructor of a renderer vertex stage (0x114 bytes;
   constructor swvVertexStage_Construct; the renderer keeps five, +0x408, +0x51c, +0x630 and an array of
   two at +0x744, and swvRenderer_Destroy destroys them; swvVertexStage_SetClipTransform,
   swvVertexStage_SetEyeTransform, swvVertexStage_Vertex). Its table stored again, then its six arrays torn
   down inline, last first, each ending with the root table 0x0100203C: the 0x50-byte matrices (+0xe0,
   vtable 0x010024F0, swvVertexStageEntryArray_Destroy's body), the done bytes (+0xd0, a byte array,
   0x01001FAC), two word arrays (+0xc0 and +0xb0, the w words, vtable 0x01001EFC: helper_free on the items
   and, when the count is -1, on the new buffer) and the two arrays of 12-byte vectors (+0xa0, and +0x90
   the transformed vertices, vtable 0x01002570, swvVertexStageVectorArray_Destroy's body: swv_vec_delete
   with 12 and swvVertexStageVector_Destroy on the items and, when the count is -1, on the new buffer). The
   stage's own table is not replaced by the root's. When deleting is set the stage is freed (helper_free's
   third entry, 0x01029910; a tail jump at 0x0102ac68). Evidence: 0x0102ab04 - 0x0102ac6c (`str r0, [r4]`,
   `str r0, [r4, #0xe0]` / `#0xd0` / `#0xc0` / `#0xb0` / `#0xa0` / `#0x90`, `bl 0x01029908` / `bleq
   0x01029908`, `mov r1, #0xc` / `bl 0x01000474`, `str r7, [r5]`, `cmp sb, #0` / `bne 0x01029910`; the
   literals 0x0102ac70 - 0x0102ac88). Verified against the binary under emulation (unicorn, callees
   stubbed): 4,000 cases with the other eleven, the same. */
VertexStage::~VertexStage()
{
}

}   /* namespace swv */
