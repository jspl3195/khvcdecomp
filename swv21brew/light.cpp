/* light.cpp - Light */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01007AEC  (file offset 0x07AEC)  swvLight_Clone ============================================== */
/* GUESS: name. The Light's duplicate (JSR-184 1.1, Object3D.duplicate), slot +0x10 of its engine vtable
   0x01002790: a new Light (swvLight_New) held on the cleanup stack while the Node part (swvNode_CopyFrom)
   and the Light's fields are copied: two words of the attenuation from +0x88 (a loop: the constant and
   linear terms), the colour (+0x94), the intensity (+0x98), the spot angle and exponent (+0x9c, +0xa0) and
   the mode (+0xa4); swvNode_RemapAlignment points the copied subtree's alignment references at its own
   nodes; then taken off (swv_CleanupPop) and returned. GUESS, a latent engine bug: the loop stops at 2, so
   the quadratic attenuation (+0x90) is not copied and the copy keeps the constructor's 0 (JSR-184 1.1,
   Object3D.duplicate copies all the attributes). Evidence: 0x01007aec - 0x01007b90 (`bl 0x0100eb7c`, `movs
   r6, r0` / `beq`, `bl 0x0100f8e8` / `bl 0x0101807c`, `bl 0x01006da4`, the loop `ldr r1, [r1, #0x88]` /
   `str r1, [r2, #0x88]` / `cmp r0, #2` / `blt`, the copies +0x94 .. +0xa4, `bl 0x0100f030`, `popeq`, `bl
   0x010171a0`, `mov r0, r6`). Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases, the same. */
Object3D *Light::clone()
{
  Light *copy = Light::create();
  int32 i;

  if (copy != NULL)
    swv::cleanupStack()->push(copy);
  copy->copyFrom(this);
  for (i = 0; i < 2; i++)
    ((uint32 *)&copy->constantAttenuation)[i] = ((const uint32 *)&constantAttenuation)[i];
  copy->colour = colour;
  copy->intensity = intensity;
  copy->spotAngle = spotAngle;
  copy->spotExponent = spotExponent;
  copy->mode = mode;
  remapAlignment(copy, this, copy);
  if (copy != NULL)
    swv::cleanupPop(copy);
  return copy;
}

/* ==== 0x0100EB7C  (file offset 0x0EB7C)  swvLight_New ================================================ */
/* GUESS: name. The type factory's routine for type 12, the Light (swvFactory_New(12) jumps to it):
   swv_New_2(0xac) (r1 set to 0, which swv_New_2 does not read) and, when that gives an object, its
   constructor written inline: the Node part (swvNode_Construct), its two engine vtables stored, the second
   8 bytes past the first (the object's +4, the interface sub-object's) (0x01002790, 0x01002798), then
   JSR-184 1.1, Light()'s defaults (swv_types.h Light): white 0xffffff (+0x94), the intensity 1.0 (+0x98),
   the spot angle 45.0 (+0x9c, 0x42340000) and exponent 0 (+0xa0), DIRECTIONAL 0x81 (+0xa4), +0xa8 1, and
   the attenuation 1, 0, 0 (+0x88 .. +0x90). The object (NULL too) is returned. Ghidra had typed it int *.
   Evidence: 0x0100eb7c - 0x0100ebf0 (`mov r0, #0xac` / `bl 0x0102cbe0` / `movs r4, r0` / `beq`, `bl
   0x01029370`, `str r0, [r4]`, `mvn r1, #0xff000000` / `str r1, [r4, #0x94]`, `add r0, r0, #8` / `str r0,
   [r4, #4]`, `add r0, r1, #0x2b40000` / `str r0, [r4, #0x9c]`, the stores). Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
Light *Light::create()
{
  Light *light = new Light;

  return (Light *)light;
}

/* ==== 0x01012478  (file offset 0x12478)  swvLight_IsAnimatable ======================================= */
/* GUESS: name. A Light's IsAnimatable(property), its engine vtable +0x20
   (swvObject3D_AddAnimationTrackValue, JSR-184 1.1, Object3D.addAnimationTrack, asks it): 1 for the
   properties it adds, SWV_ANIMATED_LIGHT (COLOR, INTENSITY, SPOT_ANGLE, SPOT_EXPONENT), else its base
   class's answer, swvNode_IsAnimatable (1 when that is not 0). The bit is 1 << (property - 0xff), a
   register shift: 0 from 32 up. The mask is the properties JSR-184 1.1, AnimationTrack's fields give
   Light. Evidence: 0x01012478 - 0x010124a4 (`sub r2, r1, #0xff` / `mov r2, r3, lsl r2`, `ldr r3,
   [0x01012488]` / `tst r2, r3`, `bl` the base at 0x01012494 with r0 and r1 as they came; Ghidra had
   dropped them). */
int32 Light::isAnimatable(int32 property) const
{
  uint32 shift = ((uint32)property - 0xff) & 0xff;
  int32 animatable;

  if (shift < 32 && ((uint32)1 << shift & SWV_ANIMATED_LIGHT) != 0)
    animatable = 1;
  else
    animatable = Node::isAnimatable(property) != 0;
  return animatable;
}

