/* image2d.cpp - Image2D */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x0100350C  (file offset 0x0350C)  swvImage2D_AllocatePlanes =================================== */
/* GUESS: name. Sizes an Image2D's data (+0x1c, a byte array; swv_types.h, Image2D) for its width (+0x34),
   height (+0x38) and format (+0x40), with paletteSize palette entries (0: not palettised) and sets the
   planes' offsets: palettised, the palette (+0x2c) at 0, 2 bytes an entry, then the indices (+0x30), a
   byte a pixel; else no palette (-1) and the RGB565 pixels (+0x30) at 0, 2 bytes a pixel; then, for a
   format with alpha (ALPHA 0x60, LUMINANCE_ALPHA 0x62, RGBA 0x64), the alpha plane (+0x3c, a byte an entry
   or pixel), else -1. A palettised image gets at least 0x200 bytes. swvArray_SetCount sizes the array. A
   mutable image (+0x44) or an ALPHA one has its colours (the palette, or the pixels) set to 0xff bytes
   (white), and a mutable one with alpha its whole alpha plane (a byte a pixel, even palettised) too
   (thunk_swv_memset). swvImage2D_InitFromPixelsValue (0) and swvImage2D_InitFromPaletteValue (the entries,
   at most 256) call it. No result (r0 is the last callee's): void. Ghidra had added two parameters.
   Evidence: 0x0100350c - 0x01003600 (`mul r6, r0, r2`, `strle r0, [r4, #0x2c]` / `strgt r1, [r4, #0x2c]`,
   `mlagt r1, r5, r2, r1` / `str r1, [r4, #0x30]` / `mlale r1, r6, r2, r1` / `addgt r1, r1, r6`, `cmp r2,
   #0x64` / `cmpne r2, #0x62` / `cmpne r2, #0x60`, `str r1, [r4, #0x3c]` / `add r1, r0, r1`, `cmp r1,
   #0x200` / `movlt`, `bl 0x01023184`, `ldrle r0, [r4, #0x30]` / `movle r5, r6` / `ldrgt r0, [r4, #0x2c]` /
   `lsl r2, r5, #1` / `bl 0x01039df0`, `cmpne r7, #0`, `ldr r1, [r4, #0x20]!` / `mov r2, r6` / `bl
   0x01039df0`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases,
   the same. */
void Image2D::allocatePlanes(int32 paletteSize)
{
  int32 pixels = height * width;
  int32 theFormat;
  int32 hasAlpha;
  int32 size;
  int32 offset;
  int32 colours;

  if (paletteSize > 0) {
    paletteOffset = 0;
    indexOffset = paletteSize * 2;
    size = paletteSize * 2 + pixels;
  }
  else {
    paletteOffset = -1;
    indexOffset = 0;
    size = pixels * 2;
  }
  theFormat = format;
  hasAlpha = theFormat == 0x64 || theFormat == 0x62 || theFormat == 0x60;
  if (hasAlpha == 0)
    alphaOffset = -1;
  else {
    alphaOffset = size;
    size += paletteSize > 0 ? paletteSize : pixels;
  }
  if (paletteSize > 0 && size < 0x200)
    size = 0x200;
  data.setCount(size);
  if (isMutable != 0 || format == 0x60) {
    offset = paletteSize > 0 ? paletteOffset : indexOffset;
    colours = paletteSize > 0 ? paletteSize : pixels;
    memset(data.items + offset, 0xff, (uint32)colours << 1);
    if (isMutable != 0 && hasAlpha != 0)
      memset(data.items + alphaOffset, 0xff, (uint32)pixels);
  }
}

/* ==== 0x01006438  (file offset 0x06438)  swvImage2D_CopyFrom ========================================= */
/* GUESS: name. Makes an Image2D a copy of source (JSR-184 1.1, Object3D.duplicate, the Image2D part): the
   Object3D part (swvObject3D_CopyFrom), the format (+0x40), mutable (+0x44), the width and height (+0x34,
   +0x38), the data (the engine byte array at +0x1c: items +0x20, count +0x24; resized by
   swvArray_SetCount, source's bytes put in by the array's Move, engine vtable slot +8) and the palette,
   index plane and alpha plane offsets (+0x2c, +0x30, +0x3c). Returns image. Called by the Image2D
   duplicate (swvImage2D_Clone), the DepthImage's (swvDepthImage_Clone) and swvProceduralImage_CopyFrom.
   Ghidra had given it two phantom parameters, and the Move a phantom fifth argument. Evidence: 0x01006438
   - 0x010064c0 (`bl 0x01006518`, the +0x40 / +0x44 / +0x34 / +0x38 copies, `add r6, r4, #0x1c` / `add r7,
   r5, #0x1c`, `ldr r1, [r5, #0x24]` / `bl 0x01023184`, `ldr r3, [r7, #8]` / `ble`, `ldr r2, [r1, #8]` /
   `ldr r2, [r6, #4]` / `ldr r1, [r7, #4]` / `blx ip`, the +0x2c / +0x30 / +0x3c copies, `mov r0, r4`).
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
Image2D *Image2D::copyFrom(Image2D *source)
{
  ByteArray *theData = &data;
  const ByteArray *sourceData = &source->data;

  Object3D::copyFrom(source);
  format = source->format;
  isMutable = source->isMutable;
  width = source->width;
  height = source->height;
  theData->setCount(source->data.count);
  if (sourceData->count > 0) {
    /* engine virtual call, slot +0x8: the array's Move (source items, destination items, count) */
    theData->move(sourceData->items, theData->items, sourceData->count);
  }
  paletteOffset = source->paletteOffset;
  indexOffset = source->indexOffset;
  alphaOffset = source->alphaOffset;
  return this;
}

/* ==== 0x01006F8C  (file offset 0x06F8C)  swvImage2D_Clone ============================================ */
/* GUESS: name. The Image2D's duplicate (JSR-184 1.1, Object3D.duplicate), slot +0x10 of its engine vtable
   0x01001DAC: a new plain Image2D (swv_New_2(0x48), swvImage2D_Construct), held on the cleanup stack
   (swvCleanupStack_Push) while swvImage2D_CopyFrom fills it from image, then taken off
   (swvCleanupStack_Pop) and returned (NULL when the allocation failed; the copy is then called with NULL,
   as in the binary). Ghidra had given it three phantom parameters. Evidence: 0x01006f8c - 0x01006fe8 (`mov
   r0, #0x48` / `bl 0x0102cbe0`, `movs r4, r0` / `blne 0x01027b6c`, `cmp r4, #0` / `beq`, `bl 0x0100f8e8` /
   `bl 0x0101807c`, `bl 0x01006438`, `bl 0x0100f8e8` / `bl 0x0101715c`, `mov r0, r4`; r1 = 0 for swv_New_2,
   not read). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the
   same. */
