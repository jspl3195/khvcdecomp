/* background.cpp - Background */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01007270  (file offset 0x07270)  swvBackground_Clone ========================================= */
/* GUESS: name. The Background's duplicate (JSR-184 1.1, Object3D.duplicate), slot +0x10 of its engine
   vtable 0x01001FD4: a new Background (swvBackground_New) held on the cleanup stack while the Object3D
   part is copied (swvObject3D_CopyFrom), then the colour (+0x1c), the image (+0x20, by reference through
   swv_AssignReference, shared), the x and y image modes (+0x24, +0x28), the crop rectangle (+0x2c ..
   +0x38, floats as uint32 bits) and the two clear enables (+0x3c, +0x40); then taken off (swv_CleanupPop)
   and returned. Evidence: 0x01007270 - 0x01007328 (`bl 0x0100e724`, `movs r6, r0` / `beq`, `bl 0x0100f8e8`
   / `bl 0x0101807c`, `bl 0x01006518`, the +0x1c copy, the `bl 0x01004848` block for +0x20, the copies
   +0x24 .. +0x40, `popeq`, `bl 0x010171a0`, `mov r0, r6`). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases, the same. */
Object3D *Background::clone()
{
  Background *copy = Background::create();
  Image2D *old;
  Image2D *object;
  Image2D *kept;

  if (copy != NULL)
    swv::cleanupStack()->push(copy);
  copy->copyFrom(this);
  copy->color = color;
  /* the image */
  old = copy->image;
  object = image;
  kept = static_cast<Image2D *>(swv::assignReference(old, object));
  copy->image = kept;
  copy->imageModeX = imageModeX;
  copy->imageModeY = imageModeY;
  copy->cropRectangle = cropRectangle;
  copy->field_30 = field_30;
  copy->field_34 = field_34;
  copy->field_38 = field_38;
  copy->colourClear = colourClear;
  copy->depthClearEnables = depthClearEnables;
  if (copy != NULL)
    swv::cleanupPop(copy);
  return copy;
}

/* ==== 0x0100E724  (file offset 0x0E724)  swvBackground_New =========================================== */
/* GUESS: name. The type factory's routine for type 4, the Background (swvFactory_New(4) jumps to it):
   swv_New_2(0x44) (r1 set to 0, which swv_New_2 does not read) and, when that gives an object, its
   constructor written inline: the Object3D part (swvObject3D_Construct), its two engine vtables stored,
   the second 8 bytes past the first (the object's +4, the interface sub-object's) (0x01001FD4,
   0x01001FDC), then JSR-184 1.1, Background()'s defaults (swv_types.h Background): the colour 0 (+0x1c),
   no image (+0x20), both image modes BORDER 0x20 (+0x24, +0x28), the crop 0, 0, 0, 0 (+0x2c .. +0x38) and
   both clears enabled (+0x3c, +0x40). The object (NULL too) is returned. Ghidra had typed it int *.
   Evidence: 0x0100e724 - 0x0100e790 (`mov r0, #0x44` / `bl 0x0102cbe0` / `movs r4, r0` / `beq`, `bl
   0x01027c34`, `str r0, [r4]` / `add r0, r0, #8` / `str r0, [r4, #4]`, the stores, `mov r0, #1` / `str r0,
   [r4, #0x3c]` / `str r0, [r4, #0x40]`). Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases with the others of its round, the same. */
Background *Background::create()
{
  Background *background = new Background;

  return (Background *)background;
}

/* ==== 0x01011CBC  (file offset 0x11CBC)  swvBackground_Reference ===================================== */
/* GUESS: name. A Background's reference(index) (engine vtable +0x18, walked by swvObject3D_References /
   swvObject3D_AnimateReferences: -1 past the last, -2 meaning the next index gives an engine dynamic array
   of objects (+4 items, +8 count)): its Image2D (+0x20; JSR-184 1.1, Background.getImage) for index 0,
   then swvObject3D_Reference(index - 1). Evidence: 0x01011cbc - 0x01011ce4 (the word stored on the stack,
   `cmp r1, #1` / `ldrlt r0, [sp, r1, lsl #2]`, else `sub r1, r1, #1` / `bl`, r0 returned by `ldmia ...,
   pc`; Ghidra had made it void). */