/* ==== 0x01013C58  (file offset 0x13C58)  swvLight_SpecularTerm ======================================= */
/* GUESS: name. The specular term of a light (Blinn's half vector): adds to the vertex's colour the light's
   colour (+0x48) scaled (swv_ColourScale) by the specular power, modulated by the specular colour
   (swv_ColourModulate) and summed (swv_ColourAdd). The half vector is direction (the unit vector to the
   light) less the eye vector: the vertex position normalised (swv_Vec3Normalize) when the PolygonMode's
   local camera lighting is on (+0x18, the packed mode, bit 0x200; JSR-184 1.1,
   PolygonMode.setLocalCameraLightingEnable), else (0, 0, -1). Nothing when it faces away from the normal
   (negated for a back side, +0x80; swv_Vec3DotFixed, not above 0), nor unless (s + 1) (n.h)^2 > (s - 3)
   |h|^2 (s the shininess +0x14, halved by swvRendererLight_Prepare; |h|^2 at least 6): the power is
   ((n.h)^2 / |h|^2)^s (swv_SafeDivide64, swv_FixedPower), times factor (the attenuation) unless it is 1.0,
   and only a positive power adds. light is a light list entry (0x90 bytes, swvLightEntry_Set;
   swvLight_Shade calls the routine its +0 holds). vertex is the vertex's shading record (the renderer's
   +0x9c4 + v * 0x5c; swvRenderer_DrawSubmesh): words 0 - 2 the colour summed, 3 - 5 the diffuse colour
   (+0xc), 6 - 8 the specular (+0x18), 9 - 11 the eye-space position (+0x24), 12 / 13 its scale and
   exponent (+0x30 / +0x34, swvVertexStage_EyeVertex), word 17 the normal (+0x44, a pointer). Callers: the
   DIRECTIONAL, OMNI and SPOT terms. Returns nothing. Evidence: 0x01013c58 - 0x01013e80 (`ldr r0, [r0,
   #0x18]` / `tst r0, #0x200` / `bl 0x01026468`, `ldr r0, [pc, #0x1c4]` 0xffff0000, the three `sub`, `ldr
   r5, [r4, #0x80]` / the `rsb`s, `bl 0x0102c868` / `pople`, the three `smull` / `adds` / `adc`, `smull r0,
   r1, r7, r7`, `add r0, r7, #0x10000`, `movlt r5, #6`, `sub r0, r7, #0x30000`, `cmp sl, r0` / `pople`, `bl
   0x0102ed54`, `bl 0x010390ac`, `cmp sb, #0x10000`, `bl 0x0100efe4` / `bl 0x01027538` / `bl 0x0102793c`).
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same (four
   logged apart only because a factor, 0xf7fff, falls in the host test's stack range). */
void Light::specularTerm(int32 *vertex, const int32 *direction, int32 factor)
{
  const Vec3 *normal = (Vec3 *)(*(const int32 **)(vertex + 17));
  int32 eye[3];
  int32 half[3];
  int32 term[3];
  int64 sum;
  int64 product;
  int32 dot;
  int32 lengthSquared;
  int32 dotSquared;
  int32 lit;
  int32 power;
  int32 i;

  eye[0] = 0;
  eye[1] = 0;
  eye[2] = 0;
  if ((field_18 & 0x200) != 0) {
    eye[0] = vertex[9];
    eye[1] = vertex[10];
    eye[2] = vertex[11];
    swv::vec3Normalize((Vec3 *)eye);
  }
  else
    eye[2] = (int32)0xffff0000;
  for (i = 0; i < 3; i++)
    half[i] = direction[i] - eye[i];
  if (cachedNodeToWorldMatrix.flags != 0) {
    for (i = 0; i < 3; i++)
      term[i] = Math::floatBits(-(&normal->x)[i]);
    normal = (Vec3 *)term;
  }
  dot = (int32)(uint32)swv::vec3DotFixed((const Vec3 *)half, normal);
  if (dot <= 0)
    return;
  sum = (int64)(int32)(half[0]) * (int32)(half[0]);
  for (i = 1; i < 3; i++) {
    product = (int64)(int32)(half[i]) * (int32)(half[i]);
    sum = product + sum;
  }
  lengthSquared = (int32)(sum >> 16);
  product = (int64)(int32)(dot) * (int32)(dot);
  dotSquared = (int32)(product >> 16);
  product = (int64)(int32)((uint8 *)userParameters + 0x10000) * (int32)(dotSquared);
  lit = (int32)(product >> 16);
  if (lengthSquared < 6)
    lengthSquared = 6;
  product = (int64)(int32)((uint8 *)userParameters - 0x30000) * (int32)(lengthSquared);
  if (lit <= (int32)(product >> 16))
    return;
  power = swv::fixedPower((int32)(uint32)swv::safeDivide64((uint32)dotSquared << 16, (int32)((uint32)(dotSquared >> 31) << 16 | (uint32)dotSquared >> 16), (uint32)lengthSquared, lengthSquared >> 31), (int32)userParameters);
  if (factor != 0x10000) {
    product = (int64)(int32)(factor) * (int32)(power);
    power = (int32)(product >> 16);
  }
  if (power > 0) {
    for (i = 0; i < 3; i++)
      term[i] = ((int32 *)&cachedNodeToWorldMatrix.m[2])[i];
    swv::colourScale(term, power);
    swv::colourModulate(term, vertex + 6);
    swv::colourAdd(vertex, term);
  }
}

