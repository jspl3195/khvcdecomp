/* hitsphere.cpp - Hitsphere */
#include "kh_mod.hpp"

/* ==== 0x0010A528  (file offset 0x0A528)  hitsphere_create ============================================ */
/* GUESS: names (the hitsphere reading too). Sets up a hitsphere (allocating its 0xd4 bytes when
   `hitsphere` is 0) for the scene entity `entity`, owned by `owner`; returns it, or 0 when out of memory.
   Called by the boss combat region's setup (boss_combat_region_setup) for each entity of its list, with
   `secondary` set for all but the first. The radius is not set here. Ghidra's INTEGER_MINUS_42416 was the
   PC-relative offset of the helper table, read for GetAppInstance. Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases, the same. */
Hitsphere::Hitsphere(int32 entity, BossCombatRegion *owner, int32 secondary)   /* 0xd4 bytes */
{
  this->entity = entity;
  field_44 = 0;
  this->secondary = secondary;
  animation = -1;
  this->owner = owner;
  field_80 = 0;
  rotToCharacter = doHitBoss = doMagicHitBoss = 0;
  noBallsOnHit = noBallsOnMagic = dropSignX = dropSignY = 0;
  dropSpread = FLOAT_3;
  dropHeadingOffset = 0;
  dropMinimum = FLOAT_0_POINT_3;
  app = (KHApp *)(*g_pHelperFuncs->GetAppInstance)();
}

/* ==== 0x0010C2A8  (file offset 0x0C2A8)  hitsphere_destroy =========================================== */
/* GUESS: name. A hitsphere's destructor: puts back its class's vtable (0x00101650, as hitsphere_create
   does; it owns nothing to release) and frees it when `freeIt` is set (the binary's tail jump to
   helper_free at 0x0010c2b8). Called for each of a boss combat region's hitspheres
   (boss_combat_region_destroy). Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases, the same. */
Hitsphere::~Hitsphere()
{
}

/* ==== 0x0010F4D0  (file offset 0x0F4D0)  hitsphere_take_hit ========================================== */
/* GUESS: names. A boss hitsphere is hit (HitsphereVtbl slot 2, takeHit): a spell (playerState 0 - 2)
   within 4.5 of it (squared, in the plane: planar_distance_squared from its position; the binary also
   stores z where a seventh argument would go) deals damage * field_10, a swing within it damage *
   field_0c, else 0. Without doHitBoss and doMagicHitBoss the hitsphere itself takes it, while its own
   health (field_14) is above 0: a secondary one drops items (unless noBallsOnMagic / noBallsOnHit) along
   its entity's heading; at or below 0 its health is 0, it runs its object script 0x397714A4 and is in
   state 8 (field_44), else it runs 0x0B7E4D24 (the binary's tail jump at 0x0010f844). Otherwise the boss
   (the region's first hitsphere) takes it, when both its health and the damage are above 0: at or below 0
   its health is 0, it plays animations[6], this one runs 0x397714A4 and is in state 8, the boss in 3 and
   the HUD's target gauge is hidden; else the boss plays animations[3] (when there is one) or for a spell
   with doMagicHitBoss animations[4], for a swing without it animations[5], in state 7. Then (unless
   noBallsOnMagic / noBallsOnHit) items drop along the boss's heading + 180.0 (item_drops_spawn, from its
   target's position, with its drop settings). Verified against the binary under emulation (unicorn,
   callees stubbed): 3,000 cases, the same. */
