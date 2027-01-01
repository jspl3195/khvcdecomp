/* swv_math.cpp - free functions */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01004FB8  (file offset 0x04FB8)  swv_ColourClamp ============================================= */
/* GUESS: name. Clamps a lighting colour (three int32, red, green, blue, in 8.8 fixed point: 0x100 is 1.0)
   to 0 .. 1.0, in place. Evidence (0x01004fb8 - 0x01005008): for each word `cmp #0` / `strlt` 0, else `cmp
   #0x100` / `strgt` 0x100 (the blue's `bxlt lr` returns early); r0 is left as it came and the caller does
   not read it. Only swvRenderer_DrawSubmesh calls it, last, on each vertex's lit colour (after its colour
   terms, swv_ColourModulate / swv_ColourAdd, and each light's swvLight_Shade). */
void colourClamp(int32 *colour)
{
  if (colour[0] < 0)
    colour[0] = 0;
  else if (colour[0] > 0x100)
    colour[0] = 0x100;
  if (colour[1] < 0)
    colour[1] = 0;
  else if (colour[1] > 0x100)
    colour[1] = 0x100;
  if (colour[2] < 0)
    colour[2] = 0;
  else if (colour[2] > 0x100)
    colour[2] = 0x100;
}

/* ==== 0x0100E4E8  (file offset 0x0E4E8)  swvQuaternion_Exp =========================================== */
/* GUESS: name. The quaternion exponential, in place, of a pure quaternion (x, y, z; w is not read): with
   the length t of (x, y, z) (math_sqrt of the sum of squares, as a double), x, y and z are scaled by
   sin(t) / t when t is above 1.5e-5 (WORD_HEXADECIMAL_377BA882, the engine's epsilon), and w becomes
   cos(t). Floats as their bits, the doubles of math_sqrt / math_sin / math_cos through swv_f2d / swv_d2f.
   No return value (r0 is the new w). Called twice by swvKeyframeSequence_BuildTangents for the SQUAD
   tangents (on the halved exponents). Evidence: 0x0100e4e8 - 0x0100e5a8 (three `bl 0x0103f604` squares and
   two `bl 0x0103eee8` sums, `bl 0x0103ee80` / `bl 0x01000810` / `bl 0x0103d3d4`, `ldr r1` 0x377ba882 / `bl
   0x0103f534` / `bls 0x0100e594`, `bl 0x01000728`, `bl 0x0103f250` the division, three `bl 0x0103f604` /
   `str`, `bl 0x01000550` / `str r0, [r4, #0xc]`). Verified against the binary under emulation (unicorn,
   callees stubbed): 3,000 cases, the same. */
void quaternionExp(float *quaternion)
{
  float length;
  float scale;

  length = ((quaternion[1] * quaternion[1]) + (quaternion[0] * quaternion[0]));
  length = (float)Math::sqrt((double)((quaternion[2] * quaternion[2]) + length));
  if ((length > 1.5e-05f)) {
    scale = ((float)Math::sin((double)length) / length);
    quaternion[0] = (quaternion[0] * scale);
    quaternion[1] = (quaternion[1] * scale);
    quaternion[2] = (quaternion[2] * scale);
  }
  quaternion[3] = (float)Math::cos((double)length);
}

/* ==== 0x0100EFE4  (file offset 0x0EFE4)  swv_ColourScale ============================================= */
/* GUESS: name. Scales a lighting colour (three int32, red, green, blue, in 8.8 fixed point) by factor
   (16.16), in place: the factor to 8.8 (>> 8, arithmetic), clamped to +-1024.0 (+-0x40000, so that
   no product overflows 32 bits), then colour = factor * colour >> 8. Evidence: 0x0100efe4 - 0x0100f028
   (`asr #8`, `cmp` / `movgt` 0x40000, `cmn` / `ldrlt` COLOUR_SCALE_MIN, a `mul` / `asr #8` / `str` for
   each word). Used by the light terms (a light's colour by its intensity and attenuation, before
   swv_ColourModulate and swv_ColourAdd) and by swvProceduralImage_Generate (three calls a pixel). */
void colourScale(int32 *colour, int32 factor)
{
  factor >>= 8;
  if (factor > 0x40000)
    factor = 0x40000;
  if (factor < -0x40000)
    factor = (int32)COLOUR_SCALE_MIN;
  colour[0] = factor * colour[0] >> 8;
  colour[1] = factor * colour[1] >> 8;
  colour[2] = factor * colour[2] >> 8;
}

/* ==== 0x0100F1FC  (file offset 0x0F1FC)  swv_QuaternionToAngleAxis =================================== */
/* GUESS: name. A unit quaternion (x, y, z, w: float bits) as an angle and an axis (JSR-184 1.1,
   Transformable.getOrientation, which turns the angle into degrees): |v| = sqrt(x x + y y + z z)
   (math_sqrt through double), *angle = 2 atan2(|v|, w) in radians (swv_FixedAtan2 on the two rounded to
   16.16: times 65536.0, plus 0.5, swv_ffix; the result times 2^-16, then 2.0), stored first; then the
   axis: (0, 0, 1) when |v| <= the epsilon 0x377BA882 (swv_fcmp_c; a NaN takes the `bhi`: no rotation),
   else v / |v| (v copied, then each word times 1 / |v|, swv_frdiv). No result (r0 is the last product or
   0x3f800000): void. Only swvTransformable_GetOrientation calls it. Evidence: 0x0100f1fc - 0x0100f344 (the
   three `bl 0x0103f604` / two `bl 0x0103eee8`, `bl 0x0103ee80` / `bl 0x01000810` / `bl 0x0103d3d4`, w then
   |v| times 0x47800000 plus 0x3f000000 / `bl 0x0103f490`, `bl 0x0102edc0` / `bl 0x0103f500`, `mov r1,
   #0x37800000` and `mov r1, #0x40000000` / `bl 0x0103f604`, `ldr r1, [sp, #8]` / `str r0, [r1]`, `bic r0,
   r6, #0x80000000` / `bl 0x0103f59c` / `bhi`, the 0, 0, 1.0 stores, the three copies, `mov r1,
   #0x3f800000` / `bl 0x0103f240`, the three scaled stores). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases, the same. */
void quaternionToAngleAxis(const float *quaternion, float *axis, float *angle)
{
  float sum;
  float length;
  float scale;
  int32 w;

  sum = (quaternion[0] * quaternion[0]);
  sum = ((quaternion[1] * quaternion[1]) + sum);
  sum = ((quaternion[2] * quaternion[2]) + sum);
  length = (float)Math::sqrt((double)sum);
  w = static_cast<int32>(((quaternion[3] * 65536.0f) + 0.5f));
  sum = (float)swv::fixedAtan2(static_cast<int32>(((length * 65536.0f) + 0.5f)), w);
  *angle = ((sum * 1.5258789e-05f) * 2.0f);
  if (((Math::fabsf(length)) <= 1.5e-05f)) {
    axis[0] = 0;
    axis[1] = 0;
    axis[2] = 1.0f;
    return;
  }
  axis[0] = quaternion[0];
  axis[1] = quaternion[1];
  axis[2] = quaternion[2];
  scale = (1.0f / length);
  axis[0] = (axis[0] * scale);
  axis[1] = (axis[1] * scale);
  axis[2] = (axis[2] * scale);
}

/* ==== 0x0100FAC0  (file offset 0x0FAC0)  swv_Matrix4ScaleBound ======================================= */
/* GUESS: name. A bound on how much an engine float matrix scales (the largest of its upper-left 3 x 3's
   three absolute row sums: the infinity norm, elements row, row + 4 and row + 8 of each row, the matrix
   being stored column by column): 1.0 for a classified identity (the classification word, +0x40, bit
   0x20); the sums with swv_fadd (the sign bit cleared first), the largest kept by swv_fcmp_b (common.h's
   FLOAT_GT; it starts at 0). swvNode_WorldMatrix keeps it at the node's +0x84 (swvNode_WorldScale);
   swvRenderer_RenderSubmesh hands it (for its model matrix) to
   swvRenderer_PrepareVertices. Evidence: 0x0100fac0 - 0x0100fb30 (`ldr r0, [r0,
   #0x40]` / `tst r0, #0x20` / `movne r0, #0x3f800000`, `add r0, r8, r4, lsl #4` / `add r0, r0, r6, lsl
   #2`, `bic r0, r0, #0x80000000` / `bl 0x0103eee8` with r1 the sum, `cmp r4, #3`, `bl 0x0103f534` / `movhi
   r7, r5`, `cmp r6, #3`, `mov r0, r7`). Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases with the others of its round, the same. */
float matrix4ScaleBound(const Matrix4 *matrix)
{
  float largest = 0;
  float sum;
  int32 row;
  int32 column;

  if ((matrix->flags & 0x20) != 0)
    return 1.0f;
  for (row = 0; row < 3; row++) {
    sum = 0;
    for (column = 0; column < 3; column++)
      sum = (Math::fabsf(matrix->m[column * 4 + row]) + sum);
    if ((sum > largest))
      largest = sum;
  }
  return largest;
}

/* ==== 0x01010008  (file offset 0x10008)  swv_ColourToRGB565 ========================================== */
/* GUESS: name. Packs a lighting colour (three int32, red, green, blue, in 8.8 fixed point: 0x100 is
   1.0) into an RGB565 pixel: each component to 0 .. 255 as c - ((c + 0x80) >> 8) (0x100 gives 0xff),
   each above 0xff clamped to 0xff (only when the three ORed are, an unsigned test: a negative component
   comes out as 0xff, not 0; the callers pass colours in range), then (r >> 3) << 11 | (g >> 2) << 5 |
   b >> 3. Evidence: 0x01010008 - 0x01010080 (`add #0x80` / `sub rN, rN, rM, asr #8` for each, `orr` /
   `cmp #0xff` / `bls` past the clamp, `cmp #0x100` / `movcs #0xff`). The inverse of swv_ColourFromRGB.
   Used by the Background clear swvRenderer_ClearBackground and swvProceduralImage_Generate. */
uint32 colourToRGB565(const int32 *colour)
{
  uint32 r = (uint32)(colour[0] - ((colour[0] + 0x80) >> 8));
  uint32 g = (uint32)(colour[1] - ((colour[1] + 0x80) >> 8));
  uint32 b = (uint32)(colour[2] - ((colour[2] + 0x80) >> 8));

  if ((r | g | b) > 0xff) {
    if (r > 0xff)
      r = 0xff;
    if (g > 0xff)
      g = 0xff;
    if (b > 0xff)
      b = 0xff;
  }
  return ((r >> 3) << 11 | (g >> 2) << 5 | b >> 3) & 0xffff;
}

/* ==== 0x01012568  (file offset 0x12568)  swv_Matrix4SetIdentity ====================================== */
/* GUESS: name. Sets a transform (16 floats, row by row, then a flags word) to the identity: 1.0
   (0x3f800000) on the diagonal, 0 elsewhere, flags 0x3f. Evidence: 0x01012568 - 0x010125b8 (`mov r1, #0`
   and twelve `str r1`, from +0x38 down to +4; `mov r1, #0x3f800000` and four `str r1` at +0x3c, +0x28,
   +0x14, +0; `mov r1, #0x3f` / `str r1, [r0, #0x40]`). */
void matrix4SetIdentity(Matrix4 *matrix)
{
  matrix->m[14] = 0;
  matrix->m[13] = 0;
  matrix->m[12] = 0;
  matrix->m[11] = 0;
  matrix->m[9] = 0;
  matrix->m[8] = 0;
  matrix->m[7] = 0;
  matrix->m[6] = 0;
  matrix->m[4] = 0;
  matrix->m[3] = 0;
  matrix->m[2] = 0;
  matrix->m[1] = 0;
  matrix->m[15] = 1.0f;
  matrix->m[10] = 1.0f;
  matrix->m[5] = 1.0f;
  matrix->m[0] = 1.0f;
  matrix->flags = 0x3f;
}

/* ==== 0x010134EC  (file offset 0x134EC)  swv_Matrix4InverseTranspose ================================= */
/* GUESS: name. Makes the float 4x4 matrix (swv_types.h: column-major, classification word 16) its inverse
   transpose, for the normals (swvRenderer_DrawSubmesh, the normal matrix): nothing for the identity
   (0x3f); a matrix without translation or projective part (|words 12 - 14| and |words 3, 7, 11| within the
   epsilon 0x377ba882, swv_fcmp_c; skipped when it is classified 7 already) whose three axis columns have
   length^2 within the epsilon of 1.0 (swv_fmul, swv_fadd, swv_fsub) is a rotation, its own inverse
   transpose: classified 7 and kept. Else inverted (swv_Matrix4Invert; 0 when it is singular) and, unless
   the inverse is classified 0x20 or 0x3f, transposed (the 4x4 swap). Returns 1, or 0 for a singular
   matrix. Evidence: 0x010134ec - 0x0101373c (`cmp r0, #0x3f` / `moveq r0, #1`, `cmp r0, #7` / `beq`, six
   `bic r0, r0, #0x80000000` / `bl 0x0103f59c` / `bhi` for +0x30, +0x34, +0x38, +0xc, +0x1c, +0x2c, three
   column sums `bl 0x0103f604` / `bl 0x0103eee8`, three `bl 0x0103f064` / `bl 0x0103f59c` / `bhi`, `movls
   r0, #7` / `strls r0, [r4, #0x40]`, `bl 0x0101376c` / `popeq`, `cmp r0, #0x20` / `cmpne r0, #0x3f`, the
   swap loops 0x010136f4 - 0x01013730). Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases, the same. */
int32 matrix4InverseTranspose(Matrix4 *matrix)
{
  float epsilon = 1.5e-05f;
  float value;
  float length[3];
  float swap;
  int32 general = 0;
  int32 i;
  int32 j;

  if (matrix->flags == 0x3f)
    return 1;
  if (matrix->flags != 7) {
    for (i = 0; i < 3 && !general; i++)
      general = (value = Math::fabsf(matrix->m[12 + i]), !(value <= epsilon));
    for (i = 0; i < 3 && !general; i++)
      general = (value = Math::fabsf(matrix->m[3 + i * 4]), !(value <= epsilon));
  }
  if (!general) {
    for (i = 0; i < 3; i++) {
      length[i] = (matrix->m[i * 4] * matrix->m[i * 4]);
      length[i] = ((matrix->m[i * 4 + 1] * matrix->m[i * 4 + 1]) + length[i]);
      length[i] = ((matrix->m[i * 4 + 2] * matrix->m[i * 4 + 2]) + length[i]);
    }
    for (i = 0; i < 3 && !general; i++)
      general = (value = Math::fabsf((length[i] - 1.0f)), !(value <= epsilon));
    if (!general) {
      matrix->flags = 7;
      return 1;
    }
  }
  if (swv::matrix4Invert(matrix) == 0)
    return 0;
  if (matrix->flags != 0x20 && matrix->flags != 0x3f)
    for (i = 0; i < 3; i++)
      for (j = i + 1; j < 4; j++) {
        swap = matrix->m[i * 4 + j];
        matrix->m[i * 4 + j] = matrix->m[j * 4 + i];
        matrix->m[j * 4 + i] = swap;
      }
  return 1;
}

/* ==== 0x0101376C  (file offset 0x1376C)  swv_Matrix4Invert =========================================== */
/* 4x4 matrix inversion, int Invert(Matrix *) on 16 floats + a flag word (tools/gen_swerve_patch.py:
   about 365 calls per frame, about 4000 guest instructions each). GUESS: name. Inverts the transform
   matrix (16 floats, row by row, then the flags word +0x40) in place by Gauss-Jordan elimination with
   partial pivoting, on a copy (work) and an identity (inverse, swv_Matrix4SetIdentity; its flags word
   first set to 0x20, then the identity's 0x3f); floats through the soft-float routines (swv_fcmp_a /
   _b / _c, swv_frdiv the reciprocal 1.0 / x, swv_fmul, swv_frsb b - a). Flags 0x20 or 0x3f (GUESS: an
   identity or already-simple transform): nothing done. When the largest magnitude of the first three
   rows is below 1.0, both matrices are first scaled by its reciprocal (it being 0: returns 0). Each
   column's pivot is the row with the largest magnitude from the diagonal down; a pivot of magnitude
   below 0x800000 (the smallest normal float) returns 0 (singular; the matrix then unchanged). On success
   the inverse with the matrix's own flags word is copied over the matrix (0x44 bytes) and 1 returned.
   The swv_fcmp_* results are in the flags (`bhi`, `bhs`, `beq`, `blo`), written in comma form as the
   bit tests they amount to (as in swvAnimationController_Position): the largest magnitude, never NaN,
   starts at +0, so x > it (fcmp_b `bhi`, false for a NaN) is x <= 0x7f800000 && x > it; magnitudes
   compare as unsigned words, a NaN (above 0x7f800000) being unordered (fcmp_c: C set, so not `blo`).
   Evidence: 0x0101376c - 0x01013a7c (`cmp r0, #0x20` / `cmpne r0, #0x3f` / `beq`, `bl 0x01039dec` 0x44
   (Ghidra had dropped the count), `str 0x20, [sp, #0x40]`, `bl 0x01012568`, the `bl 0x0103f534` /
   `movhi r4, r6` / `eor r0, r6, #0x80000000` loop over 3 rows, `bl 0x0103f59c` with 1.0 / `bhs`, `bl
   0x0103f428` with 0 / `moveq r0, #0`, `bl 0x0103f240`, the `bic #0x80000000` / `bl 0x0103f59c` / `movlo
   r6, r5` pivot search, the swap loop, `mov r1, #0x800000` / `movlo r0, #0`, `str sb, [r8, r4, lsl #2]`
   1.0, `bl 0x0103f604` / `bl 0x0103f030`, `str r0, [fp, r4, lsl #2]` 0, `ldr r0, [r0, #0x40]` / `str
   r0, [sp, #0x40]`, `bl 0x01039dec`, `mov r0, #1`). */
int32 matrix4Invert(Matrix4 *matrix)
{
  int32 result = 1;
  Matrix4 inverse;
  float work[17];
  float largest = 0;
  float value;
  float reciprocal;
  float factor;
  int32 row, column, next, pivot, k;

  if (matrix->flags != 0x20 && matrix->flags != 0x3f) {
    memcpy(work, matrix, 0x44);
    inverse.flags = 0x20;
    swv::matrix4SetIdentity(&inverse);
    for (row = 0; row < 3; row++)
      for (column = 0; column < 4; column++) {
        value = work[row * 4 + column];
        if ((Math::floatBits(value) <= 0x7f800000 && value > largest))
          largest = value;
        else {
          value = -value;
          if ((Math::floatBits(value) <= 0x7f800000 && value > largest))
            largest = value;
        }
      }
    if ((largest < 1.0f)) {
      if ((largest == 0))
        result = 0;
      else {
        reciprocal = (1.0f / largest);
        for (row = 0; row < 4; row++)
          for (column = 0; column < 4; column++) {
            work[row * 4 + column] = (work[row * 4 + column] * reciprocal);
            inverse.m[row * 4 + column] = (inverse.m[row * 4 + column] * reciprocal);
          }
      }
    }
    for (column = 0; result != 0 && column < 4; column = next) {
      next = column + 1;
      pivot = column;
      for (row = next; row < 4; row++)
        if (((Math::fabsf(work[pivot * 4 + column])) < (Math::fabsf(work[row * 4 + column])) && Math::floatBits((Math::fabsf(work[row * 4 + column]))) <= 0x7f800000))
          pivot = row;
      if (pivot != column)
        for (k = 0; k < 4; k++) {
          value = work[column * 4 + k];
          work[column * 4 + k] = work[pivot * 4 + k];
          work[pivot * 4 + k] = value;
          value = inverse.m[column * 4 + k];
          inverse.m[column * 4 + k] = inverse.m[pivot * 4 + k];
          inverse.m[pivot * 4 + k] = value;
        }
      if (((Math::fabsf(work[column * 5])) < 1.1754944e-38f))
        result = 0;
      else {
        reciprocal = (1.0f / work[column * 5]);
        for (k = 0; k < 4; k++)
          inverse.m[column * 4 + k] = (inverse.m[column * 4 + k] * reciprocal);
        for (k = next; k < 4; k++)
          work[column * 4 + k] = (work[column * 4 + k] * reciprocal);
        work[column * 5] = 1.0f;
        for (row = 0; row < 4; row++)
          if (row != column) {
            factor = work[row * 4 + column];
            for (k = 0; k < 4; k++)
              inverse.m[row * 4 + k] = (inverse.m[row * 4 + k] - (factor * inverse.m[column * 4 + k]));
            for (k = next; k < 4; k++)
              work[row * 4 + k] = (work[row * 4 + k] - (factor * work[column * 4 + k]));
            work[row * 4 + column] = 0;
          }
      }
    }
    if (result != 0) {
      inverse.flags = matrix->flags;
      memcpy(matrix, &inverse, 0x44);
    }
  }
  return result;
}

/* ==== 0x01013AF8  (file offset 0x13AF8)  swv_IsPowerOfTwo ============================================ */
/* GUESS: name. Whether value's magnitude is a power of two (1, 2, 4, ...): 0 for 0; a negative value is
   negated first (0x80000000 stays negative and gives 0); the value halved while it is above 0 and even,
   then 1 when nothing but bit 0 is left. Callers: swvTexture2D_SetImageValue (JSR-184 1.1,
   Texture2D.setImage) and swvM3G_ReadTexture2D (the M3G loader's Texture2D), on the image's width and
   height (the spec: positive powers of two, up to the implementation's maximum, here 1024). Evidence:
   0x01013af8 - 0x01013b30 (`cmp r0, #0` / `beq` 0, `bge`, `rsb r0, r0, #0`, `mov r0, r0, asr #1` / `cmp
   r0, #0` / `ble`, `tst r0, #1` / `beq`, `bics r0, r0, #1` / `moveq r0, #1`). */
int32 isPowerOfTwo(int32 value)
{
  int32 magnitude = value;
  int32 power = 0;

  if (value != 0) {
    if (magnitude < 0)
      magnitude = (int32)(0 - (uint32)magnitude);
    while (magnitude > 0 && (magnitude & 1) == 0)
      magnitude >>= 1;
    power = ((uint32)magnitude & ~(uint32)1) == 0;
  }
  return power;
}

/* ==== 0x010145C8  (file offset 0x145C8)  swv_QuaternionLog =========================================== */
/* GUESS: name. A unit quaternion (x, y, z, w: float bits) replaced by its logarithm, in place: the vector
   part's length |v| = sqrt(x x + y y + z z) (swv_fmul / swv_fadd, then math_sqrt through double), and when
   |v| > the epsilon 0x377BA882 (about 1.5e-5; swv_fcmp_b) the vector part scaled by angle / |v|, the angle
   atan2(|v|, w) from the 16.16 fixed-point swv_FixedAtan2 (both arguments rounded to 16.16: times 65536.0,
   plus 0.5, swv_ffix; the result times 2^-16, 0x37800000); w = 0 always. swv_FixedAtan2 reads only r0 /
   r1: its prototype lost the two arguments Ghidra had added (and its own call to swv_SafeDivide64 the
   fifth). Its r0 at exit is that 0 (the stored w), which the only caller (the tail jump at 0x010246f0,
   swv_QuaternionLogDifference) passes on but whose callers do not read: void. Ghidra had not made it a
   function (reached only by that tail jump; its decompile was folded into the caller). The two literals
   after it (0x010146c0 / 0x010146c4) are the epsilon and 65536.0, not a double. Evidence: 0x010145c8 -
   0x010146bc (the three `bl 0x0103f604` / two `bl 0x0103eee8`, `bl 0x0103ee80` / `bl 0x01000810` / `bl
   0x0103d3d4`, `ldr r1, =0x377ba882` / `bl 0x0103f534` / `bls`, `ldr r0, [r4, #0xc]` times 0x47800000 plus
   0x3f000000 / `bl 0x0103f490` first, then |v|'s, `bl 0x0102edc0` / `bl 0x0103f500`, `mov r1, #0x37800000`
   / `bl 0x0103f604`, `mov r1, r5` / `bl 0x0103f250`, the three scaled stores, `mov r0, #0` / `str r0, [r4,
   #0xc]`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the
   others of its round, the same. */
