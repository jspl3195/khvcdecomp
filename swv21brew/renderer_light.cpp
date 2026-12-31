/* renderer_light.cpp - RendererLight */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01012908  (file offset 0x12908)  swvLightEntry_Set =========================================== */
/* GUESS: name. Sets a light list entry (0x90 bytes; swvRenderer_BindLights) from a Light and its
   model-view matrix, and returns whether the light adds anything (also kept at +0x78): it does unless its
   intensity (+0x98) is below the smallest normal float (absolute value, 2^-126; swv_fcmp_b, written with
   common.h's FLOAT_GE) or, for a mode (+0xa4) other than AMBIENT (0x80), all three attenuation terms
   (+0x88 .. +0x90; JSR-184 1.1, Light.setAttenuation) are. A light that adds: +4 set for a mode other than
   AMBIENT, +8 cleared; the colour (+0x48, the Light's RGB +0x94, swv_ColourFromRGB) scaled by the
   intensity (swv_ColourScaleFloat); +0x7c the light's scope (+0x2c); +0, +0x84 and the exponent +0x40
   cleared, the scale +0x44 1.0. DIRECTIONAL (0x81): the direction, the matrix's z axis (words 8 to 10)
   negated (JSR-184 1.1, Light: it shines along -z), normalised (swv_Vec3NormalizeFloat) and made 16.16
   (swvFixedVector_FromFloat) into +0x1c .. +0x24; the term routine +0 swvLight_DirectionalTerm, +0xc
   cleared. OMNI (0x82) and SPOT (0x83; its direction made first, the same way): the position (words 12 to
   14, divided by word 15 unless the matrix's classification, word 16, has bit 1; swv_frdiv) at +0x34 ..
   +0x3c, scaled into range by powers of two: while its largest absolute component is above 127.0 it is
   halved (the exponent +0x40 up, the scale +0x44 halved), while below 0.25 and above 0 it is doubled
   (swv_fcmp_c, FLOAT_LT), and the position multiplied by the scale when the exponent is not 0. A SPOT's
   direction is then made 16.16 into +0x1c, the position into +0x28 .. +0x30 for both; a SPOT keeps its
   cone, the cosine of its angle (+0x9c times pi / 180, swv_f2d / math_cos / swv_d2f) and its exponent
   (+0xa0) in 16.16 (+0x54, +0x58; JSR-184 1.1, Light.setSpotAngle / setSpotExponent), the term routine
   swvLight_SpotTerm, an OMNI's swvLight_OmniTerm; +0xc cleared. Other modes (AMBIENT): +0xc set. Then the
   attenuation (+0x68 .. +0x70, the Light's) unless it is 1, 0, 0 (swv_fcmp_a, FLOAT_EQ): +0x74 set, the
   quadratic term replaced by its square root when not 0 (math_sqrt), the constant term in 16.16 at +0x5c,
   the linear and quadratic ones divided by the position's scale (swv_frdiv), clamped to 32767.0
   (swv_fcmp_b, FLOAT_GT) and in 16.16 at +0x60 / +0x64. The two float literals at 0x01013024 and
   0x01013028 (127.0, pi / 180) are not a double, as an earlier reading had it. Evidence: 0x01012908 -
   0x0101301c (`ldr r0, [r1, #0x98]!` / `ldr r6, [r1, #0xc]`, `mov r7, #0x800000` / `bic r0, r0,
   #0x80000000` / `bl 0x0103f534` four times, `str r0, [r4, #0x78]` / `popeq`, `subs r0, r6, #0x80` /
   `stmib r4, {r0, r8}`, `bic r1, r0, #0xff000000` / `bl 0x010221a0` / `bl 0x01027578`, the mode compares
   0x010129f4 - 0x01012a1c, `eor r0, r0, #0x80000000` / `bl 0x010263e8`, `ldr r0, [sb, #0x40]` / `tst r0,
   #2` / `bl 0x0103f240`, the largest-component loops 0x01012b3c - 0x01012b78 and 0x01012d90 - 0x01012dcc,
   the scaling loops 0x01012b7c - 0x01012c24 and 0x01012dd0 - 0x01012e78, `bl 0x010289b0`, `bl 0x0103ee80`
   / `bl 0x01000550` / `bl 0x0103d3d4`, the three `add r0, pc, r0` / `str r0, [r4]`, the attenuation
   0x01012ef0 - 0x01013010 with `bl 0x01000810`, `ldr r0, [r4, #0x78]`). Verified against the binary under
   emulation (unicorn, every callee stubbed but swvFixedVector_FromFloat, run as compiled): 10000 cases,
   the same. */
