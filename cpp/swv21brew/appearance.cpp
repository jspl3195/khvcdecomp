/* appearance.cpp - Appearance */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01006650  (file offset 0x06650)  swvAppearance_CopyFrom ====================================== */
/* GUESS: name. Makes an Appearance a copy of source (JSR-184 1.1, Object3D.duplicate, the Appearance
   part): the Object3D part (swvObject3D_CopyFrom), the rendering layer (+0x1c), then each component object
   taken by reference, source's +4 part handed to swv_AssignReference (which releases the copy's old one):
   the CompositingMode (+0x20), Fog (+0x24), PolygonMode (+0x28), Material (+0x2c) and the Texture2D of the
   two texture units (+0x30, +0x34, a loop). The components are shared with source, not duplicated (the
   spec's duplicate copies the references). Returns appearance. Called by the Appearance duplicate
   (swvAppearance_Clone). Evidence: 0x01006650 - 0x0100674c (`bl 0x01006518`, `ldr r0, [r6, #0x1c]` / `str
   r0, [r4, #0x1c]`, four `addne #4` / `bl 0x01004848` / `subne r0, r0, #4` / `str` blocks for +0x20 ..
   +0x2c, the loop `add r7, r4, r5, lsl #2` / `ldr r0, [r7, #0x30]` / ... / `cmp r5, #2` / `blt`, `mov r0,
   r4`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
Appearance *Appearance::copyFrom(Appearance *source)
{
  Object3D *old;
  Object3D *object;
  Object3D *kept;
  int32 unit;

  Object3D::copyFrom(source);
  layer = source->layer;
  /* the CompositingMode */
  old = compositingMode;
  object = source->compositingMode;
  kept = static_cast<Object3D *>(swv::assignReference(old, object));
  compositingMode = static_cast<CompositingMode *>(kept);
  /* the Fog */
  old = fog;
  object = source->fog;
  kept = static_cast<Object3D *>(swv::assignReference(old, object));
  fog = static_cast<Fog *>(kept);
  /* the PolygonMode */
  old = polygonMode;
  object = source->polygonMode;
  kept = static_cast<Object3D *>(swv::assignReference(old, object));
  polygonMode = static_cast<PolygonMode *>(kept);
  /* the Material */
  old = material;
  object = source->material;
  kept = static_cast<Object3D *>(swv::assignReference(old, object));
  material = static_cast<Material *>(kept);
  for (unit = 0; unit < 2; unit++) {
    old = (Object3D *)((uint8 *)texture[unit]);
    object = (Object3D *)(((uint8 **)(source->texture))[unit]);
    kept = static_cast<Object3D *>(swv::assignReference(old, object));
    texture[unit] = static_cast<Texture2D *>(kept);
  }
  return this;
}

/* ==== 0x01007210  (file offset 0x07210)  swvAppearance_Clone ========================================= */
/* GUESS: name. The Appearance's duplicate (JSR-184 1.1, Object3D.duplicate), slot +0x10 of its engine
   vtable 0x01001F74: a new Appearance (swv_New_2(0x38), swvAppearance_Construct) held on the cleanup stack
   while swvAppearance_CopyFrom fills it, then taken off and returned. Ghidra had given it three phantom
   parameters. Evidence: 0x01007210 - 0x0100726c (`mov r0, #0x38` / `bl 0x0102cbe0`, `blne 0x01027e10`, `bl
   0x0100f8e8` / `bl 0x0101807c`, `bl 0x01006650`, `bl 0x0100f8e8` / `bl 0x0101715c`, `mov r0, r4`).
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
Object3D *Appearance::clone()
{
  Appearance *copy = (Appearance *)(operator new(0x38));

  if (copy != NULL)
    new (copy) Appearance();
  if (copy != NULL)
    swv::cleanupStack()->push(copy);
  copy->copyFrom(this);
  if (copy != NULL)
    swv::cleanupStack()->pop(copy);
  return copy;
}

/* ==== 0x0100E700  (file offset 0x0E700)  swvAppearance_New =========================================== */
/* GUESS: name. The type factory's routine for type 3, the Appearance (swvFactoryTable_RegisterTypes
   registers it; swvFactory_New(3) jumps to it): a native Appearance, swv_New_2(0x38) (r1 set to 0, which
   swv_New_2 does not read) and, when that is not NULL, its constructor swvAppearance_Construct; returns
   it. Ghidra had typed it int. Evidence: 0x0100e700 - 0x0100e720 (`mov r1, #0` / `mov r0, #0x38` / `bl
   0x0102cbe0`, `movs r4, r0` / `movne r0, r4` / `blne 0x01027e10`, `mov r0, r4`). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,600 cases with the others of its round, the same.
   */
