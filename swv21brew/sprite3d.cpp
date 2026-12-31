/* sprite3d.cpp - Sprite3D */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01004A68  (file offset 0x04A68)  swvSprite3D_CropTexCoords =================================== */
/* GUESS: name. A Sprite3D's texture coordinates (16.16 fractions of its image) for its crop rectangle
   (swv_types.h, Sprite3D: +0x90 / +0x94 x and y, +0x8c / +0x88 width and height; JSR-184 1.1,
   Sprite3D.setCrop: a negative width or height flips the image on that axis): the image's (+0x98) height
   and width from its engine vtable +0x28 / +0x24 (swvImage2D_Height / swvImage2D_Width), the far edges x +
   |width| and y + |height|, the scales 1.0 / width and 1.0 / height (swv_SafeDivide64 of the 64-bit
   0x10000, the literal at 0x01004b4c); *s0 / *s1 the left and right edge times the x scale, swapped when
   the width is not positive, *t0 / *t1 the top and bottom times the y scale, swapped when the height is
   not positive. swvSprite3D_Pick and swvRenderer_DrawSprite3D (its draw) call it. Both callers had
   lost the fifth argument in Ghidra's listing (`str r3, [sp]`, the stack word: sp + 0x10, local_d0, and sp
   + 0x3c, puVar22 + 0xf). Evidence: 0x01004a68 - 0x01004b48 (`ldr r0, [r0, #0x98]` / `ldr r2, [r1, #0x28]`
   / `blx r1`, `ldr r2, [r1, #0x24]` / `blx r1`, `ldm r6, {r1, r5, r6}` / `suble r8, r5, r1` / `addgt r8,
   r1, r5`, `suble sb, r6, r1` / `addgt sb, r1, r6`, `add r0, pc, #0x70` / `ldm r0, {r0, r1}` / `bl
   0x0102ed54` twice, `mulle` / `mulgt` and the four stores, the last `str r0, [sl]`). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void Sprite3D::cropTexCoords(int32 *s0, int32 *t0, int32 *s1, int32 *t1) const
{
  Image2D *theImage;
  int32 height;
  int32 width;
  int32 x;
  int32 y;
  int32 right;
  int32 bottom;
  int32 sScale;
  int32 tScale;

  theImage = image;
  height = theImage->getHeight();
  theImage = image;
  width = theImage->getWidth();
  x = cropX;
  y = cropY;
  right = cropWidth > 0 ? x + cropWidth : x - cropWidth;
  bottom = cropHeight > 0 ? y + cropHeight : y - cropHeight;
  sScale = (int32)(uint32)swv::safeDivide64(0x00010000, 0, (uint32)width, width >> 31);
  tScale = (int32)(uint32)swv::safeDivide64(0x00010000, 0, (uint32)height, height >> 31);
  if (cropWidth > 0) {
    *s0 = x * sScale;
    *s1 = right * sScale;
  }
  else {
    *s0 = right * sScale;
    *s1 = x * sScale;
  }
  if (cropHeight > 0) {
    *t0 = y * tScale;
    *t1 = bottom * tScale;
  }
  else {
    *t0 = bottom * tScale;
    *t1 = y * tScale;
  }
}

/* ==== 0x01006EFC  (file offset 0x06EFC)  swvSprite3D_CopyFrom ======================================== */
/* GUESS: name. Makes a Sprite3D a copy of source (JSR-184 1.1, Object3D.duplicate, the Sprite3D part): the
   Node part (swvNode_CopyFrom), the crop rectangle (+0x88 .. +0x94), the image (+0x98) and the appearance
   (+0x9c) taken by reference (swv_AssignReference on the +4 parts; shared with source), and scaled
   (+0xa0). Returns sprite. Called by the Sprite3D duplicate (swvSprite3D_Clone). Evidence: 0x01006efc -
   0x01006f88 (`bl 0x01006da4`, the four word copies +0x88 .. +0x94, two `bl 0x01004848` blocks for +0x98
   and +0x9c, `ldr r0, [r5, #0xa0]` / `str r0, [r4, #0xa0]`, `mov r0, r4`). Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
Sprite3D *Sprite3D::copyFrom(Sprite3D *source)
{
  Object3D *old;
  Object3D *object;
  Object3D *kept;

  Node::copyFrom(source);
  cropHeight = source->cropHeight;
  cropWidth = source->cropWidth;
  cropX = source->cropX;
  cropY = source->cropY;
  /* the image */
  old = image;
  object = source->image;
  kept = static_cast<Object3D *>(swv::assignReference(old, object));
  image = static_cast<Image2D *>(kept);
  /* the appearance */
  old = appearance;
  object = source->appearance;
  kept = static_cast<Object3D *>(swv::assignReference(old, object));
  appearance = static_cast<Appearance *>(kept);
  scaled = source->scaled;
  return this;
}

/* ==== 0x01007D04  (file offset 0x07D04)  swvSprite3D_Clone =========================================== */
/* GUESS: name. The Sprite3D's duplicate (JSR-184 1.1, Object3D.duplicate), slot +0x10 of its engine vtable
   0x01002850: a new Sprite3D (swvSprite3D_New) held on the cleanup stack while swvSprite3D_CopyFrom fills
   it and swvNode_RemapAlignment points the copied subtree's alignment references at its own nodes; then
   taken off (swv_CleanupPop) and returned. Ghidra had given it three phantom parameters. Evidence:
   0x01007d04 - 0x01007d5c (`bl 0x0100ec40`, `movs r4, r0` / `beq`, `bl 0x0100f8e8` / `bl 0x0101807c`, `bl
   0x01006efc`, `bl 0x0100f030`, `bl 0x010171a0`, `mov r0, r4`). Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases, the same. */
