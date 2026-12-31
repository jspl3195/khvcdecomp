/* world.cpp - World */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01003BE8  (file offset 0x03BE8)  swvWorld_AnimateReferences ================================== */
/* GUESS: name. Slot +0x14 of the World's engine vtable (swvObject3D_AnimateValue tail-calls it): the
   background (+0x8c, when set; JSR-184 1.1, World.setBackground: not a child, so animated here) through
   swvObject3D_AnimateValue, then the Group part, swvGroup_AnimateReferences, with the smaller validity (a
   tail jump at 0x01003c34; Ghidra had pasted its body in). Its result returned. Evidence: 0x01003be8 -
   0x01003c34 (`ldr r0, [r0, #0x8c]` / `cmp r0, #0` / `beq`, `bl 0x01003c38` / `cmp r0, r4` / `movlt r4,
   r0`, `mov r2, r4` / `b 0x01003b00`). Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases, the same. */
int32 World::animateReferences(int32 worldTime, int32 validity, int32 pass)
{
  int32 result;

  if (field_8c != NULL) {
    result = field_8c->animate(worldTime, pass);
    if (result < validity)
      validity = result;
  }
  return Group::animateReferences(worldTime, validity, pass);
}

/* ==== 0x01007B94  (file offset 0x07B94)  swvWorld_Clone ============================================== */
/* GUESS: name. The World's duplicate (JSR-184 1.1, Object3D.duplicate), slot +0x10 of its engine vtable
   0x010027D0: a new World (swv_New_2(0xa0), swvWorld_Construct) held on the cleanup stack while the Node
   part (swvNode_CopyFrom, which duplicates the children) is copied; the active camera (+0x88), when there
   is one, set to its copy in the new tree (swvNode_FindCopy, swvWorld_SetActiveCameraValue); the
   background (+0x8c) taken by reference (swv_AssignReference, shared); swvNode_RemapAlignment points the
   copied subtree's alignment references at its own nodes; then taken off (swv_CleanupPop) and returned.
   Ghidra had given it three phantom parameters. Evidence: 0x01007b94 - 0x01007c4c (`mov r0, #0xa0` / `bl
   0x0102cbe0`, `blne 0x01029540`, `bl 0x0100f8e8` / `bl 0x0101807c`, `bl 0x01006da4`, `ldr r0, [r5,
   #0x88]` / `beq`, `bl 0x0100ed84` / `bl 0x01023fc4`, the `bl 0x01004848` block for +0x8c, `bl
   0x0100f030`, `bl 0x010171a0`, `mov r0, r4`). Verified against the binary under emulation (unicorn,
   callees stubbed): 3,000 cases, the same. */
Object3D *World::clone()
{
  World *copy = (World *)(operator new(0xa0));
  Background *old;
  Background *object;
  Background *kept;

  if (copy != NULL)
    new (copy) World();
  if (copy != NULL)
    swv::cleanupStack()->push(copy);
  copy->copyFrom(this);
  if (field_88 != NULL)
    copy->setActiveCamera((Camera *)(field_88->findCopy(this, copy)));
  /* the background */
  old = copy->field_8c;
  object = field_8c;
  kept = static_cast<Background *>(swv::assignReference(old, object));
  copy->field_8c = kept;
  remapAlignment(copy, this, copy);
  if (copy != NULL)
    swv::cleanupPop(copy);
  return copy;
}

/* ==== 0x0100EBF8  (file offset 0x0EBF8)  swvWorld_New ================================================ */
/* GUESS: name. The type factory's routine for type 22, the World (swvFactoryTable_RegisterTypes registers
   it; swvFactory_New(22) jumps to it): a native World, swv_New_2(0xa0) (r1 set to 0, which swv_New_2 does
   not read) and, when that is not NULL, its constructor swvWorld_Construct; returns it. Ghidra had typed
   it int. Evidence: 0x0100ebf8 - 0x0100ec18 (`mov r1, #0` / `mov r0, #0xa0` / `bl 0x0102cbe0`, `movs r4,
   r0` / `movne r0, r4` / `blne 0x01029540`, `mov r0, r4`). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,600 cases with the others of its round, the same. */
World *World::create()
{
  World *object = (World *)(operator new(0xa0));

  if (object != NULL)
    new (object) World();
  return object;
}