int32 RendererLight::set(const Light *light, const Matrix4 *modelView)
{
  int32 mode = light->mode;
  float *position = (float *)((uint32 *)((uint8 *)this + 0x34));
  float direction[3];
  float vector[3];
  float value;
  float largest;
  float factor;
  int32 index;

  field_78 = (value = Math::fabsf(light->intensity), (value >= 1.1754944e-38f)) && (mode == 0x80 || (value = Math::fabsf(light->constantAttenuation), (value >= 1.1754944e-38f)) || (value = Math::fabsf(light->linearAttenuation), (value >= 1.1754944e-38f)) || (value = Math::fabsf(light->quadraticAttenuation), (value >= 1.1754944e-38f)));
  if (field_78 == 0)
    return 0;
  field_04 = mode != 0x80;
  field_08 = 0;
  swv::colourFromRGB((int32 *)((uint8 *)this + 0x48), light->colour & 0xffffff);
  swv::colourScaleFloat((int32 *)((uint8 *)this + 0x48), light->intensity);
  field_7c = light->scope;
  shadeRoutine = 0;
  field_84 = 0;
  field_40 = 0;
  field_44 = 1.0f;
  if (mode == 0x81) {
    direction[0] = -modelView->m[8];
    direction[1] = -modelView->m[9];
    direction[2] = -modelView->m[10];
    swv::vec3NormalizeFloat((Vec3 *)direction);
    swv::fixedVectorFromFloat((int32 *)vector, direction);
    field_1c.x = vector[0];
    field_1c.y = vector[1];
    field_1c.z = vector[2];
    shadeRoutine = &RendererLight::directionalTerm;
    field_0c = 0;
  }
  else if (mode == 0x82 || mode == 0x83) {
    if (mode == 0x83) {
      direction[0] = -modelView->m[8];
      direction[1] = -modelView->m[9];
      direction[2] = -modelView->m[10];
      swv::vec3NormalizeFloat((Vec3 *)direction);
    }
    position[0] = modelView->m[12];
    position[1] = modelView->m[13];
    position[2] = modelView->m[14];
    if ((modelView->flags & 2) == 0) {
      factor = (1.0f / modelView->m[15]);
      position[0] = (position[0] * factor);
      position[1] = (position[1] * factor);
      position[2] = (position[2] * factor);
    }
    largest = 0;
    for (index = 0; index < 3; index++) {
      if ((position[index] > largest))
        largest = position[index];
      else if (((-position[index]) > largest))
        largest = -position[index];
    }
    while ((largest > 127.0f)) {
      field_40 = field_40 + 1;
      largest = (largest * 0.5f);
      field_44 = (field_44 * 0.5f);
    }
    while ((largest < 0.25f) &&
           (largest > 0)) {
      field_40 = field_40 - 1;
      largest = (largest * 2.0f);
      field_44 = (field_44 * 2.0f);
    }
    if (field_40 != 0) {
      factor = field_44;
      position[0] = (position[0] * factor);
      position[1] = (position[1] * factor);
      position[2] = (position[2] * factor);
    }
    if (mode == 0x83) {
      swv::fixedVectorFromFloat((int32 *)vector, direction);
      field_1c.x = vector[0];
      field_1c.y = vector[1];
      field_1c.z = vector[2];
    }
    swv::fixedVectorFromFloat((int32 *)vector, position);
    field_28 = vector[0];
    field_2c = vector[1];
    field_30 = vector[2];
    if (mode == 0x83) {
      value = (light->spotAngle * 0.0174532924f);
      value = (float)Math::cos((double)value);
      field_54 = static_cast<int32>(((value * 65536.0f) + 0.5f));
      value = (light->spotExponent * 65536.0f);
      field_58 = static_cast<int32>((value + 0.5f));
      shadeRoutine = &RendererLight::spotTerm;
    }
    else
      shadeRoutine = &RendererLight::omniTerm;
    field_0c = 0;
  }
  else
    field_0c = 1;
  field_74 = 0;
  field_68 = light->constantAttenuation;
  field_6c = light->linearAttenuation;
  field_70 = light->quadraticAttenuation;
  if (!(((field_68) == 1.0f) &&
        ((field_6c) == 0) &&
        ((field_70) == 0))) {
    field_74 = 1;
    if (!((field_70) == 0))
      field_70 = (float)Math::sqrt((double)field_70);
    factor = (1.0f / field_44);
    value = (light->constantAttenuation * 65536.0f);
    field_5c = static_cast<int32>((value + 0.5f));
    value = field_6c = (field_6c * factor);
    if ((value > 32767.0f))
      value = 32767.0f;
    field_60 = static_cast<int32>(((value * 65536.0f) + 0.5f));
    value = field_70 = (field_70 * factor);
    if ((value > 32767.0f))
      value = 32767.0f;
    field_64 = static_cast<int32>(((value * 65536.0f) + 0.5f));
  }
  return field_78;
}

