/* animations.cpp - Animations */
#include "kh_mod.hpp"

/* ==== 0x0010B804  (file offset 0x0B804)  animations_create =========================================== */
/* GUESS: name. Sets up the animation table (allocating its 1820 bytes when `animations` is 0): no world
   yet and 100 empty controller slots; returns it, or 0 when out of memory. The user ids are not set to -1
   here; animations_reset does that. Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases with the others of its round, the same. */
Animations::Animations()   /* INTEGER_1820 bytes */
{
  int32 i;

  app = (KHApp *)(*g_pHelperFuncs->GetAppInstance)();
  world = (ISwerveObject *)0x0;
  controllers = (ISwerveObject * *)operator new[](400);
  for (i = 0; i < 100; i++)
    controllers[i] = (ISwerveObject *)0x0;
}

/* ==== 0x0010C9DC  (file offset 0x0C9DC)  animations_destroy ========================================== */
/* GUESS: name. The animation table's destructor: empties it (animations_reset), frees its controller array
   (through the helper table's free, not helper_free) and the table itself when `freeIt` is set (the
   binary's tail jump to helper_free at 0x0010ca10). Called by kh_OnAppStop. Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
Animations::~Animations()
{
  reset();
                    /* helper[27] void free(void *p)  (AEEHelperFuncs +0x6c, via *(base-4)) */
  (*g_pHelperFuncs->free)(controllers);
}

/* ==== 0x0010E94C  (file offset 0x0E94C)  animations_drop_missing ===================================== */
/* GUESS: name. Frees every animation whose controller is no longer in the scene: each used slot's user id
   is looked up in the app's World (KHApp.pObj6c, not the table's own `world`; Find, slot 10: JSR-184 1.1,
   Object3D.find) and the slot is freed (user id -1) when nothing is found, else the found controller is
   released again at once. Called after the old scene leaves the World (script_command_run's loadScene) and
   after an object is removed from its group (app_context_remove_object); animations_set_scene calls it
   right after animations_reset, when every slot is already free. r0 is left as 0 or the last Release's
   result, read by no caller.
   FIXED (GAME_BUGS.md, "A failed lookup can release an animation's controller twice"): the binary cleared
   the result only once, before the loop (0x0010e95c), so when the engine failed inside Find before writing
   it, the previous slot's controller, already released, was released again and the slot kept. Here it is
   cleared before each lookup. Differs from the binary since (only when Find fails). */
void Animations::dropMissing()
{
  ISwerveObject *controller = (ISwerveObject *)0x0;   /* [sp]: written by Find only */
  int32 i;

  for (i = 0; i < 100; i++) {
    if (userIds[i] != -1) {
      controller = (ISwerveObject *)0x0;
      if (app->pObj6c != (ISwerveObject *)0x0)
        ((ISwerveObject3D *)app->pObj6c)->Find(userIds[i], &controller);
      if (controller == (ISwerveObject *)0x0)
        userIds[i] = -1;
      else
        controller->Release();
    }
  }
}

/* ==== 0x0010E9BC  (file offset 0x0E9BC)  animations_release_controllers ============================== */
/* GUESS: name. Releases every cached animation controller (Release, vtable slot 1) and empties its slot;
   they are found again by user id the next time they are played (animations_set_position). Called by
   animations_reset and before a scene is replaced (script_command_run, app_context_remove_object). Returns
   r0 as kh.mod leaves it after the last pass: the controller table's address when the last slot held a
   controller, else 0 (app_context_remove_object stores it in a variable it overwrites before reading it).
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of
   its round, the same. */
int32 Animations::releaseControllers()
{
  int32 released = 0;
  int32 i;

  for (i = 0; i < 100; i++) {
    released = controllers[i] != (ISwerveObject *)0x0;
    if (released) {
      controllers[i]->Release();
      controllers[i] = (ISwerveObject *)0x0;
    }
  }
  return released ? (int32)controllers : 0;
}

/* ==== 0x00112D28  (file offset 0x12D28)  animations_find_free_slot =================================== */
/* GUESS: name. The first free one of the 100 animation slots (user id -1), or -1 when all are in use.
   Called by animations_add_from_scene. Verified against the binary under emulation (unicorn, callees
   stubbed): 1,455 cases, the same. */
