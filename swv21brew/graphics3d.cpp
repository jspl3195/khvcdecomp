/* graphics3d.cpp - Graphics3D */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01002DFC  (file offset 0x02DFC)  swvGraphics3D_AddLightValue ================================= */
/* JSR-184 1.1, Graphics3D.addLight(Light light, Transform transform), native: the light appended to the
   light array (+0xf4: items +0xf8, count +0xfc, capacity +0x100; when full its vtable +4 grows it to
   swv_GrowCapacity(count + 1, capacity)) and its count (+8) raised; the transform's matrix (+0xc), or for
   none an identity one (swv_Matrix4ConstructIdentity on the stack; the binary also sets r1 to 0x3f, which
   it does not read), appended to the transform array (+0x104: items +0x108, 0x44 bytes each, count +0x10c,
   capacity +0x110; grown the same way; swv_Matrix4Assign). Returns the index, the transform count before
   (the spec's strictly increasing index). The NULL light is refused by swvGraphics3D_AddLight. Evidence:
   0x01002dfc - 0x01002ef4 (`ldr r7, [r0, #0x10c]`, `cmp r0, r1` / `bl 0x0102df78` / `ldr r2, [r0, #4]` /
   `blx r3` twice, `str r1, [r0]` the light, `ldr r1, [r0, #4]` / `add r1, r1, #1`, `addne r5, r6, #0xc`,
   `mov r1, #0x3f` / `bl 0x01029620`, `add r0, r0, r0, lsl #4` / `bl 0x01027acc`, `mov r0, r7`). Verified
   with swvGraphics3D_BindImageValue, swvGraphics3D_SetTargetHintsValue, swvGraphics3D_ClearValue,
   swvGraphics3D_RenderNodeValue, swvGraphics3D_RenderSubmeshValue, swvGraphics3D_RenderWorldValue,
   swvGraphics3D_SetLightValue and swvGraphics3D_ResetLightsValue against the binary under emulation
   (unicorn, every callee stubbed): 8,000 cases, every call, its arguments, the stores and the result the
   same, 0 mismatches. */
int32 Graphics3D::addLight(Light *light, const uint8 *transform)
{
  int32 index;
  int32 count;
  int32 capacity;
  Graphics3DLightArray *theLights;
  Graphics3DLightTransformArray *transforms;
  const Matrix4 *source;
  Matrix4 identity;

  theLights = &lights;
  index = lightTransforms.count;
  if (theLights->count == theLights->capacity) {
    capacity = swv::growCapacity(theLights->count + 1, theLights->capacity);
    theLights->reserve(capacity, theLights->count);
  }
  count = (theLights->count)++;
  (((Light * *)theLights->items))[count] = light;
  (light->refCount)++;
  if (transform != NULL)
    source = (Matrix4 *)(transform + 0xc);
  else {
    swv::matrix4ConstructIdentity(&identity);
    source = &identity;
  }
  transforms = &lightTransforms;
  if (transforms->count == transforms->capacity) {
    capacity = swv::growCapacity(transforms->count + 1, transforms->capacity);
    transforms->reserve(capacity, transforms->count);
  }
  count = (transforms->count)++;
  swv::matrix4Assign((Matrix4 *)(transforms->items + count * 0x44), source);
  return index;
}

/* ==== 0x01005F0C  (file offset 0x05F0C)  swvGraphics3D_ResetRenderer ================================= */
/* GUESS: name. The error path of the Graphics3D native graphics's render and clear calls: when it has a
   renderer (+0xa8, not NULL), the renderer's vtable slot +4 (swvRenderer_ResetVertexStages, the renderer
   0x01002398's) given the renderer, a tail jump (0x01005f20 `bxne r1`; Ghidra took it for a jump table).
   Called by swvGraphics3D_Clear and the render forms before the error is thrown again. No result: void (r0
   is the renderer or NULL). Evidence: 0x01005f0c - 0x01005f24 (`ldr r0, [r0, #0xa8]` / `cmp r0, #0`,
   `ldrne r1, [r0]` / `ldrne r2, [r1, #4]` / `addne r1, r2, r1` / `bxne r1`, `bx lr`). Verified against the
   binary under emulation (unicorn, callees stubbed): 1,000 cases, the same. */
void Graphics3D::resetRenderer()
{
  Renderer *theRenderer = renderer;

  if (theRenderer == NULL)
    return;
  /* engine virtual call, slot +0x4, a tail jump: the theRenderer's swvRenderer_ResetVertexStages */
  theRenderer->resetVertexStages();
}

/* ==== 0x01005F88  (file offset 0x05F88)  swvGraphics3D_ClearValue ==================================== */
/* JSR-184 1.1, Graphics3D.clear(Background background), native: error -1301 (IllegalArgumentException, as
   the spec says; swv_Throw, which does not return) when the background has an image (+0x20) whose format
   (+0x40) is not the target's (RGBA, 100, when +0x84 is set, else RGB, 99); then, in an error frame (on an
   error swvGraphics3D_ResetRenderer, the renderer's vtable +4, swvRenderer_ResetVertexStages, and the
   error thrown again), the renderer's (+0xa8) vtable +0x14 (swvRenderer_ClearBackground, the Background
   clear)(renderer, background, 0); a NULL background is passed on (the defaults). Differs from 1.1: no
   -1300 (IllegalStateException) without a target. Evidence: 0x01005f88 - 0x01006018 (`ldr r0, [r0, #0x84]`
   / `moveq r0, #0x63` / `movne r0, #0x64`, `ldrne r1, [r5, #0x20]` / `ldrne r1, [r1, #0x40]` / `cmpne r1,
   r0` / `blne 0x0102f7e0`, the error frame, `ldr r2, [r1, #0x14]` / `mov r2, #0` / `blx r3`, `bl
   0x01005f0c`). Verified against the binary under emulation (see swvGraphics3D_AddLightValue). */
void Graphics3D::clear(Background *background)
{
  int32 format;
  int32 error;
  uint8 *image;
  Renderer *theRenderer;
  ErrorFrame frame;

  format = field_84 == 0 ? 99 : 100;
  image = background != NULL ? (uint8 *)background->image : NULL;
  if (image != NULL && *(int32 *)(image + 0x40) != format)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    theRenderer = renderer;
    theRenderer->clearBackground(background, 0);
    swv::tryPop();
  }
  else {
    resetRenderer();
    swv::throwError(error);
  }
}

/* ==== 0x01009638  (file offset 0x09638)  swvGraphics3D_BindWorld ===================================== */
/* GUESS: name. Makes a World's lights and active camera the Graphics3D's before render(World) draws it
   (swvGraphics3D_RenderWorldValue, JSR-184 1.1, Graphics3D.render(World): the World's own camera and
   lights are used): nothing for a NULL World (graphics returned, r0 as it came); else the World's light
   list (swvWorld_Lights) and the Graphics3D's lights reset (swvGraphics3D_ResetLightsValue); for a
   non-empty list, the light array (+0xf4, its items +0xf8) sized to it (swvArray_SetCount) and zeroed
   (thunk_swv_memset), the light transforms (+0x104, 0x44-byte matrices at +0x108) sized too; each light
   kept by reference (swv_AssignReference on the +4 parts) and its transform to the World
   (swvNode_TransformTo) made; then the World's active camera (+0x88) kept as the current camera (+0xac)
   and its transform to the World made into +0xb0 (a tail jump at 0x01009738, its result returned: the
   common ancestor, the World). Ghidra had taken the jump for an inline copy of swvNode_TransformTo.
   Evidence: 0x01009638 - 0x01009738 (`movs r7, r1` / `popeq`, `bl 0x01011a84`, `bl 0x0101d620`, `ldr r6,
   [r8, #8]` / `beq`, `add r0, r5, #0xf4` / `bl 0x01023184`, `lsl r2, r6, #2` / `bl 0x01039df0`, `add r0,
   r5, #0x104` / `bl 0x01023184`, the loop (`addne r1, r1, #4`, `addne r0, r0, #4` / `bl 0x01004848` /
   `subne r0, r0, #4` / `str`, `add r1, r4, r4, lsl #4` / `add r2, r0, r1, lsl #2` / `bl 0x010048e4`), `ldr
   r0, [r5, #0xac]` / `ldr r1, [r7, #0x88]`, `bl 0x01004848` / `str r0, [r5, #0xac]`, `add r2, r5, #0xb0` /
   `mov r1, r7` / `b 0x010048e4`). Verified against the binary under emulation (unicorn, callees stubbed):
   5,000 cases with the others of its round, the same. */
Graphics3D *Graphics3D::bindWorld(World *world)
{
  LightArray *worldLights;
  Camera *old;
  Light *light;
  Node *kept;
  int32 count;
  int32 i;

  if (world == NULL)
    return this;
  worldLights = world->lights();
  resetLights();
  count = worldLights->count;
  if (count != 0) {
    lights.setCount(count);
    memset(lights.items, 0, (uint32)(count << 2));
    lightTransforms.setCount(count);
    for (i = 0; i < count; i++) {
      old = (Camera *)((((Light * *)lights.items))[i]);
      light = (((Light * *)worldLights->items))[i];
      kept = static_cast<Node *>(swv::assignReference(old, light));
      (((Light * *)lights.items))[i] = (Light *)kept;
      ((Node *)((((Light * *)worldLights->items))[i]))->transformTo(world, (Matrix4 *)(lightTransforms.items + i * 0x44));
    }
  }
  old = camera;
  light = static_cast<Light *>(world->field_88);
  kept = static_cast<Node *>(swv::assignReference(old, light));
  kept = kept;
  camera = static_cast<Camera *>(kept);
  return (Graphics3D *)(kept->transformTo(world, &field_b0));
}