int32 Background::reference(int32 index) const
{
  int32 own[1];
  int32 reference;

  own[0] = (int32)image;
  if (index < 1)
    reference = own[index];
  else
    reference = Object3D::reference(index - 1);
  return reference;
}

/* ==== 0x01012358  (file offset 0x12358)  swvBackground_IsAnimatable ================================== */
/* GUESS: name. A Background's IsAnimatable(property), its engine vtable +0x20
   (swvObject3D_AddAnimationTrackValue, JSR-184 1.1, Object3D.addAnimationTrack, asks it): 1 for the
   properties it adds, SWV_ANIMATED_BACKGROUND (ALPHA, COLOR, CROP), else its base class's answer,
   swvObject3D_IsAnimatable (1 when that is not 0). The bit is 1 << (property - 0xff), a register shift: 0
   from 32 up. The mask is the properties JSR-184 1.1, AnimationTrack's fields give Background. Evidence:
   0x01012358 - 0x01012380 (`sub r2, r1, #0xff` / `mov r2, r3, lsl r2`, `tst r2, #0x1a`, `bl` the base at
   0x01012370 with r0 and r1 as they came; Ghidra had dropped them). */
int32 Background::isAnimatable(int32 property) const
{
  uint32 shift = ((uint32)property - 0xff) & 0xff;
  int32 animatable;

  if (shift < 32 && ((uint32)1 << shift & SWV_ANIMATED_BACKGROUND) != 0)
    animatable = 1;
  else
    animatable = Object3D::isAnimatable(property) != 0;
  return animatable;
}

/* ==== 0x0101E3F4  (file offset 0x1E3F4)  swvM3G_ReadBackground ======================================= */
/* M3G file format section 11.4, Background (ObjectType 4): reads the record into the native Background
   background: the Object3D part (swvM3G_ReadObject3D), the colour (+0x1c, ColorRGBA, swvM3G_ReadColor),
   the image (+0x20, swvM3G_ReadImageReference with 1: an Image2D, Swerve's type 23 or 24, or null; the
   reference assignment done in place: the new interface's count (+4 +4) up, the old one's down and, at 0,
   its slot 0 (the destructor) called with 1), the image modes X and Y (+0x24 / +0x28: BORDER 0x20, REPEAT
   0x21, swvM3G_ReadByteInRange), the crop rectangle (cropX, cropY, cropWidth, cropHeight: Int32s,
   swvM3G_ReadInt32, kept as floats, swv_fflt, at +0x2c .. +0x38), error -1202 (the file is bad) for a
   negative width or height; then depthClearEnabled (+0x3c) and colorClearEnabled (+0x40) (Booleans,
   swvM3G_ReadBoolean; GUESS a latent engine bug: the clear, swvRenderer_ClearBackground, takes +0x3c as
   the colour clear and +0x40 as the depth clear, see swv_types.h). Evidence: 0x0101e3f4 - 0x0101e528 (r0
   and r1 kept for swvM3G_ReadObject3D: Ghidra had dropped them; `subs r0, r0, #1` / `str` / `bne` before
   the `blx`; `bl 0x0103f534` (swv_fcmp_b) / `blcs` / `blcc` the error; GUESS: an unordered compare sets
   the carry, as __aeabi_cfcmple). */
void Background::read(M3GRecord *stream)
{
  Image2D *old;
  Image2D *theImage;

  Object3D::read(stream);
  stream->readColor((uint8 * ) & color, 1);
  old = image;
  theImage = static_cast<Image2D *>((stream->readImageReference(1)));
  if (theImage != NULL)
    theImage->refCount += 1;
  if (old != NULL) {
    old->refCount -= 1;
    if (old->refCount == 0)
      /* engine virtual call, slot +0x0: the destructor */
      delete old;
  }
  image = theImage;
  imageModeX = stream->readByteInRange(0x1f, 0x22);
  imageModeY = stream->readByteInRange(0x1f, 0x22);
  cropRectangle = (float)(stream->readInt32());
  field_30 = (float)(stream->readInt32());
  field_34 = (float)(stream->readInt32());
  field_38 = (float)(stream->readInt32());
  if (((field_34) < 0) ||
      ((field_38) < 0))
    swv::throwError(SWVE_BAD_FILE);
  colourClear = stream->readBoolean();
  depthClearEnables = stream->readBoolean();
}