Object3D *Image2D::clone()
{
  Image2D *copy = (Image2D *)(operator new(0x48));

  if (copy != NULL)
    new (copy) Image2D();
  if (copy != NULL)
    swv::cleanupStack()->push(copy);
  copy->copyFrom(this);
  if (copy != NULL)
    swv::cleanupStack()->pop(copy);
  return copy;
}

/* ==== 0x01007D70  (file offset 0x07D70)  swvImage2D_InitFromPixelsValue ============================== */
/* GUESS: name. Builds an unpalettised, immutable Image2D (JSR-184 1.1, Image2D(format, width, height,
   image)); the format, width > 0 and height > 0 (-1301) and NULL image (-1302) checks are its BREW-facing
   caller's (swvImage2D_InitFromPixels, Image2D slot 18). Here error -1301 (IllegalArgumentException) when
   the length bytes of pixels are fewer than swvImage2D_BytesPerPixel * width * height, as the spec lists;
   not mutable (+0x44 = 0), the format (+0x40), width (+0x34) and height (+0x38); its storage
   (swvImage2D_AllocatePlanes, no palette); then each pixel converted by swvImage2D_ConvertPixel into the
   16-bit colour plane (the data +0x20 at +0x30) and the alpha plane (swvImage2D_AlphaPlane). Differs from
   1.1: error -4 (not a SwerveError code; GUESS: an engine size limit) when the width or the height is
   0x8000 or more (or negative), which the spec bounds only by memory. r0 is left the spent pixel count:
   void. Evidence: 0x01007d70 - 0x01007e28 (`orr r0, r2, r3` / `asrs r0, r0, #0xf` / `mvnne r0, #3` / `blne
   0x0102f7e0`, `mul sl, sb, r8`, `bl 0x01011ab8` / `mul r0, r7, sl` / `cmp fp, r0` / `bllt`, the four
   `str`, `mov r1, #0` / `bl 0x0100350c`, `ldr r0, [r4, #0x30]` / `ldr r1, [r4, #0x20]`, `bl 0x01011bb4`,
   the loop `bl 0x01025bc4` / `add r5, r5, r7` / `cmp r0, #0` / `sub sl, sl, #1` / `bgt`). Verified against
   the binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the
   same. */
void Image2D::initFromPixels(int32 format, int32 width, int32 height, int32 length, const uint8 *pixels)
{
  int32 count;
  int32 bytesPerPixel;
  uint16 *colour;
  uint8 *alpha;

  if (((width | height) >> 15) != 0)
    swv::throwError(0xfffffffc);
  count = height * width;
  bytesPerPixel = Image2D::bytesPerPixel(format);
  if (length < bytesPerPixel * count)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  isMutable = 0;
  this->format = format;
  this->width = width;
  this->height = height;
  allocatePlanes(0);
  colour = (uint16 *)(data.items + indexOffset);
  alpha = alphaPlane();
  for (; count > 0; count--) {
    Image2D::convertPixel(pixels, format, colour, alpha);
    colour++;
    alpha++;
    pixels += bytesPerPixel;
  }
}

/* ==== 0x01007E30  (file offset 0x07E30)  swvImage2D_InitFromPaletteValue ============================= */
/* GUESS: name. Builds a palettised, immutable Image2D (JSR-184 1.1, Image2D(format, width, height, image,
   palette)); the format, width > 0 and height > 0 (-1301) and NULL image or palette (-1302) checks are its
   BREW-facing caller's (swvImage2D_InitFromPalette, Image2D slot 19). Here error -1301
   (IllegalArgumentException) when the indexLength index bytes are fewer than width * height, or when the
   palette's paletteLength bytes are fewer than 256 entries and not a whole number of entries (the spec's
   (palette.length < 256*C) && (palette.length % C != 0); swv_rt_sdiv the division); not mutable (+0x44 =
   0), the format (+0x40), width (+0x34) and height (+0x38); its storage (swvImage2D_AllocatePlanes, with
   the palette's entries, at most 256); the width * height index bytes copied to the index plane (the data
   +0x20 at +0x30); then that many palette colours (the first 256 only, as the spec says) converted by
   swvImage2D_ConvertPixel into the palette (swvImage2D_Palette, RGB565) and its alpha
   (swvImage2D_AlphaPlane). Differs from 1.1: error -4 (not a SwerveError code) when the width or the
   height is 0x8000 or more (or negative). r0 is left the spent entry count: void. Evidence: 0x01007e30 -
   0x01007f38 (`asrs r0, r0, #0xf` / `blne 0x0102f7e0`, `mul fp, sl, sb`, `bl 0x01011ab8`, `ldr r0, [sp,
   #0x28]` / `cmp r0, fp` / `bllt`, `cmp r8, r6, lsl #8` / `bge`, `bl 0x010001f4` / `cmp r1, #0` / `blne`,
   the four `str`, `bl 0x010001f4` / `cmp r0, #0x100` / `movgt r8, #0x100`, `bl 0x0100350c`, `ldr r1, [sp,
   #0x2c]` / `bl 0x01039dec`, `bl 0x0100ffe4`, `bl 0x01011bb4`, the loop `bl 0x01025bc4` / `add r5, r5, r6`
   / `cmp r0, #0` / `sub r8, r8, #1` / `bgt`). Verified against the binary under emulation (unicorn,
   callees stubbed): 3,000 cases with the others of its round, the same. */
void Image2D::initFromPalette(int32 format, int32 width, int32 height, int32 indexLength, const IndexBuffer *indices, int32 paletteLength, const uint8 *palette)
{
  int32 count;
  int32 bytesPerPixel;
  int32 entries;
  uint16 *colour;
  uint8 *alpha;

  if (((width | height) >> 15) != 0)
    swv::throwError(0xfffffffc);
  count = height * width;
  bytesPerPixel = Image2D::bytesPerPixel(format);
  if (indexLength < count)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  if (paletteLength < bytesPerPixel << 8 && (paletteLength % bytesPerPixel) != 0)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  isMutable = 0;
  this->format = format;
  this->width = width;
  this->height = height;
  entries = (paletteLength / bytesPerPixel);
  if (entries > 0x100)
    entries = 0x100;
  allocatePlanes(entries);
  memcpy(data.items + indexOffset, indices, (uint32)count);
  colour = this->palette();
  alpha = alphaPlane();
  for (; entries > 0; entries--) {
    Image2D::convertPixel(palette, format, colour, alpha);
    colour++;
    alpha++;
    palette += bytesPerPixel;
  }
}

/* ==== 0x01007F40  (file offset 0x07F40)  swvImage2D_InitEmptyValue =================================== */
/* GUESS: name. Makes the Image2D image an empty image: error -4 (swv_Throw; not a SwerveError code) when
   the width or the height is 0x8000 or more (or negative); mutable (+0x44) 1 - immutable, the width
   (+0x34), height (+0x38) and format (+0x40); then its storage (swvImage2D_AllocatePlanes, no palette, a
   tail jump), which fills a mutable image (and an ALPHA one) with 0xff, opaque white (JSR-184 1.1,
   Image2D(format, width, height): "All pixels in the image are initialized to opaque white"). Called by
   swvImage2D_InitEmpty, swvImage2D_InitEmptyEx and swvDepthImage_InitEmptyValue. Ghidra had shown
   swvImage2D_AllocatePlanes's body here. Evidence: 0x01007f40 - 0x01007f88 (`orr r0, r2, r3` / `asrs r0,
   r0, #0xf` / `blne 0x0102f7e0`, `rsb r0, r7, #1` / `str r0, [r4, #0x44]`, the three `str`, `mov r1, #0` /
   `b 0x0100350c`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases
   with the others of its round, the same. */
