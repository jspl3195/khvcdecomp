/* raster.cpp - Raster */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01004B54  (file offset 0x04B54)  swv_SetupFlatDither ========================================= */
/* GUESS: name. Fills the rasteriser's 4 flat-shading colours (+0x148 .. +0x154, one RGB565 pixel a
   word) for a 2x2 ordered dither of the triangle's colour, its first vertex's (+0x290; the vertex's
   +0x0c / +0x10 / +0x14 red, green, blue in 16.16): each component clamped (red and blue to 0 -
   0xf800, green to 0 - 0xfc00, the most that still fits 5 / 6 bits), kept with 2 bits more than RGB565
   (>> 9, >> 8, >> 9), and each pixel ((r + d) >> 2) << 11 | ((g + d) >> 2) << 5 | (b + d) >> 2 for d = 1,
   3, 2, 0. swv_SpanFillFlatDithered picks pixel (x & 1) + (y & 1) * 2: the Bayer matrix [[1, 3], [2,
   0]]. Evidence: 0x01004b54 - 0x01004c08 (two passes, d = i + 1 then d ^ 2, the words at +0x148 + i * 8
   and +0x14c + i * 8). Only swv_RasterTriangleSetup calls it, for REPLACE blending (0x44), whichever of
   swv_SpanFillFlatDithered (flat shading, the one that reads the table) and swv_SpanFillGouraud it
   picks. */
void Raster::setupFlatDither()
{
  const int32 *colour = field_290;
  uint32 *thePixels = (uint32 *)((uint8 *)this + 0x148);
  int32 red = colour[3];
  int32 green = colour[4];
  int32 blue;
  int32 i;
  int32 d;

  if (red < 0)
    red = 0;
  if (red > 0xf800)
    red = 0xf800;
  if (green < 0)
    green = 0;
  if (green > 0xfc00)
    green = 0xfc00;
  blue = colour[5];
  if (blue < 0)
    blue = 0;
  if (blue > 0xf800)
    blue = 0xf800;
  red >>= 9;
  green >>= 8;
  blue >>= 9;
  for (i = 0; i < 2; i++) {
    d = i + 1;
    thePixels[i * 2] = (uint32)(((red + d) >> 2) << 11 | ((green + d) >> 2) << 5 | (blue + d) >> 2);
    d ^= 2;
    thePixels[i * 2 + 1] = (uint32)(((red + d) >> 2) << 11 | ((green + d) >> 2) << 5 | (blue + d) >> 2);
  }
}

/* ==== 0x01006078  (file offset 0x06078)  swv_RasterClippedSpan ======================================= */
/* GUESS: name. Draws a span that leaves the target (swv_RasterTriangleSetup calls it for a span whose
   start +0x10 is below 0 or whose end +0xdc is past the width +0x280): the raster's span state (0x154
   bytes from +4) saved on the stack (swv_memcpy_word_aligned), then, unless the span is wholly to the
   right (start not below the width) or the end is not above 0, the start clipped to 0: each interpolant
   moved on by -start pixels (its value plus the step times the count: the depth +0x1c by +0x1c0, the
   colours +0x38 .. +0x40 by +0x1c8 / +0x1d0 / +0x1d8, the alpha +0x44 by +0x1e8, +0x48 by +0x1e0, and each
   texture unit's (+0x26c of them; the values a word apart from +0x20 / +0x28 / +0x30, the steps 0x34 bytes
   apart from +0x200 / +0x20c / +0x218)), and the end clipped to the width: the units' end values (+0xe8 /
   +0xf0 / +0xf8) moved back by the cut; then the span routine (+0x2b8) on the raster and the saved state
   copied back. No result: void. Evidence: 0x01006078 - 0x0100623c (`add r1, r0, #4` / `mov r2, #0x154` /
   `bl 0x01000188`, `cmp r0, r1` / `popge`, `cmp r1, #0` / `pople`, `rsb r0, r0, #0` and the six `mla`, the
   unit loop 0x0100613c - 0x01006188, `str r0, [r4, #0x10]` 0, `sub r2, r0, r1` and the loop 0x010061b8 -
   0x01006210 (`mul` / `sub`), `str r0, [r4, #0xdc]`, `ldr r1, [r4, #0x2b8]` / `blx r1`, the copy back).
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void Raster::clippedSpan()
{
  uint32 saved[0x55];
  int32 count;
  int32 i;

  memcpy(saved, &field_04, 0x154);
  if (field_10 >= field_280 || field_dc <= 0)
    return;
  if (field_10 < 0) {
    count = -field_10;
    field_44 += field_1e8 * count;
    field_38 += field_1c8 * count;
    field_3c += field_1d0 * count;
    field_40 += field_1d8 * count;
    field_48 += field_1e0 * count;
    field_1c += field_1c0 * count;
    for (i = 0; i < field_26c; i++) {
      *(int32 *)((uint8 *)this + i * 4 + 0x20) += count * *(int32 *)((uint8 *)this + i * 0x34 + 0x200);
      *(int32 *)((uint8 *)this + i * 4 + 0x28) += count * *(int32 *)((uint8 *)this + i * 0x34 + 0x20c);
      *(int32 *)((uint8 *)this + i * 4 + 0x30) += count * *(int32 *)((uint8 *)this + i * 0x34 + 0x218);
    }
    field_10 = 0;
  }
  if (field_dc > field_280) {
    count = field_dc - field_280;
    for (i = 0; i < field_26c; i++) {
      *(int32 *)((uint8 *)this + i * 4 + 0xe8) -= count * *(int32 *)((uint8 *)this + i * 0x34 + 0x200);
      *(int32 *)((uint8 *)this + i * 4 + 0xf0) -= count * *(int32 *)((uint8 *)this + i * 0x34 + 0x20c);
      *(int32 *)((uint8 *)this + i * 4 + 0xf8) -= count * *(int32 *)((uint8 *)this + i * 0x34 + 0x218);
    }
    field_dc = field_280;
  }
  (*this->spanRoutine)(this);
  memcpy(&field_04, saved, 0x154);
}

/* ==== 0x0100A820  (file offset 0x0A820)  swv_SpanFillFlatDithered ==================================== */
/* GUESS: name. The rasteriser's span routine for flat shading: fills the span's pixels with the
   triangle's colour, dithered (the 2x2 pattern swv_SetupFlatDither built at +0x148: the pixel (x & 1)
   + (y & 1) * 2, then the other pixel of its row, alternately, by XOR), each only where the depth test
   passes (the z-buffer's word >= depth >> 12, signed; then both are written). The span: y +0x04 (its
   parity), the colour and depth rows +0x08 / +0x0c (16 bits a pixel), x +0x10 to +0xdc, the depth
   +0x1c and its step +0x4c (re-read for each pixel). Like the binary it always does the first pixel,
   whatever the count. Evidence: 0x0100a820 - 0x0100a8b0. swv_RasterTriangleSetup picks it with flag 2
   clear; swv_SpanFillGouraud is its smooth-shaded sibling. */
void spanFillFlatDithered(Raster *raster)
{
  uint32 x = raster->field_10;
  uint16 *pixel = raster->field_08 + x;
  uint16 *depth = raster->field_0c + x;
  int32 count = raster->field_dc - (int32)x;
  const uint32 *dither = (const uint32 *)((uint8 *)raster + 0x148);
  uint32 slot = (x & 1) + (raster->field_04 & 1) * 2;
  uint32 colour = dither[slot] & 0xffff;
  uint32 toggle = (dither[slot ^ 1] ^ colour) & 0xffff;
  int32 z = raster->field_1c;

  for (;;) {
    if ((int32) * depth >= z >> 12) {
      *depth = (uint16)(z >> 12);
      *pixel = (uint16)colour;
    }
    if (--count <= 0)
      break;
    pixel++;
    depth++;
    colour ^= toggle;
    z += raster->field_4c;
  }
}

/* ==== 0x0100A8B4  (file offset 0x0A8B4)  swv_SpanFillGeneric ========================================= */
/* GUESS: name. The rasteriser's general untextured span routine, the default of
   swv_RasterTriangleSetup: the whole compositing state per pixel (JSR-184 1.1, CompositingMode),
   re-reading the flag words (+0x258) for every pixel. About half of all guest instructions in the
   game are spent here (khvcemu tools/gen_swerve_patch.py, tools/profile_state.py). Alpha threshold
   (+0x25c: draws where alpha >> 8 >= it, as CompositingMode.setAlphaThreshold), depth test (flag 0x20:
   the z-buffer's word >= depth >> 12) and depth write (flag 0x40), the blending (+0x268, the
   CompositingMode constants: 0x40 ALPHA dst + (src - dst) * a >> 8 below 0xff00; 0x41 ALPHA_ADD dst +
   src * a >> 8 below 0xff00, else dst + src; 0x42 MODULATE (src + 1) * (dst >> 8) >> 8; 0x43
   MODULATE_X2 src * (dst >> 8) >> 7; 0x44 REPLACE, and any other value, src; the colour and the alpha
   already there are read unless REPLACE, spread to the source's scale: red, green, blue << 11, << 5,
   << 11 of their RGB565 fields, the alpha byte << 8), the 2x2 dither offset and the clamp to RGB565
   as in swv_SpanFillGouraud, the alpha clamped to 0 .. 0xff00; colour write (flag 1) and alpha write
   (flag 0x800 with an alpha buffer +0x260, row stride +0x264, else the alpha byte goes to a local).
   The span: y +0x04, the colour and depth rows +0x08 / +0x0c, x +0x10 to +0xdc, depth +0x1c (step
   +0x4c), red, green, blue, alpha +0x38 .. +0x44 (steps +0x68 .. +0x74). Like the binary it always
   does the first pixel, whatever the count. Its fast paths: swv_SpanFillFlatDithered,
   swv_SpanFillGouraud, swv_SpanFillGouraudAlpha. Evidence: 0x0100a8b4 - 0x0100ac08 (`mov r9, sp` /
   `strb r1, [sp]` the local, `ldrne r2, [r0, #0x258]` / `tstne r2, #0x800` / `mla`, `cmp r1, lr, asr
   #8` / `bgt`, `cmpne r2, r10, asr #0xc` / `blt`, `tst r1, #0x40` / `strhne`, the `cmp r11, #0x44 ..
   #0x43` branches, `cmp r1, #0xff00` / `movgt`, `tst r4, #1` / `strh`, `strb r1, [r9]`, `addne r9,
   r9, #1`, the steps). */
void spanFillGeneric(Raster *raster)
{
  uint32 x = raster->field_10;
  uint32 dither = ((raster->field_04 & 1) + 1) ^ (x & 1) << 1;
  uint16 *pixel = raster->field_08 + x;
  uint16 *depth = raster->field_0c + x;
  int32 count = raster->field_dc - (int32)x;
  int32 red = raster->field_38;
  int32 z = raster->field_1c;
  int32 green = raster->field_3c;
  int32 blue = raster->field_40;
  int32 alpha = raster->field_44;
  uint8 localAlpha = 0;
  uint8 *alphaOut = &localAlpha;

  if (raster->field_260 != NULL && (raster->field_258 & 0x800) != 0)
    alphaOut = raster->field_260 + raster->field_264 * raster->field_04 + raster->field_10;
  for (;;) {
    if (raster->field_25c <= alpha >> 8) {
      uint32 flags = raster->field_258;

      if ((flags & 0x20) == 0 || (int32) * depth >= z >> 12) {
        int32 blending = raster->field_268;
        int32 r = red;
        int32 g = green;
        int32 b = blue;
        int32 a = alpha;

        if ((flags & 0x40) != 0)
          *depth = (uint16)(z >> 12);
        if (blending != 0x44) {
          uint32 dst = *pixel;
          int32 dst_r = (int32)((dst >> 11) << 11);
          int32 dst_g = (int32)((dst & 0x7e0) << 5);
          int32 dst_b = (int32)((dst & 0x1f) << 11);
          int32 dst_a = (int32) * alphaOut << 8;
          int32 weight = alpha >> 8;

          if (blending == 0x40) {
            if (alpha < 0xff00) {
              r = dst_r + ((red - dst_r) * weight >> 8);
              g = dst_g + ((green - dst_g) * weight >> 8);
              b = dst_b + ((blue - dst_b) * weight >> 8);
              a = dst_a + ((alpha - dst_a) * weight >> 8);
            }
          }
          else if (blending == 0x41) {
            if (alpha < 0xff00) {
              r = dst_r + (red * weight >> 8);
              g = dst_g + (green * weight >> 8);
              b = dst_b + (blue * weight >> 8);
              a = dst_a + (alpha * weight >> 8);
            }
            else {
              r = red + dst_r;
              g = green + dst_g;
              b = blue + dst_b;
              a = alpha + dst_a;
            }
          }
          else if (blending == 0x42) {
            r = (red + 1) * (dst_r >> 8) >> 8;
            g = (green + 1) * (dst_g >> 8) >> 8;
            b = (blue + 1) * (dst_b >> 8) >> 8;
            a = (alpha + 1) * (dst_a >> 8) >> 8;
          }
          else if (blending == 0x43) {
            r = red * (dst_r >> 8) >> 7;
            g = green * (dst_g >> 8) >> 7;
            b = blue * (dst_b >> 8) >> 7;
            a = alpha * (dst_a >> 8) >> 7;
          }
        }
        r = (int32)(dither + (uint32)(r >> 9)) >> 2;
        g = (int32)(dither + (uint32)(g >> 8)) >> 2;
        b = (int32)(dither + (uint32)(b >> 9)) >> 2;
        if (r < 0)
          r = 0;
        else if (r > 0x1f)
          r = 0x1f;
        if (g < 0)
          g = 0;
        else if (g > 0x3f)
          g = 0x3f;
        if (b < 0)
          b = 0;
        else if (b > 0x1f)
          b = 0x1f;
        if (a < 0)
          a = 0;
        else if (a > 0xff00)
          a = 0xff00;
        if ((raster->field_258 & 1) != 0)
          *pixel = (uint16)(r << 11 | g << 5 | b);
        *alphaOut = (uint8)(a >> 8);
      }
    }
    if (--count <= 0)
      break;
    dither ^= 2;
    depth++;
    pixel++;
    if (raster->field_260 != NULL && (raster->field_258 & 0x800) != 0)
      alphaOut++;
    z += raster->field_4c;
    red += raster->field_68;
    green += raster->field_6c;
    blue += raster->field_70;
    alpha += raster->field_74;
  }
}