void Hitsphere::takeHit(float damage, float x, float y, uint32 z, int32 playerState)
{
  float position[3];
  float distance;
  double squared;
  float amount = 0;
  float heading;
  int32 magic = 0;
  Hitsphere *boss;

  distance = planarDistanceSquared(this->position[0], this->position[1], this->position[2], x, y);
  if (playerState == 0 || playerState == 1 || playerState == 2) {
    squared = (double)distance;
    if (((squared <= DOUBLE_4_POINT_5))) {
      amount = (damage * field_10);
      magic = 1;
    }
  }
  else {
    squared = (double)distance;
    if (((squared <= DOUBLE_4_POINT_5)))
      amount = (damage * field_0c);
  }
  if (doHitBoss == 0 && doMagicHitBoss == 0) {
    if (!((field_14 > 0)))
      return;
    field_14 = (field_14 - amount);
    if (secondary != 0 && (magic ? noBallsOnMagic : noBallsOnHit) == 0) {
      heading = ((MotionEntity *)entity)->getHeading();
      target->getPosition(position);
      owner->itemDrops->spawn(position[0], position[1], position[2], heading, dropSignX, dropSignY, dropSpread, dropMinimum, dropHeadingOffset);
    }
    if (((field_14 <= 0))) {
      field_14 = 0;
      app->context->runObjectScript(((LevelObject *)entity)->nameId, 0x397714A4);
      field_44 = 8;
    }
    else
      app->context->runObjectScript(((LevelObject *)entity)->nameId, 0x0B7E4D24);
    return;
  }
  boss = owner->hitspheres[0];
  if (((boss->field_14 > 0)) &&
      ((amount > 0))) {
    boss->field_14 = (boss->field_14 - amount);
    if (((boss->field_14 <= 0))) {
      boss->field_14 = 0;
      boss->playAnimation(animations[6], 0);
      app->context->runObjectScript(((LevelObject *)entity)->nameId, 0x397714A4);
      field_44 = 8;
      boss->field_44 = 3;
      app->hud->showTargetGauge = 0;
    }
    else if (animations[3] != -1) {
      boss->playAnimation(animations[3], 0);
      boss->field_44 = 7;
    }
    else if (magic) {
      if (doMagicHitBoss != 0) {
        boss->playAnimation(animations[4], 0);
        boss->field_44 = 7;
      }
    }
    else if (doMagicHitBoss == 0) {
      boss->playAnimation(animations[5], 0);
      boss->field_44 = 7;
    }
  }
  if ((magic ? noBallsOnMagic : noBallsOnHit) == 0) {
    heading = (((MotionEntity *)boss->entity)->getHeading() + FLOAT_180);
    target->getPosition(position);
    owner->itemDrops->spawn(position[0], position[1], position[2], heading, dropSignX, dropSignY, dropSpread, dropMinimum, dropHeadingOffset);
  }
}

/* ==== 0x0010FFDC  (file offset 0x0FFDC)  planar_distance_squared ===================================== */
/* GUESS: name. The squared distance between two points in the plane of their first two coordinates: (x1 -
   x2)^2 + (y1 - y2)^2, as float_add(dy*dy, dx*dx) (the add is a tail jump at 0x0011002c). z1 (r3) and the
   object are not read; callers pass the first point's third coordinate and the entity the points belong
   to. Ghidra listed float_add's body here. Verified against the binary under emulation (unicorn, callees
   stubbed): 961 cases, the same. */
float Hitsphere::planarDistanceSquared(float x1, float y1, float z1, float x2, float y2)
{
  float dx = (x1 - x2);
  float dy = (y1 - y2);

  dx = (dx * dx);
  return ((dy * dy) + dx);
}

/* ==== 0x00113490  (file offset 0x13490)  hitsphere_get_player_point ================================== */
/* GUESS: names. The point a boss's hitsphere aims at: the player character's position less
   PLAYER_POINT_OFFSET (0, 0.25, 0) turned by the player's heading (motion_entity_rotate_by_heading),
   GUESS: a little in front of or behind the player. The hitsphere's update hitsphere_update stores it in
   playerPoint every frame. Verified against the binary under emulation (unicorn, callees stubbed): 3,000
   cases, the same. */
void Hitsphere::getPlayerPoint(float *point)
{
  Character *player = ((Game *)app->pGame)->character;
  float position[3];
  float offset[3];

  ((LevelObject *)player)->getPosition(position);
  offset[0] = PLAYER_POINT_OFFSET[0];
  offset[1] = PLAYER_POINT_OFFSET[1];
  offset[2] = PLAYER_POINT_OFFSET[2];
  ((MotionEntity *)player)->rotateByHeading(offset);
  point[0] = (position[0] - offset[0]);
  point[1] = (position[1] - offset[1]);
  point[2] = (position[2] - offset[2]);
}