void Image2D::initEmpty(int32 format, int32 width, int32 height, int32 immutable)
{
  if (((width | height) >> 15) != 0)
    swv::throwError(0xfffffffc);
  isMutable = 1 - immutable;
  this->width = width;
  this->height = height;
  this->format = format;
  allocatePlanes(0);
}

/* ==== 0x0100E5B0  (file offset 0x0E5B0)  swvImage2D_New ============================================== */
/* GUESS: name. The type factory's routine for type 10, the Image2D (swvFactoryTable_RegisterTypes
   registers it; swvFactory_New(10) jumps to it): a native Image2D, swv_New_2(0x48) (r1 set to 0, which
   swv_New_2 does not read) and, when that is not NULL, its constructor swvImage2D_Construct; returns it.
   Ghidra had typed it int. Evidence: 0x0100e5b0 - 0x0100e5d0 (`mov r1, #0` / `mov r0, #0x48` / `bl
   0x0102cbe0`, `movs r4, r0` / `movne r0, r4` / `blne 0x01027b6c`, `mov r0, r4`). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,600 cases with the others of its round, the same.
   */
Image2D *Image2D::create()
{
  Image2D *object = (Image2D *)(operator new(0x48));

  if (object != NULL)
    new (object) Image2D();
  return object;
}

/* ==== 0x0100F154  (file offset 0x0F154)  swvImage2D_AlphaStride ====================================== */
/* GUESS: name. The row stride of an Image2D's alpha plane (one byte a pixel): its row pitch (+0x34, in
   pixels) when its format (+0x40) has alpha, JSR-184 1.1, Image2D: ALPHA 0x60, LUMINANCE_ALPHA 0x62 or
   RGBA 0x64, else 0. Evidence: 0x0100f154 - 0x0100f16c (`cmp #0x64` / `cmpne #0x60` / `cmpne #0x62`,
   `ldreq` +0x34, `movne` 0; Ghidra tested the three twice). Only swvGraphics3D_BindImageValue
   (Graphics3D.bindTarget of an Image2D) uses it, as the target's alpha stride (+0x88). */
int32 Image2D::alphaStride() const
{
  int32 theFormat = format;
  int32 stride;

  if (theFormat == 0x64 || theFormat == 0x60 || theFormat == 0x62)
    stride = width;
  else
    stride = 0;
  return stride;
}

/* ==== 0x0100F6F8  (file offset 0x0F6F8)  swvImage2D_StorageFormat ==================================== */
/* GUESS: name. The format an Image2D is stored in: its JSR-184 format (+0x40; JSR-184 1.1, Image2D) with
   LUMINANCE_ALPHA (0x62) as RGBA (0x64) and LUMINANCE (0x61) as RGB (0x63) (GUESS: luminance is kept as
   RGB565, its alpha in the alpha plane); ALPHA (0x60), RGB, RGBA unchanged. Evidence: 0x0100f6f8 -
   0x0100f710 (`cmp #0x62` / `moveq #0x64` / `bxeq lr`, `cmp #0x61` / `moveq #0x63`).
   swvGraphics3D_BindImageValue (Graphics3D.bindTarget of an Image2D) wants RGB or RGBA, so it also takes
   LUMINANCE and LUMINANCE_ALPHA images, which JSR-184 1.1 refuses (IllegalArgumentException);
   swvRaster_SetTexture uses it too. */
int32 Image2D::storageFormat() const
{
  int32 theFormat = format;

  if (theFormat == 0x62)
    return 0x64;
  if (theFormat == 0x61)
    theFormat = 0x63;
  return theFormat;
}

/* ==== 0x0100F714  (file offset 0x0F714)  swvImage2D_Height =========================================== */
/* GUESS: name. A native Image2D's height (+0x38; its width is swvImage2D_Width, +0x34). Evidence:
   0x0100f714 - 0x0100f718 (`ldr r0, [r0, #0x38]` / `bx lr`); its callers take width * height
   (swvDepthImage_InitEmptyValue) or check both against 1 << +0x54 / +0x58 (swvProceduralImage_Generate).
   swvProceduralImage_Height calls it after bringing the image up to date. */
int32 Image2D::getHeight() const
{
  return height;
}

/* ==== 0x0100FFE4  (file offset 0x0FFE4)  swvImage2D_Palette ========================================== */
/* GUESS: name. A palettised Image2D's palette, RGB565 (two bytes an entry, at most 256): its data (+0x20)
   + the palette's offset (+0x2c), or NULL when the offset is -1 (no palette). Its alpha, a byte an entry,
   is then the alpha plane (swvImage2D_AlphaPlane, +0x3c); the pixels are indices (swvImage2D_Indices,
   +0x30). Evidence: 0x0100ffe4 - 0x0100fff8 (`cmn r1, #1`, `ldrne` / `addne`, `moveq r0, #0`); its callers
   swvImage2D_InitFromPaletteValue and swvM3G_ReadImage2D fill it one colour at a time. */
uint16 *Image2D::palette() const
{
  int32 offset = paletteOffset;
  uint16 *palette;

  if (offset != -1)
    palette = (uint16 *)(data.items + offset);
  else
    palette = NULL;
  return palette;
}

/* ==== 0x0100FFFC  (file offset 0x0FFFC)  swvImage2D_ColourStride ===================================== */
/* GUESS: name. The row stride, in bytes, of an Image2D's colour data (RGB565, two bytes a pixel): its row
   pitch (+0x34, in pixels) * 2. Evidence: 0x0100fffc - 0x01010004 (`ldr r0, [r0, #0x34]` / `mov r0, r0,
   lsl #1`). Only swvGraphics3D_BindImageValue (GUESS: bindTarget) uses it, as the target's stride (+0x1c).
   */
int32 Image2D::colourStride() const
{
  return width << 1;
}

/* ==== 0x01010084  (file offset 0x10084)  swvImage2D_Pixels =========================================== */
/* GUESS: name. An Image2D's pixels (RGB565): its own method at engine vtable +0x30 called with the image,
   its result returned (in the binary a tail jump: `ldr r1, [r0]` / `ldr r2, [r1, #0x30]` / `add r1, r2,
   r1` / `bx r1`, 0x01010084 - 0x01010090; Ghidra had dropped the receiver and the result). The static
   engine vtables put Image2D's and DepthImage's swvImage2D_Indices and ProceduralImage's
   swvProceduralImage_Indices at +0x30 (the index plane, a byte a pixel: the name Pixels is a GUESS from
   the callers). Used by swvGraphics3D_BindImageValue (GUESS: bindTarget; the target's pixels, +0x20) and
   swvImage2D_GetPixels (BREW slot 25); the Background clear swvRenderer_ClearBackground makes the same
   call itself. */
