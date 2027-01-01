/* math.cpp - free functions */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01000550  (file offset 0x00550)  math_cos ==================================================== */
/* GUESS: name (the routine is certain: the C library's cos, fdlibm's cos). |x| <= pi/4 (the high word up
   to QUARTER_PI_HIGH_WORD): the cosine kernel math_kernel_cos of x and 0.0. +-Inf sets errno to EDOM
   (set_errno) and gives the quiet NaN NAN_DOUBLE_*; a NaN gives x + x. Otherwise rem_pio2 (math_rem_pio2)
   reduces x to y[0] + y[1] and n, and by n mod 4: the cosine kernel (0), minus the sine kernel
   math_kernel_sin (1), minus the cosine kernel (2), the sine kernel (3), of y. The 0 case and |x| <= pi/4
   share the kernel's call (0x01000570). The range tests are the binary's two-step compares, written as
   single ones (Ghidra had read a fourth argument for rem_pio2, r3, which it does not take). Called by
   swvQuaternion_Exp, swvLightEntry_Set and swvQuaternion_SetAngleAxis. The same code, word for word apart
   from the branch and call offsets, as kh.mod's math_cos (0x001007F4; kh_mod.c), from which this rewrite
   is taken. Verified against the binary under emulation (unicorn; swv_GetFpStatusPtr, swv_GetErrnoPtr and
   the trap float_raise_exception stubbed): 100,000 cases (special values, the status words, edge and
   random arguments), the result, the status word, errno and the calls the same, 0 mismatches. */
double Math::cos(double x)
{
  double result;
  double y[2];             /* the argument for the kernels: x and 0.0, or rem_pio2's head and tail */
  uint32 ix = Math::highWord(x) & 0x7fffffff;
  uint32 quadrant;

  y[0] = x;
  y[1] = ZERO_DOUBLE;
  if (ix > QUARTER_PI_HIGH_WORD) {
    if (ix == 0x7ff00000 && Math::lowWord(x) == 0) {   /* +-Inf */
      set_errno(ERRNO_EDOM);
      return NAN_DOUBLE;
    }
    if (ix >= 0x7ff00000)
      return (x + x);             /* a NaN */
    quadrant = (uint32)Math::remPio2(x, y) & 3;
    if (quadrant == 1) {
      result = Math::kernelSin(y[0], y[1], 1);
      result = -result;
      return result;
    }
    if (quadrant == 2) {
      result = Math::kernelCos(y[0], y[1]);
      result = -result;
      return result;
    }
    if (quadrant == 3)
      return Math::kernelSin(y[0], y[1], 1);
  }
  return Math::kernelCos(y[0], y[1]);
}

/* ==== 0x01000728  (file offset 0x00728)  math_sin ==================================================== */
/* GUESS: name (the routine is certain: the C library's sin, fdlibm's sin). |x| <= pi/4 (the high word up
   to QUARTER_PI_HIGH_WORD): the sine kernel math_kernel_sin of x, 0.0 and 0 (no tail). +-Inf sets errno to
   EDOM (set_errno) and gives the quiet NaN NAN_DOUBLE_*; a NaN gives x + x. Otherwise rem_pio2
   (math_rem_pio2) reduces x to y[0] + y[1] and n, and by n mod 4: the sine kernel with the tail (0), the
   cosine kernel math_kernel_cos (1), minus the sine kernel (2), minus the cosine kernel (3), of y. The 0
   case and |x| <= pi/4 share the kernel's call (0x010007d8). The range tests are the binary's two-step
   compares, written as single ones. Called by swvQuaternion_Exp, swv_QuaternionSlerp and
   swvQuaternion_SetAngleAxis. The same code, word for word apart from the branch and call offsets, as
   kh.mod's math_sin (0x001008D0; kh_mod.c), from which this rewrite is taken. Verified against the binary
   under emulation (unicorn; swv_GetFpStatusPtr, swv_GetErrnoPtr and the trap float_raise_exception
   stubbed): 100,000 cases (special values, the status words, edge and random arguments), the result, the
   status word, errno and the calls the same, 0 mismatches. */