/* ==== 0x01013E88  (file offset 0x13E88)  swvLight_OmniTerm =========================================== */
/* GUESS: name. The OMNI light term (mode 0x82, JSR-184 1.1, Light.OMNI; swvLightEntry_Set puts it at +0).
   Nothing without a diffuse (+4) or specular (+8) part. The vertex position is brought to the light
   entry's scale (swvLightEntry_MatchScale when the entry was matched to another scale, +0x84 / +0x88
   against the record's words 12 / 13; then swv_Vec3Scale by +0x8c), the vector to the light (+0x28, its
   position in the same scale) dotted with the normal (negated for a back side, +0x80; swv_Vec3DotFixed):
   nothing unless above 0. The distance d is that vector's length (scaled down, swv_Vec3ScaleDown, its sum
   of squares' root, swv_FixedSqrt, shifted back); the attenuation, when on (+0x74), 1 / (+0x5c + +0x60 d +
   (+0x64 d)^2) (swvLightEntry_Set keeps the quadratic term's square root; the sum at least 6;
   swv_FixedReciprocal), else 1.0 (JSR-184 1.1, Light.setAttenuation). Nothing for a distance below 6. The
   diffuse part: the light's colour (+0x48) scaled by the cosine (the dot over d, swv_FixedReciprocal)
   times the attenuation (when on), modulated by the diffuse colour and summed (swv_ColourScale,
   swv_ColourModulate, swv_ColourAdd); the specular part: swvLight_SpecularTerm toward the light (the
   vector over d, swv_Vec3Scale) with the attenuation. light is a light list entry (0x90 bytes,
   swvLightEntry_Set; swvLight_Shade calls the routine its +0 holds). vertex is the vertex's shading record
   (the renderer's +0x9c4 + v * 0x5c; swvRenderer_DrawSubmesh): words 0 - 2 the colour summed, 3 - 5 the
   diffuse colour (+0xc), 6 - 8 the specular (+0x18), 9 - 11 the eye-space position (+0x24), 12 / 13 its
   scale and exponent (+0x30 / +0x34, swvVertexStage_EyeVertex), word 17 the normal (+0x44, a pointer).
   Returns nothing. Evidence: 0x01013e88 - 0x01014118 (`ldr r0, [r0, #4]` / `ldreq r0, [r4, #8]` / `popeq`,
   `ldr r0, [r4, #0x84]` / `ldr r1, [r5, #0x30]` / `cmpeq` / `bl 0x010181e4`, `ldr r1, [r4, #0x8c]` / `bl
   0x010274dc`, the three `sub` from +0x28, `bl 0x0102c868` / `pople`, `bl 0x01017894`, the three `smull` /
   `adds` / `adc`, `bl 0x0102f240`, `lsl r7, r0, sb` / `cmp r7, #6`, `ldr r0, [r4, #0x74]`, `ldr r0, [r4,
   #0x64]` / `moveq r8, #0`, `movlt r0, #6` / `bl 0x0102f080`, `bl 0x0102f080`, `smull r0, r1, r7, r6`,
   `smull r0, r1, r8, r0`, `bl 0x0100efe4`, `bl 0x010274dc` / `bl 0x01013c58`). Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases, the same (four logged apart only because a
   factor, 0xf7fff, falls in the host test's stack range). */