/* ==== 0x0101F9F8  (file offset 0x1F9F8)  swvM3G_ReadLight ============================================ */
/* M3G file format section 11.13, Light (ObjectType 12): reads the record into the native Light light: the
   Node part (swvM3G_ReadNode), the attenuations constant, linear and quadratic (+0x88, +0x8c, +0x90,
   Float32s, swvM3G_ReadFloat32), error -1202 (the file is bad) when one is negative or all three are 0 (as
   Light.setAttenuation); the colour (+0x94, ColorRGB, swvM3G_ReadColor), the mode (+0xa4: AMBIENT 0x80 ..
   SPOT 0x83, swvM3G_ReadByteInRange), the intensity (+0x98), the spot angle (+0x9c, 0 .. 90, else -1202)
   and the spot exponent (+0xa0, 0 .. 128, else -1202), as Light.setSpotAngle / setSpotExponent. Evidence:
   0x0101f9f8 - 0x0101fb1c (r0 and r1 kept for swvM3G_ReadNode: Ghidra had dropped them; `bl 0x0103f534`
   (swv_fcmp_b) / `movcs` / `blcs` the chain, `blcc` the error; `bl 0x0103f428` (swv_fcmp_a, equality) /
   `moveq` / `bleq`; for the spot values `bcc` and, after swv_fcmp_c, `bls` past the error; GUESS: an
   unordered compare sets the carry, as __aeabi_cfcmple; swvM3G_ReadFloat32 refuses NaNs anyway). */
void Light::read(M3GRecord *stream)
{
  Node::read(stream);
  constantAttenuation = stream->readFloat32();
  linearAttenuation = stream->readFloat32();
  quadraticAttenuation = stream->readFloat32();
  if (((constantAttenuation) < 0) ||
      ((linearAttenuation) < 0) ||
      ((quadraticAttenuation) < 0))
    swv::throwError(SWVE_BAD_FILE);
  if (((constantAttenuation) == 0) &&
      ((linearAttenuation) == 0) &&
      ((quadraticAttenuation) == 0))
    swv::throwError(SWVE_BAD_FILE);
  stream->readColor((uint8 * ) & colour, 0);
  mode = stream->readByteInRange(0x7f, 0x84);
  intensity = stream->readFloat32();
  spotAngle = stream->readFloat32();
  if (((spotAngle) < 0) ||
      !((spotAngle) <= 90.0f))
    swv::throwError(SWVE_BAD_FILE);
  spotExponent = stream->readFloat32();
  if (((spotExponent) < 0) ||
      !((spotExponent) <= 128.0f))
    swv::throwError(SWVE_BAD_FILE);
}

/* ==== 0x0102023C  (file offset 0x2023C)  swvLight_SetAttenuationValue ================================ */
/* JSR-184 1.1, Light.setAttenuation, native: error -1301 (IllegalArgumentException) when all three
   coefficients are zero (swv_fcmp_a and `beq` on each in turn: FLOAT_EQ(x, 0), +0 and -0 alike), else
   stores them (floats, their bits) at +0x88 / +0x8c / +0x90 (swv_types.h, Light); the negative check is
   the caller's, swvLight_SetAttenuation (slot 56), its only caller. Evidence: 0x0102023c - 0x01020288
   (`bl` 0x0103f428, `moveq` / `bleq` twice, `ldreq` / `bleq` the error, `add r0, r4, #0x88` / `stm r0,
   {r5, r6, r7}`). */
void Light::setAttenuation(float constant, float linear, float quadratic)
{
  if ((constant == 0) && (linear == 0) &&
      (quadratic == 0))
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  constantAttenuation = constant;
  linearAttenuation = linear;
  quadraticAttenuation = quadratic;
}

/* ==== 0x01020998  (file offset 0x20998)  swvLight_SetColorValue ====================================== */
/* JSR-184 1.1, Light.setColor, native: a routine Ghidra has no function for, reached only by
   swvLight_SetColor's tail jump (0x01033104): stores the colour's low 24 bits (the spec: the high 8
   bits are ignored) at +0x94 and sets +0xa8 (swv_types.h, Light: set by every setter). Evidence:
   0x01020998 - 0x010209a8 (`bic r1, r1, #0xff000000`, `str r1, [r0, #0x94]`, `mov r1, #1` / `str r1,
   [r0, #0xa8]`, `bx lr`). */
void Light::setColor(uint32 color)
{
  colour = color & 0xffffff;
  field_a8 = 1;
}