Object3D *Sprite3D::clone()
{
  Sprite3D *copy = Sprite3D::create();

  if (copy != NULL)
    swv::cleanupStack()->push(copy);
  copy->copyFrom(this);
  remapAlignment(copy, this, copy);
  if (copy != NULL)
    swv::cleanupPop(copy);
  return copy;
}

/* ==== 0x0100EC40  (file offset 0x0EC40)  swvSprite3D_New ============================================= */
/* GUESS: name. The type factory's routine for type 18, the Sprite3D (swvFactory_New(18) jumps to it):
   swv_New_2(0xa4) (r1 set to 0, which swv_New_2 does not read) and, when that gives an object, its
   constructor written inline: the Node part (swvNode_Construct), its two engine vtables stored, the second
   8 bytes past the first (the object's +4, the interface sub-object's) (0x01002850, 0x01002858), then its
   own fields 0 (swv_types.h Sprite3D: the crop, the image, the appearance, scaled; +0x88 .. +0xa0). The
   object (NULL too) is returned. Ghidra had typed it int *. Evidence: 0x0100ec40 - 0x0100ec98 (`mov r0,
   #0xa4` / `bl 0x0102cbe0` / `movs r4, r0` / `beq`, `bl 0x01029370`, `str r0, [r4]` / `add r0, r0, #8` /
   `str r0, [r4, #4]`, the seven zero stores). Verified against the binary under emulation (unicorn,
   callees stubbed): 3,000 cases with the others of its round, the same. */
Sprite3D *Sprite3D::create()
{
  Sprite3D *sprite = new Sprite3D;

  return (Sprite3D *)sprite;
}

/* ==== 0x01011F4C  (file offset 0x11F4C)  swvSprite3D_Reference ======================================= */
/* GUESS: name. A Sprite3D's reference(index) (engine vtable +0x18, walked by swvObject3D_References /
   swvObject3D_AnimateReferences: -1 past the last, -2 meaning the next index gives an engine dynamic array
   of objects (+4 items, +8 count)): its own two (+0x98, +0x9c; GUESS: its Image2D and Appearance, JSR-184
   1.1, Sprite3D) for indices 0 and 1, then swvObject3D_Reference(index - 2). Evidence: 0x01011f4c -
   0x01011f88 (both words stored on the stack, `cmp r1, #2` / `ldrlt r0, [r0, r1, lsl #2]`, else `sub r1,
   r1, #2` / `bl`, r0 returned by `ldmia ..., pc`; Ghidra had made it void and had read the saved registers
   as three more arguments). */
int32 Sprite3D::reference(int32 index) const
{
  int32 own[2];
  int32 reference;

  own[0] = (int32)image;
  own[1] = (int32)appearance;
  if (index < 2)
    reference = own[index];
  else
    reference = Object3D::reference(index - 2);
  return reference;
}

/* ==== 0x010124DC  (file offset 0x124DC)  swvSprite3D_IsAnimatable ==================================== */
/* GUESS: name. A Sprite3D's IsAnimatable(property), its engine vtable +0x20
   (swvObject3D_AddAnimationTrackValue, JSR-184 1.1, Object3D.addAnimationTrack, asks it): 1 for the
   properties it adds, SWV_ANIMATED_SPRITE3D (CROP), else its base class's answer, swvNode_IsAnimatable (1
   when that is not 0). The bit is 1 << (property - 0xff), a register shift: 0 from 32 up. The mask is the
   properties JSR-184 1.1, AnimationTrack's fields give Sprite3D. Evidence: 0x010124dc - 0x01012504 (`sub
   r2, r1, #0xff` / `mov r2, r3, lsl r2`, `tst r2, #0x10`, `bl` the base at 0x010124f4 with r0 and r1 as
   they came; Ghidra had dropped them). */
int32 Sprite3D::isAnimatable(int32 property) const
{
  uint32 shift = ((uint32)property - 0xff) & 0xff;
  int32 animatable;

  if (shift < 32 && ((uint32)1 << shift & SWV_ANIMATED_SPRITE3D) != 0)
    animatable = 1;
  else
    animatable = Node::isAnimatable(property) != 0;
  return animatable;
}

