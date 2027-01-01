/* boss_combat_region.cpp - BossCombatRegion */
#include "kh_mod.hpp"

/* ==== 0x0010B870  (file offset 0x0B870)  boss_combat_region_create =================================== */
/* GUESS: name. Sets up a "BossCombatRegion" level object (kind 5, 0x13c bytes, allocated when `region` is
   0): inactive, field_124 1.0, field_130 set; returns it, or 0 when out of memory. Verified against the
   binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same.
   */
BossCombatRegion::BossCombatRegion(ISwerveObject *node, char *name) : LevelObject(node,name)   /* 0x13c bytes */
{
  active = 0;
  field_124 = 1.0f;   /* 1.0f */
  field_130 = 1;
  kind = 5;
}

/* ==== 0x0010CA1C  (file offset 0x0CA1C)  boss_combat_region_destroy ================================== */
/* GUESS: names. The boss combat region's destructor (kind 5): each of its hitspheres (hitsphere_destroy),
   the hitspheres' array and the markers' (helper_free), its item drops (item_drops_destroy),
   visibleMarkers (the helper table's free), then the LevelObject part (level_object_destroy), and the
   region itself when `freeIt` is set (the binary's tail jump to helper_free at 0x0010caa4). Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
BossCombatRegion::~BossCombatRegion()
{
  int32 i;

  for (i = 0; i < hitsphereCount; i++) {
    if (hitspheres[i] != (Hitsphere *)0x0)
      delete hitspheres[i];
  }
  operator delete[](hitspheres);
  operator delete[](markers);
  if (itemDrops != (ItemDrops *)0x0)
    delete itemDrops;
  (*g_pHelperFuncs->free)(visibleMarkers);
}

/* ==== 0x00112C9C  (file offset 0x12C9C)  boss_combat_region_find_hitsphere =========================== */
/* GUESS: names (the hitsphere reading too). The hitsphere of `region` that follows the scene entity
   `entity`, or 0 when none does. Called by boss_combat_region_hit_target with the current target. Verified
   against the binary under emulation (unicorn, callees stubbed): 436 cases, the same. */
Hitsphere *BossCombatRegion::findHitsphere(int32 entity)
{
  int32 i;

  for (i = 0; i < hitsphereCount; i++)
    if (hitspheres[i]->entity == entity)
      return hitspheres[i];
  return (Hitsphere *)0x0;
}

/* ==== 0x00113030  (file offset 0x13030)  boss_combat_region_throw ==================================== */
/* GUESS: names. A boss throws its extra entity (BossCombatRegion.extraEntity, when it has one) at a point:
   the entity is shown, made targetable (+0x34) and put at the second hitsphere's entity's position, faces
   (x, y) (direction_to, motion_entity_set_heading) and moves on past it to twice the way, (x, y) + ((x, y)
   - start), at height z and its first speed (speeds[0] * 1000.0; motion_entity_move_to: linear, no end
   changes, hidden at the end). `hitsphere` (the throwing one) is not read. Called by the boss hitsphere's
   update with the player's point. Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases, the same. */
void BossCombatRegion::throwHitsphere(Hitsphere *hitsphere, float x, float y, float z)
{
  float start[3];
  float farX;
  float farY;
  MotionEntity *extra;

  if (extraEntity == 0)
    return;
  ((LevelObject *)hitspheres[1]->entity)->getPosition(start);
  ((LevelObject *)extraEntity)->setVisible(1);
  ((LevelObject *)extraEntity)->scriptsEnabled = 1;
  ((LevelObject *)extraEntity)->setPosition(start[0], start[1], start[2]);
  ((MotionEntity *)extraEntity)->setHeading(app->context->directionTo(start[0], start[1], x, y));
  farX = ((x - start[0]) + x);
  farY = ((y - start[1]) + y);
  extra = (MotionEntity *)extraEntity;
  extra->beginMoveTo(farX, farY, z, 0, 0, 0, 0, 0, -1, (extra->speeds[0] * FLOAT_1000), 0, 0, 0, 0, 0, (LevelObject *)0x0);
}