double Math::sin(double x)
{
  double result;
  double y[2];             /* the argument for the kernels: x and 0.0, or rem_pio2's head and tail */
  uint32 ix = Math::highWord(x) & 0x7fffffff;
  uint32 quadrant;
  int32 tail = 0;           /* the sine kernel's third argument: y[1] is a tail to use */

  y[0] = x;
  y[1] = ZERO_DOUBLE;
  if (ix > QUARTER_PI_HIGH_WORD) {
    if (ix == 0x7ff00000 && Math::lowWord(x) == 0) {   /* +-Inf */
      set_errno(ERRNO_EDOM);
      return NAN_DOUBLE;
    }
    if (ix >= 0x7ff00000)
      return (x + x);             /* a NaN */
    quadrant = (uint32)Math::remPio2(x, y) & 3;
    if (quadrant == 1)
      return Math::kernelCos(y[0], y[1]);
    if (quadrant == 2) {
      result = Math::kernelSin(y[0], y[1], 1);
      result = -result;
      return result;
    }
    if (quadrant == 3) {
      result = Math::kernelCos(y[0], y[1]);
      result = -result;
      return result;
    }
    tail = 1;
  }
  return Math::kernelSin(y[0], y[1], tail);
}

/* ==== 0x01000810  (file offset 0x00810)  math_sqrt =================================================== */
/* GUESS: name (the routine is certain: the C library's sqrt). The domain check before the soft-float
   square root, swv_dsqrt: a NaN (0x7ff00000 - (|high| | low != 0) below zero, 0x01000814 - 0x0100082c) and
   any x >= 0.0, -0 included (swv_dcmp_c, `bhs` at 0x01000848), go to swv_dsqrt; a negative x sets errno to
   EDOM (set_errno) and gives the quiet NaN NAN_DOUBLE_HIGH_WORD:NAN_DOUBLE_LOW_WORD (0x01000854), without
   a floating-point exception. The same as kh.mod's math_sqrt (0x001009B8; kh_mod.c), compiled a little
   differently (the same calls in the same order), from which this rewrite is taken. Ghidra had read r2:r3
   as two more parameters and returned r0 only. Called by swvNode_AlignOne, swvQuaternion_Exp,
   swv_QuaternionToAngleAxis, swvLightEntry_Set, swv_Vec3Length, swvRenderer_DrawSprite3D,
   swv_QuaternionSlerp, swv_QuaternionLogDifference and swv_QuaternionFromMatrix. Verified against the
   binary under emulation (unicorn; swv_GetFpStatusPtr, swv_GetErrnoPtr and the trap float_raise_exception
   stubbed): 100,000 cases (special values, the status words, edge and random arguments), the result, the
   status word, errno and the calls the same, 0 mismatches. */
double Math::sqrt(double x)
{
  if ((x != x) ||
      !(x < ZERO_DOUBLE))   /* x >= 0.0, -0 too */
    return Math::ieeeSqrt(x);
  set_errno(ERRNO_EDOM);
  return NAN_DOUBLE;
}

/* ==== 0x01000880  (file offset 0x00880)  math_tan ==================================================== */
/* GUESS: name (the routine is certain: the C library's tan, fdlibm's tan, in the shape of math_sin and
   math_cos). |x| <= pi/4 (the high word up to QUARTER_PI_HIGH_WORD): the tangent kernel math_kernel_tan
   of x, 0.0 and 1. +-Inf sets errno to EDOM (set_errno) and gives the quiet NaN NAN_DOUBLE_*; a NaN
   gives x + x. Otherwise rem_pio2 (math_rem_pio2) reduces x to y[0] + y[1] and n, and the kernel of y
   gives tan (n even, 1) or -1/tan (n odd, -1). The range tests are the binary's two-step compares
   (0x010008b0 - 0x010008dc), written as single ones. Ghidra had lost the kernel's arguments. Its caller
   is swvCamera_UpdateProjection (the field of view's tangent). Verified against the binary under
   emulation (unicorn; swv_GetFpStatusPtr, swv_GetErrnoPtr and the trap float_raise_exception stubbed):
   100,000 cases (special values, the status words, edge and random arguments), the result, the status
   word, errno and the calls the same, 0 mismatches. */