int32 Animations::findFreeSlot()
{
  int32 i;

  for (i = 0; i < 100; i++)
    if (userIds[i] == -1)
      return i;
  return -1;
}

/* ==== 0x00113340  (file offset 0x13340)  animations_animate ========================================== */
/* GUESS: name. Sets the scene's animations to the table's time: the World (`world`) is animated
   (swvObject3D_Animate 0x01034da8, slot 9: JSR-184 1.1, Object3D.animate) at `worldTime`, its validity
   result dropped. Returns Animate's result, or 0 without a world. Called by script_command_run. Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round,
   the same. */
int32 Animations::animate()
{
  int32 validity;

  if (world == (ISwerveObject *)0x0)
    return 0;
  validity = 0;
  return ((ISwerveObject3D *)world)->Animate(worldTime, &validity);
}

/* ==== 0x001135B8  (file offset 0x135B8)  animations_get_duration ===================================== */
/* GUESS: name. The duration of animation `index` (Animations.durations: its controller's longest keyframe
   sequence), or 0 for a negative index or a free slot. Callers add it to the current time to wait for the
   animation to end (enemy_swing_attack, enemy_hurt_step, hitsphere_update). Verified against the binary
   under emulation (unicorn, callees stubbed): 6,000 cases, the same. */
int32 Animations::getDuration(int32 index)
{
  return index >= 0 && userIds[index] != -1 ? durations[index] : 0;
}

/* ==== 0x001137A4  (file offset 0x137A4)  animations_find ============================================= */
/* GUESS: name. The index of the animation whose controller has the user id `userId`, or -1. Objects look
   their animations up once (most callers are set-ups, with fixed ids or ids from the level data) and keep
   the index for animations_play and the others. Verified against the binary under emulation (unicorn,
   callees stubbed): 6,000 cases, the same. */
int32 Animations::find(int32 userId)
{
  int32 i;

  for (i = 0; i < 100; i++)
    if (userIds[i] == userId)
      return i;
  return -1;
}

/* ==== 0x00113CD4  (file offset 0x13CD4)  animations_get_priority ===================================== */
/* GUESS: name. The priority of animation `index` (Animations.priorities), or 2 for a negative index or a
   free slot. Verified against the binary under emulation (unicorn, callees stubbed): 6,000 cases, the
   same. */
uint8 Animations::getPriority(int32 index)
{
  return index >= 0 && userIds[index] != -1 ? priorities[index] : 2;
}

/* ==== 0x001141F4  (file offset 0x141F4)  animations_get_state ======================================== */
/* GUESS: name. The state of animation `index` (Animations.states), or 0 for a negative index or a free
   slot. Verified against the binary under emulation (unicorn, callees stubbed): 295 cases, the same. */
uint8 Animations::getState(int32 index)
{
  return index >= 0 && userIds[index] != -1 ? states[index] : 0;
}

/* ==== 0x001148A8  (file offset 0x148A8)  animations_rewind =========================================== */
/* GUESS: name. Puts animation `index` back at its start (animations_set_position with 0; the binary's tail
   jump at 0x001148c0); nothing for a negative index or a free slot. Returns r0 as kh.mod leaves it, as
   animations_finish does: animations_set_position's result, else `animations`. Verified against the binary
   under emulation (unicorn, callees stubbed): 284 cases, the same. */
int32 Animations::rewind(int32 index)
{
  if (index < 0 || userIds[index] == -1)
    return (int32)this;
  return setPosition(index, 0);
}

/* ==== 0x001148C8  (file offset 0x148C8)  animations_finish =========================================== */
/* GUESS: name. Jumps animation `index` to its last frame (animations_set_position with duration - 1) and
   marks it finished (state 4); nothing for a negative index or a free slot. Returns r0 as kh.mod leaves
   it, which callers use: 4, else `animations` for a negative index, or the slot's address minus 0x10
   (animations + 4 * index) for a free slot. Verified against the binary under emulation (unicorn, callees
   stubbed): 307 cases, the same. */