/* ==== 0x0100AC0C  (file offset 0x0AC0C)  swv_SpanFillTexturedModulated =============================== */
/* GUESS: name. The rasteriser's span routine for textured triangles (unit 0 alone, an RGB or RGBA image)
   whose colour is not flat opaque white (swv_RasterTriangleSetup picks it; else swv_SpanFillTextured; the
   fields in swv_types.h): swv_SpanFillTextured's z-buffer scan, segments (flag 8 of +0x258, GUESS: affine,
   one segment; else +0x1f0 pixels with u / w and v / w times the reciprocal of w, swv_ReciprocalShifted
   0x2e / 0x28 / 0x1e, the last segment from the span's far end) and texel lookup, with the texel modulated
   by the interpolated colour (+0x38 .. +0x40, 16.16, steps +0x68 .. +0x70) and alpha (+0x44, step +0x74;
   JSR-184 1.1, Texture2D FUNC_MODULATE). A pixel that passes the z-buffer (its word >= depth >> 12) and
   the alpha threshold (+0x25c <= the alpha >> 8, times (texel alpha * 0x101 + (texel alpha >> 7)) >> 16
   with an alpha map) gets its depth written and the RGB565 product of each texel channel (in the top bits)
   and colour >> 8, >> 8; the colours are clamped to 0 .. 0xffff (a negative one to 0) first when the span
   has more than one pixel and flag 0x400 is clear, the products on the span's last pixel or with flag
   0x400. The remaining count drops per pixel; as the binary, a segment of 0 pixels would run 2^32 times.
   Evidence: 0x0100ac0c - 0x0100b184 (`tst r0, #8`, `bl 0x0102f468` with 0x2e / 0x28 / 0x1e, `smull` / `lsr
   #0x17` / `orr lsl #9` and `lsr #0x10` / `orr lsl #16` / `asr #0xe`, `mlalt r1, r5, r3, r1`, the `ldrh
   r3, [r0], #2` scan, the clamps with `bichs` and 0x0000ffff, `and r3, r1, #0xf800` / `and r3, r1, #0x7e0`
   / `lsl r1, r1, #0x1b`, the alpha `lsl r2, r0, #8` / `add r2, r2, r0, asr #7`, `cmp r0, r1` / `bgt`,
   `strh r3, [r6]`, `cmp r5, #1` / `tst r3, #0x400`, `orr r0, r0, r1, lsl #5`, `sub r5, r5, #1`, `subs r0,
   r0, #1` / `bne 0x0100af98`, `cmp r5, #0` / `bgt 0x0100add4`). Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void spanFillTexturedModulated(Raster *raster)
{
  int32 x = raster->field_10;
  int32 count = raster->field_dc - x;
  int32 z = raster->field_1c;
  uint16 *depth = raster->field_0c + x;
  uint16 *end = depth + count;
  const uint16 *scan = depth;
  int32 nearest = z;
  uint8 *unit = (uint8 * ) & raster->field_158;
  uint16 *pixel = raster->field_08 + x;
  int64 product;
  int32 segment = raster->field_1f0;
  int32 n, reciprocal, scale;
  int32 w = 0, uw = 0, vw = 0;
  int32 uLast = 0, vLast = 0, uNext = 0, vNext = 0, uEnd, vEnd;
  int32 uStep = 0, vStep = 0;
  int32 red, green, blue, alpha;
  int32 r, g, b, a;
  uint32 u, v, index, texel, coverage;

  if ((raster->field_258 & 8) != 0) {
    segment = count;
    v = (uint32)(raster->field_30 >> 7);
    u = (uint32)(raster->field_28 >> 7);
    uStep = raster->field_20c >> 7;
    vStep = raster->field_218 >> 7;
  }
  else {
    w = raster->field_208 + raster->field_20;
    reciprocal = swv::reciprocalShifted(raster->field_20, 0x2e);
    uw = raster->field_214 + raster->field_28;
    vw = raster->field_220 + raster->field_30;
    product = (int64)(int32)(raster->field_28 >> 7) * (int32)(reciprocal);
    uLast = (int32)(product >> 23);
    product = (int64)(int32)(raster->field_30 >> 7) * (int32)(reciprocal);
    vLast = (int32)(product >> 23);
    u = (uint32)uLast;
    v = (uint32)vLast;
  }
  if (raster->field_4c < 0)
    nearest = count * raster->field_4c + z;
  nearest >>= 12;
  if (scan >= end)
    return;
  while ((int32) * scan++ < nearest)
    if (scan >= end)
      return;
  red = raster->field_38;
  alpha = raster->field_44;
  green = raster->field_3c;
  blue = raster->field_40;
  if (count > 1 && (raster->field_258 & 0x400) == 0 &&
      ((uint32)red | (uint32)green | (uint32)blue) >= 0x10000) {
    if ((uint32)red >= 0x10000)
      red = (int32)(65535 & ~(uint32)(red >> 31));
    if ((uint32)green >= 0x10000)
      green = (int32)(65535 & ~(uint32)(green >> 31));
    if ((uint32)blue >= 0x10000)
      blue = (int32)(65535 & ~(uint32)(blue >> 31));
  }
  if (count <= 0)
    return;
  do {
    n = segment;
    if ((raster->field_258 & 8) == 0) {
      if (segment < count) {
        reciprocal = swv::reciprocalShifted(w >> 6, 0x28);
        scale = swv::reciprocalShifted(segment, 0x1e) + 0x4000;
        product = (int64)(int32)(uw >> 7) * (int32)(reciprocal);
        uLast = (int32)(product >> 23);
        product = (int64)(int32)(vw >> 7) * (int32)(reciprocal);
        vLast = (int32)(product >> 23);
        uNext = uLast;
        vNext = vLast;
        product = (int64)(int32)(uNext - (int32)u) * (int32)(scale);
        uStep = (int32)(product >> 16) >> 14;
        product = (int64)(int32)(vNext - (int32)v) * (int32)(scale);
        vStep = (int32)(product >> 16) >> 14;
      }
      else {
        segment = count;
        n = count;
        if (count > 1) {
          reciprocal = swv::reciprocalShifted((raster->field_e8 - raster->field_200) >> 6, 0x28);
          scale = swv::reciprocalShifted(count - 1, 0x1e) + 0x4000;
          product = (int64)(int32)((raster->field_f0 - raster->field_20c) >> 7) * (int32)(reciprocal);
          uEnd = (int32)(product >> 23);
          product = (int64)(int32)((raster->field_f8 - raster->field_218) >> 7) * (int32)(reciprocal);
          vEnd = (int32)(product >> 23);
          product = (int64)(int32)(scale) * (int32)(uEnd - uLast);
          uStep = (int32)(product >> 16) >> 14;
          product = (int64)(int32)(scale) * (int32)(vEnd - vLast);
          vStep = (int32)(product >> 16) >> 14;
        }
      }
    }
    do {
      if ((int32) * depth >= z >> 12) {
        index = ((u & 0xffff) >> (16 - *(uint32 *)(unit + 0x14))) + (((v & 0xffff) >> (16 - *(uint32 *)(unit + 0x18))) << *(uint32 *)(unit + 0x14));
        if (*(uint8 **)(unit + 0x30) != NULL)
          index = (*(uint8 **)(unit + 0x30))[index];
        texel = (*(uint16 **)(unit + 0x28))[index];
        a = alpha >> 8;
        if (*(uint8 **)(unit + 0x2c) != NULL) {
          coverage = (*(uint8 **)(unit + 0x2c))[index];
          a = (int32)((coverage * 0x101 + (coverage >> 7)) * (uint32)a) >> 16;
        }
        if (raster->field_25c <= a) {
          r = (int32)(texel & 0xf800) * (red >> 8);
          g = (int32)((texel & 0x7e0) << 5) * (green >> 8);
          b = (int32)((texel & 0x1f) << 11) * (blue >> 8);
          *depth = (uint16)(z >> 12);
          r >>= 8;
          g >>= 8;
          b >>= 8;
          if ((count == 1 || (raster->field_258 & 0x400) != 0) &&
              ((uint32)r | (uint32)g | (uint32)b) >= 0x10000) {
            if ((uint32)r >= 0x10000)
              r = (int32)(65535 & ~(uint32)(r >> 31));
            if ((uint32)g >= 0x10000)
              g = (int32)(65535 & ~(uint32)(g >> 31));
            if ((uint32)b >= 0x10000)
              b = (int32)(65535 & ~(uint32)(b >> 31));
          }
          *pixel = (uint16)((r >> 11) << 11 | (g >> 10) << 5 | b >> 11);
        }
      }
      depth++;
      z += raster->field_4c;
      count--;
      red += raster->field_68;
      green += raster->field_6c;
      blue += raster->field_70;
      alpha += raster->field_74;
      u += (uint32)uStep;
      v += (uint32)vStep;
      pixel++;
    } while (--n != 0);
    w += raster->field_208;
    u = (uint32)uNext;
    v = (uint32)vNext;
    uw += raster->field_214;
    vw += raster->field_220;
  } while (count > 0);
}

/* ==== 0x0100B18C  (file offset 0x0B18C)  swv_SpanFillGouraud ========================================= */
/* GUESS: name. The rasteriser's span routine for untextured, Gouraud-shaded, opaque triangles: red,
   green, blue (+0x38 / +0x3c / +0x40, 16.16, 1.0 = 0x10000) interpolated (steps +0x68 .. +0x70,
   re-read for each pixel), each with the 2x2 dither offset ((y & 1) + 1 ^ (x & 1) << 1, flipped by ^ 2
   a pixel) and clamped to RGB565; depth tested like swv_SpanFillFlatDithered (its flat-shaded
   sibling: the z-buffer's word >= depth >> 12, signed; then both are written). Like the binary it
   always does the first pixel, whatever the count. Profiled region 0x0100B1B8-0x0100B2A0 is its loop
   (tools/profile_state.py). Evidence: 0x0100b18c - 0x0100b27c (`eor r12, r2, r3, lsl #1` the dither,
   `ldmia r9, {r7, r8, r9}` the colour, `cmp r1, r4, asr #0xc` / `blt`, `add r1, r12, r7, asr #9` /
   `asr #2` (green `asr #8`), the `movlt` / `movgt` clamps, `sub r5, r5, #1` / `ldmiale`, the steps). */
void spanFillGouraud(Raster *raster)
{
  uint32 x = raster->field_10;
  uint32 dither = ((raster->field_04 & 1) + 1) ^ (x & 1) << 1;
  uint16 *pixel = raster->field_08 + x;
  uint16 *depth = raster->field_0c + x;
  int32 red = raster->field_38;
  int32 green = raster->field_3c;
  int32 blue = raster->field_40;
  int32 count = raster->field_dc - (int32)x;
  int32 z = raster->field_1c;

  for (;;) {
    if ((int32) * depth >= z >> 12) {
      int32 r = (int32)(dither + (uint32)(red >> 9)) >> 2;
      int32 g = (int32)(dither + (uint32)(green >> 8)) >> 2;
      int32 b = (int32)(dither + (uint32)(blue >> 9)) >> 2;

      *depth = (uint16)(z >> 12);
      if (r < 0)
        r = 0;
      else if (r > 0x1f)
        r = 0x1f;
      if (g < 0)
        g = 0;
      else if (g > 0x3f)
        g = 0x3f;
      if (b < 0)
        b = 0;
      else if (b > 0x1f)
        b = 0x1f;
      *pixel = (uint16)(r << 11 | g << 5 | b);
    }
    if (--count <= 0)
      break;
    depth++;
    dither ^= 2;
    pixel++;
    z += raster->field_4c;
    red += raster->field_68;
    green += raster->field_6c;
    blue += raster->field_70;
  }
}

/* ==== 0x0100B280  (file offset 0x0B280)  swv_RasterQuadBlit ========================================== */
/* GUESS: name. swv_RasterQuad's fast path for a screen-aligned quad (a Sprite3D, swvRenderer_DrawSprite3D)
   with one palettised texture: returns 0, drawing nothing, unless exactly one texture unit is in use (its
   format, +0x158 / +0x18c, not 0x5f), its blending is REPLACE (0xe4) with an RGB or RGBA image (99 / 100)
   and palette indices (+0x30 of the unit), the compositing is REPLACE (0x44), colour write is on and fog
   off (flags template +0x28c: 1, 0x200), alpha write (0x800) only without an alpha buffer (+0x260), and
   depth test and write (0x20, 0x40) both on or both off; then returns 1. The quad is vertex0 (x, y in 28.4
   fixed point: the first column and row rounded up), vertex1 (below it: the height) and vertex2 (beside
   it: the width); nothing is drawn for no rows or columns. Each pixel is the palette (unit +0x28) colour
   of the texel's index (+0x30, width +0x1c), with RGBA drawn only where its alpha (+0x2c) >= the threshold
   (+0x25c) and with depth only where the depth buffer (+0x2a0, a row +0x280 pixels) >= vertex0's z >> 12
   (16 bits; then written). The texture coordinates are unit 0's of the vertices (+0x1c, +0x20), times the
   image width / height (16.16). Scaled (the Sprite3D's isScaled; JSR-184 1.1, Sprite3D) steps them by the
   texture span over the quad (swv_SafeDivide); unscaled copies texel for texel, the quad cut to the
   image's size and mirrored (step -1) where the coordinates fall. Ghidra had written eight loops (scaled
   or not, RGBA or RGB, depth or not); the binary's are these with the tests fixed. Evidence: 0x0100b280 -
   0x0100badc (the unit loop `cmp r3, #0x5f`, `tst lr, #0x800` / `ldrne r2, [r4, #0x260]`, `cmp r0, #0xe4`,
   `cmp r0, #0x44`, `tst lr, #1` / `tst lr, #0x200`, `bics r0, r0, lr` / `tstne lr, #0x60`, `ldr r0, [r0,
   #0x188]`, `cmp r0, #0x63` / `cmpne r0, #0x64`, the `asr #4` and `add #0xf`, `cmp r1, #0` / `beq
   0x0100b744`, `bl 0x0102ed3c` twice, `mla sl, r5, lr, ip` / `ldrb r5, [sl, lr, asr #16]`, `movlt r5, r0`
   / `movlt r8, ip`, `mvnlt r2, #0` / `movge r2, #1`, `mlalt r0, r2, r5, r0` / `rsblt r0, r0, #0`, `ldrh
   r5, [r3]` / `cmp r5, r2` / `blo`, `cmp r5, fp` / `strhge r8, [r1]` / `strhge r2, [r3]`, `mov r0, #1`).
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
int32 Raster::quadBlit(int32 scaled)
{
  int32 found = -1;
  int32 i, k, n;
  uint32 flags = field_28c;
  uint8 *unit;
  const int32 *v0, *v1, *v2;
  int32 width, height, row, column, du, dv, u0, u, v;
  int32 textureWidth, textureHeight, uStep = 0, vStep = 0, step = 0, skip = 0;
  int32 alphaTest, depthTest;
  uint16 *pixel;
  uint16 *depth = NULL;
  uint16 z = 0;
  const uint8 *source = NULL;
  const uint8 *base;
  const uint16 *colours;
  const uint8 *alphas;
  uint32 index;

  for (i = 0; i < 2; i++)
    if (*(int32 *)((uint8 *)this + i * 0x34 + 0x158) != 0x5f) {
      if (found >= 0)
        return 0;
      found = i;
    }
  if (found < 0)
    return 0;
  if ((flags & 0x800) != 0 && field_260 != NULL)
    return 0;
  unit = (uint8 *)this + found * 0x34 + 0x158;
  if (*(int32 *)(unit + 4) != 0xe4 || field_268 != 0x44)
    return 0;
  if ((flags & 1) == 0 || (flags & 0x200) != 0)
    return 0;
  if ((~flags & 0x60) != 0 && (flags & 0x60) != 0)
    return 0;
  if (*(uint8 **)(unit + 0x30) == NULL)
    return 0;
  if (*(int32 *)unit != 99 && *(int32 *)unit != 100)
    return 0;
  v0 = field_290;
  v1 = field_294;
  v2 = field_298;
  height = (v1[1] - v0[1]) >> 4;
  width = (v2[0] - v0[0]) >> 4;
  row = (v0[1] + 0xf) >> 4;
  column = (v0[0] + 0xf) >> 4;
  if (width <= 0 || height <= 0)
    return 1;
  du = v2[7] - v0[7];
  dv = v1[8] - v0[8];
  textureWidth = *(int32 *)(unit + 0x1c);
  u0 = textureWidth * v0[7];
  textureHeight = *(int32 *)(unit + 0x20);
  v = textureHeight * v0[8];
  if (scaled != 0) {
    uStep = swv::safeDivide(du * textureWidth, width);
    vStep = swv::safeDivide(dv * textureHeight, height);
  }
  else {
    if (textureWidth < width)
      width = textureWidth;
    if (textureHeight < height)
      height = textureHeight;
    step = du < 0 ? -1 : 1;
    skip = dv < 0 ? -(step * width + textureWidth) : textureWidth - step * width;
    source = (const uint8 *)(*(const uint8 **)(unit + 0x30) + textureWidth * (v >> 16) + (u0 >> 16));
  }
  alphaTest = *(int32 *)unit == 100;
  depthTest = (field_28c & 0x60) != 0;
  pixel = (uint16 *)(pixels + field_288 * row) + column;
  colours = (const uint16 *)(*(const uint16 **)(unit + 0x28));
  alphas = (const uint8 *)(*(const uint8 **)(unit + 0x2c));
  if (depthTest) {
    depth = field_2a0 + row * field_280 + column;
    z = (uint16)(v0[2] >> 12);
  }
  for (n = height; n > 0; n--) {
    base = (const uint8 *)(*(const uint8 **)(unit + 0x30) + *(int32 *)(unit + 0x1c) * (v >> 16));
    u = u0;
    for (k = width; k > 0; k--) {
      if (!depthTest || *depth >= z) {
        index = scaled != 0 ? base[u >> 16] : *source;
        if (!alphaTest || (int32)alphas[index] >= field_25c) {
          *pixel = colours[index];
          if (depthTest)
            *depth = z;
        }
      }
      u += uStep;
      source += step;
      pixel++;
      if (depthTest)
        depth++;
    }
    v += vStep;
    source += skip;
    pixel = (uint16 *)((uint8 *)pixel + field_288 - width * 2);
    if (depthTest)
      depth += field_280 - width;
  }
  return 1;
}

/* ==== 0x0100BAE0  (file offset 0x0BAE0)  swv_RasterQuad ============================================== */
/* GUESS: name. Draws a quad of four raster vertices (0x3c bytes each; swv_RasterTriangle's): stores them
   in the rasteriser (+0x290 .. +0x29c) and lets swv_RasterQuadBlit draw it in one go when it can (with the
   Sprite3D's scaled flag, which this function only passes on in r1; Ghidra had dropped it); otherwise as
   two triangles, vertex0 vertex1 vertex2 and then vertex2 vertex1 vertex3 (swv_RasterTriangleSetup on the
   vertices kept on the stack). No return value (r0 is swv_RasterQuadBlit's, or what
   swv_RasterTriangleSetup leaves). Called by swvRenderer_DrawSprite3D (the renderer's vtable +0x30, a
   Sprite3D). Evidence: 0x0100bae0 - 0x0100bb64 (`ldr r0, [sp, #0x18]` / `ldr ip, [sp, #0x1c]` / `str r0,
   [r4, #0x298]` / `str ip, [r4, #0x29c]` / `str r2, [r4, #0x290]` / `str r3, [r4, #0x294]`, `bl
   0x0100b280` / `popne`, the copy loop 0x0100bb20 - 0x0100bb34, `bl 0x0100cf00`, `ldr r0, [sp, #8]` /
   `[sp, #4]` / `[sp, #0xc]` to +0x290 / +0x294 / +0x298, `bl 0x0100cf00`); swv_RasterQuadBlit reads r1
   (`cmp r1, #0` at 0x0100b3ec) before writing it. Verified against the binary under emulation (unicorn,
   callees stubbed): 3,000 cases, the same. */
void Raster::quad(int32 scaled, uint8 *vertex0, uint8 *vertex1, uint8 *vertex2, uint8 *vertex3)
{
  uint8 **vertices = (uint8 **)(&field_290);
  uint8 *saved[4];
  int32 k;

  vertices[2] = vertex2;
  vertices[3] = vertex3;
  vertices[0] = vertex0;
  vertices[1] = vertex1;
  if (quadBlit(scaled) != 0)
    return;
  for (k = 0; k < 4; k++)
    saved[k] = vertices[k];
  triangleSetup();
  vertices[0] = saved[2];
  vertices[1] = saved[1];
  vertices[2] = saved[3];
  triangleSetup();
}

/* ==== 0x0100BB68  (file offset 0x0BB68)  swv_SpanFillTexturedGeneric ================================= */
/* GUESS: name. The rasteriser's general span routine for textured triangles (swv_RasterTriangleSetup's
   default with flag 4; the fields in swv_types.h): every texture unit in use (+0x26c units, 0x34 bytes
   apart from +0x158; format 0x5f unused), each with its own perspective segments (+0x1f0 pixels a segment,
   the shortest unit's ending the run; u / w, v / w and w at +0x28 / +0x30 / +0x20 + 4 a unit, steps +0x214
   / +0x220 / +0x208, the far end +0xf0 / +0xf8 / +0xe8 less +0x20c / +0x218 / +0x200;
   swv_ReciprocalShifted 0x2e / 0x28 / 0x1e, a zero w >> 6 taken as 1) or flag 8 (GUESS: affine) one
   segment with steps +0x20c / +0x218 >> 7. Per pixel, where the depth test passes (flag 0x20: the
   z-buffer's word >= depth >> 12): each unit's texel (clamped to the edge, unit +0x24 0x80 / 0x100, else
   wrapped; width +0x1c, height +0x20; palette indices +0x30, colours +0x28, else the colour so far, alphas
   +0x2c as alpha * 0x101 + (alpha >> 7), else 0x10000) is combined into the interpolated colour (+0x38 ..
   +0x40) and alpha (+0x44) by its blending (unit +4; JSR-184 1.1, Texture2D: FUNC_ADD 0xe0 saturating,
   BLEND 0xe1 toward the blend colour unit +8 .. +0x10, DECAL 0xe2 by the texel alpha, MODULATE 0xe3,
   REPLACE 0xe4), the colour where the format has one (the table at 0x0104284C, by format - 0x5f:
   LUMINANCE, LUMINANCE_ALPHA, RGB, RGBA) and the alpha where it has one (0x01042834: ALPHA,
   LUMINANCE_ALPHA, RGBA), DECAL leaving it, REPLACE setting it, the rest multiplying. A pixel whose alpha
   >> 8 reaches the threshold (+0x25c) writes its depth (flag 0x40), takes the fog (flag 0x200: toward
   +0x270 .. +0x278 by fog +0x48 >> 3, 0 .. 0x1fff, / 0x2000), the compositing (+0x268, JSR-184 1.1
   CompositingMode: ALPHA 0x40 and ALPHA_ADD 0x41 with full alpha (0xff00) or not, MODULATE 0x42,
   MODULATE_X2 0x43, REPLACE 0x44 none) with the colour buffer and the alpha buffer byte (+0x260 row +0x264
   * y with flag 0x800, else a byte on the stack that each pixel writes and the next reads), the clamps to
   0 .. 0xffff on the last pixel or with flag 0x400, and writes the colour (flag 1) and the alpha byte. The
   two 6-word tables are copied to the stack first (`ldm` / `stm`). Evidence: 0x0100bb68 - 0x0100c78c (`add
   r0, pc, r0` = 0x01042834 / 0x0104284c and the `ldm` / `stm` pairs, the zeroed counts at sp + 0x30, `tst
   r0, #8`, `bl 0x0102f468` with 0x2e / 0x28 / 0x1e and `asrs` / `moveq r0, #1`, the minimum loop
   0x0100c144 - 0x0100c160, `tst ip, #0x20` / `ldrh` / `cmp r0, ip, asr #12`, the unit loop 0x0100c1f0 -
   0x0100c41c with `mvnhi r7, r7, asr #31`, `ldr sl, [sl, #-0x17c]` and the jump table `addls pc, pc, sl,
   lsl #2` on blend - 0xe0, `cmp ip, r3, asr #8`, `strh ip, [lr]`, `tst sb, #0x200` / `bichs ip, lr, ip,
   asr #31` with 8191, `cmp r8, #0x44` .. `#0x43`, `cmp r3, #0xff00`, the four clamps, `tst sb, #1` / `strh
   r0, [ip]`, `strb r0, [r7]`). Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases, the same. */
