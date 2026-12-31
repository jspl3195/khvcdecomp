/* picker.cpp - Picker */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01009A04  (file offset 0x09A04)  swvPick_NewRecord =========================================== */
/* GUESS: name. Makes the engine's shared pick result record (swvPick_Record keeps it): a RayIntersection
   (swv_types.h, RayIntersection; 0x4c bytes, swv_New_2, r1 0, which it does not read), its constructors
   inlined: the root table 0x0100203C and 0x01001E5C at +4, +8 cleared; then the Object3D's 0x01002248 and
   its +8; then the RayIntersection's 0x01002324 and its +8; its fields cleared, +0x30 and +0x48 1.0 (the
   two pairs at +0x18 / +0x20 in a loop). Returns the object (NULL when the allocation fails; Ghidra had
   made it void: r0 is not written after swv_New_2). The same code as swvRayIntersection_New. Evidence:
   0x01009a04 - 0x01009abc (`mov r0, #0x4c` / `bl 0x0102cbe0` / `beq`, the `add r1, pc, r1` / `stm r0, {r1,
   r2, lr}`, `str r1, [r0]` / `add r1, r1, #8` / `str r1, [r0, #4]` twice, the stores, the loop `str lr,
   [r2, #0x20]` / `str lr, [r2, #0x18]` / `cmp r1, #2` / `blt`). Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
RayIntersection *Picker::newRecord()
{
  RayIntersection *record = new RayIntersection;

  return (RayIntersection *)record;
}

/* ==== 0x0100F7E0  (file offset 0x0F7E0)  swvPick_Record ============================================== */
/* GUESS: name. The engine's shared pick result record, a RayIntersection kept in the engine globals
   (swv_EngineState, +0x30), made on first use (swvPick_NewRecord). The Group.pick forms fill it
   (swvGroup_PickRayValue, swvGroup_PickCameraValue: +0xc the intersected node, +0x14 the distance) and
   copy it to the caller's RayIntersection on a hit (swvRayIntersection_Assign). Evidence: 0x0100f7e0 -
   0x0100f80c (`bl 0x0102ecec` / `ldr r0, [r0, #0x30]` / `bne`, `bl 0x01009a04` / `mov r4, r0` / `bl
   0x0102ecec` / `str r4, [r0, #0x30]`, `bl 0x0102ecec` / `ldr r0, [r0, #0x30]`). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same.
   */
RayIntersection *Picker::record()
{
  RayIntersection *record;

  if (swv::engineState()->pickRecord == NULL) {
    record = Picker::newRecord();
    swv::engineState()->pickRecord = record;
  }
  return swv::engineState()->pickRecord;
}

/* ==== 0x01015A40  (file offset 0x15A40)  swvPicker_SegmentHitsBox ==================================== */
/* GUESS: name. Whether the pick state's ray segment (its +0x18 start and +0x24 end; swv_types.h, the pick
   state) meets the axis-aligned box minimum .. maximum (swvMesh_Pick's vertex array bounds,
   swvVertexArray_ScaledMin / swvVertexArray_ScaledMax): 1 when the start is inside it (each axis
   swv_fcmp_b / swv_fcmp_c, x, y, z); else, for z, y, x in turn, when the direction (end - start,
   swv_Vec3Subtract) has |component| above the epsilon 0x377ba882, the distance to the face it enters by
   (the minimum's when the component is not negative, the maximum's when it is: (face - start) / component,
   swv_frsb / swv_frdiv) and, when not negative, the point there (swv_Vec3ScaleFloat, swv_Vec3Add): 1 when
   it is within the box on the other two axes (for z: y, x; for y: x, z; for x: y, z). There is no test
   against the segment's far end. 0 otherwise. picker (the caller's) is not read. Evidence: 0x01015a40 -
   0x01015ce0 (`add r4, r1, #0x18` / `add r1, r1, #0x24` / `bl 0x0102c760`, six `bl 0x0103f534` / `blo` and
   `bl 0x0103f59c` / `bhi` with the last `bls 0x01015cd0`, per axis `bic r0, r0, #0x80000000` / `bl
   0x0103f534` / `bls`, `bl 0x0103f59c` / `ldrhs r1, [r5, ...]` / `ldrlo r1, [r6, ...]`, `bl 0x0103f030` /
   `bl 0x0103f240`, `bl 0x0103f534` / `blo`, `bl 0x0102c820` / `bl 0x0102cc18`, `mov r0, #1` / `mov r0,
   #0`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same.
   */