void quaternionLog(float *quaternion)
{
  float sum;
  float length;
  float scale;
  int32 w;

  sum = (quaternion[0] * quaternion[0]);
  sum = ((quaternion[1] * quaternion[1]) + sum);
  sum = ((quaternion[2] * quaternion[2]) + sum);
  length = (float)Math::sqrt((double)sum);
  if ((length > 1.5e-05f)) {
    w = static_cast<int32>(((quaternion[3] * 65536.0f) + 0.5f));
    scale = (float)swv::fixedAtan2(static_cast<int32>(((length * 65536.0f) + 0.5f)), w);
    scale = ((scale * 1.5258789e-05f) / length);
    quaternion[0] = (quaternion[0] * scale);
    quaternion[1] = (quaternion[1] * scale);
    quaternion[2] = (quaternion[2] * scale);
  }
  quaternion[3] = 0;
}

/* ==== 0x010146C8  (file offset 0x146C8)  swv_Vec3Length ============================================== */
/* GUESS: name. The length of the float vector x, y, z: sqrt(z * z + (y * y + x * x)) (swv_fmul, swv_fadd),
   the root taken in double (swv_f2d, math_sqrt) and rounded back (swv_d2f, a tail jump). Its caller is
   swvMesh_Pick (twice, halved: the picked sprite's half width and height). Ghidra had run the function on
   into swv_d2f's code and the soft-float library after it. Returns the length (float bits). Evidence:
   0x010146c8 - 0x01014718 (three `ldr` / `mov r1, r0` / `bl 0x0103f604`, two `bl 0x0103eee8` with r1 the
   sum so far, `bl 0x0103ee80` / `bl 0x01000810`, `b 0x0103d3d4`). Verified against the binary under
   emulation (unicorn, callees stubbed): 1,000 cases, the same. */
float vec3Length(const Vec3 *vector)
{
  float sum = (vector->x * vector->x);

  sum = ((vector->y * vector->y) + sum);
  return (float)Math::sqrt((double)((vector->z * vector->z) + sum));
}

/* ==== 0x0101471C  (file offset 0x1471C)  swv_Matrix4TransformVector4 ================================= */
/* GUESS: name. Multiplies the float 4x4 matrix (16 floats, column-major: element (row, column) at [column
   * 4 + row], the translation in [12] .. [14]; swv_types.h) by the vector (x, y, z, w) into result's four
   floats: result[i] = matrix[i] * x + matrix[4 + i] * y + matrix[8 + i] * z + matrix[12 + i] * w, through
   the soft-float swv_fmul / swv_fadd (the running sum the second operand), whatever the matrix's
   classification (+0x40). Its callers are swvTransform_TransformArrayValue and
   swvTransform_TransformVectorValue (JSR-184 1.1, Transform.transform). Returns nothing (r0 the last sum).
   Evidence: 0x0101471c - 0x010148dc (`ldr r5, [sp, #0x40]` w and `ldr r1, [sp, #0x44]` result, four rows
   of `ldr r0, [r4, #...]` / `bl 0x0103f604` and `bl 0x0103eee8`, `str r0, [r1], #4`). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void matrix4TransformVector4(const Matrix4 *matrix, float x, float y, float z, float w, float *result)
{
  float sum;
  int32 i;

  for (i = 0; i < 4; i++) {
    sum = (matrix->m[i] * x);
    sum = ((matrix->m[4 + i] * y) + sum);
    sum = ((matrix->m[8 + i] * z) + sum);
    sum = ((matrix->m[12 + i] * w) + sum);
    result[i] = sum;
  }
}

/* ==== 0x010148C8  (file offset 0x148C8)  swv_QuaternionToMatrix ====================================== */
/* GUESS: name. A unit quaternion (x, y, z, w: float bits) made a rotation matrix (column-major, the
   classification word at [16]): for w 1.0 or -1.0 (no rotation; swv_fcmp_a, common.h's FLOAT_EQ) the
   identity (swv_Matrix4SetIdentity, a tail jump); otherwise the norm n = w w + x x + y y + z z (summed in
   that order), the scale s = 2 (2 - n) when n > 0 (swv_frsb, then swv_fmul by 2.0; GUESS: a first-order
   stand-in for 2 / n near n = 1; s stays n when n <= 0), then with xs = x s, ys = y s, zs = z s the usual
   products: [0] = 1 - (y ys + z zs), [1] = x ys + w zs, [2] = x zs - w ys, [4] = x ys - w zs, [5] = 1 - (x
   xs + z zs), [6] = y zs + w xs, [8] = x zs + w ys, [9] = y zs - w xs, [10] = 1 - (x xs + y ys), the rest
   0, [15] 1.0 and the classification word 7. The quaternion is read once: the binary reloads it, and
   nothing is written to it. Callers: swvTransformable_UpdateComposite, swvTransform_PostRotateQuatValue
   and swvTransformable_ToTransform. Evidence: 0x010148c8 - 0x01014b34 (`ldr r0, [r0, #0xc]` / `bl
   0x0103f428` / `blne 0x0103f428` (-1.0, the literal 0x01014b38) / `beq 0x01012568`, the four `bl
   0x0103f604` / `bl 0x0103eee8`, `mov r1, #0` / `bl 0x0103f534` / `bls`, `mov r6, #0x40000000` / `bl
   0x0103f030` / `bl 0x0103f604`, the twelve `bl 0x0103f604`, `mov r0, #7` / `str r0, [r4, #0x40]`, `bl
   0x0103eee8` / `mov r1, #0x3f800000` / `bl 0x0103f030`, `bl 0x0103f064`, `str fp, [r4, #0x38]!` / `str
   r1, [r4, #4]`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with
   the others of its round, the same. */
void quaternionToMatrix(const float *quaternion, Matrix4 *matrix)
{
  float x = quaternion[0];
  float y = quaternion[1];
  float z = quaternion[2];
  float w = quaternion[3];
  float scale;
  float xs;
  float ys;
  float zs;
  float wx;
  float wy;
  float wz;
  float xx;
  float xy;
  float xz;
  float yy;
  float yz;
  float zz;

  if ((w == 1.0f) ||
      (w == -1.0f)) {
    swv::matrix4SetIdentity(matrix);
    return;
  }
  scale = (w * w);
  scale = ((x * x) + scale);
  scale = ((y * y) + scale);
  scale = ((z * z) + scale);
  if ((scale > 0))
    scale = ((2.0f - scale) * 2.0f);
  xs = (x * scale);
  ys = (y * scale);
  zs = (z * scale);
  wx = (w * xs);
  wy = (w * ys);
  wz = (w * zs);
  xx = (x * xs);
  xy = (x * ys);
  xz = (x * zs);
  yy = (y * ys);
  yz = (y * zs);
  zz = (z * zs);
  matrix->flags = 7;
  matrix->m[0] = (1.0f - (yy + zz));
  matrix->m[1] = (xy + wz);
  matrix->m[2] = (xz - wy);
  matrix->m[3] = 0;
  matrix->m[4] = (xy - wz);
  matrix->m[5] = (1.0f - (xx + zz));
  matrix->m[6] = (yz + wx);
  matrix->m[7] = 0;
  matrix->m[8] = (xz + wy);
  matrix->m[9] = (yz - wx);
  matrix->m[10] = (1.0f - (xx + yy));
  matrix->m[11] = 0;
  matrix->m[12] = 0;
  matrix->m[13] = 0;
  matrix->m[14] = 0;
  matrix->m[15] = 1.0f;
}

/* ==== 0x01014B3C  (file offset 0x14B3C)  swv_Matrix4MultiplyAffine =================================== */
/* GUESS: name. result = left right for two affine float matrices (column-major, element (i, j) at [4 j +
   i]): the 3x3 parts multiplied (each element right[4 j] left[i] + right[4 j + 1] left[4 + i] + right[4 j
   + 2] left[8 + i], swv_fmul / swv_fadd in that order) and, unless withoutTranslation, the translation
   column right's translation through left's 3x3 plus left's. The bottom row of result is not written.
   result may be right (each element reads it afresh, as the binary). Ghidra's first argument (r0, which
   the callers set to result) is not read: not an argument. Callers: swv_Matrix4PostMultiply and
   swv_Matrix4PreMultiply, which pass a copy of their matrix as left or right. Evidence: 0x01014b3c -
   0x01014d0c (`mov r4, r3` / `mov r5, r2` / `mov r7, r1`, r0 not read, `ldr sb, [sp, #0x20]`, the column
   loop `cmp r6, #3` / `blt`, `cmp sb, #0` / `popne`, the three `ldr r1, [r5, #0x30]` .. `#0x38` / `bl
   0x0103eee8`). Verified against the binary under emulation (unicorn) through swv_Matrix4PostMultiply and
   swv_Matrix4PreMultiply, each side calling its own: 4,000 cases, the same. */
void matrix4MultiplyAffine(Matrix4 *result, const Matrix4 *left, const Matrix4 *right, int32 withoutTranslation)
{
  float sum;
  int32 i;
  int32 j;

  for (j = 0; j < 3; j++)
    for (i = 0; i < 3; i++) {
      sum = (right->m[j * 4] * left->m[i]);
      sum = ((right->m[j * 4 + 1] * left->m[4 + i]) + sum);
      result->m[j * 4 + i] = ((right->m[j * 4 + 2] * left->m[8 + i]) + sum);
    }
  if (withoutTranslation != 0)
    return;
  for (i = 0; i < 3; i++) {
    sum = (right->m[12] * left->m[i]);
    sum = ((right->m[13] * left->m[4 + i]) + sum);
    sum = ((right->m[14] * left->m[8 + i]) + sum);
    result->m[12 + i] = (sum + left->m[12 + i]);
  }
}

/* ==== 0x01014D10  (file offset 0x14D10)  swv_Matrix4MultiplyByAffine ================================= */
/* GUESS: name. result = left right for a general left and an affine right (its bottom row 0, 0, 0, 1 is
   not read), float matrices column-major (element (i, j) at [4 j + i]): rows 0 .. 2 as
   swv_Matrix4MultiplyAffine, the translation column with left's added; the bottom row from left's (right[4
   j + 2] left[11], plus left[15] in the last column), with right[4 j] left[3] + right[4 j + 1] left[7]
   added in front only when left[3] or left[7] is not 0 (compared as words). result may be right (each
   element reads it afresh, as the binary). Ghidra's first argument (r0) is not read: not an argument;
   Ghidra had dropped all of them at the callers. Callers: swv_Matrix4PostMultiply and
   swv_Matrix4PreMultiply. Evidence: 0x01014d10 - 0x01014f94 (`mov r4, r2` / `mov r5, r3` / `mov r6, r1`,
   `ldr r0, [r2, #0xc]` / `cmp r0, #0` / `ldreq r0, [r4, #0x1c]` / `cmpeq r0, #0` / `moveq sl, #0` / `mov
   sl, #1`, `ldr r1, [r4, #0x2c]` / `bl 0x0103f604` / `str r0, [r6]`, `cmp sl, #0` / `beq`, the column loop
   `cmp r7, #3` / `blt`, `ldr r1, [r4, #0x3c]` / `bl 0x0103eee8`, `popeq`). Verified against the binary
   under emulation (unicorn) through swv_Matrix4PostMultiply and swv_Matrix4PreMultiply, each side calling
   its own: 4,000 cases, the same. */
void matrix4MultiplyByAffine(Matrix4 *result, const Matrix4 *left, const Matrix4 *right)
{
  int32 projective = left->m[3] != 0 || left->m[7] != 0;
  float bottom;
  float sum;
  int32 i;
  int32 j;

  for (j = 0; j < 3; j++) {
    for (i = 0; i < 3; i++) {
      sum = (right->m[j * 4] * left->m[i]);
      sum = ((right->m[j * 4 + 1] * left->m[4 + i]) + sum);
      result->m[j * 4 + i] = ((right->m[j * 4 + 2] * left->m[8 + i]) + sum);
    }
    bottom = (right->m[j * 4 + 2] * left->m[11]);
    result->m[j * 4 + 3] = bottom;
    if (projective) {
      sum = (right->m[j * 4] * left->m[3]);
      result->m[j * 4 + 3] = (((right->m[j * 4 + 1] * left->m[7]) + sum) + bottom);
    }
  }
  for (i = 0; i < 3; i++) {
    sum = (right->m[12] * left->m[i]);
    sum = ((right->m[13] * left->m[4 + i]) + sum);
    sum = ((right->m[14] * left->m[8 + i]) + sum);
    result->m[12 + i] = (sum + left->m[12 + i]);
  }
  bottom = ((right->m[14] * left->m[11]) + left->m[15]);
  result->m[15] = bottom;
  if (projective) {
    sum = (right->m[12] * left->m[3]);
    result->m[15] = (((right->m[13] * left->m[7]) + sum) + bottom);
  }
}

/* ==== 0x01014F98  (file offset 0x14F98)  swv_Matrix4MultiplyFull ===================================== */
/* GUESS: name. result = left right for two general float matrices (column-major, element (i, j) at [4 j +
   i]): each element right[4 j] left[i] + right[4 j + 1] left[4 + i] + right[4 j + 2] left[8 + i] + right[4
   j + 3] left[12 + i] (swv_fmul / swv_fadd in that order). result may be right (each element reads it
   afresh, as the binary). Ghidra's first argument (r0) is not read: not an argument. Callers:
   swv_Matrix4PostMultiply and swv_Matrix4PreMultiply. Evidence: 0x01014f98 - 0x01015124 (`mov r5, r2` /
   `mov r4, r3` / `mov r7, r1`, r0 not read, the sixteen products of a column, the column loop `cmp r6, #4`
   / `blt`). Verified against the binary under emulation (unicorn) through swv_Matrix4PostMultiply and
   swv_Matrix4PreMultiply, each side calling its own: 4,000 cases, the same. */
void matrix4MultiplyFull(Matrix4 *result, const Matrix4 *left, const Matrix4 *right)
{
  float sum;
  int32 i;
  int32 j;
  int32 k;

  for (j = 0; j < 4; j++)
    for (i = 0; i < 4; i++) {
      sum = (right->m[j * 4] * left->m[i]);
      for (k = 1; k < 4; k++)
        sum = ((right->m[j * 4 + k] * left->m[k * 4 + i]) + sum);
      result->m[j * 4 + i] = sum;
    }
}

/* ==== 0x01015128  (file offset 0x15128)  swv_QuaternionNormalize ===================================== */
/* GUESS: name. Normalizes a quaternion (x, y, z, w: float bits) in place: its squared norm n = w w + x x +
   y y + z z (summed in that order); nothing when n is 1.0 (swv_fcmp_a, common.h's FLOAT_EQ) or not above
   0x00800000 (the smallest normal float; swv_fcmp_b, FLOAT_GT), else w, x, y, z (in that order) multiplied
   by swv_InvSqrt(n). Callers: swvTransform_PostRotateQuatValue, the orientation setters
   (swvTransformable_PostRotateQuaternion, swvTransformable_PreRotateQuaternion),
   swvTransformable_SetAnimatedValue (ORIENTATION), the keyframe sequence's quaternion keys and others.
   Evidence: 0x01015128 - 0x010151ec (`ldr r0, [r0, #0xc]` / `mov r1, r0` / `bl 0x0103f604`, the three `bl
   0x0103f604` / `bl 0x0103eee8`, `mov r1, #0x3f800000` / `bl 0x0103f428` / `movne r1, #0x800000` / `blne
   0x0103f534` / `popls`, `bl 0x0102f3e4`, the four `bl 0x0103f604` / `str` at +0xc, +0, +4, +8). Verified
   against the binary under emulation (unicorn, callees stubbed): 2,000 cases with the others of its round,
   the same. */
void quaternionNormalize(float *quaternion)
{
  float norm;
  float scale;

  norm = (quaternion[3] * quaternion[3]);
  norm = ((quaternion[0] * quaternion[0]) + norm);
  norm = ((quaternion[1] * quaternion[1]) + norm);
  norm = ((quaternion[2] * quaternion[2]) + norm);
  if ((norm == 1.0f) ||
      !(norm > 1.1754944e-38f))
    return;
  scale = swv::invSqrt(norm);
  quaternion[3] = (quaternion[3] * scale);
  quaternion[0] = (quaternion[0] * scale);
  quaternion[1] = (quaternion[1] * scale);
  quaternion[2] = (quaternion[2] * scale);
}

/* ==== 0x010172FC  (file offset 0x172FC)  swv_QuaternionPreMultiply =================================== */
/* GUESS: name. quaternion = other quaternion, the Hamilton product with other on the left (the mirror of
   swv_QuaternionMultiply): w = w' w - x' x - y' y - z' z, x = w' x + x' w + y' z - z' y, y = w' y + y' w +
   z' x - x' z, z = w' z + z' w + x' y - y' x (swv_fmul / swv_fadd in that order, a minus as the sign bit
   flipped), stored w first; quaternion's components read once, other's afresh. Its r0 at the end is the
   last swv_fadd's result: no result, so void. Only the orientation pre-rotate
   (swvTransformable_PreRotateQuaternion) calls it. Evidence: 0x010172fc - 0x01017498 (`ldr r1, [r0]` /
   `ldr r1, [r0, #4]` / `ldr r6, [r0, #8]!` / `ldr r1, [r0, #4]`, `ldr r0, [r4]` / `eor r0, r0,
   #0x80000000` and the others, the sixteen `bl 0x0103f604` / twelve `bl 0x0103eee8`, `str r0, [r5, #8]` /
   `pop`). Verified against the binary under emulation (unicorn, callees stubbed): 2,000 cases with the
   others of its round, the same. */
void quaternionPreMultiply(float *quaternion, const float *other)
{
  float x = quaternion[0];
  float y = quaternion[1];
  float z = quaternion[2];
  float w = quaternion[3];
  float sum;

  sum = (other[3] * w);
  sum = ((-other[0] * x) + sum);
  sum = ((-other[1] * y) + sum);
  quaternion[3] = ((-other[2] * z) + sum);
  sum = (other[3] * x);
  sum = ((other[0] * w) + sum);
  sum = ((other[1] * z) + sum);
  quaternion[0] = ((-other[2] * y) + sum);
  sum = (other[3] * y);
  sum = ((other[1] * w) + sum);
  sum = ((other[2] * x) + sum);
  quaternion[1] = ((-other[0] * z) + sum);
  sum = (other[3] * z);
  sum = ((other[2] * w) + sum);
  sum = ((other[0] * y) + sum);
  quaternion[2] = ((-other[1] * x) + sum);
}

/* ==== 0x0101749C  (file offset 0x1749C)  swv_Matrix4PreMultiply ====================================== */
/* GUESS: name. matrix = other matrix, float matrices column-major, by their classification words (the
   classification word [16], swv_types.h; GUESS: 0x20 identity, 0x10 a translation alone, 8 a scale alone,
   4 no translation, 2 an affine bottom row), the mirror of swv_Matrix4PostMultiply: with either identity,
   other copied in (thunk_swv_memcpy, a tail jump) unless other is the identity; otherwise the word becomes
   the two ANDed and: for no shared bit but 1 the full product (swv_Matrix4MultiplyByAffine when matrix's
   own word had 2, else swv_Matrix4MultiplyFull) from a copy; with a translation alone on either side
   (other's word read again): other a translation, the translations added (swv_fadd); other a scale,
   matrix's translation scaled and its diagonal taken; else matrix's translation kept, other copied in and
   that translation put through its 3x3 into the translation column, the ANDed word stored again; with a
   scale alone on either side the diagonals multiplied (both scales), matrix's rows scaled (other a scale)
   or other's columns scaled by matrix's diagonal into matrix; else the affine product
   (swv_Matrix4MultiplyAffine from a copy, without the translation when the word has 4). Its r0 at the end
   is whatever the last step left (the ORed words, the memcpy's destination, a product): no result, so
   void. Evidence: 0x0101749c - 0x0101783c (`ldr r6, [r0, #0x40]` / `ldr r1, [r1, #0x40]` / `orr r0, r6,
   r1`, `tst r1, #0x20` / `popne`, `b 0x01039dec`, `and sb, r6, r1` / `str sb, [r4, #0x40]`, `ldr r0, [r5,
   #0x40]` / `tst r0, #0x10` / `tst r0, #8`, `str r0, [sp, #0x48]` / `bl 0x01039dec` / `str sb, [r4,
   #0x40]`, `tst sb, #8`, `and r3, r0, sb, asr #2` / `bl 0x01014b3c`, `tst r6, #2` / `bl 0x01014d10` / `bl
   0x01014f98`). Verified against the binary under emulation (unicorn, callees stubbed): 4,000 cases
   with the others of its round, the same. */
void matrix4PreMultiply(Matrix4 *matrix, const Matrix4 *other)
{
  Matrix4 copy;
  uint32 flags = matrix->flags;
  uint32 otherFlags = other->flags;
  uint32 either = flags | otherFlags;
  uint32 shared;
  float x;
  float y;
  float z;
  float sum;
  int32 i;

  if ((either & 0x20) != 0) {
    if ((otherFlags & 0x20) == 0)
      memcpy(matrix, other, 0x44);
    return;
  }
  shared = flags & otherFlags;
  matrix->flags = shared;
  if ((shared & ~1u) == 0) {
    memcpy(&copy, matrix, 0x44);
    if ((flags & 2) != 0)
      swv::matrix4MultiplyByAffine(matrix, other, &copy);
    else
      swv::matrix4MultiplyFull(matrix, other, &copy);
  }
  else if ((either & 0x10) != 0) {
    otherFlags = other->flags;
    if ((otherFlags & 0x10) != 0) {
      for (i = 0; i < 3; i++)
        matrix->m[12 + i] = (matrix->m[12 + i] + other->m[12 + i]);
    }
    else if ((otherFlags & 8) != 0) {
      matrix->m[12] = (matrix->m[12] * other->m[0]);
      matrix->m[13] = (matrix->m[13] * other->m[5]);
      matrix->m[14] = (matrix->m[14] * other->m[10]);
      matrix->m[0] = other->m[0];
      matrix->m[5] = other->m[5];
      matrix->m[10] = other->m[10];
    }
    else {
      x = matrix->m[12];
      y = matrix->m[13];
      z = matrix->m[14];
      memcpy(matrix, other, 0x44);
      for (i = 0; i < 3; i++) {
        sum = (matrix->m[i] * x);
        sum = ((matrix->m[4 + i] * y) + sum);
        sum = ((matrix->m[8 + i] * z) + sum);
        matrix->m[12 + i] = (sum + matrix->m[12 + i]);
      }
      matrix->flags = shared;
    }
  }
  else if ((either & 8) != 0) {
    if ((shared & 8) != 0) {
      matrix->m[0] = (matrix->m[0] * other->m[0]);
      matrix->m[5] = (matrix->m[5] * other->m[5]);
      matrix->m[10] = (matrix->m[10] * other->m[10]);
    }
    else if ((other->flags & 8) != 0) {
      x = other->m[0];
      y = other->m[5];
      z = other->m[10];
      for (i = 0; i < 4; i++) {
        matrix->m[i * 4] = (matrix->m[i * 4] * x);
        matrix->m[i * 4 + 1] = (matrix->m[i * 4 + 1] * y);
        matrix->m[i * 4 + 2] = (matrix->m[i * 4 + 2] * z);
      }
    }
    else {
      x = matrix->m[0];
      y = matrix->m[5];
      z = matrix->m[10];
      for (i = 0; i < 4; i++) {
        matrix->m[i] = (other->m[i] * x);
        matrix->m[4 + i] = (other->m[4 + i] * y);
        matrix->m[8 + i] = (other->m[8 + i] * z);
        matrix->m[12 + i] = other->m[12 + i];
      }
    }
  }
  else {
    memcpy(&copy, matrix, 0x44);
    swv::matrix4MultiplyAffine(matrix, other, &copy, (int32)shared >> 2 & 1);
  }
}

