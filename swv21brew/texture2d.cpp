/* texture2d.cpp - Texture2D */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01007164  (file offset 0x07164)  swvTexture2D_Clone ========================================== */
/* GUESS: name. The Texture2D's duplicate (JSR-184 1.1, Object3D.duplicate), slot +0x10 of its engine
   vtable 0x01001F10: a new Texture2D (swv_New_2(0x40), swvTexture2D_Construct) held on the cleanup stack
   while the Transformable part is copied (swvTransformable_CopyFrom), the image (+0x2c) taken by reference
   (swv_AssignReference, shared), the wrapping S and T (+0x30, +0x34), the blend colour (+0x24) and the
   blending (+0x28) copied; then taken off (swvCleanupStack_Pop) and returned. GUESS, a latent engine bug:
   the level and image filters (+0x38, +0x3c) are not copied, so the copy keeps the constructor's (JSR-184
   1.1, Object3D.duplicate copies all the attributes). Evidence: 0x01007164 - 0x0100720c (`mov r0, #0x40` /
   `bl 0x0102cbe0`, `blne 0x01027d0c`, `bl 0x0100f8e8` / `bl 0x0101807c`, `bl 0x01006b38`, the `bl
   0x01004848` block for +0x2c, the copies of +0x30, +0x34, +0x24, +0x28 and nothing past +0x34, `popeq`,
   `bl 0x0101715c`, `mov r0, r6`). Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases, the same. */
Object3D *Texture2D::clone()
{
  Texture2D *copy = (Texture2D *)(operator new(0x40));
  Image2D *old;
  Image2D *object;
  Image2D *kept;

  if (copy != NULL)
    new (copy) Texture2D();
  if (copy != NULL)
    swv::cleanupStack()->push(copy);
  copy->copyFrom(this);
  /* the image */
  old = copy->image;
  object = image;
  kept = static_cast<Image2D *>(swv::assignReference(old, object));
  copy->image = kept;
  copy->wrappingS = wrappingS;
  copy->wrappingT = wrappingT;
  copy->blendColor = blendColor;
  copy->blending = blending;
  if (copy != NULL)
    swv::cleanupStack()->pop(copy);
  return copy;
}

/* ==== 0x0100E6B8  (file offset 0x0E6B8)  swvTexture2D_New ============================================ */
/* GUESS: name. The type factory's routine for type 17, the Texture2D (swvFactoryTable_RegisterTypes
   registers it; swvFactory_New(17) jumps to it): a native Texture2D, swv_New_2(0x40) (r1 set to 0, which
   swv_New_2 does not read) and, when that is not NULL, its constructor swvTexture2D_Construct; returns it.
   Ghidra had typed it int. Evidence: 0x0100e6b8 - 0x0100e6d8 (`mov r1, #0` / `mov r0, #0x40` / `bl
   0x0102cbe0`, `movs r4, r0` / `movne r0, r4` / `blne 0x01027d0c`, `mov r0, r4`). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,600 cases with the others of its round, the same.
   */
Texture2D *Texture2D::create()
{
  Texture2D *object = (Texture2D *)(operator new(0x40));

  if (object != NULL)
    new (object) Texture2D();
  return object;
}

/* ==== 0x01011C20  (file offset 0x11C20)  swvTexture2D_Reference ====================================== */
/* GUESS: name. A Texture2D's reference(index) (engine vtable +0x18, walked by swvObject3D_References /
   swvObject3D_AnimateReferences: -1 past the last, -2 meaning the next index gives an engine dynamic array
   of objects (+4 items, +8 count)): its Image2D (+0x2c; JSR-184 1.1, Texture2D.getImage) for index 0, then
   swvObject3D_Reference(index - 1). Evidence: 0x01011c20 - 0x01011c48 (the word stored on the stack, `cmp
   r1, #1` / `ldrlt r0, [sp, r1, lsl #2]`, else `sub r1, r1, #1` / `bl`, r0 returned by `ldmia ..., pc`;
   Ghidra had made it void). */
int32 Texture2D::reference(int32 index) const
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

