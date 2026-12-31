/* procedural_image_array.cpp - ProceduralImageArray */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x010064C4  (file offset 0x064C4)  swvProceduralImageArray_CopyFrom ============================ */
/* GUESS: name. Copies one of a procedural image's four array holders (0x18 bytes,
   swvProceduralImage_ConstructArray) from source's: the word at +4, then the engine array at +8 (8-byte
   elements: items +0xc, count +0x10) resized (swvArray_SetCount) and filled by its Move (engine vtable
   slot +8). Returns holder. Called by swvProceduralImage_CopyFrom for +0x70, +0x88, +0xa0 and +0xb8.
   Ghidra had dropped the Move's count. Evidence: 0x010064c4 - 0x01006514 (`ldr r0, [r1, #4]` / `str r0,
   [r6, #4]`, `ldr r1, [r1, #0x10]` / `bl 0x01023184`, `ldr r3, [r5, #8]` / `ble`, `ldr r2, [r1, #8]` /
   `ldr r2, [r4, #4]` / `ldr r1, [r5, #4]` / `blx ip`, `mov r0, r6`). Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases, the same. */
ProceduralImageArray *ProceduralImageArray::copyFrom(const ProceduralImageArray *source)
{
  DoublewordArray *array = &field_08;
  const DoublewordArray *sourceArray = &source->field_08;

  field_04 = source->field_04;
  array->setCount(source->field_08.count);
  if (sourceArray->count > 0) {
    /* engine virtual call, slot +0x8: the array's Move (source items, destination items, count) */
    array->move(sourceArray->items, array->items, sourceArray->count);
  }
  return this;
}

/* ==== 0x0101DE2C  (file offset 0x1DE2C)  swvM3G_ReadProceduralImageArray ============================= */
/* GUESS: name. Reads one of the procedural image's four curve holders (swv_types.h, Image2D, +0x70 ..
   +0xb8; swvProceduralImage_ConstructArray) from the M3G stream: +4 its kind (swvM3G_ReadBoolean), then a
   count of 8-byte points (swvM3G_ReadCount) that sizes the point array (+8, swvArray_SetCount), and each
   point's x and y as Float32s (swvM3G_ReadFloat32) made 16.16 (times 65536.0, + 0.5, swv_ffix) into the
   items (+0xc). Its caller is swvM3G_ReadProceduralImage (the procedural image's reader, the four
   holders). Returns nothing. Evidence: 0x0101de2c - 0x0101decc (`bl 0x01019618` / `str r0, [r5, #4]`, `mov
   r1, #8` / `bl 0x01019698`, `add r0, r5, #8` / `bl 0x01023184`, the loop of two `bl 0x01019a0c` / `bl
   0x0103f604` / `bl 0x0103eee8` / `bl 0x0103f490`, `str r0, [r1]` / `str r0, [r1, #4]`). Verified against
   the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void ProceduralImageArray::read(M3GRecord *stream)
{
  int32 count;
  int32 i;

  field_04 = stream->readBoolean();
  count = (int32)stream->readCount(8);
  field_08.setCount(count);
  for (i = 0; i < count; i++) {
    *(int32 *)(field_08.items + i * 8) = static_cast<int32>(((stream->readFloat32() * 65536.0f) + 0.5f));
    *(int32 *)(field_08.items + i * 8 + 4) = static_cast<int32>(((stream->readFloat32() * 65536.0f) + 0.5f));
  }
}

/* ==== 0x010268B4  (file offset 0x268B4)  swvProceduralImageArray_EvaluateClamped ===================== */
/* GUESS: name. The value of a procedural image curve at x (swvProceduralImageArray_Evaluate, the arguments
   passed through) clamped to 0 .. 1.0 (0 .. 0x10000, 16.16). Called by swvProceduralImage_Generate (the
   curves at +0xa0 and +0xb8). Evidence: 0x010268b4 - 0x010268d0 (`bl 0x010268d4`, `cmp r0, #0` / `movlt
   r0, #0`, `cmp r0, #0x10000` / `movgt r0, #0x10000`). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases, the same. */
int32 ProceduralImageArray::evaluateClamped(int32 x) const
{
  int32 y = evaluate(x);

  if (y < 0)
    y = 0;
  else if (y > 0x10000)
    y = 0x10000;
  return y;
}