void *Image2D::pixels()
{
  return (void *)this->indices();
}

/* ==== 0x01011960  (file offset 0x11960)  swvImage2D_Width ============================================ */
/* GUESS: name. A native Image2D's width (+0x34, also its row pitch in pixels; the height is
   swvImage2D_Height, +0x38). Evidence: 0x01011960 - 0x01011964 (`ldr r0, [r0, #0x34]` / `bx lr`).
   swvProceduralImage_Width calls it after bringing the image up to date. */
int32 Image2D::getWidth() const
{
  return width;
}

/* ==== 0x01011AB8  (file offset 0x11AB8)  swvImage2D_BytesPerPixel ==================================== */
/* GUESS: name. The bytes a pixel of a JSR-184 Image2D format takes in the pixels an application gives
   (JSR-184 1.1, Image2D, its format constants): LUMINANCE_ALPHA (0x62) 2, RGB (0x63) 3, RGBA (0x64) 4,
   anything else (ALPHA 0x60, LUMINANCE 0x61) 1; SwerveImageFormat, swv_types.h. Evidence: 0x01011ab8 -
   0x01011adc (`cmp r0, #0x62` / `moveq r0, #2` / `bxeq lr`, the same for 0x63 and 0x64, `movne r0, #1`).
   Used by the Image2D constructors and set (swvImage2D_InitFromPixelsValue,
   swvImage2D_InitFromPaletteValue, swvDepthImage_InitValue, swvImage2D_SetValue, swvDepthImage_SetValue)
   and the M3G reader (swvM3G_ReadPixel, swvM3G_ReadImage2D). */
int32 Image2D::bytesPerPixel(int32 format)
{
  int32 bytes;

  if (format == 0x62)
    bytes = 2;
  else if (format == 0x63)
    bytes = 3;
  else if (format == 0x64)
    bytes = 4;
  else
    bytes = 1;
  return bytes;
}

/* ==== 0x01011BB4  (file offset 0x11BB4)  swvImage2D_AlphaPlane ======================================= */
/* GUESS: name. An Image2D's alpha plane: its data (+0x20) + the plane's offset (+0x3c), or NULL when
   the offset is -1 (no alpha). Evidence: 0x01011bb4 - 0x01011bc8 (`cmn r1, #1`, `ldrne` / `addne`,
   `moveq r0, #0`). */
uint8 *Image2D::alphaPlane() const
{
  int32 offset = alphaOffset;
  uint8 *plane;

  if (offset != -1)
    plane = data.items + offset;
  else
    plane = NULL;
  return plane;
}

/* ==== 0x01011BCC  (file offset 0x11BCC)  swvImage2D_Indices ========================================== */
/* GUESS: name. A palettised Image2D's pixels, a byte each (the palette index): its data (+0x20) + the
   index plane's offset (+0x30), or NULL when the offset is -1. Evidence: 0x01011bcc - 0x01011be0 (`ldr r1,
   [r0, #0x30]`, `cmn r1, #1`, `ldrne` / `addne`, `moveq r0, #0`); its function was created by
   ghidra_scripts/SwvImage2DIndices.java (auto-analysis had folded it into swvProceduralImage_Indices,
   which tail-jumps here). swvImage2D_InitFromPaletteValue copies the indices there. */
uint8 *Image2D::indices() const
{
  int32 offset = indexOffset;
  uint8 *indices;

  if (offset != -1)
    indices = data.items + offset;
  else
    indices = NULL;
  return indices;
}

/* ==== 0x0101DBF8  (file offset 0x1DBF8)  swvM3G_ReadImage2D ========================================== */
/* GUESS: name. M3G file format section 11.10, Image2D (ObjectType 10): reads the record into the native
   Image2D image: the Object3D part (swvM3G_ReadObject3D), the format (+0x40, ALPHA 0x60 .. RGBA 0x64),
   isMutable (+0x44), the width (+0x34) and height (+0x38) (error -1202, the file is bad, for 0, -4 for
   0x8000 or more). A mutable image has no pixel data: swvImage2D_AllocatePlanes(image, 0) lays its planes
   out and sets them to 0xff (JSR-184 1.1, Image2D(format, width, height): opaque white; a tail jump, whose
   code Ghidra had pasted here). Otherwise the palette (Byte[], swvM3G_ReadCount): none, then the pixels
   themselves (a Byte[] of at least width * height pixel specifiers, swvImage2D_BytesPerPixel bytes each,
   else -1202; swvM3G_ReadPixel each, the colour into the plane at +0x20 + +0x30 and the alpha into the
   alpha plane, swvImage2D_AlphaPlane, when there is one; any beyond width * height read and dropped); else
   its colours (error -1202 for a size not a multiple of the pixel's below 256 entries; differs from
   section 11.10: a longer palette is not refused, its first 256 entries are kept), each written to the
   palette (swvImage2D_Palette) and its alpha to the alpha plane, then the indices (a Byte[] of at least
   width * height, else -1202, swvM3G_ReadByte, into +0x20 + +0x30). For ALPHA (0x60) swvM3G_ReadPixel
   writes no colour (swvImage2D_ConvertPixel), so the colour stored is whatever the local held (a stack
   slot the code never sets: the r1 .. r3 it saved on entry). The size tests use swv_rt_udiv (ARM's
   __rt_udiv): its remainder (r1) is the size less quotient * bytes per pixel here, its prototype giving
   the quotient only. Evidence: 0x0101dbf8 - 0x0101de24 (r0 and r1 kept for swvM3G_ReadObject3D: Ghidra had
   dropped them and given the function the saved r1 .. r3 as parameters; `orr r0, r7, r5` / `movs r0, r0,
   asr #15` / `mvnne r0, #3`; `ldmiane` / `bne 0x0100350c`; `cmp r7, r9, lsl #8` / `bcs` / `cmp r1, #0` the
   remainder, `cmp r0, #0x100` / `movgt`; the palette's `do` loop (`subs r7, r7, r9` / `bne`), the colour
   at sp + 4 and the alpha at sp; the pixels' `while` loop, the colour at sp + 8 and the alpha at sp + 4;
   `cmp r1, r0` / `blhi`, `cmp r0, r5` / `blcc` the -1202s). */