/* ==== 0x0101232C  (file offset 0x1232C)  swvTexture2D_IsAnimatable =================================== */
/* GUESS: name. A Texture2D's IsAnimatable(property), its engine vtable +0x20
   (swvObject3D_AddAnimationTrackValue, JSR-184 1.1, Object3D.addAnimationTrack, asks it): 1 for the
   properties it adds, SWV_ANIMATED_TEXTURE2D (COLOR), else its base class's answer,
   swvTransformable_IsAnimatable (1 when that is not 0). The bit is 1 << (property - 0xff), a register
   shift: 0 from 32 up. The mask is the properties JSR-184 1.1, AnimationTrack's fields give Texture2D.
   Evidence: 0x0101232c - 0x01012354 (`sub r2, r1, #0xff` / `mov r2, r3, lsl r2`, `tst r2, #0x08`, `bl` the
   base at 0x01012344 with r0 and r1 as they came; Ghidra had dropped them). */
int32 Texture2D::isAnimatable(int32 property) const
{
  uint32 shift = ((uint32)property - 0xff) & 0xff;
  int32 animatable;

  if (shift < 32 && ((uint32)1 << shift & SWV_ANIMATED_TEXTURE2D) != 0)
    animatable = 1;
  else
    animatable = Transformable::isAnimatable(property) != 0;
  return animatable;
}

/* ==== 0x010181E0  (file offset 0x181E0)  swvTexture2D_Nothing ======================================== */
/* Reached only through the Texture2D's engine vtable (0x01001F10, slot +0x2c, the one past its GetType);
   written from its disassembly. GUESS: name. An empty virtual: returns at once (`bx lr`), texture unread.
   Ghidra had no function here (the instruction before swvLightEntry_MatchScale; ghidra_scripts/
   CreateHandWrittenFunctions.java creates it). Evidence: 0x010181e0 (`bx lr`). */
void Texture2D::nothing()
{
}

/* ==== 0x0101E144  (file offset 0x1E144)  swvM3G_ReadTexture2D ======================================== */
/* M3G file format section 11.24, Texture2D (ObjectType 17): the record, on the texture texture and the
   reader stream: the Transformable part (swvM3G_ReadTransformable), the image (an ObjectIndex,
   swvM3G_ReadImageReference with 0: an Image2D or Swerve's type 23) at +0x2c as in Texture2D.setImage
   (swv_AssignReference, a reference assignment on the interface pointers, +4); error -1202 (the file is
   bad) for none, or a width or height (the image's virtual slots +0x24 / +0x28) that is not a power of two
   (swv_IsPowerOfTwo) up to 1024 (JSR-184 1.1, Texture2D(image): NullPointerException /
   IllegalArgumentException); then, in the file's order, the blend colour (+0x24, ColorRGB,
   swvM3G_ReadColor), the blending (+0x28: FUNC_ADD 0xe0 .. FUNC_REPLACE 0xe4), the wrapping S and T (+0x30
   / +0x34: WRAP_CLAMP 0xf0, WRAP_REPEAT 0xf1), the level filter (+0x38: FILTER_BASE_LEVEL 0xd0,
   FILTER_LINEAR, FILTER_NEAREST) and the image filter (+0x3c: FILTER_LINEAR 0xd1, FILTER_NEAREST 0xd2, as
   Texture2D.setFiltering), each a byte swvM3G_ReadByteInRange checks to lie strictly between its two
   bounds. Evidence: 0x0101e144 - 0x0101e27c (r0 and r1 kept for swvM3G_ReadTransformable: Ghidra had
   dropped them; each `blx r1` with r0 = the image reloaded from +0x2c, the width / height in r0 for `bl
   0x01013af8`, `cmp r0, #0x400` / `bgt` the error). */
void Texture2D::read(M3GRecord *stream)
{
  Image2D *old;
  Image2D *theImage;

  Transformable::read(stream);
  old = image;
  theImage = static_cast<Image2D *>((stream->readImageReference(0)));
  theImage = static_cast<Image2D *>(swv::assignReference(old, theImage));
  image = theImage;
  /* engine virtual calls, slots +0x24 (the theImage's width) and +0x28 (its height) */
  if (theImage == NULL ||
      swv::isPowerOfTwo(theImage->getWidth()) == 0 ||
      theImage->getWidth() > 0x400 ||
      swv::isPowerOfTwo(theImage->getHeight()) == 0 ||
      theImage->getHeight() > 0x400)
    swv::throwError(SWVE_BAD_FILE);
  stream->readColor((uint8 * ) & blendColor, 0);
  blending = stream->readByteInRange(0xdf, 0xe5);
  wrappingS = stream->readByteInRange(0xef, 0xf2);
  wrappingT = stream->readByteInRange(0xef, 0xf2);
  levelFilter = stream->readByteInRange(0xcf, 0xd3);
  field_3c = stream->readByteInRange(0xd0, 0xd3);
}

