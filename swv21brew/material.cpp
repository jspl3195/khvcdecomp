/* material.cpp - Material */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01006FEC  (file offset 0x06FEC)  swvMaterial_Clone =========================================== */
/* GUESS: name. The Material's duplicate (JSR-184 1.1, Object3D.duplicate), slot +0x10 of its engine vtable
   0x01001DF4: a new Material (swvMaterial_New), held on the cleanup stack while the Object3D part is
   copied (swvObject3D_CopyFrom) and the Material's own words: the ambient, diffuse, emissive and specular
   colours (+0x1c .. +0x28), the shininess (+0x2c, a float as uint32 bits) and vertex colour tracking
   (+0x30); then taken off (swv_CleanupPop) and returned (a NULL from swvMaterial_New is written through,
   as in the binary). The class has no CopyFrom of its own: the copy is written out here. Evidence:
   0x01006fec - 0x01007060 (`bl 0x0100e5d4`, `movs r4, r0` / `beq`, `bl 0x0100f8e8` / `bl 0x0101807c`, `bl
   0x01006518`, the six word copies +0x1c .. +0x30, `mov r0, #0` / `beq`, `bl 0x010171a0`, `mov r0, r4`).
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
Object3D *Material::clone()
{
  Material *copy = Material::create();

  if (copy != NULL)
    swv::cleanupStack()->push(copy);
  copy->copyFrom(this);
  copy->ambientColor = ambientColor;
  copy->diffuseColor = diffuseColor;
  copy->emissiveColor = emissiveColor;
  copy->specularColor = specularColor;
  copy->vertexColorTracking = vertexColorTracking;
  copy->shininess = shininess;
  if (copy != NULL)
    swv::cleanupPop(copy);
  return copy;
}

/* ==== 0x0100E5D4  (file offset 0x0E5D4)  swvMaterial_New ============================================= */
/* GUESS: name. The type factory's routine for type 13, the Material (swvFactory_New(13) jumps to it):
   swv_New_2(0x34) (r1 set to 0, which swv_New_2 does not read) and, when that gives an object, its
   constructor written inline: the Object3D part (swvObject3D_Construct), its two engine vtables stored,
   the second 8 bytes past the first (the object's +4, the interface sub-object's) (0x01001DF4,
   0x01001DFC), then JSR-184 1.1, Material()'s defaults: the ambient colour 0x00333333 (+0x1c), the diffuse
   0xFFCCCCCC (+0x20, the literal inverted), the emissive and specular 0 (+0x24, +0x28), and +0x2c / +0x30
   0 (GUESS: the shininess and the vertex colour tracking). The object (NULL too) is returned. Ghidra had
   typed it int *. Evidence: 0x0100e5d4 - 0x0100e630 (`mov r0, #0x34` / `bl 0x0102cbe0` / `movs r4, r0` /
   `beq`, `bl 0x01027c34`, `str r0, [r4]` / `add r0, r0, #8` / `str r0, [r4, #4]`, the literal 0x00333333
   at 0x0100e638 / `mvn r1, r1`, the stores). Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases with the others of its round, the same. */
Material *Material::create()
{
  Material *material = new Material;

  return (Material *)material;
}

/* ==== 0x0100F620  (file offset 0x0F620)  swvMaterial_Color =========================================== */
/* GUESS: name. One colour of a native Material (JSR-184 1.1, Material.getColor), by target: AMBIENT
   (0x400) +0x1c, DIFFUSE (0x800) +0x20, EMISSIVE (0x1000) +0x24, SPECULAR (0x2000) +0x28 (ARGB words; only
   the diffuse keeps its alpha, as the spec says, see swvMaterial_SetColorValue), any other value 0 (the
   -1301, IllegalArgumentException, the spec lists for it is swvMaterial_GetColor's). Evidence: 0x0100f620
   - 0x0100f650 (`cmp r1, #0x400` / `ldreq r0, [r0, #0x1c]` / `bxeq lr`, and so on). Used by
   swvMaterial_GetColor (kh_types.h SwerveMaterialVtbl slot 22), the light setup swvRendererLight_Prepare,
   the lighting swvRenderer_DrawSubmesh and swvRenderer_CollectNode. */
