/* depth_image.cpp - DepthImage */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x010070C4  (file offset 0x070C4)  swvDepthImage_Clone ========================================= */
/* GUESS: name. The DepthImage's duplicate (JSR-184 1.1, Object3D.duplicate; the class is Swerve's own),
   slot +0x10 of its engine vtable 0x01001E64: a new DepthImage (swvDepthImage_New) held on the cleanup
   stack while the Image2D part is copied (swvImage2D_CopyFrom), then the depth plane (the halfword array
   at +0x48: items +0x4c, count +0x50; resized by swvArray_SetCount and filled by its Move, engine vtable
   slot +8), the depth scale and offset (+0x58, +0x5c, floats as uint32 bits) and the not-yet-converted
   flag (+0x60); then taken off (swv_CleanupPop) and returned. Ghidra had dropped the Move's count.
   Evidence: 0x010070c4 - 0x01007160 (`bl 0x0100e63c`, `movs r8, r0` / `beq`, `bl 0x0100f8e8` / `bl
   0x0101807c`, `bl 0x01006438`, `add r6, r4, #0x48` / `ldr r1, [r5, #0x50]` / `bl 0x01023184`, `ldr r3,
   [r7, #8]` / `blx ip`, the +0x58 / +0x5c / +0x60 copies, `mov r0, #0` / `popeq`, `bl 0x010171a0`, `mov
   r0, r8`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the
   same. */
Object3D *DepthImage::clone()
{
  DepthImage *copy = DepthImage::create();
  HalfwordArray *plane;
  const HalfwordArray *sourcePlane;

  if (copy != NULL)
    swv::cleanupStack()->push(copy);
  copy->copyFrom(this);
  plane = &copy->field_48;
  sourcePlane = &field_48;
  plane->setCount(field_48.count);
  if (sourcePlane->count > 0) {
    /* engine virtual call, slot +0x8: the array's Move (source items, destination items, count) */
    plane->move(sourcePlane->items, plane->items, sourcePlane->count);
  }
  copy->depthScale = depthScale;
  copy->depthOffset = depthOffset;
  copy->field_60 = field_60;
  if (copy != NULL)
    swv::cleanupPop(copy);
  return copy;
}

/* ==== 0x01007F8C  (file offset 0x07F8C)  swvDepthImage_InitValue ===================================== */
/* GUESS: name. Makes the DepthImage (class 24, GUESS: the name; Swerve's own, not JSR-184: an RGB
   Image2D with a 16-bit depth plane) image an RGB image (swvImage2D_InitFromPixelsValue, RGB 0x63) of
   width x height from data, whose length bytes hold the RGB pixels and after them the depth plane, two
   bytes a pixel: error -1301 (IllegalArgumentException) when length is below (3 + 2) * width * height;
   then the depth plane (+0x48, a halfword array: +0x4c the items, +0x50 the count) sized to width *
   height (swvArray_SetCount) and the depth values copied in. Returns the plane (the copy is a tail jump).
   Called by swvDepthImage_Init (slot 30). Evidence: 0x01007f8c - 0x01008004 (`mov r1, #0x63` / `bl
   0x01007d70` with r8 / r7 on the stack, `mul r4, r6, r4`, `bl 0x01011ab8` / `add r1, r0, #2` / `mul` /
   `cmp r8, r0` / `bllt swv_Throw`, `add r0, r5, #0x48` / `bl 0x01023184`, `ldr r0, [r5, #0x4c]` / `lsl
   r2, r4, #1` / `mla r1, r6, r4, r7` / `b 0x01039dec`). */
uint16 *DepthImage::init(int32 width, int32 height, int32 length, const uint8 *data)
{
  int32 count;
  int32 bytesPerPixel;

  initFromPixels(0x63, width, height, length, data);
  count = height * width;
  bytesPerPixel = Image2D::bytesPerPixel(0x63);
  if (length < (bytesPerPixel + 2) * count)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  field_48.setCount(count);
  /* the binary: a tail jump to the thunk */
  return (uint16 *)memcpy(((uint16 *)field_48.items), data + bytesPerPixel * count, (uint32)(count * 2));
}

