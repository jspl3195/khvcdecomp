/* renderer.cpp - Renderer */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x0100300C  (file offset 0x0300C)  swvRenderer_AddRenderItem =================================== */
/* GUESS: name. Adds a submesh of node to the draw's render list (renderer +0x10, an engine dynamic array
   of 0x14-byte items: +0 the sort key, +4 the next item's index, 0 for none, +8 the submesh, +0xc the
   alpha factor, +0x10 the node; item 0 the head swvRenderer_BuildRenderList makes; +0x20 the item added
   last). The key: layer << 25 | blended << 24 | a 24-bit depth, so the list is drawn by layer, opaque
   before blended (JSR-184 1.1, Appearance.setLayer). Only a blended item has a depth, worked out once per
   node (*depth 0, the caller's counter: swvRenderer_CollectNode passes the same word for all of a node's
   submeshes): the z of the node's world position (swvNode_WorldMatrix [12] .. [14]) in view space (the
   view matrix +0x24's third row, +0x2c, +0x3c, +0x4c, and +0x5c: three swv_fmul and three swv_fadd), its
   float bits with the sign flipped >> 8 (arithmetic) clamped to 0 .. 0xffffff; the key takes 0xffffff less
   it, far first (painter's order). The item is the old count, the array grown by one (swvArray_GrowCount),
   its key, alpha factor (renderer +0xc), submesh and node stored; then linked in by key: right after the
   item added last when that one has the same key (and is not the head), else after the last item from the
   head whose key (a signed compare) is not above it. +0x20 then is the new item. Ghidra had dropped
   nothing; the callers' casts are gone. Evidence: 0x0100300c - 0x0100319c (`movs r7, r3` / `beq`, `ldr r0,
   [r5]` / `bne`, `bl 0x0100f950`, `bl 0x0103f604` x3 / `bl 0x0103eee8` x3, `eor r0, r0, #0x80000000` /
   `asr r0, r0, #8`, `movlt r0, #0` / `strgt r1, [r5]`, `rsb r6, r0, #0xff` / `add` / `add`, `add r1, r5,
   #1` / `bl 0x01023124`, `lsl r0, r0, #0x19` / `orr r0, r0, r7, lsl #24` / `bic r1, r6, #0xff000000`, `ldr
   r7, [lr]` / `cmp r7, r1` / `cmp r6, #0`, the walk 0x01003150 - 0x01003178 (`ble`), `str r5, [r4,
   #0x20]`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the
   same. */
void Renderer::addRenderItem(Node *node, int32 submesh, int32 blended, int32 layer, int32 *depth)
{
  Matrix4 *world;
  uint32 *item;
  uint8 *items;
  float z;
  uint32 behind = 0;
  uint32 key;
  int32 index;
  int32 last;
  int32 previous;
  int32 next;

  if (blended != 0) {
    if (*depth == 0) {
      world = node->worldMatrix();
      z = (world->m[12] * field_24[0].m[2]);
      z = ((world->m[13] * field_24[0].m[6]) + z);
      z = ((world->m[14] * field_24[0].m[10]) + z);
      z = (z + field_24[0].m[14]);
      *depth = (int32)Math::floatBits((-z)) >> 8;
      if (*depth < 0)
        *depth = 0;
      else if (*depth > 0xffffff)
        *depth = 0xffffff;
    }
    behind = 0xffffff - (uint32) * depth;
  }
  index = field_10.count;
  field_10.growCount(index + 1);
  key = (uint32)layer << 25 | (uint32)blended << 24 | (behind & 0xffffff);
  item = (uint32 *)(field_10.items + index * 0x14);
  item[0] = key;
  item[3] = Math::floatBits(field_0c);
  item[2] = (uint32)submesh;
  item[4] = (uint32)node;
  last = field_20;
  items = field_10.items;
  if (*(uint32 *)(items + last * 0x14) == key && last != 0) {
    next = *(int32 *)(items + last * 0x14 + 4);
    *(int32 *)(items + last * 0x14 + 4) = index;
    item[1] = (uint32)next;
  }
  else {
    next = 0;
    do {
      previous = next;
      next = *(int32 *)(items + previous * 0x14 + 4);
    } while (next != 0 && *(int32 *)(items + next * 0x14) <= (int32)key);
    *(int32 *)(items + index * 0x14 + 4) = next;
    *(int32 *)(field_10.items + previous * 0x14 + 4) = index;
  }
  field_20 = index;
}

/* ==== 0x01005104  (file offset 0x05104)  swvRenderer_ClearBackground ================================= */
/* GUESS: name. The renderer's (0x01002398) vtable +0x14, the Background clear (JSR-184 1.1,
   Graphics3D.clear(Background background) and the World's background in render(World):
   swvGraphics3D_ClearValue passes camera NULL, swvRenderer_RenderWorld the active camera) of the viewport
   cut to the target, in the bound Graphics3D (+4; rectangles swv_types.h): nothing when that is empty
   (+0x80, made again first by swvGraphics3D_ClipViewport when +0x7c asks; the binary checks +0x7c three
   times). The area: left / top the clipped viewport's (+0x6c / +0x70) less the clipped target's (+0x34 /
   +0x38), right / bottom those plus its width and height; the target's first pixel +0x44 (RGB565), row
   stride +0x1c, alpha plane +0x8c (stride +0x88). With no Background (the spec's defaults) the colour and
   alpha are cleared to 0 and the depth cleared. With one (swv_types.h): the colour clear (+0x3c) and the
   depth clear (+0x40) enables, and for a camera, a drawable projection (renderer +0x104 0) and a
   DepthImage image (its vtable +0x2c gives 0x18) the image's depth plane to copy too. Neither enable:
   nothing; no colour clear and no DepthImage: the depth clear alone. Without an image the area is filled
   with the colour (its RGB565, swv_ColourFromRGB / swv_ColourToRGB565, along the first row, then that row
   copied down) and the alpha plane with its alpha byte (+0x1c >> 24). With an image that covers the target
   1:1 (its +0x2c -1 or its +0x20 + +0x2c 0, GUESS; its height and width, vtable +0x28 / +0x24, the clipped
   target's; the crop rectangle, +0x2c .. +0x38, rounded and clamped by swv_RoundToInt32Clamped, GUESS, 0,
   0 and the image's size; the viewport, +0x58 .. +0x64, all of the target; an RGB image, +0x40 99; the
   stride two bytes a pixel) its pixels (vtable +0x30) are copied whole and a DepthImage's converted plane
   (swvDepthImage_ConvertDepth for the camera, kept at +0x9bc) whole into the depth buffer
   (swvRenderer_DepthBuffer; swv_memcpy through its thunk, a tail jump at 0x01005428). Otherwise the crop
   is mapped onto the viewport: du and dv the crop's width and height in 16.16 over the viewport's
   (swv_rt_sdiv); for a BORDER mode (0x20; REPEAT 0x21 wraps) the crop cut to the image, the viewport cut
   the same (all of it when the crop is outside, x + width < 0 or x >= the image width; a negative x moves
   the start, an end past the image shortens it), x and y clamped to -32767 .. 32767, u and v their 16.16
   (+ 0.5), the start moved inside the target when the viewport is cut by it (+0x68), then u and v wrapped
   into the image (its width and height << 16, the vtable read again for each step). The colour clear fills
   the four strips around the image's rectangle (swv_FillRect on the raster, +8: above, below, left, right)
   and draws it (swvRaster_SetImageTexture, swvRaster_DrawBackgroundImage), or fills the whole area when
   the rectangle misses it; a DepthImage fills the strips' depth (swvRenderer_ClearDepthRect, GUESS:
   0xffff) and copies its plane scaled into the rectangle (swvRenderer_CopyDepthImage, with the target
   width and the image's size), or, when the rectangle misses, sets the depth buffer to 0xffff
   (thunk_swv_memset) and then does the depth clear too. The depth clear sets the whole buffer, the clipped
   target's width times height, to 0xffff (a tail jump to thunk_swv_memset at 0x01005ea8). Returns nothing:
   the binary's r0 is what the last call or test left (0, the buffer, swvRenderer_CopyDepthImage's r0; its
   callers do not read it; Ghidra had read a word). The two clamp values are one literal pair (0x01005eb0,
   0x01005eb4; an earlier reading took them for a double). Differs from 1.1 (GUESS: left to its callers):
   no error -1301 (IllegalArgumentException) here for a background image in another format than the target,
   nor -1300 (IllegalStateException) when no target is bound. Evidence: 0x01005104 - 0x01005ea8 (`push {r0,
   r1, r2, ...}`, `ldr r0, [r5, #0x80]` / `popeq`, the three `blne 0x01026548`, `ldr r1, [r5, #0x44]` /
   `ldr r7, [r5, #0x1c]` / `ldr sb, [r5, #0x40]` / `ldr sl, [r5, #0x8c]`, `cmp fp, #0` / `beq 0x01005db8`,
   `ldr r0, [fp, #0x40]` / `ldr r0, [fp, #0x3c]`, `cmp r0, #0x18`, the fast path's compares 0x01005288 -
   0x010053a0 and `bl 0x01039dec`, `b 0x01039dec`, `bl 0x0103f500` / `bl 0x010001f4` twice, `cmp r0, #0x20`
   and the soft-float compares 0x010054e8 - 0x01005700, the clamps 0x01005704 - 0x01005754, `ldr r0, [r0,
   #0x68]`, the wrap loops 0x01005830 - 0x01005924, the five `bl 0x0100eca0`, `bl 0x0102329c` / `bl
   0x01024a8c`, the four `bl 0x01005f28`, `bl 0x0101d37c` / `str r0, [r4, #0x9bc]`, `bl 0x0100973c`, `strh
   r0, [ip]`, the `bl 0x01039dec` and `bl 0x01039df0` row loops, `mov r1, #0xff` / `b 0x01039df0`).
   Verified against the binary under emulation (unicorn, every callee stubbed but the soft-float routines
   and swv_rt_sdiv, run as compiled): 7,000 cases (1,000 of them set up for the whole-image copy), every
   call, its arguments and the stores the same, 0 mismatches. */
void Renderer::clearBackground(Background *background, Camera *camera)
{
  Graphics3D *graphics;
  uint8 *pixels;
  uint8 *alpha;
  Image2D *image;
  uint8 *row;
  DepthImage *source;
  void *buffer;
  int32 stride;
  int32 height;
  int32 targetWidth;
  int32 depthClear;
  int32 colourClear;
  int32 depthImage;
  int32 modeX;
  int32 modeY;
  int32 viewX;
  int32 viewY;
  int32 viewWidth;
  int32 viewHeight;
  int32 left;
  int32 top;
  int32 right;
  int32 bottom;
  int32 x;
  int32 y;
  int32 width;
  int32 rows;
  int32 u;
  int32 v;
  int32 du;
  int32 dv;
  int32 cut;
  int32 xEnd;
  int32 yEnd;
  int32 imageHeight;
  int32 imageWidth;
  int32 i;
  int32 vtable;
  uint32 rgb;
  uint32 alphaByte;
  float cropX;
  float cropY;
  float cropWidth;
  float cropHeight;
  float floatWidth;
  float floatHeight;
  float negative;
  float sum;
  float scale;
  int32 colour[3];

  graphics = graphics3D;
  if (graphics->field_7c != 0)
    graphics->clipViewport();
  if (graphics->field_80 == 0)
    return;
  graphics = graphics3D;
  pixels = (uint8 *)graphics->targetPixels;
  stride = graphics->targetPitch;
  height = graphics->targetHeight;
  alpha = graphics->field_8c;
  depthClear = 1;
  if (graphics->field_7c != 0)
    graphics->clipViewport();
  if (graphics->field_7c != 0)
    graphics->clipViewport();
  viewX = graphics->field_58;
  viewY = graphics->field_5c;
  viewWidth = graphics->field_60;
  viewHeight = graphics->field_64;
  left = graphics->field_6c - graphics->field_34;
  top = graphics->field_70 - graphics->field_38;
  right = graphics->field_74 + left;
  bottom = graphics->field_78 + top;
  if (background == NULL) {
    row = pixels + left * 2 + top * stride;
    for (i = 0; i < bottom - top; i++) {
      memset(row, 0, (uint32)((right - left) * 2));
      row += stride;
    }
    if (alpha != NULL) {
      row = alpha + left + top * graphics3D->field_88;
      for (i = 0; i < bottom - top; i++) {
        memset(row, 0, (uint32)(right - left));
        row += graphics3D->field_88;
      }
    }
  }
  else {
    depthClear = background->depthClearEnables;
    colourClear = background->colourClear;
    image = background->image;
    depthImage = camera != NULL && field_104 == 0 && image != NULL && (image->imageType() == 0x18);
    modeX = background->imageModeX;
    modeY = background->imageModeY;
    if (colourClear == 0 && (depthClear == 0 || depthImage == 0)) {
      if (depthClear == 0)
        return;
    }
    else {
      targetWidth = graphics3D->targetWidth;
      image = background->image;
      if (image == NULL) {
        if (colourClear != 0) {
          swv::colourFromRGB(colour, background->color);
          rgb = swv::colourToRGB565(colour);
          row = pixels + top * stride;
          for (i = left; i < right; i++)
            ((uint16 *)row)[i] = (uint16)rgb;
          rows = bottom - top;
          for (i = 1; i < rows; i++)
            memcpy(row + stride * i + left * 2, row + left * 2, (uint32)((right - left) * 2));
          if (alpha != NULL) {
            alphaByte = background->color >> 24;
            row = alpha + top * graphics3D->field_88;
            for (i = top; i < bottom; i++) {
              memset(row + left, alphaByte, (uint32)(right - left));
              row += graphics3D->field_88;
            }
          }
        }
      }
      else if ((image->paletteOffset == -1 ||
                image->data.items + image->paletteOffset == 0) &&
               (
                image->getHeight() == height) &&
               (
                image->getWidth() == targetWidth) &&
               swv::roundToInt32Clamped(background->cropRectangle, (int)0x80000000, 0x7fffffff) == 0 &&
               swv::roundToInt32Clamped(background->field_30, (int)0x80000000, 0x7fffffff) == 0 &&
               (cut = swv::roundToInt32Clamped(background->field_34, 0, 0x7fffffff),
                vtable = *(int32 *)image,
                cut == image->getWidth()) &&
               (cut = swv::roundToInt32Clamped(background->field_38, 0, 0x7fffffff),
                vtable = *(int32 *)image,
                cut == image->getHeight()) &&
               viewX == 0 && viewY == 0 && viewWidth == targetWidth && viewHeight == height &&
               image->format == 99 && stride == targetWidth * 2) {
        if (colourClear != 0) {
          vtable = *(int32 *)image;
          memcpy(pixels, (void *)image->indices(), (uint32)(height * stride));
        }
        if (depthClear == 0)
          return;
        if (depthImage != 0) {
          source = static_cast<DepthImage *>(background->image);
          source->convertDepth(camera);
          field_9bc = source->field_48.items;
          buffer = (void *)depthBuffer();
          memcpy(buffer, field_9bc, (uint32)(height * targetWidth * 2));
          return;
        }
      }
      else {
        cropX = background->cropRectangle;
        cropY = background->field_30;
        cropWidth = background->field_34;
        cropHeight = background->field_38;
        floatWidth = (float)(image->getWidth());
        floatHeight = (float)(image->getHeight());
        width = viewWidth;
        y = viewY;
        x = viewX;
        height = viewHeight;
        du = (static_cast<int32>(((cropWidth * 65536.0f) + 0.5f)) / width);
        dv = (static_cast<int32>(((cropHeight * 65536.0f) + 0.5f)) / height);
        if (modeX == 0x20) {
          sum = (cropX + cropWidth);
          if ((sum < 0) ||
              (cropX >= floatWidth)) {
            cropX = floatWidth;
            x += width;
            width = 0;
          }
          else {
            if ((cropX < 0)) {
              scale = (float)width;
              negative = -cropX;
              cut = static_cast<int32>(((negative / cropWidth) * scale));
              cropWidth = (cropWidth - negative);
              cropX = 0;
              x += cut;
              width -= cut;
            }
            sum = (cropX + cropWidth);
            if ((sum > floatWidth)) {
              sum = (sum - floatWidth);
              scale = (float)width;
              width = static_cast<int32>((scale - ((sum / cropWidth) * scale)));
            }
          }
        }
        if (modeY == 0x20) {
          sum = (cropY + cropHeight);
          if ((sum < 0) ||
              (cropY >= floatHeight)) {
            y += height;
            height = 0;
            cropY = floatHeight;
          }
          else {
            if ((cropY < 0)) {
              scale = (float)height;
              negative = -cropY;
              cut = static_cast<int32>(((negative / cropHeight) * scale));
              cropHeight = (cropHeight - negative);
              cropY = 0;
              height -= cut;
              y += cut;
            }
            sum = (cropY + cropHeight);
            if ((sum > floatHeight)) {
              sum = (sum - floatHeight);
              scale = (float)height;
              height = static_cast<int32>((scale - ((sum / cropHeight) * scale)));
            }
          }
        }
        if ((cropX > 32767.0f))
          cropX = 32767.0f;
        if ((cropX < -32767.0f))
          cropX = -32767.0f;
        if ((cropY > 32767.0f))
          cropY = 32767.0f;
        if ((cropY < -32767.0f))
          cropY = -32767.0f;
        u = static_cast<int32>(((cropX * 65536.0f) + 0.5f));
        v = static_cast<int32>(((cropY * 65536.0f) + 0.5f));
        graphics = graphics3D;
        if (graphics->field_7c != 0)
          graphics->clipViewport();
        if (graphics->field_68 != 0) {
          if (x < 0) {
            u += -x * du;
            width += x;
            x = 0;
          }
          if (y < 0) {
            v += -y * dv;
            height += y;
            y = 0;
          }
          graphics = graphics3D;
          if (graphics->targetWidth <= x + width)
            width = graphics->targetWidth - x;
          if (graphics->targetHeight <= y + height)
            height = graphics->targetHeight - y;
        }
        while (u < 0) {
          u += (int32)((uint32)image->getWidth() << 16);
        }
        while (
               (int32)((uint32)image->getWidth() << 16) <= u) {
          u -= (int32)((uint32)image->getWidth() << 16);
        }
        while (v < 0) {
          v += (int32)((uint32)image->getHeight() << 16);
        }
        while (
               (int32)((uint32)image->getHeight() << 16) <= v) {
          v -= (int32)((uint32)image->getHeight() << 16);
        }
        if (colourClear != 0) {
          alphaByte = background->color >> 24;
          swv::colourFromRGB(colour, background->color);
          rgb = swv::colourToRGB565(colour);
          if (x < right && (xEnd = x + width) > left && y < bottom && (yEnd = y + height) > top) {
            if (y > top)
              raster->fillRect(left, top, right - left, y - top, (uint16)rgb, (uint8)alphaByte);
            if (yEnd < bottom)
              raster->fillRect(left, yEnd, right - left, bottom - yEnd, (uint16)rgb, (uint8)alphaByte);
            if (x > left)
              raster->fillRect(left, y, x - left, height, (uint16)rgb, (uint8)alphaByte);
            if (xEnd < right)
              raster->fillRect(xEnd, y, right - xEnd, height, (uint16)rgb, (uint8)alphaByte);
            raster->setImageTexture(image);
            raster->drawBackgroundImage(x, y, width, height, u, v, du, dv);
          }
          else
            raster->fillRect(left, top, right - left, bottom - top, (uint16)rgb, (uint8)alphaByte);
        }
        if (depthClear == 0)
          return;
        if (depthImage != 0) {
          source = static_cast<DepthImage *>(background->image);
          if (x < right && (xEnd = x + width) > left && y < bottom && (yEnd = y + height) > top) {
            if (y > top)
              clearDepthRect(left, top, right - left, y - top);
            if (yEnd < bottom)
              clearDepthRect(left, yEnd, right - left, bottom - yEnd);
            if (x > left)
              clearDepthRect(left, y, x - left, height);
            if (xEnd < right)
              clearDepthRect(xEnd, y, right - xEnd, height);
            source->convertDepth(camera);
            field_9bc = source->field_48.items;
            imageHeight = image->getHeight();
            imageWidth = image->getWidth();
            copyDepthImage(x, y, width, height, u, v, du, dv, targetWidth, imageWidth, imageHeight);
            return;
          }
          graphics = graphics3D;
          buffer = (void *)depthBuffer();
          memset(buffer, 0xff, (uint32)(graphics->targetWidth * graphics->targetHeight * 2));
        }
      }
    }
  }
  if (depthClear == 0)
    return;
  graphics = graphics3D;
  buffer = (void *)depthBuffer();
  memset(buffer, 0xff, (uint32)(graphics->targetWidth * graphics->targetHeight * 2));
}