void RendererLight::omniTerm(RendererLight *light, int32 *vertex)
{
  const Vec3 *normal;
  int32 position[3];
  int32 toLight[3];
  int32 term[3];
  int64 sum;
  int64 product;
  int32 dot;
  int32 shift;
  int32 length;
  int32 distance;
  int32 attenuation;
  int32 quadratic;
  int32 inverse;
  int32 factor;
  int32 i;

  if (light->field_04 == 0 && light->field_08 == 0)
    return;
  for (i = 0; i < 3; i++)
    position[i] = vertex[9 + i];
  normal = (Vec3 *)(*(const int32 **)(vertex + 17));
  if (light->field_84 != vertex[12] || light->field_88 != vertex[13])
    light->matchScale(vertex);
  swv::vec3Scale((Vec3 *)position, light->field_8c);
  for (i = 0; i < 3; i++)
    toLight[i] = ((int32 *)&light->field_28)[i] - position[i];
  if (light->backSide != 0) {
    for (i = 0; i < 3; i++)
      term[i] = Math::floatBits(-(&normal->x)[i]);
    normal = (Vec3 *)term;
  }
  dot = (int32)(uint32)swv::vec3DotFixed(normal, (const Vec3 *)toLight);
  if (dot <= 0)
    return;
  shift = swv::vec3ScaleDown((Vec3 *)toLight);
  sum = (int64)(int32)(toLight[0]) * (int32)(toLight[0]);
  for (i = 1; i < 3; i++) {
    product = (int64)(int32)(toLight[i]) * (int32)(toLight[i]);
    sum = product + sum;
  }
  length = (int32)(uint32)swv::fixedSqrt((int32)(sum >> 16));
  distance = (int32)SHIFT_LEFT(length, shift);
  if (distance < 6)
    return;
  attenuation = 0x10000;
  if (light->field_74 != 0) {
    quadratic = 0;
    if (light->field_64 != 0) {
      product = (int64)(int32)(light->field_64) * (int32)(distance);
      quadratic = (int32)(product >> 16);
      product = (int64)(int32)(quadratic) * (int32)(quadratic);
      quadratic = (int32)(product >> 16);
    }
    product = (int64)(int32)(light->field_60) * (int32)(distance);
    attenuation = (int32)(product >> 16) + light->field_5c + quadratic;
    if (attenuation < 6)
      attenuation = 6;
    attenuation = swv::fixedReciprocal(attenuation);
  }
  inverse = swv::fixedReciprocal(distance);
  if (light->field_04 != 0) {
    product = (int64)(int32)(inverse) * (int32)(dot);
    factor = (int32)(product >> 16);
    if (light->field_74 != 0) {
      product = (int64)(int32)(attenuation) * (int32)(factor);
      factor = (int32)(product >> 16);
    }
    for (i = 0; i < 3; i++)
      term[i] = ((int32 *)((uint8 *)light + 0x48))[i];
    swv::colourScale(term, factor);
    swv::colourModulate(term, vertex + 3);
    swv::colourAdd(vertex, term);
  }
  if (light->field_08 != 0) {
    swv::vec3Scale((Vec3 *)toLight, inverse);
    ((Light *)light)->specularTerm(vertex, toLight, attenuation);
  }
}

/* ==== 0x0101411C  (file offset 0x1411C)  swvLight_DirectionalTerm ==================================== */
/* GUESS: name. The DIRECTIONAL light term (mode 0x81, JSR-184 1.1, Light.DIRECTIONAL; swvLightEntry_Set
   puts it at +0): with a diffuse part (+4), the normal (negated for a back side, +0x80) dotted with the
   light's direction (+0x1c, the way it shines; swv_Vec3DotFixed), and where that is below 0 (the vertex
   faces the light) the light's colour (+0x48) scaled by it (swv_ColourScale), modulated by the diffuse
   colour (swv_ColourModulate) and subtracted (swv_ColourSubtract: so added); with a specular part (+8),
   swvLight_SpecularTerm toward the light (the direction negated) at full strength (1.0). light is a light
   list entry (0x90 bytes, swvLightEntry_Set; swvLight_Shade calls the routine its +0 holds). vertex is the
   vertex's shading record (the renderer's +0x9c4 + v * 0x5c; swvRenderer_DrawSubmesh): words 0 - 2 the
   colour summed, 3 - 5 the diffuse colour (+0xc), 6 - 8 the specular (+0x18), 9 - 11 the eye-space
   position (+0x24), 12 / 13 its scale and exponent (+0x30 / +0x34, swvVertexStage_EyeVertex), word 17 the
   normal (+0x44, a pointer). Returns nothing. Evidence: 0x0101411c - 0x01014208 (`ldr r0, [r0, #4]` /
   `beq`, `ldr r1, [r5, #0x44]`, `ldr r0, [r4, #0x80]` / the `rsb`s, `add r1, r4, #0x1c` / `bl 0x0102c868`
   / `bge`, `ldm r1` +0x48, `bl 0x0100efe4` / `bl 0x01027538` / `bl 0x010272c0`, `ldr r0, [r4, #8]`, the
   three `rsb` of +0x1c, `mov r3, #0x10000` / `bl 0x01013c58`). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases, the same. */
void RendererLight::directionalTerm(RendererLight *light, int32 *vertex)
{
  const Vec3 *normal;
  int32 vector[3];
  int32 dot;
  int32 i;

  if (light->field_04 != 0) {
    normal = (Vec3 *)(*(const int32 **)(vertex + 17));
    if (light->backSide != 0) {
      for (i = 0; i < 3; i++)
        vector[i] = Math::floatBits(-(&normal->x)[i]);
      normal = (Vec3 *)vector;
    }
    dot = (int32)(uint32)swv::vec3DotFixed(normal, &light->field_1c);
    if (dot < 0) {
      for (i = 0; i < 3; i++)
        vector[i] = ((int32 *)((uint8 *)light + 0x48))[i];
      swv::colourScale(vector, dot);
      swv::colourModulate(vector, vertex + 3);
      swv::colourSubtract(vertex, vector);
    }
  }
  if (light->field_08 != 0) {
    for (i = 0; i < 3; i++)
      vector[i] = -((int32 *)&light->field_1c)[i];
    ((Light *)light)->specularTerm(vertex, vector, 0x10000);
  }
}