Appearance *Appearance::create()
{
  Appearance *object = (Appearance *)(operator new(0x38));

  if (object != NULL)
    new (object) Appearance();
  return object;
}

/* ==== 0x01011C4C  (file offset 0x11C4C)  swvAppearance_Reference ===================================== */
/* GUESS: name. An Appearance's reference(index) (engine vtable +0x18, walked by swvObject3D_References /
   swvObject3D_AnimateReferences: -1 past the last, -2 meaning the next index gives an engine dynamic array
   of objects (+4 items, +8 count)): its own six (+0x20 .. +0x34; GUESS: its CompositingMode, Fog,
   PolygonMode, Material and two Texture2Ds, JSR-184 1.1, Appearance) in a zeroed stack array (rt_memclr_w)
   for indices 0 - 5, then swvObject3D_Reference(index - 6). Evidence: 0x01011c4c - 0x01011cb8 (`mov r1,
   #0x18` / `bl 0x01000130`, the six `ldr` / `str`, `cmp r5, #6` / `ldrlt r0, [r0, r5, lsl #2]`, `sub r1,
   r5, #6` / `bl 0x01011bfc`). Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases, the same. */
int32 Appearance::reference(int32 index) const
{
  int32 own[6];
  int32 reference;
  int32 k;

  memset(own, 0, 0x18);
  for (k = 0; k < 6; k++)
    own[k] = ((const int32 *)&compositingMode)[k];
  if (index < 6)
    reference = own[index];
  else
    reference = Object3D::reference(index - 6);
  return reference;
}

/* ==== 0x0101E288  (file offset 0x1E288)  swvM3G_ReadAppearance ======================================= */
/* GUESS: name. M3G file format section 11.3, Appearance (ObjectType 3): reads the record into the native
   Appearance appearance: the Object3D part (swvM3G_ReadObject3D), the layer (+0x1c, a Byte,
   swvM3G_ReadByte, which gives it unsigned: -1202, the file is bad, above 63, so the negative layers the
   spec allows, -63 .. -1, are refused), the compositing mode (+0x20, type 6), fog (+0x24, type 7), polygon
   mode (+0x28, type 8) and material (+0x2c, type 13) (swvM3G_ReadObjectReference; null allowed), each kept
   by swv_AssignReference (a reference assignment on the interface pointers, +4); then the textures
   (ObjectIndex[] of Texture2D, type 17, swvM3G_ReadCount with 4 bytes an element): -1202 for a null one,
   the first two kept at +0x30 / +0x34 (two texture units) and any further ones read and dropped (the spec
   has more than the implementation supports as an error). Evidence: 0x0101e288 - 0x0101e3ec (r0 and r1
   kept for swvM3G_ReadObject3D: Ghidra had dropped them; `cmn r0, #0x3f` / `blt`, `cmp r0, #0x3f` / `ble`;
   `movs r7, r0` / `bleq` the error, `cmp r5, #2` / `bge` past the unit). */
void Appearance::read(M3GRecord *stream)
{
  Object3D *old;
  Object3D *object;
  int32 theLayer;
  int32 count;
  int32 i;

  Object3D::read(stream);
  theLayer = stream->readByte();
  layer = theLayer;
  if (theLayer < -0x3f || theLayer > 0x3f)
    swv::throwError(SWVE_BAD_FILE);
  old = compositingMode;
  object = stream->readObjectReference(6);
  object = static_cast<Object3D *>(swv::assignReference(old, object));
  compositingMode = static_cast<CompositingMode *>(object);
  old = fog;
  object = stream->readObjectReference(7);
  object = static_cast<Object3D *>(swv::assignReference(old, object));
  fog = static_cast<Fog *>(object);
  old = polygonMode;
  object = stream->readObjectReference(8);
  object = static_cast<Object3D *>(swv::assignReference(old, object));
  polygonMode = static_cast<PolygonMode *>(object);
  old = material;
  object = stream->readObjectReference(0xd);
  object = static_cast<Object3D *>(swv::assignReference(old, object));
  material = static_cast<Material *>(object);
  count = stream->readCount(4);
  for (i = 0; i < count; i++) {
    object = stream->readObjectReference(0x11);
    if (object == NULL)
      swv::throwError(SWVE_BAD_FILE);
    if (i < 2) {
      old = (Object3D *)texture[i];
      object = static_cast<Object3D *>(swv::assignReference(old, object));
      texture[i] = static_cast<Texture2D *>(object);
    }
  }
}

