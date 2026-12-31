/* math.cpp - free functions */
#include "kh_mod.hpp"

/* ==== 0x0010041C  (file offset 0x0041C)  math_acos =================================================== */
/* GUESS: name (the routine is certain: the C library's acos, fdlibm's __ieee754_acos). With ix the high
   word without its sign:
     |x| >= 1 (0x3ff00000): acos(1) = ZERO_DOUBLE, acos(-1) = pi (the words PI_DOUBLE_*); a NaN gives
       x + x; |x| > 1 sets errno to EDOM and gives NAN_DOUBLE;
     0.5 <= x < 1: z = (1 - x) / 2, s = sqrt(z), head = s with its low word cleared, c = (z - head *
       head) / (s + head), r = P(z) / Q(z), and 2 * (head + (r * s + c));
     -1 < x <= -0.5: z = (1 + x) / 2, s = sqrt(z), r as above, and pi - 2 * (s + (r * s - pio2_lo));
     |x| < 0.5: pi/2 for |x| <= 2^-57 (0x3c600000), otherwise z = x * x, r as above, and
       pi/2 - (x - (pio2_lo - x * r)).
   P(z) = z * (the 6-term polynomial in ACOS_NUMERATOR_TABLE), Q(z) = 1 + z * (the 4-term one in
   ACOS_DENOMINATOR_TABLE), both through the polynomial routine math_polynomial; pio2_lo is
   HALF_PI_CORRECTION. The last two cases end in the same subtraction from pi or pi/2 (one call, as in
   the binary). The range tests are the binary's two-step compares (0x30000000, then the rest), written
   as single ones. Verified under emulation (research_notes/soft_float_test, double_reference.py, kind
   d, with errno). */
double Math::acos(double x)
{
  double z;                /* the argument the polynomials take */
  double s;                /* sqrt(z) */
  double head;             /* s with its low word cleared (fdlibm's df) */
  double c;
  double p;
  double q;
  double w;
  double from;             /* pi or pi/2, the result's last subtraction */
  uint32 ix = Math::highWord(x) & 0x7fffffff;
  const double *numerator = (const double *)ACOS_NUMERATOR_TABLE;
  const double *denominator = (const double *)ACOS_DENOMINATOR_TABLE;

  if (ix >= 0x3ff00000) {                 /* |x| >= 1 */
    if (Math::lowWord(x) == 0 && ix == 0x3ff00000) {
      if ((int32)Math::highWord(x) <= 0)
        return PI_DOUBLE;   /* acos(-1) = pi */
      return ZERO_DOUBLE;                 /* acos(1) = 0 */
    }
    if (ix > 0x7ff00000 || (ix == 0x7ff00000 && Math::lowWord(x) != 0))
      return (x + x);             /* a NaN */
    /* errno = ERRNO_EDOM in the original (set_errno) */                /* |x| > 1 */
    return NAN_DOUBLE;
  }
  if (ix >= 0x3fe00000) {                 /* |x| >= 0.5 */
    if ((int32)Math::highWord(x) >= 0) {
      z = (ONE_DOUBLE - x);   /* (1 - x) / 2 */
      z = (z * HALF_DOUBLE);
      s = Math::sqrt(z);
      head = Math::fromWords(Math::highWord(s), 0);
      c = (head * head);
      c = (z - c);   /* z - head * head */
      w = (s + head);
      c = (c / w);     /* (z - head * head) / (s + head) */
      p = Math::polynomial(numerator, 6, z);
      p = (p * z);
      q = Math::polynomial(denominator, 4, z);
      q = (q * z);
      q = (q + ONE_DOUBLE);
      p = (p / q);
      w = (p * s);
      w = (w + c);
      w = (head + w);
      return (w * TWO_DOUBLE);
    }
    z = (x + ONE_DOUBLE);         /* (1 + x) / 2 */
    z = (z * HALF_DOUBLE);
    p = Math::polynomial(numerator, 6, z);
    p = (p * z);
    q = Math::polynomial(denominator, 4, z);
    q = (q * z);
    q = (q + ONE_DOUBLE);
    s = Math::sqrt(z);
    p = (p / q);
    w = (p * s);
    w = (w - HALF_PI_CORRECTION);
    w = (s + w);
    w = (w * TWO_DOUBLE);
    from = PI_DOUBLE;
  }
  else {                                  /* |x| < 0.5 */
    if (ix <= 0x3c600000)
      return HALF_PI_DOUBLE;
    z = (x * x);
    p = Math::polynomial(numerator, 6, z);
    p = (p * z);
    q = Math::polynomial(denominator, 4, z);
    q = (q * z);
    q = (q + ONE_DOUBLE);
    p = (p / q);
    w = (x * p);
    w = (HALF_PI_CORRECTION - w);   /* pio2_lo - x * r */
    w = (x - w);                    /* x - (pio2_lo - x * r) */
    from = HALF_PI_DOUBLE;
  }
  return (from - w);
}