/* ==== 0x0100F530  (file offset 0x0F530)  swvGraphics3D_Property ====================================== */
/* GUESS: name. One of the Graphics3D's twelve fixed properties (JSR-184 1.1, Graphics3D.getProperties), by
   index: 0 - 3 give 0 (false), 4 and 5 give 1 (true), 6 gives 0x100, 7 - 9 give 0x400, 10 and 11 give 2,
   any other index 0. GUESS, the names: 1.1's fourteen keys less the two viewport keys it adds
   (maxViewportWidth, maxViewportHeight), in its table's order: supportAntialiasing, supportTrueColor,
   supportDithering and supportMipmapping false; supportPerspectiveCorrection and
   supportLocalCameraLighting true; maxLights 256; maxViewportDimension, maxTextureDimension and
   maxSpriteCropDimension 1024 (the engine's own limits: a viewport 1 .. 1024, swv_Graphics3D_bindTarget
   and swvGraphics3D_SetViewportValue; a texture up to 1024, swvTexture2D_SetImageValue);
   maxTransformsPerVertex and numTextureUnits 2 (the rasteriser has two texture units). kh.mod never asks,
   so nothing confirms the order. Evidence: 0x0100f530 - 0x0100f590 (`cmp r0, #0xb` / `addls pc, pc, r0,
   lsl #2`, a table of branches to the five `mov r0` / `bx lr`). Only swvGraphics3D_GetProperty calls it.
   */
int32 Graphics3D::property(uint32 index)
{
  int32 value;

  switch (index) {
  case 4:
  case 5:
    value = 1;
    break;
  case 6:
    value = 0x100;
    break;
  case 7:
  case 8:
  case 9:
    value = 0x400;
    break;
  case 10:
  case 11:
    value = 2;
    break;
  default:
    value = 0;
    break;
  }
  return value;
}

/* ==== 0x0101A2C0  (file offset 0x1A2C0)  swvGraphics3D_RenderNodeValue =============================== */
/* JSR-184 1.1, Graphics3D.render(Node node, Transform transform), native: error -1300
   (IllegalStateException, as the spec says; swv_Throw, which does not return) without a current camera
   (+0xac); error -1301 (IllegalArgumentException, as the spec says) unless the node is a Mesh (0xe),
   MorphingMesh (0xf), SkinnedMesh (0x10), Group (9), Sprite3D (0x12) or World (0x16; its second engine
   vtable, +4, slot +4); then, in an error frame (on an error swvGraphics3D_ResetRenderer, the renderer's
   vtable +4, swvRenderer_ResetVertexStages, and the error thrown again), swvGraphics3D_BindCameraAndLights
   (GUESS: the camera handed to the renderer) and the renderer's (+0xa8) vtable +0x24
   (swvRenderer_RenderNode, GUESS: render a node)(renderer, node, transform; NULL the identity). The NULL
   node is refused by swvGraphics3D_RenderNode. Evidence: 0x0101a2c0 - 0x0101a374 (`ldr r0, [r0, #0xac]` /
   `bleq 0x0102f7e0`, `add r0, r6, #4` / `ldr r2, [r1, #4]` / `blx r1`, the `cmp` / `cmpne` chain, the
   error frame, `bl 0x010242a4`, `ldr r2, [r1, #0x24]` / `blx r3`, `bl 0x01005f0c`). Verified against the
   binary under emulation (see swvGraphics3D_AddLightValue). */
void Graphics3D::renderNode(Node *node, uint8 *transform)
{
  int32 type;
  int32 error;
  Renderer *theRenderer;
  ErrorFrame frame;

  if (camera == 0)
    swv::throwError(SWVE_ILLEGAL_STATE);
  type = node->getType();
  if (type != SWVT_MESH && type != SWVT_MORPHINGMESH && type != SWVT_SKINNEDMESH && type != SWVT_GROUP && type != SWVT_SPRITE3D && type != SWVT_WORLD)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    bindCameraAndLights();
    theRenderer = renderer;
    theRenderer->renderNode(node, transform);
    swv::tryPop();
  }
  else {
    resetRenderer();
    swv::throwError(error);
  }
}

/* ==== 0x0101A478  (file offset 0x1A478)  swvGraphics3D_RenderSubmeshValue ============================ */
/* JSR-184 1.1, Graphics3D.render(VertexBuffer vertices, IndexBuffer triangles, Appearance appearance,
   Transform transform, int scope), native: error -1300 (IllegalStateException, as the spec says;
   swv_Throw, which does not return) without a current camera (+0xac); then, in an error frame (on an error
   swvGraphics3D_ResetRenderer, the renderer's vtable +4, swvRenderer_ResetVertexStages, and the error
   thrown again), swvGraphics3D_BindCameraAndLights (GUESS: the camera handed to the renderer) and the
   renderer's (+0xa8) vtable +0x20 (swvRenderer_RenderSubmesh, GUESS: render a submesh)(renderer, the five
   arguments; transform NULL the identity). The NULL checks are swvGraphics3D_RenderSubmesh's. Evidence:
   0x0101a478 - 0x0101a50c (`ldr r7, [sp, #0xb4]` / `ldr r6, [sp, #0xb0]`, `ldr r0, [r0, #0xac]` / `bleq
   0x0102f7e0`, the error frame, `bl 0x010242a4`, `stm sp, {r6, r7}` / `ldr r2, [r1, #0x20]` / `blx ip`,
   `bl 0x01005f0c`). Verified against the binary under emulation (see swvGraphics3D_AddLightValue). */
void Graphics3D::renderSubmesh(VertexBuffer *vertices, IndexBuffer *triangles, Appearance *appearance, uint8 *transform, int32 scope)
{
  int32 error;
  Renderer *theRenderer;
  ErrorFrame frame;

  if (camera == 0)
    swv::throwError(SWVE_ILLEGAL_STATE);
  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    bindCameraAndLights();
    theRenderer = renderer;
    theRenderer->renderSubmesh(vertices, triangles, appearance, transform, scope);
    swv::tryPop();
  }
  else {
    resetRenderer();
    swv::throwError(error);
  }
}

/* ==== 0x0101D17C  (file offset 0x1D17C)  swvGraphics3D_RenderWorldValue ============================== */
/* JSR-184 1.1, Graphics3D.render(World world), native: error -1300 (IllegalStateException, as the spec
   says; swv_Throw, which does not return) when the World has no active camera (+0x88) or the camera is not
   in it (swvNode_HasAncestor not 1); then, in an error frame (on an error swvGraphics3D_ResetRenderer,
   the renderer's vtable +4, swvRenderer_ResetVertexStages, and the error thrown again),
   swvGraphics3D_BindWorld (GUESS: the World's camera and lights made the Graphics3D's, the spec's
   setCamera / resetLights / addLight) and the renderer's (+0xa8) vtable +0x28 (swvRenderer_RenderWorld,
   GUESS: render a World)(renderer, world). Evidence: 0x0101d17c - 0x0101d214 (`ldr r0, [r1, #0x88]` /
   `bleq 0x0102f7e0`, `bl 0x01013ac8` / `cmp r0, #1` / `blne`, the error frame, `bl 0x01009638`, `ldr r2,
   [r1, #0x28]` / `blx r2`, `bl 0x01005f0c`). Verified against the binary under emulation (see
   swvGraphics3D_AddLightValue). */
void Graphics3D::renderWorld(World *world)
{
  int32 error;
  Renderer *theRenderer;
  ErrorFrame frame;

  if (world->field_88 == NULL)
    swv::throwError(SWVE_ILLEGAL_STATE);
  if (world->field_88->hasAncestor(world) != 1)
    swv::throwError(SWVE_ILLEGAL_STATE);
  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    bindWorld(world);
    theRenderer = renderer;
    theRenderer->renderWorld(world);
    swv::tryPop();
  }
  else {
    resetRenderer();
    swv::throwError(error);
  }
}

/* ==== 0x0101D620  (file offset 0x1D620)  swvGraphics3D_ResetLightsValue ============================== */
/* JSR-184 1.1, Graphics3D.resetLights, native: each light in the light array (+0xf4: items +0xf8, count
   +0xfc) released (swv_NativeRelease; NULL slots passed over), then the light and transform arrays (+0xf4,
   +0x104) emptied (swvArray_SetCount with 0, the second a tail jump; Ghidra had pasted that one's code).
   Also called by swvGraphics3D_BindWorld (render(World)'s lights). Evidence: 0x0101d620 - 0x0101d670 (`ldr
   r6, [r0, #0xfc]`, `addne r0, r0, #4` / `blne 0x01019f28`, `add r0, r5, #0xf4` / `bl 0x01023184`, `add
   r0, r5, #0x104` / `b 0x01023184`). Verified against the binary under emulation (see
   swvGraphics3D_AddLightValue). */
void Graphics3D::resetLights()
{
  int32 index;
  int32 count;
  uint8 *light;

  count = lights.count;
  for (index = 0; index < count; index++) {
    light = (uint8 *)((((Light * *)lights.items))[index]);
    if (light != NULL)
      swv_NativeRelease((RootInterface *)(light + 4));
  }
  lights.setCount(0);
  lightTransforms.setCount(0);
}