/* ==== 0x01011A84  (file offset 0x11A84)  swvWorld_Lights ============================================= */
/* GUESS: name. The World world's light list (+0x90, an engine light array: items +0x94, count +0x98),
   filled on demand: when its count is 0 the lights are collected first (swvWorld_CollectLights from the
   World itself; GUESS: a World with no Lights collects again on every call). Returns the array. Used by
   swvRenderer_RenderWorld and swvGraphics3D_BindWorld. Evidence: 0x01011a84 - 0x01011aa4 (`ldr r0, [r0,
   #0x98]` / `cmp r0, #0`, `moveq r1, r4` / `moveq r0, r4` / `bleq 0x01019c10`, `add r0, r4, #0x90`).
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the other
   eight, the same. */
LightArray *World::lights()
{
  if (field_90.count == 0)
    collectLights(this);
  return &field_90;
}

/* ==== 0x01011F0C  (file offset 0x11F0C)  swvWorld_Reference ========================================== */
/* GUESS: name. A World's reference(index) (engine vtable +0x18, walked by swvObject3D_References /
   swvObject3D_AnimateReferences: -1 past the last, -2 meaning the next index gives an engine dynamic array
   of objects (+4 items, +8 count)): its own two (+0x88, +0x8c; GUESS: the active Camera and the
   Background, JSR-184 1.1, World; swvWorld_AnimateReferences animates +0x8c) for indices 0 and 1, then the
   Group part, swvGroup_Reference(index - 2). Evidence: 0x01011f0c - 0x01011f48 (both words stored on the
   stack, `cmp r1, #2` / `ldrlt r0, [r0, r1, lsl #2]`, else `sub r1, r1, #2` / `bl`, r0 returned by `ldmia
   ..., pc`; Ghidra had made it void and had read the saved registers as three more arguments). */
int32 World::reference(int32 index) const
{
  int32 own[2];
  int32 reference;

  own[0] = (int32)field_88;
  own[1] = (int32)field_8c;
  if (index < 2)
    reference = own[index];
  else
    reference = Group::reference(index - 2);
  return reference;
}

/* ==== 0x010124AC  (file offset 0x124AC)  swvWorld_IsAnimatable ======================================= */
/* GUESS: name. The World's IsAnimatable(property), its engine vtable +0x20 (the World's first engine
   vtable 0x010027D0, the entry at 0x010027F0; swvObject3D_AddAnimationTrackValue, JSR-184 1.1,
   Object3D.addAnimationTrack, asks it): World adds no property of its own (the spec gives World none
   beyond Group's, and Group's vtable 0x01002750 has swvNode_IsAnimatable itself there), so
   swvNode_IsAnimatable's answer. Ghidra has it as a thunk of swvNode_IsAnimatable. Evidence: 0x010124ac
   (`b 0x01012444`, a tail jump, here a call); the vtable entry 0x010027F0 + its offset is 0x010124ac. */
int32 World::isAnimatable(int32 property) const
{
  return Node::isAnimatable(property);
}

/* ==== 0x01019C10  (file offset 0x19C10)  swvWorld_CollectLights ====================================== */
/* GUESS: name. Fills the World world's light list (+0x90, an engine light array, swvLightArray_Destroy:
   items +0x94, count +0x98, capacity +0x9c) from the subtree at node: nothing for a NULL node or one not
   enabled (+0x3d bit 0, as swvRenderer_CollectNode tests); a node whose engine type (its +4 table's slot
   +4) is 12, a Light (JSR-184 1.1, the file format's section 11.13 Light, ObjectType 12), is appended (the
   array grown first when full: its vtable +4, swvArray_Reserve, with swv_GrowCapacity(count + 1, capacity)
   and the count); then each of its children (+0x38, then each one's +0x34) is walked the same way, for
   every node type. swvWorld_Lights calls it with the World itself. r0 is left as the tests or the walk
   leave it, hence void. Ghidra had added a third argument. Evidence: 0x01019c10 - 0x01019cbc (`movs r5,
   r1` / `ldrbne r0, [r5, #0x3d]` / `tstne r0, #1` / `beq`, `ldr r2, [r1, #4]` / `blx r1` / `cmp r0, #0xc`,
   `add r4, r6, #0x90`, `cmp r0, r1` / `bl 0x0102df78` / `blx r3`, `str r1, [r4, #8]` / `str r1, [r0]`,
   `ldr r4, [r5, #0x38]` / `bl 0x01019c10` / `ldr r4, [r4, #0x34]`). Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases with the other eight, the same. */
void World::collectLights(Node *node)
{
  LightArray *lights = &field_90;
  Node *child;
  int32 capacity;
  int32 count;

  if (node == NULL || (node->nodeFlags & 1) == 0)
    return;
  if (node->getType() == SWVT_LIGHT) {
    if (lights->count == lights->capacity) {
      capacity = swv::growCapacity(lights->count + 1, lights->capacity);
      lights->reserve(capacity, lights->count);
    }
    count = (lights->count)++;
    (((Light * *)lights->items))[count] = (Light *)node;
  }
  for (child = node->firstChild; child != NULL; child = child->nextSibling)
    collectLights(child);
}

