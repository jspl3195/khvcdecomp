/* object3d.cpp - Object3D */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01002A58  (file offset 0x02A58)  swvObject3D_AddAnimationTrackValue ========================== */
/* JSR-184 1.1, Object3D.addAnimationTrack, on the native object object with the track track: error -1301
   (IllegalArgumentException; swv_Throw, which does not return) for a NULL track (the spec's
   NullPointerException, -1302, is raised before, by the ISwerveObject slot 7,
   swvObject3D_AddAnimationTrack; a NULL reaches here only from the engine's own callers) or when the
   object cannot animate its property (track +0x24; the object's IsAnimatable, engine vtable +0x20); the
   track list at +0x10 made on first use (0x20 bytes, two engine dynamic arrays: the tracks, and at +0x10
   how many tracks each property has, the properties in the list's order; each array initialised by
   swvArray_Construct, then given its static engine vtable, 0x010025AC and 0x01001EE8); then the track
   inserted into the list by swvObject3D_InsertAnimationTrack (0x01002B00, a tail jump Ghidra had merged
   into this function). No result (r0 is left as the insert leaves it). Ghidra had read r2 / r3 as two more
   parameters (r3 is only pushed to keep the stack aligned). Evidence: 0x01002a58 - 0x01002af0 (`movs r6,
   r1` / `bleq`, `ldr r1, [r6, #0x24]` / `blx r2` / `cmp r0, #0x0` / `bleq`, `ldr r0, [r4, #0x10]` / `bne`,
   `mov r0, #0x20` / `bl 0x0102cc00`, `bl 0x01027cb4` twice with r5 and r5 + 0x10, `add r0, pc, r0` / `str
   r0`, `str r5, [r4, #0x10]`, `mov r1, r6` / `ldr r0, [r4, #0x10]` / `b 0x01002b00`). */
void Object3D::addAnimationTrack(AnimationTrack *track)
{
  AnimationTrackList *tracks;

  if (track == NULL)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  /* engine virtual call, slot +0x20: the this's IsAnimatable(the track's property, +0x24):
     swvObject3D_IsAnimatable or its class's own (swvMaterial_IsAnimatable .. swvSprite3D_IsAnimatable) */
  if (this->isAnimatable(track->targetProperty) == 0)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  if (animationTracks == NULL) {
    tracks = new AnimationTrackList;
    animationTracks = tracks;
  }
  animationTracks->insertAnimationTrack(track);
}

/* ==== 0x01003A1C  (file offset 0x03A1C)  swvObject3D_AnimateReferences =============================== */
/* A routine Ghidra has no function for, and which swv21brew.c lacked until now
   (CreateHandWrittenFunctions.java makes it), slot +0x14 of most classes' engine vtables (every class but
   Group, World, the renderer and the M3G reader). GUESS: name. The second half of an animate
   (swvObject3D_AnimateValue, JSR-184 1.1 Object3D.animate, tail-calls it), animating every object the
   object references (the spec: the objects reachable from it) at worldTime in the same pass, each through
   swvObject3D_AnimateValue, and returning the smallest validity, validity itself to start with. The
   references come from the object's vtable +0x18 (reference(index), from 0; see swvObject3D_Reference): a
   reference that is -2 is followed by an engine pointer array (+4 the items, +8 the count) whose non-NULL
   items are each animated, -1 ends the walk, 0 is skipped (the walk swvObject3D_References makes too).
   Evidence: 0x01003a1c - 0x01003afc (`ldr r3, [r2, #0x18]` / `mov r1, #0` / `blx r2`, `cmn r0, #2` /
   `bne`, `mov r1, r7` / `add r7, r7, #1` / `blx r2` at 0x01003a6c and 0x01003aec, `ldr r0, [r6, #8]` /
   `cmp r0, r4` / `bgt`, `bl 0x01003c38` / `cmp r0, r5` / `movlt r5, r0`, `cmn r0, #1` / `bne`, `mov r0,
   r5`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same.
   */