double Math::tan(double x)
{
  double y[2];             /* rem_pio2's head and tail */
  uint32 ix = Math::highWord(x) & 0x7fffffff;
  int32 n;

  if ((int32)ix <= QUARTER_PI_HIGH_WORD)   /* no reduction */
    return Math::kernelTan(x, ZERO_DOUBLE, 1);
  if (ix == 0x7ff00000 && Math::lowWord(x) == 0) {   /* +-Inf */
    set_errno(ERRNO_EDOM);
    return NAN_DOUBLE;
  }
  if (ix >= 0x7ff00000)
    return (x + x);               /* a NaN */
  n = Math::remPio2(x, y);
  return Math::kernelTan(y[0], y[1], 1 - ((n & 1) << 1));
}

/* ==== 0x01000D48  (file offset 0x00D48)  math_kernel_cos ============================================= */
/* GUESS: name (the routine is certain: fdlibm's __kernel_cos). The cosine of x + y for |x| <= pi/4, y
   the tail of a reduced argument. |x| < 2^-27 (0x3e400000) with (int)x 0: 1.0. Otherwise z = x * x, r =
   z * (the 6-term polynomial in COS_KERNEL_TABLE), and with |x| < 0.3 (THREE_TENTHS_HIGH_WORD) 1 - (z /
   2 - (z * r - x * y)); above, qx = |x| / 4 (the high word less 0x200000, the low word 0), or 0.28125
   (COS_KERNEL_QX_*) above 0.78125 (0x3fe90000), and (1 - qx) - ((z / 2 - qx) - (z * r - x * y)). Both
   end in the same subtraction (one call, as in the binary). Its callers are math_cos and math_sin. The
   same code, word for word apart from the branch and call offsets, as kh.mod's math_kernel_cos
   (0x00100A58; kh_mod.c), from which this rewrite is taken. Verified against the binary under emulation
   (unicorn; swv_GetFpStatusPtr, swv_GetErrnoPtr and the trap float_raise_exception stubbed): 100,000
   cases (special values, the status words, edge and random arguments), the result, the status word,
   errno and the calls the same, 0 mismatches. */
double Math::kernelCos(double x, double y)
{
  double z;
  double r;
  double xy;
  double hz;
  double qx;
  double a;                /* the term the result is subtracted from: 1, or 1 - qx */
  double w;
  uint32 ix = Math::highWord(x) & 0x7fffffff;

  if (ix <= 0x3e3fffff && static_cast<int32>(x) == 0)
    return ONE_DOUBLE;
  z = (x * x);
  r = Math::polynomial((const double *)COS_KERNEL_TABLE, 6, z);
  r = (r * z);
  xy = (x * y);
  if ((int32)ix < THREE_TENTHS_HIGH_WORD) {
    hz = (z * HALF_DOUBLE);
    w = (z * r);
    w = (w - xy);    /* z * r - x * y */
    w = (hz - w);    /* z / 2 - (z * r - x * y) */
    a = ONE_DOUBLE;
  }
  else {
    if (ix <= 0x3fe90000)
      qx = Math::fromWords(ix - 0x200000, 0);
    else
      qx = COS_KERNEL_QX;
    hz = (z * HALF_DOUBLE);
    hz = (hz - qx);
    a = (ONE_DOUBLE - qx);   /* 1 - qx */
    w = (z * r);
    w = (w - xy);
    w = (hz - w);
  }
  return (a - w);
}

/* ==== 0x01000F1C  (file offset 0x00F1C)  math_frexp ================================================== */
/* GUESS: name (the routine is certain: the C library's frexp, fdlibm's). x = m * 2^e with 0.5 <= |m| <
   1: *exponent = e, and the result is m, x's high word with the exponent field set to 0x3fe. 0, +-Inf
   and NaN are returned unchanged with *exponent = 0; a subnormal x is first multiplied by 2^54
   (TWO_TO_THE_54, swv_dmul) and e lowered by 54. The range test (0x01000f24 - 0x01000f38, |x| >=
   0x7ff00000) is the binary's two-step compare, written as a single one. Ghidra had made it void and
   taken the product's high word from r1 (extraout_r1). Its only caller is double_to_float_checked,
   which reads the exponent only. Verified against the binary under emulation (unicorn;
   swv_GetFpStatusPtr, swv_GetErrnoPtr and the trap float_raise_exception stubbed): 100,000 cases
   (special values, the status words, edge and random arguments), the result, the status word, errno and
   the calls the same, 0 mismatches. */