/* ==== 0x0101420C  (file offset 0x1420C)  swvLight_SpotTerm =========================================== */
/* GUESS: name. The SPOT light term (mode 0x83, JSR-184 1.1, Light.SPOT; swvLightEntry_Set puts it at +0).
   Nothing without a diffuse (+4) or specular (+8) part. The vertex position is brought to the light
   entry's scale (swvLightEntry_MatchScale when the entry was matched to another scale, +0x84 / +0x88
   against the record's words 12 / 13; then swv_Vec3Scale by +0x8c), the vector to the light (+0x28, its
   position in the same scale) dotted with the normal (negated for a back side, +0x80; swv_Vec3DotFixed):
   nothing unless above 0. The distance d is that vector's length (scaled down, swv_Vec3ScaleDown, its sum
   of squares' root, swv_FixedSqrt, shifted back); the attenuation, when on (+0x74), 1 / (+0x5c + +0x60 d +
   (+0x64 d)^2) (swvLightEntry_Set keeps the quadratic term's square root; the sum at least 6;
   swv_FixedReciprocal), else 1.0 (JSR-184 1.1, Light.setAttenuation). The cosine of the angle off the
   spot's axis is the vector dotted with the direction (+0x1c), negated, over d; nothing when the
   scaled-down length is not above 1, when that cosine is not above the cone's (+0x54; JSR-184 1.1,
   Light.setSpotAngle) or when d is below 1. The attenuation is times the cosine to the spot exponent
   (+0x58, when above 0; swv_FixedPower; JSR-184 1.1, Light.setSpotExponent). The diffuse part: the light's
   colour (+0x48) scaled by the cosine to the normal (the dot over d) times the attenuation, modulated by
   the diffuse colour and summed (swv_ColourScale, swv_ColourModulate, swv_ColourAdd); the specular part:
   swvLight_SpecularTerm toward the light (the vector over d, swv_Vec3Scale) with the attenuation. light is
   a light list entry (0x90 bytes, swvLightEntry_Set; swvLight_Shade calls the routine its +0 holds).
   vertex is the vertex's shading record (the renderer's +0x9c4 + v * 0x5c; swvRenderer_DrawSubmesh): words
   0 - 2 the colour summed, 3 - 5 the diffuse colour (+0xc), 6 - 8 the specular (+0x18), 9 - 11 the
   eye-space position (+0x24), 12 / 13 its scale and exponent (+0x30 / +0x34, swvVertexStage_EyeVertex),
   word 17 the normal (+0x44, a pointer). Returns nothing. Evidence: 0x0101420c - 0x010144f4 (as
   swvLight_OmniTerm to the first `bl 0x0102c868`, then `add r1, r4, #0x1c` / `bl 0x0102c868` / `rsb r6,
   r0, #0`, `bl 0x01017894`, `bl 0x0102f240` / `cmp r0, #1` / `pople`, `lsl r7, r0, sl`, `bl 0x0102f080`,
   `smull ip, r1, r0, r6`, `ldr r1, [r4, #0x54]` / `cmp r1, sl` / `popge`, `cmp r7, #1` / `poplt`, the
   attenuation, `ldr r1, [r4, #0x58]` / `ble` / `bl 0x010390ac` / `smull`, the two `smull` of the diffuse
   factor, `bl 0x0100efe4`, `bl 0x010274dc` / `bl 0x01013c58`). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases, the same. */