/* ==== 0x010268D4  (file offset 0x268D4)  swvProceduralImageArray_Evaluate ============================ */
/* GUESS: name. The value at x of a procedural image curve, one of the image's four 0x18-byte array holders
   (swvProceduralImage_ConstructArray): its points are 16.16 (x, y) pairs in increasing x (items +0xc,
   count +0x10), +4 picks the curve's kind (GUESS: smooth when set). No point gives 0.5 (0x8000), one point
   its y. Not smooth: the line through the points, the first y left of the first point and the last y right
   of the last (and when no segment holds x). Smooth: a cubic Hermite spline, the segment i from x_i to
   x_i+1 (h wide, t = (x - x_i) / h) blending y_i and y_i+1 by 2t^3 - 3t^2 + 1 and 3t^2 - 2t^3 with the
   tangents m_i and m_i+1 by t^3 - 2t^2 + t and t^3 - t^2; each tangent the mean of the slopes of the
   segments either side, scaled to h (the slope of segment k is (y_k+1 - y_k) / h_k, its width at least
   0x42); before the first and after the last segment the slope of the end segment (the points mirrored).
   Left of the first point and right of the last the end segment's line goes on (extrapolated); no segment
   holding x gives 0. Divisions by swv_SafeDivide64 (dividend << 16), products 16.16 (smull, bits 16..47);
   the points are read again from +0xc after the first division. Callers: swvProceduralImage_Generate (the
   curves at +0x70 and +0x88), swvProceduralImageArray_EvaluateClamped. Returns the y in r0 (Ghidra had
   read r1 too: it is the last product's high word). Evidence: 0x010268d4 - 0x01026d2c (`ldr sl, [r0,
   #0x10]` / `moveq r0, #0x8000`, `ldr r0, [r4, #4]` / `cmp r0, #0` / `beq 0x01026c60`, `cmp r0, #0x42` /
   `movlt r0, #0x42`, six `bl 0x0102ed54`, the blend `lsl r0, sb, #1` / `sub r0, r0, r7, lsl #1` / `sub r0,
   r0, r7` / `add r0, r0, #0x10000`, `mov r0, #0` at 0x01026c58, `ldr r0, [r3, #4]` at 0x01026d28).
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
int32 ProceduralImageArray::evaluate(int32 x) const
{
  int32 count = field_08.count;
  const int32 *points;
  const int32 *p;
  int64 product;
  int32 i;
  int32 h;
  int32 hPrevious;
  int32 hNext;
  int32 y0;
  int32 y1;
  int32 yPrevious;
  int32 yNext;
  int32 t;
  int32 t2;
  int32 t3;
  int32 slopePrevious;
  int32 slope;
  int32 slopeNext;
  int32 q;

  if (count == 0)
    return 0x8000;
  points = (const int32 *)field_08.items;
  if (count == 1)
    return points[1];
  if (field_04 == 0) {
    if (x < points[0])
      return points[1];
    if (points[(count - 1) * 2] >= x) {
      for (i = 0; i < count - 1; i++) {
        if (points[i * 2] <= x && points[(i + 1) * 2] >= x && points[i * 2] != points[(i + 1) * 2]) {
          q = x - points[i * 2];
          t = (int32)(uint32)swv::safeDivide64((uint32)q << 16, (int32)((uint32)(q >> 31) << 16 | (uint32)q >> 16), (uint32)(points[(i + 1) * 2] - points[i * 2]), (points[(i + 1) * 2] - points[i * 2]) >> 31);
          p = (const int32 *)field_08.items;
          y0 = p[i * 2 + 1];
          product = (int64)(int32)(p[(i + 1) * 2 + 1] - y0) * (int32)(t);
          return y0 + (int32)(product >> 16);
        }
      }
    }
    return points[(count - 1) * 2 + 1];
  }
  if (x < points[0]) {
    h = points[2] - points[0];
    if (h < 0x42)
      h = 0x42;
    product = (int64)(int32)(points[3] - points[1]) * (int32)(points[0] - x);
    q = (int32)(product >> 16);
    return points[1] - (int32)(uint32)swv::safeDivide64((uint32)q << 16, (int32)((uint32)(q >> 31) << 16 | (uint32)q >> 16), (uint32)h, h >> 31);
  }
  if (points[(count - 1) * 2] < x) {
    h = points[(count - 1) * 2] - points[(count - 2) * 2];
    if (h < 0x42)
      h = 0x42;
    product = (int64)(int32)(points[(count - 1) * 2 + 1] - points[(count - 2) * 2 + 1]) * (int32)(x - points[(count - 1) * 2]);
    q = (int32)(product >> 16);
    return points[(count - 1) * 2 + 1] +
           (int32)(uint32)swv::safeDivide64((uint32)q << 16, (int32)((uint32)(q >> 31) << 16 | (uint32)q >> 16), (uint32)h, h >> 31);
  }
  for (i = 0; i < count - 1; i++) {
    if (points[i * 2] <= x && points[(i + 1) * 2] >= x && points[i * 2] != points[(i + 1) * 2]) {
      h = points[(i + 1) * 2] - points[i * 2];
      q = x - points[i * 2];
      t = (int32)(uint32)swv::safeDivide64((uint32)q << 16, (int32)((uint32)(q >> 31) << 16 | (uint32)q >> 16), (uint32)h, h >> 31);
      p = (const int32 *)field_08.items;
      y0 = p[i * 2 + 1];
      y1 = p[(i + 1) * 2 + 1];
      if (i > 1) {
        yPrevious = p[(i - 1) * 2 + 1];
        hPrevious = p[i * 2] - p[(i - 1) * 2];
      }
      else {
        yPrevious = y0 - (y1 - y0);
        hPrevious = h;
      }
      if (i < count - 2) {
        yNext = p[(i + 2) * 2 + 1];
        hNext = p[(i + 2) * 2] - p[(i + 1) * 2];
      }
      else {
        yNext = (y1 - y0) + y1;
        hNext = h;
      }
      if (hPrevious < 0x42)
        hPrevious = 0x42;
      if (hNext < 0x42)
        hNext = 0x42;
      product = (int64)(int32)(h) * (int32)(y0 - yPrevious);
      q = (int32)(product >> 16);
      slopePrevious = (int32)(uint32)swv::safeDivide64((uint32)q << 16, (int32)((uint32)(q >> 31) << 16 | (uint32)q >> 16), (uint32)hPrevious, hPrevious >> 31);
      product = (int64)(int32)(h) * (int32)(y1 - y0);
      q = (int32)(product >> 16);
      slope = (int32)(uint32)swv::safeDivide64((uint32)q << 16, (int32)((uint32)(q >> 31) << 16 | (uint32)q >> 16), (uint32)h, h >> 31);
      product = (int64)(int32)(h) * (int32)(yNext - y1);
      q = (int32)(product >> 16);
      slopeNext = (int32)(uint32)swv::safeDivide64((uint32)q << 16, (int32)((uint32)(q >> 31) << 16 | (uint32)q >> 16), (uint32)hNext, hNext >> 31);
      product = (int64)(int32)(t) * (int32)(t);
      t2 = (int32)(product >> 16);
      product = (int64)(int32)(t2) * (int32)(t);
      t3 = (int32)(product >> 16);
      product = (int64)(int32)(2 * t3 - 3 * t2 + 0x10000) * (int32)(y0);
      q = (int32)(product >> 16);
      product = (int64)(int32)(3 * t2 - 2 * t3) * (int32)(y1);
      q += (int32)(product >> 16);
      product = (int64)(int32)(t3 - 2 * t2 + t) * (int32)((slopePrevious + slope) >> 1);
      q += (int32)(product >> 16);
      product = (int64)(int32)(t3 - t2) * (int32)((slopeNext + slope) >> 1);
      return q + (int32)(product >> 16);
    }
  }
  return 0;
}

/* ==== 0x01027BF4  (file offset 0x27BF4)  swvProceduralImage_ConstructArray =========================== */
/* GUESS: name. Constructs one of the procedural image's four 0x18-byte array holders (its +0x70, +0x88,
   +0xa0 and +0xb8; swv_types.h, Image2D; its only caller is the constructor swvProceduralImage_Construct;
   GUESS: what they hold): +0 the engine vtable 0x01001DF0 (slot +0 swvProceduralImage_DestroyArray), +4 0,
   at +8 an engine dynamic array of 8-byte elements: its base vtable 0x01001EAC stored first, then its own,
   0x01002348 (slot +0 its destructor swvDoublewordArray_Destroy, +8 swvDoublewordArray_Move moving 8-byte
   elements, +0xc swvDoublewordArray_Allocate allocating, +0x10 swvDoublewordArray_Free freeing), +0xc the
   items, +0x10 / +0x14 (the destructors free +0x14 when +0x10 is -1), all 0. Neither swv_types.h nor
   JSR-184 names the class (ProceduralImage is the engine's). r0 is left the holder; the constructor
   reloads r0 straight after each call, hence void. Ghidra had dropped the argument at all four calls.
   Evidence: 0x01027bf4 - 0x01027c24 (`ldr r1, [pc, #0x2c]` / `add r1, pc, r1`, `ldr r3, [pc, #0x28]` /
   `add r3, pc, r3`, `stm r0, {r1, r2, r3}` with r2 0, `str r2` at #0xc / #0x10 / #0x14, `ldr r2, [pc,
   #0x10]` / `add r2, pc, r2` / `str r2, [r0, #8]`, `bx lr`). */