int32 Picker::segmentHitsBox(PickState *state, const float *minimum, const float *maximum)
{
  static const uint8 axes[3][3] = {{2,1,0},{1,0,2},{0,1,2}};   /* the axis, then the two checked */
  const uint32 *start = (const uint32 * ) & state->segment;
  float epsilon = 1.5e-05f;
  float direction[3];
  float scaled[3];
  float point[3];
  float value;
  float distance;
  int32 hit = 1;
  int32 axis;
  int32 i;
  int32 k;

  swv::vec3Subtract((Vec3 *)direction, &state->segment.end, (const Vec3 *)start);
  for (i = 0; i < 3 && hit; i++)
    hit = (maximum[i] >= Math::floatFromBits(start[i])) && (minimum[i] <= Math::floatFromBits(start[i]));
  for (k = 0; k < 3 && !hit; k++) {
    axis = axes[k][0];
    value = Math::fabsf(direction[axis]);
    if ((value > epsilon)) {
      value = (direction[axis] < 0) ? maximum[axis] : minimum[axis];
      distance = ((value - Math::floatFromBits(start[axis])) / direction[axis]);
      if ((distance >= 0)) {
        swv::vec3ScaleFloat((Vec3 *)scaled, (const Vec3 *)direction, distance);
        swv::vec3Add((Vec3 *)point, (const Vec3 *)start, (const Vec3 *)scaled);
        hit = 1;
        for (i = 1; i < 3 && hit; i++) {
          axis = axes[k][i];
          hit = (maximum[axis] >= point[axis]) && (minimum[axis] <= point[axis]);
        }
      }
    }
  }
  return hit;
}

/* ==== 0x010166A4  (file offset 0x166A4)  swvPicker_PickNode ========================================== */
/* GUESS: name. Picks through node and its subtree (JSR-184 1.1, Group.pick; the pick state's ray segment
   in the node's space): nothing for NULL or a node not enabled for picking (+0x3d bit 1,
   Node.setPickingEnable); else by its type (the engine vtable +4 of its second table, +4: getType): a
   Mesh, MorphingMesh or SkinnedMesh (14, 15, 16) to swvMesh_Pick, and a SkinnedMesh's skeleton group
   (+0x38, when set) on through this function (a tail jump); a Sprite3D (18) to swvSprite3D_Pick (a tail
   jump); a Group or World (9, 22) each child in turn (+0x38, then each +0x34): the segment pushed
   (swvPicker_PushSegment), taken into the child's space by the inverse of its composite transform
   (swvTransformable_UpdateComposite, its +0x20's +0x2c, swv_Matrix4Copy, swv_Matrix4Invert; -1000
   ArithmeticException when singular, swv_Throw; swvPicker_TransformSegment), the child picked, the segment
   popped (swvPicker_PopSegment); any other type (a Camera, a Light) is not picked. Its callers are
   swvGroup_PickRayValue, swvGroup_PickCameraValue and itself. Ghidra had run the function on into
   swvSprite3D_Pick's code (0x01016800). Returns nothing. Evidence: 0x010166a4 - 0x010167f8 (`movs r6, r2`
   / `beq`, `ldrb r0, [r6, #0x3d]` / `tst r1, r0, lsr #1`, `add r0, r6, #4` / `ldr r2, [r1, #4]` / `blx
   r1`, the compares with 0xf, 5, 9, 0xc, 0xe, 0x10, 0x12 / `beq 0x01016800`, 0x16, `bl 0x01015ce8`, `cmp
   r7, #0x10` / `ldr r2, [r6, #0x38]` / `bne 0x010166a4`, the loop 0x01016788 - 0x010167f4 with `ldr r7`
   -1000, `bl 0x01018018`, `bl 0x010183b0`, `ldr r0, [r6, #0x20]` / `add r1, r0, #0x2c` / `bl 0x010296e8`,
   `bl 0x0101376c` / `bleq 0x0102f7e0`, `bl 0x010257a8`, `bl 0x010166a4`, `bl 0x01017120`, `ldr r6, [r6,
   #0x34]`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the
   same. */
void Picker::pickNode(PickState *state, Node *node)
{
  Matrix4 matrix;
  Node *child;
  int32 type;

  if (node == NULL || (node->nodeFlags >> 1 & 1) == 0)
    return;
  /* engine virtual call, slot +0x4 of the second table: the node's getType */
  type = node->getType();
  if (type == SWVT_MESH || type == SWVT_MORPHINGMESH || type == SWVT_SKINNEDMESH) {
    (static_cast<Mesh *>(node))->pick(state);
    if (type == SWVT_SKINNEDMESH && node->firstChild != NULL)
      Picker::pickNode(state, node->firstChild);
  }
  else if (type == SWVT_SPRITE3D)
    (static_cast<Sprite3D *>(node))->pick(state);
  else if (type == SWVT_GROUP || type == SWVT_WORLD)
    for (child = node->firstChild; child != NULL; child = child->nextSibling) {
      Picker::pushSegment(state);
      child->updateComposite();
      swv::matrix4Copy(&matrix, &child->components->composite);
      if (swv::matrix4Invert(&matrix) == 0)
        swv::throwError(SWVE_ARITHMETIC);
      Picker::transformSegment(state, &matrix);
      Picker::pickNode(state, child);
      Picker::popSegment(state);
    }
}