/* ==== 0x01017894  (file offset 0x17894)  swv_Vec3ScaleDown =========================================== */
/* GUESS: name. Scales the 16.16 fixed-point 3-vector vector down so that its squared length does not
   overflow: when the largest magnitude (the absolute values of x, y, z or'ed together) is above 0x400000
   (64.0), it is shifted right two bits at a time until it is not, and each component is shifted
   (arithmetic) by that many bits. Returns the shift (0 when nothing changed; an even number), by which the
   caller scales the length back (Ghidra had made it void). An INT_MIN component (its absolute value still
   negative, the compare signed) leaves the vector as it is. The two light terms with an attenuation, OMNI
   and SPOT (swvLight_OmniTerm, swvLight_SpotTerm), use it on the light-vertex vector, whose length
   (swv_FixedSqrt of the sum of squares, shifted back) is the distance d of JSR-184 1.1,
   Light.setAttenuation (1 / (c + l d + q d^2)); the range limit and the shift are engine behaviour
   (GUESS). Evidence: 0x01017894 - 0x01017908 (`cmp r1, #0` / `rsblt r1, r1, #0` for each, the two `orr`,
   `cmp r1, #0x400000` / `mov r0, #0` / `pople {pc}`, the loop `asr r1, r1, #2` / `add r0, r0, #2` / `bgt`,
   the three `asr` by r0 and `str`, `pop {pc}` with r0 the shift). */
int32 vec3ScaleDown(Vec3 *vector)
{
  int32 x = Math::floatBits(vector->x);
  int32 y = Math::floatBits(vector->y);
  int32 z = Math::floatBits(vector->z);
  int32 magnitude = (x < 0 ? -x : x) | (y < 0 ? -y : y) | (z < 0 ? -z : z);
  int32 shift = 0;

  if (magnitude > 0x400000) {
    do {
      magnitude >>= 2;
      shift += 2;
    } while (magnitude > 0x400000);
    vector->x = Math::floatFromBits(x >> shift);
    vector->y = Math::floatFromBits(y >> shift);
    vector->z = Math::floatFromBits(z >> shift);
  }
  return shift;
}

/* ==== 0x0101956C  (file offset 0x1956C)  swv_Vec3Rescale ============================================= */
/* GUESS: name. Rescales the vector (three int32) in place by a power of two, so that the OR of its
   components' magnitudes lies in 0x10000 .. 0x20000 (1.0 .. 2.0 in 16.16), for the squares that follow:
   nothing when all are 0 or it is already in range; above 0x20000 each component shifted right
   (arithmetic) by the count that brings it to 0x20000 or below; below 0x10000 each shifted left until
   it reaches 0x10000. The magnitudes are 0 - v (`rsblt`): a component of 0x80000000 stays negative, so
   the OR is below 0x10000 and the left shifts never reach it when the others are 0 (the binary loops
   for ever; no caller passes it, GUESS). r0 is left the vector. Its one caller, swv_Vec3Normalize, then
   squares it. Ghidra had read the `pop {pc}` exits as jumps through a table. Evidence: 0x0101956c -
   0x01019614 (`cmp r2, #0` / `rsblt r2, r2, #0` for each, `orrs r1, r1, r2` / `popeq {pc}`, `cmp r1,
   #0x20000` / `ble`, `asr r1, r1, #1` / `add r2, r2, #1` / `bgt`, `asr r1, r3, r2` / `str` for each;
   `cmp r1, #0x10000` / `popge {pc}`, `lsl r1, r1, #1` / `blt`, `lsl r1, r3, r2` / `str` for each). */
void vec3Rescale(Vec3 *vector)
{
  int32 x = Math::floatBits(vector->x);
  int32 y = Math::floatBits(vector->y);
  int32 z = Math::floatBits(vector->z);
  int32 bits = (x < 0 ? (int32)(0 - (uint32)x) : x) | (y < 0 ? (int32)(0 - (uint32)y) : y) | (z < 0 ? (int32)(0 - (uint32)z) : z);
  int32 shift = 0;

  if (bits == 0)
    return;
  if (bits > 0x20000) {
    while (bits > 0x20000) {
      bits >>= 1;
      shift++;
    }
    vector->x = Math::floatFromBits(x >> shift);
    vector->y = Math::floatFromBits(y >> shift);
    vector->z = Math::floatFromBits(z >> shift);
  }
  else if (bits < 0x10000) {
    while (bits < 0x10000) {
      bits = (int32)((uint32)bits << 1);
      shift++;
    }
    vector->x = Math::floatFromBits((int32)((uint32)x << shift));
    vector->y = Math::floatFromBits((int32)((uint32)y << shift));
    vector->z = Math::floatFromBits((int32)((uint32)z << shift));
  }
}

/* ==== 0x0101D674  (file offset 0x1D674)  swv_Matrix4Classify ========================================= */
/* GUESS: name. Classifies the float transform matrix (16 floats and the classification word +0x40;
   swv_types.h) and stores the word in matrix[16], returning it. "Near" is within the epsilon
   WORD_HEXADECIMAL_377BA882 (about 1.5e-5), magnitudes through the soft-float compares: 1 (general)
   unless matrix[3], [7] and [11] are near 0 and [15] near 1.0 (swv_fsub); else, with a translation (any
   of [12] .. [14] beyond the epsilon), 0x13 when [1], [2], [4], [6], [8] and [9] are near 0 and [0],
   [5] and [10] near 1.0 (translation only), else 3; without one, 7 when those six are not all near 0,
   0xf when they are but the diagonal is not near 1.0 (a scale), else 0x3f (the identity). A NaN counts
   as beyond the epsilon (swv_fcmp_c: C set, `bhi` taken), except in the translation, which uses
   swv_fcmp_b (a NaN is no translation). Each test stops at its first element beyond the epsilon.
   Callers: swvSkinnedMesh_BoneSetMatrix (each bone set, after it clears the projective part),
   swvGroup_PickCameraValue and swvTransform_TransposeValue (a tail jump). Evidence: 0x0101d674 -
   0x0101d85c (`ldr r6, [pc, #0x1d8]` the epsilon at 0x0101d860, `bic r0, r0, #0x80000000` / `bl
   0x0103f59c` / `bhi`, `bl 0x0103f064` with 1.0, `moveq r0, #1` / `streq r0, [r4, #0x40]`, the
   translation's `bl 0x0103f534` / `bhi` into r7, the six into r5, the diagonal into r0, `movne r0,
   #0x13`, `mov r0, #3`, `moveq r0, #7`, `moveq r0, #0xf` / `movne r0, #0x3f`, each with `str r0, [r4,
   #0x40]`: r0 is the word). */
int32 matrix4Classify(Matrix4 *matrix)
{
  float epsilon = 1.5e-05f;
  float value;
  int32 translated;
  int32 diagonal;
  int32 unit;

  if ((value = Math::fabsf(matrix->m[3]), !(value <= epsilon))
      || (value = Math::fabsf(matrix->m[7]), !(value <= epsilon))
      || (value = Math::fabsf(matrix->m[11]), !(value <= epsilon))
      || (value = Math::fabsf((matrix->m[15] - 1.0f)), !(value <= epsilon))) {
    matrix->flags = 1;
    return 1;
  }
  translated = (value = Math::fabsf(matrix->m[12]), Math::floatBits(value) <= 0x7f800000 && value > epsilon) || (value = Math::fabsf(matrix->m[13]), Math::floatBits(value) <= 0x7f800000 && value > epsilon) || (value = Math::fabsf(matrix->m[14]), Math::floatBits(value) <= 0x7f800000 && value > epsilon);
  diagonal = !((value = Math::fabsf(matrix->m[1]), !(value <= epsilon)) || (value = Math::fabsf(matrix->m[2]), !(value <= epsilon)) || (value = Math::fabsf(matrix->m[4]), !(value <= epsilon)) || (value = Math::fabsf(matrix->m[6]), !(value <= epsilon)) || (value = Math::fabsf(matrix->m[8]), !(value <= epsilon)) || (value = Math::fabsf(matrix->m[9]), !(value <= epsilon)));
  unit = !((value = Math::fabsf((matrix->m[0] - 1.0f)), !(value <= epsilon)) || (value = Math::fabsf((matrix->m[5] - 1.0f)), !(value <= epsilon)) || (value = Math::fabsf((matrix->m[10] - 1.0f)), !(value <= epsilon)));
  if (translated)
    matrix->flags = diagonal && unit ? 0x13 : 3;
  else if (!diagonal)
    matrix->flags = 7;
  else
    matrix->flags = unit ? 0x3f : 0xf;
  return (int32)matrix->flags;
}

/* ==== 0x0101DA48  (file offset 0x1DA48)  swv_Matrix4ScaleUniform ===================================== */
/* GUESS: name. A float matrix pre-multiplied by a uniform scale: nothing when the scale is within
   WORD_HEXADECIMAL_377BA882 of 1.0 (swv_fsub, the sign cleared, swv_fcmp_c; unordered is 'greater', so
   common.h's !FLOAT_LE), else swv_Matrix4Scale with the scale three times (a tail jump; Ghidra had pasted
   its code here). Evidence: 0x0101da48 - 0x0101da88 (`mov r1, #0x3f800000` / `bl 0x0103f064`, `bic r0, r0,
   #0x80000000` / `ldr r1, [pc, #0x20]` (the literal 0x0101da8c) / `bl 0x0103f59c` / `popls`, `mov r1, r4`
   / `mov r2, r4` / `mov r3, r4` / `b 0x0101da90`). Verified against the binary under emulation (unicorn,
   callees stubbed): 3,000 cases with the others of its round, the same. */
void matrix4ScaleUniform(Matrix4 *matrix, float scale)
{
  float difference = Math::fabsf((scale - 1.0f));

  if ((difference <= 1.5e-05f))
    return;
  swv::matrix4Scale(matrix, scale, scale, scale);
}

/* ==== 0x0101DA90  (file offset 0x1DA90)  swv_Matrix4Scale ============================================ */
/* GUESS: name. A float matrix (column-major, the classification word at [16]) pre-multiplied by the scale
   (sx, sy, sz): S M, row 0 times sx, row 1 times sy, row 2 times sz. Nothing when each of sx, sy, sz is
   within WORD_HEXADECIMAL_377BA882 (GUESS: an epsilon, about 1.5e-5) of 1.0 (swv_fsub, the sign cleared,
   swv_fcmp_b, common.h's FLOAT_GT). A matrix marked identity (bit 0x20) becomes the diagonal sx, sy, sz,
   1.0 with the word 0xf; otherwise the first three columns are scaled, the fourth too when the word has
   any of 0x13 (GUESS: a translation), and the word keeps only its bits 0xf. Callers:
   swvTransformable_UpdateComposite and swv_Matrix4ScaleUniform (a tail jump). Evidence: 0x0101da90 -
   0x0101dbc4 (`ldr r6, [pc, #0x118]` (the literal 0x0101dbc8), the three `bl 0x0103f064` / `bic r0, r0,
   #0x80000000` / `bl 0x0103f534` / `bhi`, `popls`, `ldr r0, [r4, #0x40]` / `tst r0, #0x20`, the twelve
   `str r0` of 0, `str r8, [r4], #0x14` / `str sb, [r4], #0x14` / `str sl, [r4]`, `mov r0, #0xf`, `tst r0,
   #0x13` / `moveq fp, #3` / `movne fp, #4`, `add r5, r4, r6, lsl #4`, the three `bl 0x0103f604`, `and r0,
   r0, #0xf`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with
   the others of its round, the same. */
void matrix4Scale(Matrix4 *matrix, float sx, float sy, float sz)
{
  float epsilon = 1.5e-05f;
  float difference;
  float *column;
  int32 columns;
  int32 i;

  if (!((difference = Math::fabsf((sx - 1.0f)),
         (difference > epsilon)) ||
        (difference = Math::fabsf((sy - 1.0f)),
         (difference > epsilon)) ||
        (difference = Math::fabsf((sz - 1.0f)),
         (difference > epsilon))))
    return;
  if ((matrix->flags & 0x20) != 0) {
    matrix->m[1] = 0;
    matrix->m[2] = 0;
    matrix->m[3] = 0;
    matrix->m[4] = 0;
    matrix->m[6] = 0;
    matrix->m[7] = 0;
    matrix->m[8] = 0;
    matrix->m[9] = 0;
    matrix->m[11] = 0;
    matrix->m[12] = 0;
    matrix->m[13] = 0;
    matrix->m[14] = 0;
    matrix->m[0] = sx;
    matrix->m[5] = sy;
    matrix->m[10] = sz;
    matrix->m[15] = 1.0f;
    matrix->flags = 0xf;
    return;
  }
  columns = (matrix->flags & 0x13) == 0 ? 3 : 4;
  for (i = 0; i < columns; i++) {
    column = &matrix->m[i * 4];
    column[0] = (column[0] * sx);
    column[1] = (column[1] * sy);
    column[2] = (column[2] * sz);
  }
  matrix->flags &= 0xf;
}

/* ==== 0x010221A0  (file offset 0x221A0)  swv_ColourFromRGB =========================================== */
/* GUESS: name. A lighting colour (three int32 in 8.8 fixed point) from the red, green and blue bytes
   of an ARGB word (the alpha byte is not read): each byte c to c + ((c + 0x80) >> 8), so 0xff gives
   0x100 (1.0) and 0 gives 0. Evidence: 0x010221a0 - 0x010221d8 (`lsl` / `lsr #0x18` or `and #0xff` for
   each byte, `add #0x80` / `add rN, rN, rM, asr #8`, a `str` each). The inverse of
   swv_ColourToRGB565. Used for the Background's colour, the lights' (+0x48) and the materials';
   swv_ColourFromBytes does the same from three separate bytes (a vertex's colour). */
void colourFromRGB(int32 *colour, uint32 argb)
{
  int32 r = (int32)((argb << 8) >> 24);
  int32 g = (int32)((argb << 16) >> 24);
  int32 b = (int32)(argb & 0xff);

  colour[0] = r + ((r + 0x80) >> 8);
  colour[1] = g + ((g + 0x80) >> 8);
  colour[2] = b + ((b + 0x80) >> 8);
}

/* ==== 0x01022A6C  (file offset 0x22A6C)  swv_ColourFromBytes ========================================= */
/* GUESS: name. A lighting colour (three int32 in 8.8 fixed point, as swv_ColourFromRGB) from three
   separate red, green and blue bytes: each c to c + ((c + 0x80) >> 8), so 0xff gives 0x100 (1.0) and 0
   gives 0 (the shift is logical here, arithmetic in swv_ColourFromRGB: the same for a byte).
   swvRenderer_DrawSubmesh uses it for a vertex's colour from the VertexBuffer's colour array (JSR-184 1.1,
   VertexBuffer.setColors: three or four unsigned bytes a vertex; the renderer's +0x374 and stride
   +0x378, swv_types.h): with no Material into the vertex's +0x00 (its colour), with a Material that
   tracks the vertex colours into +0x0c (the diffuse colour; JSR-184 1.1,
   Material.setVertexColorTrackingEnable). The alpha byte is the caller's. Evidence: 0x01022a6c -
   0x01022a90 (`add ip, r1, #0x80` / `add r1, r1, ip, lsr #8` / `str r1, [r0]`, the same for r2 into +4
   and r3 into +8, `bx lr`). */
void colourFromBytes(int32 *colour, uint32 red, uint32 green, uint32 blue)
{
  colour[0] = (int32)(red + ((red + 0x80) >> 8));
  colour[1] = (int32)(green + ((green + 0x80) >> 8));
  colour[2] = (int32)(blue + ((blue + 0x80) >> 8));
}

/* ==== 0x01022ACC  (file offset 0x22ACC)  swv_ColourFromFloats ======================================== */
/* GUESS: name. Stores an animated colour (three float components) into the engine's colour word colour
   (0x00RRGGBB in memory order blue, green, red, alpha byte untouched): each component clamped to [0, 1]
   (JSR-184 1.1, AnimationTrack: colour components clamped to [0, 1]), * 255 + 0.5 and truncated (swv_fmul,
   swv_fadd, swv_ffix), red into byte 2, green 1, blue 0. Callers: the SetAnimatedValue of Material
   (AMBIENT, DIFFUSE, EMISSIVE, SPECULAR_COLOR), Background, Texture2D and Fog (tail jumps) and Light
   (COLOR 0x102). Evidence: 0x01022acc - 0x01022bb0 (three runs of `bl 0x0103f59c` / `movlo r0, r8` (0),
   `bl 0x0103f534` with 1.0 / `movls` / `movhi`, `bl 0x0103f604` with the literal 255.0 (0x01022bb4), `bl
   0x0103eee8` with 0.5, `bl 0x0103f490`, `strb r0, [r4, #2]` / `#1` / `[r4]`). Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void colourFromFloats(uint8 *colour, float red, float green, float blue)
{
  if ((red < 0))
    red = 0;
  else if ((red > 1.0f))
    red = 1.0f;
  colour[2] = (uint8)static_cast<int32>(((red * 255.0f) + 0.5f));
  if ((green < 0))
    green = 0;
  else if ((green > 1.0f))
    green = 1.0f;
  colour[1] = (uint8)static_cast<int32>(((green * 255.0f) + 0.5f));
  if ((blue < 0))
    blue = 0;
  else if ((blue > 1.0f))
    blue = 1.0f;
  colour[0] = (uint8)static_cast<int32>(((blue * 255.0f) + 0.5f));
}

/* ==== 0x01022C5C  (file offset 0x22C5C)  swvFixedMatrix_FromFloat ==================================== */
/* GUESS: name. Makes an engine fixed-point matrix (0x50 bytes, swv_types.h; swvVertexStage_BuildMatrices
   keeps them at a vertex stage's +0xe4) from the float matrix matrix (a 4x4 by columns, [12] .. [15] the
   translation column, [16] the classification word) for positions below bits (the caller passes its bound
   + 1). For each row: the sum of the magnitudes of its three linear entries times bits made a float
   (range, swv_fflt) and half that times 2^-16 (0x37800000, GUESS: the half extent of the transformed box), and the row's translation. With
   testVisible: the box is hidden when for any of x, y, z its low end (translation - half, swv_fsub) is
   above w (w's half + translation) or its high end (translation + half) below -w (swv_fcmp_b, FLOAT_GT):
   the clip volume test; then 0 is returned at once with stopIfHidden (no matrix made), else the result
   becomes 0. Then the three shifts and scales: shiftA the exponent difference of the largest x, y, z
   extent over w's (bits 23 .. 30 of the float difference), kept at [0x11] (scaleA = 2^shiftA, by steps of
   2^30); shiftB the exponent gap of the largest extent to 2^30 (0x4e800000), kept at [0x12] when 1 .. 29
   (scaleB = 2^shiftB), else scaleB = 2^30 / largest (swv_frdiv); shiftC the gap of the scaled largest
   translation extent to 2^25 (0x4c000000), at most [0x10] (16 at the start, the x, y, z sums' shift),
   added to [0x12] and taken off [0x10] (scaleC = 2^shiftC). The entries: the linear 3x3 by scaleB, the x,
   y, z translations by scaleB and scaleC, the w row by scaleB * scaleA and its translation by scaleC too
   (swv_fmul, swv_ffix, Q0 integers). [0x13] is bit 1 of the classification word (affine, w' a constant).
   The float magnitudes are compared as signed integers (valid for non-negative floats). Returns 1, or 0
   when the box is outside (the caller's visible). Called by swvVertexStage_BuildMatrices (stopIfHidden 1
   for the one matrix, 0 per bone set). Evidence: 0x01022c5c - 0x010230e8 (`mov r0, #0x10` / `str r0, [r4,
   #0x40]`, `bl 0x0103f500`, `bic r0, r0, #0x80000000` / `bl 0x0103eee8`, `mov r1, #0x37800000` / `bl
   0x0103f604`, `ldr r0, [sp, #0x58]` / `beq`, `bl 0x0103f064` / `bl 0x0103f534` / `bhi`, `bls`, `ldr r0,
   [sp, #0x80]` / `streq r0, [sp, #0x44]` / `pop`, `and r0, r1, r0, asr #1` / `str r0, [r4, #0x4c]`,
   `strgt` the maxima, `subne` / `lslne r0, r0, #1` / `lsrne sl, r0, #0x18`, `cmp sl, #0x1e` / `bgt`, `adds
   ip, r0, #0xc0000000` / `subsge ip, ip, #0x0e800000`, `sub r1, r8, #1` / `cmp r1, #0x1d` / `bhs` / `bl
   0x0103f240`, `cmp r0, #0x4c000000`, `movlt sb, r0`, `bl 0x0103f490` per entry, `ldr r0, [sp, #0x44]`).
   Before: Ghidra's flag reading of the clip test and of the two-step compare with 0x4e800000. Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
int32 fixedMatrixFromFloat(uint32 *fixed, const Matrix4 *matrix, int32 bits, int32 testVisible, int32 stopIfHidden)
{
  int32 visible = 1;
  float range;
  float sum[4];
  float half[4];
  float offset[4];
  float w;
  float negated;
  float low;
  float high;
  float extent;
  float largest;
  float wLargest;
  float scaleA;
  float scaleB;
  float scaleC;
  float both;
  uint32 shiftA;
  uint32 shiftB;
  int32 shiftC;
  int32 row;
  int32 column;

  fixed[16] = 16;
  fixed[17] = 0;
  range = (float)bits;
  for (row = 0; row < 4; row++) {
    sum[row] = 0;
    for (column = 0; column < 3; column++)
      sum[row] = (Math::fabsf(matrix->m[column * 4 + row]) + sum[row]);
    sum[row] = (range * sum[row]);
    half[row] = (sum[row] * 1.5258789e-05f);
    offset[row] = matrix->m[12 + row];
  }
  if (testVisible != 0) {
    w = (half[3] + offset[3]);
    negated = -w;
    for (row = 0; row < 3; row++) {
      low = (offset[row] - half[row]);
      if ((low > w) ||
          (high = (offset[row] + half[row]), (negated > high))) {
        if (stopIfHidden != 0)
          return 0;
        visible = 0;
      }
    }
  }
  for (row = 0; row < 3; row++)
    offset[row] = Math::fabsf(offset[row]);
  fixed[19] = (uint32)((int32)matrix->flags >> 1 & 1);
  largest = 0;
  for (row = 0; row < 3; row++) {
    if ((int32)Math::floatBits(sum[row]) > (int32)Math::floatBits(largest))
      largest = sum[row];
    extent = (half[row] + offset[row]);
    if ((int32)Math::floatBits(extent) > (int32)Math::floatBits(largest))
      largest = extent;
  }
  wLargest = sum[3];
  extent = (offset[3] + half[3]);
  if ((int32)Math::floatBits(extent) > (int32)Math::floatBits(wLargest))
    wLargest = extent;
  if ((int32)Math::floatBits(wLargest) > (int32)Math::floatBits(largest))
    largest = wLargest;
  shiftA = (int32)Math::floatBits(wLargest) < (int32)Math::floatBits(largest) && wLargest != 0 ? (Math::floatBits(largest) - Math::floatBits(wLargest)) << 1 >> 24 : 0;
  scaleA = 1.0f;
  fixed[17] = shiftA;
  while ((int32)shiftA > 30) {
    shiftA -= 30;
    scaleA = (scaleA * 1.0737418e+09f);
  }
  if (shiftA != 0)
    scaleA = ((float)(1 << shiftA) * scaleA);
  fixed[18] = 0;
  shiftB = (int32)Math::floatBits(largest) < (int32)0x4e800000 && largest != 0 ? (0x4e800000 - Math::floatBits(largest)) << 1 >> 24 : 0;
  if (shiftB - 1 < 29) {
    scaleB = (float)(1 << shiftB);
    fixed[18] = shiftB;
  }
  else
    scaleB = (1.0737418e+09f / largest);
  largest = ((half[3] + offset[3]) * scaleA);
  for (row = 0; row < 3; row++) {
    extent = (half[row] + offset[row]);
    if ((int32)Math::floatBits(extent) > (int32)Math::floatBits(largest))
      largest = extent;
  }
  largest = (largest * scaleB);
  scaleC = 1.0f;
  shiftC = (int32)Math::floatBits(largest) < 0x4c000000 && largest != 0 ? (int32)((0x4c000000 - Math::floatBits(largest)) << 1 >> 24) : 0;
  if ((int32)fixed[16] < shiftC)
    shiftC = (int32)fixed[16];
  fixed[18] += (uint32)shiftC;
  while (shiftC > 30) {
    fixed[16] -= 30;
    shiftC -= 30;
    scaleC = (scaleC * 1.0737418e+09f);
  }
  if (shiftC != 0) {
    scaleC = ((float)(1 << shiftC) * scaleC);
    fixed[16] -= (uint32)shiftC;
  }
  for (row = 0; row < 3; row++) {
    for (column = 0; column < 3; column++)
      fixed[column * 4 + row] = (uint32)static_cast<int32>((matrix->m[column * 4 + row] * scaleB));
    fixed[12 + row] = (uint32)static_cast<int32>(((matrix->m[12 + row] * scaleB) * scaleC));
  }
  both = (scaleB * scaleA);
  for (column = 0; column < 3; column++)
    fixed[column * 4 + 3] = (uint32)static_cast<int32>((matrix->m[column * 4 + 3] * both));
  fixed[15] = (uint32)static_cast<int32>(((matrix->m[15] * both) * scaleC));
  return visible;
}

/* ==== 0x01024338  (file offset 0x24338)  swv_QuaternionSlerp ========================================= */
/* GUESS: name. result = slerp(from, to, t), the spherical linear interpolation of two unit quaternions (x,
   y, z, w: float bits; JSR-184 1.1, KeyframeSequence.SLERP). t == 0 gives from and t == 1 to (copied;
   swv_fcmp_a). Otherwise d = from . to (w first); when d < 0 and shortest is set, d and the weight of to
   are negated (the shorter arc); the weights are 1 - t and t, and, when d < 0.9999 (0x3F7FF972) and
   sin(omega) = sqrt(1 - d d) exceeds 3e-5 (0x37FBA882), sin((1 - t) omega) / sin(omega) and sin(t omega) /
   sin(omega), omega = atan2(sin(omega), d) (swv_FixedAtan2 on the two rounded to 16.16, the result times
   2^-16; math_sin through double). The blend, w first, is then renormalised by one Newton step: times (3 -
   |q|^2) * 2^29 * 2^-30, (3 - n) / 2. z is stored only then. No result (r0 is the last product or the
   copied w): void. Callers: swvKeyframeSequence_Interpolate (SLERP, shortest 1) and swv_QuaternionSquad
   (three times, shortest 0). Evidence: 0x01024338 - 0x0102468c (`ldr sl, [sp, #0x28]`, `mov r1,
   #0x3f800000` / `mov r0, r3` / `bl 0x0103f030`, `bl 0x0103f428` / `bne` twice and the four-word copies,
   the four `bl 0x0103f604` / three `bl 0x0103eee8` from +0xc, `mov r1, #0` / `bl 0x0103f59c` / `bhs` /
   `cmp sl, #0` / `eor fp, fp, #0x80000000`, `ldr r1, =0x3f7ff972` / `bl 0x0103f59c` / `bhs`, `bl
   0x0103f030` / `bl 0x01000810`, `bic r0, r0, #0x80000000` / `ldr r1, =0x37fba882` / `bl 0x0103f534` /
   `bls`, `bl 0x0102edc0`, the two `bl 0x01000728` / `bl 0x0103f250`, `eor r7, r7, #0x80000000`, the `str`
   at +0xc, +0, +4, `ldr r1, =0x40400000` / `bl 0x0103f030`, `mov r1, #0x4e000000` / `mov r1, #0x30800000`,
   the four scaled stores). Verified against the binary under emulation (unicorn, callees stubbed):
   4,000 cases with the others of its round, the same. */