uint32 Material::color(int32 target) const
{
  uint32 colour;

  switch (target) {
  case 0x400:
    colour = ambientColor;
    break;
  case 0x800:
    colour = diffuseColor;
    break;
  case 0x1000:
    colour = emissiveColor;
    break;
  case 0x2000:
    colour = specularColor;
    break;
  default:
    colour = 0;
    break;
  }
  return colour;
}

/* ==== 0x010122F0  (file offset 0x122F0)  swvMaterial_IsAnimatable ==================================== */
/* GUESS: name. A Material's IsAnimatable(property), its engine vtable +0x20
   (swvObject3D_AddAnimationTrackValue, JSR-184 1.1, Object3D.addAnimationTrack, asks it): 1 for the
   properties it adds, SWV_ANIMATED_MATERIAL (ALPHA, AMBIENT_COLOR, DIFFUSE_COLOR, EMISSIVE_COLOR,
   SHININESS, SPECULAR_COLOR), else its base class's answer, swvObject3D_IsAnimatable (1 when that is not
   0). The bit is 1 << (property - 0xff), a register shift: 0 from 32 up. The mask is the properties
   JSR-184 1.1, AnimationTrack's fields give Material. Evidence: 0x010122f0 - 0x0101231c (`sub r2, r1,
   #0xff` / `mov r2, r3, lsl r2`, `ldr r3, [0x01012300]` / `tst r2, r3`, `bl` the base at 0x0101230c with
   r0 and r1 as they came; Ghidra had dropped them). */
int32 Material::isAnimatable(int32 property) const
{
  uint32 shift = ((uint32)property - 0xff) & 0xff;
  int32 animatable;

  if (shift < 32 && ((uint32)1 << shift & SWV_ANIMATED_MATERIAL) != 0)
    animatable = 1;
  else
    animatable = Object3D::isAnimatable(property) != 0;
  return animatable;
}

/* ==== 0x0101DED0  (file offset 0x1DED0)  swvM3G_ReadMaterial ========================================= */
/* M3G file format section 11.15, Material (ObjectType 13): reads the record into the native Material
   material: the Object3D part (swvM3G_ReadObject3D), the ambient (+0x1c), diffuse (+0x20, ColorRGBA: the
   only one with its alpha), emissive (+0x24) and specular (+0x28) colours (swvM3G_ReadColor), the
   shininess (+0x30, Float32, swvM3G_ReadFloat32), error -1202 (the file is bad) unless 0 <= shininess <=
   128 (Material.setShininess's range), and vertexColorTrackingEnabled (+0x2c, a Boolean,
   swvM3G_ReadBoolean). Evidence: 0x0101ded0 - 0x0101df5c (r0 and r1 kept for swvM3G_ReadObject3D: Ghidra
   had dropped them; `bl 0x0103f534` (swv_fcmp_b, flags as a compare; GUESS: unordered sets the carry, as
   __aeabi_cfcmple) / `bcc` the error, `mov r1, #0x43000000` / `bl 0x0103f59c` (swv_fcmp_c) / `bls` past
   it). */
void Material::read(M3GRecord *stream)
{
  Object3D::read(stream);
  stream->readColor((uint8 * ) & ambientColor, 0);
  stream->readColor((uint8 * ) & diffuseColor, 1);
  stream->readColor((uint8 * ) & emissiveColor, 0);
  stream->readColor((uint8 * ) & specularColor, 0);
  shininess = stream->readFloat32();
  if (((shininess) < 0) ||
      !((shininess) <= 128.0f))
    swv::throwError(SWVE_BAD_FILE);
  vertexColorTracking = stream->readBoolean();
}