/* ==== 0x01021B6C  (file offset 0x21B6C)  swvLight_SetIntensityValue ================================== */
/* JSR-184 1.1, Light.setIntensity: stores the intensity (+0x98, a float's bits) of the Light light,
   with no check (the spec: "may be negative or zero"; the colour is multiplied by it before lighting).
   Then +0xa8 set (GUESS: changed), as every Light setter does. swvLight_SetIntensity (BREW slot 48)
   runs swv_CheckFloat on it first. Evidence: 0x01021b6c - 0x01021b78 (`str r1, [r0, #0x98]`, `mov r1,
   #1` / `str r1, [r0, #0xa8]`). */
void Light::setIntensity(float intensity)
{
  this->intensity = intensity;
  field_a8 = 1;
}

/* ==== 0x01021EC8  (file offset 0x21EC8)  swvLight_SetModeValue ======================================= */
/* JSR-184 1.1, Light.setMode: stores the mode (+0xa4: AMBIENT 0x80, DIRECTIONAL 0x81, OMNI 0x82, SPOT
   0x83) of the Light light, unchecked. Then +0xa8 set (GUESS: changed), as every Light setter does.
   swvLight_SetMode (BREW slot 44) refuses any other value first (-1301, IllegalArgumentException, as
   the spec). Evidence: 0x01021ec8 - 0x01021ed4 (`str r1, [r0, #0xa4]`, `mov r1, #1` / `str r1, [r0,
   #0xa8]`). */
void Light::setMode(int32 mode)
{
  this->mode = mode;
  field_a8 = 1;
}

/* ==== 0x0102282C  (file offset 0x2282C)  swvLight_SetAnimatedValue =================================== */
/* GUESS: name. The Light's SetAnimatedValue (as swvObject3D_SetAnimatedValue): COLOR 0x102 to
   swv_ColourFromFloats (the colour bytes +0x94), INTENSITY 0x109 into +0x98 (not clamped), SPOT_ANGLE
   0x111 into +0x9c clamped to [0, 90] and SPOT_EXPONENT 0x112 into +0xa0 clamped to [0, 128] (JSR-184 1.1,
   AnimationTrack.SPOT_ANGLE / SPOT_EXPONENT), then +0xa8 set (GUESS: the Light changed); any other
   property to swvNode_SetAnimatedValue (a tail jump; +0xa8 not set). Ghidra had pasted
   swvNode_SetAnimatedValue into it (ghidra_scripts/CreateHandWrittenFunctions.java marks the jump,
   0x01022888, a tail call). Evidence: 0x0102282c - 0x010228f8 (`subs ip, ip, #2` / `add r0, r5, #0x94` /
   `bl 0x01022acc`, `subs ip, ip, #9` / `streq r0, [r5, #0x98]`, `subs ip, ip, #0x11` with r7 the literal
   90.0, `subs ip, ip, #0x12` / `mov r7, #0x43000000` / `bne 0x0102277c`, `bl 0x0103f59c` / `blo`, `bl
   0x0103f534` / `ldrls r6, [r4]` / `movhi r6, r7`, `str r6, [r5, #0xa0]` / `[r5, #0x9c]`, `mov r0, #1` /
   `str r0, [r5, #0xa8]`). Verified against the binary under emulation (unicorn, callees stubbed): 6,000
   cases, the same. */
void Light::setAnimated(int32 property, int32 components, const float *valuesFloats)
{
  Vec3 *values = (Vec3 *)valuesFloats;
  float value = 0;

  if (property == 0x102)
    swv::colourFromFloats((uint8 * ) & colour, values->x, values->y, values->z);
  else if (property == 0x109)
    intensity = values->x;
  else if (property == 0x111) {
    if (!(values->x < 0))
      value = (values->x > 90.0f) ? 90.0f : values->x;
    spotAngle = value;
  }
  else if (property == 0x112) {
    if (!(values->x < 0))
      value = (values->x > 128.0f) ? 128.0f : values->x;
    spotExponent = value;
  }
  else {
    Node::setAnimated(property, components, (const float *)valuesFloats);
    return;
  }
  field_a8 = 1;
}

/* ==== 0x010230F8  (file offset 0x230F8)  swvLight_SetScopeValue ====================================== */
/* A routine Ghidra has no function for (ghidra_scripts/CreateHandWrittenFunctions.java creates it),
   reached through slot +0x28 of the Light's first engine vtable, 0x01002790 (an earlier reading had it
   at +0x20 of a table at 0x010027D8: those words are the World's first table, 0x010027D0, read from the
   wrong start); written from its disassembly (0x010230f8 - 0x01023104). GUESS: name. The Light's
   SetScope (as swvNode_SetScopeValue): the scope into +0x2c, then +0xa8 set, as every Light setter does
   (GUESS: changed; a Light lights only the nodes its scope shares a bit with, JSR-184 1.1,
   Node.setScope: the scope "is used to limit the set of nodes that are taken into account in rendering,
   lighting and picking", so its new scope changes the lighting). Evidence: `str r1, [r0, #0x2c]` / `mov
   r1, #1` / `str r1, [r0, #0xa8]` / `bx lr`. */