/* ==== 0x0100800C  (file offset 0x0800C)  swvDepthImage_InitEmptyValue ================================ */
/* GUESS: name. Makes the DepthImage (class 24, GUESS: the name; Swerve's own, not JSR-184: an RGB
   Image2D with a 16-bit depth plane) image a blank RGB image of width x height
   (swvImage2D_InitEmptyValue, RGB 0x63, mutable: opaque white) and its depth plane (+0x48, a halfword
   array, swvArray_SetCount to swvImage2D_Width * swvImage2D_Height) all 0xffff (0xff bytes: the farthest).
   Returns the plane (the fill is a tail jump). Called by swvDepthImage_InitEmpty (slot 31). Evidence:
   0x0100800c - 0x01008060 (`mov r3, #0` / `str r3, [sp]`, `mov r1, #0x63` / `bl 0x01007f40`, `bl
   0x01011960` / `bl 0x0100f714` / `mul r5, r0, r5`, `add r0, r4, #0x48` / `bl 0x01023184`, `lsl r2, r5,
   #1` / `ldr r0, [r4, #0x4c]` / `mov r1, #0xff` / `b 0x01039df0`). */
uint16 *DepthImage::initEmpty(int32 width, int32 height)
{
  int32 count;

  Image2D::initEmpty(0x63, width, height, 0);
  count = Image2D::getWidth();
  count = Image2D::getHeight() * count;
  field_48.setCount(count);
  /* the binary: a tail jump to the thunk */
  return (uint16 *)memset(((uint16 *)field_48.items), 0xff, (uint32)(count * 2));
}

/* ==== 0x0100E63C  (file offset 0x0E63C)  swvDepthImage_New =========================================== */
/* GUESS: name. The type factory's routine for type 24, the DepthImage (swvFactory_New(24) jumps to it):
   swv_New_2(0x64) (r1 set to 0, which swv_New_2 does not read) and, when that gives an object, its
   constructor written inline: the Image2D part (swvImage2D_Construct), its two engine vtables 0x01001E64
   and 0x01001E6C; the depth plane at +0x48, a halfword array built inline (vtable 0x01001FC0; the items,
   count and capacity 0), the depth scale 1.0 (+0x58) and offset 0 (+0x5c), and +0x60 1 (swv_types.h
   DepthImage). The object (NULL too) is returned. Ghidra had typed it int *. Evidence: 0x0100e63c -
   0x0100e6a8 (`mov r0, #0x64` / `bl 0x0102cbe0` / `movs r4, r0` / `beq`, `bl 0x01027b6c`, the two vtable
   stores, `str r1, [r4, #0x4c]` .. `str r2, [r4, #0x48]`, `mov r0, #1` / `str r0, [r4, #0x60]`). Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round,
   the same. */
DepthImage *DepthImage::create()
{
  DepthImage *image = new DepthImage;

  return (DepthImage *)image;
}

/* ==== 0x0101D37C  (file offset 0x1D37C)  swvDepthImage_ConvertDepth ================================== */
/* GUESS: name. Turns the depth plane of a DepthImage (class 24, GUESS: the name; Swerve's own, not
   JSR-184: an RGB Image2D with a 16-bit depth plane) image (+0x4c, +0x50 values) into z-buffer values for
   camera, in place and once: only while +0x60 is set (the plane still holds the image's own values) and
   camera is not NULL, and +0x60 is then cleared (also for a GENERIC camera, whose plane is left
   unchanged). Each value d becomes an eye-space depth: far (camera +0xe8) for 0, else d * the scale
   (+0x58) + the offset (+0x5c; swvDepthImage_SetDepthScale / SetDepthOffset), clamped to far above and
   near (+0xe4) below; then, by the projection (+0x88): PARALLEL (0x31) (z - near) * 4095 / (far - near),
   PERSPECTIVE (0x32) (1 - near / z) * far * 4095 / (far - near), times 65536, made an integer (swv_ffix)
   >> 12 (16 bits: 0 the near plane, 0xffff the far one). The Background clear swvRenderer_ClearBackground
   calls it before copying the plane into the z-buffer. Evidence: 0x0101d37c - 0x0101d548 (`ldr r0, [r0,
   #0x60]` / `cmpne r1, #0` / `beq`, `ldr r5, [r1, #0xe8]` / `ldr r6, [r1, #0xe4]` / `ldr r8, [r1, #0x88]`,
   `bl 0x0103f064`, `cmp r8, #0x31` / `cmp r8, #0x32`, `ldrh` / `moveq r0, r5`, `bl 0x0103f500` / `bl
   0x0103f604` +0x58 / `bl 0x0103eee8` +0x5c, `bl 0x0103f534` / `movhi`, `bl 0x0103f59c` / `movlo`, `bl
   0x0103f490` / `asr r0, r0, #0xc` / `strh`, `str r0, [r4, #0x60]` with 0). */