/* ==== 0x0101D864  (file offset 0x1D864)  swvGraphics3D_BindTargetDefaults ============================ */
/* GUESS: name. The end of a bindTarget (JSR-184 1.1, Graphics3D.bindTarget(Object target): the same as
   bindTarget(target, true, 0), the viewport the target's clipping rectangle): the depth buffer on and no
   hints (swvGraphics3D_SetTargetHintsValue with 1 and 0, which binds the renderer again), then the
   viewport (swvGraphics3D_SetViewportValue) at the clip's x and y (+0x24 / +0x28, set by
   swvGraphics3D_SetClip) with its width and height (+0x2c / +0x30) clamped to 1 .. 1024 (the spec throws
   IllegalArgumentException above maxViewportWidth / maxViewportHeight instead). Its callers are
   swv_Graphics3D_bindTarget (a tail jump) and swvGraphics3D_BindImageValue. Returns nothing. Evidence:
   0x0101d864 - 0x0101d8c4 (`ldr r5, [r0, #0x2c]` / `ldr r6, [r0, #0x30]`, `cmp r5, #0x400` / `movgt r5,
   #0x400` / `cmp r5, #1` / `movlt r5, #1` and the same for r6, `mov r2, #0` / `mov r1, #1` / `bl
   0x01021a78`, `ldr r1, [r4, #0x24]` / `ldr r2, [r4, #0x28]` / `str r6, [sp]` / `mov r3, r5` / `bl
   0x01023bc8`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases,
   the same. */
void Graphics3D::bindTargetDefaults()
{
  int32 width = field_2c;
  int32 height = field_30;

  if (width > 0x400)
    width = 0x400;
  else if (width < 1)
    width = 1;
  if (height > 0x400)
    height = 0x400;
  else if (height < 1)
    height = 1;
  setTargetHints(1, 0);
  setViewport(field_24, field_28, width, height);
}

/* ==== 0x01020290  (file offset 0x20290)  swvGraphics3D_BindBitmapValue =============================== */
/* GUESS: name. The native of swvGraphics3D_BindBitmap (slot 7): swv_Graphics3D_bindTarget with the
   viewport the whole bitmap (0, 0, width, height). Evidence: 0x01020290 - 0x010202e0 (the stack arguments
   0, 0, width, height, pixels, then `bl 0x010202e4`). Verified against the binary under emulation (see
   swvGraphics3D_SetCameraValue). */
void Graphics3D::bindBitmap(int32 width, int32 height, int32 pitch, void *pixels)
{
  swv_Graphics3D_bindTarget(this, width, height, pitch, pixels, 0, 0, width, height);
}

/* ==== 0x0102035C  (file offset 0x2035C)  swvGraphics3D_BindImageValue ================================ */
/* JSR-184 1.1, Graphics3D.bindTarget(Object target) for an Image2D, native (its BREW-facing caller
   swvGraphics3D_BindImage): for a non-NULL image, error -1301 (IllegalArgumentException; swv_Throw, which
   does not return) unless it is mutable (+0x44) and stored as RGB (99) or RGBA (100;
   swvImage2D_StorageFormat); then the target's rectangle (+0x0c, an SwvRect: 0, 0, the width and height,
   the image's engine vtable +0x24 / +0x28, built on the stack and copied), +0x84 1 for RGBA, +0x1c the
   colour stride (swvImage2D_ColourStride), +0x20 the pixels (swvImage2D_Pixels), +0x88 the alpha stride
   (swvImage2D_AlphaStride), +0x8c the alpha plane (swvImage2D_AlphaPlane), +0x90 0, or for a DepthImage
   (its vtable +0x2c gives 0x18) the image's +0x4c, the image's +0x60 then cleared; then
   swvGraphics3D_SetClip(0, 0, width, height; GUESS: the clip) and swvGraphics3D_BindTargetDefaults (GUESS:
   the viewport, the renderer bound again). Returns nothing (the binary's `pop {r0, r1, r2, r3, ...}` only
   frees its stack; Ghidra had read a 64-bit result in it). Differs from 1.1: a NULL image is passed over
   without an error (the spec: NullPointerException, -1302; swvGraphics3D_BindImage does not check it
   either); LUMINANCE and LUMINANCE_ALPHA images pass, being stored as RGB / RGBA (the spec refuses any
   format but RGB and RGBA); no -1300 (IllegalStateException) for a target already bound, nor -1301 for an
   image above the largest viewport. Evidence: 0x0102035c - 0x01020478 (`movs r5, r1` / `beq`, `bl
   0x0100f6f8`, `ldr r0, [r5, #0x44]`, `cmp r6, #0x63` / `cmpne r6, #0x64`, the two `blx` at +0x24 / +0x28,
   `stm r0, {r2, r3, r7, ip}` at +0xc, `str r0, [r4, #0x84]`, the four image calls, `cmp r0, #0x18` /
   `ldreq r0, [r5, #0x4c]` / `streq r8, [r5, #0x60]`, `bl 0x01020b64`, `bl 0x0101d864`). Verified against
   the binary under emulation (see swvGraphics3D_AddLightValue). */
void Graphics3D::bindImage(Image2D *image)
{
  int32 format;
  int32 width;
  int32 height;
  SwvRect rect;

  if (image == NULL)
    return;
  format = image->storageFormat();
  if (image->isMutable == 0 || (format != 99 && format != 100))
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  width = image->getWidth();
  height = image->getHeight();
  rect.x = 0;
  rect.y = 0;
  rect.width = width;
  rect.height = height;
  field_0c = rect;
  field_84 = format == 100;
  targetPitch = image->colourStride();
  field_20 = (uint16 *)(image->pixels());
  field_88 = image->alphaStride();
  field_8c = image->alphaPlane();
  field_90 = 0;
  if (image->imageType() == 0x18) {
    field_90 = (int32)static_cast<DepthImage *>(image)->field_48.items;
    static_cast<DepthImage *>(image)->field_60 = 0;
  }
  setClip(0, 0, field_0c.width, field_0c.height);
  bindTargetDefaults();
}

/* ==== 0x01020480  (file offset 0x20480)  swvGraphics3D_SetCameraValue ================================ */
/* JSR-184 1.1, Graphics3D.setCamera, native: the camera (+0xac, NULL allowed) kept by reference on the +4
   parts through swv_AssignReference (the new one's count taken, the old one released); then for no
   transform the camera-to-world matrix (+0xb0) set to identity (swv_Matrix4SetIdentity, a tail jump), else
   error -1000 (ArithmeticException, as the spec says; swv_Throw, which does not return) for a transform
   that cannot be inverted (swvTransform_IsInvertible) and its matrix copied there (swv_Matrix4Assign).
   Ghidra had pasted swv_Matrix4SetIdentity's code here and given swv_AssignReference three more arguments.
   Evidence: 0x01020480 - 0x010204e4 (`addne r1, r1, #4`, `ldr r0, [r0, #0xac]` / `addne r0, r0, #4`, `bl
   0x01004848`, `subne r0, r0, #4` / `str r0, [r4, #0xac]!`, `add r4, r4, #4`, `cmp r5, #0` / `beq
   0x01012568`, `bl 0x0102da44` / `bleq 0x0102f7e0`, `add r1, r5, #0xc` / `bl 0x01027acc`). Verified with
   the twelve Graphics3D slots and swvGraphics3D_BindBitmapValue against the binary under emulation
   (unicorn, every callee stubbed but swv_fcmp_b and swv_fcmp_c, error frames entered and failed): 10,000
   cases, every call, its arguments, the stores and the result the same, 0 mismatches. */
void Graphics3D::setCamera(Camera *camera, Transform *transform)
{
  Camera *old = this->camera;
  Camera *kept;

  kept = static_cast<Camera *>(swv::assignReference(old, camera));
  this->camera = kept;
  if (transform == NULL)
    swv::matrix4SetIdentity(&field_b0);
  else {
    if (transform->isInvertible() == 0)
      swv::throwError(SWVE_ARITHMETIC);
    swv::matrix4Assign(&field_b0, &transform->matrix);
  }
}

