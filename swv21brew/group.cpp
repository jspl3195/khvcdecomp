/* group.cpp - Group */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01002D60  (file offset 0x02D60)  swvGroup_AddChildValue ====================================== */
/* GUESS: name. JSR-184 1.1, Group.addChild(child) on the group group: error -1302 (NullPointerException)
   for a NULL child; -1301 (IllegalArgumentException) when the child is the group itself, a World (type
   0x16, the child's engine vtable +4 on its +4 part), already has a parent (+0x30) or is an ancestor of
   the group (swvNode_IsAncestorOf). Differs from 1.1 (GUESS: 1.0 behaviour): 1.1 throws only for a parent
   other than this Group, here a child already in this group is refused too. Then the child linked in, a
   tail jump in the binary: as the first child (swvNode_InsertFirstChild, with the group) when the group
   has none (+0x38), else after the last one (swvNode_InsertAfter, with the last child, +0x34 the next
   sibling; Ghidra had dropped that argument and repeated swvNode_InsertFirstChild's code here): its count
   of references (+8) up, its parent set, its depth, and the root World's cache cleared. Evidence:
   0x01002d60 - 0x01002df0 (`ldreq r0, [0x1002df4]` -1302, `cmp r4, r5` / `beq`, `blx r1` / `cmp r0,
   #0x16`, `ldr r0, [r4, #0x30]`, `bl 0x01013ab0` with r0 the child, `ldr r0, [0x1002df8]` -1301, `moveq
   r1, r5` / `moveq r0, r4` / `beq 0x0101456c`, the `ldr r0, [r1, #0x34]` loop, `mov r0, r4` / `bl
   0x01014510` with r1 the last child). */
void Group::addChild(Node *child)
{
  Node *last;

  if (child == NULL)
    swv::throwError(SWVE_NULL_POINTER);
  if (child == this ||
      (child->getType() == SWVT_WORLD) ||
      child->parent != NULL || isAncestorOf(child) != 0)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  last = firstChild;
  if (last == NULL)
    child->insertFirstChild(this);
  else {
    while (last->nextSibling != NULL)
      last = last->nextSibling;
    child->insertAfter(last);
  }
}

/* ==== 0x01003B00  (file offset 0x03B00)  swvGroup_AnimateReferences ================================== */
/* GUESS: name. Slot +0x14 of the Group's engine vtable (swvObject3D_AnimateValue tail-calls it;
   swvWorld_AnimateReferences after the background): as swvObject3D_AnimateReferences, but first each child
   (+0x38, then each one's +0x34; JSR-184 1.1, Group: its children are reachable) is animated, then only
   the Object3D references, through swvObject3D_Reference directly (the animation tracks), not the class's
   vtable +0x18 (which lists the children too); a reference that is -2 is followed by an engine pointer
   array (+4 the items, +8 the count) whose non-NULL items are each animated, -1 ends the walk, 0 is
   skipped (the walk swvObject3D_References makes too). Returns the smallest validity, validity to start
   with. Evidence: 0x01003b00 - 0x01003be4 (`ldr r4, [r0, #0x38]`, `bl 0x01003c38` / `cmp r0, r5` / `ldr
   r4, [r4, #0x34]` / `movlt r5, r0`, `mov r1, #0` / `mov r7, #1` / `b 0x01003bd0`, `cmn r0, #2`, `mov r1,
   r7` / `add r7, r7, #1` / `bl 0x01011bfc` at 0x01003b60 and 0x01003bd4, `cmn r0, #1` / `bne`, `mov r0,
   r5`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same.
   */
int32 Group::animateReferences(int32 worldTime, int32 validity, int32 pass)
{
  Node *child;
  uint8 *list;
  Object3D *item;
  int32 reference;
  int32 next = 0;
  int32 result;
  int32 i;

  for (child = firstChild; child != NULL; child = child->nextSibling) {
    result = child->animate(worldTime, pass);
    if (result < validity)
      validity = result;
  }
  while ((reference = Object3D::reference(next++)) != -1) {
    if (reference == -2) {
      list = (uint8 *)Object3D::reference(next++);
      for (i = 0; i < *(int32 *)(list + 8); i++) {
        item = (Object3D *)((*(uint8 ***)(list + 4))[i]);
        if (item != NULL) {
          result = item->animate(worldTime, pass);
          if (result < validity)
            validity = result;
        }
      }
    }
    else if (reference != 0) {
      result = ((Object3D *)reference)->animate(worldTime, pass);
      if (result < validity)
        validity = result;
    }
  }
  return validity;
}