/* ==== 0x01021ABC  (file offset 0x21ABC)  swvTexture2D_SetImageValue ================================== */
/* JSR-184 1.1, Texture2D.setImage(image), native: the image swapped in at +0x2c with the counts of
   references kept (swv_AssignReference, on the objects' +4 parts); then error -1301
   (IllegalArgumentException; a tail jump to swv_Throw, which does not return) unless its width and its
   height (the image's vtable +0x24 / +0x28, each asked twice) are powers of two (swv_IsPowerOfTwo) up to
   1024 (the implementation's maximum; GUESS: getProperties' maxTextureDimension, swvGraphics3D_Property 7
   - 9). A NULL image (-1302, NullPointerException) is refused by its callers, the Texture2D slots
   swvTexture2D_SetImage (33) and swvTexture2D_Init (31, through thunk_swvTexture2D_SetImageValue), before
   they call it. GUESS, a latent engine bug: the image is stored before it is checked, so a texture keeps
   an image it refused. thunk_swvTexture2D_SetImageValue (0x01008064) is a jump here; Ghidra repeated the
   code there. The image's +0x24 / +0x28 are its width and height (the static engine vtables: Image2D's and
   DepthImage's swvImage2D_Width / swvImage2D_Height, ProceduralImage's swvProceduralImage_Width /
   swvProceduralImage_Height). Evidence: 0x01021abc - 0x01021b64 (`addne r1, r1, #4` / `addne r0, r0, #4` /
   `bl 0x01004848` / `subne r0, r0, #4` / `str r0, [r4, #0x2c]`; each `blx r1` with r0 the image, its
   result to `bl 0x01013af8` or `cmp r0, #0x400`; `ldmiale sp!, {r4, pc}`, else `b 0x0102f7e0`; Ghidra had
   dropped the receivers and followed the tail jump into swv_Throw's code). */
void Texture2D::setImage(Image2D *image)
{
  Image2D *previous = this->image;
  Image2D *held;
  int32 vtable;

  held = static_cast<Image2D *>(swv::assignReference(previous, image));
  this->image = held;
  if (swv::isPowerOfTwo(held->getWidth()) == 0
      || (held = this->image, vtable = *(int32 *)held,
          held->getWidth() > 0x400)
      || (held = this->image, vtable = *(int32 *)held,
          swv::isPowerOfTwo(held->getHeight()) == 0)
      || (held = this->image, vtable = *(int32 *)held,
          held->getHeight() > 0x400))
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);   /* the binary: a tail jump */
}

/* ==== 0x01022500  (file offset 0x22500)  swvTexture2D_SetAnimatedValue =============================== */
/* A routine Ghidra had no function for (ghidra_scripts/CreateHandWrittenFunctions.java creates it),
   reached through slot +0x1c of the Texture2D's first engine vtable, 0x01001F10; written from its
   disassembly (0x01022500 - 0x01022518). GUESS: name. The Texture2D's SetAnimatedValue (as
   swvObject3D_SetAnimatedValue): COLOR 0x102, the three floats to swv_ColourFromFloats (each component
   clamped to [0, 1], as JSR-184 1.1, AnimationTrack.COLOR) into the blend colour at +0x24; any other to
   swvTransformable_SetAnimatedValue (both tail jumps). Evidence: `sub ip, r1, #0x100` / `subs ip, ip, #2`
   / `ldmeq r3, {r1, r2, ip}` / `addeq r0, r0, #0x24` / `beq 0x01022acc`, `bne 0x01022694`. */
void Texture2D::setAnimated(int32 property, int32 components, const float *valuesFloats)
{
  Vec3 *values = (Vec3 *)valuesFloats;
  if (property == 0x102)
    swv::colourFromFloats((uint8 * ) & blendColor, values->x, values->y, values->z);
  else
    Transformable::setAnimated(property, components, (const float *)valuesFloats);
}