/* ==== 0x01005EB8  (file offset 0x05EB8)  swvRenderer_ResetVertexStages =============================== */
/* GUESS: name. The renderer's slot +0x04 (vtable 0x01002398): empties its five vertex stages
   (swvVertexStage_Reset): +0x408, +0x51c, +0x630 and the array of two at +0x744 (0x114 bytes each).
   Evidence: 0x01005eb8 - 0x01005f08 (`add r0, r0, #0x400` / `add r0, r0, #8`, `#0x11c`, `add r0, r5,
   #0x630`, `add r0, r4, r4, lsl #2` / `add r0, r0, r4, lsl #6` / `add r0, r5, r0, lsl #2` / `#0x344`, `bl
   0x01006020` each, `cmp r4, #2` / `blt`). Verified against the binary under emulation (unicorn, callees
   stubbed): 3,500 cases with the others of its round, the same. */
void Renderer::resetVertexStages()
{
  int32 i;

  ((VertexStage *)(&field_408[0]))->reset();
  ((VertexStage *)(&field_408[1]))->reset();
  ((VertexStage *)(&field_408[2]))->reset();
  for (i = 0; i < 2; i++)
    ((VertexStage *)(&field_408[3 + i]))->reset();
}

/* ==== 0x01005F28  (file offset 0x05F28)  swvRenderer_ClearDepthRect ================================== */
/* GUESS: name. The depth buffer's (swvRenderer_DepthBuffer) rectangle x, y, width, height set to 0xffff
   (the far plane), row by row (thunk_swv_memset with 0xff, width * 2 bytes); the row stride is the bound
   Graphics3D's (+4) clipped target width (+0x3c), read again after each row. Nothing for a height under 1.
   swvRenderer_ClearBackground fills the four strips around a DepthImage's rectangle with it. Returns
   nothing: the binary's r0 is a leftover (the buffer, or the stride read last; the caller does not read
   it). Evidence: 0x01005f28 - 0x01005f84 (`bl 0x01035388`, `ldr r1, [r6, #4]` / `ldr r1, [r1, #0x3c]` /
   `mla r2, r1, r2, r4` / `add r5, r0, r2, lsl #1`, `pople`, `mov r1, #0xff` / `bl 0x01039df0`, the stride
   read again, `blt 0x01005f5c`). Verified against the binary under emulation (unicorn, every callee
   stubbed): 6,000 cases (both functions), every call, its arguments and the stores the same, 0 mismatches.
   */
void Renderer::clearDepthRect(int32 x, int32 y, int32 width, int32 height)
{
  uint16 *depth;
  int32 row;

  depth = depthBuffer();
  depth = depth + graphics3D->targetWidth * y + x;
  for (row = 0; row < height; row++) {
    memset(depth, 0xff, (uint32)width << 1);
    depth = depth + graphics3D->targetWidth;
  }
}

/* ==== 0x01006240  (file offset 0x06240)  swvRenderer_ClipPlane ======================================= */
/* GUESS: name. One pass of Sutherland and Hodgman's polygon clipping ("Reentrant Polygon Clipping",
   Communications of the ACM 17(1), 1974), in homogeneous coordinates: the polygon is the clip vertices
   from first to the end of the renderer's array (+0x10c; items +0x110, count +0x114; 0x44 bytes, 17 words
   a vertex), the plane is plane 0 .. 5, x, y, z (plane >> 1) against w (word 3), +coordinate for an odd
   plane, -coordinate for an even one: a vertex is inside when w + that >= 0. Going round the edges (from
   the last vertex), it appends to the array (swvArray_GrowCount grows it, so the items are read again) the
   crossing point of an edge that crosses (swvRenderer_InterpolateClipVertex, from the inside vertex to the
   outside one at the 16.16 fraction swv_SafeDivide64 divides out) and each vertex inside (all 0x44 bytes
   copied; the binary's `ldm` / `stm` struct copy, a loop here). Returns the old count: where the clipped
   polygon starts. Evidence: 0x01006240 - 0x01006434 (`asr r3, r3, #1` / `ldr` of the coordinate at it * 4,
   `and r2, r2, #1` / `subeq r6, r0, r1` / `addne r6, r1, r0` with w (+0xc), `cmp r6, #0` / `cmplt r5, #0`
   / `blt`, `teq r6, r5` / `bpl` for no crossing, `bl 0x01023124`, `cmp r6, #0` / `bge`, `lsl r0, r5,
   #0x10` / `orr r1, r1, r5, lsr #16` / `bl 0x0102ed54`, `bl 0x0102060c`, `cmp r5, #0` / `blt`, `bl
   0x01023124`, the `ldm` / `stm` copy, `ldr r0, [sp, #0xc]` the old count returned). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same.
   */
int32 Renderer::clipPlane(int32 first, uint32 plane)
{
  int32 count = field_10c.count;
  int32 edges = count - first;
  int32 axis = (int32)plane >> 1;
  int32 previous = count - 1;
  const int32 *vertex = (const int32 *)(field_10c.items + previous * 0x44);
  int32 before = (plane & 1) != 0 ? vertex[axis] + vertex[3] : vertex[3] - vertex[axis];
  int32 after;
  int32 current;
  int32 index;
  int32 t;
  int32 *to;
  int32 i;
  int32 k;

  for (i = 0; i < edges; i++) {
    current = first + i;
    vertex = (const int32 *)(field_10c.items + current * 0x44);
    after = (plane & 1) != 0 ? vertex[axis] + vertex[3] : vertex[3] - vertex[axis];
    if (before >= 0 || after >= 0) {
      if ((before ^ after) < 0) {
        index = field_10c.count;
        field_10c.growCount(index + 1);
        if (before < 0) {
          t = (int32)(uint32)swv::safeDivide64((uint32)after << 16, after >> 16, (uint32)(after - before), (after - before) >> 31);
          ((ClipVertex *)(field_10c.items + index * 0x44))->interpolateClipVertex(field_10c.items + current * 0x44, field_10c.items + previous * 0x44, t);
        }
        else {
          t = (int32)(uint32)swv::safeDivide64((uint32)before << 16, before >> 16, (uint32)(before - after), (before - after) >> 31);
          ((ClipVertex *)(field_10c.items + index * 0x44))->interpolateClipVertex(field_10c.items + previous * 0x44, field_10c.items + current * 0x44, t);
        }
      }
      if (after >= 0) {
        index = field_10c.count;
        field_10c.growCount(index + 1);
        to = (int32 *)(field_10c.items + index * 0x44);
        vertex = (const int32 *)(field_10c.items + current * 0x44);
        for (k = 0; k < 17; k++)
          to[k] = vertex[k];
      }
    }
    previous = current;
    before = after;
  }
  return count;
}

/* ==== 0x0100973C  (file offset 0x0973C)  swvRenderer_CopyDepthImage ================================== */
/* GUESS: name. A DepthImage's converted depth plane (renderer +0x9bc, set by swvRenderer_ClearBackground
   from swvDepthImage_ConvertDepth; imageWidth by imageHeight 16-bit values) copied scaled into the depth
   buffer's (swvRenderer_DepthBuffer) rectangle x, y, width, height, the buffer's row stride the target
   width. u and v are the plane's start in 16.16, du and dv the steps per pixel and per row; v wraps into
   the plane after each row (v >= imageHeight << 16 takes it off once), u along a row the same with the
   width. A row's source is the plane's row v >> 16 (its stride imageWidth's low 16 bits, sign-extended);
   with du 1.0 (0x10000) it is copied whole from u >> 16 (thunk_swv_memcpy, width * 2 bytes), otherwise
   pixel by pixel. Nothing for a height under 1. Returns nothing: the binary's r0 is the height it tested
   last (the caller does not read it). Evidence: 0x0100973c - 0x0100985c (`bl 0x01035388`, `ldr r1, [sp,
   #0x4c]` / `mul r2, r1, r2` / `add r4, r0, r4, lsl #1`, `lsl fp, r7, #0x10` / `lsl r6, r6, #0x10` / `asr
   sl, r6, #0x10`, `cmp r8, #0x10000` / `bl 0x01039dec`, the pixel loop 0x0100980c - 0x0100982c with `cmp
   r0, r6` / `subge r0, r0, r6`, `cmp r5, fp` / `subge r5, r5, fp`). Verified against the binary under
   emulation (unicorn, every callee stubbed): 6,000 cases (both functions), every call, its arguments and
   the stores the same, 0 mismatches. */
void Renderer::copyDepthImage(int32 x, int32 y, int32 width, int32 height, int32 u, int32 v, int32 du, int32 dv, int32 stride, int32 imageWidth, int32 imageHeight)
{
  uint16 *depth;
  const uint16 *source;
  int32 row;
  int32 column;
  int32 s;
  int32 wrapU;
  int32 wrapV;
  uint16 value;

  depth = depthBuffer() + stride * y + x;
  wrapU = (int32)((uint32)imageWidth << 16);
  wrapV = (int32)((uint32)imageHeight << 16);
  for (row = 0; row < height; row++) {
    source = (const uint16 *)field_9bc + (int16)imageWidth * (v >> 16);
    if (du == 0x10000) {
      memcpy(depth, source + (u >> 16), (uint32)width << 1);
      depth = depth + stride;
    }
    else {
      s = u;
      for (column = width - 1; column >= 0; column--) {
        value = source[s >> 16];
        s = s + du;
        if (s >= wrapU)
          s = s - wrapU;
        *depth++ = value;
      }
      depth = (uint16 *)((uint8 *)depth + (stride - width));
    }
    v = v + dv;
    if (v >= wrapV)
      v = v - wrapV;
  }
}

/* ==== 0x01009AD0  (file offset 0x09AD0)  swvRenderer_New ============================================= */
/* GUESS: name. Creates the software renderer a Graphics3D keeps at +0xa8 (swv_Graphics3D_New, through
   thunk_swvRenderer_New): 2788 bytes (swv_New_2, r1 = 0 not read), constructed by swvRenderer_Construct
   and pushed on the engine's cleanup stack while its members are made (swvCleanupStack_Push /
   swvCleanupStack_Pop on swv_CleanupStack); +8 a new software rasteriser context (700 bytes,
   swvRaster_Construct), +0x9a8 the default CompositingMode (0x3c bytes, swvCompositingMode_Construct;
   JSR-184 1.1, Graphics3D: an Appearance without one renders as the defaults), the matrices +0xac, +0x24
   and +0x68 set to identity (swv_Matrix4SetIdentity) and +0xc 1.0f (0x3f800000). The stores are made
   whether or not the renderer was allocated, as in the binary. Returns the renderer, or NULL. Evidence:
   0x01009ad0 - 0x01009b78 (`ldr r0` 2788 / `bl 0x0102cbe0`, `movs r6, r0` / `blne 0x01028d2c`, `bl
   0x0100f8e8` / `bl 0x0101807c`, `mov r0, #0x2bc` / `blne 0x01028f54` / `str r5, [r4, #8]`, `mov r0,
   #0x3c` / `blne 0x01028b58` / `str r5, [r4, #0x9a8]`, three `bl 0x01012568`, `mov r0, #0x3f800000` / `str
   r0, [r4, #0xc]`, `popeq` with r0 = 0, `bl 0x0100f8e8` / `bl 0x0101715c`). Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
Renderer *Renderer::create()
{
  Renderer *renderer = new Renderer;
  Raster *theRaster;
  CompositingMode *compositing;

  swv::cleanupStack()->push(renderer);
  theRaster = (Raster *)(operator new(700));
  if (theRaster != NULL)
    new (theRaster) Raster();
  renderer->raster = theRaster;
  compositing = (CompositingMode *)(operator new(0x3c));
  if (compositing != NULL)
    new (compositing) CompositingMode();
  renderer->field_9a8 = compositing;
  swv::matrix4SetIdentity(&renderer->field_24[2]);
  swv::matrix4SetIdentity(&renderer->field_24[0]);
  swv::matrix4SetIdentity(&renderer->field_24[1]);
  renderer->field_0c = 1.0f;
  if (renderer == NULL)
    return NULL;
  swv::cleanupStack()->pop(renderer);
  return renderer;
}

/* ==== 0x0100A624  (file offset 0x0A624)  swvRenderer_ClipTriangle ==================================== */
/* GUESS: name. Clips the triangle in the renderer's clip vertex array (+0x10c; items +0x110, count +0x114:
   three from swvRenderer_MakeClipVertex) and rasterises what is left: for each plane 0 .. 5 set in the
   mask +0x340, swvRenderer_ClipPlane appends the polygon cut by it and the next plane works on that
   (stopping when nothing is left); then each vertex of the final polygon (0x44 bytes each) is projected:
   its texture coordinates (+0x24 on, 4 words a unit, +0x358 units) copied to the raster vertex (the
   renderer's +0x11c on, 0x3c bytes each, +0x1c on), w (+0xc) copied to +0x10 and scaled down below 1.0 (by
   16, then by 2, the shifts counted), swv_FixedReciprocal its reciprocal, x, y, z shifted the same and
   multiplied by it (16.16), +0x10 the reciprocal shifted back; mapped by swvRenderer_RasterVertex, with
   the colour words (+0x14 - +0x1c) and the alpha and fog bytes (+0x20, +0x21) copied; and the polygon
   drawn as a fan from its first vertex (swv_RasterTriangle per triangle, on the raster +8). One argument
   (Ghidra's others are not read). Evidence: 0x0100a624 - 0x0100a81c (`ldr r2, [r6, #0x340]` / `tst r2, r5,
   lsl r4` / `bl 0x01006240` / `sub r8, r1, r0`, `cmp r4, #6` / `bge`, `cmp r8, #0` / `bgt`, `addne r4, r1,
   r0, lsl #2` / `moveq r4, #0`, the copy `ldm r1, {r2, r3, sb, sl}` / `stm lr` while below +0x358, `str
   r0, [r4, #0x10]`, `cmp r0, #0x100000` / `asr r0, r0, #4`, `cmp r0, #0x10000` / `asr r0, r0, #1`, `bl
   0x0102f080`, `asr` by r5 of x, y, z, three `smull` / `lsr #0x10` / `orr lsl #16`, `str r3, [r4, #0x10]`
   / `bl 0x01017eb8`, the five copies, `sub r5, r8, #2` / `bl 0x0100cef4`). Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
void Renderer::clipTriangle()
{
  uint32 plane = 0;
  int32 first = 0;
  int32 left = 3;
  int32 *vertex;
  int32 *theRaster;
  int32 shift;
  int32 reciprocal;
  int32 x;
  int32 y;
  int32 z;
  int64 product;
  int32 i;
  int32 k;

  do {
    if ((field_340 & 1 << plane) != 0) {
      first = clipPlane(first, plane);
      left = field_10c.count - first;
    }
    plane++;
  } while ((int32)plane < 6 && left > 0);
  vertex = left != 0 ? (int32 *)(field_10c.items + first * 0x44) : NULL;
  for (i = 0; i < left; i++) {
    theRaster = (int32 *)((uint8 *)this + i * 0x3c + 0x11c);
    for (k = 0; k < field_358; k++) {
      theRaster[7 + k * 4] = vertex[9 + k * 4];
      theRaster[8 + k * 4] = vertex[10 + k * 4];
      theRaster[9 + k * 4] = vertex[11 + k * 4];
      theRaster[10 + k * 4] = vertex[12 + k * 4];
    }
    vertex[4] = vertex[3];
    shift = 0;
    while (vertex[4] > 0x100000) {
      shift += 4;
      vertex[4] >>= 4;
    }
    while (vertex[4] > 0x10000) {
      shift += 1;
      vertex[4] >>= 1;
    }
    reciprocal = swv::fixedReciprocal(vertex[4]);
    x = SHIFT_RIGHT_SIGNED(vertex[0], shift);
    y = SHIFT_RIGHT_SIGNED(vertex[1], shift);
    z = SHIFT_RIGHT_SIGNED(vertex[2], shift);
    product = (int64)(int32)(reciprocal) * (int32)(x);
    vertex[0] = (int32)(product >> 16);
    product = (int64)(int32)(reciprocal) * (int32)(y);
    vertex[1] = (int32)(product >> 16);
    product = (int64)(int32)(reciprocal) * (int32)(z);
    vertex[2] = (int32)(product >> 16);
    vertex[4] = SHIFT_RIGHT_SIGNED(reciprocal, shift);
    rasterVertex(theRaster, vertex, vertex[4]);
    theRaster[3] = vertex[5];
    theRaster[4] = vertex[6];
    theRaster[5] = vertex[7];
    ((uint8 *)theRaster)[0x18] = ((const uint8 *)vertex)[0x20];
    ((uint8 *)theRaster)[0x19] = ((const uint8 *)vertex)[0x21];
    vertex += 17;
  }
  for (i = 0; i < left - 2; i++)
    raster->triangle((uint8 *)this + 0x11c, (uint8 *)this + i * 0x3c + 0x158, (uint8 *)this + i * 0x3c + 0x194);
}

/* ==== 0x0100F4D4  (file offset 0x0F4D4)  swvRenderer_Kind ============================================ */
/* GUESS: name. The renderer's slot +0x2c (its vtable 0x01002398, set by its constructor
   swvRenderer_Construct): returns 2 (GUESS: the renderer's kind; what the 2 means is not known). Written
   from its disassembly (0x0100f4d4 - 0x0100f4d8: `mov r0, #2` / `bx lr`, the bytes 02 00 a0 e3 1e ff 2f
   e1), which Ghidra had left undisassembled (its function was then created by hand). renderer (r0) is not
   read. Other classes' slot +0x2c is another method: the callers compare it with 5 (a camera), 9, 0x18, or
   take it as a pointer. */
int32 Renderer::kind() const
{
  int32 kind = 2;

  return kind;
}