/* ==== 0x01007A7C  (file offset 0x07A7C)  swvGroup_Clone ============================================== */
/* GUESS: name. The Group's duplicate (JSR-184 1.1, Object3D.duplicate), slot +0x10 of its engine vtable
   0x01002750: a new Group (swv_New_2(0x88), swvGroup_Construct) held on the cleanup stack while
   swvNode_CopyFrom fills it and swvNode_RemapAlignment points the copied subtree's alignment references at
   its own nodes; then taken off (swv_CleanupPop) and returned. Ghidra had given it three phantom
   parameters. Evidence: 0x01007a7c - 0x01007ae8 (`mov r0, #0x88` / `bl 0x0102cbe0`, `blne 0x0102950c`, `bl
   0x0100f8e8` / `bl 0x0101807c`, `bl 0x01006da4`, `mov r0, r4` / `mov r3, r4` / `mov r2, r5` / `mov r1,
   r5` / `bl 0x0100f030`, `bl 0x010171a0`, `mov r0, r4`). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases, the same. */
Object3D *Group::clone()
{
  Group *copy = (Group *)(operator new(0x88));

  if (copy != NULL)
    new (copy) Group();
  if (copy != NULL)
    swv::cleanupStack()->push(copy);
  copy->copyFrom(this);
  remapAlignment(copy, this, copy);
  if (copy != NULL)
    swv::cleanupPop(copy);
  return copy;
}

/* ==== 0x0100EB58  (file offset 0x0EB58)  swvGroup_New ================================================ */
/* GUESS: name. The type factory's routine for type 9, the Group (swvFactoryTable_RegisterTypes registers
   it; swvFactory_New(9) jumps to it): a native Group, swv_New_2(0x88) (r1 set to 0, which swv_New_2 does
   not read) and, when that is not NULL, its constructor swvGroup_Construct; returns it. Ghidra had typed
   it int. Evidence: 0x0100eb58 - 0x0100eb78 (`mov r1, #0` / `mov r0, #0x88` / `bl 0x0102cbe0`, `movs r4,
   r0` / `movne r0, r4` / `blne 0x0102950c`, `mov r0, r4`). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,600 cases with the others of its round, the same. */
Group *Group::create()
{
  Group *object = (Group *)(operator new(0x88));

  if (object != NULL)
    new (object) Group();
  return object;
}

/* ==== 0x0100F594  (file offset 0x0F594)  swvGroup_ChildCount ========================================= */
/* The number of children of a native Group (JSR-184 1.1, Group.getChildCount): its child list, the
   first child at +0x38, each child's next sibling at +0x34, counted to the NULL. Evidence: 0x0100f594 -
   0x0100f5b0 (`ldr r1, [r1, #0x38]`, then `addne r0, r0, #1` / `ldrne r1, [r1, #0x34]` / `bne`). Only
   swvGroup_GetChildCount (kh_types.h SwerveGroupVtbl slot 43) calls it. */
int32 Group::childCount() const
{
  const Node *child;
  int32 count = 0;

  for (child = firstChild; child != NULL;
       child = child->nextSibling) count++;
  return count;
}

/* ==== 0x0100F5B4  (file offset 0x0F5B4)  swvGroup_NthChild =========================================== */
/* GUESS: name. The child of a native Group whose number is *index (0 the first; the list as in
   swvGroup_ChildCount), or NULL when there are not that many: *index goes down by one for each child
   reached, so it ends at -1 when the child is found. Evidence: 0x0100f5b4 - 0x0100f5d8 (`ldrne r2,
   [r1]` / `subne r2, r2, #1` / `strne r2, [r1]` / `cmnne r2, #1` / `bne`, the child left in r0;
   Ghidra had read r2 as a third parameter and dropped the result). Used by swvGroup_Child and
   swvGroup_Reference. */
Node *Group::nthChild(int32 *index) const
{
  Node *child = firstChild;

  while (child != NULL && --*index != -1)
    child = child->nextSibling;
  return child;
}