/* ==== 0x0102251C  (file offset 0x2251C)  swvBackground_SetAnimatedValue ============================== */
/* A routine Ghidra had no function for (ghidra_scripts/CreateHandWrittenFunctions.java creates it),
   reached through slot +0x1c of the Background's first engine vtable, 0x01001FD4; written from its
   disassembly (0x0102251c - 0x010225d4). GUESS: name. The Background's SetAnimatedValue (as
   swvObject3D_SetAnimatedValue): ALPHA 0x100 (the colour's alpha) clamped to [0, 1], * 255 + 0.5 (swv_fmul
   with FLOAT_255, swv_fadd, swv_ffix) into the byte +0x1f; COLOR 0x102, the three floats to
   swv_ColourFromFloats (into the colour at +0x1c; a tail jump); CROP 0x103, the four values into +0x2c ..
   +0x38 as they come (JSR-184 1.1, AnimationTrack.CROP clamps a negative width and height of a Background
   to zero: differs from 1.1, GUESS: 1.0 behaviour); any other to swvObject3D_SetAnimatedValue (a tail
   jump). Evidence: `cmp r1, #0x100` / `beq`, `bl 0x0103f59c` (swv_fcmp_c) / `blo`, `bl 0x0103f534`
   (swv_fcmp_b) / `ldrls` / `movhi`, `strb r0, [r5, #0x1f]`, `addeq r0, r5, #0x1c` / `beq 0x01022acc`, `bne
   0x010224fc`, the four `ldr` / `str` to +0x2c .. +0x38; the literal 0x010225d8, 255.0. */
void Background::setAnimated(int32 property, int32 components, const float *valuesFloats)
{
  float *values = (float *)valuesFloats;
  float alpha;

  if (property == 0x100) {
    if ((values[0] < 0))
      alpha = 0;
    else if (!(values[0] > 1.0f))
      alpha = values[0];
    else
      alpha = 1.0f;
    ((uint8 *)&color)[3] = (uint8)static_cast<int32>(((alpha * 255.0f) + 0.5f));
  }
  else if (property == 0x102)
    swv::colourFromFloats((uint8 * ) & color, values[0], values[1], values[2]);
  else if (property == 0x103) {
    cropRectangle = values[0];
    field_30 = values[1];
    field_34 = values[2];
    field_38 = values[3];
  }
  else
    Object3D::setAnimated(property, components, valuesFloats);
}

/* ==== 0x0102412C  (file offset 0x2412C)  swvBackground_SetImageValue ================================= */
/* GUESS: name. Called only by swvBackground_SetImage. JSR-184 1.1, Background.setImage: error -1301
   (IllegalArgumentException, as the spec says) when image is not NULL and its format (+0x40) is not RGB
   99 or RGBA 100. Then the native Background background's image (+0x20) becomes image, kept by
   reference on the +4 parts, inline (the new one's reference count, +4 of the part, taken; the old
   one's dropped, and at 0 its engine destructor, slot 0, called with 1). With an image, the crop
   rectangle is reset to the whole image, as the spec says: x and y 0.0, the width and the height (the
   image's engine slots +0x24 and +0x28) converted to floats (swv_fflt). Evidence: 0x0102412c -
   0x010241ec (`ldrne r0, [r5, #0x40]` / `cmpne r0, #0x63` / `cmpne r0, #0x64` / `blne 0x0102f7e0`,
   `ldrne r1, [r5, #4]` / `addne r1, r1, #1`, `subs r1, r1, #1` / `blxeq r2` with r1 1, `str r0, [r4,
   #0x20]`, `str r1, [r4, #0x2c]` / `[r4, #0x30]`, `blx r1` / `bl 0x0103f500` twice). */