/* ==== 0x00114638  (file offset 0x14638)  boss_combat_region_pick_marker ============================== */
/* GUESS: names. Picks one of the boss region's markers at random among the visible ones: lists the indexes
   of the visible markers (level_object_is_visible) in visibleMarkers (each entry first set to -1), takes
   one random float (random_floats, freed with the helper table's free) times 1000 as a whole number, made
   positive, and returns the visible marker at that number % their count (rt_sdiv). The boss's hitspheres
   aim at the marker it returns (hitsphere_reset and hitsphere_update, which set their +0x80).
   FIXED (GAME_BUGS.md, "A boss with no visible marker divides by zero"): with no visible marker the
   binary's rt_sdiv divided by 0 (rt_div0_raise: the app stops). Here one of all the markers is picked
   then (hitsphere_update already handles a marker that is not visible), or 0 when the region has none.
   Differs from the binary since (only with no visible marker). */
int32 BossCombatRegion::pickMarker()
{
  int32 count = 0;
  int32 i;
  float *random;
  int32 number;

  for (i = 0; i < markerCount; i++) {
    visibleMarkers[i] = -1;
    if (markers[i]->isVisible() != 0)
      visibleMarkers[count++] = i;
  }
  random = app->context->randomFloats(1);
  number = (int32)(*random * FLOAT_1000);
  (*g_pHelperFuncs->free)(random);
  if (number < 0)
    number = -number;
  if (count == 0)                                 /* no visible marker: any marker */
    return markerCount > 0 ? (int32)(number % markerCount) : 0;
  return visibleMarkers[(int32)(number % count)];   /* number % count */
}

/* ==== 0x00114B48  (file offset 0x14B48)  boss_combat_region_hit_target =============================== */
/* GUESS: names (the hitsphere reading too). A player attack against a boss combat region, from the
   player's attack state 7 (character_update), with `damage` (a float: the player's Progress +0x530 as a
   float), the attack's position and the player's state (+0x228). It hits the game's current target
   (pGame->character->[0x20c], set by boss_combat_region_update): a hitsphere takes the hit (vtable +8) and
   the HUD's targetHealth is refreshed from the first hitsphere's field_14 (float_to_int, float to
   integer); the extra entity is hidden (level_object_set_visible) and made untargetable instead.
   `targetNumber` (r1; as combat_region_hit_enemies gets it) is never read. Always returns 0.
   combat_region_hit_enemies is the combat region's counterpart. Verified against the binary under
   emulation (unicorn, callees stubbed): 976 cases, the same. */
int32 BossCombatRegion::hitTarget(int32 targetNumber, float damage, float x, float y, float z, int32 playerState)
{
  int32 target = app->pGame->character->targets[0];
  Hitsphere *hitsphere;

  if (target == 0)
    return 0;
  hitsphere = findHitsphere(target);
  if (hitsphere != (Hitsphere *)0x0) {
    hitsphere->takeHit(damage, x, y, z, playerState);              /* take a hit: vtable +8 */
    app->hud->targetHealth = (int32)hitspheres[0]->field_14;
  }
  else if (extraEntity == target) {
    ((LevelObject *)extraEntity)->setVisible(0);
    *(int32 *)(extraEntity + 0x34) = 0;
  }
  return 0;
}