void Light::setScope(int32 scope)
{
  this->scope = scope;
  field_a8 = 1;
}

/* ==== 0x0102327C  (file offset 0x2327C)  swvLight_SetSpotAngleValue ================================== */
/* JSR-184 1.1, Light.setSpotAngle: stores the spot cone angle (+0x9c, a float's bits, degrees) of the
   Light light, unchecked. Then +0xa8 set (GUESS: changed), as every Light setter does.
   swvLight_SetSpotAngle (BREW slot 50) refuses one outside [0, 90] first (-1301,
   IllegalArgumentException, as the spec). Evidence: 0x0102327c - 0x01023288 (`str r1, [r0, #0x9c]`,
   `mov r1, #1` / `str r1, [r0, #0xa8]`). */
void Light::setSpotAngle(float angle)
{
  spotAngle = angle;
  field_a8 = 1;
}

/* ==== 0x0102328C  (file offset 0x2328C)  swvLight_SetSpotExponentValue =============================== */
/* JSR-184 1.1, Light.setSpotExponent: stores the spot exponent (+0xa0, a float's bits) of the Light
   light, unchecked. Then +0xa8 set (GUESS: changed), as every Light setter does.
   swvLight_SetSpotExponent (BREW slot 52) refuses one outside [0, 128] first (-1301,
   IllegalArgumentException, as the spec). Evidence: 0x0102328c - 0x01023298 (`str r1, [r0, #0xa0]`,
   `mov r1, #1` / `str r1, [r0, #0xa8]`). */
void Light::setSpotExponent(float exponent)
{
  spotExponent = exponent;
  field_a8 = 1;
}

/* ==== 0x010261D0  (file offset 0x261D0)  swvLight_GetType ============================================ */
/* A routine Ghidra has no function for, reached only through the this-adjusting thunk at 0x010027C8 (`sub
   r0, r0, #4` / `b`), slot +0x4 of the Light's second engine vtable 0x01002798 (the object's +4; its
   first, 0x01002790: the destructor swvLight_Destroy, slot +0x4 swvM3G_ReadLight; the tables stored by
   swvLight_New); written from its disassembly (0x010261d0 - 0x010261d4). GUESS: name. The Light's getType:
   returns 12 (SWVT_LIGHT, SwerveObjectType; the M3G ObjectType of the class, M3G file format section 12).
   object is not read. Evidence: `mov r0, #0xc` / `bx lr`. */
int32 Light::getType() const
{
  return SWVT_LIGHT;
}

/* ==== 0x0102C338  (file offset 0x2C338)  swvLight_Destroy ============================================ */
/* GUESS: name. The Light's destructor (slot +0x0 of its engine vtable 0x01002790; its tables stored by
   swvLight_New). Its two tables stored again (0x01002790 at +0, 8 bytes on at +4); it holds no objects of
   its own (its scope and attributes are plain values); then the Node part (swvNode_Destroy, deleting 0)
   and, when deleting is set, the object freed (helper_free's second entry, 0x0102990c; a tail jump at
   0x0102c370). Evidence: 0x0102c338 - 0x0102c374 (`str r0, [r4]` / `add r0, r0, #8` / `str r0, [r4, #4]`,
   `bl 0x0102c1dc` with r1 0, `cmp r5, #0` / `bne 0x0102990c`; the literal 0x0102c378). Verified against
   the binary under emulation (unicorn, callees stubbed): 4,000 cases with the other eleven, the same.
   Ghidra had given it, and the Node call, two more arguments. */
Light::~Light()
{
}

/* ==== 0x01032E58  (file offset 0x32E58)  swvLight_GetColor =========================================== */
/* JSR-184 1.1, Light.getColor: ISwerveObject slot 45 (+0xb4) of Light (swv_InitVtbl_Light's
   pVtbl[0x2d]): *pColor = the native object (po->pNative, +4, less 4)'s the colour (0x00RRGGBB) (+0x94,
   the low 24 bits; swv_types.h, Light). Evidence: 0x01032e58 - 0x01032e70 (`ldr r0, [r0, #4]` / `subne
   r0, r0, #4`, `ldr r0, [r0, #0x94]` / `bic r0, r0, #0xff000000` / `str r0, [r1]`). */
void api::Light_GetColor(ISwerveObject *po, uint32 *pColor)
{
  const Light *light = static_cast<Light *>((RootInterface *)po->pNative);
  *pColor = light->colour & 0xffffff;
}

/* ==== 0x01032E74  (file offset 0x32E74)  swvLight_GetConstantAttenuation ============================= */
/* JSR-184 1.1, Light.getConstantAttenuation: ISwerveObject slot 53 (+0xd4) of Light
   (swv_InitVtbl_Light's pVtbl[0x35]): *pConstant = the native object (po->pNative, +4, less 4)'s
   constant attenuation coefficient (+0x88, a float, its bits; swv_types.h, Light). Evidence: 0x01032e74
   - 0x01032e88 (`ldr r0, [r0, #4]` / `subne r0, r0, #4`, `ldr r0, [r0, #0x88]` / `str r0, [r1]`). */