/* ==== 0x01020B64  (file offset 0x20B64)  swvGraphics3D_SetClip ======================================= */
/* GUESS: name. Sets a Graphics3D's clip, the target clipping rectangle (JSR-184 1.1,
   Graphics3D.bindTarget: the viewport defaults to the target's clipping rectangle): x, y, width and height
   at +0x24 .. +0x30 (through the stack slots it pushed), +0x7c set to 1 (the viewport to be clipped again,
   swvGraphics3D_ClipViewport), the target's rectangle (+0x0c .. +0x18) copied to +0x34 .. +0x40 and cut to
   the clip (swv_RectIntersect); +0x44 the address of its first pixel (the pixels +0x20 + y * the row
   stride +0x1c + x * 2: RGB565), 0 when the cut rectangle is empty. Callers: swv_Graphics3D_bindTarget
   (its viewport arguments) and swvGraphics3D_BindImageValue (the whole image). Returns nothing: the
   binary's r0 is a leftover (x, popped from the slot it was stored in). Evidence: 0x01020b64 - 0x01020bc8
   (`push {r0, r1, r2, r3, r4, lr}`, `ldr r0, [sp, #0x18]` / `stm sp, {r1, r2, r3}`, `stm lr, {r1, r2, r3,
   ip}` at +0x24, `mov r0, #1` / `str r0, [r4, #0x7c]`, the `ldm` / `stm` from +0xc to +0x34, `bl
   0x01013440`, `mlane r2, r1, r3, r2` / `addne r0, r2, r0, lsl #1` / `str r0, [r4, #0x44]`). Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void Graphics3D::setClip(int32 x, int32 y, int32 width, int32 height)
{
  int32 *clip = &field_24;
  int32 *target = &field_34;
  int32 first = 0;
  int32 k;

  clip[0] = x;
  clip[1] = y;
  clip[2] = width;
  clip[3] = height;
  field_7c = 1;
  for (k = 0; k < 4; k++)
    target[k] = ((const int32 *)&field_0c)[k];
  if (swv::rectIntersect((SwvRect *)target, (const SwvRect *)clip) != 0)
    first = target[1] * targetPitch + (int32)field_20 + target[0] * 2;
  targetPixels = (uint16 *)first;
}

/* ==== 0x01021A78  (file offset 0x21A78)  swvGraphics3D_SetTargetHintsValue =========================== */
/* GUESS: name. JSR-184 1.1, the bindTarget(Object target, boolean depthBuffer, int hints) flags, native
   (its BREW-facing caller swvGraphics3D_SetTargetHints, and swvGraphics3D_BindTargetDefaults with 1 and
   0): +0x9c the depth buffer flag, +0xa0 the ANTIALIAS hint (2) and +0xa4 the DITHER hint (4), each 0 or 1
   (TRUE_COLOR and OVERWRITE not kept); then the renderer (+0xa8) bound to the Graphics3D again (its vtable
   +8, swvRenderer_BindGraphics3D, a tail jump). Ghidra had read three phantom arguments in
   swvGraphics3D_BindTargetDefaults's call. Evidence: 0x01021a78 - 0x01021aa8 (`str r1, [r0, #0x9c]`, `and
   r1, r3, r2, asr #1` / `str r1, [r0, #0xa0]`, `and r1, r3, r2, asr #2` / `str r1, [r0, #0xa4]`, `ldr r3,
   [r0, #0xa8]` / `ldr r2, [r1, #8]` / `bx r2`). Verified against the binary under emulation (see
   swvGraphics3D_AddLightValue). */
void Graphics3D::setTargetHints(int32 depthBuffer, int32 hints)
{
  Renderer *theRenderer;

  field_9c = depthBuffer;
  field_a0 = hints >> 1 & 1;
  field_a4 = hints >> 2 & 1;
  theRenderer = renderer;
  theRenderer->bindGraphics3D(this);
}

/* ==== 0x01021C7C  (file offset 0x21C7C)  swvGraphics3D_SetLightValue ================================= */
/* JSR-184 1.1, Graphics3D.setLight(int index, Light light, Transform transform), native: error -1101
   (IndexOutOfBoundsException, as the spec says; swv_Throw, which does not return) unless 0 <= index < the
   light count (+0xfc); the light array's (+0xf4, items +0xf8) slot made the light (swv_AssignReference,
   the reference assignment: the new one's count up, the old one released; NULL allowed); then the slot's
   matrix (the transform array's items +0x108, 0x44 bytes each) the transform's (+0xc; swv_Matrix4Assign, a
   tail jump) when both the light and the transform are given, else the identity (swv_Matrix4SetIdentity).
   Returns the matrix (both callees leave it in r0). Ghidra had pasted a thunk_swv_memcpy for the tail
   jump. Evidence: 0x01021c7c - 0x01021d08 (`cmp r1, #0` / `ldrge r0, [r4, #0xfc]` / `cmpge r0, r5` / `blle
   0x0102f7e0`, `addne r1, r1, #4` / `addne r0, r0, #4` / `bl 0x01004848` / `subne r0, r0, #4` / `str r0,
   [r1]`, `cmp r7, #0` / `cmpne r6, #0`, `add r0, r5, r5, lsl #4` / `bne 0x01027acc`, `bl 0x01012568`).
   Verified against the binary under emulation (see swvGraphics3D_AddLightValue). */
Matrix4 *Graphics3D::setLight(int32 index, Light *light, const uint8 *transform)
{
  uint8 *previous;
  Light *assigned;
  Matrix4 *matrix;

  if (index < 0 || lights.count <= index)
    swv::throwError(SWVE_INDEX_OUT_OF_BOUNDS);
  previous = (uint8 *)((((Light * *)lights.items))[index]);
  assigned = static_cast<Light *>(swv::assignReference((RootInterface *)(previous != NULL ? previous + 4 : NULL), light));
  (((Light * *)lights.items))[index] = assigned;
  matrix = (Matrix4 *)(lightTransforms.items + index * 0x44);
  if (transform != NULL && light != NULL)
    return swv::matrix4Assign(matrix, (const Matrix4 *)(transform + 0xc));
  swv::matrix4SetIdentity(matrix);
  return matrix;
}

/* ==== 0x01023BC8  (file offset 0x23BC8)  swvGraphics3D_SetViewportValue ============================== */
/* JSR-184 1.1, Graphics3D.setViewport: IllegalArgumentException if width <= 0 or height <= 0, or either
   is above maxViewportWidth / maxViewportHeight; the engine's largest viewport is 1024,
   swvGraphics3D_Property 7. GUESS: name. The Graphics3D native object's setViewport: error -1301
   (swv_Throw, which does not return) unless width and height are 1 .. 1024 (as the spec); the viewport
   x, y, width, height into +0x48 .. +0x54, +0x7c = 1, then swvGraphics3D_ClipViewport (it cuts the
   viewport to the clipped target), then the renderer's (+0xa8) engine vtable +0x10,
   swvRenderer_SetViewport, with the cut viewport (+0x58 .. +0x64; Ghidra had dropped the fifth
   argument, +0x64 on the stack). Called by swvGraphics3D_SetViewport. No result: r0 is popped from the
   scratch words the code stores the viewport through (Ghidra's undefined8 CONCAT44 of param_3 and
   +0x64), which its caller does not read. Evidence: 0x01023bc8 - 0x01023c54 (`sub r0, r3, #1` / `subs
   ip, r0, #0x300` / `subshs ip, ip, #0xff`, `ldrls ip, =1023` / `subls r0, r5, #1` / `cmpls r0, ip`,
   `blhi` swv_Throw; `stm r0, {r2, r3, r5, r6}` at +0x48; `ldmib r4!, {r1, r2, lr}` / `ldr r3, [r4, #4]`
   / `str r3, [sp]` / `ldr r0, [r4, #0x48]`, `blx ip`; `pop {r0 - r8, pc}`). */
void Graphics3D::setViewport(int32 x, int32 y, int32 width, int32 height)
{
  Renderer *theRenderer;

  if ((uint32)width - 1 > 1023 || (uint32)height - 1 > 1023)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  field_48 = x;
  field_4c = y;
  field_50 = width;
  field_54 = height;
  field_7c = 1;
  clipViewport();
  theRenderer = renderer;
  /* engine virtual call, slot +0x10: the theRenderer's (0x01002398) swvRenderer_SetViewport */
  theRenderer->setViewport(field_58, field_5c, field_60, field_64);
}

/* ==== 0x010242A4  (file offset 0x242A4)  swvGraphics3D_BindCameraAndLights =========================== */
/* GUESS: name. Hands a Graphics3D's camera and lights to its renderer (+0xa8) before a render: the camera
   (+0xac), when set and its +0x90 is set (every projection setter sets it), with its transform (+0xb0;
   JSR-184 1.1, Graphics3D.setCamera) through the renderer's engine vtable +0x18 (swvRenderer_BindCamera);
   then, when any light of the light array (+0xf4: items +0xf8, count +0xfc) is set and its +0xa8 is set,
   the whole array (count, items, and the light transform array's items +0x108) through the renderer's
   vtable +0x1c (swvRenderer_BindLights; a tail jump in the binary). Callers: swvGraphics3D_RenderNodeValue
   and swvGraphics3D_RenderSubmeshValue. Returns nothing: the binary's r0 is a leftover. Evidence:
   0x010242a4 - 0x01024334 (`ldr r1, [r0, #0xac]` / `ldrne r0, [r1, #0x90]` / `cmpne r0, #0`, `ldr r3, [r2,
   #0x18]` / `add r2, r4, #0xb0` / `blx r3`, the loop `ldr r2, [r4, #0xf8]` / `ldrne r2, [r2, #0xa8]` /
   `cmpne` / `bne`, `ldr r0, [r4, #0xa8]!` / `ldr r2, [r4, #0x50]!` / `ldr r3, [r4, #0x10]` / `ldr lr, [ip,
   #0x1c]` / `bx ip`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000
   cases, the same. */
void Graphics3D::bindCameraAndLights()
{
  Camera *theCamera = camera;
  Renderer *theRenderer;
  const uint8 *light;
  int32 count;
  int32 i;

  if (theCamera != NULL && theCamera->field_90 != 0) {
    theRenderer = renderer;
    theRenderer->bindCamera(theCamera, &field_b0);
  }
  count = lights.count;
  for (i = 0; i < count; i++) {
    light = (const uint8 *)((((Light * *)lights.items))[i]);
    if (light != NULL && *(const int32 *)(light + 0xa8) != 0) {
      theRenderer = renderer;
      theRenderer->bindLights(count, ((Light * *)lights.items), lightTransforms.items);
      return;
    }
  }
}