void quaternionSlerp(float *result, const float *from, const float *to, float t, int32 shortest)
{
  float weightFrom = (1.0f - t);
  float weightTo;
  float dot;
  float sine;
  float omega;
  float x;
  float y;
  float z;
  float w;
  float sum;
  int32 flip;

  if ((t == 0)) {
    result[0] = from[0];
    result[1] = from[1];
    result[2] = from[2];
    result[3] = from[3];
    return;
  }
  if ((t == 1.0f)) {
    result[0] = to[0];
    result[1] = to[1];
    result[2] = to[2];
    result[3] = to[3];
    return;
  }
  dot = (from[3] * to[3]);
  dot = ((from[0] * to[0]) + dot);
  dot = ((from[1] * to[1]) + dot);
  dot = ((from[2] * to[2]) + dot);
  if ((dot < 0) && shortest != 0) {
    dot = -dot;
    flip = 1;
  }
  else
    flip = 0;
  weightTo = t;
  if ((dot < 0.9999f)) {
    sine = (float)Math::sqrt((double)(1.0f - (dot * dot)));
    if (((Math::fabsf(sine)) > 3.0e-05f)) {
      omega = Math::floatFromBits(static_cast<int32>(((dot * 65536.0f) + 0.5f)));
      omega = (float)swv::fixedAtan2(static_cast<int32>(((sine * 65536.0f) + 0.5f)), (int32)Math::floatBits(omega));
      omega = (omega * 1.5258789e-05f);
      weightFrom = ((float)Math::sin((double)(weightFrom * omega)) / sine);
      weightTo = ((float)Math::sin((double)(t * omega)) / sine);
    }
  }
  if (flip != 0)
    weightTo = -weightTo;
  sum = (from[3] * weightFrom);
  w = ((to[3] * weightTo) + sum);
  result[3] = w;
  sum = (from[0] * weightFrom);
  x = ((to[0] * weightTo) + sum);
  result[0] = x;
  sum = (from[1] * weightFrom);
  y = ((to[1] * weightTo) + sum);
  result[1] = y;
  sum = (from[2] * weightFrom);
  z = ((to[2] * weightTo) + sum);
  sum = (w * w);
  sum = ((x * x) + sum);
  sum = ((y * y) + sum);
  sum = ((z * z) + sum);
  sum = (((3.0f - sum) * 536870912.0f) * 9.313226e-10f);
  result[3] = (w * sum);
  result[0] = (x * sum);
  result[1] = (y * sum);
  result[2] = (z * sum);
}

/* ==== 0x010246A0  (file offset 0x246A0)  swv_QuaternionLogDifference ================================= */
/* GUESS: name. result = log(conj(from) to): from's conjugate (x, y, z sign bits flipped) stored in result,
   multiplied by to (swv_QuaternionMultiply), normalized (swv_QuaternionNormalize), then its logarithm
   taken (swv_QuaternionLog, a tail jump at 0x010246f0). The SQUAD tangent step of
   swvKeyframeSequence_BuildTangents (stepIn = (previous, this), stepOut = (this, next)). No result (r0 is
   swv_QuaternionLog's incidental 0): void. Ghidra had folded swv_QuaternionLog into it. Evidence:
   0x010246a0 - 0x010246f0 (`ldr r0, [r1]` / `ldr r8, [r1, #0xc]` / the three `eor ..., #0x80000000`, `str
   r0, [r4, #8]` / `str r8, [r4, #0xc]` / `stm r4, {r6, r7}`, `mov r1, sb` / `bl 0x010272f4`, `bl
   0x01015128`, `b 0x010145c8`). Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases with the others of its round, the same. */
void quaternionLogDifference(float *result, const float *from, const float *to)
{
  float x = -from[0];
  float y = -from[1];
  float w = from[3];

  result[2] = -from[2];
  result[3] = w;
  result[0] = x;
  result[1] = y;
  swv::quaternionMultiply(result, to);
  swv::quaternionNormalize(result);
  swv::quaternionLog(result);
}

/* ==== 0x010246F4  (file offset 0x246F4)  swv_QuaternionSquad ========================================= */
/* GUESS: name. result = squad(q0, a, b, q1, t), the spherical quadrangle interpolation (JSR-184 1.1,
   KeyframeSequence.SQUAD): slerp(slerp(q0, q1, t), slerp(a, b, t), 2 t (1 - t)) (swv_QuaternionSlerp,
   shortest 0 each time; the two inner ones in 16-byte stack buffers), a and b the tangents
   swvKeyframeSequence_BuildTangents stores after the keyframes. No result: void. Only
   swvKeyframeSequence_Interpolate (SQUAD) calls it. Evidence: 0x010246f4 - 0x01024784 (`ldr r2, [sp,
   #0x40]` / `ldr r4, [sp, #0x44]`, `add r5, sp, #0x18` / `bl 0x01024338`, `add r6, sp, #8` / `mov r2, r7`
   / `bl 0x01024338`, `bl 0x0103f030` / two `bl 0x0103f604` (t, then 2.0), `mov r1, r5` / `mov r2, r6` /
   `bl 0x01024338`). Verified against the binary under emulation (unicorn, callees stubbed): 4,000
   cases with the others of its round, the same. */
void quaternionSquad(float *result, const float *q0, const float *a, const float *b, const float *q1, float t)
{
  float outer[4];
  float inner[4];

  swv::quaternionSlerp(outer, q0, q1, t, 0);
  swv::quaternionSlerp(inner, a, b, t, 0);
  swv::quaternionSlerp(result, outer, inner, (((1.0f - t) * t) * 2.0f), 0);
}

/* ==== 0x01024D84  (file offset 0x24D84)  swvFixedMatrix_TransformByte2 =============================== */
/* GUESS: name. Transforms one 2-component vertex with byte components (signed) by the engine
   fixed-point matrix (swv_types.h): x and y into out[0] / out[1], each the row (matrix[0] / [4],
   matrix[1] / [5]) >> matrix[0x10] plus the translation (matrix[0xc] / [0xd]); out[2] (z) is left to
   the caller, which stores 0 there first; *w the fourth row (matrix[3] / [7] >> matrix[0x10], plus
   matrix[0xf]) >> matrix[0x11], or matrix[0xf] >> matrix[0x11] alone when the matrix is affine
   (matrix[0x13]). The shifts are taken as 0 .. 31 (the ARM `asr` by register would give the sign for 32
   .. 255). swvFixedMatrix_TransformShort2 is the same with words components. Its one caller,
   swvVertexArray_TransformRange, steps it over a VertexArray's vertices (2 components; JSR-184 1.1,
   VertexBuffer.setPositions wants 3 and setTexCoords takes 2 or 3: GUESS which this path serves).
   Evidence: 0x01024d84 - 0x01024e14 (`ldrsb ip, [r1]` / `ldrsb r1, [r1, #1]`, `mul` / `mla`, `add r4,
   r5, r4, asr lr`, `ldr r2, [r0, #0x4c]` / `beq`, `asr r0, r1, r0`). */
void fixedMatrixTransformByte2(const int32 *matrix, const int8 *vertex, int32 *out, int32 *w)
{
  int32 a = vertex[0];
  int32 b = vertex[1];
  int32 shift = matrix[0x10];

  out[0] = matrix[0xc] + ((b * matrix[4] + a * matrix[0]) >> shift);
  out[1] = matrix[0xd] + ((b * matrix[5] + a * matrix[1]) >> shift);
  if (matrix[0x13] != 0)
    *w = matrix[0xf] >> matrix[0x11];
  else
    *w = (((b * matrix[7] + a * matrix[3]) >> shift) + matrix[0xf]) >> matrix[0x11];
}

/* ==== 0x01024E18  (file offset 0x24E18)  swvFixedMatrix_TransformShort2 ============================== */
/* GUESS: name. Transforms one 2-component vertex with 16-bit components (signed) by the engine
   fixed-point matrix (swv_types.h): x and y into out[0] / out[1], each the row (matrix[0] / [4],
   matrix[1] / [5]) >> matrix[0x10] plus the translation (matrix[0xc] / [0xd]); out[2] (z) is left to
   the caller, which stores 0 there first; *w the fourth row (matrix[3] / [7] >> matrix[0x10], plus
   matrix[0xf]) >> matrix[0x11], or matrix[0xf] >> matrix[0x11] alone when the matrix is affine
   (matrix[0x13]). The shifts are taken as 0 .. 31 (the ARM `asr` by register would give the sign for 32
   .. 255). swvFixedMatrix_TransformByte2 is the same with byte components. Its one caller,
   swvVertexArray_TransformRange, steps it over a VertexArray's vertices (2 components; JSR-184 1.1,
   VertexBuffer.setPositions wants 3 and setTexCoords takes 2 or 3: GUESS which this path serves).
   Evidence: 0x01024e18 - 0x01024ea8 (`ldrsh ip, [r1]` / `ldrsh r1, [r1, #2]`, `mul` / `mla`, `add r4,
   r5, r4, asr lr`, `ldr r2, [r0, #0x4c]` / `beq`, `asr r0, r1, r0`). */
void fixedMatrixTransformShort2(const int32 *matrix, const int16 *vertex, int32 *out, int32 *w)
{
  int32 a = vertex[0];
  int32 b = vertex[1];
  int32 shift = matrix[0x10];

  out[0] = matrix[0xc] + ((b * matrix[4] + a * matrix[0]) >> shift);
  out[1] = matrix[0xd] + ((b * matrix[5] + a * matrix[1]) >> shift);
  if (matrix[0x13] != 0)
    *w = matrix[0xf] >> matrix[0x11];
  else
    *w = (((b * matrix[7] + a * matrix[3]) >> shift) + matrix[0xf]) >> matrix[0x11];
}

/* ==== 0x01024EAC  (file offset 0x24EAC)  swv_Matrix4TransformPointW ================================== */
/* GUESS: name. Transforms the point (three floats, w taken as 1.0) by the float 4x4 matrix (column-major,
   as in swv_Matrix4TransformVector4) with all four rows: result's x, y, z = matrix[i] * point[0] +
   matrix[4 + i] * point[1] + matrix[8 + i] * point[2] + matrix[12 + i], and *w the same for row 3 (the
   homogeneous w, not divided out), through swv_fmul / swv_fadd, whatever the matrix's classification
   (+0x40). The rows go to a local first (w stored before result), so result may be point. Callers:
   swvMesh_Pick (picking, a vertex at a time) and swvRenderer_DrawSprite3D (the renderer's engine vtable
   +0x30, three calls). Returns nothing (r0 the result). Evidence: 0x01024eac - 0x01025010 (`str r0, [sp,
   #4]` .. `[sp, #0xc]` zeroed, the rows `ldr r0, [r4, #...]` / `ldr r1, [r5]` / `bl 0x0103f604`, `ldr r1,
   [r4, #0x30]` / `bl 0x0103eee8`, `str r0, [sl]` row 3, then the copy to r8). Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void matrix4TransformPointW(Vec3 *result, const Matrix4 *matrix, const Vec3 *point, float *w)
{
  float row[4];
  float sum;
  int32 i;

  for (i = 0; i < 4; i++) {
    sum = (matrix->m[i] * point->x);
    sum = ((matrix->m[4 + i] * point->y) + sum);
    sum = ((matrix->m[8 + i] * point->z) + sum);
    row[i] = (sum + matrix->m[12 + i]);
  }
  *w = row[3];
  for (i = 0; i < 3; i++)
    (&result->x)[i] = row[i];
}

/* ==== 0x0102501C  (file offset 0x2501C)  swvFixedMatrix_TransformBytes3 ============================== */
/* GUESS: name. Transforms count 3-component vertices with signed byte components (JSR-184 1.1,
   VertexBuffer.setPositions) by the engine fixed-point matrix (swv_types.h): x, y, z into out[0] ..
   out[2], each the row (matrix[0] / [4] / [8], matrix[1] / [5] / [9], matrix[2] / [6] / [10]) >>
   matrix[0x10] plus the translation (matrix[0xc] .. [0xe]); the shifts are taken as 0 .. 31 (the ARM `asr`
   by register would give the sign for 32 .. 255); and each one's w into w[]: the fourth row (matrix[3] /
   [7] / [11] >> matrix[0x10], plus matrix[0xf]) >> matrix[0x11], or matrix[0xf] >> matrix[0x11] alone when
   the matrix is affine (matrix[0x13]; [0x11] and [0x13] are read again for each vertex). A do-while: a
   count of 0 runs 2^32 times (`subs` / `bne`; no caller passes 0, GUESS). swvFixedMatrix_TransformShorts3
   is the same with 16-bit components. Callers: swvVertexArray_TransformVertex (a count of 1) and
   swvVertexArray_TransformRange (a range). Evidence: 0x0102501c - 0x01025100 (`ldr r6, [sp, #0x18]` the
   count, `ldr r5, [r0, #0x40]` the shift once, `ldrsb` x3, the rows as swvFixedMatrix_TransformByte3, `ldr
   r7, [r0, #0x4c]` / `beq`, `add r1, r1, #3` / `add r2, r2, #0xc` / `add r3, r3, #4`, `subs r6, r6, #1` /
   `bne`). */
void fixedMatrixTransformBytes3(const int32 *matrix, const int8 *vertex, int32 *out, int32 *w, int32 count)
{
  int32 a;
  int32 b;
  int32 c;
  int32 shift = matrix[0x10];

  do {
    a = vertex[0];
    b = vertex[1];
    c = vertex[2];
    out[0] = matrix[0xc] + ((c * matrix[8] + b * matrix[4] + a * matrix[0]) >> shift);
    out[1] = matrix[0xd] + ((c * matrix[9] + b * matrix[5] + a * matrix[1]) >> shift);
    out[2] = matrix[0xe] + ((c * matrix[10] + b * matrix[6] + a * matrix[2]) >> shift);
    if (matrix[0x13] != 0)
      *w = matrix[0xf] >> matrix[0x11];
    else
      *w = (matrix[0xf] + ((c * matrix[11] + b * matrix[7] + a * matrix[3]) >> shift)) >> matrix[0x11];
    vertex += 3;
    out += 3;
    w++;
    count--;
  } while (count != 0);
}

/* ==== 0x01025104  (file offset 0x25104)  swvFixedMatrix_TransformShorts3 ============================= */
/* GUESS: name. Transforms count 3-component vertices with signed 16-bit components (JSR-184 1.1,
   VertexBuffer.setPositions) by the engine fixed-point matrix (swv_types.h): x, y, z into out[0] ..
   out[2], each the row (matrix[0] / [4] / [8], matrix[1] / [5] / [9], matrix[2] / [6] / [10]) >>
   matrix[0x10] plus the translation (matrix[0xc] .. [0xe]); the shifts are taken as 0 .. 31 (the ARM `asr`
   by register would give the sign for 32 .. 255); and each one's w into w[]: the fourth row (matrix[3] /
   [7] / [11] >> matrix[0x10], plus matrix[0xf]) >> matrix[0x11], or matrix[0xf] >> matrix[0x11] alone when
   the matrix is affine (matrix[0x13]; [0x11] and [0x13] are read again for each vertex). A do-while: a
   count of 0 runs 2^32 times (`subs` / `bne`; no caller passes 0, GUESS). swvFixedMatrix_TransformBytes3
   is the same with byte components. Callers: swvVertexArray_TransformVertex (a count of 1) and
   swvVertexArray_TransformRange (a range). Evidence: 0x01025104 - 0x010251e8 (`ldr r6, [sp, #0x18]` the
   count, `ldr r5, [r0, #0x40]` the shift once, `ldrsh` x3, the rows as swvFixedMatrix_TransformByte3, `ldr
   r7, [r0, #0x4c]` / `beq`, `add r1, r1, #6` / `add r2, r2, #0xc` / `add r3, r3, #4`, `subs r6, r6, #1` /
   `bne`). */
void fixedMatrixTransformShorts3(const int32 *matrix, const int16 *vertex, int32 *out, int32 *w, int32 count)
{
  int32 a;
  int32 b;
  int32 c;
  int32 shift = matrix[0x10];

  do {
    a = vertex[0];
    b = vertex[1];
    c = vertex[2];
    out[0] = matrix[0xc] + ((c * matrix[8] + b * matrix[4] + a * matrix[0]) >> shift);
    out[1] = matrix[0xd] + ((c * matrix[9] + b * matrix[5] + a * matrix[1]) >> shift);
    out[2] = matrix[0xe] + ((c * matrix[10] + b * matrix[6] + a * matrix[2]) >> shift);
    if (matrix[0x13] != 0)
      *w = matrix[0xf] >> matrix[0x11];
    else
      *w = (matrix[0xf] + ((c * matrix[11] + b * matrix[7] + a * matrix[3]) >> shift)) >> matrix[0x11];
    vertex += 3;
    out += 3;
    w++;
    count--;
  } while (count != 0);
}

/* ==== 0x010251EC  (file offset 0x251EC)  swvFixedMatrix_TransformByte3 =============================== */
/* GUESS: name. Transforms one 3-component vertex with signed byte components (JSR-184 1.1,
   VertexBuffer.setPositions: 3 components, byte or short) by the engine fixed-point matrix (swv_types.h):
   x, y, z into out[0] .. out[2], each the row (matrix[0] / [4] / [8], matrix[1] / [5] / [9], matrix[2] /
   [6] / [10]) >> matrix[0x10] plus the translation (matrix[0xc] .. [0xe]); the shifts are taken as 0 .. 31
   (the ARM `asr` by register would give the sign for 32 .. 255); no w. swvFixedMatrix_TransformShort3 is
   the same with 16-bit components. Callers: swvVertexArray_TransformVertex (a tail jump) and
   swvVertexArray_TransformRange (without w). Evidence: 0x010251ec - 0x0102526c (`ldrsb` x3, `mul` / `mla`
   / `mla`, `add r4, r5, r4, asr lr` per row). */
void fixedMatrixTransformByte3(const int32 *matrix, const int8 *vertex, int32 *out)
{
  int32 a = vertex[0];
  int32 b = vertex[1];
  int32 c = vertex[2];
  int32 shift = matrix[0x10];

  out[0] = matrix[0xc] + ((c * matrix[8] + b * matrix[4] + a * matrix[0]) >> shift);
  out[1] = matrix[0xd] + ((c * matrix[9] + b * matrix[5] + a * matrix[1]) >> shift);
  out[2] = matrix[0xe] + ((c * matrix[10] + b * matrix[6] + a * matrix[2]) >> shift);
}

/* ==== 0x01025270  (file offset 0x25270)  swvFixedMatrix_TransformShort3 ============================== */
/* GUESS: name. Transforms one 3-component vertex with signed 16-bit components (JSR-184 1.1,
   VertexBuffer.setPositions: 3 components, byte or short) by the engine fixed-point matrix (swv_types.h):
   x, y, z into out[0] .. out[2], each the row (matrix[0] / [4] / [8], matrix[1] / [5] / [9], matrix[2] /
   [6] / [10]) >> matrix[0x10] plus the translation (matrix[0xc] .. [0xe]); the shifts are taken as 0 .. 31
   (the ARM `asr` by register would give the sign for 32 .. 255); no w. swvFixedMatrix_TransformByte3 is
   the same with byte components. Callers: swvVertexArray_TransformVertex (a tail jump) and
   swvVertexArray_TransformRange (without w). Evidence: 0x01025270 - 0x010252f0 (`ldrsh` x3, `mul` / `mla`
   / `mla`, `add r4, r5, r4, asr lr` per row). */
void fixedMatrixTransformShort3(const int32 *matrix, const int16 *vertex, int32 *out)
{
  int32 a = vertex[0];
  int32 b = vertex[1];
  int32 c = vertex[2];
  int32 shift = matrix[0x10];

  out[0] = matrix[0xc] + ((c * matrix[8] + b * matrix[4] + a * matrix[0]) >> shift);
  out[1] = matrix[0xd] + ((c * matrix[9] + b * matrix[5] + a * matrix[1]) >> shift);
  out[2] = matrix[0xe] + ((c * matrix[10] + b * matrix[6] + a * matrix[2]) >> shift);
}

/* ==== 0x010252F4  (file offset 0x252F4)  swv_Matrix4TransformProject ================================= */
/* GUESS: name. Transforms the homogeneous point (point's three floats, and w) by the float 4x4 matrix
   (column-major, as swv_Matrix4TransformPointW: each row matrix[i] * point[0] + matrix[4 + i] * point[1] +
   matrix[8 + i] * point[2] + matrix[12 + i] * w, through swv_fmul / swv_fadd) and divides x, y, z by the
   fourth row unless it is 0 (swv_fcmp_a; its reciprocal, swv_frdiv, then swv_fmul): result gets the
   projected point, through a local, so it may be point. Callers: swvSprite3D_Pick (four, w 1.0) and
   swvCamera_PickRay (the near and far points through the inverse projection, w 1.0). Returns nothing.
   Evidence: 0x010252f4 - 0x010254ec (the local zeroed, `str sl, [sp, #8]` ..., the four rows `bl
   0x0103f604` / `bl 0x0103eee8` with `mov r1, r6` w last, `mov r1, sl` / `bl 0x0103f428` / `beq`, `mov r1,
   #0x3f800000` / `bl 0x0103f240`, three `bl 0x0103f604`, the copy to sb). Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void matrix4TransformProject(Vec3 *result, const Matrix4 *matrix, const Vec3 *point, float w)
{
  float row[3];
  float sum;
  float last;
  int32 i;

  row[0] = 0;
  row[1] = 0;
  row[2] = 0;
  for (i = 0; i < 3; i++) {
    sum = (matrix->m[i] * point->x);
    sum = ((matrix->m[4 + i] * point->y) + sum);
    sum = ((matrix->m[8 + i] * point->z) + sum);
    row[i] = ((matrix->m[12 + i] * w) + sum);
  }
  sum = (matrix->m[3] * point->x);
  sum = ((matrix->m[7] * point->y) + sum);
  sum = ((matrix->m[11] * point->z) + sum);
  last = ((matrix->m[15] * w) + sum);
  if (!(last == 0)) {
    last = (1.0f / last);
    for (i = 0; i < 3; i++)
      row[i] = (row[i] * last);
  }
  for (i = 0; i < 3; i++)
    (&result->x)[i] = row[i];
}

/* ==== 0x01025D30  (file offset 0x25D30)  swv_Matrix4TranslateVector ================================== */
/* GUESS: name. swv_Matrix4Translate with the translation read from a 3-vector (a tail jump; Ghidra had
   pasted its code here). Evidence: 0x01025d30 - 0x01025d34 (`ldm r1, {r1, r2, r3}`, `b 0x01025d38`).
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the others
   of its round, the same. */