void Image2D::read(M3GRecord *stream)
{
  int32 theFormat;
  uint32 theWidth;
  uint32 theHeight;
  uint32 pixels;
  int32 bytesPerPixel;
  uint32 size;
  int32 colours;
  uint16 *palette;
  uint16 *colourPlane;
  uint8 *alphaPlane;
  uint8 *indices;
  uint8 index;
  uint16 colour;
  uint8 alpha;

  Object3D::read(stream);
  theFormat = stream->readByteInRange(0x5f, 0x65);
  isMutable = stream->readBoolean();
  theWidth = stream->readUInt32();
  theHeight = stream->readUInt32();
  if (theWidth == 0 || theHeight == 0)
    swv::throwError(SWVE_BAD_FILE);
  if ((theWidth | theHeight) >> 15 != 0)
    swv::throwError(-4);
  height = theHeight;
  width = theWidth;
  format = theFormat;
  if (isMutable != 0)
    allocatePlanes(0);
  else {
    pixels = theWidth * theHeight;
    bytesPerPixel = Image2D::bytesPerPixel(theFormat);
    size = stream->readCount(1);
    if (size != 0) {
      if (size < (uint32)bytesPerPixel << 8 &&
          size - ((uint32)size / bytesPerPixel) * (uint32)bytesPerPixel != 0)
        swv::throwError(SWVE_BAD_FILE);
      colours = ((uint32)size / bytesPerPixel);
      if (colours > 0x100)
        colours = 0x100;
      allocatePlanes(colours);
      palette = this->palette();
      alphaPlane = this->alphaPlane();
      do {
        stream->readPixel(theFormat, &colour, &alpha);
        if (colours > 0) {
          *palette++ = colour;
          if (alphaPlane != NULL)
            *alphaPlane++ = alpha;
          colours--;
        }
        size -= bytesPerPixel;
      } while (size != 0);
      size = stream->readCount(1);
      if (size < pixels)
        swv::throwError(SWVE_BAD_FILE);
      indices = data.items + indexOffset;
      for (; size != 0; size--) {
        index = stream->readByte();
        if (pixels != 0) {
          *indices++ = index;
          pixels--;
        }
      }
    }
    else {
      size = stream->readCount(1);
      if (bytesPerPixel * pixels > size)
        swv::throwError(SWVE_BAD_FILE);
      allocatePlanes(0);
      colourPlane = (uint16 *)(data.items + indexOffset);
      alphaPlane = this->alphaPlane();
      for (; size != 0; size -= bytesPerPixel) {
        stream->readPixel(theFormat, &colour, &alpha);
        if (pixels != 0) {
          *colourPlane++ = colour;
          if (alphaPlane != NULL)
            *alphaPlane++ = alpha;
          pixels--;
        }
      }
    }
  }
}

/* ==== 0x01023174  (file offset 0x23174)  swvImage2D_Resize =========================================== */
/* GUESS: name. Gives an Image2D a new width (+0x34) and height (+0x38) and sizes its data again
   (swvImage2D_AllocatePlanes, not palettised: 0; a tail jump into a routine Ghidra had pasted here, its
   unreachable blocks the warnings it gave). Its caller is swvProceduralImage_Generate (the procedural
   image made 1 << +0x54 by 1 << +0x58 when its size differs; Ghidra had dropped the height there). Returns
   nothing. Evidence: 0x01023174 - 0x01023180 (`str r1, [r0, #0x34]` / `str r2, [r0, #0x38]` / `mov r1, #0`
   / `b 0x0100350c`); the call at 0x01018550 with r2 1 << +0x58. Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void Image2D::resize(int32 width, int32 height)
{
  this->width = width;
  this->height = height;
  allocatePlanes(0);
}

/* ==== 0x01023D30  (file offset 0x23D30)  swvImage2D_SetValue ========================================= */
/* JSR-184 1.1, Image2D.set(x, y, width, height, image) on the native Image2D image (size the bytes of
   pixels); its BREW-facing caller swvImage2D_Set (Image2D slot 29) first refuses x < 0, y < 0, width <= 0
   and height <= 0 (-1301) and NULL pixels (-1302). Here error -1301 (IllegalArgumentException; swv_Throw,
   which does not return) unless the rectangle is inside the image (+0x34 / +0x38; signed compares of the
   wrapped sums), not empty, and size holds at least swvImage2D_BytesPerPixel * width * height bytes; then
   -1300 (IllegalStateException) when the image is not mutable (+0x44); then each pixel converted by
   swvImage2D_ConvertPixel into the 16-bit colour plane (the data +0x20 at +0x30, row pitch the width) and
   the alpha plane (swvImage2D_AlphaPlane). Evidence: 0x01023d30 - 0x01023e38 (`ldr r0, [r0, #0x40]` / `bl
   0x01011ab8`, Ghidra had dropped the format; `cmp r4, #0` / `cmpge r9, #0` / `ble`, `add r0, r4, r9` /
   `cmp r0, r1` / `bgt`, the same for y, `mulle` / `mulle` / `cmple r0, r8` / `ble`, `mla r2, r0, r7, r4`,
   the loops `cmp r4, r9` / `blt` and `cmp r10, r0` / `blt`). Callers: swvImage2D_Set and
   swvDepthImage_SetValue. */
void Image2D::set(int32 x, int32 y, int32 width, int32 height, int32 size, const uint8 *pixels)
{
  int32 theFormat = format;
  int32 bytesPerPixel = Image2D::bytesPerPixel(theFormat);
  int32 offset;
  uint8 *colour;
  uint8 *alpha;
  int32 row;
  int32 column;

  if (x < 0 || width <= 0 || (int32)((uint32)x + (uint32)width) > this->width || y < 0
      || height <= 0 || (int32)((uint32)y + (uint32)height) > this->height
      || (int32)((uint32)bytesPerPixel * ((uint32)height * (uint32)width)) > size)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  if (isMutable == 0)
    swv::throwError(SWVE_ILLEGAL_STATE);
  offset = this->width * y + x;
  colour = data.items + indexOffset + offset * 2;
  alpha = alphaPlane() + offset;
  for (row = 0; row < height; row++) {
    for (column = 0; column < width; column++) {
      Image2D::convertPixel(pixels, theFormat, (uint16 *)(colour + column * 2), alpha + column);
      pixels += bytesPerPixel;
    }
    colour += this->width * 2;
    alpha += this->width;
  }
}

/* ==== 0x01025BC4  (file offset 0x25BC4)  swvImage2D_ConvertPixel ===================================== */
/* GUESS: name. Converts one pixel of the JSR-184 format format (SwerveImageFormat) at pixel into the
   engine's RGB565 colour (*colour) and alpha byte (*alpha). The bytes a pixel and their order are
   JSR-184 1.1's (Image2D.ALPHA, LUMINANCE, LUMINANCE_ALPHA "luminance and alpha values, in that order",
   RGB, RGBA): ALPHA writes the alpha only, LUMINANCE the colour only, LUMINANCE_ALPHA both, RGB the
   colour only, RGBA both; any other format writes nothing. The luminance goes to each of R, G and B (as
   JSR-184 1.1, Image2D: "Luminance to RGB: The luminance value is replicated to each of R, G and B"),
   each truncated to 5 / 6 / 5 bits. Callers: swvImage2D_InitFromPixelsValue (each pixel),
   swvImage2D_InitFromPaletteValue (each palette colour), swvM3G_ReadPixel and swvImage2D_SetValue. For
   ALPHA the colour is left as it was, and for LUMINANCE and RGB the alpha (those images have no alpha
   plane). Evidence: 0x01025bc4 - 0x01025c88 (`sub r1, r1, #0x60` / `cmp r1, #4` / `addls pc, pc, r1,
   lsl #2` / `pop {pc}` the table, `lsr r1, r0, #3` / `lsl r1, r1, #0xb` / `orr r1, r1, ip, lsl #5` /
   `orr r1, r1, lr, lsr #3` / `strh r1, [r2]`, `strb r0, [r3]`). */