void spanFillTexturedGeneric(Raster *raster)
{
  int32 count = raster->field_dc - raster->field_10;
  int32 alphaUse[6], colourUse[6];
  int32 remaining[2], segment = count, n, first = 1;
  int32 u[2], v[2], w[2], uw[2], vw[2], uLast[2], vLast[2], uNext[2], vNext[2], uStep[2], vStep[2];
  int32 uEnd, vEnd, reciprocal, scale, units, i;
  int64 product;
  uint16 *pixel, *depth;
  uint8 noAlpha;
  uint8 *alphaOut;
  uint8 *unit;
  int32 z, red, green, blue, alpha, fog;
  int32 r, g, b, a, tr, tg, tb, ta, s, t, f, dr, dg, db, da;
  uint32 flags, destination, index;

  for (i = 0; i < 6; i++) {
    alphaUse[i] = TEXTURE_FORMAT_HAS_ALPHA[i];
    colourUse[i] = TEXTURE_FORMAT_HAS_COLOUR[i];
  }
  for (i = 0; i < raster->field_26c; i++) {
    remaining[i] = 0;
    uNext[i] = vNext[i] = 0;
    uLast[i] = vLast[i] = uw[i] = vw[i] = w[i] = u[i] = v[i] = uStep[i] = vStep[i] = 0;
  }
  if ((raster->field_258 & 8) != 0) {
    for (i = 0; i < raster->field_26c; i++) {
      unit = (uint8 *)raster + i * 0x34;
      if (*(int32 *)(unit + 0x158) != 0x5f) {
        u[i] = *(int32 *)((uint8 *)&raster->field_28 + i * 4) >> 7;
        v[i] = *(int32 *)((uint8 *)&raster->field_30 + i * 4) >> 7;
        uStep[i] = *(int32 *)(unit + 0x20c) >> 7;
        vStep[i] = *(int32 *)(unit + 0x218) >> 7;
      }
    }
  }
  else
    for (i = 0; i < raster->field_26c; i++) {
      unit = (uint8 *)raster + i * 0x34;
      if (*(int32 *)(unit + 0x1f0) < segment)
        segment = *(int32 *)(unit + 0x1f0);
      w[i] = *(int32 *)(unit + 0x208) + *(int32 *)((uint8 *)&raster->field_20 + i * 4);
      if (*(int32 *)(unit + 0x158) != 0x5f) {
        reciprocal = swv::reciprocalShifted(*(int32 *)((uint8 *)&raster->field_20 + i * 4), 0x2e);
        uw[i] = *(int32 *)((uint8 *)&raster->field_28 + i * 4) + *(int32 *)(unit + 0x214);
        vw[i] = *(int32 *)((uint8 *)&raster->field_30 + i * 4) + *(int32 *)(unit + 0x220);
        product = (int64)(int32)(*(int32 *)((uint8 *)&raster->field_28 + i * 4) >> 7) * (int32)(reciprocal);
        uLast[i] = (int32)(product >> 23);
        product = (int64)(int32)(*(int32 *)((uint8 *)&raster->field_30 + i * 4) >> 7) * (int32)(reciprocal);
        vLast[i] = (int32)(product >> 23);
        u[i] = uLast[i];
        v[i] = vLast[i];
      }
    }
  pixel = raster->field_08 + raster->field_10;
  noAlpha = 0;
  alphaOut = &noAlpha;
  if (raster->field_260 != NULL && (raster->field_258 & 0x800) != 0)
    alphaOut = raster->field_260 + raster->field_264 * raster->field_04 + raster->field_10;
  depth = raster->field_0c + raster->field_10;
  z = raster->field_1c;
  red = raster->field_38;
  green = raster->field_3c;
  blue = raster->field_40;
  alpha = raster->field_44;
  fog = raster->field_48;
  if (count > 1 && (raster->field_258 & 0x400) == 0 &&
      ((uint32)red | (uint32)green | (uint32)blue) >= 0x10000) {
    if ((uint32)red >= 0x10000)
      red = (int32)(65535 & ~(uint32)(red >> 31));
    if ((uint32)green >= 0x10000)
      green = (int32)(65535 & ~(uint32)(green >> 31));
    if ((uint32)blue >= 0x10000)
      blue = (int32)(65535 & ~(uint32)(blue >> 31));
  }
  if (count <= 0)
    return;
  do {
    n = segment;
    if ((raster->field_258 & 8) == 0) {
      for (i = 0; i < raster->field_26c; i++) {
        if (remaining[i] != 0)
          continue;
        unit = (uint8 *)raster + i * 0x34;
        if (first == 0) {
          w[i] += *(int32 *)(unit + 0x208);
          u[i] = uNext[i];
          v[i] = vNext[i];
          uw[i] += *(int32 *)(unit + 0x214);
          vw[i] += *(int32 *)(unit + 0x220);
        }
        remaining[i] = *(int32 *)(unit + 0x1f0);
        if (remaining[i] < count) {
          reciprocal = swv::reciprocalShifted(w[i] >> 6 != 0 ? w[i] >> 6 : 1, 0x28);
          scale = swv::reciprocalShifted(remaining[i], 0x1e) + 0x4000;
          product = (int64)(int32)(uw[i] >> 7) * (int32)(reciprocal);
          uLast[i] = (int32)(product >> 23);
          product = (int64)(int32)(vw[i] >> 7) * (int32)(reciprocal);
          vLast[i] = (int32)(product >> 23);
          uNext[i] = uLast[i];
          vNext[i] = vLast[i];
          product = (int64)(int32)(uNext[i] - u[i]) * (int32)(scale);
          uStep[i] = (int32)(product >> 16) >> 14;
          product = (int64)(int32)(vNext[i] - v[i]) * (int32)(scale);
          vStep[i] = (int32)(product >> 16) >> 14;
        }
        else {
          remaining[i] = count;
          if (count > 1) {
            reciprocal = (*(int32 *)((uint8 *)&raster->field_e8 + i * 4) - *(int32 *)(unit + 0x200)) >> 6;
            reciprocal = swv::reciprocalShifted(reciprocal != 0 ? reciprocal : 1, 0x28);
            scale = swv::reciprocalShifted(count - 1, 0x1e) + 0x4000;
            product = (int64)(int32)((*(int32 *)((uint8 *)&raster->field_f0 + i * 4) - *(int32 *)(unit + 0x20c)) >> 7) * (int32)(reciprocal);
            uEnd = (int32)(product >> 23);
            product = (int64)(int32)((*(int32 *)((uint8 *)&raster->field_f8 + i * 4) - *(int32 *)(unit + 0x218)) >> 7) * (int32)(reciprocal);
            vEnd = (int32)(product >> 23);
            product = (int64)(int32)(scale) * (int32)(uEnd - uLast[i]);
            uStep[i] = (int32)(product >> 16) >> 14;
            product = (int64)(int32)(scale) * (int32)(vEnd - vLast[i]);
            vStep[i] = (int32)(product >> 16) >> 14;
          }
        }
      }
      n = count;
      for (i = 0; i < raster->field_26c; i++)
        if (remaining[i] < n)
          n = remaining[i];
      for (i = 0; i < raster->field_26c; i++)
        remaining[i] -= n;
      segment = n;
      first = 0;
    }
    do {
      flags = raster->field_258;
      if ((flags & 0x20) == 0 || (int32) * depth >= z >> 12) {
        r = red;
        g = green;
        b = blue;
        a = alpha;
        units = raster->field_26c;
        for (i = 0; i < units; i++) {
          unit = (uint8 *)raster + i * 0x34 + 0x158;
          if (*(int32 *)unit == 0x5f)
            continue;
          s = u[i];
          t = v[i];
          if ((*(uint32 *)(unit + 0x24) & 0x80) != 0 && (uint32)s > 65535)
            s = ~(s >> 31);
          if ((*(uint32 *)(unit + 0x24) & 0x100) != 0 && (uint32)t > 65535)
            t = ~(t >> 31);
          index = (uint32)(*(int32 *)(unit + 0x1c) * ((*(int32 *)(unit + 0x20) * (t & 0xffff)) >> 16) + ((*(int32 *)(unit + 0x1c) * (s & 0xffff)) >> 16));
          if (*(uint8 **)(unit + 0x30) != NULL)
            index = (*(uint8 **)(unit + 0x30))[index];
          if (*(uint16 **)(unit + 0x28) == NULL) {
            tr = r;
            tg = g;
            tb = b;
          }
          else {
            destination = (*(uint16 **)(unit + 0x28))[index];
            tr = (int32)(destination & 0xf800);
            tg = (int32)((destination & 0x7e0) << 5);
            tb = (int32)((destination & 0x1f) << 11);
          }
          if (*(uint8 **)(unit + 0x2c) == NULL)
            ta = 0x10000;
          else {
            ta = (*(uint8 **)(unit + 0x2c))[index];
            ta = ta * 0x101 + (ta >> 7);
          }
          if (colourUse[*(int32 *)unit - 0x5f] != 0)
            switch (*(int32 *)(unit + 4)) {
            case 0xe0:
              r += tr;
              if (r >= 0x10000)
                r = 65535;
              g += tg;
              if (g >= 0x10000)
                g = 65535;
              b += tb;
              if (b >= 0x10000)
                b = 65535;
              break;
            case 0xe1:
              r += (tr >> 8) * (*(int32 *)(unit + 8) - r) >> 8;
              g += (tg >> 8) * (*(int32 *)(unit + 0xc) - g) >> 8;
              b += (tb >> 8) * (*(int32 *)(unit + 0x10) - b) >> 8;
              break;
            case 0xe2:
              r += (ta >> 8) * (tr - r) >> 8;
              g += (ta >> 8) * (tg - g) >> 8;
              b += (ta >> 8) * (tb - b) >> 8;
              break;
            case 0xe3:
              r = tr * (r >> 8) >> 8;
              g = tg * (g >> 8) >> 8;
              b = tb * (b >> 8) >> 8;
              break;
            case 0xe4:
              r = tr;
              g = tg;
              b = tb;
              break;
            }
          if (alphaUse[*(int32 *)unit - 0x5f] != 0 && *(int32 *)(unit + 4) != 0xe2)
            a = *(int32 *)(unit + 4) == 0xe4 ? ta : ta * (a >> 8) >> 8;
        }
        if (raster->field_25c <= a >> 8) {
          if ((flags & 0x40) != 0)
            *depth = (uint16)(z >> 12);
          flags = raster->field_258;
          if ((flags & 0x200) != 0) {
            f = fog >> 3;
            if ((uint32)f >= 0x2000)
              f = (int32)(8191 & ~(uint32)(f >> 31));
            r += f * (raster->field_270 - r) >> 13;
            g += f * (raster->field_274 - g) >> 13;
            b += f * (raster->field_278 - b) >> 13;
          }
          if (raster->field_268 != 0x44) {
            destination = *pixel;
            dr = (int32)(destination >> 11 << 11);
            dg = (int32)(destination << 5 & 0xfc00);
            db = (int32)((destination & 0x1f) << 11);
            da = *alphaOut << 8;
            switch (raster->field_268) {
            case 0x40:
              if (a < 0xff00) {
                r = dr + (a * ((r - dr) >> 8) >> 8);
                g = dg + (a * ((g - dg) >> 8) >> 8);
                b = db + (a * ((b - db) >> 8) >> 8);
                a = da + (a * ((a - da) >> 8) >> 8);
              }
              break;
            case 0x41:
              if (a < 0xff00) {
                f = a >> 8;
                r = dr + (r * f >> 8);
                g = dg + (g * f >> 8);
                b = db + (b * f >> 8);
                a = da + (a * f >> 8);
              }
              else {
                r += dr;
                g += dg;
                b += db;
                a += da;
              }
              break;
            case 0x42:
              r = (r + 1) * (dr >> 8) >> 8;
              g = (g + 1) * (dg >> 8) >> 8;
              b = (b + 1) * (db >> 8) >> 8;
              a = (a + 1) * (da >> 8) >> 8;
              break;
            case 0x43:
              r = r * (dr >> 7) >> 8;
              g = g * (dg >> 7) >> 8;
              b = b * (db >> 7) >> 8;
              a = a * (da >> 7) >> 8;
              break;
            }
          }
          if ((count == 1 || (flags & 0x400) != 0) &&
              ((uint32)r | (uint32)g | (uint32)b | (uint32)a) >= 0x10000) {
            if ((uint32)r >= 0x10000)
              r = (int32)(65535 & ~(uint32)(r >> 31));
            if ((uint32)g >= 0x10000)
              g = (int32)(65535 & ~(uint32)(g >> 31));
            if ((uint32)b >= 0x10000)
              b = (int32)(65535 & ~(uint32)(b >> 31));
            if ((uint32)a >= 0x10000)
              a = (int32)(65535 & ~(uint32)(a >> 31));
          }
          if ((flags & 1) != 0)
            *pixel = (uint16)((r >> 11) << 11 | (g >> 10) << 5 | b >> 11);
          *alphaOut = (uint8)(a >> 8);
        }
      }
      depth++;
      z += raster->field_4c;
      red += raster->field_68;
      green += raster->field_6c;
      blue += raster->field_70;
      alpha += raster->field_74;
      fog += raster->field_78;
      pixel++;
      if (raster->field_260 != NULL && (raster->field_258 & 0x800) != 0)
        alphaOut++;
      for (i = 0; i < raster->field_26c; i++) {
        u[i] += uStep[i];
        v[i] += vStep[i];
      }
      count--;
    } while (--n != 0);
  } while (count > 0);
}

/* ==== 0x0100C7A0  (file offset 0x0C7A0)  swv_SpanFillGouraudAlpha ==================================== */
/* GUESS: name. The rasteriser's span routine for alpha-blended, Gouraud-shaded, untextured triangles
   (swv_RasterTriangleSetup picks it for blending ALPHA, 0x40, with depth write off): red, green, blue
   (+0x38 / +0x3c / +0x40, 16.16, 1.0 = 0x10000) and alpha (+0x44, 0xff00 = opaque) are interpolated
   (steps +0x68 .. +0x74, re-read for each pixel). Below 0xff00 each channel is blended toward the
   pixel already there (spread back to the same scale): dst + (src - dst) * (alpha >> 8) >> 8. Then
   the 2x2 dither offset ((y & 1) + 1 ^ (x & 1) << 1, flipped by ^ 2 a pixel), the clamp to RGB565
   and the store, as in swv_SpanFillGouraud. The depth test (z >> 12 <= the z-buffer's word) as in
   its siblings, but the depth is never written. Like the binary it always does the first pixel,
   whatever the count. Evidence: 0x0100c7a0 - 0x0100c928. */
void spanFillGouraudAlpha(Raster *raster)
{
  uint32 x = raster->field_10;
  uint32 dither = ((raster->field_04 & 1) + 1) ^ (x & 1) << 1;
  uint16 *pixel = raster->field_08 + x;
  uint16 *depth = raster->field_0c + x;
  int32 red = raster->field_38;
  int32 green = raster->field_3c;
  int32 blue = raster->field_40;
  int32 count = raster->field_dc - (int32)x;
  int32 alpha = raster->field_44;
  int32 z = raster->field_1c;

  for (;;) {
    if (z >> 12 <= (int32) * depth) {
      int32 r = red;
      int32 g = green;
      int32 b = blue;

      if (alpha < 0xff00) {
        uint32 dst = *pixel;
        int32 weight = alpha >> 8;
        int32 dst_r = (int32)((dst >> 11) << 11);
        int32 dst_g = (int32)((dst & 0x7e0) << 5);
        int32 dst_b = (int32)((dst & 0x1f) << 11);

        r = dst_r + ((red - dst_r) * weight >> 8);
        g = dst_g + ((green - dst_g) * weight >> 8);
        b = dst_b + ((blue - dst_b) * weight >> 8);
      }
      r = (int32)(dither + (uint32)(r >> 9)) >> 2;
      b = (int32)(dither + (uint32)(b >> 9)) >> 2;
      g = (int32)(dither + (uint32)(g >> 8)) >> 2;
      if (r < 0)
        r = 0;
      else if (r > 0x1f)
        r = 0x1f;
      if (g < 0)
        g = 0;
      else if (g > 0x3f)
        g = 0x3f;
      if (b < 0)
        b = 0;
      else if (b > 0x1f)
        b = 0x1f;
      *pixel = (uint16)(r << 11 | g << 5 | b);
    }
    if (--count <= 0)
      break;
    pixel++;
    dither ^= 2;
    depth++;
    z += raster->field_4c;
    red += raster->field_68;
    green += raster->field_6c;
    blue += raster->field_70;
    alpha += raster->field_74;
  }
}