void matrix4TranslateVector(Matrix4 *matrix, const Vec3 *vector)
{
  swv::matrix4Translate(matrix, vector->x, vector->y, vector->z);
}

/* ==== 0x01025D38  (file offset 0x25D38)  swv_Matrix4Translate ======================================== */
/* GUESS: name. A float matrix (column-major, the classification word at [16]) pre-multiplied by the
   translation (tx, ty, tz): T M, the vector added to the translation column (+0x30 .. +0x38, swv_fadd).
   Nothing when each of |tx|, |ty|, |tz| is within WORD_HEXADECIMAL_377BA882 (GUESS: an epsilon;
   swv_fcmp_b, common.h's FLOAT_GT). A matrix marked identity (bit 0x20) becomes the identity with the
   translation and the word 0x13; otherwise the word keeps only its bits 0x13. Callers:
   swvTransformable_UpdateComposite and swv_Matrix4TranslateVector (a tail jump). Evidence: 0x01025d38 -
   0x01025e18 (`ldr r8, [pc, #0xc8]` (the literal 0x01025e1c), the three `bic r0, rN, #0x80000000` / `bl
   0x0103f534` (`blls`), `popls`, `ldr sb, [r4, #0x40]` / `tst sb, #0x20`, the nine `str r0` of 0, `add r1,
   r4, #0x30` / `stm r1, {r5, r6, r7}`, `mov r0, #0x13`, the three `bl 0x0103eee8`, `and r0, sb, #0x13`).
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the others
   of its round, the same. */
void matrix4Translate(Matrix4 *matrix, float tx, float ty, float tz)
{
  float epsilon = 1.5e-05f;
  uint32 flags;

  if (!(((Math::fabsf(tx)) > epsilon) ||
        ((Math::fabsf(ty)) > epsilon) ||
        ((Math::fabsf(tz)) > epsilon)))
    return;
  flags = matrix->flags;
  if ((flags & 0x20) != 0) {
    matrix->m[1] = 0;
    matrix->m[2] = 0;
    matrix->m[3] = 0;
    matrix->m[4] = 0;
    matrix->m[6] = 0;
    matrix->m[7] = 0;
    matrix->m[8] = 0;
    matrix->m[9] = 0;
    matrix->m[11] = 0;
    matrix->m[12] = tx;
    matrix->m[13] = ty;
    matrix->m[14] = tz;
    matrix->m[0] = 1.0f;
    matrix->m[5] = 1.0f;
    matrix->m[10] = 1.0f;
    matrix->m[15] = 1.0f;
    matrix->flags = 0x13;
    return;
  }
  matrix->m[12] = (matrix->m[12] + tx);
  matrix->m[13] = (matrix->m[13] + ty);
  matrix->m[14] = (matrix->m[14] + tz);
  matrix->flags = flags & 0x13;
}

/* ==== 0x01025E3C  (file offset 0x25E3C)  swv_Matrix4Transpose ======================================== */
/* GUESS: name. Transposes the float transform matrix (swv_types.h) in place: element [r * 4 + c]
   swapped with [c * 4 + r] for each r < c. Nothing is done when its classification word (+0x40) is 0x20
   or 0x3f (the identity, GUESS for 0x20, as swv_Matrix4Invert); the word is left as it was, its one
   caller, swvTransform_TransposeValue, making it again (swv_Matrix4Classify). Evidence: 0x01025e3c -
   0x01025e94 (`ldr r1, [r0, #0x40]` / `cmp r1, #0x20` / `cmpne r1, #0x3f` / `bxeq lr`, `add r3, r0, r2,
   lsl #4` / `add lr, r0, r1, lsl #4`, `ldr r4, [lr, r2, lsl #2]` / `ldr ip, [r3, r1, lsl #2]` and the
   two `str`, `cmp r1, #4` / `blt`, `cmp r5, #3` / `blt`). */
void matrix4Transpose(Matrix4 *matrix)
{
  int32 row;
  int32 column;
  float value;

  if (matrix->flags == 0x20 || matrix->flags == 0x3f)
    return;
  for (row = 0; row < 3; row++)
    for (column = row + 1; column < 4; column++) {
      value = matrix->m[row * 4 + column];
      matrix->m[row * 4 + column] = matrix->m[column * 4 + row];
      matrix->m[column * 4 + row] = value;
    }
}

/* ==== 0x010263E8  (file offset 0x263E8)  swv_Vec3NormalizeFloat ====================================== */
/* GUESS: name. Normalizes a 3-vector of float bits in place (the float counterpart of the 16.16
   swv_Vec3Normalize): each component multiplied by swv_InvSqrt(x x + y y + z z) (the squares summed in
   that order; no check for a zero vector). Callers: the alignment (swvNode_AlignOne), the light entries
   (swvLightEntry_Set), swvMesh_Pick (twice) and swvQuaternion_SetAngleAxis. Evidence: 0x010263e8 -
   0x01026460 (`ldr r0, [r0]` / `mov r1, r0` / `bl 0x0103f604`, the two `bl 0x0103f604` / `bl 0x0103eee8`,
   `bl 0x0102f3e4`, the three `bl 0x0103f604` / `str`). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
void vec3NormalizeFloat(Vec3 *vector)
{
  float scale;

  scale = (vector->x * vector->x);
  scale = ((vector->y * vector->y) + scale);
  scale = swv::invSqrt(((vector->z * vector->z) + scale));
  vector->x = (vector->x * scale);
  vector->y = (vector->y * scale);
  vector->z = (vector->z * scale);
}

/* ==== 0x01026468  (file offset 0x26468)  swv_Vec3Normalize =========================================== */
/* GUESS: name. Normalises the vector (three int32, 16.16) in place: first rescaled by a power of two
   (swv_Vec3Rescale; its length then about 0.5 .. 3.5), then the sum of the squares (64-bit signed, `smull`
   / `adds` / `adc`: MULTIPLY_SIGNED_WORDS / ADD_WORDS) shifted right 16 to 16.16, its inverse square root
   (swv_FixedInvSqrt, which reads r0 only) and each component scaled by it as swv_Vec3Scale does (written
   inline here). Callers: swvVertexStage_Normal (a skinned vertex's normal after
   swvVertexArray_TransformVertex) and the specular term swvLight_SpecularTerm (the vertex position, with
   the local camera flag 0x200: JSR-184 1.1, PolygonMode.setLocalCameraLightingEnable). Ghidra had dropped
   swv_Vec3Rescale's argument. Evidence: 0x01026468 - 0x01026508 (`mov r4, r0` / `bl 0x0101956c`, `smull`
   x3 / `adds` / `adc` x2, `lsr r0, r0, #0x10` / `orr r0, r0, r1, lsl #16`, `bl 0x0102f088`, `smull` /
   `lsr` / `orr` / `str` for each word). */
void vec3Normalize(Vec3 *vector)
{
  int64 sum;
  int64 square;
  int32 scale;
  int64 product;

  swv::vec3Rescale(vector);
  sum = (int64)(int32)Math::floatBits((vector->x)) * (int32)Math::floatBits((vector->x));
  square = (int64)(int32)Math::floatBits((vector->y)) * (int32)Math::floatBits((vector->y));
  sum = square + sum;
  square = (int64)(int32)Math::floatBits((vector->z)) * (int32)Math::floatBits((vector->z));
  sum = square + sum;
  scale = (int32)(uint32)swv::fixedInvSqrt((uint32)sum >> 16 | (uint32)(uint32)(sum >> 32) << 16);
  product = (int64)(int32)(scale) * (int32)Math::floatBits((vector->x));
  vector->x = Math::floatFromBits((int32)(product >> 16));
  product = (int64)(int32)(scale) * (int32)Math::floatBits((vector->y));
  vector->y = Math::floatFromBits((int32)(product >> 16));
  product = (int64)(int32)(scale) * (int32)Math::floatBits((vector->z));
  vector->z = Math::floatFromBits((int32)(product >> 16));
}

/* ==== 0x0102727C  (file offset 0x2727C)  swv_Vec3SubtractFrom ======================================== */
/* GUESS: name. vector -= other, a float vector of three (swv_frsb: vector[i] - other[i]); returns vector.
   Caller: swvMesh_Pick (the pick's triangle vertices made relative to the ray's start). Evidence:
   0x0102727c - 0x010272bc (`ldr r1, [r0]` / `ldr r0, [r5]` / `bl 0x0103f030` / `str r0, [r4]` three times,
   `mov r0, r4`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases,
   the same. */
Vec3 *vec3SubtractFrom(Vec3 *vector, const Vec3 *other)
{
  int32 i;

  for (i = 0; i < 3; i++)
    (&vector->x)[i] = ((&vector->x)[i] - (&other->x)[i]);
  return vector;
}

/* ==== 0x010272C0  (file offset 0x272C0)  swv_ColourSubtract ========================================== */
/* GUESS: name. Subtracts subtract from colour, component by component (three int32; 8.8 fixed point red,
   green, blue as swv_ColourAdd, whose counterpart it is), wrapping as the `sub` does. Callers: the
   DIRECTIONAL light term swvLight_DirectionalTerm (the light's colour, scaled by a negative factor, so
   this adds the light), swvProceduralImage_Generate (its two colour pairs, +0x160 - +0x16c and +0x178 -
   +0x184, and the difference before its weighted blend) and swvRenderer_DrawSubmesh (a lerp of +0x9c4: the
   difference, swv_ColourScaleFloat, then subtracted from it). Evidence: 0x010272c0 - 0x010272f0 (`ldr r2,
   [r0]` / `ldr r3, [r1]` / `sub r2, r2, r3` / `str r2, [r0]` for each word, `bx lr`). */
void colourSubtract(int32 *colour, const int32 *subtract)
{
  colour[0] -= subtract[0];
  colour[1] -= subtract[1];
  colour[2] -= subtract[2];
}

/* ==== 0x010272F4  (file offset 0x272F4)  swv_QuaternionMultiply ====================================== */
/* GUESS: name. quaternion = quaternion other, the Hamilton product of two quaternions (x, y, z, w: float
   bits): w = w w' - x x' - y y' - z z', x = w x' + x w' + y z' - z y', y = w y' + y w' + z x' - x z', z =
   w z' + z w' + x y' - y x' (swv_fmul / swv_fadd in that order, a minus as the sign bit flipped), stored w
   first. quaternion's own components are read once at the start; other's afresh for each product (as the
   binary, which matters only when the two are the same). Returns quaternion. Callers:
   swvKeyframeSequence_BuildTangents (twice), the orientation post-rotate
   (swvTransformable_PostRotateQuaternion) and swv_QuaternionLogDifference. Evidence: 0x010272f4 -
   0x01027488 (`ldr r0, [r0]` / `ldmib r5, {r6, r7}` / `ldr r0, [r5, #0xc]`, `eor r0, sb, #0x80000000` and
   the other two, the sixteen `bl 0x0103f604` / twelve `bl 0x0103eee8`, the `str` at +0xc, +0, +4, +8, `mov
   r0, r5`). Verified against the binary under emulation (unicorn, callees stubbed): 2,000 cases with the
   others of its round, the same. */
float *quaternionMultiply(float *quaternion, const float *other)
{
  float x = quaternion[0];
  float y = quaternion[1];
  float z = quaternion[2];
  float w = quaternion[3];
  float sum;

  sum = (w * other[3]);
  sum = ((-x * other[0]) + sum);
  sum = ((-y * other[1]) + sum);
  quaternion[3] = ((-z * other[2]) + sum);
  sum = (w * other[0]);
  sum = ((x * other[3]) + sum);
  sum = ((y * other[2]) + sum);
  quaternion[0] = ((-z * other[1]) + sum);
  sum = (w * other[1]);
  sum = ((y * other[3]) + sum);
  sum = ((z * other[0]) + sum);
  quaternion[1] = ((-x * other[2]) + sum);
  sum = (w * other[2]);
  sum = ((z * other[3]) + sum);
  sum = ((x * other[1]) + sum);
  quaternion[2] = ((-y * other[0]) + sum);
  return quaternion;
}

/* ==== 0x0102748C  (file offset 0x2748C)  swv_Vec4ScaleFloat ========================================== */
/* GUESS: name. vector *= factor, a float vector of four (a quaternion scaled by an animation track's
   weight), the fourth component first (swv_fmul; Ghidra had dropped its factor); returns vector. Caller:
   swvObject3D_AnimateValue (an ORIENTATION track's weight other than 1.0). Evidence: 0x0102748c -
   0x010274d8 (`ldr r0, [r0, #0xc]` / `bl 0x0103f604` / `str r0, [r4, #0xc]`, then [0], [1], [2] with `mov
   r1, r5`, `mov r0, r4`). Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases, the same. */
float *vec4ScaleFloat(float *vector, float factor)
{
  int32 i;

  vector[3] = (vector[3] * factor);
  for (i = 0; i < 3; i++)
    vector[i] = (vector[i] * factor);
  return vector;
}

/* ==== 0x010274DC  (file offset 0x274DC)  swv_Vec3Scale =============================================== */
/* GUESS: name. Scales the vector (three int32) by factor in 16.16 fixed point, in place: each component
   the 64-bit signed product factor * v (`smull`, MULTIPLY_SIGNED_WORDS) shifted right 16, its bits 16 ..
   47 kept; returns vector. The binary also shifts each product's high word (`asr r1, r1, #16`, the 64-bit
   shift's high half), unused: r1 is left the last one, hence Ghidra's 64-bit return. Callers: the OMNI and
   SPOT light terms swvLight_OmniTerm and swvLight_SpotTerm (JSR-184 1.1, Light.OMNI / Light.SPOT), each
   scaling the vertex position by the light's +0x8c and, for the specular term swvLight_SpecularTerm, the
   vector to the light. Evidence: 0x010274dc - 0x01027534 (`smull r0, r1, r5, r1` / `lsr r0, r0, #0x10` /
   `orr r0, r0, r1, lsl #16` / `str` for each word, `mov r0, r4`). */
Vec3 *vec3Scale(Vec3 *vector, int32 factor)
{
  int64 product;

  product = (int64)(int32)(factor) * (int32)Math::floatBits((vector->x));
  vector->x = Math::floatFromBits((int32)(product >> 16));
  product = (int64)(int32)(factor) * (int32)Math::floatBits((vector->y));
  vector->y = Math::floatFromBits((int32)(product >> 16));
  product = (int64)(int32)(factor) * (int32)Math::floatBits((vector->z));
  vector->z = Math::floatFromBits((int32)(product >> 16));
  return vector;
}

/* ==== 0x01027538  (file offset 0x27538)  swv_ColourModulate ========================================== */
/* GUESS: name. Multiplies colour by colour by, component by component, in 8.8 fixed point:
   colour = colour * by >> 8 (an arithmetic shift). Evidence: 0x01027538 - 0x01027574 (`mul r2, r3, r2`
   / `mov r2, r2, asr #8` / `str` for each word). Used by the lighting (GUESS: a light's colour by
   the material's). */
void colourModulate(int32 *colour, const int32 *by)
{
  colour[0] = by[0] * colour[0] >> 8;
  colour[1] = by[1] * colour[1] >> 8;
  colour[2] = by[2] * colour[2] >> 8;
}

/* ==== 0x01027578  (file offset 0x27578)  swv_ColourScaleFloat ======================================== */
/* GUESS: name. Scales colour (three int32, 8.8 fixed point, as swv_ColourScale) by the float factor, in
   place, and returns colour: the factor clamped to 1024.0 above (swv_fcmp_b `hi`; FLOAT_1024) and to
   -1024.0 below (swv_fcmp_c `lo`; the binary makes -1024.0 as FLOAT_1024 | FLOAT_1024 << 8, 0xc4800000), a
   NaN kept; then to 8.8 (swv_ffix(swv_fmul(factor, 256.0))) and colour = scale * colour >> 8 (arithmetic).
   The float twin of swv_ColourScale (16.16, clamped the same). Callers: swvLightEntry_Set (a light's
   colour by its intensity, +0x98: JSR-184 1.1, Light.setIntensity, "The RGB color of this Light is
   multiplied component-wise with the intensity"; the clamp is the engine's) and swvRenderer_DrawSubmesh (a
   lerp weight). Ghidra had given it two phantom parameters. Evidence: 0x01027578 - 0x010275f0 (`ldr r6,
   [pc, #0x64]` FLOAT_1024 / `orr r7, r6, r6, lsl #8`, `bl 0x0103f534` / `movhi r5, r6`, `bl 0x0103f59c` /
   `movlo r5, r7`, `bl 0x0103f604` with FLOAT_256 / `bl 0x0103f490`, a `mul` / `asr #8` / `str` for each
   word, `mov r0, r4`). */
int32 *colourScaleFloat(int32 *colour, float factor)
{
  float maximum = 1024.0f;
  float minimum = Math::floatFromBits(0x44800000 | 0x44800000 << 8);   /* -1024.0 */
  int32 scale;

  if ((factor > maximum))
    factor = maximum;
  if ((factor < minimum))
    factor = minimum;
  scale = static_cast<int32>((factor * 256.0f));
  colour[0] = scale * colour[0] >> 8;
  colour[1] = scale * colour[1] >> 8;
  colour[2] = scale * colour[2] >> 8;
  return colour;
}

/* ==== 0x010275FC  (file offset 0x275FC)  swv_Matrix4PostMultiply ===================================== */
/* GUESS: name. matrix = matrix other (JSR-184 1.1, Transform.postMultiply), float matrices column-major,
   by their classification words (the classification word [16], swv_types.h; GUESS: 0x20 identity, 0x10 a
   translation alone, 8 a scale alone, 4 no translation, 2 an affine bottom row): with either identity,
   other copied in (thunk_swv_memcpy) unless other is the identity; otherwise the word becomes the two
   ANDed and: for no shared bit but 1 the full product (swv_Matrix4MultiplyByAffine when other's word, read
   again, has 2, else swv_Matrix4MultiplyFull) from a copy; with a translation alone on either side, matrix
   a translation takes other's 3x3 and adds the translations (swv_fadd), else other's translation goes
   through matrix's 3x3 into its translation column; with a scale alone on either side the diagonals
   multiplied (both scales), matrix's columns scaled (other a scale; its word read again) or other's
   columns scaled by matrix's diagonal into matrix (matrix a scale, the translation column too); else the
   affine product (swv_Matrix4MultiplyAffine from a copy, without the translation when the word has 4).
   Returns matrix. Evidence: 0x010275fc - 0x01027938 (`ldr r1, [r0, #0x40]` / `ldr r2, [r5, #0x40]` / `orr
   r0, r1, r2` / `tst r0, #0x20`, `tst r2, #0x20` / `bl 0x01039dec`, `and r6, r1, r2` / `str r6, [r4,
   #0x40]` / `bics r2, r6, #1`, `tst r0, #0x10` / `tst r1, #0x10`, `tst r0, #8` / `tst r6, #8` / `ldr r0,
   [r5, #0x40]` / `tst r0, #8`, `and r3, r0, r6, asr #2` / `bl 0x01014b3c`, `ldr r0, [r5, #0x40]` / `tst
   r0, #2` / `bl 0x01014d10` / `bl 0x01014f98`, `mov r0, r4`). Verified against the binary under emulation
   (unicorn, callees stubbed): 4,000 cases with the others of its round, the same. */
Matrix4 *matrix4PostMultiply(Matrix4 *matrix, const Matrix4 *other)
{
  Matrix4 copy;
  uint32 flags = matrix->flags;
  uint32 otherFlags = other->flags;
  uint32 either = flags | otherFlags;
  uint32 shared;
  float x;
  float y;
  float z;
  float sum;
  int32 i;

  if ((either & 0x20) != 0) {
    if ((otherFlags & 0x20) == 0)
      memcpy(matrix, other, 0x44);
    return matrix;
  }
  shared = flags & otherFlags;
  matrix->flags = shared;
  if ((shared & ~1u) == 0) {
    memcpy(&copy, matrix, 0x44);
    if ((other->flags & 2) != 0)
      swv::matrix4MultiplyByAffine(matrix, &copy, other);
    else
      swv::matrix4MultiplyFull(matrix, &copy, other);
  }
  else if ((either & 0x10) != 0) {
    if ((flags & 0x10) != 0) {
      for (i = 0; i < 3; i++) {
        matrix->m[i * 4] = other->m[i * 4];
        matrix->m[i * 4 + 1] = other->m[i * 4 + 1];
        matrix->m[i * 4 + 2] = other->m[i * 4 + 2];
      }
      for (i = 0; i < 3; i++)
        matrix->m[12 + i] = (matrix->m[12 + i] + other->m[12 + i]);
    }
    else {
      x = other->m[12];
      y = other->m[13];
      z = other->m[14];
      for (i = 0; i < 3; i++) {
        sum = (matrix->m[i] * x);
        sum = ((matrix->m[4 + i] * y) + sum);
        sum = ((matrix->m[8 + i] * z) + sum);
        matrix->m[12 + i] = (sum + matrix->m[12 + i]);
      }
    }
  }
  else if ((either & 8) != 0) {
    if ((shared & 8) != 0) {
      matrix->m[0] = (matrix->m[0] * other->m[0]);
      matrix->m[5] = (matrix->m[5] * other->m[5]);
      matrix->m[10] = (matrix->m[10] * other->m[10]);
    }
    else if ((other->flags & 8) != 0) {
      x = other->m[0];
      y = other->m[5];
      z = other->m[10];
      for (i = 0; i < 3; i++) {
        matrix->m[i] = (matrix->m[i] * x);
        matrix->m[4 + i] = (matrix->m[4 + i] * y);
        matrix->m[8 + i] = (matrix->m[8 + i] * z);
      }
    }
    else {
      x = matrix->m[0];
      y = matrix->m[5];
      z = matrix->m[10];
      for (i = 0; i < 4; i++) {
        matrix->m[i * 4] = (other->m[i * 4] * x);
        matrix->m[i * 4 + 1] = (other->m[i * 4 + 1] * y);
        matrix->m[i * 4 + 2] = (other->m[i * 4 + 2] * z);
      }
    }
  }
  else {
    memcpy(&copy, matrix, 0x44);
    swv::matrix4MultiplyAffine(matrix, &copy, other, (int32)shared >> 2 & 1);
  }
  return matrix;
}

/* ==== 0x0102793C  (file offset 0x2793C)  swv_ColourAdd =============================================== */
/* GUESS: name. Adds colour add to colour, component by component (three int32 in 8.8 fixed point,
   red, green, blue). Evidence: 0x0102793c - 0x0102796c (`ldr` / `ldr` / `add` / `str` for each word).
   Used by the lighting (a light's term into the vertex's colour) and by colour gradients. */
void colourAdd(int32 *colour, const int32 *add)
{
  colour[0] += add[0];
  colour[1] += add[1];
  colour[2] += add[2];
}