int32 Object3D::animateReferences(int32 worldTime, int32 validity, int32 pass)
{
  uint8 *list;
  Object3D *item;
  int32 reference;
  int32 next = 1;
  int32 result;
  int32 i;

  for (reference = this->reference(0); reference != -1;
       reference = this->reference(next++)) {
    if (reference == -2) {
      list = (uint8 *)this->reference(next++);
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

/* ==== 0x01003C38  (file offset 0x03C38)  swvObject3D_AnimateValue ==================================== */
/* JSR-184 1.1, Object3D.animate(time), native, on the object object at the world time worldTime: once per
   animate pass (pass, a pass number, not a time: when -1 a new one, the global counter at
   swv_EngineState() + 0x18 plus 1, 0 instead of -1; the object's +0x18 the last pass it took part in, so
   an object reached twice is animated once and then returns 0x7fffffff at once), for each property of its
   track list (+0x10: +4 the tracks, grouped by property, +0x14 / +0x18 each group's track count and the
   group count; see swvObject3D_InsertAnimationTrack) a 4-word buffer (for MORPH_WEIGHTS 0x10a the mesh's
   own weights and their count, swvMorphingMesh_Weights) cleared (thunk_swv_memset) before the first track
   that applies: one whose controller (track +0x20) has a weight above 0 (+0x30; the spec: weight 0
   disables it) and is active at the time (swvAnimationController_IsActive). Each such track is sampled
   into the buffer (swvAnimationTrack_Sample, the AnimationTrack's sample: the spec's sum of weight *
   value) and the smallest validity kept; for CROP (0x103) with 2 components (X, Y) the current size is
   weighted in first (a Sprite3D's, class 0x12, +0x8c / +0x88; else swv_RoundToInt32Clamped of +0x34 /
   +0x38, GUESS: rounded to an int and clamped to 0 .. 0x7fffffff) and 4 components set; for SCALE (0x10e)
   with 1 component the X change is added to Y and Z (uniform), 3 set. Then the property set through the
   object's vtable +0x1c (this, the property, the component count, the buffer). Returns its vtable +0x14 (a
   tail call; the class's references animated, swvGroup_AnimateReferences for a Group) given the time, the
   smallest validity (0x7fffffff, the spec's recommended maximum, when nothing is active) and the pass. The
   properties: SwerveAnimTarget, swv_types.h. The flag results of swv_fcmp_b / swv_fcmp_a written with
   common.h's FLOAT_GT / FLOAT_EQ. Ghidra had read the saved r0 - r2 as a 64-bit local and pasted stale
   flags into the weight tests. Evidence: 0x01003c38 - 0x01004008 (`cmn r1, #1` / `bl 0x0102ecec` twice,
   `cmn r1, #1` / `moveq r1, #0`; `ldr r0, [r7, #0x18]` / `cmp r0, r1` / `beq` the early return; `ldr r0,
   [r7, #0x10]` re-read at each group and each track; `subs ip, ip, #0xa` / `bleq 0x01011900`; `movs r4,
   r0` / `ldrne r4, [r0, #0x30]`, `bl 0x0103f534` / `bls`, `bl 0x01013a80`; `ldreq r0, [sp, #0x10]` /
   `lsleq r2, r0, #2` / `bleq 0x01039df0`; the CROP `blx r1` on object + 4 / `cmp r0, #0x12`, `bl
   0x01038644` twice, `bl 0x0103f428` / `bne`; `bl 0x01010de0` with `str r4, [sp]` the weight; `cmp r4, r0`
   / `strlt`; `blx ip` the +0x1c; `ldr r2, [r1, #0x14]` / `bx ip` the tail call). */
int32 Object3D::animate(int32 worldTime, int32 pass)
{
  float values[4];
  float *buffer;
  RootInterface *node = static_cast<RootInterface *>(this);
  uint8 *tracks;
  AnimationTrack *track;
  const AnimationController *controller;
  int32 count;
  int32 validity = 0x7fffffff;
  int32 trackValidity;
  int32 group;
  int32 index = 0;
  int32 size;
  int32 j;
  int32 property;
  int32 components;
  int32 started;
  int32 cropWidth;
  int32 cropHeight;
  int32 result;
  float weight;
  float previous;
  float difference;

  if (pass == -1) {
    pass = swv::engineState()->animationPass + 1;
    if (pass == -1)
      pass = 0;
    swv::engineState()->animationPass = pass;
  }
  if (field_18 == pass)
    return validity;
  field_18 = pass;
  if (animationTracks != NULL)
    for (group = 0; tracks = (uint8 *)animationTracks, group < *(int32 *)(tracks + 0x18); group++) {
      size = (*(int32 **)(tracks + 0x14))[group];
      property = *(int32 *)((*(uint8 ***)(tracks + 4))[index] + 0x24);
      count = 4;
      buffer = values;
      if (property == 0x10a)   /* SWV_ANIM_MORPH_WEIGHTS: the mesh's own weights */
        static_cast<MorphingMesh *>(this)->weights(&count, (uint32 **)(&buffer));
      components = 0;
      started = 0;
      for (j = 0; j < size; j++, index++) {
        track = (((AnimationTrack * *)animationTracks->items))[index];
        controller = track->controller;
        weight = controller != NULL ? controller->weight : 0;
        if ((weight > 0) && controller != NULL &&
            controller->isActive(worldTime) != 0) {
          components = track->keyframeSequence->componentCount;
          if (!started)
            memset(buffer, 0, (uint32)count << 2);
          started = 1;
          if (property == 0x103) {   /* SWV_ANIM_CROP */
            if (components == 2) {
              /* engine virtual call, slot +0x4: the class (GUESS), 0x12 a Sprite3D */
              if (node->getType() == SWVT_SPRITE3D) {
                cropHeight = (int32)static_cast<Sprite3D *>(this)->cropHeight;
                cropWidth = (int32)static_cast<Sprite3D *>(this)->cropWidth;
              }
              else {
                cropWidth = swv::roundToInt32Clamped(static_cast<Background *>(this)->field_34, 0, 0x7fffffff);
                cropHeight = swv::roundToInt32Clamped(static_cast<Background *>(this)->field_38, 0, 0x7fffffff);
              }
              if ((weight == 1.0f)) {
                buffer[2] = ((float)cropWidth + buffer[2]);
                buffer[3] = ((float)cropHeight + buffer[3]);
              }
              else {
                buffer[2] = (((float)cropWidth * weight) + buffer[2]);
                buffer[3] = (((float)cropHeight * weight) + buffer[3]);
              }
            }
            trackValidity = track->sample(worldTime, count, buffer, weight);
            components = 4;
          }
          else if (property == 0x10a) {
            trackValidity = track->sample(worldTime, count, buffer, weight);
            components = count;
          }
          else if (property == 0x10e) {   /* SWV_ANIM_SCALE */
            if (components == 1) {
              previous = buffer[0];
              trackValidity = track->sample(worldTime, count, buffer, weight);
              difference = (buffer[0] - previous);
              buffer[1] = (buffer[1] + difference);
              buffer[2] = (buffer[2] + difference);
            }
            else
              trackValidity = track->sample(worldTime, count, buffer, weight);
            components = 3;
          }
          else
            trackValidity = track->sample(worldTime, count, buffer, weight);
          if (trackValidity < validity)
            validity = trackValidity;
        }
      }
      if (started) {
        /* engine virtual call, slot +0x1c: the property set (this, the property, the component count, the
           values): by the this's class, from the static engine vtables: SetAnimatedValue (swv_types.h
           lists each class's); the renderer's (0x01002398) swvRenderer_BindLights, the M3G reader's
           (0x01002410) swvM3GReader_InitObjectTable */
        this->setAnimated(property, components, buffer);
      }
    }
  /* engine virtual call, slot +0x14 (a tail call): by the this's class, from the static engine vtables:
     swvObject3D_AnimateReferences in most classes, Group's swvGroup_AnimateReferences, World's
     swvWorld_AnimateReferences; the renderer's (0x01002398) swvRenderer_ClearBackground, the M3G reader's
     (0x01002410) swvM3GReader_State */
  result = this->animateReferences(worldTime, validity, pass);
  return result;
}

/* ==== 0x01006518  (file offset 0x06518)  swvObject3D_CopyFrom ======================================== */
/* GUESS: name. Makes an Object3D a copy of source (JSR-184 1.1, Object3D.duplicate, the Object3D part):
   the user ID (+0xc) copied; the animation track list (+0x10) destroyed (swvAnimationTrackList_Destroy,
   deleting) and cleared, then each of source's tracks added again (swvObject3D_AnimationTrackCount /
   swvObject3D_AnimationTrack / swvObject3D_AddAnimationTrackValue; the tracks are shared, as the spec's
   duplicate has them); the user parameters cleared (swvObject3D_ClearUserParametersValue) and, when source
   has any (+0x14, its count +8), a new engine array of 0xc-byte entries made as swvM3G_ReadObject3D makes
   it (swv_New_2(0x10), swvArray_Construct, vtable 0x01002628, swvArray_SetCount), each entry given
   source's parameter ID (+0), length (+8) and a copy of its bytes (+4: swv_NewArray and thunk_swv_memcpy;
   NULL for a length of 0 or less). Returns object. Called first by every class's copy
   (swvTransformable_CopyFrom and the others; Ghidra had dropped the arguments at four of them, and given
   this function two phantom parameters). Evidence: 0x01006518 - 0x01006648 (`ldr r0, [r1, #0xc]` / `str
   r0, [r4, #0xc]`, `movne r1, #1` / `blne 0x0102c4d0`, `str fp, [r4, #0x10]`, `bl 0x0100f170`, the loop
   with `bl 0x0100f184` / `bl 0x01002a58`, `bl 0x0101a230`, `ldrne sl, [r0, #8]` / `cmpne sl, #0`, `bl
   0x0102cbe0` / `bl 0x01027cb4` / the vtable store, `bl 0x01023184`, the `blo` loop: `ldr r0, [sb]` / `str
   r0, [r5]`, `strle fp, [r5, #4]`, `bl 0x0102cb54` / `bl 0x01039dec`, `str r6, [r5, #8]`; `mov r0, r4`).
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
Object3D *Object3D::copyFrom(Object3D *source)
{
  UserParameterArray *parameters;
  uint8 *entry;
  const uint8 *from;
  uint32 count = 0;
  uint32 i;
  int32 tracks;
  int32 length;
  int32 j;

  userId = source->userId;
  if (animationTracks != NULL)
    delete animationTracks;
  animationTracks = NULL;
  if (source->animationTracks != NULL) {
    tracks = source->animationTrackCount();
    for (j = 0; j < tracks; j++)
      addAnimationTrack(source->animationTrack(j));
  }
  clearUserParameters();
  if (source->userParameters != NULL)
    count = source->userParameters->count;
  if (count != 0) {
    parameters = new UserParameterArray;
    userParameters = parameters;
    parameters->setCount((int32)count);
    for (i = 0; i < count; i++) {
      entry = userParameters->items + i * 0xc;
      from = source->userParameters->items + i * 0xc;
      *(uint32 *)entry = *(const uint32 *)from;
      length = *(const int32 *)(from + 8);
      if (length > 0) {
        *(uint8 **)(entry + 4) = (uint8 *)operator new(length);
        memcpy(*(uint8 **)(entry + 4), *(uint8 **)(from + 4), length);
      }
      else
        *(uint8 **)(entry + 4) = NULL;
      *(int32 *)(entry + 8) = length;
    }
  }
  return this;
}

/* ==== 0x01007064  (file offset 0x07064)  swvObject3D_Clone =========================================== */
/* GUESS: name. The plain Object3D's duplicate (JSR-184 1.1, Object3D.duplicate), slot +0x10 of the engine
   vtables 0x01001E2C, 0x01002040, 0x0100226C and 0x010026F8 (classes that copy only the Object3D part): a
   new bare Object3D (swv_New_2(0x1c), swvObject3D_Construct), held on the cleanup stack while
   swvObject3D_CopyFrom fills it, then taken off and returned. Ghidra had given it three phantom
   parameters. Evidence: 0x01007064 - 0x010070c0 (`mov r0, #0x1c` / `bl 0x0102cbe0`, `blne 0x01027c34`, `bl
   0x0100f8e8` / `bl 0x0101807c`, `bl 0x01006518`, `bl 0x0100f8e8` / `bl 0x0101715c`, `mov r0, r4`).
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
Object3D *Object3D::clone()
{
  Object3D *copy = (Object3D *)(operator new(0x1c));

  if (copy != NULL)
    new (copy) Object3D();
  if (copy != NULL)
    swv::cleanupStack()->push(copy);
  copy->copyFrom(this);
  if (copy != NULL)
    swv::cleanupStack()->pop(copy);
  return copy;
}

/* ==== 0x0100EEF0  (file offset 0x0EEF0)  swvObject3D_FindValue ======================================= */
/* JSR-184 1.1, Object3D.find, native: the object itself when its user id (+0x0c) is userId, else the
   first found, depth first, among the objects it refers to: its own reference(index) method (engine vtable
   +0x18, as swvObject3D_References walks it) called with index 0, 1, 2, ... until it returns -1 or one is
   found; a -2 says the next index is a list (+4 the items, +8 the count), whose non-NULL items are
   searched in turn; 0 is skipped. NULL when none has the id. One more reference(index) call follows the
   find, as the code does. Callers: swvObject3D_Find (slot 10) and itself. Evidence: 0x0100eef0 -
   0x0100efe0 (`ldr r0, [r0, #0xc]` / `cmp r0, r1` / `moveq r0, r8`, the `blx` through +0x18 with r1 = r6
   / `add r6, r6, #1`, `cmn r0, #2`, the list's +8 / +4 and `cmp r5, #0` / `cmp r4, r10` / `blt`, `cmp r5,
   #0` / `cmn r0, #1` after the next call). */
Object3D *Object3D::find(int32 userId)
{
  Object3D *found = NULL;
  int32 index = 1;
  int32 entry;

  if (this->userId == userId)
    found = this;
  else {
    /* engine virtual call, slot +0x18: the this's reference(index) */
    entry = this->reference(0);
    while (found == NULL && entry != -1) {
      if (entry == -2) {
        const uint8 *list;
        uint8 *const *items;
        int32 count;
        int32 i;

        /* engine virtual call, slot +0x18: the list at the next index */
        list = (const uint8 *)this->reference(index);
        index++;
        count = *(const int32 *)(list + 8);
        items = *(uint8 *const *const *)(list + 4);
        for (i = 0; found == NULL && i < count; i++) {
          if (items[i] != NULL)
            found = ((Object3D *)items[i])->find(userId);
        }
      }
      else if (entry != 0)
        found = ((Object3D *)entry)->find(userId);
      /* engine virtual call, slot +0x18: the this's reference(index) */
      entry = this->reference(index);
      index++;
    }
  }
  return found;
}

/* ==== 0x0100F170  (file offset 0x0F170)  swvObject3D_AnimationTrackCount ============================= */
/* JSR-184 1.1, Object3D.getAnimationTrackCount, native: its track list (+0x10, a growable array: +4 the
   items, +8 the count) has count tracks, or there are none while the list is NULL. Evidence: 0x0100f170 -
   0x0100f180 (`ldr r0, [r0, #0x10]`, `cmp r0, #0`, `ldrne r0, [r0, #8]`, `moveq r0, #0`). Used by
   swvObject3D_GetAnimationTrackCount (the ISwerveObject slot 5, kh_types.h SwerveObject3DVtbl),
   swvObject3D_AnimationTrack and swvObject3D_CopyFrom. */
int32 Object3D::animationTrackCount() const
{
  const AnimationTrackList *tracks = animationTracks;
  int32 count;

  if (tracks != NULL)
    count = tracks->count;
  else
    count = 0;
  return count;
}

/* ==== 0x0100F184  (file offset 0x0F184)  swvObject3D_AnimationTrack ================================== */
/* JSR-184 1.1, Object3D.getAnimationTrack, native: error -1101 (IndexOutOfBoundsException; swv_Throw,
   which does not return) unless 0 <= index < swvObject3D_AnimationTrackCount, then the track list's
   (+0x10) item index (its +4, a word each). Evidence: 0x0100f184 - 0x0100f1c0 (`cmp r1, #0` / `blt` to the
   error, the count, `cmp r0, r4` / `bgt` past it, `ldr` +0x10 / +4 / `add r0, r0, r4, lsl #2`). Used by
   swvObject3D_GetAnimationTrack (slot 6) and swvObject3D_CopyFrom. */
AnimationTrack *Object3D::animationTrack(int32 index) const
{
  if (index < 0 || animationTrackCount() <= index)
    swv::throwError(SWVE_INDEX_OUT_OF_BOUNDS);
  return (((AnimationTrack * *)animationTracks->items))[index];
}

/* ==== 0x010103D4  (file offset 0x103D4)  swvObject3D_References ====================================== */
/* JSR-184 1.1, Object3D.getReferences, native: its own method at engine vtable +0x18, reference(index), is
   called with index 0, 1, 2, ... until it returns -1. A -2 says the next index is a list (a growable
   array: +4 the items, +8 the count): when out is NULL its non-NULL items are all counted; else only its
   first max - found items are looked at, the non-NULL ones stored and counted, the rest neither. Any other
   non-zero value is one object, counted always and stored while out is not NULL and found < max; 0 is
   skipped (the spec: null references are never returned). Each is stored as object + 4, the pointer
   swv_WrapObject takes; the count is returned, which can be more than max (single references past max),
   but with out given it leaves out a list's references past max. Evidence: 0x010103d4 - 0x010104ec (`cmn
   r0, #1` / `bne` the loop, `cmn r0, #2`, the list's +8 and +4, `sub r2, r8, r4` / `movgt r2, r1` the
   list's limit, `cmp r5, #0` / `cmpne r4, r8` / `bge`). Only swvObject3D_GetReferences (slot 11) calls it.
   */
int32 Object3D::references(int32 max, uint8 **out)
{
  int32 found = 0;
  int32 index = 1;
  int32 entry;

  /* engine virtual call, slot +0x18: the this's reference(index) */
  entry = this->reference(0);
  while (entry != -1) {
    if (entry == -2) {
      const uint8 *list;
      uint8 *const *items;
      int32 count;
      int32 limit;
      int32 i;

      /* engine virtual call, slot +0x18: the list at the next index */
      list = (const uint8 *)this->reference(index);
      index++;
      count = *(const int32 *)(list + 8);
      items = *(uint8 *const *const *)(list + 4);
      limit = max - found;
      if (limit > count)
        limit = count;
      if (out != NULL) {
        for (i = 0; i < limit; i++) {
          if (items[i] != NULL) {
            *out++ = items[i] + 4;
            found++;
          }
        }
      }
      else {
        for (i = 0; i < count; i++) {
          if (items[i] != NULL)
            found++;
        }
      }
    }
    else if (entry != 0) {
      if (out != NULL && found < max)
        *out++ = (uint8 *)entry + 4;
      found++;
    }
    /* engine virtual call, slot +0x18: the this's reference(index) */
    entry = this->reference(index);
    index++;
  }
  return found;
}

/* ==== 0x01010CF4  (file offset 0x10CF4)  swvObject3D_GetUserParameterAtValue ========================= */
/* GUESS: name. Of an object's the user parameters (+0x14: NULL, or an engine array of 12-byte entries,
   +4 the items, +8 the count; an entry is parameterID +0, the bytes +4, their length +8; M3G file
   format section 11.19, filled by swvM3G_ReadObject3D), the index-th entry: -1 when there is no list or
   index is not below the count; otherwise its bytes copied to buffer when buffer is not NULL and the
   length is above 0 (thunk_swv_memcpy, the whole length: size is not read), and its length returned.
   Called by swvObject3D_GetUserParameterAt (slot 16). Evidence: 0x01010cf4 - 0x01010d3c (`ldr r2, [r2,
   #0x14]` / `cmp r2, #0` / `ldrne r3, [r2, #8]` / `cmpne r3, r1` / `mvnle r0, #0`, `add r1, r1, r1, lsl
   #1`, `cmp r0, #0` / `ldrne r2, [r4, #8]` / `cmpne r2, #0` / `blgt 0x01039dec`, `ldr r0, [r4, #8]`). */
int32 Object3D::getUserParameterAt(int32 index, int32 size, uint8 *buffer) const
{
  const UserParameterArray *list = userParameters;
  const uint8 *entry;

  if (list == NULL || list->count <= index)
    return -1;
  entry = list->items + index * 12;
  if (buffer != NULL && *(const int32 *)(entry + 8) > 0)
    memcpy(buffer, *(void **)(entry + 4), *(const uint32 *)(entry + 8));
  return *(const int32 *)(entry + 8);
}

/* ==== 0x01010D40  (file offset 0x10D40)  swvObject3D_GetUserParameterValue =========================== */
/* GUESS: name. Of an object's the user parameters (+0x14: NULL, or an engine array of 12-byte entries,
   +4 the items, +8 the count; an entry is parameterID +0, the bytes +4, their length +8; M3G file
   format section 11.19, filled by swvM3G_ReadObject3D), the entry whose parameterID is id: its bytes
   copied to buffer when buffer is not NULL and the length is above 0 (thunk_swv_memcpy, the whole
   length: size is not read) and its length returned; -1 when there is none. Called by
   swvObject3D_GetUserParameter (slot 12). Evidence: 0x01010d40 - 0x01010da8 (`ldr r3, [r2, #0x14]` /
   `beq`, the loop `ldr ip, [r4]` / `cmp ip, r1`, `cmp r0, #0` / `ldrne r2, [r4, #8]` / `cmpne r2, #0` /
   `blgt 0x01039dec`, `mvn r0, #0`). */
int32 Object3D::getUserParameter(int32 id, int32 size, uint8 *buffer) const
{
  const UserParameterArray *list = userParameters;
  const uint8 *entry;
  int32 i;

  if (list != NULL) {
    for (i = 0; i < list->count; i++) {
      entry = list->items + i * 12;
      if (*(const int32 *)entry == id) {
        if (buffer != NULL && *(const int32 *)(entry + 8) > 0)
          memcpy(buffer, *(void **)(entry + 4), *(const uint32 *)(entry + 8));
        return *(const int32 *)(entry + 8);
      }
    }
  }
  return -1;
}

/* ==== 0x01011BFC  (file offset 0x11BFC)  swvObject3D_Reference ======================================= */
/* GUESS: name. An Object3D's own reference(index), the base of every class's engine vtable +0x18
   (swvObject3D_References walks it): the animation track index (the list at +0x10: +4 the items, +8 the
   count), or -1 (past the last) when it has no list or not that many; a negative index is not checked. The
   subclasses' methods (swvTexture2D_Reference .. swvSprite3D_Reference) give their own references first
   and then call it with index less their count. Evidence: 0x01011bfc - 0x01011c1c (`ldr r0, [r0, #0x10]` /
   `cmp r0, #0`, `ldrne r2, [r0, #8]` / `cmpne r1, r2`, `ldrlt` +4 / `addlt` / `ldrlt`, `mvnge r0, #0`);
   Ghidra had read r2 as a third parameter. */
int32 Object3D::reference(int32 index) const
{
  const AnimationTrackList *tracks = animationTracks;
  int32 reference;

  if (tracks != NULL && index < tracks->count)
    reference = ((const int32 *)tracks->items)[index];
  else
    reference = -1;
  return reference;
}

/* ==== 0x01012324  (file offset 0x12324)  swvObject3D_IsAnimatable ==================================== */
/* GUESS: name. The Object3D base's IsAnimatable(property), its engine vtable +0x20
   (swvObject3D_AddAnimationTrackValue, JSR-184 1.1, Object3D.addAnimationTrack, raises -1301,
   IllegalArgumentException for an incompatible track, when it gives 0): no property of its own (the spec
   gives Object3D none), so 0; every class's own (swvMaterial_IsAnimatable .. swvSprite3D_IsAnimatable, and
   swvCamera_IsAnimatable and swvWorld_IsAnimatable; the masks in swv_types.h) ends here. Evidence:
   0x01012324 - 0x01012328 (`mov r0, #0` / `bx lr`). */
int32 Object3D::isAnimatable(int32 property) const
{
  return 0;
}

/* ==== 0x0101A010  (file offset 0x1A010)  swvObject3D_RemoveAnimationTrackValue ======================= */
/* JSR-184 1.1, Object3D.removeAnimationTrack, native: nothing without a track list (+0x10) or when the
   track is not in it (the spec: no effect). The list (swvObject3D_AddAnimationTrackValue's 0x20 bytes)
   holds two engine dynamic arrays: the tracks (+4 the items, +8 the count), kept grouped by property
   (track +0x24), and at +0x10 each group's track count (+0x14 the items, +0x18 the count). Walking the
   tracks, the group number goes up at each change of property; the track found is released
   (swv_NativeRelease, on track + 4), the count dropped and the tracks after it moved down one (the array's
   engine vtable +8, GUESS: a move of count items from source to destination); its group's count dropped,
   and a group left empty removed the same way from the second array. Only swvObject3D_RemoveAnimationTrack
   (slot 8) calls it. Evidence: 0x0101a010 - 0x0101a100 (`ldr r12, [r0, #8]` the count read once, `cmp r3,
   r2` / `movne r3, r2` / `addne r6, r6, #1`, `cmp r0, r1`, `add r0, r0, #4` / `bl` 0x01019f28, the `blx
   r12` given r0 the array, r1 the item after, r2 the item, r3 the count after; `subs r1, r1, #1` /
   `ldmiane`, the second array the same through `bx r12`, a tail call). */
void Object3D::removeAnimationTrack(const AnimationTrack *track)
{
  AnimationTrackList *tracks = animationTracks;
  AnimationTrack **items;
  uint8 *slot;
  int32 *groupCount;
  int32 count;
  int32 remaining;
  int32 property = 0xff;
  int32 group = -1;
  int32 i;

  if (tracks != NULL) {
    count = tracks->count;
    items = (AnimationTrack **)tracks->items;
    for (i = 0; i < count; i++) {
      if (*(const int32 *)(items[i] + 0x24) != property) {
        property = *(const int32 *)(items[i] + 0x24);
        group++;
      }
      if (items[i] == track)
        break;
    }
    if (i < count) {
      swv_NativeRelease(static_cast<RootInterface *>(items[i]));
      remaining = --tracks->count;
      if (i < remaining) {
        slot = tracks->items + i * 4;
        /* engine virtual call, slot +0x8: the track array's move */
        tracks->move(slot + 4, slot, remaining - i);
      }
      groupCount = ((int32 *)tracks->groupCounts.items) + group;
      if (--*groupCount == 0) {
        remaining = --tracks->groupCounts.count;
        if (group < remaining) {
          slot = tracks->groupCounts.items + group * 4;
          /* engine virtual call, slot +0x8: the group count array's move */
          (&tracks->groupCounts)->move(slot + 4, slot, remaining - group);
        }
      }
    }
  }
}

/* ==== 0x0101A230  (file offset 0x1A230)  swvObject3D_ClearUserParametersValue ======================== */
/* GUESS: name. Frees an object's the user parameters (+0x14: NULL, or an engine array of 12-byte entries,
   +4 the items, +8 the count; an entry is parameterID +0, the bytes +4, their length +8; M3G file format
   section 11.19, filled by swvM3G_ReadObject3D): each entry's bytes (helper_free's third entry,
   0x01029910, when not NULL), then the list itself (its engine vtable +0, deleting), and +0x14 cleared.
   Reached by a tail jump from swvObject3D_ClearUserParameters (slot 14); called by swvObject3D_Destroy and
   the duplicate's Object3D part swvObject3D_CopyFrom. Evidence: 0x0101a230 - 0x0101a2a0 (`ldr r0, [r0,
   #0x14]` / `beq`, the loop `ldr r0, [r0, #4]` / `ldr r0, [r0, #4]` / `blne 0x01029910`, `ldr r0, [r5,
   #0x14]` / `ldr r1, [r0, #8]` reloaded, `cmp r0, #0` / `blxne r2` with r1 1, `str r0, [r5, #0x14]` with
   0). */
void Object3D::clearUserParameters()
{
  UserParameterArray *list;
  void *bytes;
  int32 i;

  if (userParameters != NULL) {
    for (i = 0; list = userParameters, i < list->count; i++) {
      bytes = *(void **)(list->items + i * 12 + 4);
      if (bytes != NULL)
        operator delete(bytes);
    }
    if (list != NULL) {
      list = userParameters;
      /* engine virtual call, slot +0x0: the list's destructor, deleting (1) */
      delete list;
    }
    userParameters = NULL;
  }
}

/* ==== 0x0101DF64  (file offset 0x1DF64)  swvM3G_ReadObject3D ========================================= */
/* M3G file format section 11.19, Object3D (no ObjectType of its own): reads the part every record starts
   with into the native object: userID (+0xc, UInt32, swvM3G_ReadInt32), the animation tracks
   (ObjectIndex[] of AnimationTrack, type 2: a count, swvM3G_ReadCount with 4 bytes an element, each
   swvM3G_ReadObjectReference; added by swvObject3D_AddAnimationTrackValue), then the user parameters (a
   count, 8 bytes an element): when there are any, an engine array of 0xc-byte entries (swv_New_2(0x10),
   its base swvArray_Construct and vtable 0x01002628) at +0x14, sized by swvArray_SetCount, its byte
   pointers (+4 of each entry) cleared first; each entry then gets parameterID (+0, UInt32), the value's
   length (+8, a count of bytes) and, for a length above 0, the bytes themselves (swv_NewArray, at +4;
   swvM3G_ReadByte each). Called first by every record reader of a class, directly or through the
   Transformable / Node part; thunk_swvM3G_ReadObject3D (0x0101e530) branches here. Evidence: 0x0101df64 -
   0x0101e0a8 (the `bcc` loops on unsigned counts, the `ble` before swv_NewArray, the `bgt` loop on the
   bytes reloading +8; r1 = 0 for swv_New_2 and swv_NewArray, not read). */
void Object3D::read(M3GRecord *stream)
{
  uint32 count;
  uint32 i;
  int32 length;
  int32 j;
  UserParameterArray *parameters;
  uint8 *entry;

  userId = stream->readInt32();
  count = stream->readCount(4);
  for (i = 0; i < count; i++)
    addAnimationTrack(static_cast<AnimationTrack *>((stream->readObjectReference(2))));
  count = stream->readCount(8);
  if (count != 0) {
    parameters = new UserParameterArray;
    userParameters = parameters;
    parameters->setCount(count);
    for (i = 0; i < count; i++)
      *(uint8 **)(userParameters->items + i * 0xc + 4) = NULL;
    for (i = 0; i < count; i++) {
      entry = userParameters->items + i * 0xc;
      *(uint32 *)entry = stream->readInt32();
      length = stream->readCount(1);
      *(int32 *)(entry + 8) = length;
      if (length > 0) {
        *(uint8 **)(entry + 4) = (uint8 *)operator new(length);
        for (j = 0; j < *(int32 *)(entry + 8); j++)
          (*(uint8 **)(entry + 4))[j] = stream->readByte();
      }
    }
  }
}

/* ==== 0x010224FC  (file offset 0x224FC)  swvObject3D_SetAnimatedValue ================================ */
/* GUESS: name. Object3D's engine vtable +0x1c, SetAnimatedValue (object, property, components, values):
   sets an animated property (JSR-184 1.1, AnimationTrack's targets) from the values
   swvObject3D_AnimateValue blended. Object3D animates nothing (swvObject3D_IsAnimatable, its +0x20,
   gives none, so JSR-184 1.1, Object3D.addAnimationTrack refuses every property for it), so it does
   nothing. It is the +0x1c of the classes with no animatable property of their own (Image2D, DepthImage,
   Appearance, ProceduralImage, PolygonMode, VertexArray, AnimationTrack, CompositingMode,
   KeyframeSequence, TriangleStripArray, AnimationController), and each other class's +0x1c ends here
   for a property it does not take (swvMaterial_SetAnimatedValue calls it;
   swvBackground_SetAnimatedValue, swvFog_SetAnimatedValue and swvTransformable_SetAnimatedValue tail-jump
   to it). Evidence: 0x010224fc (`bx lr`); the word at +0x1c of those
   classes' tables (swv_types.h, the engine's static vtables) leads here. */
void Object3D::setAnimated(int32 property, int32 components, const float *values)
{
}

/* ==== 0x010239FC  (file offset 0x239FC)  swvObject3D_SetUserParameterValue =========================== */
/* GUESS: name. Sets, in an object's the user parameters (+0x14: NULL, or an engine array of 12-byte
   entries, +4 the items, +8 the count; an entry is parameterID +0, the bytes +4, their length +8; M3G file
   format section 11.19, filled by swvM3G_ReadObject3D), the parameter id: with no list yet a new one
   (swv_New_2(0x10) / swvArray_Construct, vtable 0x01002628, stored at +0x14) of one entry
   (swvArray_SetCount), the entry 0; otherwise the entry with that id, or a new last one (swvArray_SetCount
   to count + 1). The entry's bytes pointer is cleared (the old bytes are not freed), its id stored; then
   for a NULL data or a length not above 0 the length is 0, otherwise a copy of the bytes (swv_NewArray,
   thunk_swv_memcpy) and the length. Called by swvObject3D_SetUserParameter (slot 13). Evidence: 0x010239fc
   - 0x01023ae8 (`ldr r0, [r0, #0x14]` / `bne`, `mov r0, #0x10` / `bl swv_New_2` / `bl swvArray_Construct`
   / `str r0, [r5]`, `str r5, [r7, #0x14]` / `mov r1, #1`, the loop `cmp r2, r8` / `beq`, `add r1, r1, #1`
   / `bl 0x01023184`, `str r0, [r4, #4]` with 0 / `str r8, [r4]`, `cmp sb, #0` / `cmpne r6, #0` / `strle
   r0, [r4, #8]`, `bl 0x0102cb54` / `bl 0x01039dec` / `str r6, [r4, #8]`; Ghidra's goto removed). */
void Object3D::setUserParameter(int32 id, int32 length, const uint8 *data)
{
  UserParameterArray *list = userParameters;
  uint8 *entry;
  int32 count;
  int32 i = 0;

  if (list == NULL) {
    list = new UserParameterArray;
    userParameters = list;
    list->setCount(1);
  }
  else {
    count = list->count;
    while (i < count && *(int32 *)(list->items + i * 12) != id)
      i++;
    if (i >= count) {
      i = count;
      list->setCount(count + 1);
    }
  }
  entry = userParameters->items + i * 12;
  *(uint8 **)(entry + 4) = NULL;
  *(int32 *)entry = id;
  if (data == NULL || length <= 0)
    *(int32 *)(entry + 8) = 0;
  else {
    *(uint8 **)(entry + 4) = (uint8 *)operator new((uint32)length);
    memcpy(*(uint8 **)(entry + 4), data, (uint32)length);
    *(int32 *)(entry + 8) = length;
  }
}

/* ==== 0x01027C34  (file offset 0x27C34)  swvObject3D_Construct ======================================= */
/* GUESS: name. The Object3D constructor, the base of every native object (swv_types.h, Object3D): the root
   base tables first (0x0100203C at +0, 0x01001E5C at +4, the pair every constructor starts from), then the
   Object3D's own, 0x01001E2C (slot +0 swvObject3D_Destroy, +4 swvM3G_ReadObject3D) and 8 bytes on,
   0x01001E34 (+4 swvObject3D_GetType); then +0x8 0, the user id (+0xc) 0, the animation track list (+0x10)
   NULL, the user parameters (+0x14) NULL and +0x18 -1 (stored before +0x14, as the binary does). These are
   JSR-184 1.1, Object3D's instantiation defaults: "user ID : 0, user object : null, animation tracks :
   none"; +0x8 and +0x18 are the engine's own. A bare Object3D is 0x1c bytes (swvObject3D_Clone
   allocates that). Every class's constructor calls it first (swvImage2D_Construct,
   swvAppearance_Construct, swvIndexBuffer_Construct .. swvFog_Construct; Ghidra had dropped the argument
   at those 12), the allocators swvObject3D_Clone, swvMaterial_New (Material) and swvBackground_New
   after swv_New_2. r0 is left the object; none of the 15 call sites reads it, hence void. Evidence:
   0x01027c34 - 0x01027c74 (`stm r0, {r1, r2}` with the two root tables, `str r1, [r0]` / `add r1, r1, #8`
   / `stmib r0, {r1, r2}` with r2 0, `mvn r1, #0`, the stores at #0xc, #0x10, #0x18, #0x14, `bx lr`). */
Object3D::Object3D()
{
  refCount = 0;
  userId = 0;
  animationTracks = 0;
  field_18 = -1;
  userParameters = 0;
}

/* ==== 0x01029A54  (file offset 0x29A54)  swvObject3D_Destroy ========================================= */
/* GUESS: name. The Object3D destructor (slot +0 of its table 0x01001E2C; every class's destructor calls it
   last, with deleting 0): its two tables stored again, the user parameters (+0x14) freed
   (swvObject3D_ClearUserParametersValue: each entry's buffer, then the list's own destructor), the
   animation track list (+0x10) destroyed when set (swvAnimationTrackList_Destroy with 1: each track
   released, swv_NativeRelease, and the list freed), the root base tables 0x0100203C / 0x01001E5C stored
   back; when deleting is set the object is freed (helper_free's second entry, 0x0102990c; a tail jump).
   Two callers had phantom arguments in Ghidra's listing (swvMaterial_Destroy and
   swvAnimationController_Destroy: `mov r1, #0` / `mov r0, r4` only). Evidence: 0x01029a54 - 0x01029aac
   (`str r0, [r4]` / `add r0, r0, #8` / `str r0, [r4, #4]`, `mov r0, r4` / `bl 0x0101a230`, `ldr r0, [r4,
   #0x10]` / `cmp r0, #0` / `movne r1, #1` / `blne 0x0102c4d0`, `stm r4, {r0, r1}`, `cmp r5, #0` / `movne
   r0, r4` / `bne 0x0102990c`). */
Object3D::~Object3D()
{
  clearUserParameters();
  if (animationTracks != NULL)
    delete animationTracks;
}

/* ==== 0x01034D24  (file offset 0x34D24)  swvObject3D_AddAnimationTrack =============================== */
/* JSR-184 1.1, Object3D.addAnimationTrack: ISwerveObject slot 7 (+0x1c) of every class (kh_types.h
   SwerveObject3DVtbl.AddAnimationTrack): in an error frame, error -1302 (NullPointerException) when the
   track's native object (track->pNative, less 4 when not NULL; none for a NULL track) is NULL, then
   swvObject3D_AddAnimationTrackValue(the native object (po->pNative, less 4 when not NULL), that track
   object); returns 0, or on an error its result code (swv_ErrorToResult). Evidence: 0x01034d24 -
   0x01034da0 (`movs r0, r5` / `ldrne r0, [r5, #4]`, `movs r5, r0` / `subne r5, r0, #4`, `cmp r5, #0` /
   `bleq` the error, `bl` 0x01002a58 given r0 / r1 only: the two more parameters of its prototype are
   Ghidra's). */
int32 api::Object3D_AddAnimationTrack(ISwerveObject *po, ISwerveObject *track)
{
  int32 result = 0;
  int32 error;
  Object3D *object;
  AnimationTrack *trackObject;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    object = static_cast<Object3D *>((RootInterface *)po->pNative);
    trackObject = NULL;
    if (track != NULL)
      trackObject = static_cast<AnimationTrack *>((RootInterface *)track->pNative);
    if (trackObject == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    object->addAnimationTrack(trackObject);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01034DA8  (file offset 0x34DA8)  swvObject3D_Animate ========================================= */
/* JSR-184 1.1, Object3D.animate: ISwerveObject slot 9 (+0x24) of every class (kh_types.h
   SwerveObject3DVtbl.Animate): in an error frame, *pValidity = swvObject3D_AnimateValue(the native object
   (po->pNative, less 4 when not NULL), worldTime, -1), the validity interval the spec's animate returns
   (GUESS: -1 asks swvObject3D_AnimateValue for a new animation pass number, which it takes from
   swv_EngineState's +0x18); returns 0, or on an error its result code (swv_ErrorToResult). Evidence:
   0x01034da8 - 0x01034e10 (`mov r1, r5`, `mvn r2, #0`, `bl` 0x01003c38, `str r0, [r7]`). */
int32 api::Object3D_Animate(ISwerveObject *po, int32 worldTime, int32 *pValidity)
{
  int32 result = 0;
  int32 error;
  Object3D *object;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    object = static_cast<Object3D *>((RootInterface *)po->pNative);
    *pValidity = object->animate(worldTime, -1);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01034E14  (file offset 0x34E14)  swvObject3D_Duplicate ======================================= */
/* JSR-184 1.1, Object3D.duplicate: ISwerveObject slot 17 (+0x44) of every class (kh_types.h
   SwerveObject3DVtbl.Duplicate): in an error frame, the native object's (po->pNative, less 4 when not
   NULL) own duplicate method (its engine vtable +0x10, given the object) makes the copy, which is wrapped
   (swv_WrapObject, given the copy + 4, or NULL) into *ppo; returns swv_WrapObject's result, or on an error
   its result code (swv_ErrorToResult). Evidence: 0x01034e14 - 0x01034e88 (`subne r0, r0, #4`, `ldr r1,
   [r0]` / `ldr r2, [r1, #0x10]` / `blx`, r0 the object: Ghidra had dropped it; `addne r0, r0, #4`, `bl`
   0x01039fb4). */
int32 api::Object3D_Duplicate(ISwerveObject *po, ISwerveObject **ppo)
{
  int32 result;
  int32 error;
  Object3D *object;
  RootInterface *copy;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    object = static_cast<Object3D *>((RootInterface *)po->pNative);
    /* engine virtual call, slot +0x10: the object's duplicate */
    copy = object->clone();
    result = swv_WrapObject(copy, ppo);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01034E8C  (file offset 0x34E8C)  swvObject3D_Find ============================================ */
/* JSR-184 1.1, Object3D.find: ISwerveObject slot 10 (+0x28) of every class (kh_types.h
   SwerveObject3DVtbl.Find): in an error frame, swvObject3D_FindValue(the native object (po->pNative, less
   4 when not NULL), userId) wrapped (swv_WrapObject, given the object + 4, or NULL for none) into *ppo;
   returns swv_WrapObject's result, or on an error its result code (swv_ErrorToResult). Evidence:
   0x01034e8c - 0x01034efc (`bl` 0x0100eef0, `cmp r0, #0` / `addne r0, r0, #4`, `bl` 0x01039fb4 / `mov r4,
   r0`). */
int32 api::Object3D_Find(ISwerveObject *po, int32 userId, ISwerveObject **ppo)
{
  int32 result;
  int32 error;
  Object3D *object;
  Object3D *found;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    object = static_cast<Object3D *>((RootInterface *)po->pNative);
    found = object->find(userId);
    result = swv_WrapObject(found, ppo);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01034F00  (file offset 0x34F00)  swvObject3D_GetAnimationTrack =============================== */
/* GUESS: name. ISwerveObject slot 6 (+0x18) of every class (kh_types.h
   SwerveObject3DVtbl.GetAnimationTrack; JSR-184 1.1, Object3D.getAnimationTrack): in an error frame,
   swvObject3D_AnimationTrack(the native object (po->pNative, less 4 when not NULL), index: error -1101 out
   of range) wrapped (swv_WrapObject, given the track + 4, or NULL) into *ppo; returns swv_WrapObject's
   result, or on an error its result code (swv_ErrorToResult). Evidence: 0x01034f00 - 0x01034f70 (`bl`
   0x0100f184, `addne r0, r0, #4`, `bl` 0x01039fb4 / `mov r4, r0`). */
int32 api::Object3D_GetAnimationTrack(ISwerveObject *po, int32 index, ISwerveObject **ppo)
{
  int32 result;
  int32 error;
  const Object3D *object;
  AnimationTrack *track;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    object = static_cast<Object3D *>((RootInterface *)po->pNative);
    track = object->animationTrack(index);
    result = swv_WrapObject(track, ppo);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01034F74  (file offset 0x34F74)  swvObject3D_GetAnimationTrackCount ========================== */
/* GUESS: name. ISwerveObject slot 5 (+0x14) of every class (kh_types.h
   SwerveObject3DVtbl.GetAnimationTrackCount; JSR-184 1.1, Object3D.getAnimationTrackCount): *pCount =
   swvObject3D_AnimationTrackCount of the native object (po->pNative, +4, less 4). Evidence: 0x01034f74 -
   0x01034f90 (`subne r0, r0, #4`, `bl` 0x0100f170, `str r0, [r4]`). */
void api::Object3D_GetAnimationTrackCount(ISwerveObject *po, int32 *pCount)
{
  const Object3D *object = static_cast<Object3D *>((RootInterface *)po->pNative);
  *pCount = object->animationTrackCount();
}

/* ==== 0x01034F94  (file offset 0x34F94)  swvObject3D_GetReferences =================================== */
/* GUESS: name. ISwerveObject slot 11 (+0x2c) of every class (kh_types.h SwerveObject3DVtbl.GetReferences;
   JSR-184 1.1, Object3D.getReferences): in an error frame, a temporary engine dynamic array
   (swv_New_2(0x10): its vtable set three times, the constructors' chain, items and counts 0; pushed on the
   cleanup stack, swvCleanupStack_Push(swv_CleanupStack(), array), when allocated) sized to max slots
   (swvArray_SetCount), swvObject3D_References of the native object (po->pNative, less 4 when not NULL)
   into it, error -1301 when max is not 0 and the output array refs is NULL, each of the first max found
   wrapped (swv_WrapObject) into refs until one fails, the count swvObject3D_References gives into *pCount;
   then the array popped (swvCleanupStack_Pop) and destroyed (its engine vtable +0, with 1). Returns 0, the
   failing swv_WrapObject's result, or on an error its result code (swv_ErrorToResult). Differs from 1.1
   (GUESS: 1.0 behaviour, or the BREW interface's): no -1301 (IllegalArgumentException) for an array
   shorter than the references, max < the count; the copy is cut to max instead. Evidence: 0x01034f94 -
   0x010350e8 (`mov r0, #0x10` / `bl` 0x0102cbe0, the three `add r1, pc, r1` stores, `beq` past the
   registration on the allocation's flags, `ldr r2, [r5, #4]` for the `bl` 0x010103d4: Ghidra had dropped
   it, `cmp r7, r9` / `movcc r9, r7`, `cmp r4, r9` / `bcs`, `cmp r6, #0` / `beq` the loop, `str r7, [r10]`,
   `movs r0, r5` / `blxne` the destructor with r1 = 1; swvCleanupStack_Pop is given r0 / r1, its prototype
   one). */
int32 api::Object3D_GetReferences(ISwerveObject *po, uint32 max, ISwerveObject **refs, uint32 *pCount)
{
  int32 result = 0;
  int32 error;
  Object3D *object;
  ReferenceArray *array;
  uint32 count;
  uint32 i;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    object = static_cast<Object3D *>((RootInterface *)po->pNative);
    array = new ReferenceArray;
    swv::cleanupStack()->push(array);
    array->setCount((int)max);
    count = (uint32)object->references((int32)max, (uint8 **)array->items);
    if (max != 0 && refs == NULL)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    if (count < max)
      max = count;
    for (i = 0; i < max && result == 0; i++)
      result = swv_WrapObject((RootInterface *)(((void **)array->items)[i]), refs + i);
    *pCount = count;
    if (array != NULL) {
      swv::cleanupStack()->pop(array);
      if (array != NULL)
        /* engine virtual call, slot +0x0: the array's destructor */
        delete array;
    }
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x010350FC  (file offset 0x350FC)  swvObject3D_GetUserId ======================================= */
/* JSR-184 1.1, Object3D.getUserID: ISwerveObject slot 3 (+0x0c) of every class (kh_types.h
   SwerveObject3DVtbl.GetUserId): *pUserId = the user id (+0x0c) of the native object (po->pNative, less 4
   when not NULL). Evidence: 0x010350fc - 0x01035110 (`ldr r0, [r0, #4]` / `cmp r0, #0` / `subne r0, r0,
   #4`, `ldr r0, [r0, #0xc]` / `str r0, [r1]`). */
void api::Object3D_GetUserId(ISwerveObject *po, int32 *pUserId)
{
  const Object3D *object = static_cast<Object3D *>((RootInterface *)po->pNative);
  *pUserId = object->userId;
}

/* ==== 0x01035114  (file offset 0x35114)  swvObject3D_GetUserParameter ================================ */
/* GUESS: name. ISwerveObject slot 12 (+0x30) of every class (kh_types.h
   SwerveObject3DVtbl.GetUserParameter; the M3G file's user parameters, section 11.19, which JSR-184 1.1
   hands over as the user object): *pLength = swvObject3D_GetUserParameterValue(the native object
   (po->pNative, less 4 when not NULL), id, size, buffer), the parameter's length, -1 when there is
   none; that length is also left in r0, and the game uses it (kh_mod.c user_parameter_get_text). pLength
   is the fifth argument, on the stack (Ghidra had read it as in_stack and dropped r1 - r3). Evidence:
   0x01035114 - 0x01035130 (`ldr r4, [sp, #8]`, `subne r0, r0, #4`, `bl 0x01010d40` with r1 - r3 passed
   through, `str r0, [r4]`). */
int32 api::Object3D_GetUserParameter(ISwerveObject *po, int32 id, int32 size, uint8 *buffer, int32 *pLength)
{
  const Object3D *object = static_cast<Object3D *>((RootInterface *)po->pNative);
  *pLength = object->getUserParameter(id, size, buffer);
  return *pLength;
}

/* ==== 0x01035134  (file offset 0x35134)  swvObject3D_GetUserParameterId ============================== */
/* GUESS: name. ISwerveObject slot 15 (+0x3c) of every class (kh_types.h
   SwerveObject3DVtbl.GetUserParameterId): *pId = the parameterID of the index-th of the native object's
   (po->pNative, less 4 when not NULL) user parameters (+0x14, 12-byte entries). Neither the list (NULL
   for an object without parameters) nor the index is checked. Evidence: 0x01035134 - 0x01035158 (`ldr
   r0, [r0, #0x14]` / `ldr r0, [r0, #4]`, `add r1, r1, r1, lsl #1` / `add r0, r0, r1, lsl #2` / `ldr r0,
   [r0]`, `str r0, [r2]`). */
void api::Object3D_GetUserParameterId(ISwerveObject *po, int32 index, int32 *pId)
{
  const Object3D *object = static_cast<Object3D *>((RootInterface *)po->pNative);
  *pId = *(const int32 *)(object->userParameters->items + index * 12);
}

/* ==== 0x0103515C  (file offset 0x3515C)  swvObject3D_GetUserParameterAt ============================== */
/* GUESS: name. ISwerveObject slot 16 (+0x40) of every class (kh_types.h
   SwerveObject3DVtbl.GetUserParameterAt): swvObject3D_GetUserParameter by position: *pLength =
   swvObject3D_GetUserParameterAtValue(the native object (po->pNative, less 4 when not NULL), index,
   size, buffer), -1 past the last parameter (with swvObject3D_GetUserParameterId the way to list them);
   the length is also left in r0. pLength is the fifth argument, on the stack (Ghidra had read it as
   in_stack and dropped r1 - r3). Evidence: 0x0103515c - 0x01035178 (`ldr r4, [sp, #8]`, `subne r0, r0,
   #4`, `bl 0x01010cf4` with r1 - r3 passed through, `str r0, [r4]`). */
int32 api::Object3D_GetUserParameterAt(ISwerveObject *po, int32 index, int32 size, uint8 *buffer, int32 *pLength)
{
  const Object3D *object = static_cast<Object3D *>((RootInterface *)po->pNative);
  *pLength = object->getUserParameterAt(index, size, buffer);
  return *pLength;
}

/* ==== 0x01035270  (file offset 0x35270)  swvObject3D_RemoveAnimationTrack ============================ */
/* GUESS: name. ISwerveObject slot 8 (+0x20) of every class (kh_types.h
   SwerveObject3DVtbl.RemoveAnimationTrack; JSR-184 1.1, Object3D.removeAnimationTrack): in an error frame,
   error -1302 (NullPointerException) when the track's native object (track->pNative, less 4 when not NULL;
   none for a NULL track) is NULL, then swvObject3D_RemoveAnimationTrackValue(the native object
   (po->pNative, less 4 when not NULL), that track object); returns 0, or on an error its result code
   (swv_ErrorToResult). Evidence: 0x01035270 - 0x010352ec (`movs r0, r5` / `ldrne r0, [r5, #4]`, `movs r5,
   r0` / `subne r5, r0, #4`, `cmp r5, #0` / `bleq` the error, `bl` 0x0101a010). */
int32 api::Object3D_RemoveAnimationTrack(ISwerveObject *po, ISwerveObject *track)
{
  int32 result = 0;
  int32 error;
  Object3D *object;
  AnimationTrack *trackObject;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    object = static_cast<Object3D *>((RootInterface *)po->pNative);
    trackObject = NULL;
    if (track != NULL)
      trackObject = static_cast<AnimationTrack *>((RootInterface *)track->pNative);
    if (trackObject == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    object->removeAnimationTrack(trackObject);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x010352F4  (file offset 0x352F4)  swvObject3D_ClearUserParameters ============================= */
/* GUESS: name. ISwerveObject slot 14 (+0x38) of every class (kh_types.h
   SwerveObject3DVtbl.ClearUserParameters): swvObject3D_ClearUserParametersValue on the native object
   (po->pNative, less 4 when not NULL; a tail jump: Ghidra had pasted its code here). Evidence:
   0x010352f4 - 0x01035300 (`subne r0, r0, #4`, `b 0x0101a230`). */
void api::Object3D_ClearUserParameters(ISwerveObject *po)
{
  Object3D *object = static_cast<Object3D *>((RootInterface *)po->pNative);
  object->clearUserParameters();
}

/* ==== 0x01035304  (file offset 0x35304)  swvObject3D_SetUserId ======================================= */
/* JSR-184 1.1, Object3D.setUserID: ISwerveObject slot 4 (+0x10) of every class (kh_types.h
   SwerveObject3DVtbl.SetUserId): the native object's (po->pNative, less 4 when not NULL) user id (+0x0c) =
   userId. No result: r0 is left the native object (kh_types.h gives the slot an int32 result, which the
   code does not set). Evidence: 0x01035304 - 0x01035314 (`ldr r0, [r0, #4]` / `subne r0, r0, #4`, `str
   r1, [r0, #0xc]` / `bx lr`). */
void api::Object3D_SetUserId(ISwerveObject *po, int32 userId)
{
  Object3D *object = static_cast<Object3D *>((RootInterface *)po->pNative);
  object->userId = userId;
}

/* ==== 0x01035318  (file offset 0x35318)  swvObject3D_SetUserParameter ================================ */
/* GUESS: name. ISwerveObject slot 13 (+0x34) of every class (kh_types.h
   SwerveObject3DVtbl.SetUserParameter): in an error frame, swvObject3D_SetUserParameterValue(the native
   object (po->pNative, less 4 when not NULL), id, length, data). Returns 0, or on an error its result
   code (swv_ErrorToResult). Evidence: 0x01035318 - 0x01035384 (`subne r0, r0, #4`, `bl 0x010239fc` with
   r1 - r3 kept). */
int32 api::Object3D_SetUserParameter(ISwerveObject *po, int32 id, int32 length, const uint8 *data)
{
  int32 result = 0;
  int32 error;
  Object3D *object;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    object = static_cast<Object3D *>((RootInterface *)po->pNative);
    object->setUserParameter(id, length, data);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

}   /* namespace swv */