double Math::frexp(double x, int32 *exponent)
{
  uint32 ix = Math::highWord(x) & 0x7fffffff;

  *exponent = 0;
  if (ix >= 0x7ff00000 || (ix | Math::lowWord(x)) == 0)   /* Inf, NaN or zero */
    return x;
  if (ix < 0x00100000) {                /* subnormal: x * 2^54 */
    x = (x * TWO_TO_THE_54);
    *exponent = -54;
    ix = Math::highWord(x) & 0x7fffffff;
  }
  *exponent += (int32)(ix >> 20) - 0x3fe;
  x = Math::fromWords((Math::highWord(x) & 0x800fffff) | 0x3fe00000, Math::lowWord(x));
  return x;
}

/* ==== 0x01000F94  (file offset 0x00F94)  math_rem_pio2 =============================================== */
/* GUESS: name (the routine is the math library's rem_pio2, fdlibm's __ieee754_rem_pio2 but for its
   largest arguments). Reduces x to y[0] + y[1] (y[1] is always 0.0, -0.0 for a negative medium x; the
   tail is not computed) and returns n, the quadrant being n mod 4:
     |x| <= pi/4 (QUARTER_PI_HIGH_WORD): y[0] = x, n = 0;
     |x| < 3pi/4 (THREE_QUARTER_PI_HIGH_WORD): x -+ pio2_1 -+ pio2_1t (HALF_PI_FIRST_33_BITS and its
       tail), or, with the high word that of pi/2, -+ pio2_2 -+ pio2_2t; n = -+1;
     |x| up to 2^20 * pi/2 (MEDIUM_ARGUMENT_LIMIT_HIGH_WORD): n = (int)(|x| * 2/pi + 0.5), fn = n, r =
       |x| - fn * pio2_1, w = fn * pio2_1t, y[0] = r - w, refined by the next pieces of pi/2
       (HALF_PI_PIECES_TABLE) while the result lost more than 16, then 49, bits (i * 33 - 17, at most
       three rounds); y and n negated for a negative x;
     larger (the ARM library's own reduction): |x| >= 2^106 (LARGE_ARGUMENT_EXPONENT_LIMIT) is first
       scaled by an entry of LARGE_ARGUMENT_SCALE_TABLE, picked by swv_rt_sdiv; x is split into a high
       part (its low word & 0xfc000000) and the rest, both multiplied by C =
       REDUCTION_CONSTANT_HIGH_PART + REDUCTION_CONSTANT_LOW_PART (K / 2pi) and the partial products
       summed exactly; the sum taken modulo K = REDUCTION_PERIOD gives the quadrant ((int)(rem / K * 8 +
       9) >> 1) and, modulo K/4 (REDUCTION_QUARTER_PERIOD) with the low part added, divided by
       REDUCTION_CONSTANT, y[0]. GUESS: what C and K stand for. The sign of x is not used here.
   Its callers are math_cos, math_sin and math_tan (Ghidra had read a fourth argument at math_cos's
   call).
   The same code, word for word apart from the branch and call offsets, as kh.mod's math_rem_pio2
   (0x00100D88; kh_mod.c), from which this rewrite is taken. Verified against the binary under emulation
   (unicorn; swv_GetFpStatusPtr, swv_GetErrnoPtr and the trap float_raise_exception stubbed): 100,000
   cases (special values, the status words, edge and random arguments), the result, the status word,
   errno and the calls the same, 0 mismatches. */