/* ==== 0x00114C00  (file offset 0x14C00)  hitsphere_reset ============================================= */
/* GUESS: names. The hitsphere's reset (vtable slot 0; from the boss combat region): defaults, then its
   entity's node's user parameters: floats radius (0x2F1AAC89), field_0c, field_10 (1.0 by default),
   field_14, field_18, ints field_84, field_8c, field_9c, field_94 (-1 by default for the last two) and the
   drop's sides (dropSignX '0kRY', dropSignY 0x39E539EA), floats dropSpread, dropMinimum, dropHeadingOffset
   (item_drops_spawn); its target is the object its text 0x0AFEF300 names (string_hash, game_find_object;
   the text freed), else its entity. Its animations are looked up by user id (animations_find; farAnimation
   falls back on nearAnimation), its flags from its node's tags (node_has_tag: rotToCharacter, also set by
   switchTargets, doHitBoss, doMagicHitBoss, switchTargets, noBallsOnMagic, noBallsOnHit). The first
   hitsphere (not secondary) also picks its marker (boss_combat_region_pick_marker, field_80), clears
   field_44 and copies field_84 to field_88. Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases, the same. */
void Hitsphere::reset()
{
  char *text;
  ISwerveObject *node;

  radius = 0;
  field_0c = 1.0f;
  field_10 = 1.0f;
  field_14 = 0;
  field_18 = 0;
  field_9c = -1;
  field_84 = 0;
  field_a0 = -1;
  field_94 = -1;
  field_98 = 0;
  node = ((LevelObject *)entity)->node;
  app->context->userParameterGetFloat(node, 0x2F1AAC89, &radius);
  app->context->userParameterGetFloat(node, 0x3D9EB884, &field_0c);
  app->context->userParameterGetFloat(node, 0x3CCB2BC1, &field_10);
  app->context->userParameterGetFloat(node, 0x2E46DCB0, &field_14);
  app->context->userParameterGetFloat(node, 0x13ADA166, &field_18);
  app->context->userParameterGetInt(node, 0x3F01176F, &field_84);
  app->context->userParameterGetInt(node, 0x3D388F5A, &field_8c);
  app->context->userParameterGetInt(node, 0x2345879A, &field_9c);
  app->context->userParameterGetInt(node, 0x01337FE6, &field_94);
  app->context->userParameterGetInt(node, FOUR_CHARACTER_TAG_0KRY, &dropSignX);
  app->context->userParameterGetInt(node, 0x39E539EA, &dropSignY);
  app->context->userParameterGetFloat(node, 0x3975D3E2, &dropSpread);
  app->context->userParameterGetFloat(node, 0x143E4B90, &dropMinimum);
  app->context->userParameterGetFloat(node, 0x1D6B0C6A, &dropHeadingOffset);
  target = (LevelObject *)0x0;
  text = (char *)0x0;
  app->context->userParameterGetText2(node, 0x0AFEF300, &text);
  if (text != (char *)0x0) {
    target = ((Game *)app->pGame)->findObject(app->context->stringHash(text));
    if (text != (char *)0x0) {
      (*g_pHelperFuncs->free)(text);
      text = (char *)0x0;
    }
  }
  if (target == (LevelObject *)0x0)
    target = (LevelObject *)entity;
  nearAnimation = app->animations->find(0x25B1F018);
  farAnimation = app->animations->find(0x0085100C);
  if (farAnimation == -1)
    farAnimation = nearAnimation;
  randomAnimation = app->animations->find(0x06110A54);
  animations[2] = app->animations->find(0x2B8AB074);
  animations[0] = app->animations->find(0x22FC52E2);
  animations[8] = app->animations->find(0x3F185CDD);
  animations[1] = app->animations->find(0x063765F8);
  animations[4] = app->animations->find(0x27BD4923);
  animations[5] = app->animations->find(0x301CA7B2);
  animations[3] = app->animations->find(0x31C58CC3);
  animations[6] = app->animations->find(0x384A929A);
  animations[7] = app->animations->find(0x139B6934);
  rotToCharacter = app->context->nodeHasTag(node, STRING_ROTTOCHARACTER);
  doHitBoss = app->context->nodeHasTag(node, STRING_DOHITBOSS);
  doMagicHitBoss = app->context->nodeHasTag(node, STRING_DOMAGICHITBOSS);
  switchTargets = app->context->nodeHasTag(node, STRING_SWITCHTARGETS);
  noBallsOnMagic = app->context->nodeHasTag(node, STRING_NOBALLSONMAGIC);
  noBallsOnHit = app->context->nodeHasTag(node, STRING_NOBALLSONHIT);
  if (switchTargets != 0)
    rotToCharacter = 1;
  field_b4 = 0;
  if (secondary == 0) {
    field_80 = owner->pickMarker();
    field_44 = 0;
    field_88 = field_84;
  }
}