/* ==== 0x010209F8  (file offset 0x209F8)  swvAppearance_SetCompositingModeValue ======================= */
/* A routine Ghidra has no function for (ghidra_scripts/CreateHandWrittenFunctions.java creates it; it
   follows swvVertexBuffer_SetColorsValue), reached only by swvAppearance_SetCompositingMode's tail jump;
   written from its disassembly. GUESS: name. Sets the native Appearance appearance's compositing mode
   (+0x20, M3G file format section 11.3, ObjectType 6) to mode (NULL for none) through swv_AssignReference,
   the reference assignment on the objects' +4 parts (the new one's reference count taken, the old one
   released by swv_NativeRelease), the result kept less 4. r0 is left the kept object, which no caller
   reads, hence void. Evidence: 0x010209f8 - 0x01020a24 (`ldr r0, [r0, #0x20]`, `addne r1, r1, #4`, `addne
   r0, r0, #4`, `bl 0x01004848`, `subne r0, r0, #4` / `str r0, [r4, #0x20]`). */
void Appearance::setCompositingMode(CompositingMode *mode)
{
  CompositingMode *old = compositingMode;
  CompositingMode *kept;

  kept = static_cast<CompositingMode *>(swv::assignReference(old, mode));
  compositingMode = kept;
}

/* ==== 0x01020C90  (file offset 0x20C90)  swvAppearance_SetFogValue =================================== */
/* Reached only by swvAppearance_SetFog's tail jump. GUESS: name. Sets the native Appearance appearance's
   fog (+0x24, M3G file format section 11.3, ObjectType 7) to fog (NULL for none) through
   swv_AssignReference, the reference assignment on the objects' +4 parts (the new one's reference count
   taken, the old one released by swv_NativeRelease), the result kept less 4. r0 is left the kept object,
   which no caller reads, hence void. Evidence: 0x01020c90 - 0x01020cbc (`ldr r0, [r0, #0x24]`, `addne r1,
   r1, #4`, `addne r0, r0, #4`, `bl 0x01004848`, `subne r0, r0, #4` / `str r0, [r4, #0x24]`). */
void Appearance::setFog(Fog *fog)
{
  Fog *old = this->fog;
  Fog *kept;

  kept = static_cast<Fog *>(swv::assignReference(old, fog));
  this->fog = kept;
}

/* ==== 0x01021E64  (file offset 0x21E64)  swvAppearance_SetMaterialValue ============================== */
/* Reached only by swvAppearance_SetMaterial's tail jump. GUESS: name. Sets the native Appearance
   appearance's material (+0x2c, M3G file format section 11.3, ObjectType 13) to material (NULL for
   none) through swv_AssignReference, the reference assignment on the objects' +4 parts (the new one's
   reference count taken, the old one released by swv_NativeRelease), the result kept less 4. r0 is left
   the kept object, which no caller reads, hence void. Evidence: 0x01021e64 - 0x01021e90 (`ldr r0, [r0,
   #0x2c]`, `addne r1, r1, #4`, `addne r0, r0, #4`, `bl 0x01004848`, `subne r0, r0, #4` / `str r0, [r4,
   #0x2c]`). */
void Appearance::setMaterial(Material *material)
{
  Material *old = this->material;
  Material *kept;

  kept = static_cast<Material *>(swv::assignReference(old, material));
  this->material = kept;
}