int32 Math::remPio2(double x, double *y)
{
  double absolute;         /* |x| */
  double scaled;           /* x, scaled for the largest arguments */
  double head;             /* the large path's high part of x, then its products with C */
  double rest;
  double headHigh;
  double headLow;
  double restHigh;
  double restLow;
  double middle;
  double sum;
  double fn;               /* the medium path's n as a double */
  double r;
  double w;
  double previous;
  double t;
  double u;
  const double *pieces;
  uint32 ix = Math::highWord(x) & 0x7fffffff;
  int32 n;
  int32 round;
  int32 index;

  y[1] = ZERO_DOUBLE;
  if ((int32)ix <= QUARTER_PI_HIGH_WORD) {   /* no reduction */
    y[0] = x;
    return 0;
  }
  if ((int32)ix < THREE_QUARTER_PI_HIGH_WORD) {
    if ((int32)Math::highWord(x) <= 0) {             /* x <= 0: x + pi/2 */
      r = (x + HALF_PI_FIRST_33_BITS);
      if (ix == HALF_PI_DOUBLE_HIGH_WORD) {
        r = (r + HALF_PI_SECOND_33_BITS);
        r = (r + HALF_PI_SECOND_33_BITS_TAIL);
      }
      else
        r = (r + HALF_PI_FIRST_33_BITS_TAIL);
      y[0] = r;
      return -1;
    }
    r = (x - HALF_PI_FIRST_33_BITS);   /* x > 0: x - pi/2 */
    if (ix == HALF_PI_DOUBLE_HIGH_WORD) {
      r = (r - HALF_PI_SECOND_33_BITS);
      r = (r - HALF_PI_SECOND_33_BITS_TAIL);
    }
    else
      r = (r - HALF_PI_FIRST_33_BITS_TAIL);
    y[0] = r;
    return 1;
  }
  if ((int32)ix > MEDIUM_ARGUMENT_LIMIT_HIGH_WORD) {   /* the largest arguments */
    scaled = x;
    if ((ix >> 20) >= LARGE_ARGUMENT_EXPONENT_LIMIT) {
      index = (int32)(((((int32)LARGE_ARGUMENT_EXPONENT_LIMIT >> 11) - LARGE_ARGUMENT_EXPONENT_LIMIT) + (int32)(ix >> 20)) / 0x36);
      scaled = (x * ((const double *)LARGE_ARGUMENT_SCALE_TABLE)[index]);
    }
    head = Math::fromWords(Math::highWord(scaled), Math::lowWord(scaled) & 0xfc000000);
    rest = (scaled - head);
    headHigh = (head * REDUCTION_CONSTANT_HIGH_PART);
    headLow = (head * REDUCTION_CONSTANT_LOW_PART);
    restHigh = (rest * REDUCTION_CONSTANT_HIGH_PART);
    restLow = (rest * REDUCTION_CONSTANT_LOW_PART);
    middle = (headLow + restHigh);
    sum = (headHigh + middle);
    w = (sum - headHigh);
    w = (middle - w);   /* the bits the sum rounded away */
    w = (w + restLow);
    r = Math::remainder(sum, REDUCTION_PERIOD);
    r = (r / REDUCTION_PERIOD);
    r = (r * EIGHT_DOUBLE);
    r = (r + NINE_DOUBLE);
    n = static_cast<int32>(r) >> 1;
    r = Math::remainder(sum, REDUCTION_QUARTER_PERIOD);
    r = (r + w);
    r = Math::remainder(r, REDUCTION_QUARTER_PERIOD);
    y[0] = (r / REDUCTION_CONSTANT);
    return n;
  }
  absolute = Math::fromWords(ix, Math::lowWord(x));          /* medium arguments */
  fn = (absolute * TWO_OVER_PI);
  fn = (fn + HALF_DOUBLE);
  n = static_cast<int32>(fn);
  fn = (double)n;
  r = (fn * HALF_PI_FIRST_33_BITS);
  r = (absolute - r);   /* |x| - fn * pio2_1 */
  w = (fn * HALF_PI_FIRST_33_BITS_TAIL);
  for (round = 1; ; round++) {
    previous = r;
    y[0] = (previous - w);
    if (round == 3 ||
        round * 33 - 17 >= (int32)(ix >> 20) - (int32)((Math::highWord(y[0]) & 0x7fffffff) >> 20))
      break;                              /* not too many bits lost */
    pieces = (const double *)((const double *)HALF_PI_PIECES_TABLE + round * 2);
    t = (fn * pieces[0]);
    r = (previous - t);
    w = (fn * pieces[1]);
    u = (previous - r);
    u = (u - t);
    w = (w - u);     /* fn * the next tail - ((previous - r) - t) */
  }
  if ((int32)Math::highWord(x) < 0) {
    y[0] = -y[0];
    y[1] = -y[1];
    n = -n;
  }
  return n;
}