/* ==== 0x01026120  (file offset 0x26120)  swvTexture2D_GetType ======================================== */
/* A routine Ghidra has no function for, reached only through the this-adjusting thunk at 0x01001F48 (`sub
   r0, r0, #4` / `b`), slot +0x4 of the Texture2D's second engine vtable 0x01001F18 (the object's +4; its
   first, 0x01001F10: the destructor swvTexture2D_Destroy, slot +0x4 swvM3G_ReadTexture2D; the tables
   stored by swvTexture2D_Construct); written from its disassembly (0x01026120 - 0x01026124). GUESS: name.
   The Texture2D's getType: returns 17 (SWVT_TEXTURE2D, SwerveObjectType; the M3G ObjectType of the class,
   M3G file format section 12). object is not read. Evidence: `mov r0, #0x11` / `bx lr`. */
int32 Texture2D::getType() const
{
  return SWVT_TEXTURE2D;
}

/* ==== 0x01027D0C  (file offset 0x27D0C)  swvTexture2D_Construct ====================================== */
/* GUESS: name. The Texture2D constructor (swv_types.h, Texture2D): the Transformable part
   (swvTransformable_Construct; Ghidra had dropped its argument), the tables 0x01001F10 at +0 and 8 bytes
   on at +4; then JSR-184 1.1, Texture2D's defaults: the blending (+0x28) FUNC_MODULATE 0xe3, the level
   filter (+0x38) FILTER_BASE_LEVEL 0xd0, the image filter (+0x3c) FILTER_NEAREST 0xd2, the S and T
   wrapping (+0x30, +0x34) WRAP_REPEAT 0xf1, the blend colour (+0x24) 0 and no image (+0x2c). Evidence:
   0x01027d0c - 0x01027d60 (`mov r4, r0` / `bl 0x01028a7c`, the literal 0x01027d64, the stores in this
   order, `mov r0, r4`). Returns the object (r0; the callers do not read it). Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
Texture2D::Texture2D()
{
  blending = 0xe3;
  levelFilter = 0xd0;
  field_3c = 0xd2;
  blendColor = 0;
  wrappingS = 0xf1;
  image = 0;
  wrappingT = 0xf1;
}

/* ==== 0x01029D74  (file offset 0x29D74)  swvTexture2D_Destroy ======================================== */
/* GUESS: name. The Texture2D's destructor (slot +0x0 of its engine vtable 0x01001F10; its tables stored by
   swvTexture2D_Construct). Its two tables stored again (0x01001F10 at +0, 8 bytes on at +4); its image
   (+0x2c) released (swv_NativeRelease on its +4) when set; then the Transformable part
   (swvTransformable_Destroy, deleting 0) and, when deleting is set, the object freed (helper_free's second
   entry, 0x0102990c; a tail jump at 0x01029dbc). Evidence: 0x01029d74 - 0x01029dc0 (`str r0, [r4]` / `add
   r0, r0, #8` / `str r0, [r4, #4]`, `ldr r0, [r4, #0x2c]` / `addne r0, r0, #4` / `blne 0x01019f28`, `bl
   0x0102a898`, `cmp r5, #0` / `bne 0x0102990c`; the literal 0x01029dc4). Verified against the binary under
   emulation (unicorn, callees stubbed): 4,000 cases with the other eleven, the same. */
Texture2D::~Texture2D()
{
  Image2D *theImage;

  theImage = image;
  if (theImage != NULL)
    swv_NativeRelease(static_cast<RootInterface *>(theImage));
}

/* ==== 0x0103B260  (file offset 0x3B260)  swvTexture2D_GetBlendColor ================================== */
/* JSR-184 1.1, Texture2D.getBlendColor: ISwerveObject slot 36 (+0x90) of Texture2D (kh_types.h
   SwerveTexture2DVtbl.GetBlendColor): *pRGB = the native Texture2D's (po->pNative, less 4 when not
   NULL) blend colour, as stored: swvTexture2D_SetBlendColor keeps the high byte, so it comes back too,
   where the spec has it guaranteed zero (GUESS: an engine deviation; the M3G loader's ColorRGB has
   none) (+0x24; swvM3G_ReadTexture2D and the setter store it). No error frame. Evidence: 0x0103b260 -
   0x0103b274 (`subne r0, r0, #4`, `ldr r0, [r0, #0x24]` / `str r0, [r1]` / `bx lr`). */