void api::Light_GetConstantAttenuation(ISwerveObject *po, uint32 *pConstant)
{
  const Light *light = static_cast<Light *>((RootInterface *)po->pNative);
  *pConstant = Math::floatBits(light->constantAttenuation);
}

/* ==== 0x01032E8C  (file offset 0x32E8C)  swvLight_GetIntensity ======================================= */
/* JSR-184 1.1, Light.getIntensity: ISwerveObject slot 47 (+0xbc) of Light (swv_InitVtbl_Light's
   pVtbl[0x2f]): *pIntensity = the native object (po->pNative, +4, less 4)'s the intensity (a float, its
   bits) (+0x98; swv_types.h, Light). Evidence: 0x01032e8c - 0x01032ea0 (`ldr r0, [r0, #4]` / `subne r0,
   r0, #4`, `ldr r0, [r0, #0x98]` / `str r0, [r1]`). */
void api::Light_GetIntensity(ISwerveObject *po, uint32 *pIntensity)
{
  const Light *light = static_cast<Light *>((RootInterface *)po->pNative);
  *pIntensity = Math::floatBits(light->intensity);
}

/* ==== 0x01032EA4  (file offset 0x32EA4)  swvLight_GetLinearAttenuation =============================== */
/* JSR-184 1.1, Light.getLinearAttenuation: ISwerveObject slot 54 (+0xd8) of Light (swv_InitVtbl_Light's
   pVtbl[0x36]): *pLinear = the native object (po->pNative, +4, less 4)'s linear attenuation coefficient
   (+0x8c, a float, its bits; swv_types.h, Light). Evidence: 0x01032ea4 - 0x01032eb8 (`ldr r0, [r0, #4]`
   / `subne r0, r0, #4`, `ldr r0, [r0, #0x8c]` / `str r0, [r1]`). */
void api::Light_GetLinearAttenuation(ISwerveObject *po, uint32 *pLinear)
{
  const Light *light = static_cast<Light *>((RootInterface *)po->pNative);
  *pLinear = Math::floatBits(light->linearAttenuation);
}

/* ==== 0x01032EBC  (file offset 0x32EBC)  swvLight_GetMode ============================================ */
/* JSR-184 1.1, Light.getMode: ISwerveObject slot 43 (+0xac) of Light (swv_InitVtbl_Light's
   pVtbl[0x2b]): *pMode = the native object (po->pNative, +4, less 4)'s the mode (AMBIENT 0x80,
   DIRECTIONAL 0x81, OMNI 0x82, SPOT 0x83) (+0xa4; swv_types.h, Light). Evidence: 0x01032ebc -
   0x01032ed0 (`ldr r0, [r0, #4]` / `subne r0, r0, #4`, `ldr r0, [r0, #0xa4]` / `str r0, [r1]`). */
void api::Light_GetMode(ISwerveObject *po, int32 *pMode)
{
  const Light *light = static_cast<Light *>((RootInterface *)po->pNative);
  *pMode = light->mode;
}

/* ==== 0x01032ED4  (file offset 0x32ED4)  swvLight_GetQuadraticAttenuation ============================ */
/* JSR-184 1.1, Light.getQuadraticAttenuation: ISwerveObject slot 55 (+0xdc) of Light
   (swv_InitVtbl_Light's pVtbl[0x37]): *pQuadratic = the native object (po->pNative, +4, less 4)'s
   quadratic attenuation coefficient (+0x90, a float, its bits; swv_types.h, Light). Evidence:
   0x01032ed4 - 0x01032ee8 (`ldr r0, [r0, #4]` / `subne r0, r0, #4`, `ldr r0, [r0, #0x90]` / `str r0,
   [r1]`). */
void api::Light_GetQuadraticAttenuation(ISwerveObject *po, uint32 *pQuadratic)
{
  const Light *light = static_cast<Light *>((RootInterface *)po->pNative);
  *pQuadratic = Math::floatBits(light->quadraticAttenuation);
}

/* ==== 0x01032EEC  (file offset 0x32EEC)  swvLight_GetSpotAngle ======================================= */
/* JSR-184 1.1, Light.getSpotAngle: ISwerveObject slot 49 (+0xc4) of Light (swv_InitVtbl_Light's
   pVtbl[0x31]): *pAngle = the native object (po->pNative, +4, less 4)'s the spot angle (degrees, a
   float, its bits) (+0x9c; swv_types.h, Light). Evidence: 0x01032eec - 0x01032f00 (`ldr r0, [r0, #4]` /
   `subne r0, r0, #4`, `ldr r0, [r0, #0x9c]` / `str r0, [r1]`). */
void api::Light_GetSpotAngle(ISwerveObject *po, uint32 *pAngle)
{
  const Light *light = static_cast<Light *>((RootInterface *)po->pNative);
  *pAngle = Math::floatBits(light->spotAngle);
}