/* ==== 0x01017DC4  (file offset 0x17DC4)  swvRenderer_WindowVertex ==================================== */
/* GUESS: name. Maps a clip-space vector (16.16 x, y, z) to a raster vertex without texture units: x and y
   (16.16, -1.0 .. 1.0 inside the view) made window coordinates: (x + 1.0) and (1.0 - y), times the
   renderer's viewport scales (+0xf0 / +0xf4, swvRenderer_SetViewport: width and height << 19) (x + 1.0 and
   1.0 - y first clamped to -128.0 .. 128.0; the signed 64-bit product's high word), plus the Graphics3D's
   (+4) viewport origin (+0x58 / +0x5c) * 16 (28.4); the Graphics3D's clipped viewport made first when it
   is stale (+0x7c, swvGraphics3D_ClipViewport); z: (the renderer's depth scale +0xfc >> 3) * ((z + 1.0) >>
   2) + the depth offset +0x100, clamped to 0 .. 0xfffffff (28 bits); +0x28 (the first unit's q) set to
   1.0. Callers: swvRenderer_DrawSprite3D (a Sprite3D quad's origin, and its corners when scaled). Returns
   nothing: the binary's r0 is a leftover (0x10000). Evidence: 0x01017dc4 - 0x01017eb0 (`add r5, r0,
   #0x10000` / `rsb r6, r0, #0x10000`, `cmp r5, #0x800000` / `movgt`, `cmn` / `movlt r5, =0xff800000`, `ldr
   r0, [r8, #0x7c]` / `blne 0x01026548`, `smull r0, r1, r5, r1` / `mov r0, r1`, `ldr r1, [r8, #0x58]!` /
   `add r0, r0, r1, lsl #4`, `asr r0, r0, #2` / `asr r1, r1, #3` / `mul`, `cmp r0, #0x10000000` / `mvnge
   r0, #0xf0000000`, `movlt r0, #0`, `mov r0, #0x10000` / `str r0, [r4, #0x28]`). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void Renderer::windowVertex(int32 *raster, const int32 *vector) const
{
  int32 x = vector[0] + 0x10000;
  int32 y = 0x10000 - vector[1];
  Graphics3D *graphics;
  int64 product;

  if (x > 0x800000)
    x = 0x800000;
  else if (x < -0x800000)
    x = 0xff800000;
  if (y > 0x800000)
    y = 0x800000;
  else if (y < -0x800000)
    y = 0xff800000;
  graphics = graphics3D;
  if (graphics->field_7c != 0)
    graphics->clipViewport();
  product = (int64)(int32)(x) * (int32)(field_f0);
  raster[0] = (uint32)(product >> 32) + graphics->field_58 * 16;
  product = (int64)(int32)(y) * (int32)(field_f4);
  raster[1] = (uint32)(product >> 32) + graphics->field_5c * 16;
  raster[2] = (field_fc >> 3) * ((vector[2] + 0x10000) >> 2) + field_100;
  if (raster[2] >= 0x10000000)
    raster[2] = 0xfffffff;
  else if (raster[2] < 0)
    raster[2] = 0;
  raster[10] = 0x10000;
}

/* ==== 0x01017EB8  (file offset 0x17EB8)  swvRenderer_RasterVertex ==================================== */
/* GUESS: name. Maps a projected vector (16.16 x, y, z, divided by w) to a raster vertex: x and y (16.16,
   -1.0 .. 1.0 inside the view) made window coordinates: (x + 1.0) and (1.0 - y), times the renderer's
   viewport scales (+0xf0 / +0xf4, swvRenderer_SetViewport: width and height << 19) (x + 1.0 and 1.0 - y
   first clamped to 0 .. 2.0 when either is out of it; the product's bits 16 .. 47 rounded: + 0x8000, >>
   16), plus the Graphics3D's (+4) viewport origin (+0x58 / +0x5c) * 16 (28.4); the Graphics3D's clipped
   viewport made first when it is stale (+0x7c, swvGraphics3D_ClipViewport); z: (the renderer's depth scale
   +0xfc >> 3) * ((z + 1.0) >> 2) + the depth offset +0x100, clamped to 0 .. 0xfffffff (28 bits); then for
   each texture unit (the renderer's count +0x358) its q (+0x28 + 0x10 a unit) set to w (the 1/w the caller
   made), or, when the unit's transform is projective (+0x364 + 4 a unit), to its +0x24 word times w (bits
   16 .. 47). Callers: swvRenderer_DrawSubmesh (swvVertexStage_ProjectedVertex's vector and reciprocal) and
   swvRenderer_ClipTriangle (the clipped polygon's vertices; their +0x10 the w passed, which Ghidra had
   dropped: `str r3, [r4, #0x10]` before the call). Returns nothing: the binary's r0 is a leftover.
   Evidence: 0x01017eb8 - 0x01018014 (`orr r0, r6, r7` / `asrs r0, r0, #0x11`, `movge r6, #0x20000` /
   `movlt r6, #0`, `blne 0x01026548`, `smull` / `lsr #0x10` / `orr lsl #16` / `add r0, r0, #0x8000` / `asr
   r0, r0, #0x10`, `ldr r1, [r8, #0x58]!`, the z clamp, `ldr r0, [r5, #0x358]`, `str sl, [r7, #0x28]`, `ldr
   r0, [r0, #0x364]` / `beq`, `ldr r0, [r7, #0x24]` / `smull`). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases, the same. */
void Renderer::rasterVertex(int32 *raster, const int32 *vector, int32 w) const
{
  int32 x = vector[0] + 0x10000;
  int32 y = 0x10000 - vector[1];
  Graphics3D *graphics;
  int64 product;
  int32 unit;

  if (((x | y) >> 17) != 0) {
    if ((x >> 17) != 0)
      x = x >= 0 ? 0x20000 : 0;
    if ((y >> 17) != 0)
      y = y >= 0 ? 0x20000 : 0;
  }
  graphics = graphics3D;
  if (graphics->field_7c != 0)
    graphics->clipViewport();
  product = (int64)(int32)(x) * (int32)(field_f0);
  raster[0] = ((int32)(((uint32)product >> 16 | (uint32)(uint32)(product >> 32) << 16) + 0x8000) >> 16) + graphics->field_58 * 16;
  product = (int64)(int32)(y) * (int32)(field_f4);
  raster[1] = ((int32)(((uint32)product >> 16 | (uint32)(uint32)(product >> 32) << 16) + 0x8000) >> 16) + graphics->field_5c * 16;
  raster[2] = (field_fc >> 3) * ((vector[2] + 0x10000) >> 2) + field_100;
  if (raster[2] >= 0x10000000)
    raster[2] = 0xfffffff;
  else if (raster[2] < 0)
    raster[2] = 0;
  for (unit = 0; unit < field_358; unit++) {
    raster[unit * 4 + 10] = w;
    if (*(const int32 *)((uint8 *)this + 0x364 + unit * 4) != 0) {
      product = (int64)(int32)(raster[unit * 4 + 9]) * (int32)(w);
      raster[unit * 4 + 10] = (int32)(product >> 16);
    }
  }
}

/* ==== 0x0101A380  (file offset 0x1A380)  swvRenderer_RenderNode ====================================== */
/* GUESS: name. The renderer's (0x01002398) vtable +0x24, swvGraphics3D_RenderNodeValue's (JSR-184 1.1,
   Graphics3D.render(Node node, Transform transform)) draw: nothing when the camera's projection is
   degenerate (+0x104, set by swvRenderer_BindCamera, the renderer's vtable +0x18, GUESS: the camera bound,
   for a PARALLEL or PERSPECTIVE camera whose near and far are equal) or the viewport cut to the target is
   empty (the Graphics3D's +0x80, made again first by swvGraphics3D_ClipViewport when +0x7c asks); else the
   view matrix (+0x24, the camera's inverse, swvRenderer_BindCamera) and the projection times the view
   (+0x68) saved on the stack (swv_Matrix4Copy), both post-multiplied by the transform's matrix (+0xc;
   swv_Matrix4PostMultiply) when there is one, the alpha factor (GUESS: +0xc; 1.0) reset, the node subtree
   marked (swvNode_MarkTransformChanged sets bit 8 of +0x3d down the children, GUESS: its transforms to be
   made again) and the node's bit 0x10 of +0x3d set (GUESS: the render root) for the time of the render
   list's build (swvRenderer_BuildRenderList) and its draw (swvRenderer_DrawRenderList), then cleared, the
   subtree marked again and the two matrices put back (swv_Matrix4Assign). Returns nothing (the binary
   leaves the last swv_Matrix4Assign's or a field's value in r0; its caller does not read it). Evidence:
   0x0101a380 - 0x0101a474 (`ldr r0, [r0, #0x104]` / `popne`, `blne 0x01026548` / `ldr r0, [r7, #0x80]` /
   `popeq`, `add r1, r4, #0x24` / `bl 0x010296e8`, `add r1, r4, #0x68` / `bl 0x010296e8`, `cmp r6, #0` /
   `beq`, the two `bl 0x010275fc`, `mov r0, #0x3f800000` / `str r0, [r4, #0xc]`, `bl 0x01023d00`, `orr r0,
   r0, #0x10` / `strb`, `bl 0x0101a830`, `bl 0x0101bb58`, `bic r0, r0, #0x10`, the two `bl 0x01027acc`).
   Verified against the binary under emulation (see swvRenderer_RenderWorld). */
void Renderer::renderNode(Node *node, const uint8 *transform)
{
  Graphics3D *graphics;
  Matrix4 view;
  Matrix4 projectionView;

  if (field_104 != 0)
    return;
  graphics = graphics3D;
  if (graphics->field_7c != 0)
    graphics->clipViewport();
  if (graphics->field_80 == 0)
    return;
  swv::matrix4Copy(&view, &field_24[0]);
  swv::matrix4Copy(&projectionView, &field_24[1]);
  if (transform != NULL) {
    swv::matrix4PostMultiply(&field_24[0], (const Matrix4 *)(transform + 0xc));
    swv::matrix4PostMultiply(&field_24[1], (const Matrix4 *)(transform + 0xc));
  }
  field_0c = 1.0f;
  node->markTransformChanged();
  node->nodeFlags |= 0x10;
  buildRenderList(node);
  drawRenderList();
  node->nodeFlags &= ~0x10;
  node->markTransformChanged();
  swv::matrix4Assign(&field_24[0], &view);
  swv::matrix4Assign(&field_24[1], &projectionView);
}

/* ==== 0x0101A514  (file offset 0x1A514)  swvRenderer_CollectNode ===================================== */
/* GUESS: name. Adds a node and its subtree to the render list (swvRenderer_BuildRenderList's tail jump).
   Nothing for a node whose rendering is disabled (+0x3d bit 0; JSR-184 1.1, Node.setRenderingEnable). The
   renderer's alpha factor (+0xc) is kept and multiplied by the node's (+0x28, when not 1.0: swv_fcmp_a,
   written with common.h's FLOAT_EQ; JSR-184 1.1, Node.setAlphaFactor, the product along the path), and put
   back at the end. By the node's type (its +4 object's engine vtable +4): a Group (9) or World (22) adds
   its children (+0x38, then each one's +0x34); a SkinnedMesh (16) first marks its moved bones
   (swvSkinnedMesh_MarkMovedBones) and adds its skeleton (+0x38) when it has one, then goes on as a Mesh
   (14) or MorphingMesh (15): when its scope (+0x2c) shares a bit with the camera's (renderer +0x108) and
   it has a VertexBuffer (its vtable +0x2c), each submesh (+0x94 of them) with an Appearance
   (swvMesh_AppearanceValue) and an IndexBuffer (swvMesh_IndexBufferValue) is added by
   swvRenderer_AddRenderItem (renderer, node, submesh, blended, the Appearance's layer +0x1c, and a counter
   on the stack starting at 0). A submesh is blended unless its CompositingMode (the Appearance's +0x20,
   else the renderer's default +0x9a8) is REPLACE (0x44), or ALPHA (0x40) with everything opaque: the alpha
   factor not below 1.0 (swv_fcmp_c, FLOAT_LT), the Material's (+0x2c) diffuse colour (swvMaterial_Color,
   0x800) alpha 0xff, no per-vertex RGBA colours (the VertexBuffer's colour array +0x2c with vertices,
   +0x1c, and 4 components, +0x20) and else its default colour's (+0x20) alpha 0xff, and neither texture
   unit's (+0x30, +0x34) image (+0x2c) in ALPHA, LUMINANCE_ALPHA or RGBA format (0x60, 0x62, 0x64). The
   texture loop keeps an index check that cannot fail (error -1101 for an index past 1; swv_Throw). A
   Sprite3D (18) in scope with an image (+0x98) and an Appearance (+0x9c) is added as submesh 0, blended
   unless REPLACE. Cameras, Lights and other types add nothing. Returns nothing. Ghidra had read the two
   float compares the wrong way round and dropped swvRenderer_AddRenderItem's last two arguments. Evidence:
   0x0101a514 - 0x0101a828 (`ldrb r0, [r1, #0x3d]` / `tst r0, #1` / `popeq`, `str r0, [sp, #0x10]`, `ldr
   r5, [sb, #0x28]` / `bl 0x0103f428` / `beq` / `bl 0x0103f604`, `blx r1` and the type compares 0x0101a578
   - 0x0101a5bc, `bl 0x0101d598` / `blne 0x0101a514`, `ldr r0, [sb, #0x2c]` / `ldr r1, [r6, #0x108]` /
   `tst`, `ldr r2, [r1, #0x2c]` / `blx r1`, `ldr r0, [sb, #0x94]`, `bl 0x0100f1c8` / `bl 0x0100f734`,
   `ldreq r0, [r6, #0x9a8]`, `cmp r0, #0x44` / `cmp r0, #0x40`, `bl 0x0103f59c` / `movlo r5, #0`, `mov r1,
   #0x800` / `bl 0x0100f620` / `bics r0, r1, r0`, `ldr r1, [r0, #0x2c]` / `ldrne r2, [r1, #0x1c]` / `cmpne
   r2, #0` / `ble` / `cmp r1, #4`, `ldr r0, [r0, #0x20]`, `cmp r4, #2` / `blhs 0x0102f7e0`, `cmp r0, #0x60`
   / `cmpne r0, #0x62` / `cmpne r0, #0x64`, `str fp, [sp]` / `bl 0x0100300c`, the Sprite3D's 0x0101a798 -
   0x0101a7fc, the children 0x0101a804 - 0x0101a818, `str r0, [r6, #0xc]`). Verified against the binary
   under emulation (unicorn, every callee stubbed, the recursion too): 7,800 cases in twelve runs (the
   scripted node types, Appearances and VertexBuffers rotated between runs), every call, its arguments and
   the stores the same, 0 mismatches. */
void Renderer::collectNode(Node *node)
{
  float alpha;
  float factor;
  Node *child;
  Appearance *appearance;
  CompositingMode *compositing;
  Material *material;
  VertexBuffer *vertices;
  VertexArray *colours;
  Texture2D *texture;
  int32 kind;
  int32 count;
  int32 index;
  int32 unit;
  int32 format;
  int32 blended;
  int32 opaque;
  int32 added;

  if ((node->nodeFlags & 1) == 0)
    return;
  alpha = field_0c;
  factor = node->alphaFactor;
  if (!(factor == 1.0f))
    field_0c = (field_0c * factor);
  kind = node->getType();
  if (kind == SWVT_GROUP || kind == SWVT_WORLD) {
    for (child = node->firstChild; child != NULL; child = child->nextSibling)
      collectNode(child);
  }
  else if (kind == SWVT_SPRITE3D) {
    appearance = static_cast<Sprite3D *>(node)->appearance;
    if ((node->scope & field_108) != 0 && appearance != NULL &&
        static_cast<Sprite3D *>(node)->image != 0) {
      added = 0;
      compositing = appearance->compositingMode;
      if (compositing == NULL)
        compositing = field_9a8;
      addRenderItem(node, 0, compositing->blending != 0x44, appearance->layer, &added);
    }
  }
  else if (kind == SWVT_MESH || kind == SWVT_MORPHINGMESH || kind == SWVT_SKINNEDMESH) {
    if (kind == SWVT_SKINNEDMESH) {
      (static_cast<SkinnedMesh *>(node))->markMovedBones();
      if (node->firstChild != NULL)
        collectNode(node->firstChild);
    }
    if ((node->scope & field_108) != 0 &&
        static_cast<Mesh *>(node)->getVertexBuffer() != 0) {
      added = 0;
      count = (int32)static_cast<Mesh *>(node)->indexBuffers.count;
      for (index = 0; index < count; index++) {
        appearance = (static_cast<Mesh *>(node))->appearance(index);
        if (appearance == NULL || (static_cast<Mesh *>(node))->indexBuffer(index) == 0)
          continue;
        compositing = appearance->compositingMode;
        if (compositing == NULL)
          compositing = field_9a8;
        blended = 1;
        if (compositing->blending == 0x44)
          blended = 0;
        else if (compositing->blending == 0x40) {
          material = appearance->material;
          opaque = 1;
          if (((field_0c) < 1.0f))
            opaque = 0;
          else if (material != NULL && (~material->color(0x800) & 0xff000000) != 0)
            opaque = 0;
          else {
            vertices = static_cast<Mesh *>(node)->getVertexBuffer();
            colours = vertices->colours;
            if (colours != NULL && colours->vertexCount > 0 && colours->componentsPerVertex == 4)
              opaque = 0;
            else if ((~vertices->defaultColor & 0xff000000) != 0)
              opaque = 0;
          }
          if (opaque != 0) {
            for (unit = 0; unit < 2; unit++) {
              if (unit >= 2)
                swv::throwError(SWVE_INDEX_OUT_OF_BOUNDS);
              texture = appearance->texture[unit];
              if (texture != NULL && texture->image != NULL) {
                format = texture->image->format;
                if (format == 0x60 || format == 0x62 || format == 0x64)
                  opaque = 0;
              }
            }
            if (opaque != 0)
              blended = 0;
          }
        }
        addRenderItem(node, index, blended, appearance->layer, &added);
      }
    }
  }
  field_0c = alpha;
}

/* ==== 0x0101A830  (file offset 0x1A830)  swvRenderer_BuildRenderList ================================= */
/* GUESS: name. Starts a draw's render list (renderer +0x10, an engine dynamic array of 0x14-byte items: +0
   GUESS a sort key, +4 the next item's index, 0 for none, +8 the submesh index, +0xc the alpha factor,
   +0x10 the node): the renderer's alpha factor (+0xc) set to 1.0, the list resized to one item
   (swvArray_SetCount), the head item (index 0) cleared with alpha 1.0, and +0x20 cleared (GUESS: the items
   used). Then, unless the camera's projection is degenerate (+0x104), the node's subtree is added
   (swvRenderer_CollectNode, a tail jump at 0x0101a894). Returns nothing (swvRenderer_CollectNode gives
   nothing either). Called by swvRenderer_RenderNode and swvRenderer_RenderWorld before
   swvRenderer_DrawRenderList. Evidence: 0x0101a830 - 0x0101a898 (`mov r5, #0x3f800000` / `str r5, [r0,
   #0xc]!` / `mov r1, #1` / `add r0, r0, #4` / `bl 0x01023184`, the five `ldr r1, [r4, #0x14]` stores, `str
   r0, [r4, #0x20]`, `ldr r0, [r4, #0x104]` / `beq 0x0101a514`). Verified against the binary under
   emulation (unicorn, every callee stubbed): 7,800 cases (both functions, in three runs, one with its
   items set up for Sprite3D nodes), every call, its arguments, the stores and the result the same, 0
   mismatches. */
void Renderer::buildRenderList(Node *node)
{
  field_0c = 1.0f;
  field_10.setCount(1);
  *(int32 *)(field_10.items + 4) = 0;
  *(int32 *)field_10.items = 0;
  *(int32 *)(field_10.items + 0x10) = 0;
  *(uint32 *)(field_10.items + 0xc) = 0x3f800000;
  *(int32 *)(field_10.items + 8) = 0;
  field_20 = 0;
  if (field_104 == 0)
    collectNode(node);
}