/* ==== 0x01026140  (file offset 0x26140)  swvGraphics3D_GetType ======================================= */
/* A routine Ghidra has no function for, reached only through the Graphics3D's engine vtables: slot +0x4 of
   its first, 0x0100201C, directly (where the other classes have their M3G record reader: the Graphics3D
   has none; slot +0x0 the destructor 0x01029FF8), and the this-adjusting thunk at 0x01002034 (`sub r0, r0,
   #4` / `b`), slot +0x4 of its second, 0x01002024 (the object's +4; the tables stored by
   swvGraphics3D_Construct); written from its disassembly (0x01026140 - 0x01026144). GUESS: name. The
   Graphics3D's getType: returns 25 (SWVT_GRAPHICS3D, SwerveObjectType; one of Swerve's own types). object
   is not read. Evidence: `mov r0, #0x19` / `bx lr`. */
int32 Graphics3D::getType() const
{
  return SWVT_GRAPHICS3D;
}

/* ==== 0x0102650C  (file offset 0x2650C)  swvGraphics3D_SetTargetPixelsValue ========================== */
/* A routine Ghidra has no function for (ghidra_scripts/CreateHandWrittenFunctions.java creates it; it
   follows swv_Vec3Normalize), reached only by swvGraphics3D_SetTargetPixels's tail jump; written from its
   disassembly (0x0102650c - 0x0102653c). GUESS: name. Sets the Graphics3D graphics's target pixels (+0x20,
   RGB565) to pixels: nothing when they are already those; else +0x20 = pixels, +0x7c = 1 (the viewport to
   be cut again, swvGraphics3D_ClipViewport) and the renderer's (+0xa8) engine vtable +0xc,
   swvRenderer_SetTargetPixels, called with the renderer and graphics (a tail jump, `bx r2`). Not a JSR-184
   1.1 method (Graphics3D changes its target only through bindTarget and releaseTarget; GUESS: a Swerve
   extension for swapping the target's pixel buffer). The Graphics3D's +0x44 (the clipped target's first
   pixel) is not made again here (swvGraphics3D_SetClip, the clip, makes it from +0x20), so the raster gets
   the address made from the previous pixels until the clip is set again (GUESS: an engine quirk, or its
   callers always set the clip after). Evidence: `ldr r2, [r0, #0x20]` / `cmp r2, r1` / `bxeq lr`, `str r1,
   [r0, #0x20]`, `mov r1, #1` / `str r1, [r0, #0x7c]`, `ldr r3, [r0, #0xa8]` / `ldr r1, [r3]` / `ldr r2,
   [r1, #0xc]` / `add r2, r2, r1`, `mov r1, r0` / `mov r0, r3` / `bx r2`. */
void Graphics3D::setTargetPixels(uint16 *pixels)
{
  Renderer *theRenderer;

  if (field_20 == pixels)
    return;
  field_20 = pixels;
  field_7c = 1;
  theRenderer = renderer;
  /* engine virtual call, slot +0xc: the theRenderer's (0x01002398) swvRenderer_SetTargetPixels */
  theRenderer->setTargetPixels((uint8 *)this);
}

/* ==== 0x01026548  (file offset 0x26548)  swvGraphics3D_ClipViewport ================================== */
/* GUESS: name. Clips the Graphics3D's viewport (+0x48) to the clipped target (+0x34): +0x7c = 0 (done),
   +0x6c a copy of the clipped target cut to the viewport (swv_RectIntersect), +0x80 its result (1 when not
   empty); when not empty, +0x58 / +0x5c the viewport's x, y less the clipped target's (the viewport in the
   target's coordinates), +0x60 / +0x64 its width and height, +0x68 1 when the intersection is not the
   whole viewport (the viewport is cut). Callers (each when +0x7c is set): the Background clear
   swvRenderer_ClearBackground, the renderer's vtable +0x20 .. +0x30 methods, swvRenderer_WindowVertex and
   swvRenderer_RasterVertex, each with the renderer's +4, its Graphics3D; swvGraphics3D_SetViewportValue.
   No result: r0 is popped from the four words pushed as scratch space (the offsets stored through them;
   Ghidra's undefined8 and its param_2), which no caller reads. Evidence: 0x01026548 - 0x010265f8 (`push
   {r0 - r4, lr}`, `ldm r1, {r2, r3, ip, lr}` / `stm r0, ...` +0x34 to +0x6c, `bl 0x01013440` / `str r0,
   [r4, #0x80]` / `beq`, the `sub`s, `stm sp, {r2, r3}` / `ldm r1, ...` / `stm r0, ...` at +0x58, the
   `cmpeq` chain / `moveq r0, #0` / `mov r0, #1` / `str r0, [r4, #0x68]`, `pop {r0 - r4, pc}`). */
void Graphics3D::clipViewport()
{
  const SwvRect *target = (const SwvRect *)(&field_34);
  const SwvRect *viewport = (const SwvRect *)(&field_48);
  SwvRect *clipped = (SwvRect *)(&field_6c);
  int32 visible;

  field_7c = 0;
  clipped->x = target->x;
  clipped->y = target->y;
  clipped->width = target->width;
  clipped->height = target->height;
  visible = swv::rectIntersect(clipped, viewport);
  field_80 = visible;
  if (visible != 0) {
    field_58 = viewport->x - target->x;
    field_5c = viewport->y - target->y;
    field_60 = viewport->width;
    field_64 = viewport->height;
    field_68 = clipped->x != viewport->x || clipped->y != viewport->y || clipped->width != viewport->width || clipped->height != viewport->height;
  }
}

/* ==== 0x01027EEC  (file offset 0x27EEC)  swvGraphics3D_Construct ===================================== */
/* GUESS: name. Constructs the Graphics3D native object (swv_types.h, Graphics3D; made by
   swv_Graphics3D_New in 0x114 bytes): its two tables stored twice, the base class's first (0x0100203C /
   0x01001E5C, the base constructor written inline) then its own (0x0100201C / 0x01002024,
   swvGraphics3D_Destroy at slot +0); the words +0x8 .. +0xac set to 0, except +0x7c (the viewport to be
   clipped, swvGraphics3D_ClipViewport) 1, +0x98 1.0 and +0x9c 1 (GUESS: the depth range far and the depth
   buffer enabled); +0xf0 (a matrix's classification word) 0x20; the light array (+0xf4, vtable 0x010023F8)
   and light transform array (+0x104, vtable 0x010023E4) constructed (swvArray_Construct, then their own
   vtables). +0xb0 .. +0xec are left. Returns graphics. Evidence: 0x01027eec - 0x01028014 (the four table
   stores, the `str r0` of 0 at +0x8 .. +0xac, `mov r1, #1` / `str r1, [r4, #0x7c]`, `mov r2, #0x3f800000`
   / `str r2, [r4, #0x98]` / `str r1, [r4, #0x9c]`, `mov r1, #0x20` / `str r1, [r4, #0xf0]`, `bl
   0x01027cb4` twice, each followed by its vtable store, `mov r0, r4`). Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases, the same. */
Graphics3D::Graphics3D()
{
  uint32 *words = (uint32 *)this;
  int32 i;

  for (i = 2; i < 0x2c; i++)
    words[i] = 0;
  field_7c = 1;
  field_98 = 1.0f;
  field_9c = 1;
  field_b0.flags = 0x20;
}

/* ==== 0x01029FF8  (file offset 0x29FF8)  swvGraphics3D_Destroy ======================================= */
/* GUESS: name. A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), reached
   only through slot +0x0 of the engine vtable 0x0100201C: the Graphics3D native object's destructor
   (swv_types.h, Graphics3D; constructor swvGraphics3D_Construct). Its two tables stored again (0x0100201C
   at +0, 8 bytes on at +4); the renderer (+0xa8) deleted (its slot +0 with deleting 1) and cleared; the
   current camera (+0xac) released (swv_NativeRelease on its +4) when set, then each light of the light
   array (+0xf4: items +0xf8, count +0xfc, reloaded each time) the same way; the light transform array
   (+0x104) torn down inline (swvGraphics3DLightTransformArray_Destroy's body: swv_vec_delete with 0x44 and
   swv_Matrix4Destroy on the items +0x108 and, when +0x10c is -1, on +0x110), then the light array's
   (swvGraphics3DLightArray_Destroy's body: helper_free on +0xf8 and, when +0xfc is -1, on +0x100), each
   ending with the root table 0x0100203C; then the base class's second table 0x01001E5C at +4, the root
   table at +0 and, when deleting is set, the object freed (helper_free's second entry, 0x0102990c; a tail
   jump at 0x0102a118). Evidence: 0x01029ff8 - 0x0102a11c (`str r0, [r4]` / `add r0, r0, #8` / `str r0,
   [r4, #4]`, `ldr r0, [r4, #0xa8]` / `blxne r2` with r1 1, `str r0, [r4, #0xa8]` with 0, `addne r0, r0,
   #4` / `blne 0x01019f28` on +0xac and in the loop on +0xf8 (count `ldr r0, [r4, #0xfc]` at the test), `bl
   0x01000474` / `bleq 0x01000474`, `bl 0x01029908` / `bleq 0x01029908`, `str r1, [r4, #4]`, `str r6,
   [r4]`, `cmp r7, #0` / `bne 0x0102990c`). Verified against the binary under emulation (unicorn, callees
   stubbed): 2,500 cases with the other five, the same. */