void RendererLight::spotTerm(RendererLight *light, int32 *vertex)
{
  const Vec3 *normal;
  int32 position[3];
  int32 toLight[3];
  int32 term[3];
  int64 sum;
  int64 product;
  int32 dot;
  int32 shift;
  int32 length;
  int32 distance;
  int32 attenuation;
  int32 quadratic;
  int32 inverse;
  int32 factor;
  int32 i;
  int32 along;
  int32 cosine;
  int32 spot;

  if (light->field_04 == 0 && light->field_08 == 0)
    return;
  for (i = 0; i < 3; i++)
    position[i] = vertex[9 + i];
  normal = (Vec3 *)(*(const int32 **)(vertex + 17));
  if (light->field_84 != vertex[12] || light->field_88 != vertex[13])
    light->matchScale(vertex);
  swv::vec3Scale((Vec3 *)position, light->field_8c);
  for (i = 0; i < 3; i++)
    toLight[i] = ((int32 *)&light->field_28)[i] - position[i];
  if (light->backSide != 0) {
    for (i = 0; i < 3; i++)
      term[i] = Math::floatBits(-(&normal->x)[i]);
    normal = (Vec3 *)term;
  }
  dot = (int32)(uint32)swv::vec3DotFixed(normal, (const Vec3 *)toLight);
  if (dot <= 0)
    return;
  along = -(int32)(uint32)swv::vec3DotFixed((const Vec3 *)toLight, &light->field_1c);
  shift = swv::vec3ScaleDown((Vec3 *)toLight);
  sum = (int64)(int32)(toLight[0]) * (int32)(toLight[0]);
  for (i = 1; i < 3; i++) {
    product = (int64)(int32)(toLight[i]) * (int32)(toLight[i]);
    sum = product + sum;
  }
  length = (int32)(uint32)swv::fixedSqrt((int32)(sum >> 16));
  if (length <= 1)
    return;
  distance = (int32)SHIFT_LEFT(length, shift);
  inverse = swv::fixedReciprocal(distance);
  product = (int64)(int32)(inverse) * (int32)(along);
  cosine = (int32)(product >> 16);
  if (light->field_54 >= cosine || distance < 1)
    return;
  attenuation = 0x10000;
  if (light->field_74 != 0) {
    quadratic = 0;
    if (light->field_64 != 0) {
      product = (int64)(int32)(light->field_64) * (int32)(distance);
      quadratic = (int32)(product >> 16);
      product = (int64)(int32)(quadratic) * (int32)(quadratic);
      quadratic = (int32)(product >> 16);
    }
    product = (int64)(int32)(light->field_60) * (int32)(distance);
    attenuation = (int32)(product >> 16) + light->field_5c + quadratic;
    if (attenuation < 6)
      attenuation = 6;
    attenuation = swv::fixedReciprocal(attenuation);
  }
  if (light->field_58 > 0) {
    spot = swv::fixedPower(cosine, light->field_58);
    product = (int64)(int32)(spot) * (int32)(attenuation);
    attenuation = (int32)(product >> 16);
  }
  if (light->field_04 != 0) {
    product = (int64)(int32)(inverse) * (int32)(dot);
    factor = (int32)(product >> 16);
    product = (int64)(int32)(attenuation) * (int32)(factor);
    factor = (int32)(product >> 16);
    for (i = 0; i < 3; i++)
      term[i] = ((int32 *)((uint8 *)light + 0x48))[i];
    swv::colourScale(term, factor);
    swv::colourModulate(term, vertex + 3);
    swv::colourAdd(vertex, term);
  }
  if (light->field_08 != 0) {
    swv::vec3Scale((Vec3 *)toLight, inverse);
    ((Light *)light)->specularTerm(vertex, toLight, attenuation);
  }
}

/* ==== 0x010144F8  (file offset 0x144F8)  swvLight_Shade ============================================== */
/* GUESS: name. Adds one light's term to a vertex's colour: when the light (light, 0x90 bytes) is on
   (+0x10), stores backSide at +0x80 and calls the light's own routine (+0, an absolute address, by its
   type; set by swvLightEntry_Set) with the light and the colour (a tail jump in the binary, r0 and r1
   passed through; Ghidra had dropped them and taken the jump for a jump table). swvRenderer_DrawSubmesh
   calls it for each of its lights (+0x990, +0x994 of them) with backSide 1 when the PolygonMode's
   two-sided lighting (+0x354 bit 0x100) is on and its r8 (GUESS: the face's side) is not negative, else 0
   (0x0101c9c0 - 0x0101c9d8; Ghidra's call there lacks it). Evidence: 0x010144f8 - 0x0101450c (`ldr r3,
   [r0, #0x10]` / `cmp r3, #0x0`, `strne r2, [r0, #0x80]`, `ldrne r2, [r0, #0x0]` / `bxne r2`). */
void RendererLight::shade(int32 *colour, uint32 backSide)
{
  if (enabled != 0) {
    this->backSide = backSide;
    (*shadeRoutine)(this,colour);
  }
}