void Background::setImage(Image2D *image)
{
  Image2D *old = this->image;

  if (image != NULL && image->format != 99 && image->format != 100)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  if (image != NULL)
    (image->refCount)++;
  if (old != NULL && --old->refCount == 0)
    /* engine virtual call, slot +0x0: one of the 65 functions the static engine vtables put there (by the
       object's class); slot 0 is the destructor */
    delete old;
  this->image = image;
  if (image != NULL) {
    cropRectangle = 0;
    field_30 = 0;
    /* engine virtual call, slot +0x24: by the object's class, from the static engine vtables: the Node
       classes' (Group, World, Mesh, SkinnedMesh, MorphingMesh, Light, Camera, Sprite3D) 0x01021ea8,
       Texture2D's 0x01021e94, Image2D's and DepthImage's swvImage2D_Width, ProceduralImage's
       swvProceduralImage_Width, the getType of Material, Appearance, Background, PolygonMode, VertexArray,
       VertexBuffer, AnimationTrack, CompositingMode, KeyframeSequence, TriangleStripArray,
       AnimationController, Fog; the renderer's (0x01002398) swvRenderer_RenderNode, the M3G reader's
       (0x01002410) swvM3GReader_HasExternalReferences */
    field_34 = (float)(image->getWidth());
    image = this->image;
    /* engine virtual call, slot +0x28: by the object's class, from the static engine vtables: the Node
       classes' SetScope (swvNode_SetScopeValue, the Light's swvLight_SetScopeValue), Image2D's and
       DepthImage's swvImage2D_Height, ProceduralImage's swvProceduralImage_Height, Texture2D's
       swvTexture2D_GetType; the renderer's (0x01002398) swvRenderer_RenderWorld */
    field_38 = (float)(image->getHeight());
  }
}

/* ==== 0x01026138  (file offset 0x26138)  swvBackground_GetType ======================================= */
/* A routine Ghidra has no function for, reached only through the this-adjusting thunk at 0x01002004 (`sub
   r0, r0, #4` / `b`), slot +0x4 of the Background's second engine vtable 0x01001FDC (the object's +4; its
   first, 0x01001FD4: the destructor swvBackground_Destroy, slot +0x4 swvM3G_ReadBackground; the tables
   stored by swvBackground_New); written from its disassembly (0x01026138 - 0x0102613c). GUESS: name. The
   Background's getType: returns 4 (SWVT_BACKGROUND, SwerveObjectType; the M3G ObjectType of the class, M3G
   file format section 12). object is not read. Evidence: `mov r0, #0x4` / `bx lr`. */
int32 Background::getType() const
{
  return SWVT_BACKGROUND;
}

/* ==== 0x01029F68  (file offset 0x29F68)  swvBackground_Destroy ======================================= */
/* GUESS: name. A routine Ghidra has no function for, and which swv21brew.c lacked until now
   (CreateHandWrittenFunctions.java makes it), slot +0x0 of the engine vtable 0x01001FD4: the Background's
   destructor (its tables stored by swvBackground_New). Its two tables stored again (0x01001FD4 at +0, 8
   bytes on at +4); its image (+0x20) released (swv_NativeRelease on its +4) when set; the Object3D part
   (swvObject3D_Destroy, deleting 0); then, when deleting is set, the object freed (helper_free's second
   entry, 0x0102990c; a tail jump at 0x01029fb0). Evidence: 0x01029f68 - 0x01029fb4 (`str r0, [r4]` / `add
   r0, r0, #8` / `str r0, [r4, #4]`, `ldr r0, [r4, #0x20]` / `addne r0, r0, #4` / `blne 0x01019f28`, `bl
   0x01029a54`, `cmp r5, #0` / `bne 0x0102990c`; the literal 0x01029fb8). Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases with the other nine, the same. */
Background::~Background()
{
  Image2D *theImage;

  theImage = image;
  if (theImage != NULL)
    swv_NativeRelease(static_cast<RootInterface *>(theImage));
}

/* ==== 0x0102DADC  (file offset 0x2DADC)  swvBackground_GetColor ====================================== */
/* JSR-184 1.1, Background.getColor: ISwerveObject slot 18 (+0x48) of Background (kh_types.h
   SwerveBackgroundVtbl): *pColor = the native object's (po->pNative, less 4 when not NULL) background
   colour (+0x1c, 0xAARRGGBB). No error frame: it cannot fail. r0 is left the colour, not a result code,
   hence void (as every Background getter that writes through a pointer). Evidence: 0x0102dadc -
   0x0102daf0 (`ldr r0, [r0, #4]` / `subne r0, r0, #4`, `ldr r0, [r0, #0x1c]` / `str r0, [r1]`). */