/* ==== 0x01027970  (file offset 0x27970)  swv_Matrix4Add ============================================== */
/* GUESS: name. matrix += other, element by element over the 4x4 floats (swv_fadd, by columns of four), and
   the classification words (+0x40) and-ed (a sum keeps only the properties both have); returns matrix.
   Caller: swvSkin_BuildBoneSets (a vertex's weighted bone matrices summed). Evidence: 0x01027970 -
   0x010279cc (the two loops of four, `ldr r1, [r7, r4, lsl #2]` / `ldr r0, [r5]` / `bl 0x0103eee8` / `str
   r0, [r5]`, `ldr r0, [sb, #0x40]` / `ldr r1, [sl, #0x40]` / `and` / `str`, `mov r0, sb`). Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
Matrix4 *matrix4Add(Matrix4 *matrix, const Matrix4 *other)
{
  int32 column;
  int32 row;

  for (column = 0; column < 4; column++)
    for (row = 0; row < 4; row++)
      matrix->m[column * 4 + row] = (matrix->m[column * 4 + row] + other->m[column * 4 + row]);
  matrix->flags &= other->flags;
  return matrix;
}

/* ==== 0x010279D0  (file offset 0x279D0)  swv_Vec3Copy ================================================ */
/* GUESS: name. Copies three 32-bit words from source to destination: a vector whatever its payload,
   16.16 fixed point (positions, normals: swvVertexBuffer_SetNormalsValue's default normal), float bits
   (the pick ray's points in swvGroup_PickRayValue and swvGroup_PickCameraValue) or 8.8 colours. r0 is
   left destination, but none of the 41 call sites in the binary reads it (two return straight after the
   call, from void functions), hence void. swv_Vec3PairCopy is two of these; swv_Vec4Copy the four-word
   twin. Evidence: 0x010279d0 - 0x010279e8 (`ldr r2, [r1]` / `str r2, [r0]`, the same at #4, `ldr r1,
   [r1, #8]` / `str r1, [r0, #8]`, `bx lr`). */
void vec3Copy(Vec3 *destination, const Vec3 *source)
{
  destination->x = source->x;
  destination->y = source->y;
  destination->z = source->z;
}

/* ==== 0x01027A30  (file offset 0x27A30)  swv_Vec4Copy ================================================ */
/* GUESS: name. Copies four 32-bit words from source to destination, the last word first (the binary's
   order, kept): the four-word twin of swv_Vec3Copy. Its callers copy a node's orientation quaternion (x,
   y, z, w; 1.0 in w for none), the transform components record's +0x18, after two vectors (+0, +0xc):
   swvTransformable_CopyFrom (that record copied whole), swvTransformable_SetOrientationQuaternion (stores
   it), swvNode_AlignOne (the alignment's result), swvTransform_PostRotateQuat and
   swvTransformable_GetOrientation (JSR-184 1.1, Transformable.setOrientation / getOrientation, which take
   and give an angle in degrees and an axis: swvTransformable_GetOrientation converts the copy with
   swv_QuaternionToAngleAxis and swv_fmul by 57.29578, GUESS). r0 is left destination, unread by the 5 call
   sites. Evidence: 0x01027a30 - 0x01027a50 (`ldr r2, [r1, #0xc]` / `str r2, [r0, #0xc]` first, then #0,
   #4, #8, `bx lr`). */
void vec4Copy(float *destination, const float *source)
{
  destination[3] = source[3];
  destination[0] = source[0];
  destination[1] = source[1];
  destination[2] = source[2];
}

/* ==== 0x01027ACC  (file offset 0x27ACC)  swv_Matrix4Assign =========================================== */
/* GUESS: name. Assigns one engine float matrix to another: the 0x44 bytes (16 float bits and the
   classification word) copied from source to destination (thunk_swv_memcpy), destination returned. Unlike
   swv_Matrix4Copy it never allocates. The engine's matrix copy everywhere (40 call sites: the Transform's
   +0xc, the Camera's projection +0x94, the skin's bone sets through swvSkinBoneEntry_Copy and
   swvSkin_CopyBoneSet, the renderer's matrices, the caches before swv_Matrix4Equal, ...); none reads the
   result. Evidence: 0x01027acc - 0x01027ae0 (`mov r4, r0` / `mov r2, #0x44` / `bl 0x01039dec`, `mov r0,
   r4`). */
Matrix4 *matrix4Assign(Matrix4 *destination, const Matrix4 *source)
{
  memcpy(destination, source, 0x44);
  return destination;
}

/* ==== 0x01027AE4  (file offset 0x27AE4)  swv_Vec3PairCopy ============================================ */
/* GUESS: name. Copies two vectors (six 32-bit words, a 24-byte element) from source to destination with
   two swv_Vec3Copy calls, and returns destination: the element copy of the 24-byte arrays
   swvRaySegmentArray_Move moves when the ranges overlap, and of the pick state's stack of ray segments
   (its +0x18 / +0x24 points: swvPicker_PopSegment pops into it, swvPicker_PushSegment pushes from it with
   a tail jump here). Ghidra had dropped the first call's arguments. Evidence: 0x01027ae4 - 0x01027b04
   (`mov r4, r0` / `mov r5, r1` / `bl 0x010279d0`, `add r1, r5, #0xc` / `add r0, r4, #0xc` / `bl
   0x010279d0`, `mov r0, r4`). */
Vec3 *vec3PairCopy(Vec3 *destination, const Vec3 *source)
{
  swv::vec3Copy(destination, source);
  swv::vec3Copy((Vec3 *)((float *)destination + 3), (const Vec3 *)((const float *)source + 3));
  return destination;
}

/* ==== 0x01028030  (file offset 0x28030)  swv_QuaternionFromMatrix ==================================== */
/* GUESS: name. A rotation matrix's quaternion (x, y, z, w: float bits; the matrix column-major, element
   (i, j) at [4 j + i]), the usual trace method: with quaternion NULL a new one is allocated
   (helper_malloc(0x10); NULL returned when that fails). With the trace t = 1 + m00 + m11 + m22 above
   WORD_HEXADECIMAL_377BA882 (GUESS: an epsilon; swv_fcmp_b, common.h's FLOAT_GT): s = swv_InvSqrt(t) / 2,
   w = 0.25 / s (swv_frdiv), x = (m21 - m12) s, y = (m02 - m20) s, z = (m10 - m01) s. Otherwise by the
   largest diagonal element (m00 above both others, else m11 above m22, else m22): S = 2 sqrt(1 + that one
   - the other two) (swv_f2d, math_sqrt, swv_d2f), that component S / 4, the other two the matching
   off-diagonal sums times 1 / S, and w the difference times 1 / S: (m02 - m20) for m11 as the trace case,
   but (m12 - m21) for m00 and (m01 - m10) for m22, the reverse of the trace case's signs (as the binary).
   Returns quaternion. Only Node.align (swvNode_AlignOne) calls it. Evidence: 0x01028030 - 0x0102833c
   (`movs r4, r0` / `bne`, `mov r0, #0x10` / `bl 0x0102cbf8`, `ldr r0, [r5]` / `bl 0x0103eee8` (1.0) / `bl
   0x0103eee8` / `bl 0x0103eee8`, `ldr r1, [pc, #0x29c]` (the literal 0x01028340) / `bl 0x0103f534` /
   `bls`, `bl 0x0102f3e4` / `mov r1, #0x3f000000` / `bl 0x0103f604` / `mov r1, sb` / `bl 0x0103f240`, the
   three `bl 0x0103f534` (`blhi`) / `bls`, each case's `bl 0x0103ee80` / `bl 0x01000810` / `bl 0x0103d3d4`
   / `mov r1, sl` / `bl 0x0103f604` / `bl 0x0103f240`, its `ldr r1, [r5, #4]` / `ldr r0, [r6]` / `bl
   0x0103f064`, `mov r0, r4`). Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases with the others of its round, the same. */
float *quaternionFromMatrix(float *quaternion, const Matrix4 *matrix)
{
  float trace;
  float scale;
  float inverse;

  if (quaternion == NULL) {
    quaternion = (float *)((uint32 *)operator new(0x10));
    if (quaternion == NULL)
      return NULL;
  }
  trace = (((matrix->m[0] + 1.0f) + matrix->m[5]) + matrix->m[10]);
  if ((trace > 1.5e-05f)) {
    scale = (swv::invSqrt(trace) * 0.5f);
    quaternion[3] = (0.25f / scale);
    quaternion[0] = ((matrix->m[6] - matrix->m[9]) * scale);
    quaternion[1] = ((matrix->m[8] - matrix->m[2]) * scale);
    quaternion[2] = ((matrix->m[1] - matrix->m[4]) * scale);
  }
  else if ((matrix->m[0] > matrix->m[5]) &&
           (matrix->m[0] > matrix->m[10])) {
    scale = (((matrix->m[0] + 1.0f) - matrix->m[5]) - matrix->m[10]);
    scale = ((float)Math::sqrt((double)scale) * 2.0f);
    inverse = (1.0f / scale);
    quaternion[0] = (scale * 0.25f);
    quaternion[1] = ((matrix->m[1] + matrix->m[4]) * inverse);
    quaternion[2] = ((matrix->m[2] + matrix->m[8]) * inverse);
    quaternion[3] = ((matrix->m[9] - matrix->m[6]) * inverse);
  }
  else if ((matrix->m[5] > matrix->m[10])) {
    scale = (((matrix->m[5] + 1.0f) - matrix->m[0]) - matrix->m[10]);
    scale = ((float)Math::sqrt((double)scale) * 2.0f);
    inverse = (1.0f / scale);
    quaternion[0] = ((matrix->m[1] + matrix->m[4]) * inverse);
    quaternion[1] = (scale * 0.25f);
    quaternion[2] = ((matrix->m[6] + matrix->m[9]) * inverse);
    quaternion[3] = ((matrix->m[8] - matrix->m[2]) * inverse);
  }
  else {
    scale = (((matrix->m[10] + 1.0f) - matrix->m[0]) - matrix->m[5]);
    scale = ((float)Math::sqrt((double)scale) * 2.0f);
    inverse = (1.0f / scale);
    quaternion[0] = ((matrix->m[2] + matrix->m[8]) * inverse);
    quaternion[1] = ((matrix->m[6] + matrix->m[9]) * inverse);
    quaternion[2] = (scale * 0.25f);
    quaternion[3] = ((matrix->m[4] - matrix->m[1]) * inverse);
  }
  return quaternion;
}

/* ==== 0x01028344  (file offset 0x28344)  swvQuaternion_SetAngleAxis ================================== */
/* GUESS: name. The quaternion of a rotation by angle (radians, float bits) about axis (3 floats): for a
   NULL quaternion a new one of 16 bytes (helper_malloc; NULL returned when that fails); the half angle
   (angle times 2^29 times 2^-30, two swv_fmul) made a double (swv_f2d), w its cosine and the axis, copied
   and normalized (swv_Vec3NormalizeFloat), times its sine (math_sin / math_cos, each made a float by
   swv_d2f); returns the quaternion (x, y, z, w). Used by JSR-184 1.1, Transform.postRotate
   (swvTransform_PostRotate), the Transformable orientation setters and the M3G reader's orientation.
   Evidence: 0x01028344 - 0x0102842c (`movs r4, r0` / `bne`, `mov r0, #0x10` / `bl 0x0102cbf8`, `mov r1,
   #0x4e000000` / `bl 0x0103f604`, `mov r1, #0x30800000` / `bl 0x0103f604`, `bl 0x0103ee80`, `bl
   0x01000728` / `bl 0x0103d3d4`, `bl 0x01000550` / `bl 0x0103d3d4`, the axis copied to `[sp, #4]` / `bl
   0x010263e8`, three `bl 0x0103f604`, `str r7, [r4, #0xc]` then x, y, z). Verified with
   swvTransform_SetValue, swvTransform_SetMatrixValue, swvTransform_InvertValue and
   swvTransform_PostMultiplyValue against the binary under emulation (unicorn, every callee stubbed): 6,000
   cases, every call, its arguments, the stores and the result the same, 0 mismatches. */
float *quaternionSetAngleAxis(float *quaternion, float angle, const float *axis)
{
  double half;
  float sine;
  float cosine;
  float direction[3];

  if (quaternion == NULL) {
    quaternion = (float *)((uint32 *)operator new(16));
    if (quaternion == NULL)
      return NULL;
  }
  half = (double)((angle * 536870912.0f) * 9.313226e-10f);
  sine = (float)Math::sin(half);
  cosine = (float)Math::cos(half);
  direction[0] = axis[0];
  direction[1] = axis[1];
  direction[2] = axis[2];
  swv::vec3NormalizeFloat((Vec3 *)direction);
  direction[0] = (direction[0] * sine);
  direction[1] = (direction[1] * sine);
  direction[2] = (direction[2] * sine);
  quaternion[3] = cosine;
  quaternion[0] = direction[0];
  quaternion[1] = direction[1];
  quaternion[2] = direction[2];
  return quaternion;
}

/* ==== 0x010289B0  (file offset 0x289B0)  swvFixedVector_FromFloat ==================================== */
/* GUESS: name. Makes a 16.16 fixed-point vector from the three floats at source: each times 65536.0
   (swv_fmul), + 0.5 (swv_fadd), to an integer (swv_ffix). vector may be NULL, when the 12 bytes are
   allocated (helper_malloc, the one at 0x0102cbf8: a placement-or-new constructor); NULL is returned when
   that fails, else vector. Callers: swvRendererLight_Construct's setup (the light's direction and
   position) and swvLightEntry_MatchScale. Evidence: 0x010289b0 - 0x01028a34 (`movs r4, r0` / `bne`, `mov
   r0, #0xc` / `bl 0x0102cbf8` / `moveq r0, r4` / `popeq`, `ldr r6, [pc, #0x5c]` 65536.0, `mov r7,
   #0x3f000000`, three `bl 0x0103f604` / `bl 0x0103eee8` / `bl 0x0103f490` / `str`, `mov r0, r4`). Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
int32 *fixedVectorFromFloat(int32 *vector, const float *source)
{
  float scale;
  int32 i;

  if (vector == NULL) {
    vector = (int32 *)operator new(0xc);
    if (vector == NULL)
      return NULL;
  }
  scale = 65536.0f;
  for (i = 0; i < 3; i++)
    vector[i] = static_cast<int32>(((source[i] * scale) + 0.5f));
  return vector;
}

/* ==== 0x01029450  (file offset 0x29450)  swvColour_FromFloat ========================================= */
/* GUESS: name. Makes a colour of three fixed-point components from the floats red, green and blue: each
   times 65536.0 (swv_fmul), to an integer (swv_ffix, truncated), + 0x7f, shifted right by 8 (arithmetic;
   1.0 gives 0x100). colour may be NULL, when the 12 bytes are allocated (helper_malloc, the one at
   0x0102cbf8: a placement-or-new constructor); NULL is returned when that fails, else colour. Its caller
   is swvProceduralImage_Construct (its default colours, through a stack colour). Evidence: 0x01029450 -
   0x010294d4 (`movs r4, r0` / `bne`, `mov r0, #0xc` / `bl 0x0102cbf8` / `movs r4, r0` / `beq`, `ldr r5,
   [pc, #0x58]` 65536.0, three `bl 0x0103f604` / `bl 0x0103f490` / `add r0, r0, #0x7f` / `asr r0, r0, #8` /
   `str`, `mov r0, r4`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000
   cases, the same. */
int32 *colourFromFloat(int32 *colour, float red, float green, float blue)
{
  float scale;

  if (colour == NULL) {
    colour = (int32 *)operator new(0xc);
    if (colour == NULL)
      return NULL;
  }
  scale = 65536.0f;
  colour[0] = static_cast<int32>((red * scale)) + 0x7f >> 8;
  colour[1] = static_cast<int32>((green * scale)) + 0x7f >> 8;
  colour[2] = static_cast<int32>((blue * scale)) + 0x7f >> 8;
  return colour;
}

/* ==== 0x010294DC  (file offset 0x294DC)  swv_Vec3ConstructZero ======================================= */
/* GUESS: name. Constructs a vector of three words set to 0, allocated (helper_malloc(0xc)) when vector is
   NULL; NULL when that fails. Returns the vector (r0). The element constructor swv_vec_ctor gets for the
   ProceduralImage's arrays of three-word entries (+0x160 .. +0x18f). Evidence: 0x010294dc - 0x01029508
   (`cmp r0, #0` / `bne`, `mov r0, #0xc` / `bl 0x0102cbf8` / `beq`, the three `str r1` of 0). Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
Vec3 *vec3ConstructZero(Vec3 *vector)
{
  if (vector == NULL)
    vector = (Vec3 *)(operator new(0xc));
  if (vector != NULL) {
    vector->z = 0;
    vector->y = 0;
    vector->x = 0;
  }
  return vector;
}

/* ==== 0x01029620  (file offset 0x29620)  swv_Matrix4ConstructIdentity ================================ */
/* GUESS: name. Constructs an engine float matrix (0x44 bytes: 16 float bits and the classification word,
   swv_types.h) as the identity: with matrix NULL a new one is allocated (helper_malloc(0x44); NULL
   returned when that fails), then swv_Matrix4SetIdentity (the classification word 0x3f) and matrix
   returned. Its callers (14, stack and member matrices) also set r1 to 0x3f, which neither it nor
   swv_Matrix4SetIdentity reads: not an argument, so Ghidra's second argument is dropped. Ghidra had typed
   it void *. Evidence: 0x01029620 - 0x0102964c (`movs r2, r0` / `bne`, `mov r0, #0x44` / `bl 0x0102cbf8` /
   `movs r2, r0` / `moveq r0, r2` / `popeq`, `mov r0, r2` / `bl 0x01012568`, `mov r0, r2`). Verified
   against the binary under emulation (unicorn, callees stubbed): 1,000 cases, the same. */
Matrix4 *matrix4ConstructIdentity(Matrix4 *matrix)
{
  if (matrix == NULL) {
    matrix = (Matrix4 *)(operator new(0x44));
    if (matrix == NULL)
      return NULL;
  }
  swv::matrix4SetIdentity(matrix);
  return matrix;
}

/* ==== 0x01029650  (file offset 0x29650)  swv_Matrix4ConstructTranslation ============================= */
/* GUESS: name. Constructs an engine float matrix (0x44 bytes, swv_types.h) as the translation by a
   3-vector: with matrix NULL a new one is allocated (helper_malloc(0x44); NULL returned when that fails),
   then the identity (swv_Matrix4SetIdentity) and, when any of |x|, |y|, |z| is above
   WORD_HEXADECIMAL_377BA882 (GUESS: an epsilon; swv_fcmp_b, common.h's FLOAT_GT), the vector in the
   translation column (+0x30 .. +0x38) with the classification word 0x13. Returns matrix. Callers:
   swvTransform_PostTranslateValue, swvTransformable_ToTransform and swvNode_AlignOne (twice; GUESS: the
   alignment). Evidence: 0x01029650 - 0x010296e0 (`movs r4, r0` / `bne`, `mov r0, #0x44` / `bl 0x0102cbf8`
   / `moveq r0, r4` / `popeq`, `bl 0x01012568`, `ldr r6, [pc, #0x80]` (the literal 0x010296e4), the three
   `bic r0, r0, #0x80000000` / `bl 0x0103f534` / `bhi`, `mov r0, #0x13` / `str r0, [r4, #0x40]`, the three
   `str` at +0x30 .. +0x38). Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases with the others of its round, the same. */
Matrix4 *matrix4ConstructTranslation(Matrix4 *matrix, const Vec3 *translation)
{
  float epsilon = 1.5e-05f;

  if (matrix == NULL) {
    matrix = (Matrix4 *)(operator new(0x44));
    if (matrix == NULL)
      return NULL;
  }
  swv::matrix4SetIdentity(matrix);
  if (((Math::fabsf(translation->x)) > epsilon) ||
      ((Math::fabsf(translation->y)) > epsilon) ||
      ((Math::fabsf(translation->z)) > epsilon)) {
    matrix->flags = 0x13;
    matrix->m[12] = translation->x;
    matrix->m[13] = translation->y;
    matrix->m[14] = translation->z;
  }
  return matrix;
}

/* ==== 0x010296E8  (file offset 0x296E8)  swv_Matrix4Copy ============================================= */
/* GUESS: name. Copies the 0x44-byte transform source (16 floats and a flags word, as
   swv_Matrix4SetIdentity) into destination, allocating destination first (helper_malloc, through its thunk
   at 0x0102cbf8) when it is NULL; returns destination (NULL with no memory). Evidence: 0x010296e8 -
   0x01029720 (`movs r4, r0` / `bne`, `mov r0, #0x44` / `bl 0x0102cbf8`, `moveq r0, r4` / `ldmiaeq`, `bl
   0x01039dec` with 0x44). */
void *matrix4Copy(Matrix4 *destination, const Matrix4 *source)
{
  void *matrix = (void *)destination;

  if (matrix == NULL)
    matrix = operator new(0x44);
  if (matrix != NULL)
    memcpy(matrix, source, 0x44);
  return matrix;
}

/* ==== 0x01029724  (file offset 0x29724)  swv_Matrix4ConstructScale =================================== */
/* GUESS: name. Constructs an engine float matrix (0x44 bytes, swv_types.h) as the scale (sx, sy, sz): with
   matrix NULL a new one is allocated (helper_malloc(0x44); NULL returned when that fails), then the
   identity (swv_Matrix4SetIdentity) and, when any of sx, sy, sz is further than WORD_HEXADECIMAL_377BA882
   from 1.0 (swv_fsub, the sign cleared, swv_fcmp_c: unordered is 'greater', so common.h's !FLOAT_LE), the
   three on the diagonal with the classification word 0xf. Returns matrix. Callers:
   swvTransform_PostScaleValue and swvTransformable_ToTransform. Evidence: 0x01029724 - 0x010297cc (`movs
   r4, r0` / `bne`, `mov r0, #0x44` / `bl 0x0102cbf8` / `moveq r0, r4` / `popeq`, `bl 0x01012568`, `ldr sb,
   [pc, #0x8c]` (the literal 0x010297d0), the three `bl 0x0103f064` / `bic r0, r0, #0x80000000` / `bl
   0x0103f59c` / `bhi`, `mov r0, #0xf` / `str r0, [r4, #0x40]`, `str r5, [r4]` / `str r6, [r4, #0x14]` /
   `str r7, [r4, #0x28]`). Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases with the others of its round, the same. */
Matrix4 *matrix4ConstructScale(Matrix4 *matrix, float sx, float sy, float sz)
{
  float epsilon = 1.5e-05f;
  float difference;

  if (matrix == NULL) {
    matrix = (Matrix4 *)(operator new(0x44));
    if (matrix == NULL)
      return NULL;
  }
  swv::matrix4SetIdentity(matrix);
  if ((difference = Math::fabsf((sx - 1.0f)),
       !(difference <= epsilon)) ||
      (difference = Math::fabsf((sy - 1.0f)),
       !(difference <= epsilon)) ||
      (difference = Math::fabsf((sz - 1.0f)),
       !(difference <= epsilon))) {
    matrix->flags = 0xf;
    matrix->m[0] = sx;
    matrix->m[5] = sy;
    matrix->m[10] = sz;
  }
  return matrix;
}