Graphics3D::~Graphics3D()
{
  Renderer *theRenderer;
  Camera *theCamera;
  uint8 *light;
  int32 i;

  theRenderer = renderer;
  if (theRenderer != NULL) {
    /* engine virtual call, slot +0x0: the theRenderer's destructor, deleting (1) */
    delete theRenderer;
  }
  renderer = NULL;
  theCamera = camera;
  if (theCamera != NULL)
    swv_NativeRelease(static_cast<RootInterface *>(theCamera));
  for (i = 0; i < lights.count; i++) {
    light = (uint8 *)((((Light * *)lights.items))[i]);
    if (light != NULL)
      swv_NativeRelease((RootInterface *)(light + 4));
  }
}

/* ==== 0x0102F7F8  (file offset 0x2F7F8)  swvGraphics3D_AddLight ====================================== */
/* JSR-184 1.1, Graphics3D.addLight(Light light, Transform transform): ISwerveObject slot 20 (+0x50) of
   Graphics3D (swv_types.h IGraphics3DVtbl.AddLight): in an error frame, error -1302 (NullPointerException,
   as the spec says; swv_Throw, which does not return) for a NULL light (or one without a native object),
   then swvGraphics3D_AddLightValue(the native Graphics3D, the light, the transform; NULL allowed) and its
   result, the light's index, stored in *pIndex. Returns 0, or on an error its result code
   (swv_ErrorToResult). Evidence: 0x0102f7f8 - 0x0102f894 (`ldr r0, [rN, #4]` / `subne` the native
   Graphics3D, `ldrne r0, [r5, #4]` / `subne` / `bleq 0x0102f7e0`, `ldrne r0, [r6, #4]` / `subne r2, r0,
   #4`, `bl 0x01002dfc` / `str r0, [r8]`). Verified against the binary under emulation (see
   swvGraphics3D_SetCameraValue). */
