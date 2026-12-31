/* clip_vertex.cpp - ClipVertex */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x0102060C  (file offset 0x2060C)  swvRenderer_InterpolateClipVertex =========================== */
/* GUESS: name. Makes the clip vertex where an edge crosses a clip plane (swv_types.h, the 0x44-byte clip
   vertex): copies from (all 0x44 bytes), then moves it the 16.16 fraction t of the way to to: x, y, z, w;
   for each texture coordinate set (count the byte +0x22; 16 bytes each from +0x24: s, t, q), when the two
   q (+0x2c) are equal s and t linearly from from's, else q linearly and s and t perspective-correct, the
   fraction scaled by to's q / the new q (both shifted right by 6 until the new q is within +-16.0,
   0x100000; swv_FixedReciprocal of it); then red, green, blue (+0x14 .. +0x1c) and the alpha and fog bytes
   (+0x20 / +0x21). Products by smull (bits 16..47). Its caller is swvRenderer_ClipPlane (from the inside
   vertex towards the outside one). Returns nothing (r0 the fog byte's sum). Evidence: 0x0102060c -
   0x01020944 (`ldm r0!` / `stm lr!` the copy, `ldrb r0, [r4, #0x22]` / `ble`, `ldr r0, [sb, #0x2c]` / `ldr
   fp, [sl, #0x2c]` / `cmp r0, fp` / `bne`, `cmp r0, #0x100000` / `rsble r1, r0, #0` / `cmple r1,
   #0x100000` / `bgt` the shifts `asr r0, r0, #6` / `asr fp, fp, #6`, `bl 0x0102f080`, `strb r0, [r4,
   #0x20]` / `strb r0, [r4, #0x21]`). Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases, the same. */
void ClipVertex::interpolateClipVertex(const uint8 *from, const uint8 *to, int32 t)
{
  int64 product;
  int32 dx;
  int32 dy;
  int32 dz;
  int32 i;
  int32 q;
  int32 qTo;
  int32 f;

  for (i = 0; i < 0x11; i++)
    ((uint32 *)this)[i] = ((const uint32 *)from)[i];
  dx = ((const int32 *)to)[0] - ((const int32 *)from)[0];
  dy = ((const int32 *)to)[1] - ((const int32 *)from)[1];
  dz = ((const int32 *)to)[2] - ((const int32 *)from)[2];
  product = (int64)(int32)(dx) * (int32)(t);
  dx = (int32)(product >> 16);
  product = (int64)(int32)(dy) * (int32)(t);
  dy = (int32)(product >> 16);
  product = (int64)(int32)(dz) * (int32)(t);
  dz = (int32)(product >> 16);
  x += dx;
  field_04 += dy;
  field_08 += dz;
  product = (int64)(int32)(t) * (int32)(((const int32 *)to)[3] - ((const int32 *)from)[3]);
  field_0c += (int32)(product >> 16);
  for (i = 0; i < (int32)textureCoordinateSets; i++) {
    q = *(const int32 *)(from + 0x2c + i * 0x10);
    qTo = *(const int32 *)(to + 0x2c + i * 0x10);
    if (q == qTo) {
      f = t;
    }
    else {
      product = (int64)(int32)(t) * (int32)(qTo - q);
      q += (int32)(product >> 16);
      *(int32 *)((uint8 *)this + 0x2c + i * 0x10) = q;
      while (q > 0x100000 || -q > 0x100000) {
        q >>= 6;
        qTo >>= 6;
      }
      f = swv::fixedReciprocal(q);
      product = (int64)(int32)(f) * (int32)(qTo);
      f = (int32)(product >> 16);
      product = (int64)(int32)(f) * (int32)(t);
      f = (int32)(product >> 16);
    }
    product = (int64)(int32)(f) * (int32)(*(const int32 *)(to + 0x24 + i * 0x10) - *(const int32 *)(from + 0x24 + i * 0x10));
    *(int32 *)((uint8 *)this + 0x24 + i * 0x10) = (int32)(product >> 16) + *(const int32 *)(from + 0x24 + i * 0x10);
    product = (int64)(int32)(f) * (int32)(*(const int32 *)(to + 0x28 + i * 0x10) - *(const int32 *)(from + 0x28 + i * 0x10));
    *(int32 *)((uint8 *)this + 0x28 + i * 0x10) = (int32)(product >> 16) + *(const int32 *)(from + 0x28 + i * 0x10);
  }
  for (i = 5; i < 8; i++) {
    product = (int64)(int32)(t) * (int32)(((const int32 *)to)[i] - ((const int32 *)from)[i]);
    ((int32 *)this)[i] += (int32)(product >> 16);
  }
  for (i = 0x20; i < 0x22; i++) {
    product = (int64)(int32)(t) * (int32)((int32)to[i] - (int32)from[i]);
    ((uint32 *)this)[i] = (uint8)(((uint32)product >> 16 | (uint32)(uint32)(product >> 32) << 16) + ((uint32 *)this)[i]);
  }
}

/* ==== 0x01027E90  (file offset 0x27E90)  swvClipVertex_Construct ===================================== */
/* GUESS: name. The constructor of the renderer's 0x44-byte clip vertices (swvClipVertex_Destroy is the
   destructor), reached only by address: swvClipVertexArray_Allocate hands it to swv_vec_new. With vertex
   NULL a new one is allocated (helper_malloc(0x44); NULL returned when that fails); its first three words
   (GUESS: x, y, z) zeroed, last to first; the rest is left and vertex returned. Ghidra had made it void.
   Evidence: `cmp r0, #0` / `bne`, `mov r0, #0x44` / `bl 0x0102cbf8` / `cmp r0, #0` / `popeq`, `str r1,
   [r0, #8]` / `[r0, #4]` / `[r0]` with r1 0, r0 kept: 0x01027e90 - 0x01027ebc. Verified against the binary
   under emulation (unicorn, callees stubbed): 5,000 cases with the other nine of its round, the same.
   */
ClipVertex::ClipVertex()   /* 0x44 bytes */
{
  field_08 = 0;
  field_04 = 0;
  x = 0;
}

/* ==== 0x01029FBC  (file offset 0x29FBC)  swvClipVertex_Destroy ======================================= */
/* GUESS: name. A routine Ghidra has no function for, and which swv21brew.c lacked until now
   (CreateHandWrittenFunctions.java makes it), reached only by address: the element destructor of the
   renderer's clip vertex array (+0x10c, vtable 0x01002518; 0x44-byte clip vertices, swv_types.h;
   swvRenderer_Destroy and the array's slot +0x10 swvClipVertexArray_Free hand it to swv_vec_delete). A
   clip vertex has nothing to clean up: it is freed when deleting is set (helper_free's third entry,
   0x01029910; a tail jump at 0x01029fc0), as swv_Matrix4Destroy. Evidence: 0x01029fbc - 0x01029fc4 (`cmp
   r1, #0` / `bne 0x01029910` / `bx lr`). Verified against the binary under emulation (unicorn, callees
   stubbed): 4,000 cases with the other six, the same. */
ClipVertex::~ClipVertex()
{
}

}   /* namespace swv */