/* ==== 0x0101A89C  (file offset 0x1A89C)  swvRenderer_DrawSprite3D ==================================== */
/* GUESS: name. The renderer's engine vtable +0x30 (swvRenderer_RenderNode's Sprite3D, type 18): draws a
   Sprite3D (JSR-184 1.1, Sprite3D: a screen-aligned rectangle of the crop rectangle's pixels at the depth
   of its origin; only the CompositingMode and Fog of its Appearance apply) as one quad. Nothing without an
   appearance (+0x9c) or with a zero crop width or height (+0x8c / +0x88). One texture unit (+0x358 1,
   +0x35c / +0x364 cleared), the appearance's CompositingMode (+0x20) or the renderer's default (+0x9a8;
   swvRaster_SetCompositingMode), +0x354 0xc9, the image (+0x98) as the texture
   (swvRaster_SetImageTexture). The origin: the projection times view matrix (+0x68, swv_Matrix4Copy) times
   the sprite's world matrix (swvNode_WorldMatrix, swv_Matrix4PostMultiply), its translation divided by w
   when w is not 1.0 (swv_fcmp_a, swv_frdiv) made 16.16 (times 65536.0, + 0.5, swv_ffix); nothing when its
   z is outside -1.0 .. 1.0 (the depth range); it is the first raster vertex (+0x11c, 0x3c bytes each: +0 /
   +4 x, y in 28.4, swvRenderer_WindowVertex), copied to the other three (+0x158 below, +0x194 right,
   +0x1d0 both). Scaled (+0xa0; the spec's projected unit rectangle): the view (+0x24, swv_Matrix4Assign)
   times world matrix's translation and x and y axes (with a projective matrix, flag 2 clear, the axis ends
   divided by their own w, swv_fadd / swv_frdiv / swv_fmul / swv_frsb); the axes' lengths (swv_d2f of
   math_sqrt) give the right (+x) and lower (-y) corners, all three through the projection (+0xac;
   swv_Matrix4TransformPoint when it is affine, +0xec flag 2, else swv_Matrix4TransformPointW and divided
   by w) to window vertices; the right and lower corners then put level with and under the origin at their
   window distance (swv_fflt, a square root, swv_ffix). Unscaled: |crop width| and |crop height| pixels (<<
   4). Nothing when either size is under a pixel; else the quad centred on the origin (minus half the size,
   cut to whole pixels, & ~0xf) and nothing when it misses the Graphics3D's viewport (+0x04's +0x58 / +0x5c
   and the clipped +0x74 / +0x78, swvGraphics3D_ClipViewport first when due, +0x7c). The Fog (the
   appearance's +0x24; none, or mode 0x4f, swvRaster_SetFog with NULL): its colour (+0x1c,
   swv_ColourFromRGB into +0x99c), swvRaster_SetFog, and the origin's fog byte (each vertex's +0x19, 0 ..
   255 of the factor times 255.0) from the modelview z (made again when not yet, the matrix flag 0x20):
   EXPONENTIAL (0x50) 1 - e^(-z * density) (+0x20; z divided by w when w is not 1.0; swv_expf), LINEAR
   (0x51) (-z - near * w) / ((far - near) * w) clamped to 0 .. 1.0 (+0x24 / +0x28; swv_fcmp_b / swv_fcmp_c,
   swv_fdiv), else 0. Each vertex white (+0xc .. +0x14 0xff0000), alpha 0xff (+0x18), +0x28 / +0x38 0x8000.
   The texture coordinates (swvSprite3D_CropTexCoords: s0, t0, s1, t1, 16.16) cut to 0 .. 1.0 with the
   quad's edges moved to match (swv_SafeDivide64 of the 32.16 product; nothing when both ends are out on
   one side), nothing when the quad is under a pixel, moved half a pixel's step in (swv_SafeDivide by the
   size in pixels) into the vertices' +0x1c (s) / +0x20 (t), the quad cut to the viewport with the
   coordinates moved along (swv_SafeDivide), and drawn (swv_RasterQuad with scaled). Returns nothing
   (Ghidra's second argument is the sprite; the first the renderer). Evidence: 0x0101a89c - 0x0101bb54
   (`ldr r0, [r1, #0x9c]`, `ldrne r0, [r5, #0x8c]` / `ldrne r0, [r5, #0x88]`, the loop 0x0101a8dc, `bl
   0x01020a28` twice, `mov r0, #0xc9`, `bl 0x0102329c`, `bl 0x010296e8`, `bl 0x0100f950` / `bl 0x010275fc`,
   `ldr r0, [sp, #0xd8]` / `bl 0x0103f428`, `cmn r0, #0x10000`, `bl 0x01017dc4`, the ldm / stm copies, `ldr
   r0, [r5, #0xa0]`, `bl 0x01027acc`, `tst r0, #2`, `bl 0x01000810`, `ldr r0, [r4, #0xec]` / `tst r0, #2`,
   `bl 0x0102c8bc` / `bl 0x01024eac`, `bics r0, r2, #0xf`, `blne 0x01026548` twice, `ldr sl, [r0, #0x24]` /
   `cmpne r0, #0x4f`, `bl 0x01020cc0`, `cmp r0, #0x50` / `cmp r0, #0x51`, `bl 0x0102f264`, `strb r0, [r4,
   #0x1e9]`, the loop 0x0101b580, `bl 0x01004a68`, `bl 0x0102ed54` eight times, `bl 0x0102ed3c` six times,
   `bl 0x0100bae0`). Verified against the binary under emulation (unicorn, callees stubbed): 9,000
   cases, the same. */
void Renderer::drawSprite3D(Sprite3D *sprite)
{
  Matrix4 matrix;
  Matrix4 modelView;
  int32 position[3];
  float centre[3];
  float across[3];
  float down[3];
  float point[3];
  int32 window[3];
  int32 *v0 = (int32 *)((uint8 *)this + 0x11c);
  int32 *v1 = (int32 *)((uint8 *)this + 0x158);
  int32 *v2 = (int32 *)((uint8 *)this + 0x194);
  int32 *v3 = (int32 *)((uint8 *)this + 0x1d0);
  int32 *vertex;
  Appearance *appearance;
  Image2D *image;
  Graphics3D *graphics;
  Fog *fog;
  const int32 *origin;
  float inverse;
  float w;
  float w0;
  float w1;
  float w2;
  float sum;
  float value;
  float width;
  float height;
  float eyeZ;
  float density;
  float start;
  float range;
  float distance;
  float factor;
  int64 quotient;
  int32 numerator;
  int32 depth;
  int32 dx;
  int32 dy;
  int32 sizeX;
  int32 sizeY;
  int32 left;
  int32 top;
  int32 right;
  int32 bottom;
  int32 mode;
  int32 alpha;
  int32 s0;
  int32 t0;
  int32 s1;
  int32 t1;
  int32 step;
  int32 i;
  int32 j;

  appearance = sprite->appearance;
  image = sprite->image;
  if (appearance == NULL || sprite->cropWidth == 0 || sprite->cropHeight == 0)
    return;
  for (i = 0; i < 2; i++) {
    *(int32 *)((uint8 *)this + 0x35c + i * 4) = 0;
    *(int32 *)((uint8 *)this + 0x364 + i * 4) = 0;
  }
  field_358 = 1;
  if (appearance->compositingMode != NULL)
    raster->setCompositingMode((const uint8 *)appearance->compositingMode);
  else
    raster->setCompositingMode((const uint8 *)field_9a8);
  field_354 = 0xc9;
  raster->setImageTexture(image);
  swv::matrix4Copy(&matrix, &field_24[1]);
  swv::matrix4PostMultiply(&matrix, sprite->worldMatrix());
  if ((matrix.m[15] == 1.0f)) {
    for (i = 0; i < 3; i++)
      position[i] = static_cast<int32>(((matrix.m[12 + i] * 65536.0f) + 0.5f));
  }
  else {
    inverse = (1.0f / matrix.m[15]);
    for (i = 0; i < 3; i++)
      position[i] = static_cast<int32>((((matrix.m[12 + i] * inverse) * 65536.0f) + 0.5f));
  }
  depth = -position[2];
  if (depth < -0x10000 || depth > 0x10000)
    return;
  modelView.flags = 0x20;
  windowVertex(v0, position);
  for (i = 0; i < 15; i++)
    v3[i] = v0[i];
  for (i = 0; i < 15; i++)
    v2[i] = v3[i];
  for (i = 0; i < 15; i++)
    v1[i] = v2[i];
  if (sprite->scaled != 0) {
    /* scaled: the unit rectangle's axes, projected */
    swv::matrix4Assign(&modelView, &field_24[0]);
    swv::matrix4PostMultiply(&modelView, sprite->worldMatrix());
    for (i = 0; i < 3; i++) {
      centre[i] = modelView.m[12 + i];
      across[i] = modelView.m[i];
      down[i] = modelView.m[4 + i];
    }
    if ((modelView.flags & 2) == 0) {
      for (i = 0; i < 3; i++)
        across[i] = (centre[i] + across[i]);
      for (i = 0; i < 3; i++)
        down[i] = (centre[i] + down[i]);
      w = modelView.m[15];
      inverse = (1.0f / w);
      for (i = 0; i < 3; i++)
        centre[i] = (centre[i] * inverse);
      sum = (w + modelView.m[3]);
      if (!(sum == w))
        inverse = (1.0f / sum);
      for (i = 0; i < 3; i++)
        across[i] = (across[i] * inverse);
      w = (w + modelView.m[7]);
      if (!(w == sum))
        inverse = (1.0f / w);
      for (i = 0; i < 3; i++)
        down[i] = (down[i] * inverse);
      for (i = 0; i < 3; i++)
        across[i] = (across[i] - centre[i]);
      for (i = 0; i < 3; i++)
        down[i] = (down[i] - centre[i]);
    }
    sum = (across[0] * across[0]);
    for (i = 1; i < 3; i++)
      sum = ((across[i] * across[i]) + sum);
    width = (float)Math::sqrt((double)sum);
    sum = (down[0] * down[0]);
    for (i = 1; i < 3; i++)
      sum = ((down[i] * down[i]) + sum);
    height = (float)Math::sqrt((double)sum);
    for (i = 0; i < 3; i++) {
      across[i] = centre[i];
      down[i] = centre[i];
    }
    across[0] = (centre[0] + width);
    down[1] = (centre[1] - height);
    if ((field_24[2].flags & 2) != 0) {
      swv::matrix4TransformPoint((Vec3 *)point, &field_24[2], (const Vec3 *)centre);
      for (i = 0; i < 3; i++)
        centre[i] = point[i];
      swv::matrix4TransformPoint((Vec3 *)point, &field_24[2], (const Vec3 *)across);
      for (i = 0; i < 3; i++)
        across[i] = point[i];
      swv::matrix4TransformPoint((Vec3 *)point, &field_24[2], (const Vec3 *)down);
      for (i = 0; i < 3; i++)
        down[i] = point[i];
    }
    else {
      swv::matrix4TransformPointW((Vec3 *)point, &field_24[2], (const Vec3 *)centre, &w0);
      for (i = 0; i < 3; i++)
        centre[i] = point[i];
      inverse = (1.0f / w0);
      for (i = 0; i < 3; i++)
        centre[i] = (centre[i] * inverse);
      swv::matrix4TransformPointW((Vec3 *)point, &field_24[2], (const Vec3 *)across, &w1);
      for (i = 0; i < 3; i++)
        across[i] = point[i];
      if (!(w1 == w0))
        inverse = (1.0f / w1);
      for (i = 0; i < 3; i++)
        across[i] = (across[i] * inverse);
      swv::matrix4TransformPointW((Vec3 *)point, &field_24[2], (const Vec3 *)down, &w2);
      for (i = 0; i < 3; i++)
        down[i] = point[i];
      if (!(w2 == w1))
        inverse = (1.0f / w2);
      for (i = 0; i < 3; i++)
        down[i] = (down[i] * inverse);
    }
    for (i = 0; i < 3; i++)
      window[i] = static_cast<int32>(((centre[i] * 65536.0f) + 0.5f));
    windowVertex(v0, window);
    for (i = 0; i < 3; i++)
      window[i] = static_cast<int32>(((down[i] * 65536.0f) + 0.5f));
    windowVertex(v1, window);
    for (i = 0; i < 3; i++)
      window[i] = static_cast<int32>(((across[i] * 65536.0f) + 0.5f));
    windowVertex(v2, window);
    /* the right and lower corners level with and under the origin, at their window distance */
    dx = v2[0] - v0[0];
    dy = v2[1] - v0[1];
    if (dy != 0) {
      value = (float)dx;
      sum = (value * value);
      value = (float)dy;
      sum = ((value * value) + sum);
      v2[0] = v0[0] + static_cast<int32>(((float)Math::sqrt((double)sum)));
      v2[1] = v0[1];
    }
    dx = v1[0] - v0[0];
    dy = v1[1] - v0[1];
    if (dx != 0) {
      value = (float)dx;
      sum = (value * value);
      value = (float)dy;
      sum = ((value * value) + sum);
      v1[0] = v0[0];
      v1[1] = v0[1] + static_cast<int32>(((float)Math::sqrt((double)sum)));
    }
    for (i = 0; i < 15; i++)
      v3[i] = v1[i];
    v3[0] = v2[0];
  }
  else {
    /* unscaled: the crop rectangle's size in pixels (28.4) */
    sizeX = sprite->cropWidth << 4;
    if (sizeX < 0)
      sizeX = -sizeX;
    sizeY = sprite->cropHeight << 4;
    if (sizeY < 0)
      sizeY = -sizeY;
    v1[0] = v0[0];
    v2[0] = v0[0] + sizeX;
    v2[1] = v0[1];
    v1[1] = v0[1] + sizeY;
    v3[0] = v2[0];
    v3[1] = v1[1];
  }
  dx = v2[0] - v0[0];
  dy = v1[1] - v0[1];
  if ((dx & ~0xf) == 0 || (dy & ~0xf) == 0)
    return;
  for (i = 0; i < 4; i++) {
    vertex = (int32 *)((uint8 *)this + 0x11c + i * 0x3c);
    vertex[0] = (vertex[0] - (dx >> 1)) & ~0xf;
    vertex[1] = (vertex[1] - (dy >> 1)) & ~0xf;
  }
  graphics = graphics3D;
  if (graphics->field_7c != 0)
    graphics->clipViewport();
  origin = &graphics->field_58;
  graphics = graphics3D;
  if (graphics->field_7c != 0)
    graphics->clipViewport();
  left = origin[0] << 4;
  top = origin[1] << 4;
  sizeX = graphics->field_74 << 4;
  sizeY = graphics->field_78 << 4;
  if (v2[0] < left)
    return;
  right = left + sizeX;
  if (v0[0] > right)
    return;
  if (v1[1] < top)
    return;
  bottom = top + sizeY;
  if (v0[1] > bottom)
    return;
  fog = appearance->fog;
  if (fog == NULL || fog->mode == 0x4f)
    raster->setFog(NULL);
  else {
    swv::colourFromRGB((int32 *)((uint8 *)this + 0x99c), fog->colour & 0xffffff);
    raster->setFog(fog);
    mode = fog->mode;
    if (modelView.flags == 0x20) {
      swv::matrix4Assign(&modelView, &field_24[0]);
      swv::matrix4PostMultiply(&modelView, sprite->worldMatrix());
    }
    eyeZ = -modelView.m[14];
    w = modelView.m[15];
    if (mode == 0x50) {
      /* EXPONENTIAL */
      density = fog->density;
      if (!(w == 1.0f))
        eyeZ = (eyeZ / w);
      factor = (1.0f - Math::expf((-eyeZ * density)));
    }
    else if (mode == 0x51) {
      /* LINEAR */
      start = fog->nearDistance;
      range = (w * (fog->farDistance - start));
      distance = (eyeZ - (w * start));
      if ((range > 0)) {
        if ((distance <= 0))
          factor = 0;
        else if ((distance >= range))
          factor = 1.0f;
        else
          factor = (distance / range);
      }
      else if (!(range < 0))
        factor = 1.0f;
      else if ((distance >= 0))
        factor = 0;
      else if ((distance <= range))
        factor = 1.0f;
      else
        factor = (distance / range);
    }
    else
      factor = 0;
    alpha = static_cast<int32>((factor * 255.0f));
    if (alpha > 0xff)
      alpha = 0xff;
    if (alpha < 0)
      alpha = 0;
    ((uint8 *)v3)[0x19] = (uint8)alpha;
    ((uint8 *)v2)[0x19] = (uint8)alpha;
    ((uint8 *)v1)[0x19] = (uint8)alpha;
    ((uint8 *)v0)[0x19] = (uint8)alpha;
  }
  for (i = 0; i < 4; i++) {
    vertex = (int32 *)((uint8 *)this + 0x11c + i * 0x3c);
    for (j = 0; j < 2; j++)
      vertex[10 + j * 4] = 0x8000;
    ((uint8 *)vertex)[0x18] = 0xff;
    vertex[3] = 0xff0000;
    vertex[4] = 0xff0000;
    vertex[5] = 0xff0000;
  }
  sprite->cropTexCoords(&s0, &t0, &s1, &t1);
  /* the texture coordinates cut to 0 .. 1.0, the quad's edges with them */
  if (s0 < 0) {
    if (s1 < 0)
      return;
    numerator = (v2[0] - v0[0]) * -s0;
    quotient = swv::safeDivide64((uint32)numerator << 16, numerator >> 16, (uint32)(s1 - s0), (s1 - s0) >> 31);
    v0[0] += (int32)((uint32)quotient + 0x8000) >> 16;
    v1[0] = v0[0];
    s0 = 0;
  }
  else if (s0 > 0x10000) {
    if (s1 > 0x10000)
      return;
    numerator = (v2[0] - v0[0]) * (0x10000 - s0);
    quotient = swv::safeDivide64((uint32)numerator << 16, numerator >> 16, (uint32)(s1 - s0), (s1 - s0) >> 31);
    v0[0] += (int32)((uint32)quotient + 0x8000) >> 16;
    v1[0] = v0[0];
    s0 = 0x10000;
  }
  if (s1 < 0) {
    numerator = (v2[0] - v0[0]) * -s1;
    quotient = swv::safeDivide64((uint32)numerator << 16, numerator >> 16, (uint32)(s0 - s1), (s0 - s1) >> 31);
    v2[0] -= (int32)((uint32)quotient + 0x8000) >> 16;
    v3[0] = v2[0];
    s1 = 0;
  }
  else if (s1 > 0x10000) {
    numerator = (v2[0] - v0[0]) * (0x10000 - s1);
    quotient = swv::safeDivide64((uint32)numerator << 16, numerator >> 16, (uint32)(s1 - s0), (s1 - s0) >> 31);
    v2[0] += (int32)((uint32)quotient + 0x8000) >> 16;
    v3[0] = v2[0];
    s1 = 0x10000;
  }
  if (t0 < 0) {
    if (t1 < 0)
      return;
    numerator = (v1[1] - v0[1]) * -t0;
    quotient = swv::safeDivide64((uint32)numerator << 16, numerator >> 16, (uint32)(t1 - t0), (t1 - t0) >> 31);
    v0[1] += (int32)((uint32)quotient + 0x8000) >> 16;
    v2[1] = v0[1];
    t0 = 0;
  }
  else if (t0 > 0x10000) {
    if (t1 > 0x10000)
      return;
    numerator = (v1[1] - v0[1]) * (0x10000 - t0);
    quotient = swv::safeDivide64((uint32)numerator << 16, numerator >> 16, (uint32)(t1 - t0), (t1 - t0) >> 31);
    v0[1] += (int32)((uint32)quotient + 0x8000) >> 16;
    v2[1] = v0[1];
    t0 = 0x10000;
  }
  if (t1 < 0) {
    numerator = (v1[1] - v0[1]) * -t1;
    quotient = swv::safeDivide64((uint32)numerator << 16, numerator >> 16, (uint32)(t0 - t1), (t0 - t1) >> 31);
    v1[1] -= (int32)((uint32)quotient + 0x8000) >> 16;
    v3[1] = v1[1];
    t1 = 0;
  }
  else if (t1 > 0x10000) {
    numerator = (v1[1] - v0[1]) * (0x10000 - t1);
    quotient = swv::safeDivide64((uint32)numerator << 16, numerator >> 16, (uint32)(t1 - t0), (t1 - t0) >> 31);
    v1[1] += (int32)((uint32)quotient + 0x8000) >> 16;
    v3[1] = v1[1];
    t1 = 0x10000;
  }
  sizeX = (v2[0] - v0[0]) >> 4;
  sizeY = (v1[1] - v0[1]) >> 4;
  if (sizeX == 0 || sizeY == 0)
    return;
  /* half a pixel's step in, at the pixel centres */
  step = swv::safeDivide(s1 - s0, sizeX);
  s0 += step >> 1;
  s1 += step >> 1;
  step = swv::safeDivide(t1 - t0, sizeY);
  t0 += step >> 1;
  t1 += step >> 1;
  v1[7] = s0;
  v0[7] = s0;
  v3[7] = s1;
  v2[7] = s1;
  v2[8] = t0;
  v0[8] = t0;
  v3[8] = t1;
  v1[8] = t1;
  /* the quad cut to the viewport */
  if (v0[0] < left) {
    step = swv::safeDivide((v0[0] - left) * (s1 - s0), v2[0] - v0[0]);
    v0[7] -= step;
    v0[0] = left;
    v1[7] -= step;
    v1[0] = left;
  }
  if (v0[1] < top) {
    step = swv::safeDivide((v1[8] - v0[8]) * (v0[1] - top), v1[1] - v0[1]);
    v0[8] -= step;
    v0[1] = top;
    v2[8] -= step;
    v2[1] = top;
  }
  if (v2[0] > right) {
    step = swv::safeDivide((v2[7] - v0[7]) * (right - v2[0]), v2[0] - v0[0]);
    v2[7] += step;
    v2[0] = right;
    v3[7] += step;
    v3[0] = right;
  }
  if (v1[1] > bottom) {
    step = swv::safeDivide((v1[8] - v0[8]) * (bottom - v1[1]), v1[1] - v0[1]);
    v1[8] += step;
    v1[1] = bottom;
    v3[8] += step;
    v3[1] = bottom;
  }
  raster->quad(sprite->scaled, (uint8 *)v0, (uint8 *)v1, (uint8 *)v2, (uint8 *)v3);
}