int32 Animations::finish(int32 index)
{
  if (index < 0)
    return (int32)this;
  if (userIds[index] == -1)
    return (int32)this + index * 4;
  setPosition(index, durations[index] - 1);
  states[index] = 4;
  return 4;
}

/* ==== 0x00118640  (file offset 0x18640)  animations_set_scene ======================================== */
/* GUESS: name. Points the animations at a new scene (after it is loaded: intro_load_scene, kh_HandleEvent,
   and two more): the table is reset (animations_reset), `scene`'s Group interface (QueryInterface
   SWV_GROUP), when there is a scene, becomes the world, the animations whose controllers are not in it are
   dropped (animations_drop_missing; every slot is free after the reset), and the world's animations are
   added (animations_add_from_scene, the binary's tail jump at 0x00118688; it does nothing for no world).
   Ghidra had pasted animations_add_from_scene's body here. Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases, the same. */
void Animations::setScene(ISwerveObject *scene)
{
  reset();
  if (scene != (ISwerveObject *)0x0)
    scene->QueryInterface(SWV_GROUP, (void **)&world);
  if (world != (ISwerveObject *)0x0)
    dropMissing();
  addFromScene(world);
}

/* ==== 0x0011D104  (file offset 0x1D104)  animations_play ============================================= */
/* GUESS: names. Plays animation `index` from its start, or from its last frame when its speed is not above
   0 (float_compare_greater compares the float with 0 and leaves the result in the flags: `bls` at
   0x0011d148, written after the comma), with state 3 when `loop` is set, else 2. A negative index or a
   free slot does nothing. The binary then tail-jumps (0x0011d164) to animations_set_position with that
   position. Returns r0 as kh.mod leaves it: `animations` for a negative index, -1 (the free slot's user
   id), else animations_set_position's result; callers use it. Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases, the same. */
int32 Animations::play(int32 index, int32 loop)
{
  int32 position;

  if (index < 0)
    return (int32)this;
  if (userIds[index] == -1)
    return -1;
  states[index] = loop ? 3 : 2;
  position = positions[index] =
       ((speeds[index] > 0)) ?
       0 : durations[index] - 1;
  return setPosition(index, position);
}

/* ==== 0x0011E0FC  (file offset 0x1E0FC)  animations_reset ============================================ */
/* GUESS: name. Empties the animation table: releases the controllers (animations_release_controllers) and
   the world, clears the world time, and frees every slot (user id -1, state 0). Called before a scene's
   animations are added again, and by the app's clean-up (animations_destroy). Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
void Animations::reset()
{
  int32 i;

  releaseControllers();
  worldTime = 0;
  if (world != (ISwerveObject *)0x0) {
    world->Release();
    world = (ISwerveObject *)0x0;
  }
  for (i = 0; i < 100; i++) {
    userIds[i] = -1;
    states[i] = 0;
  }
}

/* ==== 0x0011FCC4  (file offset 0x1FCC4)  animations_set_position ===================================== */
/* GUESS: name. Hands animation `index` its position: finds its controller in the world by user id the
   first time (Find, JSR-184 1.1, Object3D.find; 0 is returned when there is none), sets the controller's
   active interval to the 1 ms from worldTime (JSR-184 1.1, AnimationController.setActiveInterval: active
   while start <= t < end) and its sequence time at worldTime to `position` (as a float; JSR-184 1.1,
   AnimationController.setPosition); -1 instead makes the interval the 1 ms before worldTime, with sequence
   time -1.0: the controller is then inactive from worldTime on, so its tracks no longer update their
   properties (JSR-184 1.1, Object3D.animate) and the animation stops. Returns the controller's SetPosition
   result (the binary tail-jumps to it, 0x0011fd58 / 0x0011fd84); Ghidra had declared it void. Ghidra
   dropped the second argument of SetActiveInterval in the -1 case (r2, worldTime). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same.
   */