/* ==== 0x0100F5DC  (file offset 0x0F5DC)  swvGroup_Child ============================================== */
/* Child index of a native Group (JSR-184 1.1, Group.getChild): error -1101 (IndexOutOfBoundsException;
   swv_Throw, which does not return) for a negative index or when the Group has no such child
   (swvGroup_NthChild gives NULL). Evidence: 0x0100f5dc - 0x0100f618 (the index kept on the stack for
   swvGroup_NthChild, `movlt` / `bllt` and `moveq` / `bleq` the error, r0 the child; Ghidra had read the
   saved registers as a 64-bit result). Only swvGroup_GetChild (slot 44) calls it. */
Node *Group::child(int32 index) const
{
  Node *child;

  if (index < 0)
    swv::throwError(SWVE_INDEX_OUT_OF_BOUNDS);
  child = nthChild(&index);
  if (child == NULL)
    swv::throwError(SWVE_INDEX_OUT_OF_BOUNDS);
  return child;
}

/* ==== 0x01011EE4  (file offset 0x11EE4)  swvGroup_Reference ========================================== */
/* GUESS: name. A Group's reference(index): its children first
   (swvGroup_NthChild, which leaves index less the children it passed), then swvObject3D_Reference with
   what is left. Evidence: 0x01011ee4 - 0x01011f08 (the index kept on the stack, `bl 0x0100f5b4` /
   `cmp r0, #0`, `ldreq r1, [sp, #8]` / `bleq 0x01011bfc`, r0 returned by `ldmia ..., pc`; Ghidra had
   made it void, with a third parameter). swvWorld_Reference chains to it. */
int32 Group::reference(int32 index) const
{
  int32 reference = (int32)nthChild(&index);

  if (reference == 0)
    reference = Object3D::reference(index);
  return reference;
}

/* ==== 0x01016D8C  (file offset 0x16D8C)  swvGroup_PickRayValue ======================================= */
/* JSR-184 1.1, Group.pick(scope, ox, oy, oz, dx, dy, dz, ri), the ray form, on the native group group (the
   ISwerveObject slot 47, swvGroup_PickRay, passes the origin and the direction as three floats each, and
   ri as the native RayIntersection or NULL): error -1301 (IllegalArgumentException; swv_Throw, which does
   not return) when the direction is zero, which the engine takes as each |d| at most 0x377ba882 (about
   1.5e-5; the spec says dx = dy = dz = 0); then the pick state (swvPickState_Get: +0x30 no camera, +0x38
   the scope, +8 to swvArray_SetCount with 0) gets the ray's two ends, +0x18 the origin and +0x24 origin +
   direction (swv_Vec3Copy); the result record (swvPick_Record, +0x34; swvRayIntersection_SetIntersected
   with 0: no intersected node, its +0xc; +0x14 the distance FLT_MAX 0x7f7fffff) given the origin and the
   direction (swvRayIntersection_SetRay: its +0x34 and +0x40, the ray RayIntersection.getRay returns);
   swvPicker_PickNode the pick through the group (its picker, +0x88, the state, the group). Returns 1 for a
   hit (the record's intersected node set) and then fills ri, when set, from the record
   (swvRayIntersection_Assign(ri, record): r1 restored, Ghidra had dropped it; the spec leaves ri
   unmodified on a miss), 0 for none; swvRayIntersection_SetIntersected on the record again (releases the
   node). The same tail as the camera form (swvGroup_PickCameraValue, 0x01016ECC), which also sets +0x30 to
   the camera. Ghidra had dropped swvArray_SetCount's count (r1, the 0 stored at +0x30), read the saved r1
   - r3 as locals and pasted stale flags into the three compares: written with common.h's FLOAT_GT after
   the comma (each `bls` goes on to the next, the last `bhi` skips the error). Evidence: 0x01016d8c -
   0x01016ebc (`bic r0, r0, #0x80000000` / `bl 0x0103f534` and the `ldrls` / `blls` pairs, `bhi` / `bl
   0x0102f7e0` with -1301; `mov r1, #0` / `str r1, [r0, #0x30]` / `str r9, [r0, #0x38]` / `add r0, r0, #8`
   / `bl 0x01023184`; `bl 0x0103eee8` three times, direction word then origin word, `stmib sp, {r9, r10}`,
   `add r1, sp, #4` / `bl 0x010279d0`; `str r1, [r0, #0x14]`; `add r0, r8, #0x88` / `bl 0x010166a4`; `movs
   r5, r0` / `movne r5, #1`, `cmpne r7, #0` / `ldr r1, [r4, #0x34]` / `blne 0x01027a54`). */