/* ==== 0x0011CBC4  (file offset 0x1CBC4)  hitsphere_play_animation ==================================== */
/* GUESS: names. Plays animation `index` (`loop` set: looping) on the boss hitsphere: nothing when that one
   already loops; else its current one is stopped at once (animations_stop) and the new one started
   (animations_play) and remembered. The same code as enemy_play_animation, for a hitsphere. Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void Hitsphere::playAnimation(int32 index, int32 loop)
{
  if (animation == index && loop != 0)
    return;
  app->animations->stop(animation, 1);
  app->animations->play(index, loop);
  animation = index;
}

/* ==== 0x0011CEAC  (file offset 0x1CEAC)  hitsphere_react ============================================= */
/* GUESS: names. A hitsphere's reaction to a hit: runs its entity's script 0x262A32C2
   (app_context_run_object_script) and plays one of its animations (hitsphere_play_animation, not looping):
   on an odd random number (random_floats, times 1000, float_to_int, % 2) randomAnimation (the binary's
   tail jump at 0x0011cf38); otherwise, or without one, nearAnimation when the player's point is within 5.0
   of it in x and y (float_subtract, vector_length; float_compare_less), else farAnimation; nothing when
   the one picked is -1 (a far point without farAnimation, or no near one either). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same.
   */
void Hitsphere::react()
{
  float *random;
  int32 odd;
  float offset[3];
  float distance;

  random = app->context->randomFloats(1);
  odd = (int32)(random[0] * FLOAT_1000) % 2;
  (*g_pHelperFuncs->free)(random);
  if (odd < 0)
    odd = -odd;
  app->context->runObjectScript(((LevelObject *)entity)->nameId, 0x262A32C2);
  if (odd != 0 && randomAnimation != -1) {
    playAnimation(randomAnimation, 0);
    return;
  }
  offset[0] = 0;
  offset[1] = 0;
  offset[2] = 0;
  offset[0] = (playerPoint[0] - position[0]);
  offset[1] = (playerPoint[1] - position[1]);
  distance = app->context->vectorLength(offset);
  if ((distance < 0))
    distance = -distance;
  if (((distance <= FLOAT_5)) && nearAnimation != -1)
    playAnimation(nearAnimation, 0);
  else if (farAnimation != -1)
    playAnimation(farAnimation, 0);
}