/* ==== 0x0100C92C  (file offset 0x0C92C)  swv_SpanFillTexturedBlended ================================= */
/* GUESS: name. The rasteriser's span routine for textured triangles (unit 0 alone, an RGB or RGBA image)
   blended into the colour buffer (swv_RasterTriangleSetup picks it; the fields in swv_types.h):
   swv_SpanFillTexturedModulated's z-buffer scan, segments, texel lookup and colour modulation, with the
   alpha (+0x44 >> 8, step +0x74) times the texel's coverage ((alpha * 0x101 + (alpha >> 7)) with an alpha
   map, 0x10000 until the first one is read, and kept from pixel to pixel), >> 8: a pixel that passes the
   z-buffer (no depth write here) and the threshold (+0x25c <= that >> 8) gets the modulated colour, or
   under 0xff00 the destination pixel moved toward it by that much (each channel dst + (a * ((src - dst) >>
   8) >> 8); JSR-184 1.1, CompositingMode ALPHA), clamped to 0 .. 0xffff on the span's last pixel or with
   flag 0x400. Evidence: 0x0100c92c - 0x0100ceec (`mov r1, #0x10000` / `str r1, [sp, #0x20]`, the segments
   as swv_SpanFillTextured's, `ldrh r3, [r0], #2` scan, `ldrb r1, [r1, r0]` / `lsl r2, r1, #8` / `add r2,
   r2, r1, asr #7` / `str r1, [sp, #0x20]`, `mul r0, ip, r0` / `asr r0, r0, #8` / `cmp ip, r0, asr #8` /
   `bgt`, `cmp r0, #0xff00` / `bge`, `ldrh ip, [fp]` / `lsr lr, ip, #0xb` / `and lr, #0xfc00, ip, lsl #5` /
   `lsl ip, ip, #0x1b`, `cmp r5, #1` / `tst r0, #0x400`, `strh r0, [fp]`, no store to the z-buffer).
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void spanFillTexturedBlended(Raster *raster)
{
  int32 x = raster->field_10;
  int32 count = raster->field_dc - x;
  int32 z = raster->field_1c;
  uint16 *depth = raster->field_0c + x;
  uint16 *end = depth + count;
  const uint16 *scan = depth;
  int32 nearest = z;
  uint8 *unit = (uint8 * ) & raster->field_158;
  uint16 *pixel = raster->field_08 + x;
  int64 product;
  int32 segment = raster->field_1f0;
  int32 n, reciprocal, scale;
  int32 w = 0, uw = 0, vw = 0;
  int32 uLast = 0, vLast = 0, uNext = 0, vNext = 0, uEnd, vEnd;
  int32 uStep = 0, vStep = 0;
  int32 red, green, blue, alpha;
  int32 r, g, b, a;
  int32 dr, dg, db;
  uint32 u, v, index, texel, destination;
  uint32 coverage = 0x10000;

  if ((raster->field_258 & 8) != 0) {
    segment = count;
    v = (uint32)(raster->field_30 >> 7);
    u = (uint32)(raster->field_28 >> 7);
    uStep = raster->field_20c >> 7;
    vStep = raster->field_218 >> 7;
  }
  else {
    w = raster->field_208 + raster->field_20;
    reciprocal = swv::reciprocalShifted(raster->field_20, 0x2e);
    uw = raster->field_214 + raster->field_28;
    vw = raster->field_220 + raster->field_30;
    product = (int64)(int32)(raster->field_28 >> 7) * (int32)(reciprocal);
    uLast = (int32)(product >> 23);
    product = (int64)(int32)(raster->field_30 >> 7) * (int32)(reciprocal);
    vLast = (int32)(product >> 23);
    u = (uint32)uLast;
    v = (uint32)vLast;
  }
  if (raster->field_4c < 0)
    nearest = count * raster->field_4c + z;
  nearest >>= 12;
  if (scan >= end)
    return;
  while ((int32) * scan++ < nearest)
    if (scan >= end)
      return;
  red = raster->field_38;
  alpha = raster->field_44;
  green = raster->field_3c;
  blue = raster->field_40;
  if (count > 1 && (raster->field_258 & 0x400) == 0 &&
      ((uint32)red | (uint32)green | (uint32)blue) >= 0x10000) {
    if ((uint32)red >= 0x10000)
      red = (int32)(65535 & ~(uint32)(red >> 31));
    if ((uint32)green >= 0x10000)
      green = (int32)(65535 & ~(uint32)(green >> 31));
    if ((uint32)blue >= 0x10000)
      blue = (int32)(65535 & ~(uint32)(blue >> 31));
  }
  if (count <= 0)
    return;
  do {
    n = segment;
    if ((raster->field_258 & 8) == 0) {
      if (segment < count) {
        reciprocal = swv::reciprocalShifted(w >> 6, 0x28);
        scale = swv::reciprocalShifted(segment, 0x1e) + 0x4000;
        product = (int64)(int32)(uw >> 7) * (int32)(reciprocal);
        uLast = (int32)(product >> 23);
        product = (int64)(int32)(vw >> 7) * (int32)(reciprocal);
        vLast = (int32)(product >> 23);
        uNext = uLast;
        vNext = vLast;
        product = (int64)(int32)(uNext - (int32)u) * (int32)(scale);
        uStep = (int32)(product >> 16) >> 14;
        product = (int64)(int32)(vNext - (int32)v) * (int32)(scale);
        vStep = (int32)(product >> 16) >> 14;
      }
      else {
        segment = count;
        n = count;
        if (count > 1) {
          reciprocal = swv::reciprocalShifted((raster->field_e8 - raster->field_200) >> 6, 0x28);
          scale = swv::reciprocalShifted(count - 1, 0x1e) + 0x4000;
          product = (int64)(int32)((raster->field_f0 - raster->field_20c) >> 7) * (int32)(reciprocal);
          uEnd = (int32)(product >> 23);
          product = (int64)(int32)((raster->field_f8 - raster->field_218) >> 7) * (int32)(reciprocal);
          vEnd = (int32)(product >> 23);
          product = (int64)(int32)(scale) * (int32)(uEnd - uLast);
          uStep = (int32)(product >> 16) >> 14;
          product = (int64)(int32)(scale) * (int32)(vEnd - vLast);
          vStep = (int32)(product >> 16) >> 14;
        }
      }
    }
    do {
      if ((int32) * depth >= z >> 12) {
        index = ((u & 0xffff) >> (16 - *(uint32 *)(unit + 0x14))) + (((v & 0xffff) >> (16 - *(uint32 *)(unit + 0x18))) << *(uint32 *)(unit + 0x14));
        if (*(uint8 **)(unit + 0x30) != NULL)
          index = (*(uint8 **)(unit + 0x30))[index];
        if (*(uint8 **)(unit + 0x2c) != NULL) {
          coverage = (*(uint8 **)(unit + 0x2c))[index];
          coverage = coverage * 0x101 + (coverage >> 7);
        }
        texel = (*(uint16 **)(unit + 0x28))[index];
        a = (int32)(coverage * (uint32)(alpha >> 8)) >> 8;
        if (raster->field_25c <= a >> 8) {
          r = (int32)(texel & 0xf800) * (red >> 8);
          g = (int32)((texel & 0x7e0) << 5) * (green >> 8);
          b = (int32)((texel & 0x1f) << 11) * (blue >> 8);
          r >>= 8;
          g >>= 8;
          b >>= 8;
          if (a < 0xff00) {
            destination = *pixel;
            dr = (int32)(destination >> 11 << 11);
            dg = (int32)(destination << 5 & 0xfc00);
            db = (int32)((destination & 0x1f) << 11);
            r = dr + (a * ((r - dr) >> 8) >> 8);
            g = dg + (a * ((g - dg) >> 8) >> 8);
            b = db + (a * ((b - db) >> 8) >> 8);
          }
          if ((count == 1 || (raster->field_258 & 0x400) != 0) &&
              ((uint32)r | (uint32)g | (uint32)b) >= 0x10000) {
            if ((uint32)r >= 0x10000)
              r = (int32)(65535 & ~(uint32)(r >> 31));
            if ((uint32)g >= 0x10000)
              g = (int32)(65535 & ~(uint32)(g >> 31));
            if ((uint32)b >= 0x10000)
              b = (int32)(65535 & ~(uint32)(b >> 31));
          }
          *pixel = (uint16)((r >> 11) << 11 | (g >> 10) << 5 | b >> 11);
        }
      }
      depth++;
      z += raster->field_4c;
      count--;
      red += raster->field_68;
      green += raster->field_6c;
      blue += raster->field_70;
      alpha += raster->field_74;
      u += (uint32)uStep;
      v += (uint32)vStep;
      pixel++;
    } while (--n != 0);
    w += raster->field_208;
    u = (uint32)uNext;
    v = (uint32)vNext;
    uw += raster->field_214;
    vw += raster->field_220;
  } while (count > 0);
}

/* ==== 0x0100CEF4  (file offset 0x0CEF4)  swv_RasterTriangle ========================================== */
/* GUESS: name. Draws a triangle: stores its three vertices' addresses in the rasteriser (+0x290, +0x294,
   +0x298; vertices of 0x3c bytes) and goes on to swv_RasterTriangleSetup. Evidence (0x0100cef4 -
   0x0100cefc): `add r12, r0, #0x290` / `stmia r12, {r1, r2, r3}` / `b 0x0100cf00`, a tail jump (Ghidra had
   pasted all of swv_RasterTriangleSetup in here). Called for each triangle of a fan
   (swvRenderer_ClipTriangle) and by swvRenderer_DrawSubmesh. */
void Raster::triangle(uint8 *vertex0, uint8 *vertex1, uint8 *vertex2)
{
  uint8 **vertices = (uint8 **)(&field_290);

  vertices[0] = vertex0;
  vertices[1] = vertex1;
  vertices[2] = vertex2;
  triangleSetup();   /* the binary: a tail jump */
}

/* ==== 0x0100CF00  (file offset 0x0CF00)  swv_RasterTriangleSetup ===================================== */
/* GUESS: name. Sets up the triangle whose vertices swv_RasterTriangle stored (+0x290 .. +0x298) and picks
   its span routine (+0x2b8) from the compositing state (JSR-184 1.1, CompositingMode; the fields in
   swv_types.h): swv_SpanFillGeneric by default, swv_SpanFillTexturedGeneric for textured triangles (flag
   4). The untextured fast paths need no alpha threshold (+0x25c), no alpha write, colour write and depth
   test: blending ALPHA (0x40) with depth write off gives swv_SpanFillGouraudAlpha; REPLACE (0x44) with
   depth write on calls swv_SetupFlatDither and gives swv_SpanFillFlatDithered with flag 2 clear (flat
   shading), swv_SpanFillGouraud with it set (smooth shading); all of them dither. The textured fast paths
   (swv_SpanFillTextured, swv_SpanFillTexturedModulated, swv_SpanFillTexturedBlended) need unit 0 alone
   (unit 1's +0x18c = 0x5f) with an RGB or RGBA image (+0x158 = 99 / 100, JSR-184 1.1 Image2D.RGB / RGBA).
   Called by swv_RasterTriangle (its tail jump) and twice by swv_RasterQuad. In detail: a vertex is x, y
   (+0 / +4, 28.4 fixed point: rows and columns are (v + 0xf) >> 4), z (+8), red, green, blue (+0xc ..
   +0x14, 16.16), alpha (+0x18) and the fog byte (+0x19, 0xff all fog; swvRaster_SetFog), and per texture
   unit two coordinates from +0x1c (0x10 bytes a unit). The flags (+0x258) start as +0x28c; with flags
   0x204 (fog, textured) and all three fog bytes 0xff (all fog), 0x204 is cleared and the colours set to
   the fog colour, +0x270 .. +0x278. Flag 0x400 (GUESS: colour clamping needed) is cleared, set for
   blending ALPHA_ADD (0x41) or MODULATE_X2 (0x43), a unit blending FUNC_ADD (0xe0), or (shading or
   texturing) a colour component that is 0 in all nine words' common bits or one of them 0x10000 or above;
   flag 2 is cleared when the vertices' colours agree (red and blue but the low 9 bits, green but the low
   8, alpha exactly), and a flat white opaque first vertex (three 0x10000, alpha 0xff) lets REPLACE /
   MODULATE (0xe3) texturing use swv_SpanFillTextured rather than swv_SpanFillTexturedModulated. Nothing is
   drawn when the triangle covers no column or no row. From the top vertex the back edge walks the vertices
   backwards (the span's end, +0xdc) and the front edge forwards (its start, +0x10); an edge's x steps
   (16.12 fixed point, + 0xfff) are dx times swv_ReciprocalShifted (dy, 0x14: 2^20 / dy) >> 8, both edges
   sharing one count of 3 vertex changes. The back edge also sets up the per-unit texture values (+0xe8 ..
   +0x140, fractions +0xe0 / +0xe4), the front edge the depth (+0x1c, steps +0x7c / +0xac from +0x1c0 /
   +0x1c4), colours (+0x38 .. +0x40, clamped to 0xffff untextured), alpha (+0x44, +0x48 with flag 0x200)
   and texture values (+0x20 .. +0xc0, fraction +0x14 / +0x18): the value at the first pixel centre (the
   gradient times the sub-pixel offset >> 4) and two steps per row, picked by the carry out of the x
   fraction. Each row (+4) inside the target (+0x284 rows, +0x280 columns) runs the span routine on the
   colour row +8 (+0x27c + +0x288 * row) and the depth row +0xc (+0x2a0 + +0x280 * row * 2), or
   swv_RasterClippedSpan when the span leaves the target; a span whose start is past its
   end ends the triangle. The texture products are signed 32 x 32 -> 64, summed (`smull` / `adds` / `adc`,
   MULTIPLY_SIGNED_WORDS / ADD_WORDS) and the bits 16..47 kept. Evidence: 0x0100cf00 - 0x0100dfc0 (the min
   / max loop with `strlt r5, [sp, #0x38]`, `subs r0, r1, r0, asr #4` / `cmpne r1, #0` / `popeq`, `bics r0,
   r0, r2` 0x204, the +0x19 `cmp r0, #0xff` chain, `bic r0, r0, #0x400` / `orr r2, r0, #2`, `cmp r3,
   #0xe0`, the `lsr #9` / `lsl #9` and `bic #0xff` colour compares, `cmp r3, #0x10000` / `mov r1, #0`, the
   and / or of the nine words / `cmpne r2, #0x10000` / `orrhs`, the span literals at 0x0100d220 -
   0x0100d37c and `bl 0x01004b54`, `mla r0, r2, r1, r0` / `bl 0x01020dec`, `mov r1, #3` / `str r1, [sp,
   #0x40]`, `bl 0x0102f468` with 0x14, `ldr r1, [pc, #0xb80]` 0xfff, the `smull` / `adds` / `adc` / `lsr
   #0x10` / `orr lsl #16`, `subs ip, r3, #0xff00` / `subsge ip, ip, #0xff` / `movge r3, lr` the clamp,
   `orrs r0, ip, r0` / `bmi`, `blx r1`, `cmp r1, r2` / `popgt` / `bllt 0x01006078`, the row steps at
   0x0100ddec - 0x0100dfa8). */