/* ==== 0x01032F04  (file offset 0x32F04)  swvLight_GetSpotExponent ==================================== */
/* JSR-184 1.1, Light.getSpotExponent: ISwerveObject slot 51 (+0xcc) of Light (swv_InitVtbl_Light's
   pVtbl[0x33]): *pExponent = the native object (po->pNative, +4, less 4)'s the spot exponent (a float,
   its bits) (+0xa0; swv_types.h, Light). Evidence: 0x01032f04 - 0x01032f18 (`ldr r0, [r0, #4]` / `subne
   r0, r0, #4`, `ldr r0, [r0, #0xa0]` / `str r0, [r1]`). */
void api::Light_GetSpotExponent(ISwerveObject *po, uint32 *pExponent)
{
  const Light *light = static_cast<Light *>((RootInterface *)po->pNative);
  *pExponent = Math::floatBits(light->spotExponent);
}

/* ==== 0x0103300C  (file offset 0x3300C)  swvLight_SetAttenuation ===================================== */
/* JSR-184 1.1, Light.setAttenuation: ISwerveObject slot 56 (+0xe0) of Light (swv_InitVtbl_Light's
   pVtbl[0x38]): in an error frame, each coefficient checked by swv_CheckFloat (error -1001 for a
   denormal, an infinity or a NaN) and refused with error -1301 (IllegalArgumentException) when negative
   (swv_fcmp_c(swv_CheckFloat(0), x) and `hi`: !FLOAT_LE(0, x)), then swvLight_SetAttenuationValue
   (which refuses all three zero, as the spec) on the native object (po->pNative, less 4 when not NULL);
   returns 0, or on an error its result code (swv_ErrorToResult). Evidence: 0x0103300c - 0x010330f0 (the
   frame at sp, `bl` 0x0102ed04 on each coefficient then on 0, `bl` 0x0103f59c, `movhi` / `blhi` the
   error, three times; `bl` swvLight_SetAttenuationValue; Ghidra had dropped the swv_TryPush and
   swv_ErrorToResult arguments and made the flags unrelated values). */