/* ==== 0x01020948  (file offset 0x20948)  swvMaterial_SetColorValue =================================== */
/* GUESS: name. Sets colours of a native Material (JSR-184 1.1, Material.setColor): targets is an OR of
   AMBIENT 0x400, DIFFUSE 0x800, EMISSIVE 0x1000 and SPECULAR 0x2000, error -1301
   (IllegalArgumentException; swv_Throw, which does not return) when it is 0 or has any other bit;
   each target named gets argb, the ambient, emissive and specular without its alpha (& 0xffffff), the
   diffuse whole (the spec: the alpha is ignored for all but the diffuse colour). Evidence: 0x01020948 -
   0x01020990 (`movs r4, r1` / `beq`, `bics r0, r4, #0x3c00` / `beq`, the error, `bic r0, r6,
   #0xff000000`, a `tst` / `strne` for each target). Only swvMaterial_SetColor (slot 23) calls it. */
void Material::setColor(uint32 targets, uint32 argb)
{
  uint32 rgb;

  if (targets == 0 || (targets & ~0x3c00u) != 0)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  rgb = argb & 0xffffff;
  if ((targets & 0x400) != 0)
    ambientColor = rgb;
  if ((targets & 0x1000) != 0)
    emissiveColor = rgb;
  if ((targets & 0x2000) != 0)
    specularColor = rgb;
  if ((targets & 0x800) != 0)
    diffuseColor = argb;
}

/* ==== 0x010223F0  (file offset 0x223F0)  swvMaterial_SetAnimatedValue ================================ */
/* GUESS: name. Material's engine vtable +0x1c, SetAnimatedValue (as swvObject3D_SetAnimatedValue) for the
   properties SWV_ANIMATED_MATERIAL names, each clamped as JSR-184 1.1, AnimationTrack says: ALPHA 0x100
   (the diffuse colour's alpha) clamped to [0, 1], * 255 + 0.5 (swv_fmul, swv_fadd, swv_ffix) into the byte
   +0x23; AMBIENT_COLOR 0x101, DIFFUSE_COLOR 0x105, EMISSIVE_COLOR 0x106, SPECULAR_COLOR 0x110, the three
   floats to swv_ColourFromFloats (each component clamped to [0, 1], into the colour at +0x1c, +0x20,
   +0x24, +0x28); SHININESS 0x10f clamped to [0, 128] into +0x30; any other to
   swvObject3D_SetAnimatedValue. Evidence: 0x010223f0 - 0x010224f4 (the `cmp` / `sub` chain on the
   property, swv_fcmp_c / swv_fcmp_b against 0, 1.0 and 128.0 (0x43000000), `strb` +0x23, `str` +0x30, `bl
   0x01022acc`, `bl 0x010224fc`). The property is compared signed (`subsge`, `bgt`). Verified against
   the binary under emulation (unicorn, callees stubbed): 4,000 cases, the same. */
void Material::setAnimated(int32 property, int32 components, const float *valuesFloats)
{
  float *values = (float *)valuesFloats;
  uint8 *colour;
  float value = 0;

  if (property == 0x100) {
    if (!(values[0] < 0))
      value = (values[0] > 1.0f) ? 1.0f : values[0];
    ((uint8 *)&diffuseColor)[3] = (uint8)static_cast<int32>(((value * 255.0f) + 0.5f));
    return;
  }
  if (property == 0x10f) {
    if (!(values[0] < 0))
      value = (values[0] > 128.0f) ? 128.0f : values[0];
    shininess = value;
    return;
  }
  if (property == 0x101)
    colour = (uint8 * ) & ambientColor;
  else if (property == 0x105)
    colour = (uint8 * ) & diffuseColor;
  else if (property == 0x106)
    colour = (uint8 * ) & emissiveColor;
  else if (property == 0x110)
    colour = (uint8 * ) & specularColor;
  else {
    Object3D::setAnimated(property, components, valuesFloats);
    return;
  }
  swv::colourFromFloats(colour, values[0], values[1], values[2]);
}

/* ==== 0x01026108  (file offset 0x26108)  swvMaterial_GetType ========================================= */
/* A routine Ghidra has no function for, reached only through the this-adjusting thunk at 0x01001E24 (`sub
   r0, r0, #4` / `b`), slot +0x4 of the Material's second engine vtable 0x01001DFC (the object's +4; its
   first, 0x01001DF4: the destructor swvMaterial_Destroy, slot +0x4 swvM3G_ReadMaterial; the tables stored
   by swvMaterial_New); written from its disassembly (0x01026108 - 0x0102610c). GUESS: name. The Material's
   getType: returns 13 (SWVT_MATERIAL, SwerveObjectType; the M3G ObjectType of the class, M3G file format
   section 12). object is not read. Evidence: `mov r0, #0xd` / `bx lr`. */