void Raster::triangleSetup()
{
  uint8 **vertices = (uint8 **)(&field_290);
  uint32 *flags = &field_258;
  int32 *row = (int32 * ) & field_04;
  int32 *values = &field_1c;
  const int32 *from, *to, *steps, *textureSteps;
  const uint8 *v0, *v1, *v2;
  uint8 *unit;
  int32 *out;
  int32 minX, maxX, minY, maxY, lastRow, backEnd, frontEnd, back, front, next, slope, k, i;
  int32 backStep = 0, backX = 0, frontStep = 0, frontX = 0, countdown = 3, notWhite = 1;
  int32 blend, format, dx, dy, startX, endX, fraction, colour;
  uint32 alignedX, state;
  int64 sum, product;

  front = 0;
  *flags = field_28c;
  minY = maxY = ((const int32 *)vertices[0])[1];
  minX = maxX = ((const int32 *)vertices[0])[0];
  for (k = 1; k < 3; k++) {
    from = (const int32 *)vertices[k];
    if (from[1] < minY) {
      minY = from[1];
      front = k;
    }
    if (from[1] > maxY)
      maxY = from[1];
    if (from[0] < minX)
      minX = from[0];
    if (from[0] > maxX)
      maxX = from[0];
  }
  backEnd = frontEnd = *row = minY + 0xf >> 4;
  back = front;
  lastRow = maxY + 0xf >> 4;
  if ((maxX + 0xf >> 4) == (minX + 0xf >> 4) || lastRow == backEnd)
    return;
  if ((~ * flags & 0x204) == 0 && vertices[0][0x19] == 0xff && vertices[1][0x19] == 0xff && vertices[2][0x19] == 0xff) {
    *flags &= ~(uint32)0x204;
    for (k = 0; k < 3; k++) {
      colour = *(int32 *)((uint8 *)&field_270 + k * 4);
      *(int32 *)(vertices[2] + 0xc + k * 4) = colour;
      *(int32 *)(vertices[1] + 0xc + k * 4) = colour;
      *(int32 *)(vertices[0] + 0xc + k * 4) = colour;
    }
  }
  *flags = (*flags & ~(uint32)0x400) | 2;
  blend = field_268;
  if (blend == 0x41 || blend == 0x43)
    *flags |= 0x400;
  for (k = 0; k < 2; k++)
    if (*(int32 *)((uint8 *)&field_15c + k * 0x34) == 0xe0)
      *flags |= 0x400;
  v1 = vertices[1];
  v0 = vertices[0];
  v2 = vertices[2];
  if ((*(const uint32 *)(v1 + 0xc) & ~(uint32)0x1ff) == (*(const uint32 *)(v0 + 0xc) & ~(uint32)0x1ff) &&
      (*(const uint32 *)(v2 + 0xc) & ~(uint32)0x1ff) == (*(const uint32 *)(v0 + 0xc) & ~(uint32)0x1ff) &&
      (*(const uint32 *)(v0 + 0x10) & ~(uint32)0xff) == (*(const uint32 *)(v1 + 0x10) & ~(uint32)0xff) &&
      (*(const uint32 *)(v2 + 0x10) & ~(uint32)0xff) == (*(const uint32 *)(v0 + 0x10) & ~(uint32)0xff) &&
      (*(const uint32 *)(v0 + 0x14) & ~(uint32)0x1ff) == (*(const uint32 *)(v1 + 0x14) & ~(uint32)0x1ff) &&
      (*(const uint32 *)(v2 + 0x14) & ~(uint32)0x1ff) == (*(const uint32 *)(v0 + 0x14) & ~(uint32)0x1ff) &&
      v0[0x18] == v1[0x18] && v0[0x18] == v2[0x18]) {
    *flags &= ~(uint32)2;
    if (*(const int32 *)(v0 + 0xc) == 0x10000 && *(const int32 *)(v0 + 0x10) == 0x10000 &&
        *(const int32 *)(v0 + 0x14) == 0x10000 && v0[0x18] == 0xff)
      notWhite = 0;
  }
  if ((*flags & 6) != 0 &&
      ((*(const uint32 *)(v0 + 0xc) & *(const uint32 *)(v0 + 0x10) & *(const uint32 *)(v0 + 0x14) &
        *(const uint32 *)(v1 + 0xc) & *(const uint32 *)(v1 + 0x10) & *(const uint32 *)(v1 + 0x14) &
        *(const uint32 *)(v2 + 0xc) & *(const uint32 *)(v2 + 0x10) & *(const uint32 *)(v2 + 0x14)) == 0 ||
       (*(const uint32 *)(v0 + 0xc) | *(const uint32 *)(v0 + 0x10) | *(const uint32 *)(v0 + 0x14) |
        *(const uint32 *)(v1 + 0xc) | *(const uint32 *)(v1 + 0x10) | *(const uint32 *)(v1 + 0x14) |
        *(const uint32 *)(v2 + 0xc) | *(const uint32 *)(v2 + 0x10) | *(const uint32 *)(v2 + 0x14)) >=
       0x10000))
    *flags |= 0x400;
  if ((*flags & 4) == 0) {
    spanRoutine = swv::spanFillGeneric;
    if (field_25c == 0 && (*flags & 1) != 0 &&
        (field_260 == 0 || (*flags & 0x800) == 0) && (*flags & 0x20) != 0) {
      if ((*flags & 0x40) == 0) {
        if (blend == 0x40)
          spanRoutine = swv::spanFillGouraudAlpha;
      }
      else if (blend == 0x44) {
        if ((*flags & 2) == 0)
          spanRoutine = swv::spanFillFlatDithered;
        else
          spanRoutine = swv::spanFillGouraud;
        setupFlatDither();
      }
    }
  }
  else {
    spanRoutine = swv::spanFillTexturedGeneric;
    format = field_158;
    if (format != 0x5f && field_18c == 0x5f && field_16c >= 0 &&
        field_170 >= 0 && (field_260 == 0 || (*flags & 0x800) == 0) &&
        (*flags & 0x20) != 0 && (*flags & 1) != 0 && (*flags & 0x200) == 0 &&
        (field_17c & 0x180) == 0 && (format == 99 || format == 100)) {
      if (blend == 0x44) {
        if ((*flags & 0x40) != 0) {
          if (field_15c == 0xe4)
            spanRoutine = swv::spanFillTextured;
          else if (field_15c == 0xe3) {
            if (notWhite)
              spanRoutine = swv::spanFillTexturedModulated;
            else
              spanRoutine = swv::spanFillTextured;
          }
        }
      }
      else if (format == 100 && blend == 0x40 && (*flags & 0x40) == 0 &&
               field_15c == 0xe3)
        spanRoutine = swv::spanFillTexturedBlended;
    }
  }
  field_08 = (uint16 *)(field_288 * *row + pixels);
  triangleGradients();
  field_0c = (uint16 *)((uint8 *)field_2a0 + field_280 * *row * 2);
  while (*row < lastRow) {
    if (backEnd <= *row)
      do {
        next = back < 1 ? 2 : back - 1;
        from = (const int32 *)vertices[back];
        to = (const int32 *)vertices[next];
        backEnd = to[1] + 0xf >> 4;
        if (*row < backEnd) {
          slope = (to[0] - from[0]) * swv::reciprocalShifted(to[1] - from[1], 0x14);
          backStep = slope >> 8;
          backX = 4095 + from[0] * 0x100;
          if ((from[1] & 0xf) != 0)
            backX += (int32)((uint32)backStep * (uint32)(0x10 - (from[1] & 0xf))) >> 4;
          if ((*flags & 4) != 0) {
            field_e4 = (uint32)backStep & 0xfff;
            slope >>= 20;
            field_e0 = (uint32)backX & 0xfff;
            dy = ((int32)(((((uint32)from[1] + 0xf) & ~(uint32)0xf) - (uint32)from[1]) << 16) >> 4) + 0x800;
            dx = ((int32)((((uint32)(backX >> 8) & ~(uint32)0xf) - (uint32)from[0]) << 16) >> 4) + 0x800;
            for (i = 0; i < field_26c; i++) {
              const int32 *coords = (const int32 *)(vertices[back] + i * 0x10 + 0x1c);

              unit = (uint8 *)this + i * 0x34;
              out = (int32 *)((uint8 *)this + i * 4);
              if ((*flags & 8) == 0) {
                sum = (int64)(int32)(*(int32 *)(unit + 0x200)) * (int32)(dx);
                product = (int64)(int32)(*(int32 *)(unit + 0x204)) * (int32)(dy);
                sum = sum + product;
                out[0xe8 / 4] = (int32)(sum >> 16) + *(int32 *)(unit + 0x1f4 + back * 4);
                sum = (int64)(int32)(*(int32 *)(unit + 0x1f4 + back * 4)) * (int32)(coords[0]);
                product = (int64)(int32)(*(int32 *)(unit + 0x210)) * (int32)(dy);
                sum = sum + product;
                product = (int64)(int32)(*(int32 *)(unit + 0x20c)) * (int32)(dx);
                sum = sum + product;
                out[0xf0 / 4] = (int32)(sum >> 16);
                sum = (int64)(int32)(*(int32 *)(unit + 0x1f4 + back * 4)) * (int32)(coords[1]);
                product = (int64)(int32)(*(int32 *)(unit + 0x21c)) * (int32)(dy);
                sum = sum + product;
                product = (int64)(int32)(*(int32 *)(unit + 0x218)) * (int32)(dx);
                sum = sum + product;
                out[0xf8 / 4] = (int32)(sum >> 16);
                out[0x118 / 4] = slope * *(int32 *)(unit + 0x200) + *(int32 *)(unit + 0x204);
                out[0x130 / 4] = out[0x118 / 4] + *(int32 *)(unit + 0x200);
              }
              else {
                sum = (int64)(int32)(*(int32 *)(unit + 0x20c)) * (int32)(dx);
                product = (int64)(int32)(*(int32 *)(unit + 0x210)) * (int32)(dy);
                sum = sum + product;
                out[0xf0 / 4] = (int32)(sum >> 16) + coords[0] * 0x80;
                sum = (int64)(int32)(*(int32 *)(unit + 0x218)) * (int32)(dx);
                product = (int64)(int32)(*(int32 *)(unit + 0x21c)) * (int32)(dy);
                sum = sum + product;
                out[0xf8 / 4] = (int32)(sum >> 16) + coords[1] * 0x80;
              }
              out[0x120 / 4] = slope * *(int32 *)(unit + 0x20c) + *(int32 *)(unit + 0x210);
              out[0x138 / 4] = out[0x120 / 4] + *(int32 *)(unit + 0x20c);
              out[0x128 / 4] = slope * *(int32 *)(unit + 0x218) + *(int32 *)(unit + 0x21c);
              out[0x140 / 4] = out[0x128 / 4] + *(int32 *)(unit + 0x218);
            }
          }
        }
        countdown--;
        back = next;
      } while (countdown > 0 && backEnd <= *row);
    if (frontEnd <= *row)
      do {
        next = front < 2 ? front + 1 : 0;
        to = (const int32 *)vertices[next];
        from = (const int32 *)vertices[front];
        frontEnd = to[1] + 0xf >> 4;
        if (*row < frontEnd) {
          slope = (to[0] - from[0]) * swv::reciprocalShifted(to[1] - from[1], 0x14);
          frontStep = slope >> 8;
          frontX = 4095 + from[0] * 0x100;
          if ((from[1] & 0xf) != 0)
            frontX += (int32)((uint32)frontStep * (uint32)(0x10 - (from[1] & 0xf))) >> 4;
          field_18 = (uint32)frontStep & 0xfff;
          slope >>= 20;
          field_14 = (uint32)frontX & 0xfff;
          dy = (int32)((((uint32)from[1] + 0xf) & ~(uint32)0xf) - (uint32)from[1]);
          alignedX = (uint32)(frontX >> 8) & ~(uint32)0xf;
          dx = (int32)(alignedX - (uint32)from[0]);
          field_7c = field_1c0 * slope + field_1c4;
          values[0] = from[2] + (field_1c0 * dx + dy * field_1c4 >> 4);
          field_ac = field_7c + field_4c;
          state = *flags;
          if ((state & 2) != 0) {
            colour = *(const int32 *)(vertices[front] + 0xc);
            if ((state & 4) == 0) {
              if (colour >= 0xffff)
                colour = 65535;
              field_38 = colour;
              colour = *(const int32 *)(vertices[front] + 0x10);
              if (colour >= 0xffff)
                colour = 65535;
              field_3c = colour;
              colour = *(const int32 *)(vertices[front] + 0x14);
              if (colour >= 0xffff)
                colour = 65535;
              field_40 = colour;
            }
            else {
              field_38 = colour;
              field_3c = *(const int32 *)(vertices[front] + 0x10);
              field_40 = *(const int32 *)(vertices[front] + 0x14);
            }
            field_44 = vertices[front][0x18] * 0x101 + (field_1e8 * dx + dy * field_1ec >> 4) + 0x80;
            for (i = 0; i < 3; i++)
              *(int32 *)((uint8 *)&field_38 + i * 4) += (*(int32 *)((uint8 *)&field_1c8 + i * 8) * dx + dy * *(int32 *)((uint8 *)this + 0x1cc + i * 8) >> 4) + 0x80;
            field_a4 = field_1e8 * slope + field_1ec;
            field_d4 = field_a4 + field_74;
            for (i = 0; i < 3; i++) {
              *(int32 *)((uint8 *)this + 0x98 + i * 4) = *(int32 *)((uint8 *)&field_1c8 + i * 8) * slope + *(int32 *)((uint8 *)this + 0x1cc + i * 8);
              *(int32 *)((uint8 *)this + 0xc8 + i * 4) = *(int32 *)((uint8 *)this + 0x98 + i * 4) + *(int32 *)((uint8 *)&field_68 + i * 4);
            }
          }
          if ((state & 0x200) != 0) {
            field_48 = vertices[front][0x19] * 0x101 + (field_1e0 * dx + dy * field_1e4 >> 4) + 0x80;
            field_a8 = field_1e0 * slope + field_1e4;
            field_d8 = field_a8 + field_78;
          }
          if ((state & 4) != 0) {
            dy = ((int32)(((((uint32)from[1] + 0xf) & ~(uint32)0xf) - (uint32)from[1]) << 16) >> 4) + 0x800;
            dx = ((int32)((alignedX - (uint32)from[0]) << 16) >> 4) + 0x800;
            for (i = 0; i < field_26c; i++) {
              const int32 *coords = (const int32 *)(vertices[front] + i * 0x10 + 0x1c);

              unit = (uint8 *)this + i * 0x34;
              out = (int32 *)((uint8 *)this + i * 4);
              if ((*flags & 8) == 0) {
                sum = (int64)(int32)(*(int32 *)(unit + 0x200)) * (int32)(dx);
                product = (int64)(int32)(*(int32 *)(unit + 0x204)) * (int32)(dy);
                sum = sum + product;
                out[0x20 / 4] = (int32)(sum >> 16) + *(int32 *)(unit + 0x1f4 + front * 4);
                sum = (int64)(int32)(*(int32 *)(unit + 0x1f4 + front * 4)) * (int32)(coords[0]);
                product = (int64)(int32)(*(int32 *)(unit + 0x210)) * (int32)(dy);
                sum = sum + product;
                product = (int64)(int32)(*(int32 *)(unit + 0x20c)) * (int32)(dx);
                sum = sum + product;
                out[0x28 / 4] = (int32)(sum >> 16);
                sum = (int64)(int32)(*(int32 *)(unit + 0x1f4 + front * 4)) * (int32)(coords[1]);
                product = (int64)(int32)(*(int32 *)(unit + 0x21c)) * (int32)(dy);
                sum = sum + product;
                product = (int64)(int32)(*(int32 *)(unit + 0x218)) * (int32)(dx);
                sum = sum + product;
                out[0x30 / 4] = (int32)(sum >> 16);
                out[0x80 / 4] = slope * *(int32 *)(unit + 0x200) + *(int32 *)(unit + 0x204);
                out[0xb0 / 4] = out[0x80 / 4] + *(int32 *)(unit + 0x200);
              }
              else {
                sum = (int64)(int32)(*(int32 *)(unit + 0x20c)) * (int32)(dx);
                product = (int64)(int32)(*(int32 *)(unit + 0x210)) * (int32)(dy);
                sum = sum + product;
                out[0x28 / 4] = (int32)(sum >> 16) + coords[0] * 0x80;
                sum = (int64)(int32)(*(int32 *)(unit + 0x218)) * (int32)(dx);
                product = (int64)(int32)(*(int32 *)(unit + 0x21c)) * (int32)(dy);
                sum = sum + product;
                out[0x30 / 4] = (int32)(sum >> 16) + coords[1] * 0x80;
              }
              out[0x88 / 4] = slope * *(int32 *)(unit + 0x20c) + *(int32 *)(unit + 0x210);
              out[0xb8 / 4] = out[0x88 / 4] + *(int32 *)(unit + 0x20c);
              out[0x90 / 4] = slope * *(int32 *)(unit + 0x218) + *(int32 *)(unit + 0x21c);
              out[0xc0 / 4] = out[0x90 / 4] + *(int32 *)(unit + 0x218);
            }
          }
        }
        countdown--;
        front = next;
      } while (countdown > 0 && frontEnd <= *row);
    startX = frontX >> 12;
    field_10 = startX;
    endX = backX >> 12;
    field_dc = endX;
    if ((field_284 - *row - 1 | *row) >= 0) {
      if ((endX - startX - 1 | startX | field_280 - endX) < 0) {
        if (endX < startX)
          return;
        if (startX < endX)
          clippedSpan();
      }
      else
        /* the span routine swv_RasterTriangleSetup picked (+0x2b8): swv_SpanFillGeneric,
           swv_SpanFillFlatDithered, swv_SpanFillGouraud, swv_SpanFillGouraudAlpha, swv_SpanFillTextured,
           swv_SpanFillTexturedGeneric, swv_SpanFillTexturedModulated or swv_SpanFillTexturedBlended */
        (*spanRoutine)(this);
    }
    field_08 = (uint16 *)((uint8 *)field_08 + field_288);
    *row += 1;
    frontX += frontStep;
    backX += backStep;
    fraction = field_14 + field_18;
    field_14 = (uint32)fraction & 0xfff;
    steps = (const int32 *)((uint8 *)this + (fraction >> 12) * 0x30 + 0x7c);
    values[0] += steps[0];
    field_0c = (uint16 *)((uint8 *)field_0c + field_280 * 2);
    values[10] += steps[10];
    if ((*flags & 2) != 0)
      for (i = 7; i < 10; i++)
        values[i] += steps[i];
    if ((*flags & 0x200) != 0)
      values[11] += steps[11];
    if ((*flags & 4) != 0) {
      fraction = field_e0 + field_e4;
      field_e0 = (uint32)fraction & 0xfff;
      textureSteps = (const int32 *)((uint8 *)this + (fraction >> 12) * 0x18 + 0x118);
      for (i = 0; i < field_26c; i++) {
        out = (int32 *)((uint8 *)this + i * 4);
        values[i + 3] += steps[i + 3];
        values[i + 5] += steps[i + 5];
        out[0xf0 / 4] += textureSteps[i + 2];
        out[0xf8 / 4] += textureSteps[i + 4];
        if ((*flags & 8) == 0) {
          values[i + 1] += steps[i + 1];
          out[0xe8 / 4] += textureSteps[i];
        }
      }
    }
  }
}

/* ==== 0x0100DFEC  (file offset 0x0DFEC)  swv_SpanFillTextured ======================================== */
/* Contains the textured span fill: profiled region 0x0100E2E0-0x0100E460, inner loop at 0x0100E31C
   (tools/profile_state.py, gen_swerve_patch.py). GUESS: name; the rasteriser's span routine for textured
   triangles with unit 0 alone (swv_RasterTriangleSetup picks it; the fields in swv_types.h). It first
   scans the z-buffer from the first x to the end (+0xdc) for a pixel the nearer end's depth (+0x1c, or the
   far end's when the step +0x4c is negative, >> 12) can pass, and returns when there is none. Then it
   fills the span from the first x in segments: flag 8 of +0x258 (GUESS: affine) gives one segment of the
   whole span with u, v (+0x28 / +0x30 >> 7) stepped by +0x20c / +0x218 >> 7; else the segments are +0x1f0
   pixels (GUESS: perspective), u and v at each segment end being the interpolated u / w and v / w (+0x28 /
   +0x30, steps +0x214 / +0x220) times the reciprocal of w (+0x20, step +0x208; swv_ReciprocalShifted with
   0x2e, then 0x28 of w >> 6), and the steps (end - start) times the reciprocal of the pixel count
   (swv_ReciprocalShifted with 0x1e, + 0x4000); the last segment uses the span's far end (+0xe8 - +0x200
   for w, +0xf0 - +0x20c, +0xf8 - +0x218 for u / v) and, as the binary, starts its next u, v from the
   previous segment's (stale) end. Texture unit 0 (+0x158): +0x14 / +0x18 the log2 width / height (u, v are
   16-bit fractions), +0x28 the RGB565 colours, +0x2c the alphas (bytes), +0x30 the palette indices (bytes,
   or none). A pixel is drawn where the z-buffer's word >= depth >> 12 (then both are written); with an
   alpha map and a threshold (+0x25c) only where (alpha * 0x101 + (alpha >> 7)) >> 8 >= the threshold. The
   fixed-point products are signed 32 x 32 -> 64 (`smull`, MULTIPLY_SIGNED_WORDS), the bits 23..54 kept for
   u, v and 16..47 (then >> 14) for the steps. Like the binary, a segment of 0 pixels would run 2^32 times
   (do-while on `subs`). Evidence: 0x0100dfec - 0x0100e48c (`mlalt r2, r11, r12, r2` / `asr #0xc`, the
   `ldrh r12, [r1], #2` scan, `tst r0, #8`, `bl 0x0102f468` with 0x2e / 0x28 / 0x1e, `smull` / `lsr #0x17`
   / `orr lsl #9` and `lsr #0x10` / `orr lsl #0x10` / `asr #0xe`, `cmpne r0, #0` the alpha loop, `subs r9,
   r9, #1` / `bne`, `cmp r11, #0` / `bgt 0x0100e144`). */
void spanFillTextured(Raster *raster)
{
  int32 x = raster->field_10;
  int32 z = raster->field_1c;
  int32 count = raster->field_dc - x;
  uint16 *depth = raster->field_0c + x;
  uint16 *end = depth + count;
  const uint16 *scan = depth;
  int32 nearest = z;
  uint8 *unit = (uint8 * ) & raster->field_158;
  uint16 *pixel;
  int64 product;
  int32 segment, n, reciprocal, scale;
  int32 w = 0, uw = 0, vw = 0;
  int32 uLast = 0, vLast = 0, uNext = 0, vNext = 0, uEnd, vEnd;
  int32 uStep = 0, vStep = 0;
  uint32 u, v, index;

  if (raster->field_4c < 0)
    nearest = count * raster->field_4c + z;
  nearest >>= 12;
  if (scan >= end)
    return;
  while ((int32) * scan++ < nearest)
    if (scan >= end)
      return;
  segment = raster->field_1f0;
  pixel = raster->field_08 + x;
  if ((raster->field_258 & 8) != 0) {
    segment = count;
    v = (uint32)(raster->field_30 >> 7);
    u = (uint32)(raster->field_28 >> 7);
    uStep = raster->field_20c >> 7;
    vStep = raster->field_218 >> 7;
  }
  else {
    w = raster->field_208 + raster->field_20;
    reciprocal = swv::reciprocalShifted(raster->field_20, 0x2e);
    uw = raster->field_214 + raster->field_28;
    vw = raster->field_220 + raster->field_30;
    product = (int64)(int32)(raster->field_28 >> 7) * (int32)(reciprocal);
    uLast = (int32)(product >> 23);
    product = (int64)(int32)(raster->field_30 >> 7) * (int32)(reciprocal);
    vLast = (int32)(product >> 23);
    u = (uint32)uLast;
    v = (uint32)vLast;
  }
  if (count <= 0)
    return;
  do {
    n = segment;
    if ((raster->field_258 & 8) == 0) {
      if (segment < count) {
        reciprocal = swv::reciprocalShifted(w >> 6, 0x28);
        scale = swv::reciprocalShifted(segment, 0x1e) + 0x4000;
        product = (int64)(int32)(uw >> 7) * (int32)(reciprocal);
        uLast = (int32)(product >> 23);
        product = (int64)(int32)(vw >> 7) * (int32)(reciprocal);
        vLast = (int32)(product >> 23);
        uNext = uLast;
        vNext = vLast;
        product = (int64)(int32)(uNext - (int32)u) * (int32)(scale);
        uStep = (int32)(product >> 16) >> 14;
        product = (int64)(int32)(vNext - (int32)v) * (int32)(scale);
        vStep = (int32)(product >> 16) >> 14;
      }
      else {
        n = count;
        segment = count;
        if (count > 1) {
          reciprocal = swv::reciprocalShifted((raster->field_e8 - raster->field_200) >> 6, 0x28);
          scale = swv::reciprocalShifted(count - 1, 0x1e) + 0x4000;
          product = (int64)(int32)((raster->field_f0 - raster->field_20c) >> 7) * (int32)(reciprocal);
          uEnd = (int32)(product >> 23);
          product = (int64)(int32)((raster->field_f8 - raster->field_218) >> 7) * (int32)(reciprocal);
          vEnd = (int32)(product >> 23);
          product = (int64)(int32)(scale) * (int32)(uEnd - uLast);
          uStep = (int32)(product >> 16) >> 14;
          product = (int64)(int32)(scale) * (int32)(vEnd - vLast);
          vStep = (int32)(product >> 16) >> 14;
        }
      }
    }
    count -= n;
    if (*(uint8 **)(unit + 0x2c) != NULL && raster->field_25c != 0)
      do {
        if ((int32) * depth >= z >> 12) {
          uint32 alpha;

          index = ((u & 0xffff) >> (16 - *(uint32 *)(unit + 0x14))) + (((v & 0xffff) >> (16 - *(uint32 *)(unit + 0x18))) << *(uint32 *)(unit + 0x14));
          if (*(uint8 **)(unit + 0x30) != NULL)
            index = (*(uint8 **)(unit + 0x30))[index];
          alpha = (*(uint8 **)(unit + 0x2c))[index];
          if (raster->field_25c <= (int32)(alpha * 0x101 + (alpha >> 7)) >> 8) {
            uint16 colour = (*(uint16 **)(unit + 0x28))[index];

            *depth = (uint16)(z >> 12);
            *pixel = colour;
          }
        }
        depth++;
        z += raster->field_4c;
        pixel++;
        u += (uint32)uStep;
        v += (uint32)vStep;
      } while (--n != 0);
    else
      do {
        if ((int32) * depth >= z >> 12) {
          *depth = (uint16)(z >> 12);
          index = ((u & 0xffff) >> (16 - *(uint32 *)(unit + 0x14))) + (((v & 0xffff) >> (16 - *(uint32 *)(unit + 0x18))) << *(uint32 *)(unit + 0x14));
          if (*(uint8 **)(unit + 0x30) != NULL)
            index = (*(uint8 **)(unit + 0x30))[index];
          *pixel = (*(uint16 **)(unit + 0x28))[index];
        }
        depth++;
        z += raster->field_4c;
        pixel++;
        u += (uint32)uStep;
        v += (uint32)vStep;
      } while (--n != 0);
    w += raster->field_208;
    u = (uint32)uNext;
    v = (uint32)vNext;
    uw += raster->field_214;
    vw += raster->field_220;
  } while (count > 0);
}