void api::Texture2D_GetBlendColor(ISwerveObject *po, uint32 *pRGB)
{
  const Texture2D *texture = static_cast<Texture2D *>((RootInterface *)po->pNative);
  *pRGB = texture->blendColor;
}

/* ==== 0x0103B278  (file offset 0x3B278)  swvTexture2D_GetBlending ==================================== */
/* JSR-184 1.1, Texture2D.getBlending: ISwerveObject slot 34 (+0x88) of Texture2D (kh_types.h
   SwerveTexture2DVtbl.GetBlending): *pFunc = the native Texture2D's (po->pNative, less 4 when not NULL)
   blending function (FUNC_ADD 0xe0 .. FUNC_REPLACE 0xe4) (+0x28; swvM3G_ReadTexture2D and the setter
   store it). No error frame. Evidence: 0x0103b278 - 0x0103b28c (`subne r0, r0, #4`, `ldr r0, [r0,
   #0x28]` / `str r0, [r1]` / `bx lr`). */
void api::Texture2D_GetBlending(ISwerveObject *po, int32 *pFunc)
{
  const Texture2D *texture = static_cast<Texture2D *>((RootInterface *)po->pNative);
  *pFunc = texture->blending;
}

/* ==== 0x0103B290  (file offset 0x3B290)  swvTexture2D_GetImage ======================================= */
/* JSR-184 1.1, Texture2D.getImage: ISwerveObject slot 32 (+0x80) of Texture2D (kh_types.h
   SwerveTexture2DVtbl.GetImage): in an error frame, the native Texture2D's (po->pNative, less 4 when
   not NULL) image (+0x2c; its +4 part, NULL kept) wrapped as a BREW object in *ppo (swv_WrapObject).
   Returns its result, or on an error the error's result code (swv_ErrorToResult). Evidence: 0x0103b290
   - 0x0103b2f8 (`subne r0, r0, #4`, `ldr r0, [r0, #0x2c]` / `addne r0, r0, #4`, `bl 0x01039fb4` with r1
   ppo). */