int32 Group::pickRay(int32 scope, const Vec3 *origin, const float *direction, RayIntersection *ri)
{
  float end[3];
  PickState *state;
  RayIntersection *record;
  int32 hit;

  if (!((Math::fabsf(direction[0])) > 1.5e-05f) &&
      !((Math::fabsf(direction[1])) > 1.5e-05f) &&
      !((Math::fabsf(direction[2])) > 1.5e-05f))
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  state = PickState::get();
  state->camera = 0;
  state->scope = scope;
  ((Array *)(&state->segments.segments))->setCount(0);
  swv::vec3Copy(&state->segment.origin, origin);
  end[0] = (direction[0] + origin->x);
  end[1] = (direction[1] + origin->y);
  end[2] = (direction[2] + origin->z);
  swv::vec3Copy(&state->segment.end, (const Vec3 *)end);
  record = Picker::record();
  state->intersection = record;
  record->setIntersected(NULL);
  state->intersection->distance = 3.4028235e+38f;
  state->intersection->setRay(origin, direction);
  Picker::pickNode(state, this);
  hit = state->intersection->intersected != 0;
  if (hit != 0 && ri != NULL)
    ri->assign((const uint8 *)state->intersection);
  state->intersection->setIntersected(NULL);
  return hit;
}

/* ==== 0x01016ECC  (file offset 0x16ECC)  swvGroup_PickCameraValue ==================================== */
/* JSR-184 1.1, Group.pick(scope, x, y, camera, ri), the camera form, on the native group group (the
   ISwerveObject slot 48, swvGroup_PickCamera, passes x and y as floats, the native Camera, never NULL: its
   -1302 NullPointerException for a NULL camera, and ri as the native RayIntersection or NULL): error -1300
   (IllegalStateException; swv_Throw, which does not return) unless the camera is in the group's scene
   graph (swvNode_SameSceneGraph; the spec: no scene graph path between camera and this Group); then the
   pick state (swvPickState_Get: +8 to swvArray_SetCount with 0, +0x30 the camera, +0x38 the scope) gets a
   ray through the viewport point (2x - 1, 1 - 2y) at depths -1 and 1 (+0x18 and +0x24, swv_Vec3Copy; the
   spec's p and p' in NDC), by the inverse of the camera's matrix (swvCamera_ProjectionMatrix,
   swv_Matrix4Copy, swv_Matrix4Invert; GUESS: its projection, the spec's P inverse;
   swv_Matrix4TransformProject with w 1.0), error -1300 too when it cannot be inverted: differs from 1.1
   (GUESS: 1.0 behaviour), whose ArithmeticException is -1000 (the same r6, 0x01016f40); the group's picker
   (+0x88: swvPicker_PushSegment before and after); the ray then taken to the group (swvNode_TransformTo,
   camera to group, into a matrix whose flags word, +0x40, is first set to 0x20: the binary keeps the
   point's three words in that matrix's last three, as here; swv_Matrix4Classify,
   swvPicker_TransformSegment); the result record (swvPick_Record, +0x34; swvRayIntersection_SetIntersected
   with 0, +0x14 the distance FLT_MAX 0x7f7fffff) given the ray's start and far - near (swv_frsb;
   swvRayIntersection_SetRay; the spec's origin p and direction p' - p); swvPicker_PickNode the pick
   through the group, swvPicker_PopSegment twice; the result 1 for a hit (the record's +0xc), and then ri,
   when set, filled from the record (swvRayIntersection_Assign(ri, record): r1 restored, Ghidra had dropped
   it; the spec leaves ri unmodified on a miss), swvRayIntersection_SetIntersected on the record again. The
   same tail as the ray form (swvGroup_PickRayValue, 0x01016D8C). Evidence: 0x01016ecc - 0x01017118 (`ldr
   r6, [0x101711c]` -1300 for both checks, `str r10, [r4, #0x30]` / `str r11, [r4, #0x38]`, `orr r0, r11,
   r11, lsl #0x8` -1.0 at sp + 0x4c, `mov r0, #0x20` / `str r0, [sp, #0x4c]` then `add r2, sp, #0xc` / `bl
   0x010048e4`, `sub r1, r11, #0xc0000001`, `ldr r1, [r4, #0x34]` / `movne r0, r9` / `blne 0x01027a54`). */