void Image2D::convertPixel(const uint8 *pixel, int32 format, uint16 *colour, uint8 *alpha)
{
  switch (format) {
  case SWV_IMAGE_ALPHA:
    *alpha = pixel[0];
    break;
  case SWV_IMAGE_LUMINANCE:
    *colour = (uint16)(((pixel[0] >> 3) << 11) | ((pixel[0] >> 2) << 5) | (pixel[0] >> 3));
    break;
  case SWV_IMAGE_LUMINANCE_ALPHA:
    *colour = (uint16)(((pixel[0] >> 3) << 11) | ((pixel[0] >> 2) << 5) | (pixel[0] >> 3));
    *alpha = pixel[1];
    break;
  case SWV_IMAGE_RGB:
    *colour = (uint16)(((pixel[0] >> 3) << 11) | ((pixel[1] >> 2) << 5) | (pixel[2] >> 3));
    break;
  case SWV_IMAGE_RGBA:
    *colour = (uint16)(((pixel[0] >> 3) << 11) | ((pixel[1] >> 2) << 5) | (pixel[2] >> 3));
    *alpha = pixel[3];
    break;
  }
}

/* ==== 0x01026100  (file offset 0x26100)  swvImage2D_GetType ========================================== */
/* A routine Ghidra has no function for, reached only through the this-adjusting thunk at 0x01001DE8 (`sub
   r0, r0, #4` / `b`), slot +0x4 of the Image2D's second engine vtable 0x01001DB4 (the object's +4; its
   first, 0x01001DAC: the destructor 0x01029914, slot +0x4 swvM3G_ReadImage2D; the tables stored by
   swvImage2D_Construct); written from its disassembly (0x01026100 - 0x01026104). GUESS: name. The
   Image2D's getType: returns 10 (SWVT_IMAGE2D, SwerveObjectType; the M3G ObjectType of the class, M3G file
   format section 12). object is not read. Evidence: `mov r0, #0xa` / `bx lr`. */
int32 Image2D::imageType() const
{
  return SWVT_IMAGE2D;
}

/* ==== 0x01027B6C  (file offset 0x27B6C)  swvImage2D_Construct ======================================== */
/* GUESS: name. The Image2D constructor (swv_types.h, Image2D; 0x48 bytes), also the base of the DepthImage
   (swvDepthImage_New) and the procedural image (swvProceduralImage_Construct): the Object3D part
   (swvObject3D_Construct), the tables 0x01001DAC at +0 and 0x01001DB4 at +4; the data (+0x1c, an embedded
   engine array: its base table 0x01001EAC, then 0x01001FAC; +0x20 .. +0x28 0); the palette, index plane
   and alpha plane offsets (+0x2c, +0x30, +0x3c) -1 (none), the width and height (+0x34, +0x38) 0, the
   format (+0x40) RGB 0x63 (99) and not mutable (+0x44 0). Evidence: 0x01027b6c - 0x01027be0 (`mov r4, r0`
   / `bl 0x01027c34`, the literals 0x01027be4 / 0x01027be8 / 0x01027bec / 0x01027bf0, the stores in this
   order, `mov r0, #0x63` / `str r0, [r4, #0x40]`, `mvn r0, #0` at #0x2c, #0x30, #0x3c, `mov r0, r4`).
   Returns the object (r0; the callers do not read it). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
Image2D::Image2D()
{
  data.items = 0;
  data.count = 0;
  data.capacity = 0;
  format = 99;
  isMutable = 0;
  width = 0;
  paletteOffset = 0xffffffff;
  height = 0;
  indexOffset = 0xffffffff;
  alphaOffset = 0xffffffff;
}

/* ==== 0x01029914  (file offset 0x29914)  swvImage2D_Destroy ========================================== */
/* GUESS: name. The Image2D's destructor (slot +0 of its table 0x01001DAC; swv_types.h, Image2D): its two
   tables stored again (0x01001DAC at +0, 8 bytes on at +4); the data (+0x1c, a byte array, its items +0x20
   the pixels) torn down inline as swvByteArray_Destroy does (its vtable 0x01001FAC, the items freed and,
   when the count +0x24 is -1, the new buffer +0x28; then the root table 0x0100203C); then the Object3D
   part (swvObject3D_Destroy, 0) and, when deleting is set, the image freed (helper_free's second entry,
   0x0102990c; a tail jump at 0x01029980). swvDepthImage_Destroy and swvProceduralImage_Destroy call it for
   their Image2D part. Evidence: 0x01029914 - 0x01029984 (`str r0, [r5]` / `add r0, r0, #8` / `str r0, [r5,
   #4]`, `str r0, [r5, #0x1c]` / `ldr r0, [r5, #0x20]` / `bl 0x01029908`, `cmn r0, #1` / `ldreq r0, [r4,
   #0xc]` / `bleq 0x01029908`, `str r0, [r4]`, `bl 0x01029a54`, `cmp r6, #0` / `bne 0x0102990c`). Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
Image2D::~Image2D()
{
}

/* ==== 0x01030AAC  (file offset 0x30AAC)  swvImage2D_GetAlphaPlane ==================================== */
/* GUESS: name. ISwerveObject slot 27 (+0x6c) of Image2D (swv_InitVtbl_Image2D's pVtbl[0x1b]); a Swerve
   extension, as swvImage2D_GetPixels: *pAlpha = swvImage2D_AlphaPlane of the native image (po->pNative,
   +4, less 4), its alpha plane or NULL. Evidence: 0x01030aac - 0x01030ac8 (`ldr r0, [r0, #4]` / `subne
   r0, r0, #4`, `bl 0x01011bb4`, `str r0, [r4]`). */
void api::Image2D_GetAlphaPlane(ISwerveObject *po, uint8 **pAlpha)
{
  Image2D *image = static_cast<Image2D *>((RootInterface *)po->pNative);
  *pAlpha = image->alphaPlane();
}

/* ==== 0x01030ACC  (file offset 0x30ACC)  swvImage2D_GetFormat ======================================== */
/* JSR-184 1.1, Image2D.getFormat: ISwerveObject slot 22 (+0x58) of Image2D (swv_InitVtbl_Image2D's
   pVtbl[0x16]): *pFormat = the native image (po->pNative, +4, less 4)'s format (+0x40,
   SwerveImageFormat: ALPHA 0x60 .. RGBA 0x64, as the spec's constants). Evidence: 0x01030acc -
   0x01030ae0 (`ldr r0, [r0, #4]` / `subne r0, r0, #4`, `ldr r0, [r0, #0x40]` / `str r0, [r1]`). */