/* ==== 0x01022278  (file offset 0x22278)  swvAppearance_SetPolygonModeValue =========================== */
/* Reached only by swvAppearance_SetPolygonMode's tail jump. GUESS: name. Sets the native Appearance
   appearance's polygon mode (+0x28, M3G file format section 11.3, ObjectType 8) to mode (NULL for none)
   through swv_AssignReference, the reference assignment on the objects' +4 parts (the new one's reference
   count taken, the old one released by swv_NativeRelease), the result kept less 4. r0 is left the kept
   object, which no caller reads, hence void. Evidence: 0x01022278 - 0x010222a4 (`ldr r0, [r0, #0x28]`,
   `addne r1, r1, #4`, `addne r0, r0, #4`, `bl 0x01004848`, `subne r0, r0, #4` / `str r0, [r4, #0x28]`). */
void Appearance::setPolygonMode(RootInterface *mode)
{
  PolygonMode *old = polygonMode;
  PolygonMode *kept;

  kept = static_cast<PolygonMode *>(swv::assignReference(old, mode));
  polygonMode = kept;
}

/* ==== 0x01023678  (file offset 0x23678)  swvAppearance_SetTextureValue =============================== */
/* GUESS: name. Sets the native Appearance appearance's texture for unit index (+0x30 + index * 4, M3G file
   format section 11.3, ObjectType 17) to texture (NULL for none): error -1101 (IndexOutOfBoundsException)
   unless index is 0 or 1 (the engine's two texture units, unsigned test), then swv_AssignReference, the
   reference assignment on the objects' +4 parts, the result kept less 4. Called by
   swvAppearance_SetTexture only. r0 is left the kept texture, which no caller reads, hence void. Evidence:
   0x01023678 - 0x010236bc (`cmp r1, #2` / `ldrhs` / `blhs 0x0102f7e0`, `add r4, r6, r4, lsl #2` / `ldr r0,
   [r4, #0x30]`, `bl 0x01004848`, `str r0, [r4, #0x30]`). */
void Appearance::setTexture(uint32 index, Texture2D *texture)
{
  Texture2D **unit;
  RootInterface *old;
  Texture2D *kept;

  if (index >= 2)
    swv::throwError(SWVE_INDEX_OUT_OF_BOUNDS);
  unit = (Texture2D **)((uint8 **)(&this->texture[index]));
  old = (RootInterface *)(*unit);
  kept = static_cast<Texture2D *>(swv::assignReference(old, texture));
  *unit = kept;
}

/* ==== 0x01026130  (file offset 0x26130)  swvAppearance_GetType ======================================= */
/* A routine Ghidra has no function for, reached only through the this-adjusting thunk at 0x01001FA4 (`sub
   r0, r0, #4` / `b`), slot +0x4 of the Appearance's second engine vtable 0x01001F7C (the object's +4; its
   first, 0x01001F74: the destructor swvAppearance_Destroy, slot +0x4 swvM3G_ReadAppearance; the tables
   stored by swvAppearance_Construct); written from its disassembly (0x01026130 - 0x01026134). GUESS: name.
   The Appearance's getType: returns 3 (SWVT_APPEARANCE, SwerveObjectType; the M3G ObjectType of the class,
   M3G file format section 12). object is not read. Evidence: `mov r0, #0x3` / `bx lr`. */
int32 Appearance::getType() const
{
  return SWVT_APPEARANCE;
}

/* ==== 0x01027E10  (file offset 0x27E10)  swvAppearance_Construct ===================================== */
/* GUESS: name. The Appearance constructor (swv_types.h, Appearance): the Object3D part
   (swvObject3D_Construct), the tables 0x01001F74 at +0 and 8 bytes on at +4; then JSR-184 1.1,
   Appearance()'s defaults: the layer (+0x1c) 0, no CompositingMode, Fog, PolygonMode or Material (+0x20 ..
   +0x2c NULL) and no texture on either unit (+0x30, +0x34, a loop of two). Evidence: 0x01027e10 -
   0x01027e64 (`mov r4, r0` / `bl 0x01027c34`, the literal 0x01027e68, the five stores of r1 0, the loop
   `str r1, [r2, #0x30]` / `cmp r0, #2` / `blt`, `mov r0, r4`). Returns the object (r0; the callers do not
   read it). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with
   the others of its round, the same. */
Appearance::Appearance()
{
  int32 i;

  layer = 0;
  compositingMode = 0;
  fog = 0;
  polygonMode = 0;
  material = 0;
  for (i = 0; i < 2; i++)
    texture[i] = 0;
}