/* ==== 0x0101BB58  (file offset 0x1BB58)  swvRenderer_DrawRenderList ================================== */
/* GUESS: name. Draws a draw's render list (swvRenderer_BuildRenderList): the three draw stages' state
   (+0x408 and +0x51c, 0x114 bytes each, swvVertexStage_Reset) reset; the z scale (+0xfc) set to ffix((far
   - near) * 65536.0 + 0.5) and the z offset (+0x100) to ffix(near * 268369920.0), near and far the bound
   Graphics3D's (+4) depth range (+0x94 / +0x98; JSR-184 1.1, Graphics3D.setDepthRange). Then the items are
   walked from the head's next (+4) to an index 0, the list's items (+0x14) read again for each: the
   renderer's alpha factor (+0xc) set to the item's, and the node's type asked (its +4 object's engine
   vtable +4). A Mesh, MorphingMesh or SkinnedMesh (14, 15, 16): its VertexBuffer (its vtable +0x34) kept
   at +0x36c, the item's submesh's IndexBuffer (swvMesh_IndexBufferValue) and Appearance
   (swvMesh_AppearanceValue) taken; error -1300 (swv_Throw, which can return; JSR-184 1.1,
   Graphics3D.render: an index past the vertices) when the VertexBuffer's vertex count (+0x1c) is not above
   the IndexBuffer's largest index (+0x1c), unsigned; for a SkinnedMesh also when it is not above its +0xac
   (its low 16 bits; GUESS: the largest vertex its bones use), and the mesh kept in the three stages' +0xf0
   (their SkinnedMesh, swvVertexStage_TransformAll) (+0x4f8, +0x60c, +0x720) for the draw. A node other
   than the last one gets its model-view made (swvRenderer_PrepareVertices with its world matrix,
   swvNode_WorldMatrix, and swvNode_WorldScale's value, asked first). The submesh is drawn
   (swvRenderer_DrawSubmesh with the node's scope, +0x2c) unless +0x338 is set (GUESS: the draw abandoned),
   and the stage fields cleared. A Sprite3D (18) goes to the renderer's own vtable +0x30
   (swvRenderer_DrawSprite3D). Returns the last item's address (the list's items read again), NULL for an
   empty list; swvRenderer_RenderWorld returns it. Evidence: 0x0101bb58 - 0x0101bd38 (`add r0, r0, #0x408`
   / `bl 0x01006020`, `add r0, r4, #0x51c`, `bl 0x0103f030` / `bl 0x0103f604` / `mov r1, #0x3f000000` / `bl
   0x0103eee8` / `bl 0x0103f490` / `str r0, [r4, #0xfc]`, `str r0, [r4, #0x100]`, `ldr r1, [r1, #4]` /
   `popeq`, `add sl, r1, r1, lsl #2` / `ldr r0, [r6, #0xc]` / `str r0, [r4, #0xc]`, `add r0, r5, #4` / `ldr
   r2, [r1, #4]` / `blx r1`, `cmp r0, #0xe` / `cmpne r0, #0xf` / `cmpne r0, #0x10`, `cmp r0, #0x12` / `ldr
   r3, [r2, #0x30]`, `ldr r2, [r1, #0x34]` / `str r0, [r4, #0x36c]`, `bl 0x0100f734`, `movls r0, fp` /
   `blls 0x0102f7e0` twice, `bl 0x0100f1c8`, `lsl r1, r1, #0x10` / `lsr r1, r1, #0x10`, the three `str r7`,
   `cmp r5, sb`, `bl 0x01011994` / `bl 0x0100f950` / `bl 0x010255dc`, `ldr r0, [r4, #0x338]`, `str r3,
   [sp]` / `bl 0x0101bd48`, the three clears, `ldr r0, [r4, #0x14]` / `add r0, r0, sl, lsl #2` / `ldr r1,
   [r0, #4]`). Verified against the binary under emulation (unicorn, every callee stubbed): 7,800 cases
   (with swvRenderer_BuildRenderList, in three runs, one with its items set up for Sprite3D nodes), every
   call, its arguments, the stores and the result the same, 0 mismatches. */
uint8 *Renderer::drawRenderList()
{
  Graphics3D *graphics;
  uint8 *item;
  Mesh *node;
  Mesh *last = NULL;
  int32 triangles;
  int32 appearance;
  int32 scale;
  int32 index;
  int32 kind;

  ((VertexStage *)(&field_408[0]))->reset();
  ((VertexStage *)(&field_408[1]))->reset();
  graphics = graphics3D;
  field_fc = static_cast<int32>((((graphics->field_98 - graphics->field_94) * 65536.0f) + 0.5f));
  field_100 = static_cast<int32>((graphics->field_94 * 268369920.0f));
  index = *(int32 *)(field_10.items + 4);
  if (index == 0)
    return NULL;
  do {
    item = field_10.items + index * 0x14;
    field_0c = *(float *)(item + 0xc);
    node = (Mesh *)(*(uint8 **)(item + 0x10));
    kind = node->getType();
    if (kind == SWVT_MESH || kind == SWVT_MORPHINGMESH || kind == SWVT_SKINNEDMESH) {
      field_36c = node->checkedVertexBuffer();
      triangles = (int32)node->indexBuffer(*(int32 *)(item + 8));
      if (*(uint32 *)(field_36c + 0x1c) <= *(uint32 *)(triangles + 0x1c))
        swv::throwError(SWVE_ILLEGAL_STATE);
      appearance = (int32)node->appearance(*(int32 *)(item + 8));
      if (kind == SWVT_SKINNEDMESH) {
        if (*(uint32 *)(field_36c + 0x1c) <= (static_cast<SkinnedMesh *>(node)->field_ac & 0xffff))
          swv::throwError(SWVE_ILLEGAL_STATE);
        field_408[0].field_f0 = static_cast<SkinnedMesh *>(node);
        field_408[1].field_f0 = static_cast<SkinnedMesh *>(node);
        field_408[2].field_f0 = static_cast<SkinnedMesh *>(node);
      }
      if (node != last) {
        scale = (int32)Math::floatBits(node->worldScale());
        prepareVertices(node->worldMatrix(), Math::floatFromBits((uint32)scale));
        last = node;
      }
      if (field_338 == 0)
        drawSubmesh((VertexBuffer *)field_36c, (IndexBuffer *)triangles, (Appearance *)appearance, node->scope);
      field_408[0].field_f0 = NULL;
      field_408[1].field_f0 = NULL;
      field_408[2].field_f0 = NULL;
    }
    else if (kind == SWVT_SPRITE3D) {
      this->drawSprite3D((Sprite3D *)node);
    }
    item = field_10.items + index * 0x14;
    index = *(int32 *)(item + 4);
  } while (index != 0);
  return item;
}

/* ==== 0x0101BD48  (file offset 0x1BD48)  swvRenderer_DrawSubmesh ===================================== */
/* GUESS: name. Draws one submesh (swvRenderer_DrawRenderList, swvRenderer_RenderSubmesh): the VertexBuffer
   (vertices; also the renderer's +0x36c), its TriangleStripArray and Appearance, the node's scope. Set up:
   +0x344 whether the VertexBuffer has a colour array (+0x2c, its component count +0x1c above 0), its bytes
   (+0x2c) and stride (+0x20, 3 or 4) at +0x374 / +0x378, the alpha factor (+0xc) as a byte (* 255.0) and a
   1/256 scale (* 256.0, both + 0.5, swv_ffix); the Fog (Appearance +0x24) colour at +0x99c and handed to
   the raster (swvRaster_SetFog); a Material (+0x2c) without vertex colour tracking (its +0x2c; JSR-184
   1.1, Material.setVertexColorTrackingEnable) gives the colour, its DIFFUSE (0x800), in place of the
   VertexBuffer's default (+0x20), and its AMBIENT (0x400); the CompositingMode (+0x20, else the renderer's
   default +0x9a8) handed on (swvRaster_SetCompositingMode); +0x354 the PolygonMode's packed mode (its
   +0x1c & 0x7ff, 0xc9 without one). Each of the two texture units with a Texture2D (+0x30 on) that has an
   image (+0x2c): error -1300 without the VertexBuffer's coordinates (JSR-184 1.1, Graphics3D.render),
   their transform the texture's composite matrix (swvTransformable_GetCompositeMatrix; +0x364 set unless
   it is classified affine, bit 1 of word 16), with the VertexBuffer's scale (+0x70 on) and bias (+0x58 on)
   clamped to [-100, 100] (swv_fcmp_b / swv_fcmp_c, FLOAT_GT / FLOAT_LT), made the stage +0x744 + 0x114 per
   unit (swvVertexStage_SetClipTransform), +0x35c set and +0x358 the units used; every unit is handed to
   the raster (swvRaster_SetTexture). The listing's index check (`cmp r5, #2` / `blhs`, error -1101) is
   kept. Each light entry (+0x990, count +0x994) is asked (swvRendererLight_Prepare) whether it lights the
   submesh, adding its ambient term; the material's ambient is modulated by their sum (swv_ColourModulate).
   With a material and some light: error -1300 without normals (VertexBuffer +0x28), +0x350 set, the normal
   matrix (+0x3c0; made once per model-view, +0x404) the model-view (+0x37c) without its translation,
   swv_Matrix4InverseTranspose, scaled by 1 / its largest 3x3 magnitude above WORD_HEXADECIMAL_377BA882
   (swv_Matrix4ScaleUniform), and the normal stage (+0x630) set from it with the normals' scale and bias
   (+0x54, +0x48). Then each strip (lengths at +0x38's items, count +0x40; indexed by +0x2c unless +0x20 is
   set, else from the first index +0x24) is walked as triangles. The renderer keeps three vertex slots
   (+0x9c4 + 0x5c each: colour +0x9c4, diffuse +0x9d0, specular +0x9dc, eye position +0x9e8 with its scale
   +0x9f4 and exponent +0x9f8, the screen vector +0x9fc and w +0xa04 from the position stage +0x408
   (swvVertexStage_Vertex), +0xa00, the normal +0xa08 (swvVertexStage_Normal), alpha +0xa0c, fog +0xa0d,
   outcode +0xa0e from +0x970, and the done flags +0xa10 lit, +0xa14 projected, +0xa18 eye, +0xa1c
   rasterised); each new strip vertex goes into the next slot. A triangle is skipped when indexed and
   degenerate (two equal indices), when every vertex is outside one plane (the outcodes' and) while
   clipping is on (+0x33c) and some vertex is out (+0x340, the outcodes' or), or when culled: its area is
   the 3x3 determinant of the homogeneous screen positions (x, y, w; the edges' cross products, each
   operand shifted so its magnitude fits 18 bits, swv_CountLeadingZeros; only their sum when the three w
   are equal), negated for every other strip triangle and for the winding (mode bit 4), and the mode culls
   it when bit 0 is set and it is not negative, or, by bit 1, when it is not positive (else when it is 0).
   A change of the area's sign relights and rerasterises the slots. Each slot not yet lit: without a
   material its colour from the colour array (swv_ColourFromBytes, alpha the alpha byte for 3 components,
   else the fourth scaled) or the colour (swv_ColourFromRGB, alpha the colour's alpha times the alpha
   factor); with one EMISSIVE (0x1000) plus, tracking, the vertex colour (into +0x9d0) times the lights'
   ambient, else the DIFFUSE into +0x9d0 and the ambient term (swv_ColourAdd), SPECULAR (0x2000) at +0x9dc,
   then every light from the last (swvLight_Shade; its third argument set for a non-negative area when mode
   bit 8 is set, GUESS: two-sided lighting) with the eye position (swvVertexStage_EyeVertex, the eye stage
   +0x51c), clamped (swv_ColourClamp). Fog (mode +0x2c: none for 79, GUESS: off): the eye depth (-z /
   65536, scaled up by its exponent) gives EXPONENTIAL (80) 1 - e^(-density * z) (density +0x20,
   swv_expf) or LINEAR (81) (z - near) / (far - near) clamped to [0, 1] (+0x24, +0x28; JSR-184 1.1,
   Fog: the blending factor f is 1 minus this), other modes 0; without textures the colour is moved toward
   the fog colour by it (swv_ColourSubtract / swv_ColourScaleFloat), with textures it goes to the raster as
   a byte (* 255.0, clamped). Flat shading (mode bit 5): the newest slot's colour and fog copied to the
   others (and their raster vertices if made). The texture coordinates of the three
   (swvVertexStage_TexCoord per unit, the last first) go with them; the vertices are ordered by the area's
   sign. A triangle that needs clipping goes to the clip vertex array (+0x10c resized to 3,
   swvArray_SetCount; swvRenderer_MakeClipVertex, the third slot last) and swvRenderer_ClipTriangle, any
   other to three raster vertices on the stack (0x3c bytes: swvVertexStage_ProjectedVertex /
   swvRenderer_RasterVertex, the colour << 8 at +0xc, alpha +0x18, fog +0x19, coordinates +0x1c on) and
   swv_RasterTriangle. Literals: 0x0101cd58 255.0 (FLOAT_255), 0x0101cd64 / 0x0101cd68 100.0 and -100.0
   (not doubles, as an earlier reading had them), the pc-relative TRIANGLE_NEXT_VERTEX_TABLE. Evidence:
   0x0101bd48 - 0x0101d018 (`ldrne r1, [r0, #0x1c]` / `movgt r1, #1` / `str r1, [r4, #0x344]`, the two `bl
   0x0103f490` with 255.0 and `add r1, r7, #0x4800000`, `bl 0x01020cc0` twice, `mov r1, #0x800` / `mov r1,
   #0x400` / `bl 0x0100f620`, `bl 0x01020a28` twice, `moveq r0, #0xc9` / `str r0, [r4, #0x354]`, `cmp r5,
   #2` / `blhs 0x0102f7e0`, `bl 0x010339a4` / `tst r0, #2`, the clamps with 0x0101cd64 / 0x0101cd68, `stm
   sp, {r2, r3}` / `bl 0x010127fc` twice, `bl 0x010236c4`, `str r6, [sp]` / `bl 0x010234bc`, `bl
   0x01027538`, `bl 0x01027acc` / `bl 0x010134ec` / `bl 0x0101da48`, the strip loops 0x0101c2a0 -
   0x0101d010, `bl 0x01010e84` five times, the degenerate test 0x0101c424 - 0x0101c448, the outcodes
   0x0101c464 - 0x0101c4a4, `bl 0x0103906c` four times, the table at `add r2, pc, r2`, the area 0x0101c5f0
   - 0x0101c6d0, the cull 0x0101c6d4 - 0x0101c720, `teq r8, r0`, the lighting 0x0101c750 - 0x0101c9f0 (`bl
   0x0100fdec`, `bl 0x01022a6c`, `bl 0x0102793c`, `bl 0x0101070c`, `tst r1, #0x100` / `bl 0x010144f8`, `bl
   0x01004fb8`), the fog 0x0101c9f4 - 0x0101cc84 (`cmpne r0, #0x4f`, `cmp r0, #0x50`, `cmp r0, #0x51`, `bl
   0x0102f264`, `bl 0x010272c0` twice), `tst r0, #0x20`, `bl 0x01010148` three times, `bl 0x01023184` / `bl
   0x010222a8` three times / `bl 0x0100a624`, `bl 0x01009eac` / `bl 0x01017eb8`, `bl 0x0100cef4`). Verified
   against the binary under emulation (unicorn, every callee stubbed, the raster and clip vertices
   compared): 8,000 cases in three runs, every call, its arguments, the stack data passed and the stores
   the same. */