void DepthImage::convertDepth(const Camera *camera)
{
  float farZ;
  float nearZ;
  int32 projection;
  float range;
  float factor;
  float depth;
  uint32 raw;
  int32 i;

  if (field_60 != 0 && camera != NULL) {
    farZ = camera->far;
    nearZ = camera->near;
    projection = camera->projectionType;
    range = (farZ - nearZ);
    if (projection == 0x31) {
      factor = (4095.0f / range);
      for (i = 0; i < field_48.count; i++) {
        raw = ((uint16 *)field_48.items)[i];
        if (raw == 0)
          depth = farZ;
        else {
          depth = ((float)(int32)((int32)raw) * depthScale);
          depth = (depth + depthOffset);
        }
        if ((depth > farZ))
          depth = farZ;
        else if ((depth < nearZ))
          depth = nearZ;
        depth = ((depth - nearZ) * factor);
        depth = (depth * 65536.0f);
        ((uint16 *)field_48.items)[i] = (uint16)(static_cast<int32>(depth) >> 12);
      }
    }
    else if (projection == 0x32) {
      factor = ((farZ * 4095.0f) / range);
      for (i = 0; i < field_48.count; i++) {
        raw = ((uint16 *)field_48.items)[i];
        if (raw == 0)
          depth = farZ;
        else {
          depth = ((float)(int32)((int32)raw) * depthScale);
          depth = (depth + depthOffset);
        }
        if ((depth > farZ))
          depth = farZ;
        else if ((depth < nearZ))
          depth = nearZ;
        depth = (1.0f - (nearZ * (1.0f / depth)));
        depth = ((depth * factor) * 65536.0f);
        ((uint16 *)field_48.items)[i] = (uint16)(static_cast<int32>(depth) >> 12);
      }
    }
    field_60 = 0;
  }
}