/* ==== 0x0011868C  (file offset 0x1868C)  boss_combat_region_setup ==================================== */
/* GUESS: name. The boss combat region's set-up from its scene node (kind 5, game_setup_objects): the
   LevelObject set-up (level_object_setup, which sets *error), then from its node's user parameters (one
   name per line, string_split on "\r\n"; each name hashed, string_hash, and looked up as a level object,
   game_find_object; the words freed): its hitspheres from 0x13EB8A28 (hitsphere_create on each object; all
   but the first secondary) and its markers from 0x155EAFB5; then its extra entity (0x2E583064), its work
   list visibleMarkers (the helper table's malloc, markerCount words, not checked), field_124 from
   0x275AA16E (user_parameter_get_float) and its item drops (item_drops_create with field_124). The first
   string_split of each list only counts its lines (no word array). Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void BossCombatRegion::setup(int32 *error)
{
  char *text;
  char **words;
  int32 count;
  int32 i;

  LevelObject::setup(error);
  text = (char *)0x0;
  app->context->userParameterGetText2((ISwerveObject *)node, 0x13EB8A28, &text);
  if (text != (char *)0x0) {
    count = app->context->stringSplit(text, (char *)STRING_CARRIAGE_RETURN_NEWLINE_00126E2C, (char **)0x0, 0);
    hitsphereCount = count;
    if (0 < count) {
      words = (char **)operator new[](count << 2);
      app->context->stringSplit(text, (char *)STRING_CARRIAGE_RETURN_NEWLINE_00126E2C, words, hitsphereCount);
      hitspheres = (Hitsphere * *)operator new[](hitsphereCount << 2);
      for (i = 0; i < hitsphereCount; i++) {
        hitspheres[i] =
            new Hitsphere((int32)((Game *)app->pGame)->findObject(app->context->stringHash(words[i])), this, i != 0);
        operator delete[](words[i]);
      }
      operator delete[](words);
    }
    (*g_pHelperFuncs->free)(text);
    text = (char *)0x0;
  }
  app->context->userParameterGetText2((ISwerveObject *)node, 0x155EAFB5, &text);
  if (text != (char *)0x0) {
    count = app->context->stringSplit(text, (char *)STRING_CARRIAGE_RETURN_NEWLINE_00126E2C, (char **)0x0, 0);
    markerCount = count;
    if (0 < count) {
      words = (char **)operator new[](count << 2);
      app->context->stringSplit(text, (char *)STRING_CARRIAGE_RETURN_NEWLINE_00126E2C, words, markerCount);
      markers = (LevelObject * *)operator new[](markerCount << 2);
      for (i = 0; i < markerCount; i++) {
        markers[i] =
            ((Game *)app->pGame)->findObject(app->context->stringHash(words[i]));
        operator delete[](words[i]);
      }
      operator delete[](words);
    }
    (*g_pHelperFuncs->free)(text);
  }
  extraEntity = 0;
  extraEntity = (int32)((Game *)app->pGame)->findObject(0x2E583064);
  visibleMarkers = (int32 *)(*g_pHelperFuncs->malloc)(markerCount << 2);
  app->context->userParameterGetFloat((ISwerveObject *)node, 0x275AA16E, &field_124);
  itemDrops = new ItemDrops(field_124);
}

/* ==== 0x0011C708  (file offset 0x1C708)  boss_combat_region_place_hitsphere ========================== */
/* GUESS: names. Sends a boss hitsphere's entity to a place: to the region's marker `marker`'s position, or
   for -1 to 10.0 behind the player's character (BOSS_HITSPHERE_BEHIND, turned by its heading:
   motion_entity_rotate_by_heading) at the level's height (Game.terrainLevel) + 1.0. When the entity's
   first speed (speeds[0], per ms) is 0 it is put there at once (thunk_level_object_set_position; the
   binary's tail jump at 0x0011c7d4), else it moves there at that speed (motion_entity_move_to: curves 2,
   2, 1, no end changes but visible, its own script object). Called by the boss hitsphere's update.
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void BossCombatRegion::placeHitsphere(Hitsphere *hitsphere, int32 marker)
{
  float offset[3];
  float position[3];
  MotionEntity *entity;

  if (marker == -1) {
    offset[0] = BOSS_HITSPHERE_BEHIND[0];
    offset[1] = BOSS_HITSPHERE_BEHIND[1];
    offset[2] = BOSS_HITSPHERE_BEHIND[2];
    ((MotionEntity *)((Game *)app->pGame)->character)->rotateByHeading(offset);
    ((LevelObject *)((Game *)app->pGame)->character)->getPosition(position);
    position[0] = (position[0] + offset[0]);
    position[1] = (position[1] + offset[1]);
    position[2] = (((Game *)app->pGame)->terrainLevel + 1.0f);
  }
  else
    markers[marker]->getPosition(position);
  entity = (MotionEntity *)hitsphere->entity;
  if (((entity->speeds[0] == 0)))
    ((LevelObject *)entity)->setPosition(position[0], position[1], position[2]);
  else
    entity->beginMoveTo(position[0], position[1], position[2], 0, 2, 2, 1, 0, -1, (entity->speeds[0] * FLOAT_1000), 0xff, 0, 1, 0, 0, (LevelObject *)entity);
}

/* ==== 0x00123D7C  (file offset 0x23D7C)  boss_combat_region_update =================================== */
/* GUESS: names. One update of the boss combat region (kind 5, game_update_objects; `now` the current time
   and `elapsed` the time since the last update, in ms): the LevelObject update (level_object_update); with
   field_130 set, each hitsphere is reset (vtable slot 0, hitsphere_reset) and the HUD's target gauge shown
   with the first hitsphere's field_14 as health and maximum, then field_130 is cleared. While it is
   active: each hitsphere whose entity is visible (level_object_is_visible) is updated (vtable +4,
   hitsphere_update), then the player character's target (Character.targets[0]) becomes the nearest visible
   targetable entity (LevelObject.scriptsEnabled set) within its hitsphere's radius (vector_length3 from
   the character's position), or the extra entity when nearer and within 3.0; none found clears it; then
   its item drops are updated (item_drops_update). The vtable slots hold self-relative offsets. Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void BossCombatRegion::update(int32 now, int32 elapsed)
{
  LevelObject *entity;
  float playerPosition[3];
  float position[3];
  float dx;
  float dy;
  float dz;
  float distance;
  float nearest;
  int32 i;

  LevelObject::update(now, elapsed);
  if (field_130 != 0) {
    for (i = 0; i < hitsphereCount; i++)
      hitspheres[i]->reset();
    app->hud->showTargetGauge = 1;
    app->hud->targetHealth = (int32)hitspheres[0]->field_14;
    app->hud->targetMaximumHealth = (int32)hitspheres[0]->field_14;
    field_130 = 0;
  }
  if (active == 0)
    return;
  for (i = 0; i < hitsphereCount; i++) {
    if (((LevelObject *)hitspheres[i]->entity)->isVisible() != 0)
      hitspheres[i]->update(now, elapsed);
  }
  nearest = FLOAT_MINUS_1;
  ((LevelObject *)((Game *)app->pGame)->character)->getPosition(playerPosition);
  for (i = 0; i < hitsphereCount; i++) {
    entity = (LevelObject *)hitspheres[i]->entity;
    if (entity->scriptsEnabled != 0) {
      entity->getPosition(position);
      dz = (playerPosition[2] - position[2]);
      dy = (playerPosition[1] - position[1]);
      dx = (playerPosition[0] - position[0]);
      distance = app->context->vectorLength3(dx, dy, dz);
      if (((LevelObject *)hitspheres[i]->entity)->isVisible() != 0 &&
          (((nearest == FLOAT_MINUS_1)) ||
           ((distance < nearest))) &&
          ((distance <= hitspheres[i]->radius))) {
        nearest = distance;
        ((Game *)app->pGame)->character->targets[0] = hitspheres[i]->entity;
      }
    }
  }
  if (extraEntity != 0) {
    ((LevelObject *)extraEntity)->getPosition(position);
    dz = (playerPosition[2] - position[2]);
    dy = (playerPosition[1] - position[1]);
    dx = (playerPosition[0] - position[0]);
    distance = app->context->vectorLength3(dx, dy, dz);
    if (((LevelObject *)extraEntity)->isVisible() != 0 &&
        (((nearest == FLOAT_MINUS_1)) ||
         ((distance < nearest))) &&
        ((distance <= FLOAT_3))) {
      nearest = distance;
      ((Game *)app->pGame)->character->targets[0] = extraEntity;
    }
  }
  if (((nearest == FLOAT_MINUS_1)))
    ((Game *)app->pGame)->character->targets[0] = 0;
  itemDrops->update(now, elapsed);
}