int32 Material::getType() const
{
  return SWVT_MATERIAL;
}

/* ==== 0x01029A10  (file offset 0x29A10)  swvMaterial_Destroy ========================================= */
/* GUESS: name. Slot +0x0 of the engine vtable 0x01001DF4: the Material's destructor (its tables stored by
   its constructor). Its two tables stored again (0x01001DF4 at +0, 8 bytes on at +4); the Object3D part
   (swvObject3D_Destroy, deleting 0; Ghidra had added three arguments); then, when deleting is set, the
   object freed (helper_free's second entry, 0x0102990c; a tail jump at 0x01029a48). Returns nothing.
   Evidence: 0x01029a10 - 0x01029a48 (`str r0, [r4]` / `add r0, r0, #8` / `str r0, [r4, #4]`, `mov r1, #0`
   / `bl 0x01029a54`, `cmp r5, #0` / `bne 0x0102990c`; the literal 0x01029a50). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
Material::~Material()
{
}

/* ==== 0x01033A24  (file offset 0x33A24)  swvMaterial_GetColor ======================================== */
/* GUESS: name. ISwerveObject slot 22 (+0x58) of Material (JSR-184 1.1, Material.getColor; kh_types.h
   SwerveMaterialVtbl.GetColor): in an error frame, error -1301 (IllegalArgumentException; swv_Throw,
   which does not return) for a target other than AMBIENT (0x400), DIFFUSE (0x800), EMISSIVE (0x1000) or
   SPECULAR (0x2000), else *pArgb = swvMaterial_Color of the native object (po->pNative, +4, less 4) and
   target; returns 0, or on an error its result code (swv_ErrorToResult). Evidence: 0x01033a24 -
   0x01033aa4 (`cmp r4, #0x400` / `cmpne` 0x800, 0x1000, 0x2000 / `blne 0x0102f7e0`, `bl 0x0100f620`,
   `str r0, [r7]`, r5 the result). */