void api::Background_GetColor(ISwerveObject *po, uint32 *pColor)
{
  const Background *background = static_cast<Background *>((RootInterface *)po->pNative);
  *pColor = background->color;
}

/* ==== 0x0102DAF4  (file offset 0x2DAF4)  swvBackground_GetCropHeight ================================= */
/* JSR-184 1.1, Background.getCropHeight: ISwerveObject slot 27 (+0x6c) of Background (kh_types.h
   SwerveBackgroundVtbl): *pCropHeight = the native object's (po->pNative, less 4 when not NULL) crop
   rectangle height (+0x38, a float: swvBackground_SetCrop converts the int, swvBackground_SetImageValue
   sets it from the image) rounded to an int and clamped to 0 .. 0x7fffffff by swv_RoundToInt32Clamped. No
   error frame; r0 is left the value, hence void. Evidence: 0x0102daf4 - 0x0102db1c (`ldr r0, [r0, #0x38]`,
   `mov r1, #0` / `mvn r2, #0x80000000`, `bl 0x01038644` / `str r0, [r4]`). */
void api::Background_GetCropHeight(ISwerveObject *po, int32 *pCropHeight)
{
  const Background *background = static_cast<Background *>((RootInterface *)po->pNative);
  *pCropHeight = swv::roundToInt32Clamped(background->field_38, 0, 0x7fffffff);
}

/* ==== 0x0102DB20  (file offset 0x2DB20)  swvBackground_GetCropWidth ================================== */
/* JSR-184 1.1, Background.getCropWidth: ISwerveObject slot 26 (+0x68) of Background (kh_types.h
   SwerveBackgroundVtbl): *pCropWidth = the native object's (po->pNative, less 4 when not NULL) crop
   rectangle width (+0x34, a float: swvBackground_SetCrop converts the int, swvBackground_SetImageValue
   sets it from the image) rounded to an int and clamped to 0 .. 0x7fffffff by swv_RoundToInt32Clamped. No
   error frame; r0 is left the value, hence void. Evidence: 0x0102db20 - 0x0102db48 (`ldr r0, [r0, #0x34]`,
   `mov r1, #0` / `mvn r2, #0x80000000`, `bl 0x01038644` / `str r0, [r4]`). */
void api::Background_GetCropWidth(ISwerveObject *po, int32 *pCropWidth)
{
  const Background *background = static_cast<Background *>((RootInterface *)po->pNative);
  *pCropWidth = swv::roundToInt32Clamped(background->field_34, 0, 0x7fffffff);
}

/* ==== 0x0102DB4C  (file offset 0x2DB4C)  swvBackground_GetCropX ====================================== */
/* JSR-184 1.1, Background.getCropX: ISwerveObject slot 24 (+0x60) of Background (kh_types.h
   SwerveBackgroundVtbl): *pCropX = the native object's (po->pNative, less 4 when not NULL) crop rectangle
   X offset (+0x2c, a float: swvBackground_SetCrop converts the int, swvBackground_SetImageValue sets it
   from the image) rounded to an int and clamped to the int32 range by swv_RoundToInt32Clamped. No error
   frame; r0 is left the value, hence void. Evidence: 0x0102db4c - 0x0102db74 (`ldr r0, [r0, #0x2c]`, `mov
   r1, #0x80000000` / `mvn r2, #0x80000000`, `bl 0x01038644` / `str r0, [r4]`). */
void api::Background_GetCropX(ISwerveObject *po, int32 *pCropX)
{
  const Background *background = static_cast<Background *>((RootInterface *)po->pNative);
  *pCropX = swv::roundToInt32Clamped(background->cropRectangle, -0x7fffffff - 1, 0x7fffffff);
}