/* ==== 0x001007F4  (file offset 0x007F4)  math_cos ==================================================== */
/* GUESS: name (the routine is certain: the C library's cos, fdlibm's cos). |x| <= pi/4 (the high word
   up to QUARTER_PI_HIGH_WORD): the cosine kernel math_kernel_cos of x and 0.0. +-Inf sets errno to EDOM
   and gives the quiet NaN NAN_DOUBLE_*; a NaN gives x + x. Otherwise rem_pio2 (math_rem_pio2) reduces x
   to y[0] + y[1] and n, and by n mod 4: the cosine kernel (0), minus the sine kernel math_kernel_sin (1),
   minus the cosine kernel (2), the sine kernel (3), of y. The 0 case and |x| <= pi/4 share the
   kernel's call (0x00100814). The range tests are the binary's two-step compares, written as single
   ones. Called by float_cos (cosf) and enemy_lunge. Verified under emulation
   (research_notes/soft_float_test, double_reference.py, kind d, with errno). */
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
      /* errno = ERRNO_EDOM in the original (set_errno) */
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

/* ==== 0x001008D0  (file offset 0x008D0)  math_sin ==================================================== */
/* GUESS: name (the routine is certain: the C library's sin, fdlibm's sin). |x| <= pi/4 (the high word
   up to QUARTER_PI_HIGH_WORD): the sine kernel math_kernel_sin of x, 0.0 and 0 (no tail). +-Inf sets errno
   to EDOM and gives the quiet NaN NAN_DOUBLE_*; a NaN gives x + x. Otherwise rem_pio2 (math_rem_pio2)
   reduces x to y[0] + y[1] and n, and by n mod 4: the sine kernel with the tail (0), the cosine kernel
   math_kernel_cos (1), minus the sine kernel (2), minus the cosine kernel (3), of y. The 0 case and |x| <=
   pi/4 share the kernel's call (0x00100980). The range tests are the binary's two-step compares,
   written as single ones. Called by float_sin (sinf) and enemy_lunge. Verified under emulation
   (research_notes/soft_float_test, double_reference.py, kind d, with errno). */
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
      /* errno = ERRNO_EDOM in the original (set_errno) */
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

/* ==== 0x001009B8  (file offset 0x009B8)  math_sqrt =================================================== */
/* GUESS: name (the routine is certain: the C library's sqrt). The domain check before the soft-float
   square root, double_sqrt: a NaN (0x7ff00000 - (|high| | low != 0) below zero, 0x001009bc) and any x
   >= 0.0, -0 included (double_compare_less, `bhs` at 0x001009f0), go to double_sqrt; a negative x
   sets errno to EDOM (set_errno) and gives the quiet NaN NAN_DOUBLE_HIGH_WORD:NAN_DOUBLE_LOW_WORD
   (0x00100a20), without a floating-point exception. Nothing in the game reads errno back. Called by
   float_sqrt (sqrtf) and twice by math_acos. Verified under emulation (research_notes/soft_float_test,
   double_reference.py, kind d, with errno). */