/* ==== 0x0101E0B0  (file offset 0x1E0B0)  swvM3G_ReadDepthImage ======================================= */
/* GUESS: name. Slot +0x4 of the engine vtable 0x01001E64: the DepthImage's M3G reader (swv_types.h,
   Image2D: the DepthImage, class 24, a Swerve type). The Image2D part first (swvM3G_ReadImage2D), then two
   Float32s (swvM3G_ReadFloat32) into +0x5c and +0x58 (GUESS: the depth range), the depth plane (+0x48, a
   halfword array) sized to width * height (swvImage2D_Width, swvImage2D_Height, swvArray_SetCount), and
   with +0x44 clear each depth as a UInt16 (swvM3G_ReadUInt16) into its items (+0x4c), else the plane
   filled with 0xff bytes (thunk_swv_memset, a tail jump; GUESS: +0x44 marks a depth image cleared to the
   far plane, nothing stored for it). Returns nothing (r0 the last callee's). Evidence: 0x0101e0b0 -
   0x0101e140 (`bl 0x0101dbf8` with r0 and r1, `bl 0x01019a0c` / `str r0, [r4, #0x5c]`, `bl 0x01019a0c` /
   `str r0, [r4, #0x58]`, `bl 0x01011960`, `bl 0x0100f714`, `mul r7, r0, r5`, `bl 0x01023184`, `ldr r0,
   [r4, #0x44]` / `lslne r2, r7, #1` / `bne 0x01039df0`, the loop `bl 0x01019a98` / `strh r0, [r1]`).
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void DepthImage::read(M3GRecord *stream)
{
  int32 count;
  int32 i;

  Image2D::read(stream);
  depthOffset = stream->readFloat32();
  depthScale = stream->readFloat32();
  count = Image2D::getWidth();
  count = Image2D::getHeight() * count;
  field_48.setCount(count);
  if (isMutable != 0)
    memset(field_48.items, 0xff, (uint32)count << 1);
  else {
    for (i = 0; i < count; i++)
      ((uint16 *)field_48.items)[i] = stream->readUInt16();
  }
}

/* ==== 0x01023E44  (file offset 0x23E44)  swvDepthImage_SetValue ====================================== */
/* GUESS: name. The DepthImage's set (slot +0x34 of its engine vtable 0x01001E64, the Image2D's being
   swvImage2D_SetValue; for an image made by swvDepthImage_InitValue): swvImage2D_SetValue with the same
   seven arguments, then the depth plane's rectangle from the halfwords after the pixels (two bytes a
   pixel; -1301 IllegalArgumentException, swv_Throw, when size is less than (bytes a pixel,
   swvImage2D_BytesPerPixel of the format +0x40, + 2) * width * height) into the plane (+0x4c): in one copy
   when the rectangle starts at 0, 0 and spans the image's width (swvImage2D_Width; a tail jump to
   thunk_swv_memcpy), else row by row. Returns nothing (r0 is the copy's on the one-copy path; the callers,
   through the vtable, do not read it). Evidence: 0x01023e44 - 0x01023f28 (`stmib sp, {r2, fp}` / `str sb,
   [sp]` / `bl 0x01023d30`, `ldr r0, [r4, #0x40]` / `bl 0x01011ab8`, `mul r8, sb, r5`, `add r0, r0, #2` /
   `mul r1, r0, r8` / `cmp r1, r0` / `blgt 0x0102f7e0`, `mla sl, r8, sl, fp`, `orrs r0, r7, r6`, `bl
   0x01011960` / `cmp r0, r5`, `ldreq r0, [r4, #0x4c]` / `lsleq r2, r8, #1` / `beq 0x01039dec`, `mla r1,
   r0, r6, r7` / `add r4, r0, r1, lsl #1`, the loop 0x01023f04 - 0x01023f24). Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void DepthImage::set(int32 x, int32 y, int32 width, int32 height, int32 size, const uint8 *pixels)
{
  int32 count = height * width;
  const uint8 *depths;
  uint8 *row;
  int32 bytes;
  int32 imageWidth;
  int32 end;

  Image2D::set(x, y, width, height, size, pixels);
  bytes = Image2D::bytesPerPixel(format);
  if ((bytes + 2) * count > size)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  depths = pixels + count * bytes;
  if ((x | y) == 0 && Image2D::getWidth() == width)
    memcpy(field_48.items, depths, count * 2);
  else {
    end = y + height;
    imageWidth = Image2D::getWidth();
    row = field_48.items + (imageWidth * y + x) * 2;
    for (; y < end; y++) {
      memcpy(row, depths, width * 2);
      row += imageWidth * 2;
      depths += width * 2;
    }
  }
}

/* ==== 0x01026118  (file offset 0x26118)  swvDepthImage_GetType ======================================= */
/* A routine Ghidra has no function for, reached only through the this-adjusting thunk at 0x01001EA4 (`sub
   r0, r0, #4` / `b`), slot +0x4 of the DepthImage's second engine vtable 0x01001E6C (the object's +4; its
   first, 0x01001E64: the destructor 0x01029B74, slot +0x4 swvM3G_ReadDepthImage; the tables stored by
   swvDepthImage_New); written from its disassembly (0x01026118 - 0x0102611c). GUESS: name. The
   DepthImage's getType: returns 24 (SWVT_DEPTHIMAGE, SwerveObjectType; one of Swerve's own types). object
   is not read. Evidence: `mov r0, #0x18` / `bx lr`. */
int32 DepthImage::imageType() const
{
  return SWVT_DEPTHIMAGE;
}