/* ==== 0x01016800  (file offset 0x16800)  swvSprite3D_Pick ============================================ */
/* A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached by
   swvPicker_PickNode's tail jump for a Sprite3D (GUESS: name). Picks the sprite (JSR-184 1.1, Sprite3D,
   Sprite picking; Group.pick, the camera form): only through a camera (the pick state's +0x30), in the
   scope (+0x2c and the state's +0x38), scaled (+0xa0), with an appearance (+0x9c), an image (+0x98) and a
   crop width and height (+0x8c, +0x88). Its centre (the origin, by its transform to the camera,
   swvNode_TransformTo into a matrix flagged 0x20; -1300 without one, swv_Throw;
   swv_Matrix4TransformProject, w 1.0) gives the distance: (centre z - start z) / (end z - start z) along
   the state's second saved segment (the camera-space ray of swvGroup_PickCameraValue; swv_frsb,
   swv_frdiv), not negative and less than the record's (+0x34's +0x14; swv_fcmp_c). Then the camera's
   projection (a new Transform, swv_New_2 0x50 and swvTransform_Construct, held on the cleanup stack,
   swvCamera_GetProjectionTransformValue; the centre projected, the result not read); the sprite's half
   width and height from its x and y axes in camera space (swv_Matrix4TransformPoint, swv_Vec3Subtract,
   swv_Vec3Length, times 0.5); the corners centre + (-w, h) and + (w, -h) projected; the pick point (the
   first saved segment's start x, y: the NDC point) inside them (x from the left inclusive to the right, y
   from the bottom inclusive to the top; swv_fcmp_b / swv_fcmp_c). Its texture coordinates
   (swvSprite3D_CropTexCoords: the crop's 16.16 s, t at the corners; u and v as 16.16 fractions, swv_fsub,
   swv_frdiv, times 65536.0, + 0.5, swv_ffix, interpolated) within [0, 1). The alpha test, when the
   appearance's CompositingMode (+0x20) has a threshold (+0x30) above 0 and the image has alpha (+0x40
   ALPHA 0x60, LUMINANCE_ALPHA 0x62 or RGBA 0x64): the texel (the image's engine vtable +0x24 width and
   +0x28 height; through its palette, the vtable +0x30, when +0x2c is not -1 and +0x20 + +0x2c not 0) in
   the alpha plane (swvImage2D_AlphaPlane) below threshold * 255 (swv_ffix) is transparent, the spec's
   fails the alpha test: no pick. Else the record (+0x34) takes it: swvRayIntersection_SetIntersected,
   submesh 0, the distance, texture S and T of unit 0 (s, t times 1/65536, swv_fflt, swv_fmul) and 0 for
   unit 1 (a loop), the normal (0, 0, 1). The Transform released (swvCleanupHolder_Destroy_7). picker is
   not read. Returns nothing. Evidence: 0x01016800 - 0x01016d7c (the `ldrne` / `cmpne` chain on [r1,
   #0x30], [r5, #0x2c] & [r4, #0x38], [r5, #0xa0], r8 [r5, #0x9c], [r5, #0x98], [r5, #0x8c], then [r5,
   #0x88]; `mov r0, #0x20` / `str r0, [sp, #0xb8]` / `bl 0x010048e4`, `ldr r0, [r4, #0xc]` / `add r0, r0,
   #0x18`, two `bl 0x0103f030` / `bl 0x0103f240`, `bl 0x0103f59c` / `blhs 0x0103f59c` / `bls`, `mov r0,
   #0x50` / `bl 0x0102cbe0` / `blne 0x01027d68`, `bl 0x010102c8`, `ldm r0, {r6, r7}`, two `bl 0x0102c8bc` /
   `bl 0x0102c760`, two `bl 0x010146c8`, two `bl 0x0102cc18`, the four compares 0x01016ac8 - 0x01016b00,
   `bl 0x01004a68`, the two `smull`, `cmp r7, #0x10000` / `bge`, `cmp r0, #0x60` / `cmpne r0, #0x62` /
   `cmpne r0, #0x64`, the vtable `blx` +0x24, +0x28, +0x30, `bl 0x01011bb4`, `ldr r1` 255.0 / `cmp r0, r6`
   / `bgt`, `bl 0x01021b7c`, `mov r6, #0x37800000`, the loop 0x01016d24 - 0x01016d48, `bl 0x010279d0`, `add
   r0, sp, #0x68` / `bl 0x0102b7e0`). Verified against the binary under emulation (unicorn, callees
   stubbed): 9,000 cases (three setups), the same. */