/* ==== 0x01001474  (file offset 0x01474)  math_kernel_sin ============================================= */
/* GUESS: name (the routine is certain: fdlibm's __kernel_sin). The sine of x + y for |x| <= pi/4, y the
   tail of a reduced argument, used when tail is not 0. |x| < 2^-27 (0x3e400000) with (int)x 0: x.
   Otherwise z = x * x, v = z * x, r = the 5-term polynomial in SIN_KERNEL_TABLE (S2 - S6), and x + v *
   (S1 + z * r) without the tail, x - ((z * (y / 2 - v * r) - y) - v * S1) with it (S1 is
   SIN_KERNEL_S1). Its callers are math_cos and math_sin. The same code, word for word apart from the
   branch and call offsets, as kh.mod's math_kernel_sin (0x00101268; kh_mod.c), from which this rewrite
   is taken. Verified against the binary under emulation (unicorn; swv_GetFpStatusPtr, swv_GetErrnoPtr
   and the trap float_raise_exception stubbed): 100,000 cases (special values, the status words, edge
   and random arguments), the result, the status word, errno and the calls the same, 0 mismatches. */
double Math::kernelSin(double x, double y, int32 tail)
{
  double z;
  double v;
  double r;
  double hy;
  double w;
  double vs;
  uint32 ix = Math::highWord(x) & 0x7fffffff;

  if (ix <= 0x3e3fffff && static_cast<int32>(x) == 0)
    return x;
  z = (x * x);
  v = (z * x);
  r = Math::polynomial((const double *)SIN_KERNEL_TABLE, 5, z);
  if (tail == 0) {
    w = (z * r);
    w = (w + SIN_KERNEL_S1);
    w = (w * v);
    return (w + x);
  }
  hy = (y * HALF_DOUBLE);
  w = (v * r);
  w = (hy - w);      /* y / 2 - v * r */
  w = (w * z);
  w = (w - y);
  vs = (v * SIN_KERNEL_S1);
  w = (w - vs);      /* (z * (y / 2 - v * r) - y) - v * S1 */
  return (x - w);    /* x - that */
}

/* ==== 0x010015EC  (file offset 0x015EC)  math_kernel_tan ============================================= */
/* GUESS: name (the routine is certain: fdlibm's __kernel_tan, the version with iy). The tangent of x +
   y for |x| <= pi/4, y the tail of a reduced argument: tan(x + y) for iy = 1, -1/tan(x + y) for iy =
   -1. |x| < 2^-28 (0x3e300000) with (int)x 0 (swv_dfix): 1/|x| for x, the low word and iy + 1 all 0
   (swv_drdiv), x for iy = 1, else -1/x (swv_ddiv, the binary's tail jump at 0x01001688). From |x| =
   0.6744 (TAN_KERNEL_REDUCE_HIGH_WORD) x and y take x's sign off and become (pi/4 - x) + (pio4lo - y)
   and 0.0 (QUARTER_PI_DOUBLE, QUARTER_PI_TAIL). Then z = x * x, w = z * z, r = the polynomial in w of
   T[1], T[3] .. T[11] (TAN_KERNEL_ODD_TABLE), v = z * the polynomial in w of T[2] .. T[12]
   (TAN_KERNEL_EVEN_TABLE; math_polynomial), s = z * x, r = y + z * (s * (r + v) + y) + T[0] * s
   (TAN_KERNEL_T0) and w = x + r. Above 0.6744 the result is (1 - ((hx >> 30) & 2)) * (iy - 2 * (x -
   (w * w / (w + iy) - r))) (swv_dflt for both integers); below, w for iy = 1, else -1/(x + r) from w and
   -1/w with their low words cleared (z and t). The range test at 0x010015f4 - 0x01001604 is the
   binary's two-step compare, written as a single one. Ghidra had pasted the soft-float divide into it
   and lost the doubles' words. Its only caller is math_tan. Verified against the binary under emulation
   (unicorn; swv_GetFpStatusPtr, swv_GetErrnoPtr and the trap float_raise_exception stubbed): 100,000
   cases (special values, the status words, edge and random arguments), the result, the status word,
   errno and the calls the same, 0 mismatches. */