/* ==== 0x00121C6C  (file offset 0x21C6C)  hitsphere_update ============================================ */
/* GUESS: names. One update of a boss hitsphere (its vtable slot 1; boss_combat_region_update, for those
   whose entity is visible; `now` and `elapsed` in ms). It takes the player's point
   (hitsphere_get_player_point) and its entity's position; a secondary hitsphere does nothing more. The
   first one runs a state machine (field_44) moving the boss between its region's markers (field_80 the
   marker): 0 idles there (animations[0] looping) while field_88 counts down from field_84, turning to face
   the player when rotToCharacter is set (direction_to, wrap_angle, motion_entity_start_turn at field_118 *
   1000), and reacts (hitsphere_react; field_a0 the time, aee_GetTimeMS) when it runs out or leaves when
   its marker is hidden (animations_stop); 1 waits for its animation to end (animations_get_state 4; during
   randomAnimation, field_9c ms after field_a0, it throws at the player, boss_combat_region_throw), then
   either idles again (field_90 moves left) or picks the next marker (boss_combat_region_pick_marker),
   faces it (or flips rotToCharacter with switchTargets) or plays animations[7], and goes to 4 or, waiting
   field_94 ms with animations[8], 10; 4, 9 (5000 ms with no speed) and 10 place it at the marker
   (boss_combat_region_place_hitsphere) and go to 2 with animations[1]; 2 turns to the marker's heading
   once it stops moving (motion_entity_turn) and goes to 5; 5 plays animations[2] when the marker's node
   has the tag "playArriveAnim" (node_has_tag), runs the marker's script 0x1A5C2C12
   (app_context_run_object_script) unless it switches targets while facing the player, and goes to 6, which
   restarts the idle (field_90 from field_8c, field_88 from field_84 plus the animation's duration) in 0; 3
   runs its entity's script 0x397714A4 and goes to 8, which does nothing; 7 counts field_88 down and
   returns to 0 once the animation ends. animations[1] is stopped (hitsphere_play_animation -1) when it is
   playing in 1, 3, 4 and 5 (5 also animations[8]). The binary returns its first argument (restored with
   the registers). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the
   same. */