int32 api::Graphics3D_AddLight(ISwerveObject *po, ISwerveObject *pLight, ISwerveObject *pTransform, int32 *pIndex)
{
  int32 result = 0;
  int32 error;
  Graphics3D *graphics;
  Light *light;
  Object3D *transform;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    graphics = static_cast<Graphics3D *>((RootInterface *)po->pNative);
    light = (Light *)(pLight != NULL ? static_cast<Light *>((RootInterface *)pLight->pNative) : NULL);
    if (light == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    transform = (Object3D *)(pTransform != NULL ? static_cast<Object3D *>((RootInterface *)pTransform->pNative) : NULL);
    *pIndex = graphics->addLight(light, (const uint8 *)transform);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0102F898  (file offset 0x2F898)  swvGraphics3D_Clear ========================================= */
/* JSR-184 1.1, Graphics3D.clear(Background background): ISwerveObject slot 14 (+0x38) of Graphics3D
   (swv_types.h IGraphics3DVtbl.Clear): in an error frame, swvGraphics3D_ClearValue(the native Graphics3D,
   the background's native object; NULL allowed, as the spec says: the defaults). Returns 0, or on an error
   its result code (swv_ErrorToResult). Evidence: 0x0102f898 - 0x0102f904 (`ldr r0, [rN, #4]` / `subne` the
   native Graphics3D, `movs r1, r5` / `ldrne r1, [r5, #4]` / `subne r1, r1, #4`, `bl 0x01005f88`). Verified
   against the binary under emulation (see swvGraphics3D_SetCameraValue). */
int32 api::Graphics3D_Clear(ISwerveObject *po, ISwerveObject *pBackground)
{
  int32 result = 0;
  int32 error;
  Graphics3D *graphics;
  Background *background;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    graphics = static_cast<Graphics3D *>((RootInterface *)po->pNative);
    background = (Background *)(pBackground != NULL ? static_cast<Background *>((RootInterface *)pBackground->pNative) : NULL);
    graphics->clear(background);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0102F960  (file offset 0x2F960)  swvGraphics3D_GetProperty =================================== */
/* GUESS: name. IGraphics3D slot 22 (+0x58, swv_InitVtbl_Graphics3D's pVtbl[0x16]): in an error frame,
   error -1301 (swv_Throw, which does not return) for an index above 11, else *value =
   swvGraphics3D_Property(index); returns 0, or on an error its result code (swv_ErrorToResult). po is
   not read (the properties are the same for every Graphics3D). */
int32 api::Graphics3D_GetProperty(IGraphics3D *po, uint32 index, int32 *value)
{
  int32 result = 0;
  int32 error;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    if (index > 11)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    *value = Graphics3D::property(index);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0102F9D0  (file offset 0x2F9D0)  swvGraphics3D_GetTargetHeight =============================== */
/* GUESS: name. IGraphics3D slot 4 (+0x10; swv_InitVtbl_Graphics3D's pVtbl[4]): stores into *pHeight, from
   the native object (po->pNative, +4, less 4), the clipped target's height (+0x40); no error frame.
   swvGraphics3D_SetClip sets it: the target's rectangle (+0x0c) copied to +0x34 .. +0x40 and cut to the
   clip (+0x24, swv_RectIntersect); swvRenderer_BindGraphics3D reads the same field to set up the raster.
   No JSR-184 1.1 method (Graphics3D's getViewport* read the viewport, +0x48 .. +0x54, not the target):
   GUESS, a Swerve extension for the raw bitmap target, as SetTargetPixels; kh.mod does not call it. r0 is
   left the value: void, as the other BREW getters. Evidence: 0x0102f9d0 - 0x0102f9e4 (`ldr r0, [r0, #4]` /
   `cmp r0, #0` / `subne r0, r0, #4` / `ldr r0, [r0, #0x40]` / `str r0, [r1]` / `bx lr`). */
void api::Graphics3D_GetTargetHeight(IGraphics3D *po, int32 *pHeight)
{
  Graphics3D *graphics = static_cast<Graphics3D *>((RootInterface *)po->pNative);
  *pHeight = graphics->targetHeight;
}

/* ==== 0x0102F9E8  (file offset 0x2F9E8)  swvGraphics3D_GetTargetPitch ================================ */
/* GUESS: name. IGraphics3D slot 5 (+0x14; swv_InitVtbl_Graphics3D's pVtbl[5]): stores into *pPitch,
   from the native object (po->pNative, +4, less 4), the target's row stride in bytes (+0x1c); no error
   frame. Swv_Graphics3D_bindTarget sets it from the bound bitmap's pitch; swvRenderer_BindGraphics3D
   reads the same field to set up the raster. No JSR-184 1.1 method (Graphics3D's getViewport* read the
   viewport, +0x48 .. +0x54, not the target): GUESS, a Swerve extension for the raw bitmap target, as
   SetTargetPixels; kh.mod does not call it. r0 is left the value: void, as the other BREW getters.
   Evidence: 0x0102f9e8 - 0x0102f9fc (`ldr r0, [r0, #4]` / `cmp r0, #0` / `subne r0, r0, #4` / `ldr r0,
   [r0, #0x1c]` / `str r0, [r1]` / `bx lr`). */
void api::Graphics3D_GetTargetPitch(IGraphics3D *po, int32 *pPitch)
{
  Graphics3D *graphics = static_cast<Graphics3D *>((RootInterface *)po->pNative);
  *pPitch = graphics->targetPitch;
}

/* ==== 0x0102FA00  (file offset 0x2FA00)  swvGraphics3D_GetTargetPixels =============================== */
/* GUESS: name. IGraphics3D slot 6 (+0x18; swv_InitVtbl_Graphics3D's pVtbl[6]): stores into *ppPixels, from
   the native object (po->pNative, +4, less 4), the clipped target's first pixel (+0x44; RGB565), NULL when
   the clipped target is empty; no error frame. swvGraphics3D_SetClip sets it: the pixels (+0x20) + y * the
   row stride (+0x1c) + x * 2 of the clipped rectangle; swvRenderer_BindGraphics3D reads the same field to
   set up the raster. No JSR-184 1.1 method (Graphics3D's getViewport* read the viewport, +0x48 .. +0x54,
   not the target): GUESS, a Swerve extension for the raw bitmap target, as SetTargetPixels; kh.mod does
   not call it. r0 is left the value: void, as the other BREW getters. Evidence: 0x0102fa00 - 0x0102fa14
   (`ldr r0, [r0, #4]` / `cmp r0, #0` / `subne r0, r0, #4` / `ldr r0, [r0, #0x44]` / `str r0, [r1]` / `bx
   lr`). */
void api::Graphics3D_GetTargetPixels(IGraphics3D *po, uint16 **ppPixels)
{
  Graphics3D *graphics = static_cast<Graphics3D *>((RootInterface *)po->pNative);
  *ppPixels = graphics->targetPixels;
}

/* ==== 0x0102FA18  (file offset 0x2FA18)  swvGraphics3D_GetTargetWidth ================================ */
/* GUESS: name. IGraphics3D slot 3 (+0x0c; swv_InitVtbl_Graphics3D's pVtbl[3]): stores into *pWidth, from
   the native object (po->pNative, +4, less 4), the clipped target's width (+0x3c); no error frame.
   swvGraphics3D_SetClip sets it: the target's rectangle (+0x0c) copied to +0x34 .. +0x40 and cut to the
   clip (+0x24, swv_RectIntersect); swvRenderer_BindGraphics3D reads the same field to set up the raster.
   No JSR-184 1.1 method (Graphics3D's getViewport* read the viewport, +0x48 .. +0x54, not the target):
   GUESS, a Swerve extension for the raw bitmap target, as SetTargetPixels; kh.mod does not call it. r0 is
   left the value: void, as the other BREW getters. Evidence: 0x0102fa18 - 0x0102fa2c (`ldr r0, [r0, #4]` /
   `cmp r0, #0` / `subne r0, r0, #4` / `ldr r0, [r0, #0x3c]` / `str r0, [r1]` / `bx lr`). */
void api::Graphics3D_GetTargetWidth(IGraphics3D *po, int32 *pWidth)
{
  Graphics3D *graphics = static_cast<Graphics3D *>((RootInterface *)po->pNative);
  *pWidth = graphics->targetWidth;
}

/* ==== 0x0102FB74  (file offset 0x2FB74)  swvGraphics3D_RenderNode ==================================== */
/* JSR-184 1.1, Graphics3D.render(Node node, Transform transform): ISwerveObject slot 16 (+0x40) of
   Graphics3D (swv_types.h IGraphics3DVtbl.RenderNode): in an error frame, error -1302
   (NullPointerException, as the spec says; swv_Throw, which does not return) for a NULL node (or one
   without a native object), then swvGraphics3D_RenderNodeValue(the native Graphics3D, the node, the
   transform; NULL allowed). Returns 0, or on an error its result code (swv_ErrorToResult). Evidence:
   0x0102fb74 - 0x0102fc08 (`ldr r0, [rN, #4]` / `subne` the native Graphics3D, `ldrne r0, [r5, #4]` /
   `subne` / `bleq 0x0102f7e0`, `ldrne r0, [r6, #4]` / `subne r2, r0, #4`, `bl 0x0101a2c0`). Verified
   against the binary under emulation (see swvGraphics3D_SetCameraValue). */
int32 api::Graphics3D_RenderNode(ISwerveObject *po, ISwerveObject *pNode, ISwerveObject *pTransform)
{
  int32 result = 0;
  int32 error;
  Graphics3D *graphics;
  Node *node;
  Object3D *transform;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    graphics = static_cast<Graphics3D *>((RootInterface *)po->pNative);
    node = (Node *)(pNode != NULL ? static_cast<Node *>((RootInterface *)pNode->pNative) : NULL);
    if (node == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    transform = (Object3D *)(pTransform != NULL ? static_cast<Object3D *>((RootInterface *)pTransform->pNative) : NULL);
    graphics->renderNode(node, (uint8 *)transform);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0102FC0C  (file offset 0x2FC0C)  swvGraphics3D_RenderSubmesh ================================= */
/* JSR-184 1.1, Graphics3D.render(VertexBuffer vertices, IndexBuffer triangles, Appearance appearance,
   Transform transform, int scope): ISwerveObject slot 15 (+0x3c) of Graphics3D (swv_types.h
   IGraphics3DVtbl.RenderSubmesh): in an error frame, error -1302 (NullPointerException, as the spec says;
   swv_Throw, which does not return) for a NULL vertex buffer, index buffer or appearance (or one without a
   native object), each in turn; then swvGraphics3D_RenderSubmeshValue(the native Graphics3D, the four
   native objects, the transform's NULL allowed, scope). Returns 0, or on an error its result code
   (swv_ErrorToResult). Evidence: 0x0102fc0c - 0x0102fcf4 (`ldr r0, [rN, #4]` / `subne` the native
   Graphics3D, `ldr sl, [sp, #0xbc]` scope / `ldr r4, [sp, #0xb8]` the transform, the three `bleq
   0x0102f7e0`, `stm sp, {r2, sl}`, `bl 0x0101a478`). Verified against the binary under emulation (see
   swvGraphics3D_SetCameraValue). */
int32 api::Graphics3D_RenderSubmesh(ISwerveObject *po, ISwerveObject *pVertices, ISwerveObject *pTriangles, ISwerveObject *pAppearance, ISwerveObject *pTransform, int32 scope)
{
  int32 result = 0;
  int32 error;
  Graphics3D *graphics;
  VertexBuffer *vertices;
  IndexBuffer *triangles;
  Appearance *appearance;
  Object3D *transform;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    graphics = static_cast<Graphics3D *>((RootInterface *)po->pNative);
    vertices = (VertexBuffer *)(pVertices != NULL ? static_cast<VertexBuffer *>((RootInterface *)pVertices->pNative) : NULL);
    if (vertices == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    triangles = (IndexBuffer *)(pTriangles != NULL ? static_cast<IndexBuffer *>((RootInterface *)pTriangles->pNative) : NULL);
    if (triangles == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    appearance = (Appearance *)(pAppearance != NULL ? static_cast<Appearance *>((RootInterface *)pAppearance->pNative) : NULL);
    if (appearance == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    transform = (Object3D *)(pTransform != NULL ? static_cast<Object3D *>((RootInterface *)pTransform->pNative) : NULL);
    graphics->renderSubmesh(vertices, triangles, appearance, (uint8 *)transform, scope);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0102FCF8  (file offset 0x2FCF8)  swvGraphics3D_RenderWorld =================================== */
/* JSR-184 1.1, Graphics3D.render(World world): ISwerveObject slot 17 (+0x44) of Graphics3D (swv_types.h
   IGraphics3DVtbl.Render): in an error frame, error -1302 (NullPointerException, as the spec says;
   swv_Throw, which does not return) for a NULL world (or one without a native object), then
   swvGraphics3D_RenderWorldValue(the native Graphics3D, the native World). Returns 0, or on an error its
   result code (swv_ErrorToResult). Evidence: 0x0102fcf8 - 0x0102fd78 (`ldr r0, [rN, #4]` / `subne` the
   native Graphics3D, `ldrne r0, [r5, #4]` / `subne` / `bleq 0x0102f7e0`, `bl 0x0101d17c`). Verified
   against the binary under emulation (see swvGraphics3D_SetCameraValue). */
int32 api::Graphics3D_RenderWorld(ISwerveObject *po, ISwerveObject *pWorld)
{
  int32 result = 0;
  int32 error;
  Graphics3D *graphics;
  World *world;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    graphics = static_cast<Graphics3D *>((RootInterface *)po->pNative);
    world = (World *)(pWorld != NULL ? static_cast<World *>((RootInterface *)pWorld->pNative) : NULL);
    if (world == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    graphics->renderWorld(world);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0102FD7C  (file offset 0x2FD7C)  swvGraphics3D_ResetLights =================================== */
/* JSR-184 1.1, Graphics3D.resetLights: ISwerveObject slot 21 (+0x54) of Graphics3D (swv_types.h
   IGraphics3DVtbl.ResetLights): in an error frame, swvGraphics3D_ResetLightsValue (each light released,
   the list emptied)(the native Graphics3D). Returns 0, or on an error its result code (swv_ErrorToResult).
   Evidence: 0x0102fd7c - 0x0102fdd0 (`ldr r0, [rN, #4]` / `subne` the native Graphics3D, `bl 0x0101d620`).
   Verified against the binary under emulation (see swvGraphics3D_SetCameraValue). */
int32 api::Graphics3D_ResetLights(ISwerveObject *po)
{
  int32 result = 0;
  int32 error;
  Graphics3D *graphics;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    graphics = static_cast<Graphics3D *>((RootInterface *)po->pNative);
    graphics->resetLights();
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0102FDD4  (file offset 0x2FDD4)  swvGraphics3D_BindBitmap ==================================== */
/* GUESS: name. ISwerveObject slot 7 (+0x1c) of Graphics3D (swv_types.h IGraphics3DVtbl.BindBitmap):
   JSR-184 1.1, Graphics3D.bindTarget for a raw RGB565 bitmap, as slot 8 (IGraphics3D_BindTarget) without a
   viewport: in an error frame, swvGraphics3D_BindBitmapValue(the native Graphics3D, width, height, pitch,
   pixels). Returns 0, or on an error its result code (swv_ErrorToResult). Evidence: 0x0102fdd4 -
   0x0102fe48 (`ldr r0, [rN, #4]` / `subne` the native Graphics3D, `ldr r5, [sp, #0xa8]` pixels / `str r5,
   [sp]`, `bl 0x01020290`). Verified against the binary under emulation (see swvGraphics3D_SetCameraValue).
   */
int32 api::Graphics3D_BindBitmap(ISwerveObject *po, int32 width, int32 height, int32 pitch, void *pixels)
{
  int32 result = 0;
  int32 error;
  Graphics3D *graphics;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    graphics = static_cast<Graphics3D *>((RootInterface *)po->pNative);
    graphics->bindBitmap(width, height, pitch, pixels);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0102FE4C  (file offset 0x2FE4C)  swvGraphics3D_BindImage ===================================== */
/* JSR-184 1.1, Graphics3D.bindTarget(Object target) for an Image2D: ISwerveObject slot 9 (+0x24) of
   Graphics3D (swv_types.h IGraphics3DVtbl.BindImage): in an error frame, swvGraphics3D_BindImageValue(the
   native Graphics3D, the image's native object or NULL; it binds a mutable RGB or RGBA image). Differs
   from the spec: no -1302 for a NULL image here nor there. Returns 0, or on an error its result code
   (swv_ErrorToResult). Evidence: 0x0102fe4c - 0x0102feb4 (`ldr r0, [rN, #4]` / `subne` the native
   Graphics3D, `movs r1, r5` / `ldrne r1, [r5, #4]` / `subne r1, r1, #4`, `bl 0x0102035c`). Verified
   against the binary under emulation (see swvGraphics3D_SetCameraValue). */
int32 api::Graphics3D_BindImage(ISwerveObject *po, ISwerveObject *pImage)
{
  int32 result = 0;
  int32 error;
  Graphics3D *graphics;
  Image2D *image;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    graphics = static_cast<Graphics3D *>((RootInterface *)po->pNative);
    image = (Image2D *)(pImage != NULL ? static_cast<Image2D *>((RootInterface *)pImage->pNative) : NULL);
    graphics->bindImage(image);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0102FEB8  (file offset 0x2FEB8)  swvGraphics3D_SetCamera ===================================== */
/* JSR-184 1.1, Graphics3D.setCamera(Camera camera, Transform transform): ISwerveObject slot 18 (+0x48) of
   Graphics3D (swv_types.h IGraphics3DVtbl.SetCamera): in an error frame, swvGraphics3D_SetCameraValue(the
   native Graphics3D, the camera's and the transform's native objects; both NULL allowed, as the spec
   says). Returns 0, or on an error its result code (swv_ErrorToResult). Evidence: 0x0102feb8 - 0x0102ff34
   (`ldr r0, [rN, #4]` / `subne` the native Graphics3D, `ldrne r1, [r5, #4]` / `subne`, `ldrne r2, [r6,
   #4]` / `subne`, `bl 0x01020480`). Verified against the binary under emulation (see
   swvGraphics3D_SetCameraValue). */
int32 api::Graphics3D_SetCamera(ISwerveObject *po, ISwerveObject *pCamera, ISwerveObject *pTransform)
{
  int32 result = 0;
  int32 error;
  Graphics3D *graphics;
  Camera *theCamera;
  Transform *transform;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    graphics = static_cast<Graphics3D *>((RootInterface *)po->pNative);
    theCamera = (Camera *)(pCamera != NULL ? static_cast<Camera *>((RootInterface *)pCamera->pNative) : NULL);
    transform = (Transform *)(pTransform != NULL ? static_cast<Transform *>((RootInterface *)pTransform->pNative) : NULL);
    graphics->setCamera(theCamera, transform);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0102FFB8  (file offset 0x2FFB8)  swvGraphics3D_SetDepthRange ================================= */
/* JSR-184 1.1, Graphics3D.setDepthRange(near, far): ISwerveObject slot 13 (+0x34) of Graphics3D
   (swv_types.h IGraphics3DVtbl.SetDepthRange; the floats as their bits): in an error frame, near checked
   by swv_CheckFloat (error -1001 for a denormal, infinite or NaN float) and error -1301
   (IllegalArgumentException; swv_Throw, which does not return) unless 0 <= near <= 1 (the bounds
   swv_CheckFloat'd too, the comparisons swv_fcmp_c's and swv_fcmp_b's), then the same for far, as the spec
   says; then near and far stored (+0x94, +0x98). Returns 0, or on an error its result code
   (swv_ErrorToResult). Evidence: 0x0102ffb8 - 0x0103009c (`ldr r0, [rN, #4]` / `subne` the native
   Graphics3D, `bl 0x0102ed04` on near, then on 0 / `bl 0x0103f59c` / `bhi`, on 1.0 / `bl 0x0103f534` /
   `bhs`, `bl 0x0102f7e0`, the same for far, `str r4, [r6, #0x94]` / `str r5, [r6, #0x98]`). Verified
   against the binary under emulation (see swvGraphics3D_SetCameraValue). */
int32 api::Graphics3D_SetDepthRange(ISwerveObject *po, float depthNear, float depthFar)
{
  int32 result = 0;
  int32 error;
  Graphics3D *graphics;
  float nearValue;
  float farValue;
  float bound;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    graphics = static_cast<Graphics3D *>((RootInterface *)po->pNative);
    nearValue = swv::checkFloat(depthNear);
    bound = swv::checkFloat(0.0f);
    if (!(bound <= nearValue) ||
        (bound = swv::checkFloat(1.0f), !(bound >= nearValue))) swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    farValue = swv::checkFloat(depthFar);
    bound = swv::checkFloat(0.0f);
    if (!(bound <= farValue) ||
        (bound = swv::checkFloat(1.0f), !(bound >= farValue))) swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    graphics->field_94 = nearValue;
    graphics->field_98 = farValue;
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x010300A4  (file offset 0x300A4)  swvGraphics3D_SetTargetHints ================================ */
/* GUESS: name. ISwerveObject slot 11 (+0x2c) of Graphics3D (swv_types.h IGraphics3DVtbl.SetTargetHints):
   the depthBuffer and hints arguments of JSR-184 1.1, Graphics3D.bindTarget(target, depthBuffer, hints),
   set apart: in an error frame, swvGraphics3D_SetTargetHintsValue (+0x9c the depth buffer flag, +0xa0 /
   +0xa4 hint bits 1 and 2, ANTIALIAS and DITHER, then the renderer told)(the native Graphics3D,
   depthBuffer as 0 or 1, hints). Returns 0, or on an error its result code (swv_ErrorToResult). Evidence:
   0x010300a4 - 0x0103010c (`ldr r0, [rN, #4]` / `subne` the native Graphics3D, `movs r1, r7` / `movne r1,
   #1`, `bl 0x01021a78`). Verified against the binary under emulation (see swvGraphics3D_SetCameraValue).
   */
int32 api::Graphics3D_SetTargetHints(ISwerveObject *po, int32 depthBuffer, int32 hints)
{
  int32 result = 0;
  int32 error;
  Graphics3D *graphics;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    graphics = static_cast<Graphics3D *>((RootInterface *)po->pNative);
    graphics->setTargetHints(depthBuffer != 0, hints);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01030110  (file offset 0x30110)  swvGraphics3D_SetLight ====================================== */
/* JSR-184 1.1, Graphics3D.setLight(int index, Light light, Transform transform): ISwerveObject slot 19
   (+0x4c) of Graphics3D (swv_types.h IGraphics3DVtbl.SetLight): in an error frame,
   swvGraphics3D_SetLightValue(the native Graphics3D, index, the light's and the transform's native
   objects; both NULL allowed, as the spec says). Returns 0, or on an error its result code
   (swv_ErrorToResult). Evidence: 0x01030110 - 0x01030194 (`ldr r0, [rN, #4]` / `subne` the native
   Graphics3D, `mov r1, r7` the index, `ldrne r2, [r5, #4]` / `subne`, `ldrne r3, [r6, #4]` / `subne`, `bl
   0x01021c7c`). Verified against the binary under emulation (see swvGraphics3D_SetCameraValue). */
int32 api::Graphics3D_SetLight(ISwerveObject *po, int32 index, ISwerveObject *pLight, ISwerveObject *pTransform)
{
  int32 result = 0;
  int32 error;
  Graphics3D *graphics;
  Light *light;
  Object3D *transform;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    graphics = static_cast<Graphics3D *>((RootInterface *)po->pNative);
    light = (Light *)(pLight != NULL ? static_cast<Light *>((RootInterface *)pLight->pNative) : NULL);
    transform = (Object3D *)(pTransform != NULL ? static_cast<Object3D *>((RootInterface *)pTransform->pNative) : NULL);
    graphics->setLight(index, light, (const uint8 *)transform);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01030198  (file offset 0x30198)  swvGraphics3D_SetViewport =================================== */
/* JSR-184 1.1, Graphics3D.setViewport: IGraphics3D slot 12 (+0x30; swv_InitVtbl_Graphics3D's
   pVtbl[0xc]): in an error frame, swvGraphics3D_SetViewportValue on the native object (po->pNative, +4,
   less 4) with x, y, width, height (the fifth argument, from the stack); returns 0, or on an error
   (-1301 for a width or height outside 1 .. 1024) its result code (swv_ErrorToResult). Evidence:
   0x01030198 - 0x0103020c (`ldr r5, [sp, #0xa8]`, `str r5, [sp]`, `bl 0x01023bc8`). */
int32 api::Graphics3D_SetViewport(IGraphics3D *po, int32 x, int32 y, int32 width, int32 height)
{
  int32 result = 0;
  int32 error;
  ErrorFrame frame;
  Graphics3D *graphics;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    graphics = static_cast<Graphics3D *>((RootInterface *)po->pNative);
    graphics->setViewport(x, y, width, height);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01030210  (file offset 0x30210)  swvGraphics3D_SetTargetPixels =============================== */
/* GUESS: name. IGraphics3D slot 10 (+0x28; swv_InitVtbl_Graphics3D's pVtbl[10]): the native object
   (po->pNative, +4, less 4) and pixels to swvGraphics3D_SetTargetPixelsValue by a tail jump, with no
   error frame; no JSR-184 1.1 method (GUESS: a Swerve extension; kh.mod does not call this slot). The
   chain ends in swvRaster_SetPixels's `bx lr` (or the setter's own when the pixels are unchanged), so
   r0 is left the raster or the Graphics3D: void here (GUESS: no caller reads it). Ghidra had pasted in
   swvGraphics3D_SetTargetPixelsValue. Evidence: 0x01030210 - 0x0103021c (`ldr r0, [r0, #4]` / `cmp r0,
   #0` / `subne r0, r0, #4` / `b 0x0102650c`). */
void api::Graphics3D_SetTargetPixels(IGraphics3D *po, uint16 *pixels)
{
  Graphics3D *graphics = static_cast<Graphics3D *>((RootInterface *)po->pNative);
  graphics->setTargetPixels(pixels);
}

}   /* namespace swv */