/* ==== 0x01029B74  (file offset 0x29B74)  swvDepthImage_Destroy ======================================= */
/* GUESS: name. The DepthImage's destructor (slot +0 of its table 0x01001E64; swv_types.h, DepthImage,
   class 24): its two tables stored again (0x01001E64 at +0, 8 bytes on at +4); the depth plane (+0x48, a
   halfword array) torn down inline as swvHalfwordArray_Destroy does (its vtable 0x01001FC0, the items
   +0x4c freed and, when the count +0x50 is -1, the new buffer +0x54; then the root table 0x0100203C); then
   the Image2D part (swvImage2D_Destroy, 0) and, when deleting is set, the image freed (helper_free's
   second entry, 0x0102990c; a tail jump at 0x01029be0). Evidence: 0x01029b74 - 0x01029be4 (`str r0, [r5]`
   / `add r0, r0, #8` / `str r0, [r5, #4]`, `str r0, [r5, #0x48]` / `ldr r0, [r5, #0x4c]` / `bl
   0x01029908`, `cmn r0, #1` / `bleq 0x01029908`, `str r0, [r4]`, `bl 0x01029914`, `cmp r6, #0` / `bne
   0x0102990c`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases,
   the same. */
DepthImage::~DepthImage()
{
}

/* ==== 0x010392DC  (file offset 0x392DC)  swvDepthImage_GetDepthOffset ================================ */
/* GUESS: name. ISwerveObject slot 34 (+0x88) of DepthImage (swv_InitVtbl_DepthImage; Swerve's own
   class, no JSR-184 method): *pOffset = the native image's (po->pNative, less 4 when not NULL) depth
   offset (+0x5c, float bits; swvDepthImage_ConvertDepth reads it). No error frame. Evidence: 0x010392dc
   - 0x010392f0 (`subne r0, r0, #4`, `ldr r0, [r0, #0x5c]` / `str r0, [r1]` / `bx lr`). */
void api::DepthImage_GetDepthOffset(ISwerveObject *po, uint32 *pOffset)
{
  const DepthImage *image = static_cast<DepthImage *>((RootInterface *)po->pNative);
  *pOffset = Math::floatBits(image->depthOffset);
}

/* ==== 0x010392F4  (file offset 0x392F4)  swvDepthImage_GetDepthScale ================================= */
/* GUESS: name. ISwerveObject slot 32 (+0x80) of DepthImage (swv_InitVtbl_DepthImage; Swerve's own
   class, no JSR-184 method): *pScale = the native image's (po->pNative, less 4 when not NULL) depth
   scale (a depth value d is d * scale + offset in eye space) (+0x58, float bits;
   swvDepthImage_ConvertDepth reads it). No error frame. Evidence: 0x010392f4 - 0x01039308 (`subne r0,
   r0, #4`, `ldr r0, [r0, #0x58]` / `str r0, [r1]` / `bx lr`). */
void api::DepthImage_GetDepthScale(ISwerveObject *po, uint32 *pScale)
{
  const DepthImage *image = static_cast<DepthImage *>((RootInterface *)po->pNative);
  *pScale = Math::floatBits(image->depthScale);
}

/* ==== 0x0103937C  (file offset 0x3937C)  swvDepthImage_Init ========================================== */
/* GUESS: name. ISwerveObject slot 30 (+0x78) of DepthImage (swv_InitVtbl_DepthImage; Swerve's own
   class, no JSR-184 method): in an error frame, error -1301 (IllegalArgumentException) for a width or a
   height below 1 and -1302 (NullPointerException) for a NULL data, then swvDepthImage_InitValue(the
   native image's (po->pNative, less 4 when not NUL), width, height, length, data); data is the stack
   fifth argument. Returns 0, or on an error its result code (swv_ErrorToResult). Evidence: 0x0103937c -
   0x01039418 (`ldr r7, [sp, #0xb0]`, `cmp r4, #0` / `blle swv_Throw`, `cmp r5, #0` / `blle`, `cmp r7,
   #0` / `bleq`, `str r7, [sp]` / `bl 0x01007f8c`). */