void Hitsphere::update(int32 now, int32 elapsed)
{
  MotionEntity *entity;
  LevelObject *marker;
  float position[3];
  float angle;
  float heading;
  int32 done;

  getPlayerPoint(playerPoint);
  ((LevelObject *)this->entity)->getPosition(this->position);
  if (secondary != 0)
    return;
  entity = (MotionEntity *)this->entity;
  switch (field_44) {
  case 0:
    if (field_88 == field_84)
      playAnimation(animations[0], 1);
    else {
      if (field_88 <= 0) {
        react();
        field_a0 = (*g_pHelperFuncs->aee_GetTimeMS)();
        field_44 = 1;
      }
      else if (rotToCharacter != 0) {
        angle = (app->context->directionTo(this->position[0], this->position[1], playerPoint[0], playerPoint[1]) - entity->heading);
        if (!((angle == 0))) {
          app->context->wrapAngle(&angle);
          entity->startTurn(angle, (entity->field_118 * FLOAT_1000));
        }
      }
      if (owner->markers[field_80]->isVisible() == 0) {
        field_90 = 0;
        app->animations->stop(animation, 1);
        field_44 = 1;
      }
    }
    field_88 = field_88 - elapsed;
    break;
  case 1:
    done = animation == -1;
    if (!done && animation == animations[1]) {
      playAnimation(-1, 0);
      done = animation == -1;
    }
    if (!done)
      done = animation == animations[0] ||
             app->animations->getState(animation) == 4;
    if (!done) {
      if (field_a0 > 0 && animation == randomAnimation &&
          (int32)(*g_pHelperFuncs->aee_GetTimeMS)() - field_a0 >= field_9c) {
        owner->throwHitsphere(this, playerPoint[0], playerPoint[1], playerPoint[2]);
        field_a0 = -1;
      }
      break;
    }
    field_90 = field_90 - 1;
    if (field_90 > 0) {
      field_88 = field_84;
      field_44 = 0;
      break;
    }
    field_80 = owner->pickMarker();
    owner->markers[field_80]->getPosition(position);
    heading = app->context->directionTo(this->position[0], this->position[1], position[0], position[1]);
    if (animations[7] != -1) {
      app->animations->setSpeed(animations[7], 1.0f);   /* 1.0f */
      playAnimation(animations[7], 0);
    }
    else if (switchTargets != 0)
      rotToCharacter =
          (uint32)rotToCharacter <= 1 ? 1 - rotToCharacter : 0;
    else if (!((heading == 0)) &&
             !(((*entity->speeds) == 0)) &&
             rotToCharacter != 0) {
      angle = (heading - entity->heading);
      app->context->wrapAngle(&angle);
      entity->startTurn(angle, (entity->field_118 * FLOAT_1000));
    }
    if (field_94 <= 0)
      field_44 = 4;
    else {
      field_98 = field_94;
      playAnimation(animations[8], 1);
      field_44 = 10;
    }
    break;
  case 2:
    marker = owner->markers[field_80];
    if (entity->moving != 0) {
      if (marker->isVisible() == 0)
        field_44 = 1;
      break;
    }
    angle = (((MotionEntity *)marker)->heading - entity->heading);
    if (rotToCharacter == 0) {
      if ((((*entity->speeds) == 0)) &&
          switchTargets == 0)
        entity->turn(angle);
      else
        entity->startTurn(angle, (entity->field_118 * FLOAT_1000));
    }
    if (animations[7] != -1) {
      entity->turn(angle);
      app->animations->setSpeed(animations[7], FLOAT_MINUS_1);
      playAnimation(animations[7], 0);
    }
    field_44 = 5;
    break;
  case 3:
    done = animation == -1;
    if (!done && animation == animations[1]) {
      playAnimation(-1, 0);
      done = animation == -1;
    }
    if (!done && app->animations->getState(animation) != 4)
      break;
    app->context->runObjectScript(((LevelObject *)entity)->nameId, 0x397714A4);
    field_44 = 8;
    break;
  case 4:
    if (animation != -1 && animation == animations[1])
      playAnimation(-1, 0);
    if (entity->turning != 0)
      break;
    if (animation != -1 && animation != animations[0] &&
        app->animations->getState(animation) != 4)
      break;
    if ((((*entity->speeds) == 0))) {
      owner->placeHitsphere(this, field_80);
      field_b4 = INTEGER_5000;
      field_44 = 9;
      break;
    }
    owner->placeHitsphere(this, field_80);
    if (animations[1] != -1)
      playAnimation(animations[1], 1);
    field_44 = 2;
    break;
  case 5:
    if (animation != -1 &&
        (animation == animations[1] ||
         animation == animations[8]))
      playAnimation(-1, 0);
    if (entity->turning != 0)
      break;
    if (animation != -1 &&
        app->animations->getState(animation) != 4)
      break;
    marker = owner->markers[field_80];
    if (app->context->nodeHasTag((ISwerveObject *)marker->node, STRING_PLAYARRIVEANIM) != 0)
      playAnimation(animations[2], 0);
    if (switchTargets == 0 || rotToCharacter == 0) {
      marker = owner->markers[field_80];
      app->context->runObjectScript(marker->nameId, 0x1A5C2C12);
    }
    field_44 = 6;
    break;
  case 6:
    field_90 = field_8c;
    field_88 = field_84;
    if (animation != -1 &&
        app->animations->getState(animation) != 4)
      field_88 =
          app->animations->getDuration(animation) + field_88;
    field_44 = 0;
    break;
  case 7:
    field_88 = field_88 - elapsed;
    if (animation != -1 &&
        app->animations->getState(animation) != 4)
      break;
    field_44 = 0;
    playAnimation(animations[0], 1);
    if (switchTargets == 0 &&
        (((*entity->speeds) == 0))) {
      field_90 = field_90 - 1;
      field_88 = field_84;
    }
    break;
  case 9:
    if (field_b4 > 0) {
      field_b4 = field_b4 - elapsed;
      if (field_b4 < 0)
        field_b4 = 0;
    }
    if (field_b4 != 0)
      break;
    owner->placeHitsphere(this, -1);
    if (animations[1] != -1)
      playAnimation(animations[1], 1);
    field_44 = 2;
    break;
  case 10:
    if (entity->turning != 0)
      break;
    field_98 = field_98 - elapsed;
    if (field_98 > 0)
      break;
    owner->placeHitsphere(this, field_80);
    if (animations[1] != -1)
      playAnimation(animations[1], 1);
    field_44 = 2;
    break;
  }
}