void Sprite3D::pick(PickState *state)
{
  Matrix4 matrix;
  float centre[3];
  float projected[3];
  float point[3];
  float axisX[3];
  float axisY[3];
  float offset[3];
  float corner[3];
  float topLeft[3];
  float bottomRight[3];
  float normal[3];
  const uint32 *segment;
  const Matrix4 *projection;
  CleanupHolder<Transform> holder;
  Appearance *theAppearance;
  CompositingMode *compositing;
  Image2D *theImage;
  float distance;
  float x;
  float y;
  float halfWidth;
  float halfHeight;
  float value;
  int64 product;
  int32 s0;
  int32 t0;
  int32 s1;
  int32 t1;
  int32 u;
  int32 v;
  int32 s;
  int32 t;
  int32 width;
  int32 height;
  int32 index;
  int32 format;
  int32 transparent;
  int32 i;

  if (state->camera == NULL || (scope & state->scope) == 0 ||
      scaled == 0 || (theAppearance = appearance) == NULL || image == NULL || cropWidth == 0 || cropHeight == 0) return;
  matrix.flags = 0x20;
  if (transformTo(state->camera, &matrix) == NULL)
    swv::throwError(SWVE_ILLEGAL_STATE);
  centre[0] = 0;
  centre[1] = 0;
  centre[2] = 0;
  swv::matrix4TransformProject((Vec3 *)projected, &matrix, (const Vec3 *)centre, 1.0f);
  swv::vec3Copy((Vec3 *)centre, (const Vec3 *)projected);
  segment = ((const uint32 *)state->segments.segments.items);   /* the saved segments: [0 .. 5] NDC, [6 .. 11] camera */
  distance = (centre[2] - Math::floatFromBits(segment[8]));
  distance = (distance / (Math::floatFromBits(segment[11]) - Math::floatFromBits(segment[8])));
  if ((distance < 0) ||
      (value = state->intersection->distance, (value <= distance))) return;
  holder = (Transform *)(operator new(0x50));
  if (holder != NULL)
    new (holder) Transform();
  if (holder != NULL)
    swv::cleanupStack()->push(holder);
  state->camera->getProjectionTransform(holder);
  projection = &holder->matrix;
  swv::matrix4TransformProject((Vec3 *)projected, projection, (const Vec3 *)centre, 1.0f);
  x = Math::floatFromBits(segment[0]);
  y = Math::floatFromBits(segment[1]);
  axisY[0] = 0;
  axisY[1] = 1.0f;
  axisY[2] = 0;
  axisX[0] = 1.0f;
  axisX[1] = 0;
  axisX[2] = 0;
  swv::matrix4TransformPoint((Vec3 *)point, &matrix, (const Vec3 *)axisX);
  swv::vec3Subtract((Vec3 *)offset, (const Vec3 *)point, (const Vec3 *)centre);
  swv::vec3Copy((Vec3 *)axisX, (const Vec3 *)offset);
  swv::matrix4TransformPoint((Vec3 *)point, &matrix, (const Vec3 *)axisY);
  swv::vec3Subtract((Vec3 *)offset, (const Vec3 *)point, (const Vec3 *)centre);
  swv::vec3Copy((Vec3 *)axisY, (const Vec3 *)offset);
  halfWidth = (swv::vec3Length((const Vec3 *)axisX) * 0.5f);
  halfHeight = (swv::vec3Length((const Vec3 *)axisY) * 0.5f);
  offset[0] = -halfWidth;
  offset[1] = halfHeight;
  offset[2] = 0;
  swv::vec3Add((Vec3 *)topLeft, (const Vec3 *)centre, (const Vec3 *)offset);
  corner[0] = halfWidth;
  corner[1] = -halfHeight;
  corner[2] = 0;
  swv::vec3Add((Vec3 *)bottomRight, (const Vec3 *)centre, (const Vec3 *)corner);
  swv::matrix4TransformProject((Vec3 *)projected, projection, (const Vec3 *)topLeft, 1.0f);
  swv::vec3Copy((Vec3 *)topLeft, (const Vec3 *)projected);
  swv::matrix4TransformProject((Vec3 *)projected, projection, (const Vec3 *)bottomRight, 1.0f);
  swv::vec3Copy((Vec3 *)bottomRight, (const Vec3 *)projected);
  if ((x >= topLeft[0]) &&
      (x < bottomRight[0]) &&
      (y < topLeft[1]) &&
      (y >= bottomRight[1])) {
    cropTexCoords(&s0, &t0, &s1, &t1);
    value = (x - topLeft[0]);
    u = static_cast<int32>((((value / (bottomRight[0] - topLeft[0])) * 65536.0f) + 0.5f));
    value = (y - topLeft[1]);
    v = static_cast<int32>((((value / (bottomRight[1] - topLeft[1])) * 65536.0f) + 0.5f));
    product = (int64)(int32)(s1 - s0) * (int32)(u);
    s = (int32)(product >> 16) + s0;
    product = (int64)(int32)(t1 - t0) * (int32)(v);
    t = (int32)(product >> 16) + t0;
    if (s >= 0 && s < 0x10000 && t >= 0 && t < 0x10000) {
      transparent = 0;
      compositing = theAppearance->compositingMode;
      if (compositing != NULL && (value = compositing->alphaThreshold, (value > 0))) {
        theImage = image;
        format = theImage->format;
        if (format == 0x60 || format == 0x62 || format == 0x64) {
          /* engine virtual calls, slots +0x24 / +0x28 / +0x30: the theImage's width, height and palette
             indices (swvImage2D_Width, swvImage2D_Height, swvImage2D_Indices or the ProceduralImage's) */
          width = theImage->getWidth();
          height = theImage->getHeight();
          index = (height * t >> 16) * width + (width * s >> 16);
          if (theImage->paletteOffset != -1 && theImage->data.items + theImage->paletteOffset != 0)
            index = ((uint8 *)theImage->indices())[index];
          index = theImage->alphaPlane()[index];
          transparent = static_cast<int32>((theAppearance->compositingMode->alphaThreshold * 255.0f)) > index;
        }
      }
      if (!transparent) {
        state->intersection->setIntersected(this);
        state->intersection->submeshIndex = 0;
        state->intersection->distance = distance;
        state->intersection->textureS[0] = ((float)s * 1.5258789e-05f);
        state->intersection->textureT[0] = ((float)t * 1.5258789e-05f);
        for (i = 1; i < 2; i++) {
          *(uint32 *)(state->intersection->textureS + i * 4) = 0;
          *(uint32 *)(state->intersection->textureT + i * 4) = 0;
        }
        normal[0] = 0;
        normal[1] = 0;
        normal[2] = 1.0f;
        swv::vec3Copy(&state->intersection->normal, (const Vec3 *)normal);
      }
    }
  }
  holder.destroy();
}

/* ==== 0x0101FCCC  (file offset 0x1FCCC)  swvM3G_ReadSprite3D ========================================= */
/* GUESS: name. M3G file format section 11.23, Sprite (ObjectType 18; JSR-184 1.1's Sprite3D): reads the
   record into the native Sprite3D sprite: the Node part (swvM3G_ReadNode), the image (+0x98,
   swvM3G_ReadImageReference with 0: an Image2D or Swerve's type 23) and the appearance (+0x9c,
   swvM3G_ReadObjectReference with 3), each kept by swv_AssignReference (a reference assignment on the
   interface pointers, +4), error -1202 (the file is bad) for none (Sprite3D(scaled, image, appearance):
   NullPointerException); isScaled (+0xa0, a Boolean), then the crop rectangle cropX (+0x90), cropY
   (+0x94), cropWidth (+0x8c) and cropHeight (+0x88) (Int32s, swvM3G_ReadInt32), error -1202 when the width
   or height is more than 1024 either way (swv_Abs, the magnitude; Sprite3D.setCrop:
   IllegalArgumentException). Evidence: 0x0101fccc - 0x0101fdbc (r0 and r1 kept for swvM3G_ReadNode: Ghidra
   had dropped them; the `str` order of the four words, `cmp r0, #0x400` / `bgt`, `ble` past the error). */
void Sprite3D::read(M3GRecord *stream)
{
  Object3D *old;
  Object3D *object;

  Node::read(stream);
  old = image;
  object = stream->readImageReference(0);
  object = static_cast<Object3D *>(swv::assignReference(old, object));
  image = static_cast<Image2D *>(object);
  if (object == NULL)
    swv::throwError(SWVE_BAD_FILE);
  old = appearance;
  object = stream->readObjectReference(3);
  object = static_cast<Object3D *>(swv::assignReference(old, object));
  appearance = static_cast<Appearance *>(object);
  if (object == NULL)
    swv::throwError(SWVE_BAD_FILE);
  scaled = stream->readBoolean();
  cropX = stream->readInt32();
  cropY = stream->readInt32();
  cropWidth = stream->readInt32();
  cropHeight = stream->readInt32();
  if (swv::abs(cropWidth) > 0x400 || swv::abs(cropHeight) > 0x400)
    swv::throwError(SWVE_BAD_FILE);
}