int32 api::DepthImage_Init(ISwerveObject *po, int32 width, int32 height, int32 length, const uint8 *data)
{
  int32 result = 0;
  int32 error;
  DepthImage *image;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    if (width <= 0)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    if (height <= 0)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    if (data == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    image = static_cast<DepthImage *>((RootInterface *)po->pNative);
    image->init(width, height, length, data);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01039424  (file offset 0x39424)  swvDepthImage_InitEmpty ===================================== */
/* GUESS: name. ISwerveObject slot 31 (+0x7c) of DepthImage (swv_InitVtbl_DepthImage; Swerve's own
   class, no JSR-184 method): in an error frame, error -1301 (IllegalArgumentException) for a width or a
   height below 1, then swvDepthImage_InitEmptyValue(the native image's (po->pNative, less 4 when not
   NUL), width, height): white, the depth all far. Returns 0, or on an error its result code
   (swv_ErrorToResult). Evidence: 0x01039424 - 0x010394a4 (`cmp r4, #0` / `blle swv_Throw`, `cmp r5, #0`
   / `blle`, `bl 0x0100800c`). */
int32 api::DepthImage_InitEmpty(ISwerveObject *po, int32 width, int32 height)
{
  int32 result = 0;
  int32 error;
  DepthImage *image;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    if (width <= 0)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    if (height <= 0)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    image = static_cast<DepthImage *>((RootInterface *)po->pNative);
    image->initEmpty(width, height);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x010394AC  (file offset 0x394AC)  swvDepthImage_SetDepthOffset ================================ */
/* GUESS: name. ISwerveObject slot 35 (+0x8c) of DepthImage (swv_InitVtbl_DepthImage; Swerve's own
   class, no JSR-184 method): in an error frame, offset checked by swv_CheckFloat (error -1001 for NaN
   or an infinity) and stored as the native image's (po->pNative, less 4 when not NULL) depth offset
   (+0x5c; any finite value). Returns 0, or on an error its result code (swv_ErrorToResult). Evidence:
   0x010394ac - 0x0103950c (`subne r5, r0, #4`, `bl 0x0102ed04` / `str r0, [r5, #0x5c]`). */
int32 api::DepthImage_SetDepthOffset(ISwerveObject *po, float offset)
{
  int32 result = 0;
  int32 error;
  DepthImage *image;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    image = static_cast<DepthImage *>((RootInterface *)po->pNative);
    image->depthOffset = swv::checkFloat(offset);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01039510  (file offset 0x39510)  swvDepthImage_SetDepthScale ================================= */
/* GUESS: name. ISwerveObject slot 33 (+0x84) of DepthImage (swv_InitVtbl_DepthImage; Swerve's own
   class, no JSR-184 method): in an error frame, scale checked by swv_CheckFloat (error -1001 for NaN or
   an infinity), error -1301 (IllegalArgumentException) when it is below 0, then stored as the native
   image's (po->pNative, less 4 when not NULL) depth scale (+0x58). Returns 0, or on an error its result
   code (swv_ErrorToResult). Evidence: 0x01039510 - 0x01039580 (`subne r6, r0, #4`, `bl 0x0102ed04` on
   scale and on 0, `bl 0x0103f59c` / `blhi swv_Throw`, `str r5, [r6, #0x58]`). */
int32 api::DepthImage_SetDepthScale(ISwerveObject *po, float scale)
{
  int32 result = 0;
  int32 error;
  DepthImage *image;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    image = static_cast<DepthImage *>((RootInterface *)po->pNative);
    scale = swv::checkFloat(scale);
    if (!(0 <= scale))
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    image->depthScale = scale;
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0100E63C  (file offset 0x0E63C)  swvDepthImage_Construct =========================================== */
/* The constructor of DepthImage: inlined by the compiler into swvDepthImage_New (0x0100E63C), the 100 bytes it allocates;
   written out here as the class constructor the C++ needs (the factory calls it). */
DepthImage::DepthImage()
{
  field_48.items = 0;
  field_48.count = 0;
  depthScale = 1.0f;
  field_48.capacity = 0;
  field_60 = 1;
  depthOffset = 0;
}


}   /* namespace swv */