/* ==== 0x010181E4  (file offset 0x181E4)  swvLightEntry_MatchScale ==================================== */
/* GUESS: name. Brings an OMNI or SPOT light entry (light, 0x90 bytes; swvLightEntry_Set) to the scale of a
   vertex's eye-space position (vertex, its shading record: words 12 / 13 the scale and exponent
   swvVertexStage_EyeVertex gave it, kept at +0x84 / +0x88 so the terms call this only when they change):
   the scale is divided by 4 while above 3.0 (16.16) and the exponent difference (+0x40 less the vertex's)
   up 2 each time; when that is not negative, +0x8c (what the terms scale the vertex position by) is the
   scale's reciprocal (swv_FixedReciprocal) shifted right by it. Else the entry is moved to the vertex's
   exponent: per step its exponent +0x40 up, the float position (+0x34 .. +0x3c) and scale (+0x44) halved
   (swv_fmul by 0.5 powers), the 16.16 position (+0x28) made again (swvFixedVector_FromFloat), and with the
   attenuation on (+0x74) the linear and quadratic terms (+0x6c, +0x70) doubled per step, clamped to
   32767.0 (swv_fcmp_b, FLOAT_GT) and in 16.16 at +0x60 / +0x64 (times 65536.0, + 0.5, swv_ffix); +0x8c the
   scale's reciprocal. Callers: swvLight_OmniTerm, swvLight_SpotTerm. Returns nothing. The two words at
   0x010183a8 / 0x010183ac are the floats 65536.0 and 32767.0, read one at a time, not a double, as an
   earlier reading had it. Evidence: 0x010181e4 - 0x010183a4 (`str r5, [r0, #0x84]`, `str r0, [r4, #0x88]`,
   `sub r6, r0, r1`, `asr r5, r5, #2` / `add r6, r6, #2` / `bgt`, `cmp r6, #0` / `blt`, `bl 0x0102f080` /
   `asr r0, r0, r6`, `rsb r8, r6, #0`, the loop `bl 0x0103f604` twice / `add r0, r0, #1` / `str r0, [r4,
   #0x40]`, four `bl 0x0103f604` with r7, `bl 0x010289b0`, `ldr r0, [r4, #0x74]`, two `bl 0x0103f604` / `bl
   0x0103f534` / `movhi` / `bl 0x0103f604` / `bl 0x0103eee8` / `bl 0x0103f490`, `bl 0x0102f080` / `str r0,
   [r4, #0x8c]`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases,
   the same. */
void RendererLight::matchScale(const int32 *vertex)
{
  float *position = (float *)((uint32 *)((uint8 *)this + 0x34));
  int32 scale = vertex[12];
  int32 shift;
  int32 count;
  float shrink;
  float grow;
  float value;
  int32 vector[3];
  int32 i;

  field_84 = scale;
  field_88 = vertex[13];
  shift = field_40 - vertex[13];
  while (scale > 0x30000) {
    scale >>= 2;
    shift += 2;
  }
  if (shift >= 0) {
    field_8c = SHIFT_RIGHT_SIGNED(swv::fixedReciprocal(scale), shift);
    return;
  }
  count = -shift;
  if (count != 0) {
    shrink = 1.0f;
    grow = 1.0f;
    for (; count > 0; count--) {
      shrink = (shrink * 0.5f);
      grow = (grow * 2.0f);
      field_40 = field_40 + 1;
    }
    field_44 = (field_44 * shrink);
    for (i = 0; i < 3; i++)
      position[i] = (position[i] * shrink);
    swv::fixedVectorFromFloat(vector, position);
    for (i = 0; i < 3; i++)
      ((int32 *)&field_28)[i] = vector[i];
    if (field_74 != 0) {
      for (i = 0; i < 2; i++) {
        value = (*(float *)((uint8 *)&field_6c + i * 4) * grow);
        *(float *)((uint8 *)&field_6c + i * 4) = value;
        if ((value > 32767.0f))
          value = 32767.0f;
        *(int32 *)((uint8 *)&field_60 + i * 4) = static_cast<int32>(((value * 65536.0f) + 0.5f));
      }
    }
  }
  field_8c = swv::fixedReciprocal(scale);
}