int32 Group::pickCamera(int32 scope, float x, float y, Camera *camera, RayIntersection *ri)
{
  float direction[3];
  Matrix4 transform;
  Vec3 *point = (Vec3 *)(&transform.m[14]);
  Matrix4 inverse;
  PickState *state;
  RaySegment *nearPoint;
  Vec3 *farPoint;
  float pointX;
  float pointY;
  int32 hit;

  if (Node::sameSceneGraph(this, camera) == 0)
    swv::throwError(SWVE_ILLEGAL_STATE);
  state = PickState::get();
  ((Array *)(&state->segments.segments))->setCount(0);
  state->camera = camera;
  state->scope = scope;
  swv::matrix4Copy(&inverse, camera->getProjectionMatrix());
  if (swv::matrix4Invert(&inverse) == 0)
    swv::throwError(SWVE_ILLEGAL_STATE);
  pointX = (x * 2.0f);
  pointY = (y * 2.0f);
  pointX = (pointX - 1.0f);
  pointY = (1.0f - pointY);
  nearPoint = &state->segment;
  farPoint = &state->segment.end;
  point->x = pointX;
  point->y = pointY;
  point->z = -1.0f;
  swv::vec3Copy((Vec3 *)nearPoint, point);
  point->x = pointX;
  point->y = pointY;
  point->z = 1.0f;
  swv::vec3Copy(farPoint, point);
  Picker::pushSegment(state);
  swv::matrix4TransformProject(point, &inverse, (const Vec3 *)nearPoint, 1.0f);
  swv::vec3Copy((Vec3 *)nearPoint, point);
  swv::matrix4TransformProject(point, &inverse, farPoint, 1.0f);
  swv::vec3Copy(farPoint, point);
  Picker::pushSegment(state);
  transform.flags = 0x20;
  camera->transformTo(this, &transform);
  swv::matrix4Classify(&transform);
  Picker::transformSegment(state, &transform);
  state->intersection = Picker::record();
  state->intersection->setIntersected(NULL);
  state->intersection->distance = 3.4028235e+38f;
  direction[0] = (farPoint->x - nearPoint->origin.x);
  direction[1] = (farPoint->y - nearPoint->origin.y);
  direction[2] = (farPoint->z - nearPoint->origin.z);
  state->intersection->setRay((const Vec3 *)nearPoint, direction);
  Picker::pickNode(state, this);
  Picker::popSegment(state);
  Picker::popSegment(state);
  hit = state->intersection->intersected != 0;
  if (hit != 0 && ri != NULL)
    ri->assign((const uint8 *)state->intersection);
  state->intersection->setIntersected(NULL);
  return hit;
}

/* ==== 0x0101A104  (file offset 0x1A104)  swvGroup_RemoveChildValue =================================== */
/* JSR-184 1.1, Group.removeChild, native: a NULL child is ignored, as the spec says; error -1301
   (IllegalArgumentException, swv_Throw, which does not return) for a child with the transform-reference
   flag (+0x3d bit 2, set by swvSkinnedMesh_FindOrAddBone, SkinnedMesh.addTransform, on a bone and its
   ancestors up to the skeleton: the spec's "would break a connection between a SkinnedMesh node and one of
   its transform references"); then, when the child is among the group's children (+0x38 the first, +0x34
   the next sibling; anything else silently ignored, as the spec says), swvNode_Detach(child) unlinks it
   from its parent (Ghidra had dropped that argument). Evidence: 0x0101a104 - 0x0101a14c (`movs r4, r1` /
   `beq`, `ldrb r0, [r4, #0x3d]` / `tst r1, r0, lsr #2` / `ldrne r0` -1301 / `blne 0x0102f7e0`, `ldr r0,
   [r5, #0x38]`, the `cmp r0, r4` / `ldrne r0, [r0, #0x34]` loop, `bl 0x010261f0` with r0 the child).
   Verified with swvGroup_AddChild and swvGroup_RemoveChild against the binary under emulation (unicorn,
   every callee stubbed, error frames entered and failed): 6,000 cases, every call, its arguments, the
   stores and the result the same, 0 mismatches. */
void Group::removeChild(Node *child)
{
  Node *node;

  if (child != NULL) {
    if ((child->nodeFlags >> 2 & 1) != 0)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    node = firstChild;
    while (node != NULL && node != child)
      node = node->nextSibling;
    if (node != NULL)
      child->detach();
  }
}