/* ==== 0x0102DB78  (file offset 0x2DB78)  swvBackground_GetCropY ====================================== */
/* JSR-184 1.1, Background.getCropY: ISwerveObject slot 25 (+0x64) of Background (kh_types.h
   SwerveBackgroundVtbl): *pCropY = the native object's (po->pNative, less 4 when not NULL) crop rectangle
   Y offset (+0x30, a float: swvBackground_SetCrop converts the int, swvBackground_SetImageValue sets it
   from the image) rounded to an int and clamped to the int32 range by swv_RoundToInt32Clamped. No error
   frame; r0 is left the value, hence void. Evidence: 0x0102db78 - 0x0102dba0 (`ldr r0, [r0, #0x30]`, `mov
   r1, #0x80000000` / `mvn r2, #0x80000000`, `bl 0x01038644` / `str r0, [r4]`). */
void api::Background_GetCropY(ISwerveObject *po, int32 *pCropY)
{
  const Background *background = static_cast<Background *>((RootInterface *)po->pNative);
  *pCropY = swv::roundToInt32Clamped(background->field_30, -0x7fffffff - 1, 0x7fffffff);
}

/* ==== 0x0102DBA4  (file offset 0x2DBA4)  swvBackground_GetImage ====================================== */
/* JSR-184 1.1, Background.getImage: ISwerveObject slot 20 (+0x50) of Background (kh_types.h
   SwerveBackgroundVtbl): in an error frame, the native object's (po->pNative, less 4 when not NULL)
   image (+0x20, an Image2D or NULL) wrapped for BREW by swv_WrapObject into *ppImage (the pointer
   passed as its +4 part); returns swv_WrapObject's result, or on an error its result code
   (swv_ErrorToResult). Evidence: 0x0102dba4 - 0x0102dc0c (the frame at sp + 4, `ldr r0, [r0, #0x20]` /
   `addne r0, r0, #4`, `bl 0x01039fb4`). */