/* ==== 0x010234BC  (file offset 0x234BC)  swvRendererLight_Prepare ==================================== */
/* GUESS: name. Readies one entry of the renderer's light list (swv_types.h, the renderer: +0x98c,
   0x90-byte entries) for a submesh drawn with material (NULL allowed) in the scope scope: +0x10 (lit)
   first cleared; nothing more unless the light's scope (+0x7c) shares a bit with scope (JSR-184 1.1,
   Node.setScope); an ambient light (+0xc set) only adds its colour (+0x48) to ambient (swv_ColourAdd, when
   ambient is given) and gives 0; else with a material, +4 set when its DIFFUSE colour (0x800) and +8 when
   its SPECULAR one (0x2000; swvMaterial_Color, the low 24 bits) is not black, and when either is +0x10 1,
   +0x18 mode (the PolygonMode's packed mode) and, with the specular, +0x14 the shininess (+0x30) as 16.16
   (times 65536.0, + 0.5, swv_ffix) halved. Returns +0x10. Its caller is swvRenderer_DrawSubmesh, for each
   entry (their ambient summed, the results or-ed). Evidence: 0x010234bc - 0x01023584 (`str r1, [r4,
   #0x10]` 0, `ldr r1, [r4, #0x7c]` / `tst r1, r3` / `beq`, `ldr r1, [r4, #0xc]` / `cmpne r0, #0` / `add
   r1, r4, #0x48` / `bl 0x0102793c` / `mov r0, #0`, `mov r1, #0x800` / `bl 0x0100f620` / `bics r0, r0,
   #0xff000000`, `mov r1, #0x2000`, `str r6, [r4, #0x18]`, `ldr r0, [r5, #0x30]` / `asr r0, r0, #1` / `str
   r0, [r4, #0x14]`, `ldr r0, [r4, #0x10]`). Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases, the same. */
int32 RendererLight::prepare(const Material *material, uint32 mode, uint32 scope, int32 *ambient)
{
  enabled = 0;
  if ((field_7c & scope) != 0) {
    if (field_0c != 0 && ambient != NULL) {
      swv::colourAdd(ambient, (const int32 *)((uint8 *)this + 0x48));
      return 0;
    }
    if (material != NULL) {
      field_04 = (material->color(0x800) & 0xffffff) != 0;
      field_08 = (material->color(0x2000) & 0xffffff) != 0;
      if (field_04 != 0 || field_08 != 0) {
        enabled = 1;
        field_18 = mode;
        if (field_08 != 0)
          field_14 = static_cast<int32>(((material->shininess * 65536.0f) + 0.5f)) >> 1;
      }
    }
  }
  return enabled;
}

/* ==== 0x01029110  (file offset 0x29110)  swvRendererLight_Construct ================================== */
/* GUESS: name. The constructor of the renderer's 0x90-byte lights (swvRendererLight_Destroy is the
   destructor), reached only by address: swvRendererLightArray_Allocate hands it to swv_vec_new. With light
   NULL a new one is allocated (helper_malloc(0x90); NULL returned when that fails); the words +0x00 to
   +0x40, +0x48 to +0x64 and +0x74 to +0x88 zeroed, +0x44 set to 1.0 (float bits 0x3f800000) and +0x7c to
   -1; +0x68 to +0x70 and +0x8c are left (the binary stores them in another order; none of the stores
   overlap) and light returned. Ghidra had made it void. Evidence: `cmp r0, #0` / `bne`, `mov r0, #0x90` /
   `bl 0x0102cbf8` / `cmp r0, #0` / `popeq`, the `str r1` stores with r1 0, `mov r2, #0x3f800000` / `str
   r2, [r0, #0x44]`, `mvn r2, #0` / `str r2, [r0, #0x7c]`, r0 kept: 0x01029110 - 0x010291b8. Verified
   against the binary under emulation (unicorn, callees stubbed): 5,000 cases with the other nine of
   its round, the same. */
RendererLight::RendererLight()   /* 0x90 bytes */
{
  int32 i;

  for (i = 0; i < 0x11; i++)
    ((uint32 *)this)[i] = 0;
  field_44 = 1.0f;
  for (i = 0x12; i < 0x1a; i++)
    ((uint32 *)this)[i] = 0;
  field_74 = 0;
  field_78 = 0;
  field_7c = 0xffffffff;
  backSide = 0;
  field_84 = 0;
  field_88 = 0;
}

/* ==== 0x0102B380  (file offset 0x2B380)  swvRendererLight_Destroy ==================================== */
/* GUESS: name. A routine Ghidra has no function for, and which swv21brew.c lacked until now
   (CreateHandWrittenFunctions.java makes it), reached only by address: the element destructor of the
   renderer's light list (+0x98c, vtable 0x010025C0; 0x90-byte entries, one per light that adds to the
   draw, swvRenderer_BindLights; swvRenderer_Destroy and the array's slot +0x10 swvRendererLightArray_Free
   hand it to swv_vec_delete). An entry has nothing to clean up: it is freed when deleting is set
   (helper_free's third entry, 0x01029910; a tail jump at 0x0102b384), as swv_Matrix4Destroy. Evidence:
   0x0102b380 - 0x0102b388 (`cmp r1, #0` / `bne 0x01029910` / `bx lr`). Verified against the binary under
   emulation (unicorn, callees stubbed): 4,000 cases with the other six, the same. */
RendererLight::~RendererLight()
{
}

}   /* namespace swv */