void Renderer::drawSubmesh(VertexBuffer *vertices, IndexBuffer *triangles, Appearance *appearance, int32 scope)
{
  VertexArray *colours = vertices->colours;
  Fog *fog;
  Material *material;
  Texture2D *texture;
  uint8 *buffer;
  uint8 *slot;
  uint8 *newestSlot;
  const VertexArray *coordinates;
  const uint8 *bytes;
  const uint16 *indices;
  Matrix4 *matrix;
  Matrix4 *normalMatrix = &field_37c[1];
  int32 *eye;
  uint32 *result;
  uint32 colour = vertices->defaultColor;
  uint32 alphaByte = 0;
  int32 alphaScale = 0;
  float colourAlpha;
  uint32 trackedAlpha;
  uint32 lit;
  uint32 mode;
  float bias[3];
  float scale;
  float largest;
  float value;
  float depth;
  float range;
  float nearest;
  uint32 out;
  int32 ambient[3];
  int32 lightAmbient[3];
  int32 term[3];
  int32 index[3];
  int32 edge[3];
  uint32 clip[3][2][4];
  uint32 vertex[3][15];
  const int32 *position;
  const int32 *next;
  int32 strip;
  int32 strips;
  int32 length;
  int32 base;
  int32 corner;
  int32 newest;
  int32 flip;
  int32 clipped;
  int32 area;
  int32 previous;
  int32 shift0;
  int32 shift1;
  int32 largest0;
  int32 largest1;
  int32 magnitude;
  int32 stage;
  int32 light;
  int32 row;
  int32 column;
  int32 v;
  int32 k;
  int32 firstVertex;
  int32 secondVertex;

  field_344 = colours != NULL && colours->vertexCount > 0;
  if (field_344 != 0) {
    field_374 = colours->field_28.items;
    field_378 = colours->componentsPerVertex;
    value = field_0c;
    alphaByte = static_cast<int32>(((value * 255.0f) + 0.5f)) & 0xff;
    alphaScale = static_cast<int32>(((value * 256.0f) + 0.5f));
  }
  fog = appearance->fog;
  if (fog != NULL) {
    swv::colourFromRGB((int32 *)((uint8 *)this + 0x99c), fog->colour & 0xffffff);
    raster->setFog(fog);
  }
  else
    raster->setFog(NULL);
  ambient[0] = 0;
  ambient[1] = 0;
  ambient[2] = 0;
  material = appearance->material;
  if (material != NULL && material->vertexColorTracking == 0) {
    colour = material->color(0x800);
    swv::colourFromRGB(ambient, material->color(0x400));
  }
  if (appearance->compositingMode != 0)
    raster->setCompositingMode((const uint8 *)appearance->compositingMode);
  else
    raster->setCompositingMode((const uint8 *)field_9a8);
  field_354 = appearance->polygonMode != NULL ? appearance->polygonMode->field_1c & 0x7ff : 0xc9;
  field_358 = 0;
  for (stage = 0; stage < 2; stage++) {
    if (stage >= 2)
      swv::throwError(SWVE_INDEX_OUT_OF_BOUNDS);
    texture = appearance->texture[stage];
    coordinates = vertices->texCoords[stage];
    *(int32 *)((uint8 *)this + 0x364 + stage * 4) = 0;
    *(int32 *)((uint8 *)this + 0x35c + stage * 4) = 0;
    if (texture != NULL && texture->image != 0) {
      if (coordinates == NULL)
        swv::throwError(SWVE_ILLEGAL_STATE);
      matrix = texture->getCompositeMatrix();
      if ((matrix->flags & 2) == 0)
        *(int32 *)((uint8 *)this + 0x364 + stage * 4) = 1;
      buffer = field_36c;
      scale = *(float *)(buffer + 0x70 + stage * 4);
      bias[0] = *(float *)(buffer + 0x58 + stage * 0xc);
      bias[1] = *(float *)(buffer + 0x5c + stage * 0xc);
      bias[2] = *(float *)(buffer + 0x60 + stage * 0xc);
      if ((scale > 100.0f))
        scale = 100.0f;
      for (k = 0; k < 3; k++) {
        if ((bias[k] > 100.0f))
          bias[k] = 100.0f;
        if ((bias[k] < -100.0f))
          bias[k] = -100.0f;
      }
      ((VertexStage *)(&field_408[3 + stage]))->setClipTransform(coordinates, matrix, scale, bias, NULL);
      field_358 = stage + 1;
      *(int32 *)((uint8 *)this + 0x35c + stage * 4) = 1;
    }
    raster->setTexture(stage, texture, field_354);
  }
  lit = 0;
  lightAmbient[0] = 0;
  lightAmbient[1] = 0;
  lightAmbient[2] = 0;
  for (light = 0; light < field_98c.count; light++)
    lit |= ((RendererLight *)(field_98c.items + light * 0x90))->prepare(material, field_354, (uint32)scope, (int32 *)lightAmbient);
  swv::colourModulate(ambient, lightAmbient);
  if (material != NULL && lit != 0) {
    if (*(int32 *)(field_36c + 0x28) == 0)
      swv::throwError(SWVE_ILLEGAL_STATE);
    field_350 = 1;
    if (field_404 == 0) {
      swv::matrix4Assign(normalMatrix, &field_37c[0]);
      normalMatrix->m[12] = 0;
      normalMatrix->m[13] = 0;
      normalMatrix->m[14] = 0;
      swv::matrix4InverseTranspose(normalMatrix);
      largest = 0;
      for (row = 0; row < 3; row++)
        for (column = 0; column < 3; column++) {
          value = Math::fabsf(normalMatrix->m[row * 4 + column]);
          if ((value > largest))
            largest = value;
        }
      if (((Math::fabsf(largest)) > 1.5e-05f))
        swv::matrix4ScaleUniform(normalMatrix, (1.0f / largest));
      field_404 = 1;
    }
    buffer = field_36c;
    ((VertexStage *)(&field_408[2]))->setClipTransform((const VertexArray *)(*(const uint8 **)(buffer + 0x28)), normalMatrix, *(float *)(buffer + 0x54), (const float *)(buffer + 0x48), NULL);
  }
  else
    field_350 = 0;
  strips = (int32)static_cast<TriangleStripArray *>(triangles)->stripLengths.count;
  indices = static_cast<TriangleStripArray *>(triangles)->implicit == 0 ? ((const uint16 *)static_cast<TriangleStripArray *>(triangles)->indices.items) : NULL;
  base = indices == NULL ? static_cast<TriangleStripArray *>(triangles)->firstIndex : 0;
  if (strips <= 0)
    return;
  trackedAlpha = (uint32)(alphaScale * (int32)(colour >> 24)) >> 8 & 0xff;
  colourAlpha = (float)(uint32)(colour >> 24);
  for (strip = 0; strip < strips; strip++) {
    length = (((const uint16 *)static_cast<TriangleStripArray *>(triangles)->stripLengths.items))[strip];
    if (indices != NULL) {
      index[0] = indices[base];
      index[1] = indices[base + 1];
    }
    else {
      index[0] = base;
      index[1] = base + 1;
    }
    for (v = 0; v < 2; v++) {
      slot = (uint8 *)this + v * 0x5c;
      *(int32 *)(slot + 0xa10) = 0;
      *(int32 *)(slot + 0xa14) = 0;
      *(int32 *)(slot + 0xa1c) = 0;
      *(int32 *)(slot + 0xa18) = 0;
      slot[0xa0e] = (field_96c.items)[index[v]];
      ((VertexStage *)(&field_408[0]))->vertex(index[v], (int32 **)(slot + 0x9fc), (int32 *)(slot + 0xa04));
      *(int32 *)(slot + 0xa14) = 1;
    }
    previous = 0;
    flip = 1 & ~(field_354 >> 4);
    newest = 1;
    for (corner = 2; corner < length; corner++) {
      flip = 1 - flip;
      newest = newest == 2 ? 0 : newest + 1;
      index[newest] = base + corner;
      newestSlot = (uint8 *)this + newest * 0x5c;
      *(int32 *)(newestSlot + 0xa10) = 0;
      *(int32 *)(newestSlot + 0xa14) = 0;
      *(int32 *)(newestSlot + 0xa1c) = 0;
      *(int32 *)(newestSlot + 0xa18) = 0;
      if (indices != NULL) {
        index[newest] = indices[index[newest]];
        newestSlot[0xa0e] = (field_96c.items)[index[newest]];
        if (index[2] == index[0] || index[2] == index[1] || index[1] == index[0])
          continue;
      }
      else
        newestSlot[0xa0e] = (field_96c.items)[index[newest]];
      field_340 = field_a0e | field_a6a | field_ac6;
      clipped = field_33c != 0 && field_340 != 0;
      if (clipped && (field_a0e & field_a6a & field_ac6) != 0)
        continue;
      for (v = 0; v < 3; v++) {
        slot = (uint8 *)this + v * 0x5c;
        if (*(int32 *)(slot + 0xa14) == 0) {
          ((VertexStage *)(&field_408[0]))->vertex(index[v], (int32 **)(slot + 0x9fc), (int32 *)(slot + 0xa04));
          *(int32 *)(slot + 0xa14) = 1;
        }
      }
      largest0 = 0;
      largest1 = 0;
      for (v = 0; v < 3; v++) {
        position = (const int32 *)(*(const int32 **)((uint8 *)this + v * 0x5c + 0x9fc));
        magnitude = position[0] < 0 ? -position[0] : position[0];
        if (magnitude > largest0)
          largest0 = magnitude;
        magnitude = position[1] < 0 ? -position[1] : position[1];
        if (magnitude > largest1)
          largest1 = magnitude;
      }
      shift0 = 0x12 - swv::countLeadingZeros(largest0);
      if (shift0 < 0)
        shift0 = 0;
      shift1 = 0x12 - swv::countLeadingZeros(largest1);
      if (shift1 < 0)
        shift1 = 0;
      for (v = 0; v < 3; v++) {
        position = (const int32 *)(*(const int32 **)((uint8 *)this + v * 0x5c + 0x9fc));
        next = (const int32 *)(*(const int32 **)((uint8 *)this + TRIANGLE_NEXT_VERTEX_TABLE[v] * 0x5c + 0x9fc));
        edge[v] = (position[1] >> shift1) * (next[0] >> shift0) - (position[0] >> shift0) * (next[1] >> shift1);
      }
      if (field_a04 == field_a60 &&
          field_a04 == field_abc)
        area = edge[0] + edge[1] + edge[2];
      else {
        largest0 = 0;
        largest1 = 0;
        for (v = 0; v < 3; v++) {
          if (edge[v] > largest0)
            largest0 = edge[v];
          else if (-edge[v] > largest0)
            largest0 = -edge[v];
          magnitude = *(int32 *)((uint8 *)this + v * 0x5c + 0xa04);
          if (magnitude < 0)
            magnitude = -magnitude;
          if (magnitude > largest1)
            largest1 = magnitude;
        }
        shift0 = 0x12 - swv::countLeadingZeros(largest0);
        if (shift0 < 0)
          shift0 = 0;
        shift1 = 0x12 - swv::countLeadingZeros(largest1);
        if (shift1 < 0)
          shift1 = 0;
        area = (field_a04 >> shift1) * (edge[1] >> shift0) + (field_a60 >> shift1) * (edge[2] >> shift0) + (field_abc >> shift1) * (edge[0] >> shift0);
      }
      if (flip != 0)
        area = -area;
      mode = field_354;
      if (((mode & 1) != 0 && area >= 0) || ((mode & 2) != 0 ? area <= 0 : area == 0))
        continue;
      if ((area ^ previous) < 0)
        for (v = 0; v < 3; v++) {
          *(int32 *)((uint8 *)this + v * 0x5c + 0xa10) = 0;
          *(int32 *)((uint8 *)this + v * 0x5c + 0xa1c) = 0;
        }
      previous = area;
      for (v = 0; v < 3; v++) {
        slot = (uint8 *)this + v * 0x5c;
        if (*(int32 *)(slot + 0xa10) != 0)
          continue;
        if (lit != 0)
          *(int32 *)(slot + 0xa08) = (int32)((VertexStage *)(&field_408[2]))->normal(index[v]);
        if (material == NULL) {
          if (field_344 != 0) {
            bytes = field_374 + field_378 * index[v];
            swv::colourFromBytes((int32 *)(slot + 0x9c4), bytes[0], bytes[1], bytes[2]);
            slot[0xa0c] = (uint8)(field_378 == 3 ? alphaByte : alphaScale * bytes[3] >> 8);
          }
          else {
            swv::colourFromRGB((int32 *)(slot + 0x9c4), colour);
            slot[0xa0c] = (uint8)static_cast<int32>((colourAlpha * field_0c));
          }
        }
        else {
          swv::colourFromRGB((int32 *)(slot + 0x9c4), material->color(0x1000));
          swv::colourFromRGB((int32 *)(slot + 0x9dc), material->color(0x2000));
          if (material->vertexColorTracking != 0) {
            if (field_344 != 0) {
              bytes = field_374 + field_378 * index[v];
              swv::colourFromBytes((int32 *)(slot + 0x9d0), bytes[0], bytes[1], bytes[2]);
              slot[0xa0c] = (uint8)(field_378 == 3 ? trackedAlpha : alphaScale * bytes[3] >> 8);
            }
            else {
              swv::colourFromRGB((int32 *)(slot + 0x9d0), colour);
              slot[0xa0c] = (uint8)static_cast<int32>((colourAlpha * field_0c));
            }
            term[0] = lightAmbient[0];
            term[1] = lightAmbient[1];
            term[2] = lightAmbient[2];
            swv::colourModulate(term, (const int32 *)(slot + 0x9d0));
            swv::colourAdd((int32 *)(slot + 0x9c4), term);
          }
          else {
            swv::colourFromRGB((int32 *)(slot + 0x9d0), colour);
            slot[0xa0c] = (uint8)static_cast<int32>((colourAlpha * field_0c));
            swv::colourAdd((int32 *)(slot + 0x9c4), ambient);
          }
          if (lit != 0) {
            if (*(int32 *)(slot + 0xa18) == 0) {
              ((VertexStage *)(&field_408[1]))->eyeVertex(index[v], &eye, (int32 *)(slot + 0x9f4), (int32 *)(slot + 0x9f8));
              *(uint32 *)(slot + 0x9e8) = eye[0];
              *(uint32 *)(slot + 0x9ec) = eye[1];
              *(uint32 *)(slot + 0x9f0) = eye[2];
              *(int32 *)(slot + 0xa18) = 1;
            }
            for (light = field_98c.count - 1; light >= 0; light--)
              ((RendererLight *)(field_98c.items + light * 0x90))->shade((int32 *)(slot + 0x9c4), area >= 0 && (field_354 & 0x100) != 0);
          }
          swv::colourClamp((int32 *)(slot + 0x9c4));
        }
        if (fog == NULL || fog->mode == 0x4f)
          slot[0xa0d] = 0;
        else {
          if (*(int32 *)(slot + 0xa18) == 0) {
            ((VertexStage *)(&field_408[1]))->eyeVertex(index[v], &eye, (int32 *)(slot + 0x9f4), (int32 *)(slot + 0x9f8));
            *(uint32 *)(slot + 0x9e8) = eye[0];
            *(uint32 *)(slot + 0x9ec) = eye[1];
            *(uint32 *)(slot + 0x9f0) = eye[2];
            *(int32 *)(slot + 0xa18) = 1;
          }
          k = fog->mode;
          depth = -((float)(*(int32 *)(slot + 0x9f0)) * 1.5258789e-05f);
          scale = ((float)(*(int32 *)(slot + 0x9f4)) * 1.5258789e-05f);
          for (magnitude = *(int32 *)(slot + 0x9f8); magnitude > 0x10; magnitude -= 0x10)
            depth = (depth * 65536.0f);
          depth = ((float)(1 << magnitude) * depth);
          if (k == 0x50) {
            value = -(depth / scale);
            value = (1.0f - Math::expf((value * fog->density)));
          }
          else if (k == 0x51) {
            nearest = fog->nearDistance;
            range = (scale * (fog->farDistance - nearest));
            value = (depth - (scale * nearest));
            if ((range > 0)) {
              if ((value <= 0))
                value = 0;
              else if ((value >= range))
                value = 1.0f;
              else
                value = (value / range);
            }
            else if (!(range < 0))
              value = 1.0f;
            else if ((value >= 0))
              value = 0;
            else if ((value <= range))
              value = 1.0f;
            else
              value = (value / range);
          }
          else
            value = 0;
          if (field_358 == 0) {
            slot[0xa0d] = 0;
            if ((value > 1.0f))
              value = 1.0f;
            if ((value < 0))
              value = 0;
            term[0] = *(int32 *)(slot + 0x9c4);
            term[1] = *(int32 *)(slot + 0x9c8);
            term[2] = *(int32 *)(slot + 0x9cc);
            swv::colourSubtract(term, (const int32 *)((uint8 *)this + 0x99c));
            swv::colourScaleFloat(term, value);
            swv::colourSubtract((int32 *)(slot + 0x9c4), term);
          }
          else {
            k = static_cast<int32>((value * 255.0f));
            if (k > 0xff)
              k = 0xff;
            if (k < 0)
              k = 0;
            slot[0xa0d] = (uint8)k;
          }
        }
        *(int32 *)(slot + 0xa10) = 1;
      }
      if ((field_354 & 0x20) != 0)
        for (v = 0; v < 3; v++) {
          slot = (uint8 *)this + v * 0x5c;
          if (v == newest)
            continue;
          *(int32 *)(slot + 0x9c4) = *(int32 *)(newestSlot + 0x9c4);
          *(int32 *)(slot + 0x9c8) = *(int32 *)(newestSlot + 0x9c8);
          *(int32 *)(slot + 0x9cc) = *(int32 *)(newestSlot + 0x9cc);
          slot[0xa0d] = newestSlot[0xa0d];
          if (*(int32 *)(slot + 0xa1c) != 0) {
            vertex[v][3] = *(uint32 *)(slot + 0x9c4) << 8;
            vertex[v][4] = *(uint32 *)(slot + 0x9c8) << 8;
            vertex[v][5] = *(uint32 *)(slot + 0x9cc) << 8;
            ((uint8 *)vertex[v])[0x18] = slot[0xa0c];
            ((uint8 *)vertex[v])[0x19] = slot[0xa0d];
          }
        }
      for (stage = field_358 - 1; stage >= 0; stage--)
        if (*(int32 *)((uint8 *)this + 0x35c + stage * 4) != 0)
          for (v = 0; v < 3; v++) {
            result = (uint32 *)((VertexStage *)(&field_408[3 + stage]))->texCoord(index[v]);
            clip[v][stage][0] = result[0];
            clip[v][stage][1] = result[1];
            clip[v][stage][2] = result[2];
          }
      firstVertex = (area > 0) != flip;
      secondVertex = !firstVertex;
      if (clipped) {
        field_10c.setCount(3);
        Renderer::makeClipVertex((ClipVertex *)field_10c.items, (uint8 *)this + firstVertex * 0x5c + 0x9c4, (const int32 *)clip[firstVertex], field_358);
        Renderer::makeClipVertex((ClipVertex *)(field_10c.items + 0x44), (uint8 *)this + secondVertex * 0x5c + 0x9c4, (const int32 *)clip[secondVertex], field_358);
        Renderer::makeClipVertex((ClipVertex *)(field_10c.items + 0x88), (uint8 *)this + 0xa7c, (const int32 *)clip[2], field_358);
        clipTriangle();
      }
      else {
        for (v = 0; v < 3; v++) {
          slot = (uint8 *)this + v * 0x5c;
          if (*(int32 *)(slot + 0xa1c) != 0)
            continue;
          for (stage = 0; stage < field_358; stage++)
            for (k = 0; k < 4; k++)
              vertex[v][7 + stage * 4 + k] = clip[v][stage][k];
          result = (uint32 *)((VertexStage *)(&field_408[0]))->projectedVertex(index[v], (int32 *)&out);
          *(uint32 **)(slot + 0xa00) = result;
          rasterVertex((int32 *)vertex[v], (const int32 *)result, (int32)out);
          vertex[v][3] = *(uint32 *)(slot + 0x9c4) << 8;
          vertex[v][4] = *(uint32 *)(slot + 0x9c8) << 8;
          vertex[v][5] = *(uint32 *)(slot + 0x9cc) << 8;
          ((uint8 *)vertex[v])[0x18] = slot[0xa0c];
          ((uint8 *)vertex[v])[0x19] = slot[0xa0d];
          *(int32 *)(slot + 0xa1c) = 1;
        }
        raster->triangle((uint8 *)vertex[firstVertex], (uint8 *)vertex[secondVertex], (uint8 *)vertex[2]);
      }
    }
    base += length;
  }
}