int32 Animations::setPosition(int32 index, int32 position)
{
  if (controllers[index] == (ISwerveObject *)0x0 &&
      (((ISwerveObject3D *)world)->Find(userIds[index], &controllers[index]),
       controllers[index] == (ISwerveObject *)0x0))
    return 0;
  if (position == -1) {
    ((ISwerveAnimationController *)controllers[index])->SetActiveInterval(worldTime - 1, worldTime);
    return ((ISwerveAnimationController *)controllers[index])->SetPosition(FLOAT_MINUS_1, worldTime);
  }
  ((ISwerveAnimationController *)controllers[index])->SetActiveInterval(worldTime, worldTime + 1);
  return ((ISwerveAnimationController *)controllers[index])->SetPosition((float)position, worldTime);
}

/* ==== 0x0011FDBC  (file offset 0x1FDBC)  animations_set_priority ===================================== */
/* GUESS: name. Sets the priority of animation `index`; nothing for a negative index or a free slot. The
   character's set-up (character_setup) gives 16 of its animations their own. Verified against the binary
   under emulation (unicorn, callees stubbed): 249 cases, the same. */
void Animations::setPriority(int32 index, uint8 priority)
{
  if (index >= 0 && userIds[index] != -1)
    priorities[index] = priority;
}

/* ==== 0x0011FED8  (file offset 0x1FED8)  animations_set_speed ======================================== */
/* GUESS: name. Sets the speed (a float, its bits) of animation `index`; nothing for a negative index or a
   free slot. The game uses 1.0 and -1.0 (backwards). Verified against the binary under emulation (unicorn,
   callees stubbed): 390 cases, the same. */
void Animations::setSpeed(int32 index, float speed)
{
  if (index >= 0 && userIds[index] != -1)
    speeds[index] = speed;
}

/* ==== 0x001204B0  (file offset 0x204B0)  animations_stop ============================================= */
/* GUESS: name. Stops animation `index`: with `immediately` set, at once (animations_set_position with -1)
   and state 4; otherwise it only gets state 2, so a looping one ends at its end. Nothing for a negative
   index or a free slot. Verified against the binary under emulation (unicorn, callees stubbed): 393 cases,
   the same. */
void Animations::stop(int32 index, int32 immediately)
{
  if (index < 0 || userIds[index] == -1)
    return;
  if (immediately)
    setPosition(index, -1);
  states[index] = immediately ? 4 : 2;
}

/* ==== 0x0012088C  (file offset 0x2088C)  animations_add_from_scene =================================== */
/* GUESS: name. Adds the animations of a scene, from `object` down: for each animation track of the object
   (JSR-184 1.1, Object3D.getAnimationTrack), its controller's user id (JSR-184 1.1,
   AnimationTrack.getController, Object3D.getUserID; 0 = none, so a controller left at the default user id
   0 is skipped too) and its keyframe sequence's duration (JSR-184 1.1, AnimationTrack.getKeyframeSequence,
   KeyframeSequence.getDuration). A controller already in the table keeps the longest duration; a new one
   takes a free slot (animations_find_free_slot): state 1, priority 2, speed 1.0, position 0. When the
   object is a Group, its children are walked too: a Group or a MorphingMesh directly, a SkinnedMesh
   through its skeleton (JSR-184 1.1, SkinnedMesh.getSkeleton). Called (through
   thunk_animations_add_from_scene) after a scene is loaded (app_context_add_object). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same.
   */