/* ==== 0x010297D4  (file offset 0x297D4)  swv_Matrix4ConstructElements ================================ */
/* GUESS: name. Constructs a 4x4 float matrix from its sixteen elements e0 .. e15 (in storage order, by
   columns: e12 .. e14 the translation), allocated (helper_malloc(0x44)) when matrix is NULL, NULL when
   that fails; its classification word ([16], +0x40) set to 1 (GUESS: general). Returns the matrix (r0).
   Caller: swvCamera_ProjectionMatrix (the parallel and perspective projections, JSR-184 1.1,
   Camera.setParallel / setPerspective). Evidence: 0x010297d4 - 0x0102984c (`push {r0, r1, r2, r3, ...}`,
   `ldm fp, {r4 .. fp}` e8 .. e15 from the stack, `mov r0, #0x44` / `bl 0x0102cbf8` / `beq`, the stores of
   e0 .. e7, `stm r2, {r1, r4 .. fp}` at +0x1c, `mov r1, #1` / `str r1, [r0, #0x40]`). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
Matrix4 *matrix4ConstructElements(Matrix4 *matrix, float e0, float e1, float e2, float e3, float e4, float e5, float e6, float e7, float e8, float e9, float e10, float e11, float e12, float e13, float e14, float e15)
{
  if (matrix == NULL)
    matrix = (Matrix4 *)(operator new(0x44));
  if (matrix != NULL) {
    matrix->m[0] = e0;
    matrix->m[1] = e1;
    matrix->m[2] = e2;
    matrix->m[3] = e3;
    matrix->m[4] = e4;
    matrix->m[5] = e5;
    matrix->m[6] = e6;
    matrix->m[7] = e7;
    matrix->m[8] = e8;
    matrix->m[9] = e9;
    matrix->m[10] = e10;
    matrix->m[11] = e11;
    matrix->m[12] = e12;
    matrix->m[13] = e13;
    matrix->m[14] = e14;
    matrix->m[15] = e15;
    matrix->flags = 1;
  }
  return matrix;
}

/* ==== 0x0102C620  (file offset 0x2C620)  swv_Vec4Equal =============================================== */
/* GUESS: name. Tests two four-float vectors for equality as floats (swv_fcmp_a, common.h's FLOAT_EQ): word
   3 first, then words 0, 1 and 2, 0 at the first difference, 1 when all four are equal. Floats, not bits
   (unlike swv_Matrix4Equal): +0.0 equals -0.0 and a NaN equals nothing, so a vector holding a NaN always
   counts as changed. Its only caller is swvTransformable_SetOrientationQuaternion, the orientation setter
   (JSR-184 1.1, Transformable.setOrientation, the quaternion from swvQuaternion_SetAngleAxis), which does
   nothing when the new quaternion equals the transform's (+0x20, +0x18). Two arguments (Ghidra's others
   are not read; the caller's second had been dropped). Evidence: 0x0102c620 - 0x0102c66c (`ldr r1, [r1,
   #0xc]` / `ldr r0, [r0, #0xc]` / `bl 0x0103f428`, `bleq 0x0103f428` at #0 and #4, `bne`, the last at #8,
   `moveq r0, #1`, `mov r0, #0`). Verified against the binary under emulation (unicorn, swv_fcmp_a stubbed
   with its flags): 1,500 cases the same. */
int32 vec4Equal(const float *vector, const float *other)
{
  if ((vector[3] == other[3]) &&
      (vector[0] == other[0]) &&
      (vector[1] == other[1]) &&
      (vector[2] == other[2]))
    return 1;
  return 0;
}

/* ==== 0x0102C670  (file offset 0x2C670)  swv_Matrix4Equal ============================================ */
/* GUESS: name. Tests two engine float matrices (0x44 bytes: 16 float bits and the classification word,
   swv_types.h) for equality, bit by bit: the classification words (+0x40) first, then the 16 words in
   order, 0 at the first difference, 1 when all match. Bits, not floats: +0.0 and -0.0 differ, a NaN equals
   itself; what the callers want is "the same matrix as last time". Callers: swvVertexStage_SetEyeTransform
   and swvVertexStage_SetClipTransform, two caches that skip their work when the object (+4), three
   position floats (within about 1.5e-5, as swv_Matrix4Classify's "near"), +0xf4 and the matrix (+8) are
   unchanged, and otherwise store them (the matrix with swv_Matrix4Assign). Evidence: 0x0102c670 -
   0x0102c6b0 (`ldr r2, [r0, #0x40]` / `ldr r3, [r1, #0x40]` / `cmp` / `movne r0, #0` / `bxne lr`, `add r2,
   r0, #0x40`, `ldr r3, [r0], #4` / `ldr ip, [r1], #4` / `cmp` / `movne r0, #0` / `bxne lr` while r0 is
   below r2, `mov r0, #1`). */
int32 matrix4Equal(const uint32 *matrix, const uint32 *other)
{
  const uint32 *word = matrix;

  if (matrix[0x10] != other[0x10])
    return 0;
  while (word < matrix + 0x10) {
    if (*word != *other)
      return 0;
    word++;
    other++;
  }
  return 1;
}

/* ==== 0x0102C6B4  (file offset 0x2C6B4)  swv_Vec3Cross =============================================== */
/* GUESS: name. The cross product of two three-float vectors: destination = left x right, x = left.y *
   right.z - left.z * right.y and so on round, each component as swv_fadd(swv_fmul(right[j], -left[k]),
   swv_fmul(right[k], left[j])), the minus a sign-bit flip of left's word rather than a subtraction. All
   three are computed before any is stored (z, y, x), so destination may be left or right. Callers:
   swvNode_AlignOne, the Node alignment with both axes (y made perpendicular to z, z first: JSR-184 1.1,
   Node.align), swvMesh_Pick (a triangle's normal from two edges) and swv_RayTriangleIntersect (the ray /
   triangle test). Ghidra had given it a phantom fourth parameter. Evidence: 0x0102c6b4 - 0x0102c75c (`ldr
   r7, [r1, #4]` / `ldr r8, [r2, #8]` / `bl 0x0103f604`, `eor r1, sb, #0x80000000` / `bl 0x0103f604` / `bl
   0x0103eee8`, three times, `str r0, [r4, #8]` / `str r8, [r4, #4]` / `str fp, [r4]`). */
void vec3Cross(Vec3 *destination, const Vec3 *left, const Vec3 *right)
{
  float x;
  float y;
  float z;

  x = (right->z * left->y);
  x = ((right->y * -left->z) + x);
  y = (right->x * left->z);
  y = ((right->z * -left->x) + y);
  z = (right->y * left->x);
  z = ((right->x * -left->y) + z);
  destination->z = z;
  destination->y = y;
  destination->x = x;
}

/* ==== 0x0102C760  (file offset 0x2C760)  swv_Vec3Subtract ============================================ */
/* GUESS: name. Subtracts two three-float vectors: destination = left - right, component by component with
   swv_frsb (reverse subtract: swv_frsb(right[i], left[i]) is left[i] - right[i]), x first. The three
   results are stored only after the last subtraction, so destination may be left or right. Callers (12
   calls): swvPicker_SegmentHitsBox, swvMesh_Pick (7: edges and offsets of the picked triangle; one call
   had lost its third argument, param_2 + 0x18), swvSprite3D_Pick (2) and swv_RayTriangleIntersect (2: the
   ray / triangle test's two edges from the first corner). Evidence: 0x0102c760 - 0x0102c7a4 (`ldr r1,
   [r5]` / `ldr r0, [r6]` / `bl 0x0103f030`, the same at #4 and #8, `stm r4, {r7, r8}` / `str r0, [r4,
   #8]`). */
void vec3Subtract(Vec3 *destination, const Vec3 *left, const Vec3 *right)
{
  float x = (left->x - right->x);
  float y = (left->y - right->y);
  float z = (left->z - right->z);

  destination->x = x;
  destination->y = y;
  destination->z = z;
}

/* ==== 0x0102C7A8  (file offset 0x2C7A8)  swv_Vec3Negate ============================================== */
/* GUESS: name. Negates a three-float vector: destination = -source, each word's sign bit flipped (`eor
   #0x80000000`), no soft-float call, so 0 gives -0, a NaN keeps its payload and nothing rounds. All three
   words are read before any is stored, so destination may be source. r0 is left the last word stored (-z),
   which none of the 4 call sites reads, hence void. Callers: swvNode_AlignOne, the Node alignment (twice:
   the node's translation, +0x20, negated and made a matrix by swv_Matrix4ConstructTranslation, the move to
   the spec's frame A, JSR-184 1.1, Node.align), swvMesh_Pick and swv_RayTriangleIntersect (the ray /
   triangle test: the first corner negated, the vector from it to the ray's origin at 0). The float twin of
   the fixed-point swv_Vec3* helpers. Evidence: 0x0102c7a8 - 0x0102c7d0 (`ldr r0, [r1]` / `eor r6, r0,
   #0x80000000`, the same at #4 into r7 and at #8 into r0, `stm r4, {r6, r7}` / `str r0, [r4, #8]`). */
void vec3Negate(Vec3 *destination, const Vec3 *source)
{
  float x = -source->x;
  float y = -source->y;
  float z = -source->z;

  destination->x = x;
  destination->y = y;
  destination->z = z;
}

/* ==== 0x0102C7D4  (file offset 0x2C7D4)  swv_Vec3Dot ================================================= */
/* GUESS: name. The dot product of two three-float vectors, as float bits: (left.x * right.x + left.y *
   right.y) + left.z * right.z, with swv_fmul(right[i], left[i]) and swv_fadd(product, sum). The last
   addition is a tail jump into swv_fadd (0x0102c81c `b 0x0103eee8`), which Ghidra had inlined, soft-float
   body and all, and given two phantom parameters. Callers: swv_RayTriangleIntersect only (4 calls, the ray
   / triangle test: the determinant and the u, v, t numerators). Evidence: 0x0102c7d4 - 0x0102c81c (`ldr
   r1, [r0]` / `ldr r0, [r5]` / `bl 0x0103f604`, the same at #4 then `bl 0x0103eee8`, at #8, `pop {r4, r5,
   r6, lr}` / `b 0x0103eee8`). */
float vec3Dot(const Vec3 *left, const Vec3 *right)
{
  float sum = (right->x * left->x);

  sum = ((right->y * left->y) + sum);
  return ((right->z * left->z) + sum);
}

/* ==== 0x0102C820  (file offset 0x2C820)  swv_Vec3ScaleFloat ========================================== */
/* GUESS: name. Scales a three-float vector: destination = source * factor, component by component with
   swv_fmul(source[i], factor), x first; the three products are stored only after the last, so destination
   may be source. r0 is left the last product (z), which none of the 9 call sites reads, hence void. The
   float twin of the fixed-point swv_Vec3Scale. Callers: swvVertexArray_ScaledMax and
   swvVertexArray_ScaledMin (once each), swvPicker_SegmentHitsBox (3) and swvMesh_Pick (4: a difference
   from swv_Vec3Subtract scaled, then passed to swv_Vec3Add). Evidence: 0x0102c820 - 0x0102c864 (`ldr r0,
   [r1]` / `mov r1, r2` / `bl 0x0103f604`, the same at #4 and #8, `stm r5, {r7, r8}` / `str r0, [r5, #8]`).
   */
void vec3ScaleFloat(Vec3 *destination, const Vec3 *source, float factor)
{
  float x = (source->x * factor);
  float y = (source->y * factor);
  float z = (source->z * factor);

  destination->x = x;
  destination->y = y;
  destination->z = z;
}

/* ==== 0x0102C868  (file offset 0x2C868)  swv_Vec3DotFixed ============================================ */
/* GUESS: name. The dot product of two 16.16 fixed-point vectors (three int32): the three products signed
   32 x 32 -> 64 (`smull`, MULTIPLY_SIGNED_WORDS) summed in 64 bits (`adds` / `adc`, ADD_WORDS; no overflow
   test), the sum shifted right 16, arithmetic, and all 64 bits returned (r0:r1, as swv_FixedSqrt); every
   caller reads the low word only. The fixed-point twin of swv_Vec3Dot. Callers, the light terms (the
   lighting equation is OpenGL 1.3's, section 2.13.1: JSR-184 1.1, Material): swvLight_SpecularTerm (the
   specular term), swvLight_OmniTerm (OMNI), swvLight_DirectionalTerm (DIRECTIONAL: the normal and the
   light's direction, +0x1c, below 0 when the vertex is lit) and swvLight_SpotTerm (SPOT, twice: the normal
   and the light vector, then the light vector and the spot direction, the cone's cosine); the normal
   negated first when the light's +0x80 is set. Evidence: 0x0102c868 - 0x0102c8b8 (`smull r2, r1, r0, r1`,
   `smull ip, r1, r0, r1` / `adds r2, ip, r2` / `adc r3, r1, r3`, the same for #8, `lsr r0, r0, #0x10` /
   `orr r0, r0, r1, lsl #16`, `asr r1, r1, #0x10`). */
int64 vec3DotFixed(const Vec3 *left, const Vec3 *right)
{
  int64 sum;
  int64 product;
  int64 result;

  sum = (int64)(int32)Math::floatBits((right->x)) * (int32)Math::floatBits((left->x));
  product = (int64)(int32)Math::floatBits((right->y)) * (int32)Math::floatBits((left->y));
  sum = product + sum;
  product = (int64)(int32)Math::floatBits((right->z)) * (int32)Math::floatBits((left->z));
  sum = product + sum;
  result = sum >> 16;
  return result;
}

/* ==== 0x0102C8BC  (file offset 0x2C8BC)  swv_Matrix4TransformPoint =================================== */
/* GUESS: name. Transforms the point (three floats, w taken as 1.0) by the float 4x4 matrix (column-major,
   as in swv_Matrix4TransformVector4) by the shortest path its classification (+0x40, swv_Matrix4Classify)
   allows, ignoring the projective row: 0x13 (translation only) point + matrix[12 .. 14] (swv_fadd); 0xf (a
   scale) point[i] * matrix[i * 5] (swv_fmul); 0x20 or 0x3f (the identity) the point as it is; 7 (no
   translation) the 3x3 part, row i matrix[i] * point[0] + matrix[4 + i] * point[1] + matrix[8 + i] *
   point[2]; anything else (1, 3, ...) that plus matrix[12 + i]. The result goes to a local first, so
   result may be point. Callers: swvPicker_TransformSegment (the pick ray's two points),
   swvRenderer_BindCamera (the camera's position: the view matrix times the origin),
   swvSkinnedMesh_SkinnedBuffer, swvSprite3D_Pick (picking, twice) and swvRenderer_DrawSprite3D (the
   renderer's engine vtable +0x30, three calls). Returns nothing (r0 the result's z). Evidence: 0x0102c8bc
   - 0x0102cb50 (`ldr r0, [r1, #0x40]`, `cmp r0, #0x13` / `beq` / `bgt`, `cmp r0, #3`, `cmp r0, #7`, `cmp
   r0, #0xf`, `cmp r0, #0x20` / `cmpne r0, #0x3f`, each case into sp .. sp + 8, then `str r0, [r6]` ..
   `[r6, #8]`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the
   same. */
void matrix4TransformPoint(Vec3 *result, const Matrix4 *matrix, const Vec3 *point)
{
  float transformed[3];
  float sum;
  int32 i;

  for (i = 0; i < 3; i++)
    transformed[i] = 0;
  if (matrix->flags == 0x13) {
    for (i = 0; i < 3; i++)
      transformed[i] = ((&point->x)[i] + matrix->m[12 + i]);
  }
  else if (matrix->flags == 0xf) {
    for (i = 0; i < 3; i++)
      transformed[i] = ((&point->x)[i] * matrix->m[i * 5]);
  }
  else if (matrix->flags == 0x20 || matrix->flags == 0x3f) {
    for (i = 0; i < 3; i++)
      transformed[i] = (&point->x)[i];
  }
  else {
    for (i = 0; i < 3; i++) {
      sum = (point->x * matrix->m[i]);
      sum = ((point->y * matrix->m[4 + i]) + sum);
      sum = ((point->z * matrix->m[8 + i]) + sum);
      if (matrix->flags != 7)
        sum = (sum + matrix->m[12 + i]);
      transformed[i] = sum;
    }
  }
  for (i = 0; i < 3; i++)
    (&result->x)[i] = transformed[i];
}

/* ==== 0x0102CB6C  (file offset 0x2CB6C)  swv_Vec3Differs ============================================= */
/* GUESS: name. Whether the float vectors a and b (three floats each) differ: 1 when any |a[i] - b[i]|
   (swv_frsb, the sign bit cleared) is beyond the epsilon WORD_HEXADECIMAL_377BA882 (about 1.5e-5, as in
   swv_Matrix4Classify), else 0; each test through swv_fcmp_b and `bhi`, so a NaN difference counts as no
   difference; it stops at the first. Its callers are the Transformable setters at 0x01022bfc and
   0x010239a4 (the component +0x20's +0xc and +0, given the new value), which do nothing when it gives 0.
   Ghidra had dropped b at both. Evidence: 0x0102cb6c - 0x0102cbd8 (`ldr r6, [pc, #0x54]` the epsilon at
   0x0102cbdc, `ldr r1, [r4]` / `ldr r0, [r5]` / `bl 0x0103f030`, `bic r0, r0, #0x80000000` / `bl
   0x0103f534` / `bhi`, `movls r0, #0`, `mov r0, #1`). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases, the same. */
int32 vec3Differs(const Vec3 *a, const Vec3 *b)
{
  float epsilon = 1.5e-05f;
  float difference;
  int32 i;

  for (i = 0; i < 3; i++) {
    difference = Math::fabsf(((&a->x)[i] - (&b->x)[i]));
    
    if (difference > epsilon)
      return 1;
  }
  return 0;
}

/* ==== 0x0102CC18  (file offset 0x2CC18)  swv_Vec3Add ================================================= */
/* GUESS: name. Adds two three-float vectors: destination = left + right, component by component with
   swv_fadd, x first, each call given the right component first (swv_fadd(right[i], left[i])). The three
   sums are stored only after the last addition, so destination may be left or right (swvMesh_Pick chains
   them that way). swv_Vec3Subtract's partner; r0 at the end is the last sum, which no caller reads.
   Callers (11 calls): swvVertexArray_ScaledMax (2), swvPicker_SegmentHitsBox (3), swvMesh_Pick (4) and
   swvSprite3D_Pick (2). Evidence: 0x0102cc18 - 0x0102cc5c (`ldr r1, [r1]` / `ldr r0, [r2]` / `bl
   0x0103eee8`, the same at #4 and #8, `stm r4, {r7, r8}` / `str r0, [r4, #8]`). Verified against the
   binary under emulation (unicorn, swv_fadd stubbed): 1,500 cases the same. */
void vec3Add(Vec3 *destination, const Vec3 *left, const Vec3 *right)
{
  float x = (right->x + left->x);
  float y = (right->y + left->y);
  float z = (right->z + left->z);

  destination->x = x;
  destination->y = y;
  destination->z = z;
}

/* ==== 0x0102DF78  (file offset 0x2DF78)  swv_GrowCapacity ============================================ */
/* GUESS: name. The engine arrays' growth rule: the capacity for needed elements when the array has
   capacity. Callers pass the count + 1 when the array is full, before reallocating through its engine
   vtable +4 (the word, halfword and byte arrays' appends, the node, cleanup and bone-set lists).
   capacity itself when needed is not above it (signed); else needed rounded up: 0 - 2 kept, 3 - 4 to 4,
   5 - 8 to 8, 9 - 16 to 16 (an unsigned test, a jump table), above 16 (or negative) the first power of
   two from 32 not below it (signed doubling). GUESS, a latent engine bug: from needed 0x40000001 on the
   doubling overflows (0x80000000, then 0) and never ends; no array gets near it. Engine-internal
   storage: JSR-184 1.1 has nothing on it. Evidence: 0x0102df78 - 0x0102e008 (`cmp r2, r1` / `mov r0,
   r1` / `bxle lr`, `cmp r2, #0x10` / `addls pc, pc, r2, lsl #2` and the 17 branches, `mov r0, #0x20` /
   `cmp r2, r0` / `lslgt r0, r0, #1` / `bgt`). */
int32 growCapacity(int32 needed, int32 capacity)
{
  int32 grown;

  if (needed <= capacity)
    return capacity;
  if ((uint32)needed <= 2)
    return needed;
  if ((uint32)needed <= 4)
    return 4;
  if ((uint32)needed <= 8)
    return 8;
  if ((uint32)needed <= 16)
    return 16;
  grown = 0x20;
  while (needed > grown)
    grown <<= 1;
  return grown;
}

/* ==== 0x0102ED04  (file offset 0x2ED04)  swv_CheckFloat ============================================== */
/* GUESS: name. Checks a float argument (its bits): raises SWVE_BAD_FLOAT (-1001; swv_Throw, which
   does not return) for a denormal (exponent 0, magnitude not 0), an infinity or a NaN (exponent 0xff);
   +-0 and the normal numbers pass. Returns the value unchanged. The BREW slots run it on the floats they
   are given (AnimationController setPosition / setSpeed / setWeight, swvGroup_PickRay's ray, the
   transform setters). Evidence: 0x0102ed04 - 0x0102ed34 (`ands r0, r0, r1` with 0x7f800000, `addne ip,
   r0, #0xc0000000` / `subsne ip, ip, #0x3f800000` / `bne`, `bics r0, r0, #0x80000000` / `mvnne r0,
   #0x3e8` / `blne 0x0102f7e0`, `ldr r0, [sp]`). */
float checkFloat(float value)
{
  uint32 exponent = Math::floatBits(value) & 0x7f800000;

  if ((exponent == 0 || exponent == 0x7f800000) && (Math::fabsf(value)) != 0)
    swv::throwError(SWVE_BAD_FLOAT);
  return value;
}

/* ==== 0x0102ED3C  (file offset 0x2ED3C)  swv_SafeDivide ============================================== */
/* GUESS: name. Signed division that cannot trap: dividend / divisor by the ARM C library's __rt_sdiv
   (swv_rt_sdiv, divisor first; a tail jump at 0x0102ed48, its quotient returned; the remainder it leaves
   in r1 is not read by the callers), and 0x7fffffff (INT_MAX) for a divisor of 0 instead of __rt_div0.
   Ghidra had taken the jump for part of the function and inlined __rt_sdiv's body (its labels at
   0x01000254 on), returning both words. Callers: swv_RasterQuadBlit (twice) and swvRenderer_DrawSprite3D,
   the Sprite3D draw (six times: the screen rectangle's texture coordinates interpolated at the clip edges,
   (x * dt) / dx). Evidence: 0x0102ed3c - 0x0102ed50 (`mov r2, r0` / `movs r0, r1` / `movne r1, r2` / `bne
   0x010001f4`, `mvneq r0, #0x80000000` / `bx lr`). Verified against the binary under emulation (unicorn,
   swv_rt_sdiv stubbed): 1,500 cases the same. */
int32 safeDivide(int32 dividend, int32 divisor)
{
  if (divisor != 0)
    return (int32)(dividend / divisor);
  return 0x7fffffff;
}

/* ==== 0x0102ED54  (file offset 0x2ED54)  swv_SafeDivide64 =============================================
   */
/* GUESS: name. The signed 64-bit quotient a / b (ll_sdiv, a tail jump; the 64-bit form of swv_SafeDivide),
   or for b = 0 the largest int64 0x7FFFFFFF:FFFFFFFF in place of the division by zero. The callers divide
   16.16 fixed-point values, a the dividend shifted left 16 (sign-extended to 64 bits) and b sign-extended,
   and read the low word (the binary's r0): swv_FixedAtan2, swv_FixedAtan, swvRenderer_ClipPlane and
   others. Ghidra had pasted ll_sdiv into it (CreateHandWrittenFunctions.java makes ll_sdiv and marks the
   jump, 0x0102eda0, a tail call) and added arguments at some calls (dropped). Evidence: 0x0102ed54 -
   0x0102eda0 (`add r0, pc, #0x3c` / `ldm r0, {r2, r3}` the zero pair at 0x0102eda4, `cmp r5, r3` / `cmpeq
   r0, r2`, `addeq r1, pc, #0x28` / `ldmeq r1, {r0, r1}` the pair at 0x0102edac (-1, 0x7FFFFFFF), `b
   0x01000030`). Verified against the binary under emulation (unicorn, the three run as they are,
   swv_rt_div0 hooked): 1,000,000 cases, the same; the binary's quotients all exact. */
int64 safeDivide64(uint32 aLow, int32 aHigh, uint32 bLow, int32 bHigh)
{
  if ((uint32)bHigh == ZERO_DOUBLE_HIGH_WORD && bLow == ZERO_DOUBLE_LOW_WORD)
    return 0x7fffffffffffffffLL;
  return ((long long)Math::fromHalves(aHigh, aLow) / (long long)Math::fromHalves(bHigh, bLow));
}

/* ==== 0x0102EDC0  (file offset 0x2EDC0)  swv_FixedAtan2 ============================================== */
/* GUESS: name. The 16.16 fixed-point atan2(y, x), in radians (-pi .. pi): 0 for y = x = 0; +-pi/2
   (0x1921f, the sign of y) when |x| 2^15 < |y| (|y| / |x| beyond 16.16's range; |x| = 0 included); 0 when
   |y| 2^15 < |x| (the quotient below 2^-16: x's sign still applied below); otherwise swv_FixedAtan of the
   16.16 quotient y / x (y shifted left 16 as a 64-bit value, swv_SafeDivide64's divide, its low word);
   then, for x <= 0, pi (0x3243f) added (y >= 0) or taken off (y < 0). The two comparisons are 64-bit
   signed (subs / sbcs), written on the words. Only r0 / r1 are read: Ghidra had added two arguments (r2,
   r3) and passed the fourth on to swv_SafeDivide64. Callers: swv_QuaternionLog, the quaternion slerp
   (swv_QuaternionSlerp) and swv_QuaternionToAngleAxis (twice the angle of a quaternion: GUESS,
   getOrientation's), each with float arguments rounded to 16.16, and swvProceduralImage_Generate (on 16.16
   values; the result times 10430, 0x28be: 65536 / (2 pi), the angle as a 16.16 fraction of a turn).
   Evidence: 0x0102edc0 - 0x0102ee7c (`orrs r0, r1, r0` / `moveq r0, #0` / `popeq`, `movge` / `rsblt`
   twice, `lsl r0, r6, #0xf` / `subs` / `sbcs` / `bge`, `ldrge` / `ldrlt` of 0x0102ee80 / 0x0102ee84, the
   second `subs` / `sbcs` / `movlt r0, #0`, `lsl r0, r4, #0x10` / `bl 0x0102ed54` / `bl 0x0102ee88`, `cmp
   r5, #0` / `popgt`, `addge` / `sublt` 0x3243f). Verified against the binary under emulation (unicorn,
   callees stubbed): 4,000 cases with the others of its round, the same. */