int32 api::Light_SetAttenuation(ISwerveObject *po, float constant, float linear, float quadratic)
{
  int32 result = 0;
  int32 error;
  Light *light;
  float zero;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    light = static_cast<Light *>((RootInterface *)po->pNative);
    constant = swv::checkFloat(constant);
    zero = swv::checkFloat(0.0f);
    if (!(zero <= constant))
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    linear = swv::checkFloat(linear);
    zero = swv::checkFloat(0.0f);
    if (!(zero <= linear))
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    quadratic = swv::checkFloat(quadratic);
    zero = swv::checkFloat(0.0f);
    if (!(zero <= quadratic))
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    light->setAttenuation(constant, linear, quadratic);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x010330F8  (file offset 0x330F8)  swvLight_SetColor =========================================== */
/* JSR-184 1.1, Light.setColor: ISwerveObject slot 46 (+0xb8) of Light (swv_InitVtbl_Light's
   pVtbl[0x2e]): swvLight_SetColorValue on the native object (po->pNative, less 4 when not NULL), by a
   tail jump; no error frame, nothing to refuse. Ghidra had run the tail jump's target into this
   function. Evidence: 0x010330f8 - 0x01033104 (`ldr r0, [r0, #4]` / `subne r0, r0, #4`, `b`
   0x01020998). */
void api::Light_SetColor(ISwerveObject *po, uint32 color)
{
  Light *light = static_cast<Light *>((RootInterface *)po->pNative);
  light->setColor(color);
}

/* ==== 0x01033108  (file offset 0x33108)  swvLight_SetIntensity ======================================= */
/* JSR-184 1.1, Light.setIntensity: ISwerveObject slot 48 (+0xc0) of Light (swv_InitVtbl_Light's
   pVtbl[0x30]): in an error frame, the intensity checked by swv_CheckFloat (error -1001 for a denormal,
   an infinity or a NaN; the spec refuses nothing), then swvLight_SetIntensityValue on the native object
   (po->pNative, less 4 when not NULL); returns 0, or on an error its result code (swv_ErrorToResult).
   Evidence: 0x01033108 - 0x01033170 (the frame at sp, `bl` 0x0102ed04, `bl` swvLight_SetIntensityValue;
   Ghidra had dropped the swv_TryPush and swv_ErrorToResult arguments). */
int32 api::Light_SetIntensity(ISwerveObject *po, float intensity)
{
  int32 result = 0;
  int32 error;
  Light *light;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    light = static_cast<Light *>((RootInterface *)po->pNative);
    intensity = swv::checkFloat(intensity);
    light->setIntensity(intensity);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01033174  (file offset 0x33174)  swvLight_SetMode ============================================ */
/* JSR-184 1.1, Light.setMode: ISwerveObject slot 44 (+0xb0) of Light (swv_InitVtbl_Light's
   pVtbl[0x2c]): in an error frame, error -1301 (IllegalArgumentException, as the spec) unless mode is
   AMBIENT 0x80 .. SPOT 0x83 (mode - 0x80 above 3, unsigned), then swvLight_SetModeValue on the native
   object (po->pNative, less 4 when not NULL); returns 0, or on an error its result code
   (swv_ErrorToResult). Evidence: 0x01033174 - 0x010331e4 (the frame at sp, `sub r0, r4, #0x80` / `cmp
   r0, #3`, `ldrhi` / `blhi` the error, `bl` swvLight_SetModeValue; Ghidra had dropped the swv_TryPush
   and swv_ErrorToResult arguments). */
int32 api::Light_SetMode(ISwerveObject *po, int32 mode)
{
  int32 result = 0;
  int32 error;
  Light *light;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    light = static_cast<Light *>((RootInterface *)po->pNative);
    if ((uint32)(mode - 0x80) > 3)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    light->setMode(mode);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x010331EC  (file offset 0x331EC)  swvLight_SetSpotAngle ======================================= */
/* JSR-184 1.1, Light.setSpotAngle: ISwerveObject slot 50 (+0xc8) of Light (swv_InitVtbl_Light's
   pVtbl[0x32]): in an error frame, the angle checked by swv_CheckFloat (error -1001 for a denormal, an
   infinity or a NaN) and refused with error -1301 (IllegalArgumentException, as the spec) unless 0 <=
   angle <= 90: swv_fcmp_c(swv_CheckFloat(0), angle) and `bhi` (!FLOAT_LE(0, angle)), else
   swv_fcmp_b(swv_CheckFloat(90.0), angle) and `bhs` past the error (FLOAT_GE(90.0, angle)), then
   swvLight_SetSpotAngleValue on the native object (po->pNative, less 4 when not NULL); returns 0, or on
   an error its result code (swv_ErrorToResult). Evidence: 0x010331ec - 0x01033288 (the frame at sp,
   `bl` 0x0102ed04 on the angle, then on 0, `bl` 0x0103f59c / `bhi` the error, `ldr r0` FLOAT_90 / `bl`
   0x0102ed04, `bl` 0x0103f534 / `bhs` past it, `bl` swvLight_SetSpotAngleValue; Ghidra had dropped the
   swv_TryPush and swv_ErrorToResult arguments). */
int32 api::Light_SetSpotAngle(ISwerveObject *po, float angle)
{
  int32 result = 0;
  int32 error;
  Light *light;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    light = static_cast<Light *>((RootInterface *)po->pNative);
    angle = swv::checkFloat(angle);
    if (!(0 <= angle) ||
        !(90.0f >= angle))
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    light->setSpotAngle(angle);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01033294  (file offset 0x33294)  swvLight_SetSpotExponent ==================================== */
/* JSR-184 1.1, Light.setSpotExponent: ISwerveObject slot 52 (+0xd0) of Light (swv_InitVtbl_Light's
   pVtbl[0x34]): in an error frame, the exponent checked by swv_CheckFloat (error -1001 for a denormal,
   an infinity or a NaN) and refused with error -1301 (IllegalArgumentException, as the spec) unless 0
   <= exponent <= 128: swv_fcmp_c(swv_CheckFloat(0), exponent) and `bhi` (!FLOAT_LE(0, exponent)), else
   swv_fcmp_b(swv_CheckFloat(128.0, 0x43000000), exponent) and `bhs` past the error (FLOAT_GE(128.0,
   exponent)), then swvLight_SetSpotExponentValue on the native object (po->pNative, less 4 when not
   NULL); returns 0, or on an error its result code (swv_ErrorToResult). Evidence: 0x01033294 -
   0x01033330 (the frame at sp, `bl` 0x0102ed04 on the exponent, then on 0, `bl` 0x0103f59c / `bhi` the
   error, `mov r0, #0x43000000` / `bl` 0x0102ed04, `bl` 0x0103f534 / `bhs` past it, `bl`
   swvLight_SetSpotExponentValue; Ghidra had dropped the swv_TryPush and swv_ErrorToResult arguments). */
int32 api::Light_SetSpotExponent(ISwerveObject *po, float exponent)
{
  int32 result = 0;
  int32 error;
  Light *light;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    light = static_cast<Light *>((RootInterface *)po->pNative);
    exponent = swv::checkFloat(exponent);
    if (!(0 <= exponent) ||
        !(128.0f >= exponent))
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    light->setSpotExponent(exponent);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0100EB7C  (file offset 0x0EB7C)  swvLight_Construct ================================================ */
/* The constructor of Light: inlined by the compiler into swvLight_New (0x0100EB7C), the 0xac bytes it allocates;
   written out here as the class constructor the C++ needs (the factory calls it). */
Light::Light()
{
  colour = 0xffffff;
  spotAngle = 45.0f;
  spotExponent = 0;
  mode = 0x81;
  intensity = 1.0f;
  field_a8 = 1;
  linearAttenuation = 0;
  constantAttenuation = 1.0f;
  quadraticAttenuation = 0;
}


}   /* namespace swv */