/* ==== 0x0101D01C  (file offset 0x1D01C)  swvRenderer_RenderSubmesh =================================== */
/* GUESS: name. The renderer's (0x01002398) vtable +0x20, swvGraphics3D_RenderSubmeshValue's (JSR-184 1.1,
   Graphics3D.render(VertexBuffer vertices, IndexBuffer triangles, Appearance appearance, Transform
   transform, int scope)) draw: nothing when the camera's projection is degenerate (+0x104, set by
   swvRenderer_BindCamera, the renderer's vtable +0x18, GUESS: the camera bound, for a PARALLEL or
   PERSPECTIVE camera whose near and far are equal) or the viewport cut to the target is empty (the
   Graphics3D's +0x80, made again first by swvGraphics3D_ClipViewport when +0x7c asks), or when vertices or
   appearance is NULL (the spec: NullPointerException; the BREW-facing caller swvGraphics3D_RenderSubmesh
   refuses them first); error -1300 (IllegalStateException, as the spec says for a VertexBuffer or
   IndexBuffer out of its constraints; swv_Throw, which does not return) when the VertexBuffer has no
   positions (+0x24) or its vertex count (+0x1c) is not above the IndexBuffer's +0x1c (GUESS: its largest
   index); then the VertexBuffer kept (+0x36c), the two vertex caches emptied (swvVertexStage_Reset on
   +0x408 and +0x51c), the depth range (the Graphics3D's +0x94 / +0x98, near and far, JSR-184 1.1,
   Graphics3D.setDepthRange) made the z scale (+0xfc: (far - near) * 65536 + 0.5, swv_ffix) and offset
   (+0x100: near * 268369920, 65535 * 4096), the alpha factor (GUESS: +0xc) 1.0, the model matrix an
   identity (swv_Matrix4ConstructIdentity on the stack; the binary also sets r1 to 0x3f, which it does not
   read) or the transform's (+0xc, swv_Matrix4Assign), handed to swvRenderer_PrepareVertices (GUESS: the
   model-view made) with swv_Matrix4ScaleBound's value for it (GUESS: its scale; 1.0 for a classified
   identity; swvRenderer_PrepareVertices does not read it), and the submesh drawn (swvRenderer_DrawSubmesh,
   with the scope) unless +0x338 is set. Evidence: 0x0101d01c - 0x0101d16c (`ldr sl, [sp, #0x6c]` / `ldr
   r7, [sp, #0x68]`, `ldr r0, [r0, #0x104]` / `popne`, `cmp r5, #0` / `cmpne sb, #0` / `popeq`, `ldr r0,
   [r6, #0x80]` / `popeq`, `ldr r0, [r5, #0x24]` / `bleq 0x0102f7e0`, `cmp r0, r1` / `blls 0x0102f7e0`,
   `str r5, [r4, #0x36c]`, the two `bl 0x01006020`, `bl 0x0103f030` / `bl 0x0103f604` / `bl 0x0103eee8` /
   `bl 0x0103f490`, `str r0, [r4, #0xfc]`, `str r0, [r4, #0x100]`, `mov r1, #0x3f` / `bl 0x01029620`, `blne
   0x01027acc`, `bl 0x0100fac0` / `mov r2, r0` / `bl 0x010255dc`, `ldr r0, [r4, #0x338]`, `str sl, [sp]` /
   `bl 0x0101bd48`). Verified against the binary under emulation (see swvRenderer_RenderWorld). */
void Renderer::renderSubmesh(VertexBuffer *vertices, IndexBuffer *triangles, Appearance *appearance, const uint8 *transform, int32 scope)
{
  Graphics3D *graphics;
  Matrix4 model;

  if (field_104 != 0)
    return;
  if (vertices == NULL || appearance == NULL)
    return;
  graphics = graphics3D;
  if (graphics->field_7c != 0)
    graphics->clipViewport();
  if (graphics->field_80 == 0)
    return;
  if (vertices->positions == 0)
    swv::throwError(SWVE_ILLEGAL_STATE);
  if (vertices->vertexCount <= static_cast<TriangleStripArray *>(triangles)->field_1c)
    swv::throwError(SWVE_ILLEGAL_STATE);
  field_36c = (uint8 *)vertices;
  ((VertexStage *)(&field_408[0]))->reset();
  ((VertexStage *)(&field_408[1]))->reset();
  graphics = graphics3D;
  field_fc = static_cast<int32>((((graphics->field_98 - graphics->field_94) * 65536.0f) + 0.5f));
  field_100 = static_cast<int32>((graphics->field_94 * 268369920.0f));
  field_0c = 1.0f;
  swv::matrix4ConstructIdentity(&model);
  if (transform != NULL)
    swv::matrix4Assign(&model, (const Matrix4 *)(transform + 0xc));
  prepareVertices(&model, swv::matrix4ScaleBound(&model));
  if (field_338 == 0)
    drawSubmesh(vertices, triangles, appearance, scope);
}

/* ==== 0x0101D21C  (file offset 0x1D21C)  swvRenderer_RenderWorld ===================================== */
/* GUESS: name. The renderer's (0x01002398) vtable +0x28, swvGraphics3D_RenderWorldValue's (JSR-184 1.1,
   Graphics3D.render(World world)) draw: nothing (0) when the viewport cut to the target is empty (the
   Graphics3D's +0x80, made again first by swvGraphics3D_ClipViewport when +0x7c asks); error -1300
   (IllegalStateException, as the spec says; swv_Throw, which does not return) unless the World has an
   active camera (+0x88) whose engine vtable +0x2c gives 5 (a Camera) and which is in the World
   (swvNode_HasAncestor not 0), and when the World's Background (+0x8c) has an image (+0x20) whose format
   (+0x40) is not the target's (RGBA 100 with an alpha plane, the Graphics3D's +0x8c, else RGB 99; the
   spec's same-format rule); then nothing more when the camera's projection (+0x88) is not GENERIC (0x30)
   and its near and far (+0xe4 / +0xe8) are equal (swv_fcmp_a, whose value is returned); else the World
   kept (+0x9c0), the renderer's own vtable +0x18 (swvRenderer_BindCamera, GUESS: the camera bound; no
   transform, NULL: the camera's own place in the World) and +0x14 (swvRenderer_ClearBackground, the
   Background clear, with the camera), +0x1c (swvRenderer_BindLights, GUESS: the lights bound) with the
   World's light list (swvWorld_Lights, the World's +0x90 array made on demand: its count +8 and items +4;
   no transforms, NULL), the render list built (swvRenderer_BuildRenderList) and drawn by
   swvRenderer_DrawRenderList (a tail jump at 0x0101d374), whose value is returned. The second camera test
   after the throws (`cmp r4, #0` / `popeq` at 0x0101d2cc, returning r0) is only met when swv_Throw returns
   (no active error frame: the applet closed), and then gives back swv_Throw's value or the target format:
   kept as the binary has it. Evidence: 0x0101d21c - 0x0101d374 (`blne 0x01026548`, `ldr r0, [r4, #0x80]` /
   `popeq`, `ldr r4, [r6, #0x88]`, `ldr r2, [r1, #0x2c]` / `blx r1` / `cmp r0, #5`, `bl 0x01013ac8` / `bleq
   0x0102f7e0`, `moveq r0, #0x63` / `movne r0, #0x64`, `ldrne r1, [r1, #0x20]` / `ldrne r1, [r1, #0x40]` /
   `cmpne r1, r0`, `cmp r4, #0` / `popeq`, `cmp r0, #0x30`, `bl 0x0103f428` / `popeq`, `str r6, [r5,
   #0x9c0]`, the `blx` at +0x18, +0x14 and +0x1c, the two `bl 0x01011a84`, `bl 0x0101a830`, `b
   0x0101bb58`). Verified with swvRenderer_RenderNode and swvRenderer_RenderSubmesh against the binary
   under emulation (unicorn, every callee stubbed): 6,000 cases, every call, its arguments, the stores and
   the result the same, 0 mismatches. */
int32 Renderer::renderWorld(World *world)
{
  Graphics3D *graphics;
  Camera *camera;
  Background *background;
  Image2D *image;
  LightArray *lights;
  Light **items;
  int32 count;
  int32 result;
  uint32 equal;

  graphics = graphics3D;
  if (graphics->field_7c != 0)
    graphics->clipViewport();
  if (graphics->field_80 == 0)
    return 0;
  camera = static_cast<Camera *>(world->field_88);
  if (camera == NULL ||
      (camera->getType() != SWVT_CAMERA))
    swv::throwError(SWVE_ILLEGAL_STATE);
  if (camera->hasAncestor(world) == 0)
    swv::throwError(SWVE_ILLEGAL_STATE);
  result = graphics3D->field_8c == 0 ? 99 : 100;
  background = world->field_8c;
  if (background != NULL && (image = background->image) != NULL &&
      image->format != result)
    result = swv::throwError(SWVE_ILLEGAL_STATE);
  if (camera == NULL)
    return result;
  if (camera->projectionType != 0x30 &&
      (equal = ((camera->near) == (camera->far)))) return (int32)equal;
  field_9c0 = world;
  this->bindCamera(camera, NULL);
  this->clearBackground((Background *)(world->field_8c), camera);
  lights = world->lights();
  items = (Light **)lights->items;
  lights = world->lights();
  count = lights->count;
  this->bindLights(count, (Light **)items, NULL);
  buildRenderList(world);
  return (int32)drawRenderList();
}

/* ==== 0x010204EC  (file offset 0x204EC)  swvRenderer_BindCamera ====================================== */
/* GUESS: name. The renderer's (0x01002398) vtable +0x18, the camera bound for a draw (JSR-184 1.1,
   Graphics3D.render(World) uses the World's active camera; swvRenderer_RenderWorld passes no matrix).
   Nothing for a NULL camera (the renderer is returned). The view matrix (+0x24) is set to the given
   camera-to-world matrix, or for none to the camera's own (swvNode_WorldMatrix, GUESS: its node-to-world
   matrix, +0x40); the camera's world position (that matrix times the origin, swv_Matrix4TransformPoint)
   kept at +0xad8 .. +0xae0; then the view inverted (swv_Matrix4Invert), error -1000 (ArithmeticException;
   swv_Throw, which can return, and the bind goes on) when it cannot be. The camera's scope (+0x2c) goes to
   +0x108; +0x104 is set for a PARALLEL (0x31) or PERSPECTIVE (0x32) camera whose far (+0xe8) equals its
   near (+0xe4; swv_fcmp_a, written with common.h's FLOAT_EQ: a degenerate projection, nothing drawn), else
   cleared. When it is clear the projection (+0xac) is set to the camera's
   (swvCamera_UpdatedProjectionMatrix, which brings it up to date, +0x94); +0x68 is set to the projection
   and post-multiplied by the view (swv_Matrix4PostMultiply, a tail jump at 0x01020608), whose result
   (+0x68) is returned. Ghidra had pasted swv_Matrix4PostMultiply's code here and dropped
   swv_Matrix4TransformPoint's fourth argument (r3, the origin's address too). Evidence: 0x010204ec -
   0x01020608 (`movs r5, r1` / `popeq`, `mov r1, r2` / `cmp r1, #0`, `bl 0x0100f950` / `bl 0x01027acc`,
   `add r3, sp, #0x10` / `stm r3, {r0, r1, r2}` / `add r2, sp, #0x10` / `bl 0x0102c8bc`, `add r7, r4,
   #0xad8` and the three stores, `bl 0x0101376c` / `subeq r0, r7, #0x3e8` / `bleq 0x0102f7e0`, `str r0,
   [r4, #0x108]`, `cmp r0, #0x31` / `cmpne r0, #0x32`, `ldr r0, [r5, #0xe8]` / `ldr r1, [r5, #0xe4]` / `bl
   0x0103f428` / `moveq r0, #1`, `bl 0x0100f9e4` / `bl 0x01027acc`, `add r0, r4, #0x68` / `bl 0x01027acc`,
   `b 0x010275fc`). Verified against the binary under emulation (unicorn, every callee stubbed but
   swv_Matrix4TransformPoint, run as compiled): 7,500 cases in two runs, every call, its arguments, the
   stores and the result the same, 0 mismatches (one case's log differed only where the host's log took a
   random word for a stack address). */
Renderer *Renderer::bindCamera(Camera *camera, const Matrix4 *cameraToWorld)
{
  Matrix4 *view;
  Matrix4 *projection;
  float position[3];
  float origin[3];

  if (camera == NULL)
    return (Renderer *)this;
  view = &field_24[0];
  if (cameraToWorld == NULL)
    swv::matrix4Assign(view, camera->worldMatrix());
  else
    swv::matrix4Assign(view, cameraToWorld);
  origin[0] = 0;
  origin[1] = 0;
  origin[2] = 0;
  swv::matrix4TransformPoint((Vec3 *)position, view, (const Vec3 *)origin);
  field_ad8 = position[0];
  field_adc = position[1];
  field_ae0 = position[2];
  if (swv::matrix4Invert(view) == 0)
    swv::throwError(-1000);
  field_108 = camera->scope;
  field_104 = 0;
  if (camera->projectionType == 0x31 || camera->projectionType == 0x32)
    field_104 = ((camera->far) == (camera->near));
  projection = &field_24[2];
  if (field_104 == 0)
    swv::matrix4Assign(projection, camera->updatedProjectionMatrix());
  swv::matrix4Assign(&field_24[1], projection);
  return (Renderer *)swv::matrix4PostMultiply(&field_24[1], view);
}

/* ==== 0x01021D50  (file offset 0x21D50)  swvRenderer_BindLights ====================================== */
/* GUESS: name. The renderer's (0x01002398) vtable +0x1c, the lights bound for a draw (JSR-184 1.1,
   Graphics3D.render(World) takes the World's lights; swvRenderer_RenderWorld passes the World's light
   list, swvWorld_Lights, and no matrices). The renderer's light list (+0x98c, an engine dynamic array of
   0x90-byte entries: items +0x990, count +0x994) has its entries zeroed (thunk_swv_memset, when there are
   any), its count set to 0 (swvArray_SetCount) and its capacity to count (swvArray_SetCapacity). Then for
   each non-NULL light of lights[0 .. count - 1] its model-view matrix is made on the stack: the view
   (+0x24) copied (swv_Matrix4Copy) and post-multiplied (swv_Matrix4PostMultiply) by transforms[index]
   (0x44-byte matrices) when given, else by the light's own (swvNode_WorldMatrix, GUESS: its node-to-world
   matrix); an entry is added (the count one more, swvArray_SetCount) and set from the light and that
   matrix (swvLightEntry_Set, GUESS: the light in eye space), and taken off again when that gives 0 (GUESS:
   a light that adds nothing). Returns nothing: the binary's r0 is a leftover. swvArray_SetCapacity takes
   two arguments (Ghidra had given it two more). Evidence: 0x01021d50 - 0x01021e54 (`ldr r0, [r0, #0x994]`
   / `ble` / `add r2, r0, r0, lsl #3` / `lsl r2, r2, #4` / `bl 0x01039df0`, `add r0, r5, #0x98c` / `mov r1,
   #0` / `bl 0x01023184`, `mov r1, sl` / `bl 0x0101d554`, `ldr r0, [sp, #0x54]` / `ldr r7, [r0, r4, lsl
   #2]`, `bl 0x010296e8`, `cmp fp, #0` / `add r0, r4, r4, lsl #4` / `bl 0x010275fc`, `bl 0x0100f950`, `add
   r1, r6, #1` / `bl 0x01023184`, `bl 0x01012908` / `moveq r1, r6` / `bleq 0x01023184`). Verified against
   the binary under emulation (unicorn, every callee stubbed): 6,000 cases in two runs, every call, its
   arguments and the stores the same, 0 mismatches. */
void Renderer::bindLights(int32 count, Light **lights, const uint8 *transforms)
{
  Array *list = &field_98c;
  Light *light;
  Matrix4 modelView;
  int32 index;
  int32 used;

  if (field_98c.count > 0)
    memset(field_98c.items, 0, (uint32)(field_98c.count * 0x90));
  list->setCount(0);
  list->setCapacity(count);
  for (index = 0; index < count; index++) {
    light = lights[index];
    if (light != NULL) {
      swv::matrix4Copy(&modelView, &field_24[0]);
      if (transforms != NULL)
        swv::matrix4PostMultiply(&modelView, (const Matrix4 *)(transforms + index * 0x44));
      else
        swv::matrix4PostMultiply(&modelView, light->worldMatrix());
      used = field_98c.count;
      list->setCount(used + 1);
      if (((RendererLight *)(field_98c.items + used * 0x90))->set(light, &modelView) == 0)
        list->setCount(used);
    }
  }
}

/* ==== 0x010222A8  (file offset 0x222A8)  swvRenderer_MakeClipVertex ================================== */
/* GUESS: name. Makes the clip vertex clip (0x44 bytes; swv_types.h, the renderer's clipping) of the
   renderer vertex vertex (one of the three 0x5c-byte vertices at the renderer's +0x9c4): the transformed
   position x, y, z (the three words at vertex +0x38, a pointer swvVertexStage_Vertex sets) and w (vertex
   +0x40) into +0x00 .. +0x0c; the red, green and blue (vertex +0x00 .. +0x08, 8.8, swv_ColourFromRGB) << 8
   into +0x14 .. +0x1c (16.16, as the raster vertex); the alpha and fog bytes (vertex +0x48, +0x49) into
   +0x20, +0x21; count (a byte) into +0x22 and count texture coordinate sets of four words each from
   texCoords into +0x24 on, the last first (count is the renderer's +0x358, the texture units: two fit).
   +0x10 is left for swvRenderer_ClipTriangle. Its only caller, swvRenderer_DrawSubmesh, makes the three of
   a triangle that needs clipping (into the renderer's clip vertex array, +0x10c, sized to 3), then calls
   swvRenderer_ClipTriangle; a triangle that needs none gets the same done inline into the raster vertices.
   Evidence: 0x010222a8 - 0x0102233c (`ldr r2, [r1, #0x38]` / three `ldr` / `str`, `ldr r2, [r1, #0x40]` /
   `str r2, [r0, #0xc]`, three `lsl r2, r2, #8` / `str` to +0x14 .. +0x1c, `ldrb` / `strb` +0x48, +0x49 to
   +0x20, +0x21, `strb r3, [r0, #0x22]`, `pople`, `ldm r1, {r1, r2, r3, ip}` / `stm r4, ...` with `bgt`
   back). */
void Renderer::makeClipVertex(ClipVertex *clip, const uint8 *vertex, const int32 *texCoords, int32 count)
{
  const int32 *position = *(const int32 * const *)(vertex + 0x38);
  int32 *set;
  const int32 *from;

  clip->x = position[0];
  clip->field_04 = position[1];
  clip->field_08 = position[2];
  clip->field_0c = *(const int32 *)(vertex + 0x40);
  clip->red = *(const int32 *)(vertex + 0x00) << 8;
  clip->field_18 = *(const int32 *)(vertex + 0x04) << 8;
  clip->field_1c = *(const int32 *)(vertex + 0x08) << 8;
  clip->alpha = vertex[0x48];
  clip->fogBytes = vertex[0x49];
  clip->textureCoordinateSets = (uint8)count;
  while (count > 0) {
    count--;
    set = (int32 *)((uint8 *)clip + 0x24) + count * 4;
    from = texCoords + count * 4;
    set[0] = from[0];
    set[1] = from[1];
    set[2] = from[2];
    set[3] = from[3];
  }
}