void api::Image2D_GetFormat(ISwerveObject *po, int32 *pFormat)
{
  const Image2D *image = static_cast<Image2D *>((RootInterface *)po->pNative);
  *pFormat = image->format;
}

/* ==== 0x01030AE4  (file offset 0x30AE4)  swvImage2D_GetHeight ======================================== */
/* JSR-184 1.1, Image2D.getHeight: ISwerveObject slot 24 (+0x60) of Image2D (swv_InitVtbl_Image2D's
   pVtbl[0x18]): *pHeight = the native image (po->pNative, +4, less 4)'s engine vtable +0x28, its height
   (swvImage2D_Height for an Image2D, swvProceduralImage_Height for a ProceduralImage, which makes its
   pixels first). Evidence: 0x01030ae4 - 0x01030b0c (`ldr r0, [r0, #4]` / `subne r0, r0, #4`, `ldr r1,
   [r0]` / `ldr r2, [r1, #0x28]` / `add r1, r2, r1` / `blx r1`, `str r0, [r4]`). */
void api::Image2D_GetHeight(ISwerveObject *po, int32 *pHeight)
{
  Image2D *image = static_cast<Image2D *>((RootInterface *)po->pNative);
  /* engine virtual call, slot +0x28: the height, swvImage2D_Height or swvProceduralImage_Height */
  *pHeight = image->getHeight();
}

/* ==== 0x01030B10  (file offset 0x30B10)  swvImage2D_GetPalette ======================================= */
/* GUESS: name. ISwerveObject slot 26 (+0x68) of Image2D (swv_InitVtbl_Image2D's pVtbl[0x1a]); a Swerve
   extension, as swvImage2D_GetPixels: *pPalette = the native image (po->pNative, +4, less 4)'s palette,
   its data (+0x20) + the palette's offset (+0x2c), or NULL when the offset is -1 (swvImage2D_Palette's
   work, inline). Evidence: 0x01030b10 - 0x01030b34 (`ldr r2, [r0, #0x2c]` / `cmn r2, #1`, `ldrne r0,
   [r0, #0x20]` / `addne r0, r0, r2`, `moveq r0, #0`, `str r0, [r1]`). */
void api::Image2D_GetPalette(ISwerveObject *po, uint16 **pPalette)
{
  const Image2D *image = static_cast<Image2D *>((RootInterface *)po->pNative);
  int32 offset;

  offset = image->paletteOffset;
  *pPalette = offset != -1 ? (uint16 *)(image->data.items + offset) : NULL;
}

/* ==== 0x01030B38  (file offset 0x30B38)  swvImage2D_GetPixels ======================================== */
/* GUESS: name. ISwerveObject slot 25 (+0x64) of Image2D (swv_InitVtbl_Image2D's pVtbl[0x19]; a Swerve
   extension: JSR-184 1.1's Image2D has no such method, only getFormat, getWidth, getHeight, isMutable
   and set): *pPixels = swvImage2D_Pixels of the native object (po->pNative, +4, less 4). Evidence:
   0x01030b38 - 0x01030b54 (`ldr r0, [r0, #4]` / `subne r0, r0, #4`, `bl 0x01010084`, `str r0, [r4]`). */
void api::Image2D_GetPixels(ISwerveObject *po, void **pPixels)
{
  Image2D *image = static_cast<Image2D *>((RootInterface *)po->pNative);
  *pPixels = image->pixels();
}

/* ==== 0x01030B58  (file offset 0x30B58)  swvImage2D_GetWidth ========================================= */
/* JSR-184 1.1, Image2D.getWidth: ISwerveObject slot 23 (+0x5c) of Image2D (swv_InitVtbl_Image2D's
   pVtbl[0x17]): *pWidth = the native image (po->pNative, +4, less 4)'s engine vtable +0x24, its width
   (swvImage2D_Width for an Image2D, swvProceduralImage_Width for a ProceduralImage, which makes its
   pixels first). Evidence: 0x01030b58 - 0x01030b80 (`ldr r0, [r0, #4]` / `subne r0, r0, #4`, `ldr r1,
   [r0]` / `ldr r2, [r1, #0x24]` / `add r1, r2, r1` / `blx r1`, `str r0, [r4]`). */
void api::Image2D_GetWidth(ISwerveObject *po, int32 *pWidth)
{
  Image2D *image = static_cast<Image2D *>((RootInterface *)po->pNative);
  /* engine virtual call, slot +0x24: the width, swvImage2D_Width or swvProceduralImage_Width */
  *pWidth = image->getWidth();
}

/* ==== 0x01030C54  (file offset 0x30C54)  swvImage2D_InitFromPixels =================================== */
/* GUESS: name. ISwerveObject slot 18 (+0x48) of Image2D (swv_InitVtbl_Image2D's pVtbl[0x12]; JSR-184 1.1,
   Image2D(format, width, height, image)): in an error frame, error -1301 (IllegalArgumentException;
   swv_Throw, which does not return) unless 0x60 <= format <= 0x64 (ALPHA, LUMINANCE, LUMINANCE_ALPHA, RGB,
   RGBA), width > 0 and height > 0; -1302 (NullPointerException) for NULL pixels; then
   swvImage2D_InitFromPixelsValue builds the native object (po->pNative, +4, less 4) from the size bytes of
   pixels; returns 0, or on an error its result code (swv_ErrorToResult). Evidence: 0x01030c54 - 0x01030d08
   (r10 / r9 the stack arguments size and pixels, `sub r0, r4, #0x60` / `cmp r0, #4` / `blhi`, `cmp r5, #0`
   / `blle`, `cmp r6, #0` / `blle`, `cmp r9, #0` / `bleq`, `bl 0x01007d70` with the six, r7 the result). */