void Animations::addFromScene(ISwerveObject *object)
{
  int32 count = 0;
  int32 i;
  int32 slot;
  int32 userId;
  int32 duration;
  ISwerveObject *track;
  ISwerveObject *part;
  ISwerveObject *group;
  ISwerveObject *child;
  ISwerveObject *skinnedMesh;
  ISwerveObject *skeleton;

  if (object == (ISwerveObject *)0x0)
    return;
  ((ISwerveObject3D *)object)->GetAnimationTrackCount(&count);
  for (i = 0; i < count; i++) {
    userId = 0;
    duration = 0;
    track = (ISwerveObject *)0x0;
    if (((ISwerveObject3D *)object)->GetAnimationTrack(i, &track) != 0)
      continue;
    part = (ISwerveObject *)0x0;
    if (((ISwerveAnimationTrack *)track)->GetController(&part) == 0) {
      ((ISwerveObject3D *)part)->GetUserId(&userId);
      part->Release();
    }
    part = (ISwerveObject *)0x0;
    if (((ISwerveAnimationTrack *)track)->GetKeyframeSequence(&part) == 0) {
      ((ISwerveKeyframeSequence *)part)->GetDuration(&duration);
      part->Release();
    }
    if (userId != 0) {
      for (slot = 0; slot < 100 && userIds[slot] != userId; slot++)
        ;
      if (slot < 100) {
        if (durations[slot] < duration)
          durations[slot] = duration;
      }
      else if ((slot = findFreeSlot()) != -1) {
        userIds[slot] = userId;
        durations[slot] = duration;
        states[slot] = 1;
        priorities[slot] = 2;
        speeds[slot] = 1.0f;   /* 1.0f */
        positions[slot] = 0;
      }
    }
    track->Release();
  }
  group = (ISwerveObject *)0x0;
  if (object->QueryInterface(SWV_GROUP, (void **)&group) != 0)
    return;
  count = 0;
  ((ISwerveGroup *)group)->GetChildCount(&count);
  for (i = 0; i < count; i++) {
    child = (ISwerveObject *)0x0;
    if (((ISwerveGroup *)group)->GetChild(i, &child) != 0)
      continue;
    part = skinnedMesh = skeleton = (ISwerveObject *)0x0;
    if (child->QueryInterface(SWV_GROUP, (void **)&part) == 0) {
      addFromScene(part);
      part->Release();
    }
    else if (child->QueryInterface(SWV_SKINNEDMESH, (void **)&skinnedMesh) == 0) {
      ((ISwerveSkinnedMesh *)skinnedMesh)->GetSkeleton(&skeleton);
      addFromScene(skeleton);
      skeleton->Release();
      skinnedMesh->Release();
    }
    else if (child->QueryInterface(SWV_MORPHINGMESH, (void **)&part) == 0) {
      addFromScene(part);
      part->Release();
    }
    child->Release();
  }
  group->Release();
}

/* ==== 0x00123C24  (file offset 0x23C24)  animations_update =========================================== */
/* GUESS: names. Advances the animations: stores the world time and the ms elapsed; with a world and
   `animate` set, moves each playing animation by elapsed * speed (int_to_float makes elapsed a float,
   float_multiply multiplies, float_to_int makes the product an integer) and hands its controller the new
   position: a looping one (state 3) wraps around its duration, one playing once (state 2) stops at either
   end (state 4); one never played (state 1) is stopped. Then animates the world at worldTime (Animate,
   JSR-184 1.1, Object3D.animate; the validity interval it returns, `result`, is not read). Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round,
   the same. */
void Animations::update(int32 worldTime, int32 elapsed, int32 animate)
{
  float elapsedAsFloat;
  int32 result;
  int32 i;

  this->worldTime = worldTime;
  this->elapsed = elapsed;
  if (world == (ISwerveObject *)0x0 || !animate)
    return;
  elapsedAsFloat = (float)elapsed;
  for (i = 0; i < 100; i++) {
    if (userIds[i] == -1)
      continue;
    switch (states[i]) {
    case 3:                                          /* looping */
      positions[i] += (int32)(elapsedAsFloat * speeds[i]);
      while (positions[i] > durations[i] - 1)
        positions[i] -= durations[i];
      while (positions[i] < 0)
        positions[i] += durations[i];
      setPosition(i, positions[i]);
      break;
    case 2:                                          /* playing once */
      positions[i] += (int32)(elapsedAsFloat * speeds[i]);
      if (positions[i] > durations[i] - 1) {
        positions[i] = durations[i] - 1;
        states[i] = 4;
      }
      else if (positions[i] < 0) {
        positions[i] = 0;
        states[i] = 4;
      }
      setPosition(i, positions[i]);
      break;
    case 1:                                          /* added, never played */
      setPosition(i, -1);
      states[i] = 4;
      break;
    }
  }
  result = 0;
  ((ISwerveObject3D *)world)->Animate(this->worldTime, &result);
}