/* ==== 0x01029E10  (file offset 0x29E10)  swvAppearance_Destroy ======================================= */
/* GUESS: name. Slot +0x0 of the engine vtable 0x01001F74: the Appearance's destructor (swv_types.h,
   Appearance; its tables stored by swvAppearance_Construct). Its two tables stored again (0x01001F74 at
   +0, 8 bytes on at +4); the CompositingMode, Fog, PolygonMode and Material (+0x20 .. +0x2c) and the two
   textures (+0x30 / +0x34, a loop of two) each released when set (swv_NativeRelease on the interface part,
   +4); then the Object3D part (swvObject3D_Destroy, deleting 0) and, when deleting is set, the appearance
   freed (helper_free's second entry, 0x0102990c; a tail jump at 0x01029eac). Evidence: 0x01029e10 -
   0x01029eb0 (the literal 0x01029eb4 / `str r0, [r4]` / `add r0, r0, #8` / `str r0, [r4, #4]`, four `ldr
   r0, [r4, #0x20]` .. `[r4, #0x2c]` / `addne r0, r0, #4` / `blne 0x01019f28`, the loop `ldr r0, [r0,
   #0x30]` / `cmp r5, #2`, `mov r1, #0` / `bl 0x01029a54`, `cmp r6, #0` / `bne 0x0102990c`). Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
Appearance::~Appearance()
{
  uint8 *part;
  int32 i;

  for (i = 0; i < 4; i++) {
    part = ((uint8 **)(&compositingMode))[i];
    if (part != NULL)
      swv_NativeRelease((RootInterface *)(part + 4));
  }
  for (i = 0; i < 2; i++) {
    part = (uint8 *)texture[i];
    if (part != NULL)
      swv_NativeRelease((RootInterface *)(part + 4));
  }
}

/* ==== 0x0102D42C  (file offset 0x2D42C)  swvAppearance_GetCompositingMode ============================ */
/* JSR-184 1.1, Appearance.getCompositingMode: ISwerveObject slot 24 (+0x60) of Appearance (kh_types.h
   SwerveAppearanceVtbl): in an error frame, the native object's (po->pNative, less 4 when not NULL)
   compositing mode (+0x20, or NULL; swv_types.h, Appearance) wrapped for BREW by swv_WrapObject into
   *ppCompositingMode (the pointer passed as its +4 part); returns swv_WrapObject's result, or on an
   error its result code (swv_ErrorToResult). Evidence: 0x0102d42c - 0x102d494 (the frame at sp + 4,
   `ldr r0, [r4, #4]` / `subne r0, r0, #4`, `ldr r0, [r0, #0x20]` / `addne r0, r0, #4`, `bl 0x01039fb4`;
   Ghidra had dropped the swv_TryPush and swv_ErrorToResult arguments). */