int32 api::Image2D_InitFromPixels(ISwerveObject *po, int32 format, int32 width, int32 height, int32 size, const uint8 *pixels)
{
  int32 result = 0;
  int32 error;
  ErrorFrame frame;
  Image2D *image;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    if ((uint32)format - 0x60 > 4)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    if (width < 1)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    if (height < 1)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    if (pixels == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    image = static_cast<Image2D *>((RootInterface *)po->pNative);
    image->initFromPixels(format, width, height, size, pixels);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01030D14  (file offset 0x30D14)  swvImage2D_InitEmpty ======================================== */
/* JSR-184 1.1, Image2D(format, width, height): ISwerveObject slot 20 (+0x50) of Image2D
   (swv_InitVtbl_Image2D's pVtbl[0x14]): in an error frame, error -1301 (IllegalArgumentException;
   swv_Throw, which does not return) unless 0x60 <= format <= 0x64 (ALPHA, LUMINANCE, LUMINANCE_ALPHA,
   RGB, RGBA), width > 0 and height > 0 (as the spec); then swvImage2D_InitEmptyValue on the native
   object (po->pNative, +4, less 4) with 0, a mutable image filled with opaque white; returns 0, or on
   an error its result code (swv_ErrorToResult). Evidence: 0x01030d14 - 0x01030db4 (`sub r0, r4, #0x60`
   / `cmp r0, #4` / `blhi`, `cmp r5, #0` / `blle`, `cmp r6, #0` / `blle`, `mov r3, #0` / `str r3, [sp]`
   the fifth argument, `bl 0x01007f40`). */
int32 api::Image2D_InitEmpty(ISwerveObject *po, int32 format, int32 width, int32 height)
{
  int32 result = 0;
  int32 error;
  ErrorFrame frame;
  Image2D *image;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    if ((uint32)format - 0x60 > 4)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    if (width < 1)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    if (height < 1)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    image = static_cast<Image2D *>((RootInterface *)po->pNative);
    image->initEmpty(format, width, height, 0);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01030DBC  (file offset 0x30DBC)  swvImage2D_InitFromPalette ================================== */
/* GUESS: name. ISwerveObject slot 19 (+0x4c) of Image2D (swv_InitVtbl_Image2D's pVtbl[0x13]; JSR-184 1.1,
   Image2D(format, width, height, image, palette)): in an error frame, error -1301
   (IllegalArgumentException; swv_Throw, which does not return) unless 0x60 <= format <= 0x64, width > 0
   and height > 0; -1302 (NullPointerException) for NULL indices or a NULL palette; then
   swvImage2D_InitFromPaletteValue builds the native object (po->pNative, +4, less 4) from the indexSize
   bytes of indices and the paletteSize bytes of palette; returns 0, or on an error its result code
   (swv_ErrorToResult). Evidence: 0x01030dbc - 0x01030e8c (r0 - r3 pushed, the stack arguments at sp + 0xd0
   .. 0xdc: indexSize, indices r7, paletteSize r10, palette r8; the format, width and height `blhi` /
   `blle` checks, `cmp r7, #0` / `bleq`, `cmp r8, #0` / `bleq`, `stmia sp, {r0, r7, r10}` / `str r8, [sp,
   #0xc]` / `bl 0x01007e30`, r9 the result). */
int32 api::Image2D_InitFromPalette(ISwerveObject *po, int32 format, int32 width, int32 height, int32 indexSize, const IndexBuffer *indices, int32 paletteSize, const uint8 *palette)
{
  int32 result = 0;
  int32 error;
  ErrorFrame frame;
  Image2D *image;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    if ((uint32)format - 0x60 > 4)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    if (width < 1)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    if (height < 1)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    if (indices == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    if (palette == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    image = static_cast<Image2D *>((RootInterface *)po->pNative);
    image->initFromPalette(format, width, height, indexSize, indices, paletteSize, palette);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01030E98  (file offset 0x30E98)  swvImage2D_InitEmptyEx ====================================== */
/* GUESS: name. A Swerve form of JSR-184 1.1, Image2D(format, width, height) with a flag: ISwerveObject
   slot 21 (+0x54) of Image2D (swv_InitVtbl_Image2D's pVtbl[0x15]): in an error frame, error -1301
   (IllegalArgumentException; swv_Throw, which does not return) unless 0x60 <= format <= 0x64 (ALPHA,
   LUMINANCE, LUMINANCE_ALPHA, RGB, RGBA), width > 0 and height > 0 (as the spec); then
   swvImage2D_InitEmptyValue on the native object (po->pNative, +4, less 4) with immutable != 0 (0:
   mutable and white, as swvImage2D_InitEmpty; otherwise immutable, its pixels left as allocated: GUESS
   for the Image2D(format, image) form, the caller filling them through swvImage2D_GetPixels); returns
   0, or on an error its result code (swv_ErrorToResult). Evidence: 0x01030e98 - 0x01030f40 (the fifth
   argument from the stack, `ldr r9, [sp, #0xb0]`; the checks as swvImage2D_InitEmpty; `movs r3, r9` /
   `movne r3, #1` / `str r3, [sp]`, `bl 0x01007f40`). */
int32 api::Image2D_InitEmptyEx(ISwerveObject *po, int32 format, int32 width, int32 height, int32 immutable)
{
  int32 result = 0;
  int32 error;
  ErrorFrame frame;
  Image2D *image;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    if ((uint32)format - 0x60 > 4)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    if (width < 1)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    if (height < 1)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    image = static_cast<Image2D *>((RootInterface *)po->pNative);
    image->initEmpty(format, width, height, immutable != 0);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01030F48  (file offset 0x30F48)  swvImage2D_IsMutable ======================================== */
/* JSR-184 1.1, Image2D.isMutable: ISwerveObject slot 28 (+0x70) of Image2D (swv_InitVtbl_Image2D's
   pVtbl[0x1c]): *pMutable = the native image (po->pNative, +4, less 4)'s mutable word (+0x44), its low
   byte. Evidence: 0x01030f48 - 0x01030f5c (`ldr r0, [r0, #4]` / `subne r0, r0, #4`, `ldr r0, [r0,
   #0x44]` / `strb r0, [r1]`). */
void api::Image2D_IsMutable(ISwerveObject *po, uint8 *pMutable)
{
  const Image2D *image = static_cast<Image2D *>((RootInterface *)po->pNative);
  *pMutable = (uint8)image->isMutable;
}

/* ==== 0x01030F60  (file offset 0x30F60)  swvImage2D_Set ============================================== */
/* ISwerveObject slot 29 (+0x74) of Image2D (swv_InitVtbl_Image2D's pVtbl[0x1d]; JSR-184 1.1,
   Image2D.set(x, y, width, height, image)): in an error frame, error -1301 (IllegalArgumentException;
   swv_Throw, which does not return) for x < 0, y < 0, width <= 0 or height <= 0; -1302
   (NullPointerException) for NULL pixels; then swvImage2D_SetValue on the native object (po->pNative,
   +4, less 4) with the size bytes of pixels; returns 0, or on an error its result code
   (swv_ErrorToResult). Evidence: 0x01030f60 - 0x01031024 (the stack arguments height r7, size, pixels
   r10 at sp + 0xb8 .. 0xc0; `cmp r4, #0` / `bllt`, `cmp r5, #0` / `bllt`, `cmp r6, #0` / `blle`, `cmp
   r7, #0` / `blle`, `cmp r10, #0` / `bleq`, `bl 0x01023d30` with the seven, r8 the result). */
int32 api::Image2D_Set(ISwerveObject *po, int32 x, int32 y, int32 width, int32 height, int32 size, const uint8 *pixels)
{
  int32 result = 0;
  int32 error;
  ErrorFrame frame;
  Image2D *image;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    image = static_cast<Image2D *>((RootInterface *)po->pNative);
    if (x < 0)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    if (y < 0)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    if (width < 1)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    if (height < 1)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    if (pixels == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    image->set(x, y, width, height, size, pixels);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

}   /* namespace swv */