/* ==== 0x0101F9A8  (file offset 0x1F9A8)  swvM3G_ReadGroup ============================================ */
/* M3G file format section 11.9, Group (ObjectType 9): reads the record into the native Group group: the
   Node part (swvM3G_ReadNode), then the children (ObjectIndex[]: a count, swvM3G_ReadCount with 4 bytes an
   element, then each a Node, swvM3G_ReadNodeReference with 0), each added by swvGroup_AddChildValue.
   swvM3G_ReadWorld reads its Group part with it. Evidence: 0x0101f9a8 - 0x0101f9f4 (r0 and r1 kept for
   swvM3G_ReadNode: Ghidra had dropped them; the `blt` loop on the count). */
void Group::read(M3GRecord *stream)
{
  int32 count;
  int32 i;

  Node::read(stream);
  count = stream->readCount(4);
  for (i = 0; i < count; i++)
    addChild(stream->readNodeReference(0));
}

/* ==== 0x010261C8  (file offset 0x261C8)  swvGroup_GetType ============================================ */
/* A routine Ghidra has no function for, reached only through the this-adjusting thunk at 0x01002788 (`sub
   r0, r0, #4` / `b`), slot +0x4 of the Group's second engine vtable 0x01002758 (the object's +4; its
   first, 0x01002750: the destructor swvGroup_Destroy, slot +0x4 swvM3G_ReadGroup; the tables stored by
   swvGroup_Construct); written from its disassembly (0x010261c8 - 0x010261cc). GUESS: name. The Group's
   getType: returns 9 (SWVT_GROUP, SwerveObjectType; the M3G ObjectType of the class, M3G file format
   section 12). object is not read. Evidence: `mov r0, #0x9` / `bx lr`. */
int32 Group::getType() const
{
  return SWVT_GROUP;
}

/* ==== 0x0102950C  (file offset 0x2950C)  swvGroup_Construct ========================================== */
/* GUESS: name. The Group constructor, also the base of the World's (swvWorld_Construct): the Node part
   (swvNode_Construct; Ghidra had dropped its argument), its empty member at +0x88
   (swvEmptyObject_Construct; its result not read), the tables 0x01002750 at +0 and 8 bytes on at +4. Its
   children are the Node's first-child list (+0x38). Evidence: 0x0102950c - 0x01029538 (`mov r4, r0` / `bl
   0x01029370`, `add r0, r4, #0x88` / `bl 0x010293d4`, the literal 0x0102953c, `mov r0, r4`). Returns the
   object (r0; the callers do not read it). Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases with the others of its round, the same. */
Group::Group()
{
}

/* ==== 0x0102C2F4  (file offset 0x2C2F4)  swvGroup_Destroy ============================================ */
/* GUESS: name. The Group's destructor (slot +0x0 of its engine vtable 0x01002750; its tables stored by
   swvGroup_Construct). Its two tables stored again (0x01002750 at +0, 8 bytes on at +4); it holds no
   objects of its own (its children are taken off by the Node part); then the Node part (swvNode_Destroy,
   deleting 0) and, when deleting is set, the object freed (helper_free's second entry, 0x0102990c; a tail
   jump at 0x0102c32c). Evidence: 0x0102c2f4 - 0x0102c330 (`str r0, [r4]` / `add r0, r0, #8` / `str r0,
   [r4, #4]`, `bl 0x0102c1dc` with r1 0, `cmp r5, #0` / `bne 0x0102990c`; the literal 0x0102c334). Verified
   against the binary under emulation (unicorn, callees stubbed): 4,000 cases with the other eleven, the
   same. Ghidra had given it, and the Node call, two more arguments. */
Group::~Group()
{
}

/* ==== 0x01030220  (file offset 0x30220)  swvGroup_AddChild =========================================== */
/* JSR-184 1.1, Group.addChild: ISwerveObject slot 45 (+0xb4) of Group and World (kh_types.h
   SwerveGroupVtbl.AddChild): in an error frame, swvGroup_AddChildValue(the native group, the child's
   native object; NULL for a NULL child or one without a native object), which raises the spec's
   NullPointerException (-1302) and IllegalArgumentException (-1301) cases. Returns 0, or on an error its
   result code (swv_ErrorToResult). Evidence: 0x01030220 - 0x01030288 (`mov r4, #0` the result, `ldr r0,
   [r6, #4]` / `subne r0, r0, #4`, `movs r1, r5` / `ldrne r1, [r5, #4]` / `subne r1, r1, #4`, `bl
   0x01002d60`, `bl 0x0103976c` / `mov r4, r0`). Verified against the binary under emulation (see
   swvGroup_RemoveChildValue). */