int32 api::Background_GetImage(ISwerveObject *po, ISwerveObject **ppImage)
{
  int32 result;
  const Background *background;
  Image2D *theImage;
  ErrorFrame frame;

  result = swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    background = static_cast<Background *>((RootInterface *)po->pNative);
    theImage = background->image;
    result = swv_WrapObject(theImage, ppImage);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x0102DC10  (file offset 0x2DC10)  swvBackground_GetImageModeX ================================= */
/* JSR-184 1.1, Background.getImageModeX: ISwerveObject slot 22 (+0x58) of Background (kh_types.h
   SwerveBackgroundVtbl): *pMode = the native object's (po->pNative, less 4 when not NULL) X image
   repeat mode (+0x24: BORDER 0x20, REPEAT 0x21). No error frame; r0 is left the mode, hence void.
   Evidence: 0x0102dc10 - 0x0102dc24 (`ldr r0, [r0, #0x24]` / `str r0, [r1]`). */
void api::Background_GetImageModeX(ISwerveObject *po, int32 *pMode)
{
  const Background *background = static_cast<Background *>((RootInterface *)po->pNative);
  *pMode = background->imageModeX;
}

/* ==== 0x0102DC28  (file offset 0x2DC28)  swvBackground_GetImageModeY ================================= */
/* JSR-184 1.1, Background.getImageModeY: ISwerveObject slot 23 (+0x5c) of Background (kh_types.h
   SwerveBackgroundVtbl): *pMode = the native object's (po->pNative, less 4 when not NULL) Y image
   repeat mode (+0x28: BORDER 0x20, REPEAT 0x21). No error frame; r0 is left the mode, hence void.
   Evidence: 0x0102dc28 - 0x0102dc3c (`ldr r0, [r0, #0x28]` / `str r0, [r1]`). */
void api::Background_GetImageModeY(ISwerveObject *po, int32 *pMode)
{
  const Background *background = static_cast<Background *>((RootInterface *)po->pNative);
  *pMode = background->imageModeY;
}

/* ==== 0x0102DD50  (file offset 0x2DD50)  swvBackground_IsColorClearEnabled =========================== */
/* JSR-184 1.1, Background.isColorClearEnabled: ISwerveObject slot 28 (+0x70) of Background (kh_types.h
   SwerveBackgroundVtbl): *pEnabled = the low byte of the native object's (po->pNative, less 4 when not
   NULL) colour clear enable (+0x3c, 0 or 1; swv_types.h, Background, on the two being swapped in a
   loaded one). No error frame; r0 is left the word, hence void. Evidence: 0x0102dd50 - 0x0102dd64 (`ldr
   r0, [r0, #0x3c]` / `strb r0, [r1]`). */
void api::Background_IsColorClearEnabled(ISwerveObject *po, uint8 *pEnabled)
{
  const Background *background = static_cast<Background *>((RootInterface *)po->pNative);
  *pEnabled = (uint8)background->colourClear;
}

/* ==== 0x0102DD68  (file offset 0x2DD68)  swvBackground_IsDepthClearEnabled =========================== */
/* JSR-184 1.1, Background.isDepthClearEnabled: ISwerveObject slot 30 (+0x78) of Background (kh_types.h
   SwerveBackgroundVtbl): *pEnabled = the low byte of the native object's (po->pNative, less 4 when not
   NULL) depth clear enable (+0x40, 0 or 1; swv_types.h, Background, on the two being swapped in a
   loaded one). No error frame; r0 is left the word, hence void. Evidence: 0x0102dd68 - 0x0102dd7c (`ldr
   r0, [r0, #0x40]` / `strb r0, [r1]`). */
void api::Background_IsDepthClearEnabled(ISwerveObject *po, uint8 *pEnabled)
{
  const Background *background = static_cast<Background *>((RootInterface *)po->pNative);
  *pEnabled = (uint8)background->depthClearEnables;
}

/* ==== 0x0102DD80  (file offset 0x2DD80)  swvBackground_SetColor ====================================== */
/* JSR-184 1.1, Background.setColor: ISwerveObject slot 19 (+0x4c) of Background (kh_types.h
   SwerveBackgroundVtbl): the native object's (po->pNative, less 4 when not NULL) background colour
   (+0x1c) = argb (0xAARRGGBB; any value, as the spec). No error frame. r0 is left the native object,
   hence void. The game calls it (kh_mod.c, the setBackground command). Evidence: 0x0102dd80 -
   0x0102dd90 (`subne r0, r0, #4`, `str r1, [r0, #0x1c]`). */
void api::Background_SetColor(ISwerveObject *po, uint32 argb)
{
  Background *background = static_cast<Background *>((RootInterface *)po->pNative);
  background->color = argb;
}

/* ==== 0x0102DD94  (file offset 0x2DD94)  swvBackground_SetColorClearEnable =========================== */
/* JSR-184 1.1, Background.setColorClearEnable: ISwerveObject slot 29 (+0x74) of Background (kh_types.h
   SwerveBackgroundVtbl): the native object's (po->pNative, less 4 when not NULL) colour clear enable
   (+0x3c) = 1 when enable is not 0, else 0. No error frame. r0 is left the native object, hence void.
   Evidence: 0x0102dd94 - 0x0102ddac (`cmp r1, #0` / `movne r1, #1`, `str r1, [r0, #0x3c]`). */
void api::Background_SetColorClearEnable(ISwerveObject *po, int32 enable)
{
  Background *background = static_cast<Background *>((RootInterface *)po->pNative);
  background->colourClear = enable != 0;
}

/* ==== 0x0102DDB0  (file offset 0x2DDB0)  swvBackground_SetCrop ======================================= */
/* JSR-184 1.1, Background.setCrop: ISwerveObject slot 33 (+0x84) of Background (kh_types.h
   SwerveBackgroundVtbl): in an error frame, error -1301 (IllegalArgumentException, as the spec says)
   when width or then height is negative, else the native object's (po->pNative, less 4 when not NULL)
   crop rectangle +0x2c .. +0x38 = cropX, cropY, width, height, each converted to a float (swv_fflt);
   returns 0, or on an error its result code (swv_ErrorToResult). height is the fifth argument, on the
   stack. Evidence: 0x0102ddb0 - 0x0102de5c (the frame at sp, `ldr r6, [sp, #0xa8]`, `cmp r5, #0` /
   `movlt r0, sl` / `bllt 0x0102f7e0`, the same for r6, four `bl 0x0103f500` / `str r0, [r4, #0x2c]` ..
   `#0x38`). */
int32 api::Background_SetCrop(ISwerveObject *po, int32 cropX, int32 cropY, int32 width, int32 height)
{
  int32 result = 0;
  int32 error;
  Background *background;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    background = static_cast<Background *>((RootInterface *)po->pNative);
    if (width < 0)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    if (height < 0)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    background->cropRectangle = (float)cropX;
    background->field_30 = (float)cropY;
    background->field_34 = (float)width;
    background->field_38 = (float)height;
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0102DE64  (file offset 0x2DE64)  swvBackground_SetDepthClearEnable =========================== */
/* JSR-184 1.1, Background.setDepthClearEnable: ISwerveObject slot 31 (+0x7c) of Background (kh_types.h
   SwerveBackgroundVtbl): the native object's (po->pNative, less 4 when not NULL) depth clear enable
   (+0x40) = 1 when enable is not 0, else 0. No error frame. r0 is left the native object, hence void.
   Evidence: 0x0102de64 - 0x0102de7c (`cmp r1, #0` / `movne r1, #1`, `str r1, [r0, #0x40]`). */
void api::Background_SetDepthClearEnable(ISwerveObject *po, int32 enable)
{
  Background *background = static_cast<Background *>((RootInterface *)po->pNative);
  background->depthClearEnables = enable != 0;
}

/* ==== 0x0102DE80  (file offset 0x2DE80)  swvBackground_SetImage ====================================== */
/* JSR-184 1.1, Background.setImage: ISwerveObject slot 21 (+0x54) of Background (kh_types.h
   SwerveBackgroundVtbl): in an error frame, the native Background (po->pNative, less 4 when not NULL)
   and the native image (pImage's, less 4; NULL for none, which the spec allows) to
   swvBackground_SetImageValue, which checks the format and resets the crop rectangle; returns 0, or on
   an error its result code (swv_ErrorToResult). Evidence: 0x0102de80 - 0x0102dee8 (the frame at sp,
   `movs r1, r5` / `ldrne r1, [r5, #4]` / `subne r1, r1, #4`, `bl 0x0102412c`). */
int32 api::Background_SetImage(ISwerveObject *po, ISwerveObject *pImage)
{
  int32 result = 0;
  int32 error;
  Background *background;
  Image2D *theImage;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    background = static_cast<Background *>((RootInterface *)po->pNative);
    theImage = (Image2D *)(pImage != NULL ? static_cast<Image2D *>((RootInterface *)pImage->pNative) : NULL);
    background->setImage(theImage);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0102DEEC  (file offset 0x2DEEC)  swvBackground_SetImageMode ================================== */
/* JSR-184 1.1, Background.setImageMode: ISwerveObject slot 32 (+0x80) of Background (kh_types.h
   SwerveBackgroundVtbl): in an error frame, error -1301 (IllegalArgumentException, as the spec says)
   when modeX or then modeY is not BORDER 0x20 or REPEAT 0x21, else the native object's (po->pNative,
   less 4 when not NULL) +0x24 = modeX and +0x28 = modeY; returns 0, or on an error its result code
   (swv_ErrorToResult). Evidence: 0x0102deec - 0x0102df70 (the frame at sp, `sub r0, r4, #0x20` / `cmp
   r0, #1` / `movhi r0, r8` / `blhi 0x0102f7e0` for each, `str r4, [r6, #0x24]` / `str r5, [r6,
   #0x28]`). */
int32 api::Background_SetImageMode(ISwerveObject *po, int32 modeX, int32 modeY)
{
  int32 result = 0;
  int32 error;
  Background *background;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    background = static_cast<Background *>((RootInterface *)po->pNative);
    if ((uint32)(modeX - 0x20) > 1)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    if ((uint32)(modeY - 0x20) > 1)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    background->imageModeX = modeX;
    background->imageModeY = modeY;
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0100E724  (file offset 0x0E724)  swvBackground_Construct =========================================== */
/* The constructor of Background: inlined by the compiler into swvBackground_New (0x0100E724), the 0x44 bytes it allocates;
   written out here as the class constructor the C++ needs (the factory calls it). */
Background::Background()
{
  color = 0;
  image = 0;
  imageModeX = 0x20;
  cropRectangle = 0;
  imageModeY = 0x20;
  field_30 = 0;
  field_34 = 0;
  field_38 = 0;
  colourClear = 1;
  depthClearEnables = 1;
}


}   /* namespace swv */