int32 api::Material_GetColor(ISwerveObject *po, int32 target, uint32 *pArgb)
{
  int32 result = 0;
  int32 error;
  ErrorFrame frame;
  Material *material;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    material = static_cast<Material *>((RootInterface *)po->pNative);
    if (target != 0x400 && target != 0x800 && target != 0x1000 && target != 0x2000)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    *pArgb = material->color(target);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01033AAC  (file offset 0x33AAC)  swvMaterial_GetShininess ==================================== */
/* GUESS: name. ISwerveObject slot 18 (+0x48) of Material (JSR-184 1.1, Material.getShininess;
   kh_types.h SwerveMaterialVtbl.GetShininess): *pShininess = the native object's (po->pNative, less 4
   when not NULL) shininess (+0x30, float bits). Evidence: 0x01033aac - 0x01033ac0 (`ldr r0, [r0, #4]` /
   `subne r0, r0, #4`, `ldr r0, [r0, #0x30]` / `str r0, [r1]`). */
void api::Material_GetShininess(ISwerveObject *po, uint32 *pShininess)
{
  Material *material = static_cast<Material *>((RootInterface *)po->pNative);
  *pShininess = Math::floatBits(material->shininess);
}

/* ==== 0x01033B34  (file offset 0x33B34)  swvMaterial_IsVertexColorTrackingEnabled ==================== */
/* GUESS: name. ISwerveObject slot 20 (+0x50) of Material (JSR-184 1.1,
   Material.isVertexColorTrackingEnabled; kh_types.h SwerveMaterialVtbl.IsVertexColorTrackingEnabled):
   *pEnabled = the native object's (po->pNative, less 4 when not NULL) vertex colour tracking flag
   (+0x2c), its low byte. Evidence: 0x01033b34 - 0x01033b48 (`ldr r0, [r0, #0x2c]` / `strb r0, [r1]`). */
void api::Material_IsVertexColorTrackingEnabled(ISwerveObject *po, uint8 *pEnabled)
{
  Material *material = static_cast<Material *>((RootInterface *)po->pNative);
  *pEnabled = (uint8)material->vertexColorTracking;
}

/* ==== 0x01033B4C  (file offset 0x33B4C)  swvMaterial_SetColor ======================================== */
/* GUESS: name. ISwerveObject slot 23 (+0x5c) of Material (JSR-184 1.1, Material.setColor; kh_types.h
   SwerveMaterialVtbl.SetColor): in an error frame, swvMaterial_SetColorValue(native, targets, argb) on
   the native object (po->pNative, +4, less 4; the targets are checked there); returns 0, or on an
   error its result code (swv_ErrorToResult). Evidence: 0x01033b4c - 0x01033bb0 (`ldr r0, [r7, #4]` /
   `subne r0, r0, #4`, r1 / r2 the targets and the colour, `bl 0x01020948`, r4 the result). */
int32 api::Material_SetColor(ISwerveObject *po, uint32 targets, uint32 argb)
{
  int32 result = 0;
  int32 error;
  ErrorFrame frame;
  Material *material;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    material = static_cast<Material *>((RootInterface *)po->pNative);
    material->setColor(targets, argb);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01033BB4  (file offset 0x33BB4)  swvMaterial_SetShininess ==================================== */
/* GUESS: name. ISwerveObject slot 19 (+0x4c) of Material (JSR-184 1.1, Material.setShininess;
   kh_types.h SwerveMaterialVtbl.SetShininess): in an error frame, the shininess checked by
   swv_CheckFloat (error -1001 for a denormal, an infinity or a NaN) and refused with error -1301
   (IllegalArgumentException, as the spec) unless 0 <= shininess <= 128: swv_fcmp_c(swv_CheckFloat(0),
   shininess) and `bhi` (!FLOAT_LE(0, shininess)), else swv_fcmp_b(swv_CheckFloat(128.0), shininess) and
   `bhs` (FLOAT_GE); then stored in the native object (+0x30). Returns 0, or on an error its result code
   (swv_ErrorToResult). Evidence: 0x01033bb4 - 0x01033c48 (`bl swv_CheckFloat` three times, `bl
   swv_fcmp_c` / `bhi`, `mov r0, #0x43000000`, `bl swv_fcmp_b` / `bhs`, `bl swv_Throw`, `str r4, [r6,
   #0x30]`). */
int32 api::Material_SetShininess(ISwerveObject *po, float shininess)
{
  int32 result = 0;
  int32 error;
  Material *material;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    material = static_cast<Material *>((RootInterface *)po->pNative);
    shininess = swv::checkFloat(shininess);
    if (!(0 <= shininess) ||
        !(128.0f >= shininess))
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    material->shininess = shininess;
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01033C50  (file offset 0x33C50)  swvMaterial_SetVertexColorTrackingEnable ==================== */
/* GUESS: name. ISwerveObject slot 21 (+0x54) of Material (JSR-184 1.1,
   Material.setVertexColorTrackingEnable; kh_types.h SwerveMaterialVtbl.SetVertexColorTrackingEnable):
   the native object's (po->pNative, less 4 when not NULL) flag (+0x2c) = enable != 0. Evidence:
   0x01033c50 - 0x01033c68 (`cmp r1, #0` / `movne r1, #1`, `str r1, [r0, #0x2c]`). */
void api::Material_SetVertexColorTrackingEnable(ISwerveObject *po, int32 enable)
{
  Material *material = static_cast<Material *>((RootInterface *)po->pNative);
  material->vertexColorTracking = enable != 0;
}

/* ==== 0x0100E5D4  (file offset 0x0E5D4)  swvMaterial_Construct ============================================= */
/* The constructor of Material: inlined by the compiler into swvMaterial_New (0x0100E5D4), the 0x34 bytes it allocates;
   written out here as the class constructor the C++ needs (the factory calls it). */
Material::Material()
{
  ambientColor = 0x00333333;
  emissiveColor = 0;
  diffuseColor = ~0x00333333;
  specularColor = 0;
  vertexColorTracking = 0;
  shininess = 0;
}


}   /* namespace swv */