/* ==== 0x01017120  (file offset 0x17120)  swvPicker_PopSegment ======================================== */
/* GUESS: name. Pops the pick state's segment stack (swv_types.h: the pick state; +8 its stack of ray
   segments, 24 bytes each, engine vtable 0x010025E8: items +0xc, count +0x10, capacity +0x14; +0x18 /
   +0x24 the current segment's two points, the ray's near and far ends) back into its current segment: the
   last element copied to +0x18 (swv_Vec3PairCopy), then the count, read again, less one through
   swvArray_SetCount (a tail jump; Ghidra had pasted its body here). picker (the group's +0x88) is not
   read. It undoes swvPicker_PushSegment. Returns nothing. Evidence: 0x01017120 - 0x01017158 (`ldr r1, [r1,
   #0x10]` / `sub r1, r1, #1` / `add r1, r2, r1, lsl #3` after `add r1, r1, r1, lsl #1`, `add r0, r0,
   #0x18` / `bl 0x01027ae4`, `ldr r0, [r4, #0xc]` / `sub r1, r0, #1` / `add r0, r4, #4` / `b 0x01023184`).
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void Picker::popSegment(PickState *state)
{
  swv::vec3PairCopy(&state->segment.origin, (const Vec3 *)(state->segments.segments.items + (state->segments.segments.count - 1) * 0x18));
  ((Array *)(&state->segments.segments))->setCount(state->segments.segments.count - 1);
}

/* ==== 0x01018018  (file offset 0x18018)  swvPicker_PushSegment ======================================= */
/* GUESS: name. Pushes the pick state's current ray segment (its +0x18, two points) onto its segment stack
   (swv_types.h: the pick state; +8 its stack of ray segments, 24 bytes each, engine vtable 0x010025E8:
   items +0xc, count +0x10, capacity +0x14; +0x18 / +0x24 the current segment's two points, the ray's near
   and far ends), growing the stack first when full (swv_GrowCapacity, then the engine vtable +0x4 with the
   new capacity and the count), and returns the new element (swv_Vec3PairCopy's, a tail jump). picker (the
   group's +0x88) is not read. swvPicker_PopSegment undoes it. Callers: swvGroup_PickCameraValue,
   swvMesh_Pick and swvPicker_PickNode, around a change of the ray's space. Evidence: 0x01018018 -
   0x01018078 (`add r4, r1, #8` / `add r5, r1, #0x18`, `cmp r0, r1` / `bne`, `bl 0x0102df78`, `ldr r2, [r0,
   #4]` / `blx r3`, `add r0, r0, r0, lsl #1` / `add r0, r1, r0, lsl #3`, `b 0x01027ae4`). Verified against
   the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
uint32 *Picker::pushSegment(PickState *state)
{
  RaySegmentArray *segments = &state->segments.segments;
  int32 capacity;
  int32 count;

  if (segments->count == segments->capacity) {
    capacity = swv::growCapacity(segments->count + 1, segments->capacity);
    /* engine virtual call, slot +0x4: the segment stack's growth to capacity */
    segments->reserve(capacity, segments->count);
  }
  count = (segments->count)++;
  return (uint32 *)swv::vec3PairCopy((Vec3 *)(segments->items + count * 0x18), &state->segment.origin);
}

/* ==== 0x010257A8  (file offset 0x257A8)  swvPicker_TransformSegment ================================== */
/* GUESS: name. Takes the pick state's current ray segment (swv_types.h: the pick state; +8 its stack of
   ray segments, 24 bytes each, engine vtable 0x010025E8: items +0xc, count +0x10, capacity +0x14; +0x18 /
   +0x24 the current segment's two points, the ray's near and far ends) into another space: each of its two
   points by the float matrix (swv_Matrix4TransformPoint into a local, then swv_Vec3Copy back). picker (the
   group's +0x88) is not read. Callers: swvGroup_PickCameraValue (camera to group), swvMesh_Pick (into a
   mesh's vertex space) and swvPicker_PickNode (into each child's). Returns nothing (r0 picker, as pushed).
   Ghidra had dropped the second call's point. Evidence: 0x010257a8 - 0x010257f8 (`push {r0, r1, r2, r3,
   r4, r5, r6, lr}` the local at sp + 4, `add r0, r1, #0x18`, `bl 0x0102c8bc` / `bl 0x010279d0`, `add r2,
   r4, #0x24`, `bl 0x0102c8bc` / `bl 0x010279d0`). Verified against the binary under emulation (unicorn,
   callees stubbed): 3,000 cases, the same. */
void Picker::transformSegment(PickState *state, const Matrix4 *matrix)
{
  float point[3];

  swv::matrix4TransformPoint((Vec3 *)point, matrix, &state->segment.origin);
  swv::vec3Copy(&state->segment.origin, (const Vec3 *)point);
  swv::matrix4TransformPoint((Vec3 *)point, matrix, &state->segment.end);
  swv::vec3Copy(&state->segment.end, (const Vec3 *)point);
}

}   /* namespace swv */