/* ==== 0x01020BCC  (file offset 0x20BCC)  swvSprite3D_SetCropValue ==================================== */
/* JSR-184 1.1, Sprite3D.setCrop, native: a width or height of magnitude above 1024 (swv_Abs; the spec's
   implementation maximum, Graphics3D's maxSpriteCropDimension) throws -1301 (IllegalArgumentException);
   otherwise the Sprite3D sprite's crop rectangle is set: height +0x88, width +0x8c, x +0x90, y +0x94
   (one `stm`). Called by swvSprite3D_SetCrop (slot 53) and swvSprite3D_SetImageValue. Evidence:
   0x01020bcc - 0x01020c14 (`ldr r5, [sp, #0x18]` the stack fifth argument, `bl 0x01039270` / `cmp r0,
   #0x400` / `bgt` twice, `bl swv_Throw`, `add r0, r4, #0x88` / `stm r0, {r5, r6, r7, r8}`). */
void Sprite3D::setCrop(int32 x, int32 y, int32 width, int32 height)
{
  if (swv::abs(width) > 0x400 || swv::abs(height) > 0x400)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  cropHeight = height;
  cropWidth = width;
  cropX = x;
  cropY = y;
}

/* ==== 0x010229F0  (file offset 0x229F0)  swvSprite3D_SetAnimatedValue ================================ */
/* A routine Ghidra had no function for (ghidra_scripts/CreateHandWrittenFunctions.java creates it),
   reached through slot +0x1c of the Sprite3D's first engine vtable, 0x01002850; written from its
   disassembly (0x010229f0 - 0x01022a68). GUESS: name. The Sprite3D's SetAnimatedValue (as
   swvObject3D_SetAnimatedValue): CROP 0x103, each value rounded to an integer and clamped
   (swv_RoundToInt32Clamped): x into +0x90 and y into +0x94 within the int32 range, the width into +0x8c
   and the height into +0x88 within [-1024, 1024] (JSR-184 1.1, AnimationTrack.CROP: a Sprite3D's width and
   height clamped to [-N, N], N the implementation's largest crop size); any other property to the Node's
   (swvNode_SetAnimatedValue, a tail jump). Evidence: `subs ip, ip, #3` / `bne 0x0102277c`, four `bl
   0x01038644` with `mov r1, #0x80000000` / `mvn r2, #0x80000000`, then `mov r2, #0x400` / `sub r1, r2,
   #0x800`, `str` to +0x90, +0x94, +0x8c, +0x88. */
void Sprite3D::setAnimated(int32 property, int32 components, const float *valuesFloats)
{
  float *values = (float *)valuesFloats;
  if (property == 0x103) {
    cropX = swv::roundToInt32Clamped(values[0], -0x7fffffff - 1, 0x7fffffff);
    cropY = swv::roundToInt32Clamped(values[1], -0x7fffffff - 1, 0x7fffffff);
    cropWidth = swv::roundToInt32Clamped(values[2], -0x400, 0x400);
    cropHeight = swv::roundToInt32Clamped(values[3], -0x400, 0x400);
  }
  else
    Node::setAnimated(property, components, (const float *)valuesFloats);
}

/* ==== 0x01023FF4  (file offset 0x23FF4)  swvSprite3D_SetAppearanceValue ============================== */
/* JSR-184 1.1, Sprite3D.setAppearance, native: the Sprite3D sprite's appearance (+0x9c) becomes
   appearance (NULL allowed), kept by reference on the +4 parts, inline (the new one's reference count,
   +4 of the part, taken; the old one's dropped, and at 0 its engine destructor, slot 0, called with 1).
   Called by swvSprite3D_Init (slot 43) and, by a tail jump, swvSprite3D_SetAppearance (slot 45).
   Evidence: 0x01023ff4 - 0x01024054 (`ldr r0, [r0, #0x9c]` / `addne r0, r0, #4`, `ldrne r1, [r4, #4]` /
   `addne r1, r1, #1`, `subs r1, r1, #1` / `blxeq r2` with r1 1, `subne r0, r4, #4` / `str r0, [r5,
   #0x9c]`). */
void Sprite3D::setAppearance(Appearance *appearance)
{
  Appearance *old = this->appearance;

  if (appearance != NULL)
    (appearance->refCount)++;
  if (old != NULL && --old->refCount == 0)
    /* engine virtual call, slot +0x0: one of the 65 functions the static engine vtables put there (by the
       object's class); slot 0 is the destructor */
    delete old;
  this->appearance = appearance;
}

/* ==== 0x010241F4  (file offset 0x241F4)  swvSprite3D_SetImageValue =================================== */
/* JSR-184 1.1, Sprite3D.setImage, native: the Sprite3D sprite's image (+0x98) becomes image, kept by
   swv_AssignReference (a reference assignment on the +4 parts), then the crop rectangle is reset, as the
   spec says, to (0, 0, width, height) of the image (its engine slots +0x24 and +0x28), each capped at 1024
   (swvSprite3D_SetCropValue). The image is not checked for NULL here: the callers (swvSprite3D_Init,
   swvSprite3D_SetImage) throw first. Evidence: 0x010241f4 - 0x01024270 (`ldr r0, [r0, #0x98]` / `addne r1,
   r1, #4` / `addne r0, r0, #4` / `bl 0x01004848`, `subne r0, r0, #4` / `str r0, [r4, #0x98]`, `ldr r2,
   [r1, #0x24]` / `blx r1`, `ldr r0, [r4, #0x98]` / `ldr r2, [r1, #0x28]` / `blx r1`, `cmp r5, #0x400` /
   `movgt`, `str r0, [sp]` / `mov r2, #0` / `mov r1, #0` / `bl 0x01020bcc`). */