int32 fixedAtan2(int32 y, int32 x)
{
  int32 angle;
  uint32 absY;
  uint32 absX;

  if ((x | y) == 0)
    return 0;
  absY = (uint32)(y >= 0 ? y : -y);
  absX = (uint32)(x >= 0 ? x : -x);
  if ((int32)absX >> 17 < (int32)absY >> 31 ||
      ((int32)absX >> 17 == (int32)absY >> 31 && absX << 15 < absY)) {
    if (y >= 0)
      return 0x0001921f;
    return (int32)0xfffe6de1;
  }
  if ((int32)absY >> 17 < (int32)absX >> 31 ||
      ((int32)absY >> 17 == (int32)absX >> 31 && absY << 15 < absX))
    angle = 0;
  else
    angle = swv::fixedAtan((int32)(uint32)swv::safeDivide64((uint32)y << 16, (int32)((uint32)(y >> 31) << 16 | (uint32)y >> 16), (uint32)x, x >> 31));
  if (x > 0)
    return angle;
  if (y >= 0)
    return angle + 0x3243f;
  return angle - 0x3243f;
}

/* ==== 0x0102EE88  (file offset 0x2EE88)  swv_FixedAtan =============================================== */
/* GUESS: name (the method is certain). The 16.16 fixed-point arctangent atan(x), in radians: W. J. Cody
   and W. Waite's ATAN (Software Manual for the Elementary Functions, 1980) in fixed point. The sign is
   taken off (a negative x gives -atan(|x|)); f = |x| > 1.0 is replaced by 1 / f (swv_ReciprocalShifted
   with shift 0x20; N = 2), then f > 2 - sqrt(3) (0x4498) by (sqrt(3) f - 1) / (f + sqrt(3)) (N + 1;
   sqrt(3) f as f * 0xbb68 >> 16 plus f, the divide swv_SafeDivide64's 64-bit one); then, with g = f f,
   result = f + f g P(g) / Q(g), P and Q Cody and Waite's p0 .. p3 and q0 .. q3 (ATAN_P_TABLE,
   ATAN_Q_TABLE, Horner's rule from the top coefficient; Q's leading 1.0 the table's last word), negated
   when N > 1, plus ATAN_OFFSET_TABLE[N] (0, pi/6, pi/2, pi/3). Each product is the 64-bit signed product
   shifted right 16 (smull), its low word. The 64-bit divisions are of a numerator shifted left 16, whose
   result swv_SafeDivide64 returns in r0 (its high word not read). Called only by swv_FixedAtan2. Evidence:
   0x0102ee88 - 0x0102f068 (`lsrs r7, r0, #0x1f` / `rsbne r4, r4, #0`, `cmp r4, #0x10000` / `mov r1, #0x20`
   / `bl 0x0102f468` / `mov r6, #2`, `subs ip, r4, #0x4400` / `subsge ip, ip, #0x98` / `ble`, `add r0, r4,
   #0x1bb68`, the `umull` / `mla` by the 64-bit 0xbb68 at 0x0102f06c, `sub r0, r0, #0x10000`, `bl
   0x0102ed54`, the `smull` chains through 0x010409e0 (+0x10 down to +0) and 0x010409d0 (+0xc down to +0),
   `bl 0x0102ed54` / `add r0, r0, r4`, `cmp r6, #1` / `rsbgt`, `ldr r1, [r1, r6, lsl #2]` from 0x010409f4,
   `cmp r7, #0` / `rsbne`). Verified against the binary under emulation (unicorn, callees stubbed): 4,000
   cases with the others of its round, the same. */
int32 fixedAtan(int32 x)
{
  int32 negative = (int32)((uint32)x >> 31);
  int32 f = x;
  int32 n;
  int32 g;
  int32 p;
  int32 q;
  int32 i;
  int32 sum;
  int64 product;

  if (negative != 0)
    f = -f;
  if (f > 0x10000) {
    f = swv::reciprocalShifted(f, 0x20);
    n = 2;
  }
  else
    n = 0;
  if (f > 0x4498) {
    product = (int64)(int32)(f) * (int32)(47976);
    n++;
    sum = (int32)(product >> 16) + f - 0x10000;
    f = (int32)(uint32)swv::safeDivide64((uint32)sum << 16, (int32)((uint32)(sum >> 31) << 16 | (uint32)sum >> 16), (uint32)(f + 0x1bb68), (f + 0x1bb68) >> 31);
  }
  product = (int64)(int32)(f) * (int32)(f);
  g = (int32)(product >> 16);
  q = ATAN_Q_TABLE[4];
  for (i = 3; i >= 0; i--) {
    product = (int64)(int32)(g) * (int32)(q);
    q = (int32)(product >> 16) + ATAN_Q_TABLE[i];
  }
  p = ATAN_P_TABLE[3];
  for (i = 2; i >= 0; i--) {
    product = (int64)(int32)(g) * (int32)(p);
    p = (int32)(product >> 16) + ATAN_P_TABLE[i];
  }
  product = (int64)(int32)(p) * (int32)(g);
  p = (int32)(product >> 16);
  product = (int64)(int32)(p) * (int32)(f);
  p = (int32)(product >> 16);
  sum = (int32)(uint32)swv::safeDivide64((uint32)p << 16, (int32)((uint32)(p >> 31) << 16 | (uint32)p >> 16), (uint32)q, q >> 31) + f;
  if (n > 1)
    sum = -sum;
  sum = ATAN_OFFSET_TABLE[n] + sum;
  if (negative != 0)
    sum = -sum;
  return sum;
}

/* ==== 0x0102F080  (file offset 0x2F080)  swv_FixedReciprocal ========================================= */
/* GUESS: name. The 16.16 fixed-point reciprocal 1 / x: a tail jump to swv_ReciprocalShifted with shift
   0x20, so about 2^32 / value (Ghidra had shown that body here). A quirk: value 0 gives the table's
   0x7fffffff shifted left 2, 0xfffffffc (-4); callers clamp or skip 0. Used for the projection's 1 / w,
   the light attenuation factor and the texture-setup scales. Engine-internal fixed point: JSR-184 1.1
   has nothing on it. Evidence: 0x0102f080 - 0x0102f084 (`mov r1, #0x20` / `b 0x0102f468`). */
int32 fixedReciprocal(int32 value)
{
  /* a tail jump */
  return swv::reciprocalShifted(value, 0x20);
}

/* ==== 0x0102F088  (file offset 0x2F088)  swv_FixedInvSqrt ============================================ */
/* GUESS: name. The inverse square root of the unsigned 16.16 fixed-point value (1 / sqrt(x), in 16.16):
   0x7fffffff for 0, 0x1000000 (256.0) for 1 and 0xb504f3 (256 / sqrt(2)) for 2, the smallest values;
   otherwise the value is normalised (shifted left 16, 8, 4, 2 bits while small, the shift counted), a
   first estimate made from it (0xa0000000 less the normalised value, times 1.5, when it is below
   0x40000000, less half of it otherwise, shifted right by 22 less half the shift), then two Newton-Raphson
   steps y = y * (3 - x * y * y) / 2 (0x30000 is 3.0), each product a signed 32 x 32 (`smull`) taken back
   to 16.16 (FIXED_PRODUCT); the first estimate picks the order of the x * y * y products once, for both
   steps (y * x first below 0x199a, 0.1, else y * y: `subs ip, r4, #0x1900` / `subsge ip, ip, #0x9a`). The
   binary writes the two steps out; they are a loop here. Returns the last product shifted right 16
   (arithmetic), all 64 bits (r0:r1; the small values with r1 0; its callers, swv_FixedSqrt and
   swv_Vec3Normalize, read the low word). Evidence: 0x0102f088 - 0x0102f238 (`mov r1, #0`, `cmp r0, #2` /
   `bhi`, `mvneq r0, #0x80000000`, `moveq r0, #0x1000000` / `ldrne r0, [pc, #0x184]`, the four `cmp` /
   `lsllo` / `addlo`, `cmp r0, #0x40000000` / `rsb r0, r0, #0xa0000000` / `sub r1, r2, r1, asr #1` / `lsr
   r0, r0, r1` / `add r4, r0, r0, lsr #1`, `bge 0x0102f1b0`, each step three `smull` / `lsr #0x10` / `orr
   lsl #16` with `rsb r0, r0, #0x30000` / `asr r0, r0, #1`, the last `asr r1, r1, #0x10`). Verified against
   the binary under emulation (unicorn): 20,015 values (the edge values and random ones of every bit
   length), r0 and r1 the same. */
int64 fixedInvSqrt(uint32 value)
{
  int64 result;
  int64 product;
  uint32 normal = value;
  int32 shift = 0;
  int32 estimate;
  int32 term;
  int32 squareFirst;
  int32 i;

  result = ((uint64)(0) << 32) | (uint32)result;
  if (value <= 2) {
    result = (result & ~(uint64)0xffffffff) | (uint32)(value == 0 ? 0x7fffffff : value == 1 ? 0x1000000 : 0x00b504f3);
    return result;
  }
  if (normal < 0x8000) {
    normal <<= 16;
    shift = 16;
  }
  if (normal < 0x800000) {
    normal <<= 8;
    shift += 8;
  }
  if (normal < 0x8000000) {
    normal <<= 4;
    shift += 4;
  }
  if (normal < 0x20000000) {
    normal <<= 2;
    shift += 2;
  }
  if (normal < 0x40000000) {
    estimate = (int32)((0xa0000000 - normal) >> (22 - (shift >> 1)));
    estimate += (uint32)estimate >> 1;
  }
  else
    estimate = (int32)((0xa0000000 - (normal >> 1)) >> (22 - (shift >> 1)));
  squareFirst = estimate >= 0x199a;
  for (i = 0; i < 2; i++) {
    if (squareFirst) {
      product = (int64)(int32)(estimate) * (int32)(estimate);
      term = (int32)(product >> 16);
      product = (int64)(int32)((int32)value) * (int32)(term);
    }
    else {
      product = (int64)(int32)(estimate) * (int32)((int32)value);
      term = (int32)(product >> 16);
      product = (int64)(int32)(estimate) * (int32)(term);
    }
    term = SHIFT_RIGHT_SIGNED(0x30000 - (uint32)(int32)(product >> 16), 1);
    product = (int64)(int32)(term) * (int32)(estimate);
    estimate = (int32)(product >> 16);
  }
  result = (result & ~(uint64)0xffffffff) | (uint32)((uint32)estimate);
  result = ((uint64)(SHIFT_RIGHT_SIGNED((uint32)(product >> 32), 16)) << 32) | (uint32)result;
  return result;
}

/* ==== 0x0102F240  (file offset 0x2F240)  swv_FixedSqrt =============================================== */
/* GUESS: name. The square root of the 16.16 fixed-point value value: value times its inverse square root
   (swv_FixedInvSqrt), the 64-bit product shifted right 16 (arithmetic), all 64 bits returned (r0:r1; the
   callers read the low word). Ghidra had read r1 as a second, high argument word (the callers pass a sum
   of squares that way; swv_FixedInvSqrt sets r1 before it is read). Called by the OMNI and SPOT light
   terms (swvLight_OmniTerm, swvLight_SpotTerm, the distance d after swv_Vec3ScaleDown),
   swvProceduralImage_Generate (twice). Evidence: 0x0102f240 - 0x0102f260 (`mov r4, r0` / `bl 0x0102f088`,
   `smull ip, r1, r0, r4`, `lsr r0, ip, #0x10` / `orr r0, r0, r1, lsl #16`, `asr r1, r1, #0x10`). */
int64 fixedSqrt(int32 value)
{
  int32 inverse = (int32)(uint32)swv::fixedInvSqrt((uint32)value);
  int64 product;
  int64 result;

  product = (int64)(int32)(inverse) * (int32)(value);
  result = product >> 16;
  return result;
}

/* ==== 0x0102F3E4  (file offset 0x2F3E4)  swv_InvSqrt ================================================= */
/* GUESS: name. 1 / sqrt(x) for float bits, the fast inverse square root (the bit trick known from Quake
   III Arena's Q_rsqrt, here with the magic 0x5F374800, WORD_HEXADECIMAL_5F374800, instead of 0x5F3759DF):
   the first guess y = magic - (x >> 1) (an arithmetic shift of the bits), then two Newton steps y = (3 - x
   y y) / 2 y (swv_fmul, swv_frsb with FLOAT_3, swv_fmul by 0.5), the last multiply a tail jump. Ghidra had
   pasted swv_fmul's code here and read a work register as a fourth argument. Callers:
   swv_QuaternionNormalize, swv_Vec3NormalizeFloat and swv_QuaternionFromMatrix. Evidence:
   0x0102f3e4 - 0x0102f458 (`ldr r0, [pc, #0x68]` (the literal 0x0102f45c) / `sub r4, r0, r5, asr #1`, the
   two `bl 0x0103f604` / `bl 0x0103f604` / `bl 0x0103f030` (3.0, the literal 0x0102f460) / `mov r7,
   #0x3f000000` / `bl 0x0103f604` / `bl 0x0103f604`, `b 0x0103f604`). Verified against the binary under
   emulation (unicorn, callees stubbed): 2,000 cases with the others of its round, the same. */
float invSqrt(float x)
{
  float y = Math::floatFromBits(0x5f374800 - (uint32)((int32)Math::floatBits(x) >> 1));

  y = (((3.0f - ((x * y) * y)) * 0.5f) * y);
  return (((3.0f - ((x * y) * y)) * 0.5f) * y);
}

/* ==== 0x0102F468  (file offset 0x2F468)  swv_ReciprocalShifted ======================================= */
/* GUESS: name. The engine's table-driven reciprocal: about 2^shift / value, signed (shift 0x20 gives
   the 16.16 reciprocal, 0x1e 2^30 / x; the rasteriser also uses 0x14, 0x28 and 0x2e). The table at
   0x01040194 holds 513 words, [0] 0x7fffffff and [i] floor(2^30 / i). |value| up to 0x200 reads the
   table directly; a larger one is shifted down into 256 .. 511 (by 4 while at least 0x1000, then by 1
   while at least 0x200), shift lowered to match, and the two neighbouring entries interpolated by the 8
   bits shifted out. The entry is then shifted by shift - 30 (left or right) and the sign put back.
   INT_MIN stays negative and reads [0] (the index wraps). Shifts of 32 or more follow ARM rules (C
   leaves them undefined); no caller reaches them. Engine-internal fixed point: JSR-184 1.1 has nothing
   on it. Evidence: 0x0102f468 - 0x0102f508 (`cmp r0, #0x200` / `ldrle r0, [lr, r0, lsl #2]`, the two
   `asr` loops, `mul` / `add r0, r3, r0, asr #8`, `sub r1, r1, #0x1e`, `rsbne r0, r0, #0`). */
int32 reciprocalShifted(int32 value, int32 shift)
{
  const int32 *table = RECIPROCAL_TABLE;
  int32 negative, result, fraction;

  negative = value < 0;
  if (negative)
    value = -value;
  if (value <= 0x200)
    result = table[value];
  else {
    fraction = value << 8;
    while (value >= 0x1000) {
      value >>= 4;
      shift -= 4;
      fraction >>= 4;
    }
    while (value >= 0x200) {
      value >>= 1;
      shift -= 1;
      fraction >>= 1;
    }
    result = table[value] + (((fraction & 0xff) * (table[value + 1] - table[value])) >> 8);
  }
  shift -= 30;
  if (shift < 0)
    result >>= -shift;
  else if (shift > 0)
    result = (int32)((uint32)result << shift);
  if (negative)
    result = -result;
  return result;
}

/* ==== 0x01038644  (file offset 0x38644)  swv_RoundToInt32Clamped ===================================== */
/* GUESS: name. Rounds the float value to the nearest integer, halves away from 0 (swv_fadd of 0.5 to its
   magnitude, swv_ffix; a negative value negated first and the result negated back), saturating at -2^31
   (value at most -2147483648.0, swv_fcmp_c) and 2^31 - 1 (value at least 2147483648.0, swv_fcmp_b), a NaN
   going on to the positive rounding (by the compares' flags), then clamps it to minimum .. maximum
   (minimum when not above it, else maximum when not below it). Callers: swvGraphics3D_ClearValue (the
   Background's crop rectangle), swvBackground_SetCropValue (its x, y and size) and the Sprite3D crop code.
   Evidence: 0x01038644 - 0x010386c8 (`mov r1, #0xcf000000` / `bl 0x0103f59c` / `movls r0, #0x80000000`,
   `mov r1, #0x4f000000` / `bl 0x0103f534` / `mvnhs r0, #0x80000000`, `mov r1, #0` / `bl 0x0103f59c` /
   `bhs`, `eor r0, r4, #0x80000000` / `bl 0x0103eee8` / `bl 0x0103f490` / `rsb r0, r0, #0`, `cmp r0, r5` /
   `movle r0, r5`, `cmp r0, r6` / `movge r0, r6`). Verified against the binary under emulation (unicorn,
   callees stubbed): 3,000 cases, the same. */
int32 roundToInt32Clamped(float value, int32 minimum, int32 maximum)
{
  int32 result;

  if ((value <= (-2.1474836e+09f)))
    result = (int32)0x80000000;
  else if ((value >= (2.1474836e+09f)))
    result = 0x7fffffff;
  else if (!(value < 0))
    result = static_cast<int32>((value + 0.5f));
  else
    result = -static_cast<int32>((-value + 0.5f));
  if (result <= minimum)
    return minimum;
  if (result >= maximum)
    return maximum;
  return result;
}

/* ==== 0x0103906C  (file offset 0x3906C)  swv_CountLeadingZeros ======================================= */
/* GUESS: name. The leading zero bits of a 32-bit value, in software (the ARM `clz` is not used; the
   generic nibble-table method): n = 32; value >= 0x10000: n = 16, value >>= 16; >= 0x100: n -= 8, >>=
   8; >= 0x10: n -= 4, >>= 4; then n - the bit length of the last nibble (the 16-word table at
   0x010427e8: 0, 1, 2, 2, 3, 3, 3, 3, 4 ...). So 0 gives 32, 1 gives 31, 0x7fffffff 1. The compares and
   shifts are signed: a negative value is never shifted and indexes before the table (the callers pass
   magnitudes, so only 0x80000000 could). swvRenderer_DrawSubmesh uses it four times to shift a triangle's
   coordinates down (by 18 - the result, at least 0) before its 32-bit cross products. Evidence:
   0x0103906c - 0x010390a4 (`cmp r0, #0x10000` / `movge r1, #0x10` / `asrge r0, r0, #0x10`, `cmp r0,
   #0x100` / `subge r1, r1, #8`, `cmp r0, #0x10` / `subge r1, r1, #4`, `ldr r0, [r2, r0, lsl #2]` / `sub
   r0, r1, r0`). */
int32 countLeadingZeros(int32 value)
{
  const int32 *bitLength = BIT_LENGTH_TABLE;
  int32 n = 32;

  if (value >= 0x10000) {
    n = 16;
    value >>= 16;
  }
  if (value >= 0x100) {
    n -= 8;
    value >>= 8;
  }
  if (value >= 0x10) {
    n -= 4;
    value >>= 4;
  }
  return n - bitLength[value];
}

/* ==== 0x010390AC  (file offset 0x390AC)  swv_FixedPower ============================================== */
/* GUESS: name. An approximation of x^n in 16.16 fixed point, x in 0 .. 1.0 (a cosine) and n the exponent:
   the lighting's specular power (swvLight_SpecularTerm, its +0x14; GUESS: the shininess, JSR-184 1.1,
   Material.setShininess) and spot power (swvLight_SpotTerm, its +0x58; GUESS: the spot exponent, JSR-184
   1.1, Light.setSpotExponent). x = 0 gives 1.0 when n is 0, else 0. For n up to 0.5 the rational form (x n
   + x) / (x + n); from 1.5 the polynomial form x g^2, g = 1 + (x - 1) n / 4 (0 when g is not positive, or
   when x n is at most n - 4); between them the two blended linearly, (1.5 - n) times the rational plus (n
   - 0.5) times the polynomial. Products by smull (bits 16..47), the division by swv_SafeDivide64 (dividend
   << 16). Returns r0 (Ghidra read it as uint). Ghidra had dropped the exponent at the spot light's call
   (r1 its +0x58). Evidence: 0x010390ac - 0x0103926c (`movs r5, r0` / `bne`, `moveq r0, #0x10000`, `smull
   r6, r1, r5, r4`, `add r0, r5, r4`, `cmp r4, #0x8000` / `bgt`, `asr r1, r4, #2` / `smull sb, r1, r0, r1`
   with r0 x - 0x10000, `sub fp, r4, #0x8000` / `cmp fp, #0x10000` / `bhs`, `rsb r2, r4, #0x18000`, `sub
   r1, r4, #0x40000` / `cmp r0, r1` / `movle r0, #0`, `add r4, r0, #0x10000` / `cmp r4, #0` / `movle r0,
   #0`, two `bl 0x0102ed54`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000
   cases, the same. */
int32 fixedPower(int32 x, int32 n)
{
  int64 product;
  int32 xn;
  int32 sum;
  int32 g;
  int32 q;
  int32 rational;
  int32 polynomial;

  if (x == 0)
    return n == 0 ? 0x10000 : 0;
  product = (int64)(int32)(x) * (int32)(n);
  xn = (int32)(product >> 16);
  sum = x + n;
  if (n <= 0x8000) {
    q = xn + x;
    return (int32)(uint32)swv::safeDivide64((uint32)q << 16, (int32)((uint32)(q >> 31) << 16 | (uint32)q >> 16), (uint32)sum, sum >> 31);
  }
  product = (int64)(int32)(x - 0x10000) * (int32)(n >> 2);
  g = (int32)(product >> 16) + 0x10000;
  if ((uint32)(n - 0x8000) < 0x10000) {
    q = xn + x;
    rational = (int32)(uint32)swv::safeDivide64((uint32)q << 16, (int32)((uint32)(q >> 31) << 16 | (uint32)q >> 16), (uint32)sum, sum >> 31);
    product = (int64)(int32)(0x18000 - n) * (int32)(rational);
    rational = (int32)(product >> 16);
    if (g <= 0)
      polynomial = 0;
    else {
      product = (int64)(int32)(g) * (int32)(x);
      polynomial = (int32)(product >> 16);
      product = (int64)(int32)(g) * (int32)(polynomial);
      polynomial = (int32)(product >> 16);
    }
    product = (int64)(int32)(n - 0x8000) * (int32)(polynomial);
    return rational + (int32)(product >> 16);
  }
  if (xn <= n - 0x40000 || g <= 0)
    return 0;
  product = (int64)(int32)(g) * (int32)(x);
  polynomial = (int32)(product >> 16);
  product = (int64)(int32)(g) * (int32)(polynomial);
  return (int32)(product >> 16);
}

/* ==== 0x01039270  (file offset 0x39270)  swv_Abs ===================================================== */
/* GUESS: name. The magnitude of a 32-bit integer: value for value > 0, else -value (so 0x80000000 stays
   itself). Used for the crop size limits of swvSprite3D_SetCropValue and swvM3G_ReadSprite3D. Evidence:
   0x01039270 - 0x01039278 (`cmp r0, #0` / `rsble r0, r0, #0` / `bx lr`). */
int32 abs(int32 value)
{
  if (value <= 0)
    value = -value;
  return value;
}

}   /* namespace swv */
