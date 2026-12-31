/* rt.cpp - the run-time support, see rt.hpp. */
#include "rt.hpp"

/* operator new / delete: the BREW helper table's malloc and free, as the module's helper_malloc
   (0x0010CF4C), helper_malloc_2 (0x0010CF64) and helper_free (0x0010C290) wrapped them. */
void *operator new(size_t size) throw() { return (*g_pHelperFuncs->malloc)(size); }
void *operator new[](size_t size) throw() { return (*g_pHelperFuncs->malloc)(size); }
void operator delete(void *p) throw() { if (p != 0) (*g_pHelperFuncs->free)(p); }
void operator delete[](void *p) throw() { if (p != 0) (*g_pHelperFuncs->free)(p); }

extern "C" void *memcpy(void *dst, const void *src, size_t n)
{
    uint8 *d = (uint8 *)dst;
    const uint8 *s = (const uint8 *)src;
    while (n-- != 0)
        *d++ = *s++;
    return dst;
}

extern "C" void *memset(void *dst, int value, size_t n)
{
    uint8 *d = (uint8 *)dst;
    while (n-- != 0)
        *d++ = (uint8)value;
    return dst;
}

/* A pure virtual method called during construction or destruction: never happens here; the trap gcc
   requires. */
extern "C" void __cxa_pure_virtual() { for (;;) { } }