int32 api::Group_AddChild(ISwerveObject *po, ISwerveObject *pChild)
{
  int32 result = 0;
  int32 error;
  Group *group;
  Node *child;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    group = static_cast<Group *>((RootInterface *)po->pNative);
    child = (Node *)(pChild != NULL ? static_cast<Node *>((RootInterface *)pChild->pNative) : NULL);
    group->addChild(child);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x010302EC  (file offset 0x302EC)  swvGroup_GetChild =========================================== */
/* GUESS: name. ISwerveObject slot 44 (+0xb0) of Group and World (kh_types.h SwerveGroupVtbl.GetChild): in
   an error frame, swvGroup_Child(native, index) wrapped (swv_WrapObject, the child's +4 part) into *ppo;
   on an error its result code (swv_ErrorToResult). Evidence: 0x010302ec - 0x0103035c (`mov r1, r4` / `bl
   0x0100f5dc`, `addne r0, r0, #0x4`, `mov r1, r6` / `bl 0x01039fb4`, `bl 0x0103976c`). */
int32 api::Group_GetChild(ISwerveObject *po, int32 index, ISwerveObject **ppo)
{
  int32 result;
  int32 error;
  const Group *group;
  Node *child;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    group = static_cast<Group *>((RootInterface *)po->pNative);
    child = group->child(index);
    result = swv_WrapObject(child, ppo);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01030360  (file offset 0x30360)  swvGroup_GetChildCount ====================================== */
/* GUESS: name. ISwerveObject slot 43 (+0xac) of Group and World (kh_types.h
   SwerveGroupVtbl.GetChildCount): *pCount = swvGroup_ChildCount of the native object (po->pNative, +4,
   less 4). Evidence: 0x01030360 - 0x0103037c (`subne r0, r0, #0x4` / `bl 0x0100f594`, `str r0, [r4,
   #0x0]`). */
void api::Group_GetChildCount(ISwerveObject *po, int32 *pCount)
{
  const Group *group = static_cast<Group *>((RootInterface *)po->pNative);
  *pCount = group->childCount();
}

/* ==== 0x010303F0  (file offset 0x303F0)  swvGroup_PickCamera ========================================= */
/* JSR-184 1.1, Group.pick(scope, x, y, camera, ri), the camera form: ISwerveObject slot 48 (+0xc0) of
   Group and World (kh_types.h SwerveGroupVtbl.PickCamera; the ray form is slot 47, swvGroup_PickRay): in
   an error frame, x and y checked by swv_CheckFloat (error -1001 for a denormal, infinite or NaN float),
   then error -1302 (NullPointerException; swv_Throw, which does not return) for a NULL camera or one
   without a native object (the spec: camera is null), then swvGroup_PickCameraValue(the native group
   (po->pNative, less 4 when not NULL), scope, x, y, the native Camera (camera's pNative less 4), the
   native RayIntersection (ri's pNative less 4; NULL for a NULL ri or one without a native object)),
   which raises the spec's IllegalStateException (-1300) for a camera in another scene graph, and its
   result (1 for a hit) stored as a byte in *pHit; returns 0, or on an error its result code
   (swv_ErrorToResult; *pHit then not written). Evidence: 0x010303f0 - 0x010304b8 (`mov r6, #0x0` the
   result, `ldm r9, {r4, r5, r9}` camera / ri / pHit from the stack, `bl 0x0102ed04` twice, `movs r0,
   r4` / `ldrne r0, [r4, #0x4]` / `movs r4, r0` / `subne r4, r0, #0x4` / `cmp r4, #0x0` / `ldreq r0,
   [pc, #0x4c]` -1302 / `bleq 0x0102f7e0`, `str r4, [sp]` / `str r3, [sp, #0x4]`, `bl 0x01016ecc` /
   `strb r0, [r9]`, `bl 0x0103976c` / `mov r6, r0`). */
int32 api::Group_PickCamera(ISwerveObject *po, int32 scope, float x, float y, ISwerveObject *camera, ISwerveObject *ri, uint8 *pHit)
{
  int32 result = 0;
  int32 error;
  Group *group;
  Camera *view;
  RayIntersection *ray;
  float pointX;
  float pointY;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    group = static_cast<Group *>((RootInterface *)po->pNative);
    pointX = swv::checkFloat(x);
    pointY = swv::checkFloat(y);
    view = NULL;
    if (camera != NULL)
      view = static_cast<Camera *>((RootInterface *)camera->pNative);
    if (view == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    ray = NULL;
    if (ri != NULL)
      ray = static_cast<RayIntersection *>((RootInterface *)ri->pNative);
    *pHit = (uint8)group->pickCamera(scope, pointX, pointY, view, ray);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x010304C0  (file offset 0x304C0)  swvGroup_PickRay ============================================ */
/* JSR-184 1.1, Group.pick(scope, ox, oy, oz, dx, dy, dz, ri), the ray form: ISwerveObject slot 47 (+0xbc)
   of Group and World (kh_types.h SwerveGroupVtbl.Pick; the game's camera_avoid_walls casts its wall ray
   with it): in an error frame, the origin's and the direction's three floats each checked by
   swv_CheckFloat (error -1001 for a denormal, infinite or NaN float) into two local vectors (each first
   zeroed), then swvGroup_PickRayValue(the native group (po->pNative, less 4 when not NULL), scope, the
   origin, the direction, the native RayIntersection (ri's pNative less 4; NULL for a NULL ri or one
   without a native object)) and its result (1 for a hit) stored as a byte in *pHit; returns 0, or on an
   error its result code (swv_ErrorToResult; *pHit then not written). Evidence: 0x010304c0 - 0x010305b4
   (`mov r8, #0x0` the result, `str r6, [sp, #0x10]` .. `[sp, #0x18]` and `[sp, #0x4]` .. `[sp, #0xc]`
   the zeroed vectors, `bl 0x0102ed04` six times, `movs r0, r7` / `ldrne r0, [r7, #0x4]` / `movs r3, r0`
   / `subne r3, r0, #0x4` / `str r3, [sp]`, `bl 0x01016d8c` / `strb r0, [r10]`, `bl 0x0103976c` / `mov
   r8, r0`). */
int32 api::Group_PickRay(ISwerveObject *po, int32 scope, const float *origin, const float *direction, ISwerveObject *ri, uint8 *pHit)
{
  int32 result = 0;
  int32 error;
  Group *group;
  RayIntersection *ray;
  float rayDirection[3];
  float rayOrigin[3];
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    group = static_cast<Group *>((RootInterface *)po->pNative);
    rayOrigin[0] = 0;
    rayOrigin[1] = 0;
    rayOrigin[2] = 0;
    rayOrigin[0] = swv::checkFloat(origin[0]);
    rayOrigin[1] = swv::checkFloat(origin[1]);
    rayOrigin[2] = swv::checkFloat(origin[2]);
    rayDirection[0] = 0;
    rayDirection[1] = 0;
    rayDirection[2] = 0;
    rayDirection[0] = swv::checkFloat(direction[0]);
    rayDirection[1] = swv::checkFloat(direction[1]);
    rayDirection[2] = swv::checkFloat(direction[2]);
    ray = NULL;
    if (ri != NULL)
      ray = static_cast<RayIntersection *>((RootInterface *)ri->pNative);
    *pHit = (uint8)group->pickRay(scope, (const Vec3 *)rayOrigin, rayDirection, ray);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x010305B8  (file offset 0x305B8)  swvGroup_RemoveChild ======================================== */
/* JSR-184 1.1, Group.removeChild: ISwerveObject slot 46 (+0xb8) of Group and World (kh_types.h
   SwerveGroupVtbl.RemoveChild): in an error frame, swvGroup_RemoveChildValue(the native group, the child's
   native object; NULL for a NULL child or one without a native object). Returns 0, or on an error its
   result code (swv_ErrorToResult). Evidence: 0x010305b8 - 0x01030620 (`mov r4, #0` the result, `ldr r0,
   [r6, #4]` / `subne r0, r0, #4`, `movs r1, r5` / `ldrne r1, [r5, #4]` / `subne r1, r1, #4`, `bl
   0x0101a104`, `bl 0x0103976c` / `mov r4, r0`). Verified against the binary under emulation (see
   swvGroup_RemoveChildValue). */
int32 api::Group_RemoveChild(ISwerveObject *po, ISwerveObject *pChild)
{
  int32 result = 0;
  int32 error;
  Group *group;
  Node *child;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    group = static_cast<Group *>((RootInterface *)po->pNative);
    child = (Node *)(pChild != NULL ? static_cast<Node *>((RootInterface *)pChild->pNative) : NULL);
    group->removeChild(child);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

}   /* namespace swv */