/* ==== 0x0100ECA0  (file offset 0x0ECA0)  swv_FillRect ================================================ */
/* GUESS: name. Fills a rectangle of the rasteriser's target with one RGB565 colour and, when there is
   an alpha buffer, the same rectangle of it with alpha. Clipped first: a negative x or y moves to 0
   (the width or height shrinking by as much), then the rectangle is cut at the target's width and
   height (+0x280 / +0x284); nothing is drawn unless x < width, w > 0, y < height and h > 0. The
   colour buffer +0x27c (row stride +0x288, in bytes), the alpha buffer +0x260 (row stride +0x264, a
   byte a pixel). Evidence: 0x0100eca0 - 0x0100ed80 (the three stack arguments ldmia'd from sp +
   0x18; Ghidra's flag tangle is the cmpgt chain at 0x0100ece4). Only caller: the Background clear
   swvRenderer_ClearBackground, for the strips around the background image or the whole viewport. */
void Raster::fillRect(int32 x, int32 y, int32 width, int32 height, uint16 colour, uint8 alpha)
{
  int32 target_width;
  int32 target_height;
  int32 stride;
  int32 alpha_stride;
  uint16 *pixel;
  uint8 *alpha_pixel;
  int32 row;
  int32 i;

  if (x < 0) {
    width += x;
    x = 0;
  }
  if (y < 0) {
    height += y;
    y = 0;
  }
  target_width = field_280;
  target_height = field_284;
  if (x + width > target_width)
    width = target_width - x;
  if (y + height > target_height)
    height = target_height - y;
  if (!(target_width > x && width > 0 && target_height > y && height > 0))
    return;
  stride = field_288;
  pixel = (uint16 *)(pixels + stride * y + x * 2);
  alpha_pixel = field_260;
  alpha_stride = field_264;
  if (alpha_pixel != NULL)
    alpha_pixel += alpha_stride * y + x;
  for (row = 0; row < height; row++) {
    for (i = 0; i < width; i++)
      *pixel++ = colour;
    pixel = (uint16 *)((uint8 *)pixel + stride - width * 2);
    if (alpha_pixel != NULL) {
      for (i = 0; i < width; i++)
        *alpha_pixel++ = alpha;
      alpha_pixel += alpha_stride - width;
    }
  }
}

/* ==== 0x01013440  (file offset 0x13440)  swv_RectIntersect =========================================== */
/* GUESS: name. Intersects the rectangle rect with clip, in place: when they overlap (both edges inclusive,
   x + width - 1 the right, y + height - 1 the bottom; signed compares) rect becomes their intersection and
   the result is 1; otherwise rect is set to 0, 0, 0, 0 and the result is 0. Callers: swvGraphics3D_SetClip
   (the target against the clip) and swvGraphics3D_ClipViewport (that against the viewport). Evidence:
   0x01013440 - 0x010134e8 (`ldmia r0, {r2, r3, r12}` / `ldmia r1, {r4, r5, r6}`, the `add` / `sub #1`
   edges, `cmp r2, r6` / `cmple r3, r1` / `bgt`, `cmp r12, r4` / `cmpge lr, r5` / `bge`, the `movlt` /
   `movgt` max and min, `stmia r0, {r2, r3}`, `sub` / `add #1` the sizes). */
int32 rectIntersect(SwvRect *rect, const SwvRect *clip)
{
  int32 x = rect->x;
  int32 y = rect->y;
  int32 right = rect->x + rect->width - 1;
  int32 bottom = rect->y + rect->height - 1;
  int32 clipRight = clip->x + clip->width - 1;
  int32 clipBottom = clip->y + clip->height - 1;
  int32 overlap = 0;

  if (x <= clipRight && y <= clipBottom && right >= clip->x && bottom >= clip->y) {
    if (x < clip->x)
      x = clip->x;
    if (y < clip->y)
      y = clip->y;
    if (right > clipRight)
      right = clipRight;
    if (bottom > clipBottom)
      bottom = clipBottom;
    rect->x = x;
    rect->y = y;
    rect->width = right - x + 1;
    rect->height = bottom - y + 1;
    overlap = 1;
  }
  else {
    rect->x = 0;
    rect->y = 0;
    rect->width = 0;
    rect->height = 0;
  }
  return overlap;
}

/* ==== 0x01020A28  (file offset 0x20A28)  swvRaster_SetCompositingMode ================================ */
/* GUESS: name. Loads a CompositingMode (swv_types.h, CompositingMode; JSR-184 1.1, CompositingMode) into
   the raster (swv_types.h, the raster): the blending (+0x2c to +0x268), the alpha threshold (+0x30, times
   65536.0, swv_ffix, >> 8, to +0x25c), the depth offset cleared (+0x2ac .. +0x2b4) and the depth test and
   write flags (0x20, 0x40 of the template +0x28c) cleared; with the depth buffer flag (+0x2a8) set, the
   depth write (+0x28) and test (+0x24) enables set them, and the depth offset factor and units (+0x34,
   +0x38) go to +0x2b0 / +0x2b4 as 16.16 (times 65536.0, + 0.5, swv_ffix), on (+0x2ac 1) when either is not
   0; last the colour write (+0x1c, flag 1) and the alpha write (+0x20, flag 0x800). Callers:
   swvRenderer_DrawSubmesh and swvRenderer_DrawSprite3D (the appearance's CompositingMode, else the
   renderer's default +0x9a8). Returns nothing. Evidence: 0x01020a28 - 0x01020b2c (`ldr r0, [r1, #0x2c]` /
   `str r0, [r4, #0x268]`, `bl 0x0103f604` / `bl 0x0103f490` / `asr r0, r0, #8` / `str r0, [r4, #0x25c]`,
   `bic r1, r0, #0x60`, `ldr r0, [r4, #0x2a8]` / `beq`, `orrne r0, r1, #0x40`, `orrne r0, r0, #0x20`, two
   `bl 0x0103f604` / `bl 0x0103eee8` / `bl 0x0103f490`, `cmpeq r0, #0` / `strne r0, [r4, #0x2ac]`, `bic r0,
   r0, #1` / `orrne r0, r0, #1`, `bic r0, r0, #0x800` / `orrne`). Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void Raster::setCompositingMode(const uint8 *mode)
{
  float scale = 65536.0f;
  int32 factor;
  int32 units;

  field_268 = *(const int32 *)(mode + 0x2c);
  field_25c = static_cast<int32>((*(const float *)(mode + 0x30) * scale)) >> 8;
  field_28c &= ~(uint32)0x60;
  field_2ac = 0;
  field_2b0 = 0;
  field_2b4 = 0;
  if (depthBufferEnabled != 0) {
    if (*(const int32 *)(mode + 0x28) != 0)
      field_28c |= 0x40;
    if (*(const int32 *)(mode + 0x24) != 0)
      field_28c |= 0x20;
    factor = static_cast<int32>(((*(const float *)(mode + 0x34) * scale) + 0.5f));
    field_2b0 = factor;
    units = static_cast<int32>(((*(const float *)(mode + 0x38) * scale) + 0.5f));
    field_2b4 = units;
    if (factor != 0 || units != 0)
      field_2ac = 1;
  }
  field_28c &= ~(uint32)1;
  if (*(const int32 *)(mode + 0x1c) != 0)
    field_28c |= 1;
  field_28c &= ~(uint32)0x800;
  if (*(const int32 *)(mode + 0x20) != 0)
    field_28c |= 0x800;
}

/* ==== 0x01020CC0  (file offset 0x20CC0)  swvRaster_SetFog ============================================ */
/* GUESS: name. Sets the software rasteriser's fog (swv_types.h, the software rasteriser's context) from
   the Fog fog: its colour (+0x1c; the alpha byte dropped, JSR-184 1.1, Fog.setColor: the high 8 bits are
   ignored) into +0x270 / +0x274 / +0x278, red, green and blue each as the byte << 8, and flag 0x200 (fog)
   set in the flags template (+0x28c, which swv_RasterTriangleSetup copies to +0x258); for no fog (NULL) or
   one whose mode (+0x2c) is 0x4f the flag is cleared. 0x4f (79) is not a JSR-184 mode (EXPONENTIAL 80,
   LINEAR 81; swvM3G_ReadFog takes only values strictly between 0x4f and 0x52, the constructor sets 0x51):
   GUESS, the engine's "no fog". The span routines then move each pixel's colour toward that colour by the
   fog value interpolated from the vertices' fog bytes (+0x19; 0xff all fog). The mode, density and
   distances are not read here (the vertex fog bytes carry them). Callers: swvRenderer_DrawSprite3D and
   swvRenderer_DrawSubmesh, with the renderer's rasteriser (+8) and an Appearance's fog (+0x24) or NULL;
   they check NULL and 0x4f themselves too. Evidence: 0x01020cc0 - 0x01020d08 (`cmp r1, #0` / `ldrne r3,
   [r1, #0x2c]` / `cmpne r3, #0x4f` / `biceq r1, r2, #0x200` / `streq r1, [r0, #0x28c]` / `bxeq lr`, `bic
   r1, r1, #0xff000000`, `and ip, r3, r1, lsr #8` / `str ip, [r0, #0x270]`, `and ip, r1, r3`, `and r1, r3,
   r1, lsl #8` / `str r1, [r0, #0x278]`, `str ip, [r0, #0x274]!` / `orr r1, r2, #0x200` / `str r1, [r0,
   #0x18]`; Ghidra's third and fourth arguments do not exist: r3 is loaded before it is read). */
void Raster::setFog(const Fog *fog)
{
  uint32 colour;

  if (fog != NULL && fog->mode != 0x4f) {
    colour = fog->colour & 0xffffff;
    field_270 = colour >> 8 & 0xff00;
    field_278 = colour << 8 & 0xff00;
    field_274 = colour & 0xff00;
    field_28c |= 0x200;
  }
  else
    field_28c &= ~(uint32)0x200;
}

/* ==== 0x01020DEC  (file offset 0x20DEC)  swv_RasterTriangleGradients ================================= */
/* GUESS: name. The per-pixel gradients of the triangle swv_RasterTriangleSetup draws (its only caller; the
   vertices +0x290 .. +0x298, swv_types.h). From the vertices' x and y (28.4) the doubled area >> 8 (at
   least 8 in size) and its reciprocal swv_ReciprocalShifted (area, 0x1e), less 1/512 of it, give four
   coefficients; a value with v0, v1, v2 then steps (dy1 (v2 - v0) - dy0 (v1 - v2)) r a pixel in x and (dx0
   (v1 - v2) - dx1 (v2 - v0)) r in y (signed 32 x 32 -> 64 products summed, bits 16..47; most >> 2). Smooth
   shading (flag 2): red, green, blue (+0x0c .. +0x14, clamped to 0xffff untextured) give +0x1c8 / +0x1cc,
   +0x1d0 / +0x1d4, +0x1d8 / +0x1dc (x / y; x again at +0x68 .. +0x70) and the alpha (byte * 0x101, + the
   top bit) +0x1e8 / +0x1ec (+0x74). Flat: unless the span routine (+0x2b8) is swv_SpanFillFlatDithered or
   swv_SpanFillTextured those twenty steps are cleared, and +0x38 .. +0x44 take the first vertex's colour
   and alpha. Fog (flag 0x200): the fog bytes * 0x101 give +0x1e0 / +0x1e4 (+0x78), or flag 0x200 is
   cleared when all three are 0. Textured (flag 4), per unit (+0x26c units, 0x34 bytes each from the
   raster): with flag 8 the coordinates (+0x1c / +0x20, 16 bytes a unit) << 5 give +0x20c / +0x210 and
   +0x218 / +0x21c (no >> 2); else, perspective, the three q (+0x28) are scaled together by powers of two
   into 0x400000 .. 0x800000 (+0x1f4 .. +0x1fc) and q, s q and t q give +0x200 / +0x204, +0x20c / +0x210,
   +0x218 / +0x21c (x not >> 2). The depth (+8) gives +0x1c0 / +0x1c4 (+0x4c). Perspective texturing (flags
   4 without 8) then sets per unit the span subdivision +0x1f0 = swv_ReciprocalShifted (|max z * q step >>
   15| or 1, 0xe) + 8, at most 0x96 (GUESS: the pixels between perspective divisions), and its multiples of
   the three x steps (+0x208, +0x214, +0x220), the steps >> 2. With the depth offset (+0x2ac; JSR-184 1.1,
   CompositingMode.setDepthOffset: factor +0x2b0, units +0x2b4) the three z move by (|dz/dx| + |dz/dy|)
   factor rounded up to 0x1000, plus units 16.16 rounded. Returns nothing (r0 the last z). Evidence:
   0x01020dec - 0x01021a68 (`mul r0, r7, r0` / `mla r0, sl, fp, r0` / `asr r0, r0, #8`, `add r1, r0, #7` /
   `cmp r1, #0xf` / `bhs`, `mov r1, #0x1e` / `bl 0x0102f468`, `sub r6, r0, r0, asr #9`, `tst r7, #2`, `subs
   ip, r2, #0xff00` / `subsge ip, ip, #0xff` / `movge r2, r3` the clamp, `smull` / `adds` / `adc` / `asr
   r0, r0, #2`, the span literals at 0x01021a70 / 0x01021a74, `tst r7, #0x200` / `biceq r0, r7, #0x200`,
   `cmp r3, #0x800000` / `asr #1`, `cmp r3, #0x4000` / `lsl #8`, `cmp r3, #0x400000` / `lsl #1`, `and r0,
   r0, #0xc` / `cmp r0, #4`, `mov r1, #0xe` / `bl 0x0102f468` / `cmp r0, #0x96`, `ldr r0, [r4, #0x2ac]`,
   `add r0, r0, #0xf00` / `add r0, r0, #0xff` / `lsr #0xc` / `lsl #0xc`, `add r1, r2, r1, lsl #12` / `add
   r0, r0, r1, asr #16`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000
   cases, the same. */