/* ==== 0x0101FB28  (file offset 0x1FB28)  swvM3G_ReadWorld ============================================ */
/* M3G file format section 11.30, World (ObjectType 22): reads the record into the native World world: the
   Group part (swvM3G_ReadGroup), the active camera (+0x88, a Camera or null, swvM3G_ReadObjectReference
   with 5) and the background (+0x8c, a Background or null, swvM3G_ReadObjectReference with 4), each kept
   by swv_AssignReference (a reference assignment on the objects' interface pointers, +4: the new one's
   count up, the old one released); then the depths of the World's subtree are cached anew
   (swvNode_SetDepth(world, -1): the World 0, its children 1, ...; a tail jump). Evidence: 0x0101fb28 -
   0x0101fba4 (r0 and r1 kept for swvM3G_ReadGroup: Ghidra had dropped them; `movs r1, r0` / `addne r1, r0,
   #4`, `subne r0, r0, #4`; `mvn r1, #0` / `b 0x01026614`: Ghidra had pasted swvNode_SetDepth's code here).
   */
void World::read(M3GRecord *stream)
{
  Object3D *old;
  Object3D *object;

  Group::read(stream);
  old = field_88;
  object = stream->readObjectReference(5);
  object = static_cast<Object3D *>(swv::assignReference(old, object));
  field_88 = static_cast<Node *>(object);
  old = field_8c;
  object = stream->readObjectReference(4);
  object = static_cast<Object3D *>(swv::assignReference(old, object));
  field_8c = static_cast<Background *>(object);
  setDepth(-1);
}

/* ==== 0x01022900  (file offset 0x22900)  swvWorld_SetAnimatedValue =================================== */
/* A routine Ghidra had no function for (ghidra_scripts/CreateHandWrittenFunctions.java creates it),
   reached through slot +0x1c of the World's first engine vtable, 0x010027D0; written from its disassembly
   (0x01022900 - 0x01022900). GUESS: name. The World's SetAnimatedValue (as swvObject3D_SetAnimatedValue):
   the Node's (swvNode_SetAnimatedValue), a tail jump: the World adds no property. Evidence: `b
   0x0102277c`. */
void World::setAnimated(int32 property, int32 components, const float *valuesFloats)
{
  Vec3 *values = (Vec3 *)valuesFloats;
  Node::setAnimated(property, components, (const float *)valuesFloats);
}

/* ==== 0x01023FC4  (file offset 0x23FC4)  swvWorld_SetActiveCameraValue =============================== */
/* JSR-184 1.1, World.setActiveCamera, native: the World world's active camera (+0x88) becomes camera, kept
   by reference on the +4 parts through swv_AssignReference (the new one's count taken, the old one
   released). Called by swvWorld_SetActiveCamera (slot 50), which refuses NULL, and by swvWorld_Clone (the
   World's copy, with the copied camera). Evidence: 0x01023fc4 - 0x01023ff0 (`ldr r0, [r0, #0x88]`, `addne
   r1, r1, #4`, `addne r0, r0, #4`, `bl 0x01004848`, `subne r0, r0, #4` / `str r0, [r4, #0x88]`). Verified
   with swvWorld_SetBackground (see there). */
void World::setActiveCamera(Camera *camera)
{
  Node *old = field_88;
  Camera *kept;

  kept = static_cast<Camera *>(swv::assignReference(old, camera));
  field_88 = kept;
}

/* ==== 0x010240FC  (file offset 0x240FC)  swvWorld_SetBackgroundValue ================================= */
/* JSR-184 1.1, World.setBackground, native: the World world's background (+0x8c) becomes background (NULL
   allowed), kept by reference on the +4 parts through swv_AssignReference (the new one's count taken, the
   old one released). Called by swvWorld_SetBackground (slot 52, a tail jump). Evidence: 0x010240fc -
   0x01024128 (`ldr r0, [r0, #0x8c]`, `addne r1, r1, #4`, `addne r0, r0, #4`, `bl 0x01004848`, `subne r0,
   r0, #4` / `str r0, [r4, #0x8c]`). Verified with swvWorld_SetBackground (see there). */
void World::setBackground(Background *background)
{
  Background *old = field_8c;
  Background *kept;

  kept = static_cast<Background *>(swv::assignReference(old, background));
  field_8c = kept;
}