ProceduralImageArray::ProceduralImageArray()
{
  field_04 = 0;
  field_08.items = 0;
  field_08.count = 0;
  field_08.capacity = 0;
}

/* ==== 0x010299A0  (file offset 0x299A0)  swvProceduralImage_DestroyArray ============================= */
/* GUESS: name. The destructor of swvProceduralImage_ConstructArray's holder (slot +0 of its vtable
   0x01001DF0): its own vtable and its array's (0x01002348) stored again, the items (+0xc) freed and the
   buffer at +0x14 when +0x10 is -1 (as the array's own destructor swvDoublewordArray_Destroy does, inline
   here), the base vtable 0x0100203C stored at +8 and +0; when deleting is set the holder is freed
   (helper_free's second entry, 0x0102990c; a tail jump). Evidence: 0x010299a0 - 0x01029a00 (`str r0, [r5]`
   / `str r0, [r5, #8]` with the two tables, `ldr r0, [r5, #0xc]` / `bl 0x01029908`, `cmn r0, #1` / `ldreq
   r0, [r4, #0xc]` / `bleq 0x01029908`, `str r0, [r4]` / `str r0, [r5]`, `cmp r6, #0` / `movne r0, r5` /
   `bne 0x0102990c`). */
ProceduralImageArray::~ProceduralImageArray()
{
}

}   /* namespace swv */