double Math::kernelTan(double x, double y, int32 iy)
{
  double z;
  double w;
  double r;
  double v;
  double s;
  double a;
  double t;
  double sign;
  int32 hx = (int32)Math::highWord(x);
  uint32 ix = Math::highWord(x) & 0x7fffffff;

  if (ix < 0x3e300000 && static_cast<int32>(x) == 0) {   /* |x| < 2^-28 */
    if ((ix | Math::lowWord(x) | (uint32)(iy + 1)) == 0) {
      a = Math::fromWords(ix, Math::lowWord(x));
      return (ONE_DOUBLE / a);   /* 1 / |x| */
    }
    if (iy == 1)
      return x;
    return (DOUBLE_MINUS_ONE / x);   /* -1 / x */
  }
  if ((int32)ix >= TAN_KERNEL_REDUCE_HIGH_WORD) {   /* pi/4 - |x| */
    if (hx < 0) {
      x = -x;
      y = -y;
    }
    z = (QUARTER_PI_DOUBLE - x);
    w = (QUARTER_PI_TAIL - y);
    x = (z + w);
    y = ZERO_DOUBLE;
  }
  z = (x * x);
  w = (z * z);
  r = Math::polynomial((const double *)TAN_KERNEL_ODD_TABLE, 6, w);
  v = Math::polynomial((const double *)TAN_KERNEL_EVEN_TABLE, 6, w);
  v = (v * z);
  s = (z * x);
  r = (r + v);
  r = (r * s);
  r = (r + y);
  r = (r * z);
  r = (r + y);                    /* y + z * (s * (r + v) + y) */
  t = (s * TAN_KERNEL_T0);
  r = (t + r);
  w = (x + r);
  if ((int32)ix >= TAN_KERNEL_REDUCE_HIGH_WORD) {
    v = (double)iy;
    sign = (double)(1 - (hx >> 30 & 2));
    t = (w * w);
    a = (w + v);
    t = (t / a);                 /* w * w / (w + v) */
    t = (t - r);
    t = (x - t);                  /* x - (w * w / (w + v) - r) */
    t = (t * TWO_DOUBLE);
    t = (v - t);                  /* v - 2 * that */
    return (t * sign);
  }
  if (iy == 1)
    return w;
  z = Math::fromWords(Math::highWord(w), 0);
  v = (z - x);
  v = (r - v);                    /* r - (z - x): z + v = x + r */
  a = (DOUBLE_MINUS_ONE / w);    /* -1 / w */
  t = Math::fromWords(Math::highWord(a), 0);
  s = (t * z);
  s = (s + ONE_DOUBLE);           /* 1 + t * z */
  w = (t * v);
  w = (w + s);
  w = (w * a);
  return (w + t);                 /* t + a * (s + t * v) */
}

/* ==== 0x01001A58  (file offset 0x01A58)  math_polynomial ============================================= */
/* GUESS: name. The math library's polynomial: Horner's rule over a table of count doubles, the
   highest-order coefficient last: table[count - 1] * x + table[count - 2], * x + ..., + table[0], each
   step a swv_dmul and a swv_dadd (the last a tail jump, 0x01001bb0). The binary unrolls the loop eight
   times, entering it through a jump table (0x01001a7c) and looping back while more than eight steps
   remain; written here as the loop, the calls made the same and in the same order. Its first entry, for
   count 1, still runs eight steps (0x01001a84 to the loop's end), reading the eight doubles before the
   table, as does a count below 1; no caller passes those (the cosine kernel 6, the sine kernel 5, the
   tangent kernel math_kernel_tan 6, twice). The same code, word for word apart from the branch and call
   offsets, as kh.mod's math_polynomial (0x00100C2C; kh_mod.c), from which this rewrite is taken.
   Verified against the binary under emulation (unicorn; swv_GetFpStatusPtr, swv_GetErrnoPtr and the
   trap float_raise_exception stubbed): 100,000 cases (special values, the status words, edge and random
   arguments), the result, the status word, errno and the calls the same, 0 mismatches. */