/* ==== 0x010261D8  (file offset 0x261D8)  swvWorld_GetType ============================================ */
/* A routine Ghidra has no function for, reached only through the this-adjusting thunk at 0x01002808 (`sub
   r0, r0, #4` / `b`), slot +0x4 of the World's second engine vtable 0x010027D8 (the object's +4; its
   first, 0x010027D0: the destructor swvWorld_Destroy, slot +0x4 swvM3G_ReadWorld; the tables stored by
   swvWorld_Construct); written from its disassembly (0x010261d8 - 0x010261dc). GUESS: name. The World's
   getType: returns 22 (SWVT_WORLD, SwerveObjectType; the M3G ObjectType of the class, M3G file format
   section 12). object is not read. Evidence: `mov r0, #0x16` / `bx lr`. */
int32 World::getType() const
{
  return SWVT_WORLD;
}

/* ==== 0x01029540  (file offset 0x29540)  swvWorld_Construct ========================================== */
/* GUESS: name. The World constructor: the Group part (swvGroup_Construct; Ghidra had dropped its
   argument), the tables 0x010027D0 at +0 and 0x010027D8 at +4; no active camera or background (+0x88,
   +0x8c NULL; JSR-184 1.1, World()'s defaults) and the light list at +0x90 (an embedded object: its base
   table 0x01001EAC, then 0x010024C4; +0x94 .. +0x9c 0; swvWorld_CollectLights fills it). Evidence:
   0x01029540 - 0x01029598 (`mov r4, r0` / `bl 0x0102950c`, the literals 0x0102959c / 0x010295a0 /
   0x010295a4 / 0x010295a8, the stores in this order, `mov r0, r4`). Returns the object (r0; the callers do
   not read it). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases
   with the others of its round, the same. */
World::World()
{
  field_88 = 0;
  field_8c = 0;
  field_90.items = 0;
  field_90.count = 0;
  field_90.capacity = 0;
}

/* ==== 0x0102C37C  (file offset 0x2C37C)  swvWorld_Destroy ============================================ */
/* GUESS: name. A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), slot +0x0
   of the World's first engine vtable, 0x010027D0: the World's destructor (its tables stored by
   swvWorld_Construct). Its two tables stored again (0x010027D0 at +0, 8 bytes on at +4); the active camera
   (+0x88) and the background (+0x8c) released (swv_NativeRelease on their +4) when set; its array at +0x90
   (4-byte elements, vtable 0x010024C4, slot +0 swvLightArray_Destroy; GUESS: the World's light list,
   swvWorld_CollectLights fills it) torn down inline (helper_free on the items +0x94 and, when the count
   +0x98 is -1, on the new buffer +0x9c; then the root table 0x0100203C); then the Group part
   (swvGroup_Destroy, deleting 0) and, when deleting is set, the world freed (helper_free's second entry,
   0x0102990c; a tail jump at 0x0102c408). Evidence: 0x0102c37c - 0x0102c40c (`str r0, [r4]` / `add r0, r0,
   #8` / `str r0, [r4, #4]`, `ldr r0, [r4, #0x88]` and `ldr r0, [r4, #0x8c]`, each `addne r0, r0, #4` /
   `blne 0x01019f28`, `str r0, [r4, #0x90]`, `bl 0x01029908` / `bleq 0x01029908`, `str r0, [r5]`, `bl
   0x0102c2f4` with r1 0, `cmp r6, #0` / `bne 0x0102990c`; the literals 0x0102c410 - 0x0102c418). Verified
   against the binary under emulation (unicorn, callees stubbed): 4,000 cases with the other six, the same.
   */
World::~World()
{
  Camera *camera;
  Background *background;

  camera = static_cast<Camera *>(field_88);
  if (camera != NULL)
    swv_NativeRelease(static_cast<RootInterface *>(camera));
  background = field_8c;
  if (background != NULL)
    swv_NativeRelease(static_cast<RootInterface *>(background));
}

/* ==== 0x0103D1EC  (file offset 0x3D1EC)  swvWorld_GetActiveCamera ==================================== */
/* JSR-184 1.1, World.getActiveCamera: ISwerveObject slot 49 (+0xc4) of World (kh_types.h
   SwerveWorldVtbl.GetActiveCamera): in an error frame, the native World's active camera (+0x88; NULL kept)
   wrapped (swv_WrapObject, the camera's +4 part) into *ppo. Returns swv_WrapObject's result, or on an
   error its result code (swv_ErrorToResult). Evidence: 0x0103d1ec - 0x0103d254 (`ldr r0, [r4, #4]` /
   `subne r0, r0, #4`, `ldr r0, [r0, #0x88]` / `addne r0, r0, #4`, `bl 0x01039fb4`, `bl 0x0103976c`).
   Verified against the binary under emulation (see swvWorld_SetBackground). */