/* ==== 0x01023C60  (file offset 0x23C60)  swvRenderer_SetViewport ===================================== */
/* A routine Ghidra has no function for (ghidra_scripts/CreateHandWrittenFunctions.java creates it),
   reached only through slot +0x10 of the renderer's engine vtable, 0x01002398; written from its
   disassembly (0x01023c60 - 0x01023c84). GUESS: name. The renderer's SetViewport (renderer, x, y, width,
   height; the height is the fifth argument, on the stack), called by swvGraphics3D_SetViewportValue with
   the viewport cut to the clipped target (the Graphics3D's +0x58 .. +0x64): stores width << 19 at +0xf0
   and height << 19 at +0xf4 (the code's lsl 4, asr 1, lsl 16 is the same value: the sign the asr copies in
   is shifted out again). x and y are not read. swvRenderer_WindowVertex and swvRenderer_RasterVertex make
   window coordinates with them: (the coordinate + 1.0), 16.16 and clamped to -128 .. 128, times +0xf0
   (+0xf4), the high word, is the coordinate * width / 2 in 28.4, plus the Graphics3D's +0x58 (+0x5c) * 16;
   y is flipped. Evidence: `ldr r1, [sp]`, `lsl r2, r3, #4` / `asr r2, r2, #1` / `lsl r2, r2, #0x10` / `str
   r2, [r0, #0xf0]!`, the same for r1 / `str r1, [r0, #4]`. */
void Renderer::setViewport(int32 x, int32 y, int32 width, int32 height)
{
  field_f0 = (int32)((uint32)width << 19);
  field_f4 = (int32)((uint32)height << 19);
}

/* ==== 0x01024058  (file offset 0x24058)  swvRenderer_BindGraphics3D ================================== */
/* GUESS: name. Slot +0x08 of the renderer's engine vtable (0x01002398): binds the renderer to the
   Graphics3D (called by swvGraphics3D_SetTargetHintsValue with the Graphics3D's renderer, +0xa8, and the
   Graphics3D): renderer +4 = the Graphics3D; the renderer's depth buffer array (+0x9ac; items +0x9b0,
   count +0x9b4) resized by swvArray_SetCount to the clipped target's width * height (+0x3c * +0x40), or to
   0 when the Graphics3D has a depth buffer of its own (+0x90; GUESS); then the raster (+8) set up by
   swvRaster_SetTarget with the clipped target's first pixel (+0x44), its width and height, the row stride
   (+0x1c), the depth buffer swvRenderer_DepthBuffer picks (the Graphics3D's +0x90, else the renderer's own
   when not empty, else NULL) and the depth buffer flag (+0x9c); its alpha buffer by
   swvRaster_SetAlphaTarget (the Graphics3D's +0x8c plane, +0x88 stride); and last the depth buffer flag
   again by swvRaster_SetDepthBufferEnabled, a tail jump (Ghidra had pasted it in as a store). The
   Graphics3D is read again from renderer +4 after each call, as the code does. Evidence: 0x01024058 -
   0x010240f8 (`str r1, [r0, #4]`, `mul r1, r6, r5` / `bl 0x01023184`, `ldr r3, [r0, #0x9c]` / `bl
   0x01035388`, `ldr r1, [r0, #0x1c]!` / `ldr ip, [r0, #0x28]` / `stm sp, {r1, r2, r3}` / `bl 0x01024280`,
   `ldr r2, [r0, #0x88]!` / `ldr r1, [r0, #4]` / `bl 0x01024274`, `ldr r1, [r0, #0x9c]` / `b 0x01021aac`).
   */
void Renderer::bindGraphics3D(Graphics3D *graphics)
{
  int32 width;
  int32 height;
  int32 depthBufferFlag;
  uint16 *depthBuffer;

  graphics3D = graphics;
  width = graphics->targetWidth;
  height = graphics->targetHeight;
  if (graphics->field_90 == 0)
    field_9ac.setCount(height * width);
  else
    field_9ac.setCount(0);
  depthBufferFlag = graphics3D->field_9c;
  depthBuffer = this->depthBuffer();
  graphics = graphics3D;
  raster->setTarget(graphics->targetPixels, width, height, graphics->targetPitch, depthBuffer, depthBufferFlag);
  graphics = graphics3D;
  raster->setAlphaTarget(graphics->field_8c, graphics->field_88);
  graphics = graphics3D;
  raster->setDepthBufferEnabled(graphics->field_9c);
}

/* ==== 0x010255DC  (file offset 0x255DC)  swvRenderer_PrepareVertices ================================= */
/* GUESS: name. Readies the current VertexBuffer's (renderer +0x36c) positions for a node's draw, the
   node's world matrix given (its scale, the third argument, is passed by both callers and not read). The
   projection times view (+0x68) is copied (swv_Matrix4Copy) and post-multiplied by the world matrix
   (swv_Matrix4PostMultiply); the first draw stage (+0x408) takes the positions (the VertexBuffer's +0x24,
   read first) with it, their scale (+0x44) and bias (+0x38; JSR-184 1.1, VertexBuffer.setPositions) and a
   flag on the stack (swvVertexStage_SetClipTransform). A flag left 0 sets +0x33c and +0x338 to 1 (nothing
   drawn). Otherwise swvVertexStage_TransformAll runs on the stage, the outcode array (+0x96c, an engine
   dynamic array, bytes +0x970) is sized to the vertex count (+0x1c, swvArray_SetCount), and +0x338 /
   +0x33c start at 0xff / 0. Each vertex's clip coordinates and w (swvVertexStage_Vertex) give its outcode:
   1 / 2 x above w / below -w, 4 / 8 the same for y, 0x10 / 0x20 for z (Cohen and Sutherland's outcodes, W.
   M. Newman and R. F. Sproull, Principles of Interactive Computer Graphics, 1973, in clip coordinates);
   +0x33c gathers them (or), +0x338 keeps what all share (and: the submesh is outside one plane, culled,
   when it is not 0). For a submesh not culled the model-view (the view, +0x24, times the world matrix, on
   the stack) is kept at +0x37c, +0x404 cleared, and the second stage (+0x51c) takes the positions with it
   (swvVertexStage_SetEyeTransform, GUESS: for the lighting). Returns nothing: the binary's r0 is a
   leftover (1, 0xff, +0x338's value or swvVertexStage_SetEyeTransform's). Evidence: 0x010255dc -
   0x010257a4 (`ldr sb, [r0, #0x24]`, `str r0, [sp, #0x90]`, `add r1, r5, #0x68` / `bl 0x010296e8` / `bl
   0x010275fc`, `add r2, r0, #0x38` / `ldr r0, [r0, #0x44]` / `stm sp, {r2, r3}` / `add r0, r5, #0x408` /
   `bl 0x010127fc`, `moveq r0, #1` / `streq r0, [r5, #0x33c]` / `streq r0, [r5, #0x338]`, `bl 0x010254f0`,
   `ldr r7, [r0, #0x1c]` / `add r0, r5, #0x96c` / `bl 0x01023184`, `mov r0, #0xff`, `bl 0x01010e84`, the
   six compares 0x010256c8 - 0x0102570c, `strb r4, [r0, r6]!`, `orr` / `and`, `add r1, r5, #0x24` / `bl
   0x010296e8` / `bl 0x010275fc`, `add r0, r5, #0x37c` / `bl 0x01027acc`, `str r0, [r5, #0x404]`, `add r0,
   r0, #0x51c` / `bl 0x010125e4`). Verified against the binary under emulation (unicorn, every callee
   stubbed but swvVertexStage_Vertex, run as compiled): 6,000 cases in two runs (one with no visible
   vertices), every call, its arguments and the stores the same, 0 mismatches (two cases' logs differed
   only where the emulator's log took a word holding outcode bytes for an address). */
void Renderer::prepareVertices(const Matrix4 *world, float scale)
{
  const VertexArray *positions = (VertexArray *)(*(const uint8 **)(field_36c + 0x24));
  VertexStage *stage = &field_408[0];
  Matrix4 clip;
  Matrix4 modelView;
  uint32 visible = 0;
  int32 *vertex;
  int32 w;
  int32 count;
  int32 index;
  uint32 code;

  swv::matrix4Copy(&clip, &field_24[1]);
  swv::matrix4PostMultiply(&clip, world);
  stage->setClipTransform(positions, &clip, *(float *)(field_36c + 0x44), (const float *)(field_36c + 0x38), &visible);
  if (visible == 0) {
    field_33c = 1;
    field_338 = 1;
    return;
  }
  stage->transformAll();
  count = *(int32 *)(field_36c + 0x1c);
  field_96c.setCount(count);
  field_338 = 0xff;
  field_33c = 0;
  for (index = 0; index < count; index++) {
    code = 0;
    stage->vertex(index, &vertex, &w);
    if (vertex[2] > w)
      code = 0x10;
    if (vertex[2] < -w)
      code |= 0x20;
    if (vertex[0] > w)
      code |= 1;
    if (vertex[0] < -w)
      code |= 2;
    if (vertex[1] > w)
      code |= 4;
    if (vertex[1] < -w)
      code |= 8;
    (field_96c.items)[index] = (uint8)code;
    field_33c |= code;
    field_338 &= code;
  }
  if (field_338 != 0)
    return;
  swv::matrix4Copy(&modelView, &field_24[0]);
  swv::matrix4PostMultiply(&modelView, world);
  swv::matrix4Assign(&field_37c[0], &modelView);
  field_404 = 0;
  ((VertexStage *)(&field_408[1]))->setEyeTransform(positions, &modelView, *(float *)(field_36c + 0x44), (const float *)(field_36c + 0x38));
}

/* ==== 0x010266B0  (file offset 0x266B0)  swvRenderer_SetTargetPixels ================================= */
/* A routine Ghidra has no function for (ghidra_scripts/CreateHandWrittenFunctions.java creates it), the
   renderer's engine vtable (0x01002398) slot +0xc (its self-relative entry 0x24318), called only by
   swvGraphics3D_SetTargetPixelsValue; written from its disassembly (0x010266b0 - 0x010266bc). GUESS: name.
   Hands the raster (+8) the bound Graphics3D's (+4) clipped target's first pixel (+0x44) as its colour
   buffer (swvRaster_SetPixels, a tail jump). graphics (r1, the Graphics3D the caller passes) is not read:
   r1 is loaded again from +4. The Graphics3D's +0x44 (the clipped target's first pixel) is not made again
   here (swvGraphics3D_SetClip, the clip, makes it from +0x20), so the raster gets the address made from
   the previous pixels until the clip is set again (GUESS: an engine quirk, or its callers always set the
   clip after). Ghidra's listing had given it four parameters. Evidence: `ldr r1, [r0, #4]` / `ldr r1, [r1,
   #0x44]` / `ldr r0, [r0, #8]` / `b 0x01026540`. */
void Renderer::setTargetPixels(uint8 *graphics)
{
  raster->setPixels(graphics3D->targetPixels);
}

/* ==== 0x01028D2C  (file offset 0x28D2C)  swvRenderer_Construct ======================================= */
/* GUESS: name. The renderer's constructor (swv_types.h, the renderer: GUESS JSR-184 Graphics3D's software
   implementation; 2788 bytes, swvRenderer_New; destructor swvRenderer_Destroy), its stores in the binary's
   order: the vtable 0x01002398 at +0, +4 / +8 0; its arrays inline, each given the base array table
   0x01001EAC and then its own (+0x10 the render list 0x01002650, +0x10c the clip vertex array 0x01002518,
   +0x96c a byte array 0x01001FAC, +0x97c a Vec3 array 0x010024DC, +0x98c the light list 0x010025C0, +0x9ac
   the halfword depth buffer array 0x01001FC0), their items, counts and capacities 0; +0x64, +0xa8, +0xec,
   +0x3bc and +0x400 0x20, +0xf0, +0xf4 and +0xfc 0x10000, +0x108 -1, +0x34c 1 and the other words it sets
   0; the five vertex stages (swvVertexStage_Construct: +0x408, +0x51c, +0x630, and the two from +0x744 by
   swv_vec_ctor, 0x114 bytes each), the colour +0x99c (swv_ColourFromRGB 0), the three renderer vertices
   from +0x9c4 (swv_vec_ctor with swvRendererVertex_Construct, 0x5c bytes each), +0xad8 .. +0xae0 0, +0xc
   1.0 (the alpha factor), +0x35c / +0x360 and +0x364 / +0x368 0 (a loop of two). Returns the renderer.
   Evidence: 0x01028d2c - 0x01028f28 (`add r0, pc, r0` = 0x01002398 / `stm r4, {r0, r5}`, `add r6, pc, r6`
   = 0x01001eac, the literals 0x01028f34 .. 0x01028f50, three `bl 0x01028bb0`, `bl 0x01000388` with r2
   0x114 and 0x5c, `bl 0x010221a0`, `mov r0, #0x3f800000` / `str r0, [r4, #0xc]`, the loop 0x01028f0c -
   0x01028f20, `mov r0, r4`). Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases, the same. */
Renderer::Renderer()
{
  int32 i;

  graphics3D = 0;
  raster = 0;
  field_10.items = 0;
  field_10.count = 0;
  field_24[0].flags = 0x20;
  field_10.capacity = 0;
  field_24[1].flags = 0x20;
  field_f0 = 0x10000;
  field_24[2].flags = 0x20;
  field_f4 = 0x10000;
  field_fc = 0x10000;
  field_100 = 0;
  field_108 = 0xffffffff;
  field_104 = 0;
  field_10c.items = 0;
  field_10c.count = 0;
  field_10c.capacity = 0;
  field_338 = 0;
  field_33c = 0;
  field_344 = 0;
  field_34c = 1;
  field_348 = 0;
  field_350 = 0;
  field_354 = 0;
  field_358 = 0;
  field_36c = 0;
  field_370 = 0;
  field_374 = 0;
  field_37c[0].flags = 0x20;
  field_378 = 0;
  field_37c[1].flags = 0x20;
  field_404 = 0;
  field_96c.items = 0;
  field_96c.count = 0;
  field_96c.capacity = 0;
  field_97c.items = 0;
  field_97c.count = 0;
  field_97c.capacity = 0;
  field_98c.items = 0;
  field_98c.count = 0;
  field_98c.capacity = 0;
  swv::colourFromRGB((int32 *)((uint8 *)this + 0x99c), 0);
  field_9a8 = 0;
  field_9ac.items = 0;
  field_9ac.count = 0;
  field_9ac.capacity = 0;
  field_9bc = 0;
  field_9c0 = 0;
  field_ad8 = 0;
  field_adc = 0;
  field_ae0 = 0;
  field_0c = 1.0f;
  for (i = 0; i < 2; i++) {
    *(uint32 *)((uint8 *)this + 0x364 + i * 4) = 0;
    *(uint32 *)((uint8 *)this + 0x35c + i * 4) = 0;
  }
}

/* ==== 0x0102AD0C  (file offset 0x2AD0C)  swvRenderer_Destroy ========================================= */
/* GUESS: name. A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), slot +0x0
   of the engine vtable 0x01002398: the renderer's destructor (constructor swvRenderer_Construct;
   swv_types.h, the renderer; swvGraphics3D_Destroy deletes it). Its table stored again; the objects at +8
   (the raster) and +0x9a8 deleted (their slot +0 with 1) when set; the three renderer vertices (+0xa7c
   down to +0x9c4, 0x5c bytes) destroyed (swv_vec_dtor with swvRendererVertex_Destroy); then its arrays
   torn down inline, each ending with the root table 0x0100203C: +0x9ac (a halfword array, vtable
   0x01001FC0), the light list (+0x98c, vtable 0x010025C0: swv_vec_delete with 0x90 and
   swvRendererLight_Destroy on the items and, when the count is -1, on the new buffer), +0x97c (vtable
   0x010024DC, 12-byte elements, swvVec3_Destroy) and +0x96c (a byte array, 0x01001FAC); its five vertex
   stages destroyed (swvVertexStage_Destroy, deleting 0): the array of two at +0x744 (swv_vec_dtor from
   +0x858 down) and the three at +0x630, +0x51c and +0x408; the clip vertex array (+0x10c, vtable
   0x01002518: swv_vec_delete with 0x44 and swvClipVertex_Destroy) and the render list (+0x10, vtable
   0x01002650: helper_free on the items and the new buffer) torn down the same way; then the root table at
   +0 and, when deleting is set, the renderer freed (helper_free's second entry, 0x0102990c; a tail jump at
   0x0102af6c). Evidence: 0x0102ad0c - 0x0102af70 (`str r0, [r4]`, `ldr r0, [r4, #8]` and `ldr r0, [r4,
   #0x9a8]` each `blx r2` with r1 1, `mvn r2, #0x5b` / `bl 0x010003cc`, `str r0, [r4, #0x9ac]` / `#0x98c` /
   `#0x97c` / `#0x96c`, `mov r1, #0x90` and `mov r1, #0xc` with `bl 0x01000474`, `bl 0x010003cc` with r2
   -0x114, three `bl 0x0102ab04`, `str r0, [r4, #0x10c]` with 0x44, `str r0, [r4, #0x10]`, `str r6, [r5]`,
   `str r6, [r4]`, `cmp r8, #0` / `bne 0x0102990c`; the literals 0x0102af74 - 0x0102afa8). Verified against
   the binary under emulation (unicorn, callees stubbed): 4,000 cases with the other six, the same. */
Renderer::~Renderer()
{
  CompositingMode *object;

  object = (CompositingMode *)raster;
  if (object != NULL) {
    /* engine virtual call, slot +0x0: the object's destructor, deleting (1) */
    delete object;
  }
  object = field_9a8;
  if (object != NULL) {
    /* engine virtual call, slot +0x0: the object's destructor, deleting (1) */
    delete object;
  }
}

/* ==== 0x01035388  (file offset 0x35388)  swvRenderer_DepthBuffer ===================================== */
/* GUESS: name. The renderer's depth buffer: the bound Graphics3D's (+4) own (+0x90, the target image's
   +0x4c when the image's vtable +0x2c gives 0x18, DepthImage; GUESS) when there is one, else the
   renderer's depth buffer array's items (+0x9b0) when its count (+0x9b4) is not 0, else NULL. Callers:
   swvRenderer_BindGraphics3D (for swvRaster_SetTarget), the Background clear swvRenderer_ClearBackground
   (it sets the buffer to 0xffff), swvRenderer_ClearDepthRect and swvRenderer_CopyDepthImage. Evidence:
   0x01035388 - 0x010353b0 (`ldr r1, [r0, #4]` / `ldrne r1, [r1, #0x90]` / `cmpne r1, #0` / `movne r0, r1`
   / `bxne lr`, `ldr r1, [r0, #0x9b4]` / `ldrne r0, [r0, #0x9b0]` / `moveq r0, #0`). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same.
   */
uint16 *Renderer::depthBuffer() const
{
  const uint8 *graphics = (const uint8 *)graphics3D;
  uint16 *buffer = graphics != NULL ? *(uint16 * const *)(graphics + 0x90) : NULL;

  if (buffer == NULL)
    buffer = field_9ac.count != 0 ? (uint16 *)field_9ac.items : NULL;
  return buffer;
}

}   /* namespace swv */