void Raster::triangleGradients()
{
  uint8 *v0 = (uint8 *)field_290;
  uint8 *v1 = (uint8 *)field_294;
  uint8 *v2 = (uint8 *)field_298;
  const int32 *p0;
  const int32 *p1;
  const int32 *p2;
  uint8 *unit;
  uint32 flags;
  int64 sum;
  int64 product;
  int32 dx0 = *(int32 *)v0 - *(int32 *)v2;
  int32 dx1 = *(int32 *)v1 - *(int32 *)v2;
  int32 dy0 = *(int32 *)(v0 + 4) - *(int32 *)(v2 + 4);
  int32 dy1 = *(int32 *)(v1 + 4) - *(int32 *)(v2 + 4);
  int32 area;
  int32 px0;
  int32 px1;
  int32 py0;
  int32 py1;
  int32 c0;
  int32 c1;
  int32 c2;
  int32 e0;
  int32 e1;
  int32 sw0;
  int32 sw1;
  int32 sw2;
  int32 tw0;
  int32 tw1;
  int32 tw2;
  int32 m;
  int32 i;
  int32 k;

  area = dy0 * dx1 + dy1 * -dx0 >> 8;
  if ((uint32)(area + 7) < 0xf)
    area = area < 0 ? -8 : 8;
  area = swv::reciprocalShifted(area, 0x1e);
  area = area - (area >> 9);
  product = (int64)(int32)(-area) * (int32)(dx0);
  py1 = (int32)(product >> 16);
  product = (int64)(int32)(-area) * (int32)(dx1);
  py0 = (int32)(product >> 16);
  product = (int64)(int32)(area) * (int32)(dy0);
  px1 = (int32)(product >> 16);
  product = (int64)(int32)(area) * (int32)(dy1);
  px0 = (int32)(product >> 16);
  flags = field_258;
  if ((flags & 2) != 0) {
    for (k = 0; k < 3; k++) {
      c0 = *(int32 *)(v0 + 0xc + k * 4);
      c1 = *(int32 *)(v1 + 0xc + k * 4);
      c2 = *(int32 *)(v2 + 0xc + k * 4);
      if ((flags & 4) == 0) {
        if (c0 >= 0xffff)
          c0 = 65535;
        if (c1 >= 0xffff)
          c1 = 65535;
        if (c2 >= 0xffff)
          c2 = 65535;
      }
      e0 = c2 - c0;
      e1 = c1 - c2;
      sum = (int64)(int32)(px0) * (int32)(e0);
      product = (int64)(int32)(px1) * (int32)(e1);
      sum = sum + product;
      *(int32 *)((uint8 *)&field_1c8 + k * 8) = (int32)(sum >> 16) >> 2;
      *(int32 *)((uint8 *)&field_68 + k * 4) = *(int32 *)((uint8 *)&field_1c8 + k * 8);
      sum = (int64)(int32)(py0) * (int32)(e0);
      product = (int64)(int32)(py1) * (int32)(e1);
      sum = sum + product;
      *(int32 *)((uint8 *)this + 0x1cc + k * 8) = (int32)(sum >> 16) >> 2;
    }
    c0 = v0[0x18] * 0x101 + (v0[0x18] * 0x101 >> 15);
    c1 = v1[0x18] * 0x101 + (v1[0x18] * 0x101 >> 15);
    c2 = v2[0x18] * 0x101 + (v2[0x18] * 0x101 >> 15);
    e0 = c2 - c0;
    e1 = c1 - c2;
    sum = (int64)(int32)(px0) * (int32)(e0);
    product = (int64)(int32)(px1) * (int32)(e1);
    sum = sum + product;
    field_1e8 = (int32)(sum >> 16) >> 2;
    field_74 = field_1e8;
    sum = (int64)(int32)(py0) * (int32)(e0);
    product = (int64)(int32)(py1) * (int32)(e1);
    sum = sum + product;
    field_1ec = (int32)(sum >> 16) >> 2;
  }
  else {
    if (spanRoutine != swv::spanFillFlatDithered &&
        spanRoutine != swv::spanFillTextured) {
      for (k = 0; k < 6; k++)
        *(int32 *)((uint8 *)&field_1c8 + k * 4) = 0;
      field_1e8 = 0;
      field_1ec = 0;
      for (k = 0; k < 4; k++) {
        *(int32 *)((uint8 *)&field_68 + k * 4) = 0;
        *(int32 *)((uint8 *)this + 0x98 + k * 4) = 0;
        *(int32 *)((uint8 *)this + 0xc8 + k * 4) = 0;
      }
    }
    for (k = 0; k < 3; k++) {
      c0 = *(int32 *)(v0 + 0xc + k * 4);
      if ((flags & 4) == 0 && c0 >= 0xffff)
        c0 = 65535;
      *(int32 *)((uint8 *)&field_38 + k * 4) = c0;
    }
    field_44 = v0[0x18] * 0x101 + (v0[0x18] >> 7);
  }
  if ((flags & 0x200) != 0) {
    c0 = v0[0x19] * 0x101;
    c1 = v1[0x19] * 0x101;
    c2 = v2[0x19] * 0x101;
    if ((c0 | c1 | c2) == 0)
      field_258 = flags & ~0x200u;
    else {
      e0 = c2 - c0;
      e1 = c1 - c2;
      sum = (int64)(int32)(px0) * (int32)(e0);
      product = (int64)(int32)(px1) * (int32)(e1);
      sum = sum + product;
      field_1e0 = (int32)(sum >> 16) >> 2;
      field_78 = field_1e0;
      sum = (int64)(int32)(py0) * (int32)(e0);
      product = (int64)(int32)(py1) * (int32)(e1);
      sum = sum + product;
      field_1e4 = (int32)(sum >> 16) >> 2;
    }
  }
  for (i = 0; i < field_26c; i++) {
    p0 = (const int32 *)(v0 + 0x1c + i * 0x10);
    p1 = (const int32 *)(v1 + 0x1c + i * 0x10);
    p2 = (const int32 *)(v2 + 0x1c + i * 0x10);
    unit = (uint8 *)this + i * 0x34;
    if ((field_258 & 4) == 0)
      continue;
    if ((field_258 & 8) != 0) {
      for (k = 0; k < 2; k++) {
        e0 = (p2[k] - p0[k]) << 5;
        e1 = (p1[k] - p2[k]) << 5;
        sum = (int64)(int32)(px0) * (int32)(e0);
        product = (int64)(int32)(px1) * (int32)(e1);
        sum = sum + product;
        *(uint32 *)(unit + 0x20c + k * 0xc) = (uint32)sum >> 16 | (uint32)(uint32)(sum >> 32) << 16;
        sum = (int64)(int32)(py0) * (int32)(e0);
        product = (int64)(int32)(py1) * (int32)(e1);
        sum = sum + product;
        *(uint32 *)(unit + 0x210 + k * 0xc) = (uint32)sum >> 16 | (uint32)(uint32)(sum >> 32) << 16;
      }
      continue;
    }
    c0 = p0[3];
    c1 = p1[3];
    c2 = p2[3];
    m = (c0 < 0 ? -c0 : c0) | (c1 < 0 ? -c1 : c1) | (c2 < 0 ? -c2 : c2);
    while (m > 0x800000) {
      m >>= 1;
      c0 >>= 1;
      c1 >>= 1;
      c2 >>= 1;
    }
    if (m > 0) {
      while (m < 0x4000) {
        m <<= 8;
        c0 <<= 8;
        c1 <<= 8;
        c2 <<= 8;
      }
      while (m < 0x400000) {
        m <<= 1;
        c0 <<= 1;
        c1 <<= 1;
        c2 <<= 1;
      }
    }
    *(int32 *)(unit + 0x1f4) = c0;
    *(int32 *)(unit + 0x1f8) = c1;
    *(int32 *)(unit + 0x1fc) = c2;
    e0 = c2 - c0;
    e1 = c1 - c2;
    sum = (int64)(int32)(px0) * (int32)(e0);
    product = (int64)(int32)(px1) * (int32)(e1);
    sum = sum + product;
    *(uint32 *)(unit + 0x200) = (uint32)sum >> 16 | (uint32)(uint32)(sum >> 32) << 16;
    sum = (int64)(int32)(py0) * (int32)(e0);
    product = (int64)(int32)(py1) * (int32)(e1);
    sum = sum + product;
    *(int32 *)(unit + 0x204) = (int32)(sum >> 16) >> 2;
    product = (int64)(int32)(p0[0]) * (int32)(c0);
    sw0 = (int32)(product >> 16);
    product = (int64)(int32)(p1[0]) * (int32)(c1);
    sw1 = (int32)(product >> 16);
    product = (int64)(int32)(p2[0]) * (int32)(c2);
    sw2 = (int32)(product >> 16);
    product = (int64)(int32)(p0[1]) * (int32)(c0);
    tw0 = (int32)(product >> 16);
    product = (int64)(int32)(p1[1]) * (int32)(c1);
    tw1 = (int32)(product >> 16);
    product = (int64)(int32)(p2[1]) * (int32)(c2);
    tw2 = (int32)(product >> 16);
    e0 = sw2 - sw0;
    e1 = sw1 - sw2;
    sum = (int64)(int32)(px0) * (int32)(e0);
    product = (int64)(int32)(px1) * (int32)(e1);
    sum = sum + product;
    *(uint32 *)(unit + 0x20c) = (uint32)sum >> 16 | (uint32)(uint32)(sum >> 32) << 16;
    sum = (int64)(int32)(py0) * (int32)(e0);
    product = (int64)(int32)(py1) * (int32)(e1);
    sum = sum + product;
    *(int32 *)(unit + 0x210) = (int32)(sum >> 16) >> 2;
    e0 = tw2 - tw0;
    e1 = tw1 - tw2;
    sum = (int64)(int32)(px0) * (int32)(e0);
    product = (int64)(int32)(px1) * (int32)(e1);
    sum = sum + product;
    *(uint32 *)(unit + 0x218) = (uint32)sum >> 16 | (uint32)(uint32)(sum >> 32) << 16;
    sum = (int64)(int32)(py0) * (int32)(e0);
    product = (int64)(int32)(py1) * (int32)(e1);
    sum = sum + product;
    *(int32 *)(unit + 0x21c) = (int32)(sum >> 16) >> 2;
  }
  e0 = *(int32 *)(v2 + 8) - *(int32 *)(v0 + 8);
  e1 = *(int32 *)(v1 + 8) - *(int32 *)(v2 + 8);
  sum = (int64)(int32)(px0) * (int32)(e0);
  product = (int64)(int32)(px1) * (int32)(e1);
  sum = sum + product;
  field_1c0 = (int32)(sum >> 16) >> 2;
  field_4c = field_1c0;
  sum = (int64)(int32)(py0) * (int32)(e0);
  product = (int64)(int32)(py1) * (int32)(e1);
  sum = sum + product;
  field_1c4 = (int32)(sum >> 16) >> 2;
  if ((field_258 & 0xc) == 4) {
    m = *(int32 *)(v0 + 8);
    if (*(int32 *)(v1 + 8) > m)
      m = *(int32 *)(v1 + 8);
    if (*(int32 *)(v2 + 8) > m)
      m = *(int32 *)(v2 + 8);
    for (i = 0; i < field_26c; i++) {
      unit = (uint8 *)this + i * 0x34;
      product = (int64)(int32)(m) * (int32)(*(int32 *)(unit + 0x200));
      k = (int32)(product >> 16) >> 15;
      if (k < 0)
        k = -k;
      if (k == 0)
        k = 1;
      k = swv::reciprocalShifted(k, 0xe) + 8;
      if (k > 0x96)
        k = 0x96;
      *(int32 *)(unit + 0x1f0) = k;
      *(int32 *)(unit + 0x208) = k * *(int32 *)(unit + 0x200) >> 2;
      *(int32 *)(unit + 0x214) = k * *(int32 *)(unit + 0x20c) >> 2;
      *(int32 *)(unit + 0x220) = k * *(int32 *)(unit + 0x218) >> 2;
      *(int32 *)(unit + 0x20c) = *(int32 *)(unit + 0x20c) >> 2;
      *(int32 *)(unit + 0x218) = *(int32 *)(unit + 0x218) >> 2;
      *(int32 *)(unit + 0x200) = *(int32 *)(unit + 0x200) >> 2;
    }
  }
  if (field_2ac != 0) {
    m = 0;
    if (field_2b0 != 0) {
      c0 = field_1c0;
      c1 = field_1c4;
      product = (int64)(int32)((c0 < 0 ? -c0 : c0) + (c1 < 0 ? -c1 : c1)) * (int32)(field_2b0);
      m = (int32)((((uint32)product >> 16 | (uint32)(uint32)(product >> 32) << 16) + 0xfff) & 0xfffff000);
    }
    m += (int32)(0x8000 + ((uint32)field_2b4 << 12)) >> 16;
    *(int32 *)(v0 + 8) += m;
    *(int32 *)(v1 + 8) += m;
    *(int32 *)(v2 + 8) += m;
  }
}

/* ==== 0x01021AAC  (file offset 0x21AAC)  swvRaster_SetDepthBufferEnabled ============================= */
/* A routine Ghidra has no function for (ghidra_scripts/CreateHandWrittenFunctions.java creates it; it
   follows swvGraphics3D_SetTargetHintsValue's `bx r2`), reached only by swvRenderer_BindGraphics3D's tail
   jump; written from its disassembly (0x01021aac - 0x01021ab0). GUESS: name. Sets the raster's depth
   buffer flag (+0x2a8) to the Graphics3D's +0x9c, which swvGraphics3D_SetTargetHintsValue stores with the
   hint bits 2 (+0xa0) and 4 (+0xa4) (GUESS: the depthBuffer flag of JSR-184 1.1,
   Graphics3D.bindTarget(target, depthBuffer, hints), with the ANTIALIAS and DITHER hints).
   swvRaster_SetCompositingMode reads it: when set, the raster's depth test (flag 0x20) and depth write
   (0x40) follow the CompositingMode (its +0x24, +0x28) and its depth offset goes to +0x2b0 / +0x2b4; when
   clear, no depth work. Evidence: `str r1, [r0, #0x2a8]` / `bx lr`. */
void Raster::setDepthBufferEnabled(int32 enabled)
{
  depthBufferEnabled = enabled;
}

/* ==== 0x0102329C  (file offset 0x2329C)  swvRaster_SetImageTexture =================================== */
/* GUESS: name. Loads the image (an Image2D) into texture unit 0 of the raster (swv_types.h, the raster:
   unit 0 at +0x158, 0x34 bytes) and turns unit 1 off (+0x18c 0x5f, its +0x1b4 .. +0x1bc 0), the sibling
   of swvRaster_SetTexture for a bare image: +0x26c 1 (one unit in use; 0, and flag 4 cleared from the
   template +0x28c, for a NULL image, though the image's vtable is called anyway), +0x174 / +0x178 the
   width and height (its engine vtable +0x24 / +0x28), +0x16c / +0x170 their log2 (both -1 unless both are
   powers of two), without a palette (+0x2c -1, or the data +0x20 + +0x2c 0) +0x188 0 and +0x180 the
   pixels (vtable +0x30), with one +0x188 the indices (vtable +0x30) and +0x180 the palette; +0x184 the
   alpha plane (swvImage2D_AlphaPlane), +0x15c REPLACE (0xe4), +0x158 the format (+0x40, as it is, where
   swvRaster_SetTexture asks swvImage2D_StorageFormat), +0x17c 0 (no clamping), and the template flags
   +0x28c | 0xc (4 textured, 8 GUESS: affine). Callers: the Background clear swvRenderer_ClearBackground
   (for swvRaster_DrawBackgroundImage) and the renderer's vtable +0x30 swvRenderer_DrawSprite3D. Returns
   nothing. Evidence: 0x0102329c - 0x0102341c (`mov r0, #0x5f` / `str r0, [r6, #0x18c]`, `str r8, [r6,
   #0x1b4]` .. `#0x1bc]`, `str sb, [r6, #0x26c]`, `cmp r5, #0` / `bic r0, r0, #4`, the `blx` at +0x24 /
   +0x28 / +0x30, the log2 loops `asr r1, r1, #1`, `cmp r7, sb, lsl r1` / `cmpeq r0, sb, lsl r1`, `cmn r0,
   #1` / `adds r0, r1, r0`, `bl 0x01011bb4`, `mov r0, #0xe4`, `ldr r0, [r5, #0x40]`,
   `orr r0, r0, #0xc`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000
   cases, the same. */
void Raster::setImageTexture(Image2D *image)
{
  uint8 *state = (uint8 * ) & field_158;
  int32 width;
  int32 height;
  int32 palette;
  int32 i;

  field_18c = 0x5f;
  field_1b4 = 0;
  field_1b8 = 0;
  field_1bc = 0;
  field_26c = 1;
  if (image == NULL) {
    field_26c = 0;
    field_28c &= ~(uint32)4;
  }
  width = image->getWidth();
  height = image->getHeight();
  *(int32 *)(state + 0x1c) = width;
  *(int32 *)(state + 0x14) = 0;
  for (i = width; i > 1; i >>= 1)
    (*(int32 *)(state + 0x14))++;
  *(int32 *)(state + 0x20) = height;
  *(int32 *)(state + 0x18) = 0;
  for (i = height; i > 1; i >>= 1)
    (*(int32 *)(state + 0x18))++;
  if (width != (int32)((uint32)1 << *(int32 *)(state + 0x14))
      || height != (int32)((uint32)1 << *(int32 *)(state + 0x18))) {
    *(int32 *)(state + 0x14) = -1;
    *(int32 *)(state + 0x18) = -1;
  }
  palette = image->paletteOffset;
  if (palette == -1 || image->data.items + palette == 0) {
    *(int32 *)(state + 0x30) = 0;
    *(int32 *)(state + 0x28) = (int32)(image->indices());
  }
  else {
    *(int32 *)(state + 0x30) = (int32)(image->indices());
    palette = image->paletteOffset;
    *(int32 *)(state + 0x28) = palette != -1 ? (int32)(image->data.items + palette) : 0;
  }
  *(uint8 **)(state + 0x2c) = image->alphaPlane();
  *(int32 *)(state + 4) = 0xe4;
  *(int32 *)state = image->format;
  *(int32 *)(state + 0x24) = 0;
  field_28c |= 0xc;
}

/* ==== 0x010236C4  (file offset 0x236C4)  swvRaster_SetTexture ======================================== */
/* GUESS: name. Loads a texture unit of the raster (swv_types.h, the raster: unit 0 at +0x158, unit 1 at
   +0x18c, 0x34 bytes each) from the Texture2D texture (NULL allowed), the sibling of
   swvRaster_SetImageTexture; mode is the PolygonMode's packed mode (the renderer's +0x354). A unit outside
   0 .. 1 is passed over. Without a texture or its image (+0x2c) the unit is turned off (+0 0x5f, its +0x28
   .. +0x30 0). Otherwise from the image: +0x1c / +0x20 the width and height (its engine vtable +0x24 /
   +0x28), +0x14 / +0x18 their log2 (both -1 unless both are powers of two), without a palette (+0x2c -1,
   or the data +0x20 + +0x2c 0) +0x30 0 and +0x28 the pixels (vtable +0x30), with one +0x30 the indices
   (vtable +0x30) and +0x28 the palette, +0x2c the alpha plane (swvImage2D_AlphaPlane), +0 the format it is
   stored in (swvImage2D_StorageFormat); from the texture: +4 the blending (+0x28; MODULATE 0xe3 without
   one), +8 .. +0x10 the blend colour's red, green, blue (+0x24), each the byte << 8, +0x24 0x80 / 0x100
   for WRAP_CLAMP (0xf0) in S / T (+0x30 / +0x34); the template flags (+0x28c) get 4 (textured) and 8 set
   unless mode has 0x400 (PolygonMode setPerspectiveCorrectionEnable; GUESS: 8 affine texturing). Last
   +0x26c the units in use (one past the last one on), and with none flag 4 cleared (after turning a unit
   off). Its caller is swvRenderer_DrawSubmesh, for each unit. Returns nothing. Evidence: 0x010236c4 -
   0x01023940 (`cmp r1, #2` / `popge`, `cmp r1, #0` / `poplt`, `add r0, r1, r1, lsl #2` / `add r0, r0, r1,
   lsl #3` the 0x34, `ldrne r6, [r7, #0x2c]`, `mov r0, #0x5f` / `str r0, [r4], #0x30`, the loop `cmp r1,
   #0x5f` / `strne r1, [r5, #0x26c]`, `biceq r0, r0, #4`, the `blx` at +0x24 / +0x28 / +0x30, the log2
   loops `asr r1, r1, #1`, `cmp r8, sl, lsl r1`, `cmn r0, #1` / `adds r0, r1, r0`, `bl 0x01011bb4`, `mov
   r1, #0xe3`, `and r2, r1, r0, lsr #8`, `bl 0x0100f6f8`, `cmp r0, #0xf0` twice, `bic r6, sl, fp, asr #10`,
   `orr r0, r0, #4` / `biceq` / `orrne r0, r0, #8`). Verified against the binary under emulation (unicorn,
   callees stubbed): 3,000 cases, the same. */