int32 api::World_GetActiveCamera(ISwerveObject *po, ISwerveObject **ppo)
{
  int32 result;
  int32 error;
  World *world;
  Camera *camera;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    world = static_cast<World *>((RootInterface *)po->pNative);
    camera = static_cast<Camera *>(world->field_88);
    result = swv_WrapObject(camera, ppo);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103D258  (file offset 0x3D258)  swvWorld_GetBackground ====================================== */
/* JSR-184 1.1, World.getBackground: ISwerveObject slot 51 (+0xcc) of World (kh_types.h
   SwerveWorldVtbl.GetBackground): in an error frame, the native World's background (+0x8c; NULL kept, the
   spec's default) wrapped (swv_WrapObject, the background's +4 part) into *ppo. Returns swv_WrapObject's
   result, or on an error its result code (swv_ErrorToResult). Evidence: 0x0103d258 - 0x0103d2c0 (`ldr r0,
   [r0, #0x8c]` / `addne r0, r0, #4`, `bl 0x01039fb4`, `bl 0x0103976c`). Verified against the binary under
   emulation (see swvWorld_SetBackground). */
int32 api::World_GetBackground(ISwerveObject *po, ISwerveObject **ppo)
{
  int32 result;
  int32 error;
  World *world;
  Background *background;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    world = static_cast<World *>((RootInterface *)po->pNative);
    background = world->field_8c;
    result = swv_WrapObject(background, ppo);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103D314  (file offset 0x3D314)  swvWorld_SetActiveCamera ==================================== */
/* JSR-184 1.1, World.setActiveCamera: ISwerveObject slot 50 (+0xc8) of World (kh_types.h
   SwerveWorldVtbl.SetActiveCamera): in an error frame, error -1302 (NullPointerException, as the spec
   says; swv_Throw, which does not return) without a camera (or one without a native object), then
   swvWorld_SetActiveCameraValue(the native World, the camera's native object). The spec's other condition,
   the camera a descendant of the World, is checked at render time, not here. Returns 0, or on an error its
   result code (swv_ErrorToResult). Evidence: 0x0103d314 - 0x0103d390 (`movs r6, r0` / `subne r6, r0, #4`,
   `movs r0, r5` / `ldrne r0, [r5, #4]` / `subne r5, r0, #4`, `cmp r5, #0` / `ldreq r0` -1302 / `bleq
   0x0102f7e0`, `bl 0x01023fc4`, `mov r4, #0`). Verified against the binary under emulation (see
   swvWorld_SetBackground). */
int32 api::World_SetActiveCamera(ISwerveObject *po, ISwerveObject *pCamera)
{
  int32 result = 0;
  int32 error;
  World *world;
  Camera *camera;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    world = static_cast<World *>((RootInterface *)po->pNative);
    camera = (Camera *)(pCamera != NULL ? static_cast<Camera *>((RootInterface *)pCamera->pNative) : NULL);
    if (camera == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    world->setActiveCamera(camera);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103D398  (file offset 0x3D398)  swvWorld_SetBackground ====================================== */
/* JSR-184 1.1, World.setBackground: ISwerveObject slot 52 (+0xd0) of World (kh_types.h
   SwerveWorldVtbl.SetBackground): swvWorld_SetBackgroundValue(the native World, the background's native
   object; NULL allowed, as the spec says: the defaults clear the frame buffer); no error frame, a tail
   jump (Ghidra had pasted the native's code here). Evidence: 0x0103d398 - 0x0103d3b4 (`ldr r0, [r0, #4]` /
   `subne r0, r0, #4`, `cmp r1, #0` / `ldrne r1, [r1, #4]` / `subne r1, r1, #4`, `b 0x010240fc`). Verified
   with swvWorld_GetActiveCamera, swvWorld_GetBackground, swvWorld_SetActiveCamera and the two natives
   against the binary under emulation (unicorn, every callee stubbed, error frames entered and failed):
   6,000 cases, every call, its arguments, the stores and the result the same, 0 mismatches. */
void api::World_SetBackground(ISwerveObject *po, ISwerveObject *pBackground)
{
  World *world = static_cast<World *>((RootInterface *)po->pNative);
  Background *background;

  background = (Background *)(pBackground != NULL ? static_cast<Background *>((RootInterface *)pBackground->pNative) : NULL);
  world->setBackground(background);
}

}   /* namespace swv */