int32 api::Texture2D_GetImage(ISwerveObject *po, ISwerveObject **ppo)
{
  int32 result;
  int32 error;
  const Texture2D *texture;
  Image2D *theImage;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    texture = static_cast<Texture2D *>((RootInterface *)po->pNative);
    theImage = texture->image;
    result = swv_WrapObject(theImage, ppo);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103B2FC  (file offset 0x3B2FC)  swvTexture2D_GetWrappingS =================================== */
/* JSR-184 1.1, Texture2D.getWrappingS: ISwerveObject slot 38 (+0x98) of Texture2D (kh_types.h
   SwerveTexture2DVtbl.GetWrappingS): *pWrapS = the native Texture2D's (po->pNative, less 4 when not
   NULL) S wrapping (WRAP_CLAMP 0xf0, WRAP_REPEAT 0xf1) (+0x30; swvM3G_ReadTexture2D and the setter
   store it). No error frame. Evidence: 0x0103b2fc - 0x0103b310 (`subne r0, r0, #4`, `ldr r0, [r0,
   #0x30]` / `str r0, [r1]` / `bx lr`). */
void api::Texture2D_GetWrappingS(ISwerveObject *po, int32 *pWrapS)
{
  const Texture2D *texture = static_cast<Texture2D *>((RootInterface *)po->pNative);
  *pWrapS = texture->wrappingS;
}

/* ==== 0x0103B314  (file offset 0x3B314)  swvTexture2D_GetWrappingT =================================== */
/* JSR-184 1.1, Texture2D.getWrappingT: ISwerveObject slot 39 (+0x9c) of Texture2D (kh_types.h
   SwerveTexture2DVtbl.GetWrappingT): *pWrapT = the native Texture2D's (po->pNative, less 4 when not
   NULL) T wrapping (WRAP_CLAMP 0xf0, WRAP_REPEAT 0xf1) (+0x34; swvM3G_ReadTexture2D and the setter
   store it). No error frame. Evidence: 0x0103b314 - 0x0103b328 (`subne r0, r0, #4`, `ldr r0, [r0,
   #0x34]` / `str r0, [r1]` / `bx lr`). */
void api::Texture2D_GetWrappingT(ISwerveObject *po, int32 *pWrapT)
{
  const Texture2D *texture = static_cast<Texture2D *>((RootInterface *)po->pNative);
  *pWrapT = texture->wrappingT;
}

/* ==== 0x0103B3EC  (file offset 0x3B3EC)  swvTexture2D_Init =========================================== */
/* JSR-184 1.1, the Texture2D(image) constructor: ISwerveObject slot 31 (+0x7c) of Texture2D (kh_types.h
   SwerveTexture2DVtbl.Init): in an error frame, a NULL image (its native object, pNative less 4) throws
   -1302 (NullPointerException, as the spec), then thunk_swvTexture2D_SetImageValue(the native
   Texture2D's (po->pNative, less 4 when not NUL), image), which refuses an image that is not a power of
   two up to 1024 (-1301). The other defaults of the spec (wrapping REPEAT, filters BASE_LEVEL /
   NEAREST, blending MODULATE, blend colour 0) are the native constructor's. Returns 0, or on an error
   its result code (swv_ErrorToResult). Evidence: 0x0103b3ec - 0x0103b464 (`movs r0, r5` / `ldrne r0,
   [r5, #4]` / `subne r5, r0, #4` / `cmp r5, #0` / `bleq 0x0102f7e0`, then `ldr r0, [r6, #4]` / `subne
   r0, r0, #4`, `bl 0x01008064`). */
int32 api::Texture2D_Init(ISwerveObject *po, ISwerveObject *pImage)
{
  int32 result = 0;
  int32 error;
  Texture2D *texture;
  Image2D *theImage;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    theImage = (Image2D *)(pImage != NULL ? static_cast<Image2D *>((RootInterface *)pImage->pNative) : NULL);
    if (theImage == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    texture = static_cast<Texture2D *>((RootInterface *)po->pNative);
    texture->setImage(theImage);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103B46C  (file offset 0x3B46C)  swvTexture2D_SetBlendColor ================================== */
/* JSR-184 1.1, Texture2D.setBlendColor: ISwerveObject slot 37 (+0x94) of Texture2D (kh_types.h
   SwerveTexture2DVtbl.SetBlendColor): the native Texture2D's (po->pNative, less 4 when not NULL) blend
   colour (+0x24) = RGB, the whole word: the spec ignores the high (alpha) byte, the engine keeps it
   (swvTexture2D_GetBlendColor returns it). No error frame. Evidence: 0x0103b46c - 0x0103b47c (`subne
   r0, r0, #4`, `str r1, [r0, #0x24]` / `bx lr`). */
void api::Texture2D_SetBlendColor(ISwerveObject *po, uint32 RGB)
{
  Texture2D *texture = static_cast<Texture2D *>((RootInterface *)po->pNative);
  texture->blendColor = RGB;
}

/* ==== 0x0103B480  (file offset 0x3B480)  swvTexture2D_SetBlending ==================================== */
/* JSR-184 1.1, Texture2D.setBlending: ISwerveObject slot 35 (+0x8c) of Texture2D (kh_types.h
   SwerveTexture2DVtbl.SetBlending): in an error frame, -1301 (IllegalArgumentException, as the spec)
   unless func is one of FUNC_ADD 0xe0, FUNC_BLEND 0xe1, FUNC_DECAL 0xe2, FUNC_MODULATE 0xe3,
   FUNC_REPLACE 0xe4 (one unsigned compare), then the native Texture2D's (po->pNative, less 4 when not
   NULL) blending (+0x28) = func. Returns 0, or on an error its result code (swv_ErrorToResult).
   Evidence: 0x0103b480 - 0x0103b4e8 (`subne r6, r0, #4`, `sub r0, r4, #0xe0` / `cmp r0, #4` / `blhi
   0x0102f7e0`, `str r4, [r6, #0x28]`). */
int32 api::Texture2D_SetBlending(ISwerveObject *po, int32 func)
{
  int32 result = 0;
  int32 error;
  Texture2D *texture;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    texture = static_cast<Texture2D *>((RootInterface *)po->pNative);
    if ((uint32)(func - 0xe0) > 4)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    texture->blending = func;
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103B4F0  (file offset 0x3B4F0)  swvTexture2D_SetFiltering =================================== */
/* JSR-184 1.1, Texture2D.setFiltering: ISwerveObject slot 41 (+0xa4) of Texture2D (kh_types.h
   SwerveTexture2DVtbl.SetFiltering): in an error frame, -1301 (IllegalArgumentException, as the spec)
   unless levelFilter is FILTER_BASE_LEVEL 0xd0, FILTER_LINEAR 0xd1 or FILTER_NEAREST 0xd2 (one unsigned
   compare) and imageFilter is FILTER_LINEAR or FILTER_NEAREST; then the native Texture2D's
   (po->pNative, less 4 when not NULL) level filter (+0x38) and image filter (+0x3c). The vtable has no
   getLevelFilter / getImageFilter (the spec's "Since: M3G 1.1" pair). Returns 0, or on an error its
   result code (swv_ErrorToResult). Evidence: 0x0103b4f0 - 0x0103b574 (`sub r0, r5, #0xd0` / `cmp r0,
   #2` / `blhi 0x0102f7e0`, `cmp r4, #0xd1` / `cmpne r4, #0xd2` / `blne 0x0102f7e0`, `str r5, [r6,
   #0x38]!` / `str r4, [r6, #4]`). */
int32 api::Texture2D_SetFiltering(ISwerveObject *po, int32 levelFilter, int32 imageFilter)
{
  int32 result = 0;
  int32 error;
  Texture2D *texture;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    texture = static_cast<Texture2D *>((RootInterface *)po->pNative);
    if ((uint32)(levelFilter - 0xd0) > 2)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    if (imageFilter != 0xd1 && imageFilter != 0xd2)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    texture->levelFilter = levelFilter;
    texture->field_3c = imageFilter;
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103B57C  (file offset 0x3B57C)  swvTexture2D_SetImage ======================================= */
/* JSR-184 1.1, Texture2D.setImage: ISwerveObject slot 33 (+0x84) of Texture2D (kh_types.h
   SwerveTexture2DVtbl.SetImage): in an error frame, a NULL image (its native object, pNative less 4)
   throws -1302 (NullPointerException, as the spec), then swvTexture2D_SetImageValue(the native
   Texture2D's (po->pNative, less 4 when not NUL), image), which refuses an image that is not a power of
   two up to 1024 (-1301). Returns 0, or on an error its result code (swv_ErrorToResult). Evidence:
   0x0103b57c - 0x0103b5f8 (`ldr r0, [r6, #4]` / `subne r6, r0, #4` first, `movs r0, r5` / `ldrne r0,
   [r5, #4]` / `subne r5, r0, #4` / `cmp r5, #0` / `bleq 0x0102f7e0`, `bl 0x01021abc`). */
int32 api::Texture2D_SetImage(ISwerveObject *po, ISwerveObject *pImage)
{
  int32 result = 0;
  int32 error;
  Texture2D *texture;
  Image2D *theImage;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    texture = static_cast<Texture2D *>((RootInterface *)po->pNative);
    theImage = (Image2D *)(pImage != NULL ? static_cast<Image2D *>((RootInterface *)pImage->pNative) : NULL);
    if (theImage == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    texture->setImage(theImage);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103B600  (file offset 0x3B600)  swvTexture2D_SetWrapping ==================================== */
/* JSR-184 1.1, Texture2D.setWrapping: ISwerveObject slot 40 (+0xa0) of Texture2D (kh_types.h
   SwerveTexture2DVtbl.SetWrapping): in an error frame, -1301 (IllegalArgumentException, as the spec)
   unless wrapS and then wrapT are WRAP_CLAMP 0xf0 or WRAP_REPEAT 0xf1 (an unsigned compare each); then
   the native Texture2D's (po->pNative, less 4 when not NULL) S and T wrapping (+0x30 / +0x34). Returns
   0, or on an error its result code (swv_ErrorToResult). Evidence: 0x0103b600 - 0x0103b684 (`sub r0,
   r4, #0xf0` / `cmp r0, #1` / `blhi 0x0102f7e0`, the same on r5, `str r4, [r6, #0x30]` / `str r5, [r6,
   #0x34]`). */
int32 api::Texture2D_SetWrapping(ISwerveObject *po, int32 wrapS, int32 wrapT)
{
  int32 result = 0;
  int32 error;
  Texture2D *texture;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    texture = static_cast<Texture2D *>((RootInterface *)po->pNative);
    if ((uint32)(wrapS - 0xf0) > 1)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    if ((uint32)(wrapT - 0xf0) > 1)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    texture->wrappingS = wrapS;
    texture->wrappingT = wrapT;
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

}   /* namespace swv */