void Sprite3D::setImage(Image2D *image)
{
  Image2D *old = this->image;
  int32 width;
  int32 height;

  image = static_cast<Image2D *>(swv::assignReference(old, image));
  this->image = image;
  /* engine virtual call, slot +0x24: by the object's class, from the static engine vtables: the Node
     classes' (Group, World, Mesh, SkinnedMesh, MorphingMesh, Light, Camera, Sprite3D) 0x01021ea8,
     Texture2D's 0x01021e94, Image2D's and DepthImage's swvImage2D_Width, ProceduralImage's
     swvProceduralImage_Width, the getType of Material, Appearance, Background, PolygonMode, VertexArray,
     VertexBuffer, AnimationTrack, CompositingMode, KeyframeSequence, TriangleStripArray,
     AnimationController, Fog; the renderer's (0x01002398) swvRenderer_RenderNode, the M3G reader's
     (0x01002410) swvM3GReader_HasExternalReferences */
  width = (int32)image->getWidth();
  image = this->image;
  /* engine virtual call, slot +0x28: by the object's class, from the static engine vtables: the Node
     classes' SetScope (swvNode_SetScopeValue, the Light's swvLight_SetScopeValue), Image2D's and
     DepthImage's swvImage2D_Height, ProceduralImage's swvProceduralImage_Height, Texture2D's
     swvTexture2D_GetType; the renderer's (0x01002398) swvRenderer_RenderWorld */
  height = (int32)image->getHeight();
  if (width > 0x400)
    width = 0x400;
  if (height > 0x400)
    height = 0x400;
  setCrop(0, 0, width, height);
}

/* ==== 0x010261E8  (file offset 0x261E8)  swvSprite3D_GetType ========================================= */
/* A routine Ghidra has no function for, reached only through the this-adjusting thunk at 0x01002888 (`sub
   r0, r0, #4` / `b`), slot +0x4 of the Sprite3D's second engine vtable 0x01002858 (the object's +4; its
   first, 0x01002850: the destructor swvSprite3D_Destroy, slot +0x4 swvM3G_ReadSprite3D; the tables stored
   by swvSprite3D_New); written from its disassembly (0x010261e8 - 0x010261ec). GUESS: name. The Sprite3D's
   getType: returns 18 (SWVT_SPRITE3D, SwerveObjectType; the M3G ObjectType of the class, M3G file format
   section 12). object is not read. Evidence: `mov r0, #0x12` / `bx lr`. */
int32 Sprite3D::getType() const
{
  return SWVT_SPRITE3D;
}

/* ==== 0x0102C46C  (file offset 0x2C46C)  swvSprite3D_Destroy ========================================= */
/* GUESS: name. The Sprite3D's destructor (slot +0x0 of its engine vtable 0x01002850; its tables stored by
   swvSprite3D_New). Its two tables stored again (0x01002850 at +0, 8 bytes on at +4); its image (+0x98)
   and appearance (+0x9c) released (swv_NativeRelease on their +4) when set; then the Node part
   (swvNode_Destroy, deleting 0) and, when deleting is set, the object freed (helper_free's second entry,
   0x0102990c; a tail jump at 0x0102c4c4). Evidence: 0x0102c46c - 0x0102c4c8 (`str r0, [r4]` / `add r0, r0,
   #8` / `str r0, [r4, #4]`, `ldr r0, [r4, #0x98]` and `ldr r0, [r4, #0x9c]`, each `addne r0, r0, #4` /
   `blne 0x01019f28`, `bl 0x0102c1dc`, `cmp r5, #0` / `bne 0x0102990c`; the literal 0x0102c4cc). Verified
   against the binary under emulation (unicorn, callees stubbed): 4,000 cases with the other eleven, the
   same. */
Sprite3D::~Sprite3D()
{
  Image2D *theImage;
  Appearance *theAppearance;

  theImage = image;
  if (theImage != NULL)
    swv_NativeRelease(static_cast<RootInterface *>(theImage));
  theAppearance = appearance;
  if (theAppearance != NULL)
    swv_NativeRelease(static_cast<RootInterface *>(theAppearance));
}

/* ==== 0x01038C8C  (file offset 0x38C8C)  swvSprite3D_GetAppearance =================================== */
/* JSR-184 1.1, Sprite3D.getAppearance: ISwerveObject slot 44 (+0xb0) of Sprite3D (kh_types.h
   SwerveSprite3DVtbl.GetAppearance): in an error frame, the native Sprite3D's (po->pNative, less 4 when
   not NULL) appearance (+0x9c; its +4 part, NULL kept) wrapped as a BREW object in *ppo
   (swv_WrapObject). Returns its result, or on an error the error's result code (swv_ErrorToResult).
   Evidence: 0x01038c8c - 0x01038cf4 (`subne r0, r0, #4`, `ldr r0, [r0, #0x9c]` / `addne r0, r0, #4`,
   `bl swv_WrapObject` with r1 ppo). */