int32 api::Appearance_GetCompositingMode(ISwerveObject *po, ISwerveObject **ppCompositingMode)
{
  int32 result;
  const Appearance *appearance;
  CompositingMode *mode;
  ErrorFrame frame;

  result = swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    appearance = static_cast<Appearance *>((RootInterface *)po->pNative);
    mode = appearance->compositingMode;
    result = swv_WrapObject(mode, ppCompositingMode);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x0102D498  (file offset 0x2D498)  swvAppearance_GetFog ======================================== */
/* JSR-184 1.1, Appearance.getFog: ISwerveObject slot 22 (+0x58) of Appearance (kh_types.h
   SwerveAppearanceVtbl): in an error frame, the native object's (po->pNative, less 4 when not NULL) fog
   (+0x24, or NULL; swv_types.h, Appearance) wrapped for BREW by swv_WrapObject into *ppFog (the pointer
   passed as its +4 part); returns swv_WrapObject's result, or on an error its result code
   (swv_ErrorToResult). Evidence: 0x0102d498 - 0x102d500 (the frame at sp + 4, `ldr r0, [r4, #4]` /
   `subne r0, r0, #4`, `ldr r0, [r0, #0x24]` / `addne r0, r0, #4`, `bl 0x01039fb4`; Ghidra had dropped
   the swv_TryPush and swv_ErrorToResult arguments). */
int32 api::Appearance_GetFog(ISwerveObject *po, ISwerveObject **ppFog)
{
  int32 result;
  const Appearance *appearance;
  Fog *theFog;
  ErrorFrame frame;

  result = swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    appearance = static_cast<Appearance *>((RootInterface *)po->pNative);
    theFog = appearance->fog;
    result = swv_WrapObject(theFog, ppFog);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x0102D504  (file offset 0x2D504)  swvAppearance_GetLayer ====================================== */
/* JSR-184 1.1, Appearance.getLayer: ISwerveObject slot 18 (+0x48) of Appearance (kh_types.h
   SwerveAppearanceVtbl): *pLayer = the native object's (po->pNative, less 4 when not NULL) rendering
   layer (+0x1c; swvAppearance_SetLayer and swvM3G_ReadAppearance keep it in -63 .. 63, as the spec says
   it always is). No error frame: it cannot fail. Evidence: 0x0102d504 - 0x0102d518 (`ldr r0, [r0, #4]`
   / `subne r0, r0, #4`, `ldr r0, [r0, #0x1c]` / `str r0, [r1]`). */
void api::Appearance_GetLayer(ISwerveObject *po, int32 *pLayer)
{
  const Appearance *appearance = static_cast<Appearance *>((RootInterface *)po->pNative);
  *pLayer = appearance->layer;
}

/* ==== 0x0102D51C  (file offset 0x2D51C)  swvAppearance_GetMaterial =================================== */
/* JSR-184 1.1, Appearance.getMaterial: ISwerveObject slot 20 (+0x50) of Appearance (kh_types.h
   SwerveAppearanceVtbl): in an error frame, the native object's (po->pNative, less 4 when not NULL)
   material (+0x2c, or NULL; swv_types.h, Appearance) wrapped for BREW by swv_WrapObject into
   *ppMaterial (the pointer passed as its +4 part); returns swv_WrapObject's result, or on an error its
   result code (swv_ErrorToResult). The game calls it (kh_mod.c). Evidence: 0x0102d51c - 0x102d584 (the
   frame at sp + 4, `ldr r0, [r4, #4]` / `subne r0, r0, #4`, `ldr r0, [r0, #0x2c]` / `addne r0, r0, #4`,
   `bl 0x01039fb4`; Ghidra had dropped the swv_TryPush and swv_ErrorToResult arguments). */
int32 api::Appearance_GetMaterial(ISwerveObject *po, ISwerveObject **ppMaterial)
{
  int32 result;
  const Appearance *appearance;
  Material *theMaterial;
  ErrorFrame frame;

  result = swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    appearance = static_cast<Appearance *>((RootInterface *)po->pNative);
    theMaterial = appearance->material;
    result = swv_WrapObject(theMaterial, ppMaterial);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x0102D588  (file offset 0x2D588)  swvAppearance_GetPolygonMode ================================ */
/* JSR-184 1.1, Appearance.getPolygonMode: ISwerveObject slot 26 (+0x68) of Appearance (kh_types.h
   SwerveAppearanceVtbl): in an error frame, the native object's (po->pNative, less 4 when not NULL)
   polygon mode (+0x28, or NULL; swv_types.h, Appearance) wrapped for BREW by swv_WrapObject into
   *ppPolygonMode (the pointer passed as its +4 part); returns swv_WrapObject's result, or on an error
   its result code (swv_ErrorToResult). Evidence: 0x0102d588 - 0x102d5f0 (the frame at sp + 4, `ldr r0,
   [r4, #4]` / `subne r0, r0, #4`, `ldr r0, [r0, #0x28]` / `addne r0, r0, #4`, `bl 0x01039fb4`; Ghidra
   had dropped the swv_TryPush and swv_ErrorToResult arguments). */
int32 api::Appearance_GetPolygonMode(ISwerveObject *po, ISwerveObject **ppPolygonMode)
{
  int32 result;
  const Appearance *appearance;
  PolygonMode *mode;
  ErrorFrame frame;

  result = swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    appearance = static_cast<Appearance *>((RootInterface *)po->pNative);
    mode = appearance->polygonMode;
    result = swv_WrapObject(mode, ppPolygonMode);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x0102D5F4  (file offset 0x2D5F4)  swvAppearance_GetTexture ==================================== */
/* JSR-184 1.1, Appearance.getTexture(index): ISwerveObject slot 28 (+0x70) of Appearance (kh_types.h
   SwerveAppearanceVtbl): in an error frame, error -1101 (IndexOutOfBoundsException, as the spec says
   for an index outside the texture units) unless index is 0 or 1 (the engine's two units, unsigned
   test), then the native object's (po->pNative, less 4 when not NULL) texture at +0x30 + index * 4 (or
   NULL) wrapped by swv_WrapObject into *ppTexture (as its +4 part); returns swv_WrapObject's result, or
   on an error its result code (swv_ErrorToResult). Evidence: 0x0102d5f4 - 0x0102d670 (the frame at sp,
   `cmp r4, #2` / `ldrhs` / `blhs 0x0102f7e0`, `add r0, r5, r4, lsl #2` / `ldr r0, [r0, #0x30]`, `bl
   0x01039fb4`; Ghidra had dropped the swv_TryPush and swv_ErrorToResult arguments). */
int32 api::Appearance_GetTexture(ISwerveObject *po, uint32 index, ISwerveObject **ppTexture)
{
  int32 result;
  const Appearance *appearance;
  Texture2D *theTexture;
  ErrorFrame frame;

  result = swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    appearance = static_cast<Appearance *>((RootInterface *)po->pNative);
    if (index >= 2)
      swv::throwError(SWVE_INDEX_OUT_OF_BOUNDS);
    theTexture = appearance->texture[index];
    result = swv_WrapObject(theTexture, ppTexture);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x0102D748  (file offset 0x2D748)  swvAppearance_SetCompositingMode ============================ */
/* JSR-184 1.1, Appearance.setCompositingMode: ISwerveObject slot 25 (+0x64) of Appearance (kh_types.h
   SwerveAppearanceVtbl): the native Appearance (po->pNative, less 4 when not NULL) and the native
   compositing mode (pCompositingMode's, less 4; NULL for none, which the spec allows) to
   swvAppearance_SetCompositingModeValue, a tail jump (0x0102d764 `b 0x010209f8`; Ghidra had pasted its
   code here). No error frame, no checks. r0 is left what the Value routine leaves (the object kept),
   which no caller is known to read, hence void. Evidence: 0x0102d748 - 0x0102d764. */
void api::Appearance_SetCompositingMode(ISwerveObject *po, ISwerveObject *pCompositingMode)
{
  Appearance *appearance = static_cast<Appearance *>((RootInterface *)po->pNative);
  CompositingMode *mode = NULL;

  if (pCompositingMode != NULL)
    mode = static_cast<CompositingMode *>((RootInterface *)pCompositingMode->pNative);
  appearance->setCompositingMode(mode);
}

/* ==== 0x0102D768  (file offset 0x2D768)  swvAppearance_SetFog ======================================== */
/* JSR-184 1.1, Appearance.setFog: ISwerveObject slot 23 (+0x5c) of Appearance (kh_types.h
   SwerveAppearanceVtbl): the native Appearance (po->pNative, less 4 when not NULL) and the native fog
   (pFog's, less 4; NULL for none, which the spec allows) to swvAppearance_SetFogValue, a tail jump
   (0x0102d784 `b 0x01020c90`; Ghidra had pasted its code here). No error frame, no checks. r0 is left
   what the Value routine leaves (the object kept), which no caller is known to read, hence void.
   Evidence: 0x0102d768 - 0x0102d784. */
void api::Appearance_SetFog(ISwerveObject *po, ISwerveObject *pFog)
{
  Appearance *appearance = static_cast<Appearance *>((RootInterface *)po->pNative);
  Fog *theFog = NULL;

  if (pFog != NULL)
    theFog = static_cast<Fog *>((RootInterface *)pFog->pNative);
  appearance->setFog(theFog);
}

/* ==== 0x0102D788  (file offset 0x2D788)  swvAppearance_SetLayer ====================================== */
/* JSR-184 1.1, Appearance.setLayer: ISwerveObject slot 19 (+0x4c) of Appearance (kh_types.h
   SwerveAppearanceVtbl): in an error frame, error -1101 (IndexOutOfBoundsException, as the spec says)
   when layer is not in -63 .. 63, else the native object's (po->pNative, less 4 when not NULL) +0x1c =
   layer; returns 0, or on an error its result code (swv_ErrorToResult). Evidence: 0x0102d788 -
   0x0102d7f0 (the frame at sp, `add r0, r4, #0x3f` / `cmp r0, #0x7e` / `ldrhi` / `blhi 0x0102f7e0`,
   `str r4, [r6, #0x1c]`; Ghidra had dropped the swv_TryPush and swv_ErrorToResult arguments). */
int32 api::Appearance_SetLayer(ISwerveObject *po, int32 layer)
{
  int32 result = 0;
  int32 error;
  Appearance *appearance;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    appearance = static_cast<Appearance *>((RootInterface *)po->pNative);
    if ((uint32)(layer + 0x3f) > 0x7e)
      swv::throwError(SWVE_INDEX_OUT_OF_BOUNDS);
    appearance->layer = layer;
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0102D7F8  (file offset 0x2D7F8)  swvAppearance_SetMaterial =================================== */
/* JSR-184 1.1, Appearance.setMaterial: ISwerveObject slot 21 (+0x54) of Appearance (kh_types.h
   SwerveAppearanceVtbl): the native Appearance (po->pNative, less 4 when not NULL) and the native
   material (pMaterial's, less 4; NULL for none, which the spec allows) to
   swvAppearance_SetMaterialValue, a tail jump (0x0102d814 `b 0x01021e64`; Ghidra had pasted its code
   here). No error frame, no checks. r0 is left what the Value routine leaves (the object kept), which
   no caller is known to read, hence void. Evidence: 0x0102d7f8 - 0x0102d814. */
void api::Appearance_SetMaterial(ISwerveObject *po, ISwerveObject *pMaterial)
{
  Appearance *appearance = static_cast<Appearance *>((RootInterface *)po->pNative);
  Material *theMaterial = NULL;

  if (pMaterial != NULL)
    theMaterial = static_cast<Material *>((RootInterface *)pMaterial->pNative);
  appearance->setMaterial(theMaterial);
}

/* ==== 0x0102D818  (file offset 0x2D818)  swvAppearance_SetPolygonMode ================================ */
/* JSR-184 1.1, Appearance.setPolygonMode: ISwerveObject slot 27 (+0x6c) of Appearance (kh_types.h
   SwerveAppearanceVtbl): the native Appearance (po->pNative, less 4 when not NULL) and the native
   polygon mode (pPolygonMode's, less 4; NULL for none, which the spec allows) to
   swvAppearance_SetPolygonModeValue, a tail jump (0x0102d834 `b 0x01022278`; Ghidra had pasted its code
   here). No error frame, no checks. r0 is left what the Value routine leaves (the object kept), which
   no caller is known to read, hence void. Evidence: 0x0102d818 - 0x0102d834. */
void api::Appearance_SetPolygonMode(ISwerveObject *po, ISwerveObject *pPolygonMode)
{
  Appearance *appearance = static_cast<Appearance *>((RootInterface *)po->pNative);
  RootInterface *mode = NULL;

  if (pPolygonMode != NULL)
    mode = static_cast<RootInterface *>((RootInterface *)pPolygonMode->pNative);
  appearance->setPolygonMode(mode);
}

/* ==== 0x0102D838  (file offset 0x2D838)  swvAppearance_SetTexture ==================================== */
/* JSR-184 1.1, Appearance.setTexture(index, texture): ISwerveObject slot 29 (+0x74) of Appearance
   (kh_types.h SwerveAppearanceVtbl): in an error frame, swvAppearance_SetTextureValue with the native
   Appearance (po->pNative, less 4 when not NULL), index and the native Texture2D (pTexture's, less 4;
   NULL for none, which the spec allows), which raises the index error; returns 0, or on an error its
   result code (swv_ErrorToResult). Evidence: 0x0102d838 - 0x0102d8a8 (the frame at sp + 4, `movs r2,
   r5` / `ldrne r2, [r5, #4]` / `subne r2, r2, #4`, `bl 0x01023678`; Ghidra had dropped the swv_TryPush
   and swv_ErrorToResult arguments). */
int32 api::Appearance_SetTexture(ISwerveObject *po, uint32 index, ISwerveObject *pTexture)
{
  int32 result = 0;
  int32 error;
  Appearance *appearance;
  Texture2D *theTexture;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    appearance = static_cast<Appearance *>((RootInterface *)po->pNative);
    theTexture = NULL;
    if (pTexture != NULL)
      theTexture = static_cast<Texture2D *>((RootInterface *)pTexture->pNative);
    appearance->setTexture(index, theTexture);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

}   /* namespace swv */