namespace Math {

union DoubleWords { double d; struct { uint32 low; uint32 high; } w; };   /* little-endian ARM */
union FloatBits { float f; uint32 bits; };

double fromWords(uint32 high, uint32 low) { DoubleWords u; u.w.high = high; u.w.low = low; return u.d; }
uint32 highWord(double x) { DoubleWords u; u.d = x; return u.w.high; }
uint32 lowWord(double x) { DoubleWords u; u.d = x; return u.w.low; }
float fabsf(float x) { FloatBits u; u.f = x; u.bits &= 0x7fffffff; return u.f; }
float floatFromBits(uint32 bits) { FloatBits u; u.bits = bits; return u.f; }
uint32 floatBits(float x) { FloatBits u; u.f = x; return u.bits; }

/* sqrt(x), bit by bit (fdlibm e_sqrt.c, Sun Microsystems, 1993; public, "Permission to use, copy, modify,
   and distribute this software is freely granted, provided that this notice is preserved").
   Rounds to nearest: the original's inexact-flag trick (one - tiny) amounts to q1 += q1 & 1. */
double ieeeSqrt(double x)
{
    const uint32 sign = 0x80000000u;
    int32 ix0 = (int32)highWord(x), s0, q, m, t, i;
    uint32 ix1 = lowWord(x), r, t1, s1, q1;

    if ((ix0 & 0x7ff00000) == 0x7ff00000)          /* Inf and NaN: sqrt(NaN) = NaN, sqrt(+Inf) = +Inf, sqrt(-Inf) = NaN */
        return x * x + x;
    if (ix0 <= 0) {
        if (((ix0 & ~(int32)sign) | (int32)ix1) == 0) return x;   /* sqrt(+-0) = +-0 */
        if (ix0 < 0) return (x - x) / (x - x);                  /* sqrt(negative) = NaN */
    }
    m = ix0 >> 20;
    if (m == 0) {                                   /* subnormal x */
        while (ix0 == 0) { m -= 21; ix0 |= (int32)(ix1 >> 11); ix1 <<= 21; }
        for (i = 0; (ix0 & 0x00100000) == 0; i++) ix0 <<= 1;
        m -= i - 1; ix0 |= (int32)(ix1 >> (32 - i)); ix1 <<= i;
    }
    m -= 1023;
    ix0 = (ix0 & 0x000fffff) | 0x00100000;
    if (m & 1) { ix0 += ix0 + (int32)((ix1 & sign) >> 31); ix1 += ix1; }   /* odd m: double x to make it even */
    m >>= 1;
    ix0 += ix0 + (int32)((ix1 & sign) >> 31); ix1 += ix1;
    q = s0 = 0; q1 = s1 = 0;
    r = 0x00200000;
    while (r != 0) {
        t = s0 + (int32)r;
        if (t <= ix0) { s0 = t + (int32)r; ix0 -= t; q += (int32)r; }
        ix0 += ix0 + (int32)((ix1 & sign) >> 31); ix1 += ix1; r >>= 1;
    }
    r = sign;
    while (r != 0) {
        t1 = s1 + r;
        t = s0;
        if (t < ix0 || (t == ix0 && t1 <= ix1)) {
            s1 = t1 + r;
            if ((t1 & sign) == sign && (s1 & sign) == 0) s0 += 1;
            ix0 -= t;
            if (ix1 < t1) ix0 -= 1;
            ix1 -= t1;
            q1 += r;
        }
        ix0 += ix0 + (int32)((ix1 & sign) >> 31); ix1 += ix1; r >>= 1;
    }
    if ((ix0 | (int32)ix1) != 0) {                  /* inexact: round to nearest even */
        if (q1 == 0xffffffffu) { q1 = 0; q += 1; }
        else q1 += q1 & 1;
    }
    ix0 = (q >> 1) + 0x3fe00000;
    ix1 = q1 >> 1;
    if ((q & 1) == 1) ix1 |= sign;
    ix0 += m << 20;
    return fromWords((uint32)ix0, ix1);
}

/* fmod(x, y) (fdlibm e_fmod.c, Sun Microsystems, 1993): x - n * y, n = trunc(x / y), exact. */
double fmod(double x, double y)
{
    static const double Zero[2] = { 0.0, -0.0 };
    int32 n, hx, hy, hz, ix, iy, sx, i;
    uint32 lx, ly, lz;

    hx = (int32)highWord(x); lx = lowWord(x);
    hy = (int32)highWord(y); ly = lowWord(y);
    sx = hx & (int32)0x80000000; hx ^= sx; hy &= 0x7fffffff;
    if ((hy | (int32)ly) == 0 || hx >= 0x7ff00000 || (hy | (int32)((ly | (0u - ly)) >> 31)) > 0x7ff00000)   /* y = 0, x not finite, y NaN */
        return (x * y) / (x * y);
    if (hx <= hy) {
        if (hx < hy || lx < ly) return x;           /* |x| < |y|: x */
        if (lx == ly) return Zero[(uint32)sx >> 31]; /* |x| = |y|: +-0 */
    }
    if (hx < 0x00100000) {                          /* ix = ilogb(x) */
        if (hx == 0) { for (ix = -1043, i = (int32)lx; i > 0; i <<= 1) ix -= 1; }
        else { for (ix = -1022, i = hx << 11; i > 0; i <<= 1) ix -= 1; }
    }
    else ix = (hx >> 20) - 1023;
    if (hy < 0x00100000) {                          /* iy = ilogb(y) */
        if (hy == 0) { for (iy = -1043, i = (int32)ly; i > 0; i <<= 1) iy -= 1; }
        else { for (iy = -1022, i = hy << 11; i > 0; i <<= 1) iy -= 1; }
    }
    else iy = (hy >> 20) - 1023;
    if (ix >= -1022) hx = 0x00100000 | (0x000fffff & hx);
    else {                                          /* subnormal x: shift it to normal */
        n = -1022 - ix;
        if (n <= 31) { hx = (hx << n) | (int32)(lx >> (32 - n)); lx <<= n; }
        else { hx = (int32)(lx << (n - 32)); lx = 0; }
    }
    if (iy >= -1022) hy = 0x00100000 | (0x000fffff & hy);
    else {
        n = -1022 - iy;
        if (n <= 31) { hy = (hy << n) | (int32)(ly >> (32 - n)); ly <<= n; }
        else { hy = (int32)(ly << (n - 32)); ly = 0; }
    }
    n = ix - iy;                                    /* fixed-point fmod */
    while (n-- != 0) {
        hz = hx - hy; lz = lx - ly; if (lx < ly) hz -= 1;
        if (hz < 0) { hx = hx + hx + (int32)(lx >> 31); lx = lx + lx; }
        else {
            if ((hz | (int32)lz) == 0) return Zero[(uint32)sx >> 31];
            hx = hz + hz + (int32)(lz >> 31); lx = lz + lz;
        }
    }
    hz = hx - hy; lz = lx - ly; if (lx < ly) hz -= 1;
    if (hz >= 0) { hx = hz; lx = lz; }
    if ((hx | (int32)lx) == 0) return Zero[(uint32)sx >> 31];
    while (hx < 0x00100000) { hx = hx + hx + (int32)(lx >> 31); lx = lx + lx; iy -= 1; }
    if (iy >= -1022) {
        hx = (hx - 0x00100000) | ((iy + 1023) << 20);
        return fromWords((uint32)(hx | sx), lx);
    }
    n = -1022 - iy;                                 /* a subnormal result */
    if (n <= 20) { lx = (lx >> n) | ((uint32)hx << (32 - n)); hx >>= n; }
    else if (n <= 31) { lx = (uint32)(hx << (32 - n)) | (lx >> n); hx = sx; }
    else { lx = (uint32)hx >> (n - 32); hx = sx; }
    return fromWords((uint32)(hx | sx), lx);
}

/* remainder(x, p) (fdlibm e_remainder.c, Sun Microsystems, 1993): x - n * p, n the integer nearest
   x / p, ties to even; what the original's soft-float library computed (double_remainder,
   0x001259E8) for math_rem_pio2. */
double remainder(double x, double p)
{
    int32 hx = (int32)highWord(x), hp = (int32)highWord(p), sx;
    uint32 lx = lowWord(x), lp = lowWord(p);
    double p_half;

    sx = hx & (int32)0x80000000;
    hp &= 0x7fffffff;
    hx &= 0x7fffffff;
    if ((hp | (int32)lp) == 0) return (x * p) / (x * p);              /* p = 0 */
    if (hx >= 0x7ff00000 || (hp >= 0x7ff00000 && ((hp - 0x7ff00000) | (int32)lp) != 0))   /* x not finite, p NaN */
        return (x * p) / (x * p);
    if (hp <= 0x7fdfffff) x = fmod(x, p + p);      /* now |x| < 2p */
    if (((hx - hp) | (int32)(lx - lp)) == 0) return 0.0 * x;
    x = fromWords(highWord(x) & 0x7fffffff, lowWord(x));   /* |x| */
    p = fromWords((uint32)hp, lp);                           /* |p| */
    if (hp < 0x00200000) {
        if (x + x > p) { x -= p; if (x + x >= p) x -= p; }
    }
    else {
        p_half = 0.5 * p;
        if (x > p_half) { x -= p; if (x >= p_half) x -= p; }
    }
    return fromWords(highWord(x) ^ (uint32)sx, lowWord(x));
}

}