double Math::sqrt(double x)
{

  if ((x != x) ||
      (!(x < ZERO_DOUBLE)))   /* x >= 0.0, -0 too */
    return Math::ieeeSqrt(x);
  /* errno = ERRNO_EDOM in the original (set_errno) */
  return NAN_DOUBLE;
}

/* ==== 0x00100A58  (file offset 0x00A58)  math_kernel_cos ============================================= */
/* GUESS: name (the routine is certain: fdlibm's __kernel_cos). The cosine of x + y for |x| <= pi/4, y
   the tail of a reduced argument. |x| < 2^-27 (0x3e400000) with (int)x 0: 1.0. Otherwise z = x * x,
   r = z * (the 6-term polynomial in COS_KERNEL_TABLE), and with |x| < 0.3 (THREE_TENTHS_HIGH_WORD)
   1 - (z / 2 - (z * r - x * y)); above, qx = |x| / 4 (the high word less 0x200000, the low word 0), or
   0.28125 (COS_KERNEL_QX_*) above 0.78125 (0x3fe90000), and (1 - qx) - ((z / 2 - qx) - (z * r - x *
   y)). Both end in the same subtraction (one call, as in the binary). Verified under emulation
   (research_notes/soft_float_test, double_reference.py, kind dd). */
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

  if (ix <= 0x3e3fffff && (int32)x == 0)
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

/* ==== 0x00100C2C  (file offset 0x00C2C)  math_polynomial ============================================= */
/* GUESS: name. The math library's polynomial: Horner's rule over a table of count doubles, the
   highest-order coefficient last: table[count - 1] * x + table[count - 2], * x + ..., + table[0], each
   step a double_multiply and a double_add (the last a tail jump, 0x00100d84). The binary unrolls the loop
   eight times, entering it through a jump table (0x00100c50) and looping back while more than eight steps
   remain; written here as the loop, the calls made the same and in the same order. Its first entry, for
   count 1, still runs eight steps (0x00100c58 to the loop's end), reading the eight doubles before the
   table, as does a count below 1; no caller passes those (acos 6 and 4, the cosine kernel 6, the sine
   kernel 5). Verified against the binary under emulation (unicorn, callees stubbed): 606 cases, the same.
   */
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

/* ==== 0x00100D88  (file offset 0x00D88)  math_rem_pio2 =============================================== */
/* GUESS: name (the routine is the math library's rem_pio2, fdlibm's __ieee754_rem_pio2 but for its
   largest arguments). Reduces x to y[0] + y[1] (y[1] is always 0.0, -0.0 for a negative medium x; the
   tail is not computed) and returns n, the quadrant being n mod 4:
     |x| <= pi/4 (QUARTER_PI_HIGH_WORD): y[0] = x, n = 0;
     |x| < 3pi/4 (THREE_QUARTER_PI_HIGH_WORD): x -+ pio2_1 -+ pio2_1t (HALF_PI_FIRST_33_BITS and its
       tail), or, with the high word that of pi/2, -+ pio2_2 -+ pio2_2t; n = -+1;
     |x| up to 2^20 * pi/2 (MEDIUM_ARGUMENT_LIMIT_HIGH_WORD): n = (int)(|x| * 2/pi + 0.5), fn = n,
       r = |x| - fn * pio2_1, w = fn * pio2_1t, y[0] = r - w, refined by the next pieces of pi/2
       (HALF_PI_PIECES_TABLE) while the result lost more than 16, then 49, bits (i * 33 - 17, at most
       three rounds); y and n negated for a negative x;
     larger (the ARM library's own reduction): |x| >= 2^106 (LARGE_ARGUMENT_EXPONENT_LIMIT) is first
       scaled by an entry of LARGE_ARGUMENT_SCALE_TABLE, picked by rt_sdiv; x is split into a high part
       (its low word & 0xfc000000) and the rest, both multiplied by C = REDUCTION_CONSTANT_HIGH_PART +
       REDUCTION_CONSTANT_LOW_PART (K / 2pi) and the partial products summed exactly; the sum taken
       modulo K = REDUCTION_PERIOD gives the quadrant ((int)(rem / K * 8 + 9) >> 1) and, modulo K/4
       (REDUCTION_QUARTER_PERIOD) with the low part added, divided by REDUCTION_CONSTANT, y[0].
       GUESS: what C and K stand for. The sign of x is not used here.
   Verified under emulation through math_cos and math_sin (research_notes/soft_float_test,
   double_reference.py), large arguments included. */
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
      index = (int32)(((((int32)LARGE_ARGUMENT_EXPONENT_LIMIT >> 11) -
                                   LARGE_ARGUMENT_EXPONENT_LIMIT) + (int32)(ix >> 20)) / 0x36);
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
    n = (int32)r >> 1;
    r = Math::remainder(sum, REDUCTION_QUARTER_PERIOD);
    r = (r + w);
    r = Math::remainder(r, REDUCTION_QUARTER_PERIOD);
    y[0] = (r / REDUCTION_CONSTANT);
    return n;
  }
  absolute = Math::fromWords(ix, Math::lowWord(x));          /* medium arguments */
  fn = (absolute * TWO_OVER_PI);
  fn = (fn + HALF_DOUBLE);
  n = (int32)fn;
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
    pieces = (const double *)HALF_PI_PIECES_TABLE + round * 2;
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