void Raster::setTexture(int32 unit, const Texture2D *texture, uint32 mode)
{
  uint8 *state;
  Image2D *image = NULL;
  int32 width;
  int32 height;
  int32 palette;
  uint32 colour;
  int32 i;

  if (unit >= 2 || unit < 0)
    return;
  state = (uint8 * ) & field_158 + unit * 0x34;
  if (texture != NULL)
    image = (Image2D *)((uint8 *)texture->image);
  if (image == NULL) {
    *(int32 *)(state + 0x28) = 0;
    *(int32 *)(state + 0x2c) = 0;
    *(int32 *)state = 0x5f;
    *(int32 *)(state + 0x30) = 0;
  }
  else {
    width = image->getWidth();
    height = image->getHeight();
    *(int32 *)(state + 0x1c) = width;
    *(int32 *)(state + 0x14) = 0;
    for (i = width; i > 1; i >>= 1)
      (*(int32 *)(state + 0x14))++;
    *(int32 *)(state + 0x20) = height;
    *(int32 *)(state + 0x18) = 0;
    for (i = height; i > 1; i >>= 1)
      (*(int32 *)(state + 0x18))++;
    if (width != (int32)((uint32)1 << *(int32 *)(state + 0x14))
        || height != (int32)((uint32)1 << *(int32 *)(state + 0x18))) {
      *(int32 *)(state + 0x14) = -1;
      *(int32 *)(state + 0x18) = -1;
    }
    palette = image->paletteOffset;
    if (palette == -1 || image->data.items + palette == 0) {
      *(int32 *)(state + 0x30) = 0;
      *(int32 *)(state + 0x28) = (int32)(image->indices());
    }
    else {
      *(int32 *)(state + 0x30) = (int32)(image->indices());
      palette = image->paletteOffset;
      *(int32 *)(state + 0x28) = palette != -1 ? (int32)(image->data.items + palette) : 0;
    }
    *(uint8 **)(state + 0x2c) = image->alphaPlane();
    *(int32 *)(state + 4) = texture != NULL ? texture->blending : 0xe3;
    colour = texture != NULL ? texture->blendColor : 0;
    *(uint32 *)(state + 8) = colour >> 8 & 0xff00;
    *(uint32 *)(state + 0xc) = colour & 0xff00;
    *(uint32 *)(state + 0x10) = colour << 8 & 0xff00;
    *(int32 *)state = ((Image2D *)((uint8 *)texture->image))->storageFormat();
    *(int32 *)(state + 0x24) = 0;
    if (texture->wrappingS == 0xf0)
      *(int32 *)(state + 0x24) = 0x80;
    if (texture->wrappingT == 0xf0)
      *(int32 *)(state + 0x24) |= 0x100;
    field_28c |= 4;
    if ((mode & 0x400) != 0)
      field_28c &= ~(uint32)8;
    else
      field_28c |= 8;
  }
  field_26c = 0;
  for (i = 0; i < 2; i++)
    if (*(int32 *)((uint8 *)&field_158 + i * 0x34) != 0x5f)
      field_26c = i + 1;
  if (image == NULL && field_26c == 0)
    field_28c &= ~(uint32)4;
}

/* ==== 0x01024274  (file offset 0x24274)  swvRaster_SetAlphaTarget ==================================== */
/* GUESS: name. Sets the rasteriser's 8-bit alpha buffer: the plane at +0x260, its row stride at +0x264.
   The span routines and swv_FillRect write each pixel's alpha byte to +0x260 + +0x264 * y + x when it is
   set and flag 0x800 is on. Its one caller, swvRenderer_BindGraphics3D, passes the Graphics3D's alpha
   plane (+0x8c) and stride (+0x88): an RGBA Image2D target's (swvGraphics3D_BindImageValue), NULL for a
   raw bitmap (swv_Graphics3D_bindTarget). JSR-184 1.1, Graphics3D (the class description): a target's
   alpha channel is optional ("the alpha channel is missing from Canvas and Image targets in MIDP").
   Evidence: `str r1, [r0, #0x260]` / `str r2, [r0, #0x264]` / `bx lr`. */
void Raster::setAlphaTarget(uint8 *alpha, int32 stride)
{
  field_260 = alpha;
  field_264 = stride;
}

/* ==== 0x01024280  (file offset 0x24280)  swvRaster_SetTarget ========================================= */
/* GUESS: name. Sets the raster's target: the colour buffer (RGB565; +0x27c), its width and height
   (+0x280 / +0x284; swv_FillRect clips to them), its row stride in bytes (+0x288), the 16-bit depth
   buffer (+0x2a0; its row is width * 2 bytes: swv_RasterTriangleSetup points the span's +0x0c at +0x2a0
   + width * y * 2, swv_RasterQuadBlit reads it the same way) and the depth buffer flag (+0x2a8, as
   swvRaster_SetDepthBufferEnabled; GUESS: the depthBuffer flag of JSR-184 1.1, Graphics3D.bindTarget).
   Its one caller, swvRenderer_BindGraphics3D, passes the clipped target's first pixel, width, height
   and stride, swvRenderer_DepthBuffer's buffer and the Graphics3D's +0x9c. Evidence: 0x01024280 -
   0x010242a0 (`add r0, r0, #0x27c`, `ldr ip, [sp, #8]` / `ldr lr, [sp, #0xc]` / `ldr r4, [sp, #0x10]`
   the stack arguments, `stm r0!, {r1, r2, r3, ip}`, `str lr, [r0, #0x14]!` (+0x2a0), `str r4, [r0, #8]`
   (+0x2a8)). */
void Raster::setTarget(uint16 *pixels, int32 width, int32 height, int32 stride, uint16 *depthBuffer, int32 depthBufferFlag)
{
  this->pixels = (uint8 *)pixels;
  field_280 = width;
  field_284 = height;
  field_288 = stride;
  field_2a0 = depthBuffer;
  depthBufferEnabled = depthBufferFlag;
}

/* ==== 0x01024A8C  (file offset 0x24A8C)  swvRaster_DrawBackgroundImage =============================== */
/* GUESS: name. Draws the Background image (JSR-184 1.1, Background: its crop rectangle scaled to the
   viewport; REPEAT tiles it) from texture unit 0 (raster +0x158, swvRaster_SetImageTexture: +0x174 /
   +0x178 the image's width and height, +0x180 its RGB565 pixels or its palette, +0x184 its alpha plane,
   +0x188 its palette indices, 0 when it has none) into the rectangle x, y, width, height of the target
   (the colour buffer +0x27c, row stride +0x288 in bytes; the alpha buffer +0x260, row stride +0x264, when
   there is one). The rectangle is first cut to the target (+0x280 / +0x284), and nothing drawn when
   nothing is left. Each row reads the texel row v >> 16, each pixel the texel u >> 16; u steps by du, v by
   dv (16.16), each wrapped once at the image's width / height << 16 (one subtract, the REPEAT tiling; the
   caller starts u, v inside the image). A palettised image looks its index byte up in the palette. The
   alpha row is 0xff without an alpha plane; with one, two engine bugs (GUESS): every alpha byte is read at
   the start column u >> 16 (the binary also steps an accumulator from u << 16 it never reads), and a
   palettised image takes its index from the alpha plane (+0x184) instead of the indices (+0x188), then
   looks it up in the alpha plane. Called by the Background clear swvRenderer_ClearBackground after
   swvRaster_SetImageTexture. Evidence: 0x01024a8c - 0x01024d80 (the clip: `addlt r3, r3, r1` / `movlt r1,
   #0`, `subgt r3, ip, r1`, `cmp ip, r1` / `cmpgt r3, #0` / `cmpgt lr, r8` / `cmpgt r7, #0` / `pople`; `mla
   ip, sb, r8, ip` / `add lr, ip, r1, lsl #1`; `rsb r1, r3, sb, lsr #1`; `ldr sb, [r4, #0x30]` / `bne` the
   palettised loop; `asr sb, r1, #0x10` / `ldrh` / `add r1, r1, r5` / `cmp r1, r0` / `subge r1, r1, r0` /
   `strh sb, [lr], #2`; `ldrb sb, [fp, r6, asr #16]` the alpha column; `ldrb sb, [sb, r6, asr #16]` / `ldr
   fp, [sp, #0xc]` / `ldrb sb, [fp, sb]` the palettised alpha; `mov r3, #0xff` / `strb r3, [ip], #1`; `add
   r2, r2, r1` / `cmp r2, r8` / `subge r2, r2, r8`). */
void Raster::drawBackgroundImage(int32 x, int32 y, int32 width, int32 height, int32 u, int32 v, int32 du, int32 dv)
{
  const uint8 *unit = (const uint8 * ) & field_158;
  int32 targetWidth;
  int32 targetHeight;
  uint16 *pixel;
  uint8 *alpha;
  int32 pixelSkip;
  int32 alphaSkip;
  int32 uLimit;
  int32 vLimit;
  int32 last;
  int32 row;
  int32 texelRow;
  int32 uu;
  int32 n;
  const uint16 *texels;
  const uint16 *palette;
  const uint8 *indices;
  const uint8 *alphaPlane;
  const uint8 *alphaRow;

  if (x < 0) {
    width += x;
    x = 0;
  }
  if (y < 0) {
    height += y;
    y = 0;
  }
  targetWidth = field_280;
  targetHeight = field_284;
  if (x + width > targetWidth)
    width = targetWidth - x;
  if (y + height > targetHeight)
    height = targetHeight - y;
  if (targetWidth <= x || width <= 0 || targetHeight <= y || height <= 0)
    return;
  pixel = (uint16 *)(pixels + field_288 * (uint32)y + x * 2);
  alpha = field_260;
  if (alpha != NULL)
    alpha += field_264 * y + x;
  pixelSkip = (int32)(field_288 >> 1) - width;
  alphaSkip = field_264 - width;
  vLimit = (int32)(*(uint32 *)(unit + 0x20) << 16);
  uLimit = (int32)(*(uint32 *)(unit + 0x1c) << 16);
  last = width - 1;
  if (*(const uint8 * const *)(unit + 0x30) == NULL) {
    /* RGB565 texels */
    row = 0;
    do {
      texelRow = v >> 16;
      texels = *(const uint16 * const *)(unit + 0x28) + *(const int32 *)(unit + 0x1c) * texelRow;
      uu = u;
      for (n = last; n >= 0; n--) {
        *pixel++ = texels[uu >> 16];
        uu += du;
        if (uu >= uLimit)
          uu -= uLimit;
      }
      pixel += pixelSkip;
      if (alpha != NULL) {
        alphaPlane = *(const uint8 * const *)(unit + 0x2c);
        if (alphaPlane != NULL) {
          /* GUESS: engine bug, the start column for every pixel */
          alphaRow = alphaPlane + *(const int32 *)(unit + 0x1c) * texelRow;
          for (n = last; n >= 0; n--)
            *alpha++ = alphaRow[u >> 16];
        }
        else {
          for (n = last; n >= 0; n--)
            *alpha++ = 0xff;
        }
        alpha += alphaSkip;
      }
      v += dv;
      row++;
      if (v >= vLimit)
        v -= vLimit;
    } while (row < height);
  }
  else {
    /* palette indices */
    palette = *(const uint16 * const *)(unit + 0x28);
    alphaPlane = *(const uint8 * const *)(unit + 0x2c);
    row = 0;
    do {
      texelRow = v >> 16;
      indices = *(const uint8 * const *)(unit + 0x30) + *(const int32 *)(unit + 0x1c) * texelRow;
      uu = u;
      for (n = last; n >= 0; n--) {
        *pixel++ = palette[indices[uu >> 16]];
        uu += du;
        if (uu >= uLimit)
          uu -= uLimit;
      }
      pixel += pixelSkip;
      if (alpha != NULL) {
        alphaRow = *(const uint8 * const *)(unit + 0x2c);
        if (alphaRow != NULL) {
          /* GUESS: engine bug, the start column, and the index taken from the alpha plane */
          alphaRow += *(const int32 *)(unit + 0x1c) * texelRow;
          for (n = last; n >= 0; n--)
            *alpha++ = alphaPlane[alphaRow[u >> 16]];
        }
        else {
          for (n = last; n >= 0; n--)
            *alpha++ = 0xff;
        }
        alpha += alphaSkip;
      }
      v += dv;
      row++;
      if (v >= vLimit)
        v -= vLimit;
    } while (row < height);
  }
}

/* ==== 0x01025EC8  (file offset 0x25EC8)  swv_RayTriangleIntersect ==================================== */
/* GUESS: name. Tomas Moller and Ben Trumbore's ray / triangle test ("Fast, Minimum Storage Ray-Triangle
   Intersection", Journal of Graphics Tools 2(1), 1997), with the edges from the third corner and the ray
   from the origin (the caller makes the corners relative to the ray's start): edge0 = corner0 - corner2,
   edge1 = corner1 - corner2, p = direction x edge1, det = edge0 . p (swv_Vec3Subtract, swv_Vec3Cross,
   swv_Vec3Dot); 0 when |det| is below the epsilon 0x377ba882, when det > 0 and mode has bit 1 (the
   PolygonMode word's CULL_FRONT) or det < 0 and bit 0 (CULL_BACK); s = -corner2 (swv_Vec3Negate), a = s .
   p and q = s x edge0, b = direction . q, both within 0 .. det by det's sign and a + b within det *
   1.0000151 (swv_fadd, swv_fmul; WORD_HEXADECIMAL_3F80007E, a little slack); then *distance = (edge1 . q)
   / det, *weight0 = a / det (corner0's barycentric weight), *weight1 = b / det (corner1's), through the
   reciprocal (swv_frdiv) and swv_fmul. Returns 1 when the distance is not negative, else 0 (the outputs
   written all the same). picker (the caller's) is not read. Its caller is swvMesh_Pick. Evidence:
   0x01025ec8 - 0x010260f4 (`ldm sl, {r5, r6, r7, sb, sl}` the stack arguments, two `bl 0x0102c760`, `bl
   0x0102c6b4`, `bl 0x0102c7d4`, `bic r0, r0, #0x80000000` / `bl 0x0103f59c` / `blo`, `tst r6, #2` / `tst
   r6, #1`, `bl 0x0102c7a8`, the compares 0x01025f80 - 0x01025fdc and 0x01026000 - 0x0102608c with `ldr r1`
   0x3f80007e, `mov r1, #0x3f800000` / `bl 0x0103f240`, three `bl 0x0103f604` / `str` to r7, sb, sl, `bl
   0x0103f534` / `movhs r0, #1`). Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases, the same. */
int32 rayTriangleIntersect(const Vec3 *direction, const Vec3 *corner0, const Vec3 *corner1, const Vec3 *corner2, uint32 mode, float *distance, float *weight0, float *weight1)
{
  float edge0[3];
  float edge1[3];
  float p[3];
  float s[3];
  float q[3];
  float det;
  float a;
  float b;
  float sum;
  float limit;
  float value;
  float inverse;

  swv::vec3Subtract((Vec3 *)edge0, corner0, corner2);
  swv::vec3Subtract((Vec3 *)edge1, corner1, corner2);
  swv::vec3Cross((Vec3 *)p, direction, (const Vec3 *)edge1);
  det = swv::vec3Dot((const Vec3 *)edge0, (const Vec3 *)p);
  value = Math::fabsf(det);
  if ((value < 1.5e-05f))
    return 0;
  if ((det > 0) && (mode & 2) != 0)
    return 0;
  if ((det < 0) && (mode & 1) != 0)
    return 0;
  swv::vec3Negate((Vec3 *)s, corner2);
  a = swv::vec3Dot((const Vec3 *)s, (const Vec3 *)p);
  if ((det > 0) &&
      ((a < 0) || (a > det)))
    return 0;
  if ((det < 0) &&
      ((a > 0) || (a < det)))
    return 0;
  swv::vec3Cross((Vec3 *)q, (const Vec3 *)s, (const Vec3 *)edge0);
  b = swv::vec3Dot(direction, (const Vec3 *)q);
  if ((det > 0) &&
      ((b < 0) ||
       (sum = (a + b), limit = (det * 1.000015f), (limit < sum)))) return 0;
  if ((det < 0) &&
      ((b > 0) ||
       (sum = (a + b), limit = (det * 1.000015f), (limit > sum)))) return 0;
  inverse = (1.0f / det);
  *distance = (swv::vec3Dot((const Vec3 *)edge1, (const Vec3 *)q) * inverse);
  *weight0 = (a * inverse);
  *weight1 = (b * inverse);
  return ((*distance) >= 0);
}

/* ==== 0x01026540  (file offset 0x26540)  swvRaster_SetPixels ========================================= */
/* A routine Ghidra has no function for (ghidra_scripts/CreateHandWrittenFunctions.java creates it; it
   follows swvGraphics3D_SetTargetPixelsValue), reached only by swvRenderer_SetTargetPixels's tail jump;
   written from its disassembly (0x01026540 - 0x01026544). GUESS: name. Sets the raster's colour buffer
   (+0x27c, RGB565) alone, as swvRaster_SetTarget does with the rest of the target. Evidence: `str r1,
   [r0, #0x27c]` / `bx lr`. */
void Raster::setPixels(uint16 *pixels)
{
  this->pixels = (uint8 *)pixels;
}

/* ==== 0x01028F54  (file offset 0x28F54)  swvRaster_Construct ========================================= */
/* GUESS: name. The constructor of the software rasteriser's context (700 bytes, swv_types.h; made by
   swvRenderer_New, kept at the renderer's +8; destructor swvRaster_Destroy): its engine vtable 0x0100240C,
   everything else zeroed (+4 .. +0x158, +0x158 .. +0x1c0 and +0x1c0 .. +0x258 by thunk_swv_memset, the
   words +0x258 .. +0x2b4 one by one, in the binary's order) but +0x268 0x44 (GUESS: a CompositingMode
   REPLACE, as the renderer's default +0x9a8) and +0x2a8 1. Returns the context. Ghidra had given the first
   thunk_swv_memset two extra arguments and the function three parameters it does not read. Evidence:
   0x01028f54 - 0x01029008 (`add r0, pc, r0` = 0x0100240c / `str r0, [r4]`, `mov r0, #0x44` / `str r0, [r4,
   #0x268]`, `mov r0, #1` / `str r0, [r4, #0x2a8]`, `bl 0x01039df0` with r2 0x154, 0x68, 0x98, `mov r0,
   r4`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same.
   */
Raster::Raster()
{
  field_258 = 0;
  field_25c = 0;
  field_260 = 0;
  field_268 = 0x44;
  field_264 = 0;
  field_26c = 0;
  field_270 = 0;
  field_274 = 0;
  field_278 = 0;
  pixels = 0;
  field_280 = 0;
  field_284 = 0;
  field_288 = 0;
  field_28c = 0;
  field_2a0 = 0;
  depthBufferEnabled = 1;
  field_2a4 = 0;
  field_2ac = 0;
  field_2b0 = 0;
  field_2b4 = 0;
  memset(&field_04, 0, 0x154);
  memset(&field_158, 0, 0x68);
  memset(&field_1c0, 0, 0x98);
  field_29c = 0;
  field_298 = 0;
  field_294 = 0;
  field_290 = 0;
}

/* ==== 0x0102B1E8  (file offset 0x2B1E8)  swvRaster_Destroy =========================================== */
/* GUESS: name. A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached
   only through slot +0x0 of the raster's engine vtable 0x0100240C: the destructor of the software
   rasteriser's context (700 bytes; swv_types.h, the software rasteriser's context; constructor
   swvRaster_Construct, made by the renderer factory swvRenderer_New and kept at the renderer's +8). The
   class has nothing to clean up: the root table 0x0100203C stored and, when deleting is set, the raster
   freed (helper_free's second entry, 0x0102990c; a tail jump at 0x0102b1f8). A leaf: no frame, no store of
   its own vtable first. Evidence: 0x0102b1e8 - 0x0102b1fc (`ldr r2, [pc, #0x10]` / `add r2, pc, r2`, `cmp
   r1, #0`, `str r2, [r0]`, `bne 0x0102990c`, `bx lr`). Verified against the binary under emulation
   (unicorn, helper_free stubbed): 1,000 cases, the same. */
Raster::~Raster()
{
}

}   /* namespace swv */