double Math::polynomial(const double *table, int32 count, double x)
{
  int32 index = count - 1;
  int32 steps = index > 0 ? index : 8;
  double result = table[index];

  while (steps > 0) {
    steps--;
    index--;
    result = (result * x);
    result = (result + table[index]);
  }
  return result;
}

/* ==== 0x0102F264  (file offset 0x2F264)  swv_expf ==================================================== */
/* GUESS: name. e to the power x for a float x (the fog's EXPONENTIAL mode, exp(-density z): JSR-184 1.1,
   Fog): 1.0 for x == 0 (swv_fcmp_a), 0 below -88.0 (swv_fcmp_c), the largest float 0x7f7fffff above 88.0
   (swv_fcmp_b); else 2^(x log2 e): t = x times log2 e (0x3fb8aa3b), n its integer part (swv_ffix), f = t -
   n - 0.5 (swv_fflt, swv_frsb, swv_fsub), and with f2 = f^2 the rational form 2^(f + 0.5) = sqrt 2 (Q + P)
   / (Q - P), P = f ((60.6149 f2 + 30287.0) f2 + 2080384.4) and Q = ((f2 + 1749.29) f2 + 327725.16) f2 +
   6002720.5 (GUESS: Hart et al.'s Computer Approximations' 2^x pair; swv_fmul, swv_fadd, swv_frdiv); then
   n added to that result's exponent field: 0 when it comes to less than 1, 0x7f7fffff above 254. The
   literal words at 0x0102f3bc .. 0x0102f3d0 are single floats (0x7f7fffff, log2 e, 6002720.5, 327725.16,
   1749.29), not the two doubles an earlier reading had. Callers: swvRenderer_DrawSprite3D and
   swvRenderer_DrawSubmesh (each vertex's fog). Evidence: 0x0102f264 - 0x0102f3b0 (`bl 0x0103f428` / `moveq
   r0, #0x3f800000`, `bl 0x0103f59c` / `movlo r0, r7`, `bl 0x0103f534` / `ldrhi r0` 0x7f7fffff, `ldr r1,
   [pc, #0x108]` / `bl 0x0103f604`, `bl 0x0103f490`, `bl 0x0103f500` / `bl 0x0103f030` / `bl 0x0103f064`,
   the polynomials 0x0102f2ec - 0x0102f350, `bl 0x0103eee8` / `bl 0x0103f604` 0x3fb504f3, `bl 0x0103f064` /
   `bl 0x0103f240`, `and r2, r0, #0x7f800000` / `add r0, r6, r2, asr #23`, `movlt r0, r7`, `cmp r0, #0xfe`
   / `orrle`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the
   same. */
float Math::expf(float x)
{
  int32 whole;
  float fraction;
  float square;
  float p;
  float q;
  float scaled;
  float result;
  int32 exponent;

  if ((x == 0))
    return 1.0f;
  if ((x < -88.0f))
    return 0;
  if ((x > 88.0f))
    return 3.4028235e+38f;
  x = (x * 1.442695f);
  whole = static_cast<int32>(x);
  fraction = ((x - (float)whole) - 0.5f);
  square = (fraction * fraction);
  p = (((((square * 60.614853f) + 30286.973f) * square) + 2080384.4f) * fraction);
  q = (((((square + 1749.2877f) * square) + 327725.16f) * square) + 6002720.5f);
  scaled = ((q + p) * 1.4142135f);
  result = (scaled / (q - p));
  exponent = whole + ((int32)(Math::floatBits(result) & 0x7f800000) >> 23);
  if (exponent < 1)
    return 0;
  if (exponent > 0xfe)
    return 3.4028235e+38f;
  return Math::floatFromBits((Math::floatBits(result) & 0x80000000) | (uint32)exponent << 23 | (Math::floatBits(result) & 0x7fffff));
}

}   /* namespace swv */