/* ==== 0x00101268  (file offset 0x01268)  math_kernel_sin ============================================= */
/* GUESS: name (the routine is certain: fdlibm's __kernel_sin). The sine of x + y for |x| <= pi/4, y
   the tail of a reduced argument, used when tail is not 0. |x| < 2^-27 (0x3e400000) with (int)x 0: x.
   Otherwise z = x * x, v = z * x, r = the 5-term polynomial in SIN_KERNEL_TABLE (S2 - S6), and
   x + v * (S1 + z * r) without the tail, x - ((z * (y / 2 - v * r) - y) - v * S1) with it (S1 is
   SIN_KERNEL_S1). Verified under emulation (research_notes/soft_float_test, double_reference.py, kind
   dd). */
double Math::kernelSin(double x, double y, int32 tail)
{
  double z;
  double v;
  double r;
  double hy;
  double w;
  double vs;
  uint32 ix = Math::highWord(x) & 0x7fffffff;

  if (ix <= 0x3e3fffff && (int32)x == 0)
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

/* ==== 0x0010ED40  (file offset 0x0ED40)  float_cos =================================================== */
/* GUESS: name. cosf: the cosine of a float angle in radians, through the double routines: widens the float
   (float_to_double), takes the double cosine (math_cos, GUESS: cos), and narrows the result
   (double_to_float, a tail jump at 0x0010ed50). Ghidra listed double_to_float's body here. Verified
   against the binary under emulation (unicorn, callees stubbed): 720 cases, the same. */
float Math::cosf(float angle)
{
  double value = (double)angle;

  value = Math::cos(value);
  return (float)value;
}

/* ==== 0x001202F4  (file offset 0x202F4)  float_sin =================================================== */
/* GUESS: name. sinf: the sine of a float angle in radians: widens it (float_to_double), takes the double
   sine (math_sin, GUESS: sin) and narrows the result (double_to_float, a tail jump at 0x00120304). Ghidra
   listed double_to_float's body here. Verified against the binary under emulation (unicorn, callees
   stubbed): 382 cases, the same. */
float Math::sinf(float angle)
{
  double value = (double)angle;

  value = Math::sin(value);
  return (float)value;
}

/* ==== 0x00120308  (file offset 0x20308)  float_sqrt ================================================== */
/* GUESS: name. sqrtf: the square root of a float, through the double routines: widens it
   (float_to_double), takes the double square root (math_sqrt, GUESS: sqrt) and narrows the result
   (double_to_float, a tail jump at 0x00120318). Ghidra listed double_to_float's body here and missed the
   argument in r0. Verified against the binary under emulation (unicorn, callees stubbed): 342 cases, the
   same. */
float Math::sqrtf(float value)
{
  double root = (double)value;

  root = Math::sqrt(root);
  return (float)root;
}