int32 api::Sprite3D_GetAppearance(ISwerveObject *po, ISwerveObject **ppo)
{
  int32 result;
  int32 error;
  const Sprite3D *sprite;
  Appearance *object;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    sprite = static_cast<Sprite3D *>((RootInterface *)po->pNative);
    object = sprite->appearance;
    result = swv_WrapObject(object, ppo);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01038CF8  (file offset 0x38CF8)  swvSprite3D_GetCropHeight =================================== */
/* JSR-184 1.1, Sprite3D.getCropHeight: ISwerveObject slot 48 (+0xc0) of Sprite3D (kh_types.h
   SwerveSprite3DVtbl.GetCropHeight): *pHeight = the native Sprite3D's (po->pNative, less 4 when not
   NULL) crop rectangle height (+0x88, an int32; swvSprite3D_SetCropValue, swvSprite3D_SetAnimatedValue
   and swvM3G_ReadSprite3D store it). No error frame, the spec lists no exception. Evidence: 0x01038cf8
   - 0x01038d0c (`subne r0, r0, #4`, `ldr r0, [r0, #0x88]` / `str r0, [r1]` / `bx lr`). */
void api::Sprite3D_GetCropHeight(ISwerveObject *po, int32 *pHeight)
{
  const Sprite3D *sprite = static_cast<Sprite3D *>((RootInterface *)po->pNative);
  *pHeight = sprite->cropHeight;
}

/* ==== 0x01038D10  (file offset 0x38D10)  swvSprite3D_GetCropWidth ==================================== */
/* JSR-184 1.1, Sprite3D.getCropWidth: ISwerveObject slot 49 (+0xc4) of Sprite3D (kh_types.h
   SwerveSprite3DVtbl.GetCropWidth): *pWidth = the native Sprite3D's (po->pNative, less 4 when not NULL)
   crop rectangle width (+0x8c, an int32; swvSprite3D_SetCropValue, swvSprite3D_SetAnimatedValue and
   swvM3G_ReadSprite3D store it). No error frame, the spec lists no exception. Evidence: 0x01038d10 -
   0x01038d24 (`subne r0, r0, #4`, `ldr r0, [r0, #0x8c]` / `str r0, [r1]` / `bx lr`). */
void api::Sprite3D_GetCropWidth(ISwerveObject *po, int32 *pWidth)
{
  const Sprite3D *sprite = static_cast<Sprite3D *>((RootInterface *)po->pNative);
  *pWidth = sprite->cropWidth;
}

/* ==== 0x01038D28  (file offset 0x38D28)  swvSprite3D_GetCropX ======================================== */
/* JSR-184 1.1, Sprite3D.getCropX: ISwerveObject slot 50 (+0xc8) of Sprite3D (kh_types.h
   SwerveSprite3DVtbl.GetCropX): *pX = the native Sprite3D's (po->pNative, less 4 when not NULL) crop
   rectangle X offset (+0x90, an int32; swvSprite3D_SetCropValue, swvSprite3D_SetAnimatedValue and
   swvM3G_ReadSprite3D store it). No error frame, the spec lists no exception. Evidence: 0x01038d28 -
   0x01038d3c (`subne r0, r0, #4`, `ldr r0, [r0, #0x90]` / `str r0, [r1]` / `bx lr`). */
void api::Sprite3D_GetCropX(ISwerveObject *po, int32 *pX)
{
  const Sprite3D *sprite = static_cast<Sprite3D *>((RootInterface *)po->pNative);
  *pX = sprite->cropX;
}

/* ==== 0x01038D40  (file offset 0x38D40)  swvSprite3D_GetCropY ======================================== */
/* JSR-184 1.1, Sprite3D.getCropY: ISwerveObject slot 51 (+0xcc) of Sprite3D (kh_types.h
   SwerveSprite3DVtbl.GetCropY): *pY = the native Sprite3D's (po->pNative, less 4 when not NULL) crop
   rectangle Y offset (+0x94, an int32; swvSprite3D_SetCropValue, swvSprite3D_SetAnimatedValue and
   swvM3G_ReadSprite3D store it). No error frame, the spec lists no exception. Evidence: 0x01038d40 -
   0x01038d54 (`subne r0, r0, #4`, `ldr r0, [r0, #0x94]` / `str r0, [r1]` / `bx lr`). */
void api::Sprite3D_GetCropY(ISwerveObject *po, int32 *pY)
{
  const Sprite3D *sprite = static_cast<Sprite3D *>((RootInterface *)po->pNative);
  *pY = sprite->cropY;
}

/* ==== 0x01038D58  (file offset 0x38D58)  swvSprite3D_GetImage ======================================== */
/* JSR-184 1.1, Sprite3D.getImage: ISwerveObject slot 46 (+0xb8) of Sprite3D (kh_types.h
   SwerveSprite3DVtbl.GetImage): in an error frame, the native Sprite3D's (po->pNative, less 4 when not
   NULL) image (+0x98; its +4 part, NULL kept) wrapped as a BREW object in *ppo (swv_WrapObject).
   Returns its result, or on an error the error's result code (swv_ErrorToResult). Evidence: 0x01038d58
   - 0x01038dc0 (`subne r0, r0, #4`, `ldr r0, [r0, #0x98]` / `addne r0, r0, #4`, `bl swv_WrapObject`
   with r1 ppo). */
int32 api::Sprite3D_GetImage(ISwerveObject *po, ISwerveObject **ppo)
{
  int32 result;
  int32 error;
  const Sprite3D *sprite;
  Image2D *object;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    sprite = static_cast<Sprite3D *>((RootInterface *)po->pNative);
    object = sprite->image;
    result = swv_WrapObject(object, ppo);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01038E84  (file offset 0x38E84)  swvSprite3D_Init ============================================ */
/* JSR-184 1.1, the Sprite3D(scaled, image, appearance) constructor: ISwerveObject slot 43 (+0xac) of
   Sprite3D (kh_types.h SwerveSprite3DVtbl.Init): in an error frame, a NULL image (its native object,
   pNative less 4) throws -1302 (NullPointerException, as the spec); then the native Sprite3D's
   (po->pNative, less 4 when not NULL) scaled flag (+0xa0) = scaled != 0, swvSprite3D_SetImageValue (the
   image, and the crop rectangle reset to it) and swvSprite3D_SetAppearanceValue (the appearance, NULL
   allowed). Returns 0, or on an error its result code (swv_ErrorToResult). Evidence: 0x01038e84 -
   0x01038f30 (`cmp r8, #0` / `movne r8, #1`, `ldrne r0, [r6, #4]` / `subne r6, r0, #4` / `cmp r6, #0` /
   `bleq swv_Throw`, `str r8, [r4, #0xa0]`, `bl 0x010241f4`, `bl 0x01023ff4`). */
int32 api::Sprite3D_Init(ISwerveObject *po, int32 scaled, ISwerveObject *pImage, ISwerveObject *pAppearance)
{
  int32 result = 0;
  int32 error;
  Sprite3D *sprite;
  Image2D *theImage;
  Appearance *theAppearance;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    theImage = (Image2D *)(pImage != NULL ? static_cast<Image2D *>((RootInterface *)pImage->pNative) : NULL);
    if (theImage == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    theAppearance = (Appearance *)(pAppearance != NULL ? static_cast<Appearance *>((RootInterface *)pAppearance->pNative) : NULL);
    sprite = static_cast<Sprite3D *>((RootInterface *)po->pNative);
    sprite->scaled = scaled != 0;
    sprite->setImage(theImage);
    sprite->setAppearance(theAppearance);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01038F38  (file offset 0x38F38)  swvSprite3D_IsScaled ======================================== */
/* JSR-184 1.1, Sprite3D.isScaled: ISwerveObject slot 52 (+0xd0) of Sprite3D (kh_types.h
   SwerveSprite3DVtbl.IsScaled): *pScaled (a byte) = the native Sprite3D's (po->pNative, less 4 when not
   NULL) scaled flag (+0xa0, a word: 0 or 1 from swvSprite3D_Init, the M3G record's Boolean from
   swvM3G_ReadSprite3D), its low byte. No error frame. Evidence: 0x01038f38 - 0x01038f4c (`subne r0, r0,
   #4`, `ldr r0, [r0, #0xa0]` / `strb r0, [r1]` / `bx lr`). */
void api::Sprite3D_IsScaled(ISwerveObject *po, uint8 *pScaled)
{
  const Sprite3D *sprite = static_cast<Sprite3D *>((RootInterface *)po->pNative);
  *pScaled = (uint8)sprite->scaled;
}

/* ==== 0x01038F50  (file offset 0x38F50)  swvSprite3D_SetAppearance =================================== */
/* JSR-184 1.1, Sprite3D.setAppearance: ISwerveObject slot 45 (+0xb4) of Sprite3D (kh_types.h
   SwerveSprite3DVtbl.SetAppearance): swvSprite3D_SetAppearanceValue(the native Sprite3D's (po->pNative,
   less 4 when not NUL), the appearance's native object (pNative less 4, NULL kept)); no error frame, a
   tail jump (Ghidra had pasted the native's code here). Evidence: 0x01038f50 - 0x01038f6c (`subne r0,
   r0, #4`, `cmp r1, #0` / `ldrne r1, [r1, #4]` / `subne r1, r1, #4`, `b 0x01023ff4`). */
void api::Sprite3D_SetAppearance(ISwerveObject *po, ISwerveObject *pAppearance)
{
  Sprite3D *sprite = static_cast<Sprite3D *>((RootInterface *)po->pNative);
  Appearance *theAppearance;

  theAppearance = (Appearance *)(pAppearance != NULL ? static_cast<Appearance *>((RootInterface *)pAppearance->pNative) : NULL);
  sprite->setAppearance(theAppearance);
}

/* ==== 0x01038F70  (file offset 0x38F70)  swvSprite3D_SetCrop ========================================= */
/* JSR-184 1.1, Sprite3D.setCrop(cropX, cropY, width, height): ISwerveObject slot 53 (+0xd4) of Sprite3D
   (kh_types.h SwerveSprite3DVtbl.SetCrop): in an error frame, swvSprite3D_SetCropValue(the native
   Sprite3D's (po->pNative, less 4 when not NUL), x, y, width, height); height is the stack fifth
   argument. Returns 0, or on an error its result code (swv_ErrorToResult). Evidence: 0x01038f70 -
   0x01038fe4 (`ldr r5, [sp, #0xa8]`, `str r5, [sp]` / `bl 0x01020bcc` with r1 - r3 kept). */
int32 api::Sprite3D_SetCrop(ISwerveObject *po, int32 x, int32 y, int32 width, int32 height)
{
  int32 result = 0;
  int32 error;
  Sprite3D *sprite;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    sprite = static_cast<Sprite3D *>((RootInterface *)po->pNative);
    sprite->setCrop(x, y, width, height);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01038FE8  (file offset 0x38FE8)  swvSprite3D_SetImage ======================================== */
/* JSR-184 1.1, Sprite3D.setImage: ISwerveObject slot 47 (+0xbc) of Sprite3D (kh_types.h
   SwerveSprite3DVtbl.SetImage): in an error frame, a NULL image (its native object, pNative less 4)
   throws -1302 (NullPointerException, as the spec), then swvSprite3D_SetImageValue(the native
   Sprite3D's (po->pNative, less 4 when not NUL), image), which also resets the crop rectangle. Returns
   0, or on an error its result code (swv_ErrorToResult). Evidence: 0x01038fe8 - 0x01039064 (`subne r6,
   r0, #4`, `ldrne r0, [r5, #4]` / `subne r5, r0, #4` / `cmp r5, #0` / `bleq swv_Throw`, `bl
   0x010241f4`). */
int32 api::Sprite3D_SetImage(ISwerveObject *po, ISwerveObject *pImage)
{
  int32 result = 0;
  int32 error;
  Sprite3D *sprite;
  Image2D *theImage;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    sprite = static_cast<Sprite3D *>((RootInterface *)po->pNative);
    theImage = (Image2D *)(pImage != NULL ? static_cast<Image2D *>((RootInterface *)pImage->pNative) : NULL);
    if (theImage == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    sprite->setImage(theImage);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0100EC40  (file offset 0x0EC40)  swvSprite3D_Construct ============================================= */
/* The constructor of Sprite3D: inlined by the compiler into swvSprite3D_New (0x0100EC40), the 0xa4 bytes it allocates;
   written out here as the class constructor the C++ needs (the factory calls it). */
Sprite3D::Sprite3D()
{
  cropHeight = 0;
  cropWidth = 0;
  cropX = 0;
  cropY = 0;
  image = 0;
  appearance = 0;
  scaled = 0;
}


}   /* namespace swv */
