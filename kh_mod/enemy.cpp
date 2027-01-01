/* enemy.cpp - Enemy */
#include "kh_mod.hpp"

/* ==== 0x0010B230  (file offset 0x0B230)  enemy_create ================================================ */
/* GUESS: name. Creates (when enemy is 0: allocates 0x280 bytes) the enemy number `number` of a region, of
   the given type, waiting to appear (state 1001). Verified against the binary under emulation (unicorn,
   callees stubbed): 869 cases, the same. */
Enemy::Enemy(int32 number, CombatRegion *region, int32 type)   /* 0x280 bytes */
{
  field_20 = 0;
  this->number = number;
  field_24 = 0;
  field_28 = 0;
  this->region = region;
  walkAway = 0;
  animation = -1;
  this->type = type;
  field_270 = 1;
  state = INTEGER_1001;
                    /* helper[48] void * GetAppInstance(void)  (AEEHelperFuncs +0xc0, via *(base-4))
                        */
  app = (KHApp *)(*g_pHelperFuncs->GetAppInstance)();
  setTarget(4);
  resetStates();
}

/* ==== 0x0010C720  (file offset 0x0C720)  enemy_destroy =============================================== */
/* GUESS: name. An enemy's destructor: puts back its class's vtable (0x00101680, as enemy_create does; it
   owns nothing to release) and frees it when `freeIt` is set (the binary's tail jump to helper_free at
   0x0010c730). Called for each of a combat region's enemies (combat_region_destroy). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
Enemy::~Enemy()
{
}

/* ==== 0x0010D56C  (file offset 0x0D56C)  enemy_leap_attack =========================================== */
/* GUESS: names. An enemy's leap attack (its fourth action sequence, actionSteps[3]; enemy_turn's
   attack), for types 1, 3, 7, 8 and 11; types 2, 4, 5, 6 and 10 swing instead (enemy_swing_attack's result
   is returned), type 9 returns 1 at once, others 0. In 0xce it aims at the player's point
   (enemy_get_player_point): from its model's position (field_20, kept in leapStart) the leap's speed per
   ms is 0.7 of the way in 800 ms (walk), it turns to face the player (direction_to + 180, less its
   heading, wrap_angle, motion_entity_start_turn at 1.0) and plays animations[2] once; 0xcd waits 200 ms
   (leapUntil), then gives the leap 800 ms (600 for type 7, 1100 for type 11); 0x66 moves its model along
   the leap (leapStart + walk * the ms gone; its height kept) until leapUntil, then hits the player if near
   (enemy_hit_player_if_near with field_ec), goes back to 0x65 and returns 1; 0x65 runs enemy_attack_step
   and goes to 0xce when it returns non-zero. The 180.0 is made from the 800.0 literal (FLOAT_800 -
   0x01140000). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with
   the others of its round, the same. */
int32 Enemy::leapAttack(int32 now)
{
  float point[3];
  float angle;
  float elapsed;
  float y;
  int32 type = this->type;
  int32 result = 0;

  switch (type) {
  case 2: case 4: case 5: case 6: case 10:
    result = swingAttack(now);
    break;
  case 9:
    result = 1;
    break;
  case 1: case 3: case 7: case 8: case 11:
    if (actionSteps[3] == 0x65) {
      if (attackStep(now) != 0)
        actionSteps[3] = 0xce;
    }
    else if (actionSteps[3] == 0x66) {
      if (leapUntil <= now) {
        actionSteps[3] = 0x65;
        hitPlayerIfNear(field_ec);
        result = 1;
      }
      else {
        elapsed = (float)(800 - (leapUntil - now));
        y = ((walk[1] * elapsed) + leapStart[1]);
        ((LevelObject *)field_20)->setPosition(((walk[0] * elapsed) + leapStart[0]), y, leapStart[2]);
      }
    }
    else if (actionSteps[3] == 0xcd) {
      if (leapUntil <= now) {
        leapUntil = now + 800;
        if (type == 7)
          leapUntil = now + 600;
        else if (type == 11)
          leapUntil = now + 800 + 300;
        actionSteps[3] = 0x66;
      }
    }
    else if (actionSteps[3] == 0xce) {
      getPlayerPoint(point);
      ((LevelObject *)field_20)->getPosition(leapStart);
      walk[0] =
          (((point[0] - leapStart[0]) * FLOAT_0_POINT_7) / FLOAT_800);
      walk[1] =
          (((point[1] - leapStart[1]) * FLOAT_0_POINT_7) / FLOAT_800);
      angle = (app->context->directionTo(point[0], point[1], leapStart[0], leapStart[1]) + 180.0f);   /* 180.0f */
      angle = (angle - ((MotionEntity *)field_20)->getHeading());
      app->context->wrapAngle(&angle);
      ((MotionEntity *)field_20)->startTurn(angle, 1.0f);   /* 1.0f */
      playAnimation(animations[2], 0);
      leapUntil = now + 200;
      actionSteps[3] = 0xcd;
    }
    break;
  }
  return result;
}

/* ==== 0x0010D7C4  (file offset 0x0D7C4)  enemy_swing_attack ========================================== */
/* GUESS: names. An enemy's swing attack (its third action sequence, actionSteps[2]; enemy_leap_attack's
   types 2, 4, 5, 6 and 10), for types 1 - 8, 10 and 11 (others return 0). In 0xce it turns to face the
   player's point (direction_to + 180, less its heading, wrap_angle, motion_entity_start_turn at 1.0) and
   plays animations[1] once, which ends the swing (attackUntil: its duration, animations_get_duration; 1000
   ms less for type 11); 0xcc hits the player if near (enemy_hit_player_if_near with field_f0) once less
   than 500 ms are left; 0x66 waits for attackUntil, then goes back to 0x65 and returns 1; 0x65 runs
   enemy_attack_step and goes to 0xce when it returns non-zero. Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
int32 Enemy::swingAttack(int32 now)
{
  float point[3];
  float position[3];
  float angle;
  int32 duration;
  int32 result = 0;

  if (0 < type && type <= 11 && type != 9) {
    if (actionSteps[2] == 0x65) {
      if (attackStep(now) != 0)
        actionSteps[2] = 0xce;
    }
    else if (actionSteps[2] == 0x66) {
      if (attackUntil <= now) {
        actionSteps[2] = 0x65;
        result = 1;
      }
    }
    else if (actionSteps[2] == 0xcc) {
      if (attackUntil - now < 500) {
        hitPlayerIfNear(field_f0);
        actionSteps[2] = 0x66;
      }
    }
    else if (actionSteps[2] == 0xce) {
      getPlayerPoint(point);
      ((LevelObject *)field_20)->getPosition(position);
      angle = (app->context->directionTo(point[0], point[1], position[0], position[1]) + FLOAT_180);
      angle = (angle - ((MotionEntity *)field_20)->getHeading());
      app->context->wrapAngle(&angle);
      ((MotionEntity *)field_20)->startTurn(angle, 1.0f);   /* 1.0f */
      playAnimation(animations[1], 0);
      duration = app->animations->getDuration(animations[1]);
      attackUntil = duration + now;
      if (type == 11)
        attackUntil = duration + now - 1000;
      actionSteps[2] = 0xcc;
    }
  }
  return result;
}

/* ==== 0x0010D95C  (file offset 0x0D95C)  enemy_near_attack =========================================== */
/* GUESS: names. An enemy's close attack (its third action sequence, actionSteps[2]; enemy_hopper_turn's
   attack, type 2 with its object field_2c). In 0x65 it plays animations[1] looping and returns 1 while the
   player's point (enemy_get_player_point) is farther than 4.0 (planar_distance_squared_2 > 16.0); near,
   field_2c is hidden, put at its model's (field_20's) position, both turned to face the player
   (direction_to + 180, motion_entity_set_heading), its model shown, field_2c pitched 10 and shown,
   animations[6] played once (animations_play) and the attack given 1500 ms (attackUntil); 0xcc hits the
   player if near (enemy_hit_player_if_near with field_f0) once less than 1000 ms are left; 0x66 waits for
   attackUntil, plays animations[0] looping, hides field_2c, goes back to 0x65 and returns 1. Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round,
   the same. */
int32 Enemy::nearAttack(int32 now)
{
  float point[3];
  float position[3];
  float distance;
  float heading;
  int32 result = 0;

  if (actionSteps[2] == 0x65) {
    playAnimation(animations[1], 1);
    getPlayerPoint(point);
    ((LevelObject *)field_20)->getPosition(position);
    distance = planarDistanceSquared2(point[0], point[1], point[2], position[0], position[1]);
    if (((distance > FLOAT_16)))
      result = 1;
    else {
      field_2c->setVisible(0);
      field_2c->setPosition(position[0], position[1], position[2]);
      heading = (app->context->directionTo(point[0], point[1], position[0], position[1]) + FLOAT_180);
      ((MotionEntity *)field_2c)->setHeading(heading);
      ((MotionEntity *)field_20)->setHeading(heading);
      ((LevelObject *)field_20)->setVisible(1);
      ((MotionEntity *)field_2c)->setPitch(FLOAT_10);
      field_2c->setVisible(1);
      app->animations->play(animations[6], 0);
      attackUntil = now + 1500;
      actionSteps[2] = 0xcc;
    }
  }
  else if (actionSteps[2] == 0x66) {
    if (attackUntil <= now) {
      playAnimation(animations[0], 1);
      field_2c->setVisible(0);
      actionSteps[2] = 0x65;
      result = 1;
    }
  }
  else if (actionSteps[2] == 0xcc) {
    if (attackUntil - now < 1000) {
      hitPlayerIfNear(field_f0);
      actionSteps[2] = 0x66;
    }
  }
  return result;
}

/* ==== 0x0010EB74  (file offset 0x0EB74)  enemy_end_attack ============================================ */
/* GUESS: names. Ends an enemy's attack, by its type; 1 once it is back to its idle animation
   (animations[0] looping), else 0. Type 1, on its action sequence (actionSteps[0]): at 0x65 with field_20
   still apart from field_28 the step 0x66 starts (animation actionAnimations[2] once, 500 ms,
   actionUntil[0]); at 0x65 otherwise, done; at 0x66, once the time is up, the model is swapped back
   (enemy_swap_model 0), the region's attack token given back (combat_region_release_attack_token),
   actionAnimations[0] loops and the step returns to 0x65: done. Types 5 and 8 play field_64 once at speed
   1.0 (field_68 marks it started) and are done when it has finished (animations_get_state 4); the other
   types 2 - 11 are done at once; type 0 and others never. Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases, the same. */
int32 Enemy::endAttack(int32 now)
{
  int32 done;

  done = 0;
  switch (type) {
  case 0:
    break;
  case 1:
    if (actionSteps[0] == 0x65) {
      if (field_20 == field_28)
        done = 1;
      else {
        actionUntil[0] = now + 500;
        playAnimation(actionAnimations[2], 0);
        actionSteps[0] = 0x66;
      }
    }
    else if (actionSteps[0] == 0x66 && actionUntil[0] <= now) {
      swapModel(0);
      region->releaseAttackToken();
      app->animations->play(actionAnimations[0], 1);
      actionSteps[0] = 0x65;
      done = 1;
    }
    break;
  case 5:
  case 8:
    if (field_68 == 0) {
      field_68 = 1;
      app->animations->setSpeed(field_64, 1.0f);
      playAnimation(field_64, 0);
    }
    else if (app->animations->getState(field_64) == 4) {
      playAnimation(animations[0], 1);
      done = 1;
    }
    break;
  case 2:
  case 3:
  case 4:
  case 6:
  case 7:
  case 9:
  case 10:
  case 11:
    playAnimation(animations[0], 1);
    done = 1;
    break;
  }
  return done;
}

/* ==== 0x0010F058  (file offset 0x0F058)  enemy_dying_step ============================================ */
/* GUESS: names. A dying enemy's step (state 1003, enemy_update), its sixth action sequence
   (actionSteps[5]). Type 1: in 0x65, with its attacking model shown (field_20 != field_28) the death
   effect field_70 appears at field_134's position, field_27c higher (with the effects' sound 2 when the
   sound is on) and plays animations[5], then 0x66; with its own model it is done at once. In 0x66 it waits
   for enemy_end_attack, then hides field_70 and is back in 0x65. Other types: in 0x65 it plays
   animations[3] looping, the effect appears at its model's position, 0.5 + field_27c higher, plays
   animations[5], for 500 ms (dyingUntil) in 0x66; after that it is hidden and back in 0x65. When done the
   player gets the region's experience (CombatRegion.field_120; progress_add_experience) and it returns 1
   (enemy_end_attack's result for type 1), else 0. Verified against the binary under emulation (unicorn,
   callees stubbed): 3,000 cases, the same. */
int32 Enemy::dyingStep(int32 now)
{
  float position[3];
  int32 done = 0;

  if (type == 1) {
    if (actionSteps[5] == 0x65) {
      if (field_20 == field_28)
        done = 1;
      else {
        if (app->progress->soundVolume > 0 && app->effects != (SoundSet *)0x0)
          app->effects->play(2);
        field_134->getPosition(position);
        position[2] = (position[2] + field_27c);
        field_70->setPosition(position[0], position[1], position[2]);
        field_70->setVisible(1);
        app->animations->play(animations[5], 0);
        actionSteps[5] = 0x66;
        return 0;
      }
    }
    else {
      if (actionSteps[5] != 0x66)
        return 0;
      done = endAttack(now);
      if (done == 0)
        return 0;
      field_70->setVisible(0);
      actionSteps[5] = 0x65;
    }
  }
  else if (actionSteps[5] == 0x65) {
    playAnimation(animations[3], 1);
    ((LevelObject *)field_20)->getPosition(position);
    position[2] = ((field_27c + 0.5f) + position[2]);
    field_70->setPosition(position[0], position[1], position[2]);
    field_70->setVisible(1);
    app->animations->play(animations[5], 0);
    dyingUntil = now + 500;
    actionSteps[5] = 0x66;
    return 0;
  }
  else {
    if (actionSteps[5] != 0x66 || dyingUntil >= now)
      return 0;
    field_70->setVisible(0);
    actionSteps[5] = 0x65;
    done = 1;
  }
  app->progress->addExperience(region->field_120);
  return done;
}

/* ==== 0x0010F2E8  (file offset 0x0F2E8)  enemy_take_hit ============================================== */
/* GUESS: names. The enemy's take-hit method (EnemyVtbl slot 5; combat_region_hit_enemies, for every enemy
   of the region). A hit is ignored in player state 7 by an enemy with ignoresState7 (type 9), when the player
   does not face the enemy (see FIXED below), out of range
   (the planar squared distance from the attack's point not below 1.0; `z` is stored for
   planar_distance_squared_2 at sp+8 but not read) and while hitCooldownLeft runs. A full hit (type 2, an
   ordinary swing, targetNumber 0, while field_88 is 2005 - 2008, or any hit on an enemy with alwaysHurt)
   takes `damage` off its health (not below 0), shows its health in the HUD's target gauge, resets its
   states (enemy_reset_states), puts field_88 in 2004 (the recoil) and starts the cool-down (hitCooldown
   ms). Otherwise a targeted strike on this enemy (targetNumber == number) only takes the damage off. The binary has the full hit twice (0x0010f3d8, 0x0010f464
   for type 2), the last two stores swapped. Returns the health (a float's bits) on every path; Ghidra's
   64-bit return was a leftover r1.
   FIXED (GAME_BUGS.md, "The enemies' facing check does nothing"): the binary computed the direction from
   the player's point to the enemy (direction_to, 0x0010f334), the player's heading (0x0010f344) and two
   `% 360` of which only the divide checks are left, and used none of them, so every enemy in range was
   hit whichever way the player faced. Here the hit needs the player to face the enemy: that direction
   minus the heading, wrapped, within FLOAT_HIT_FACING_ANGLE either side (the form of
   level_object_update_trigger's facing test). GUESS: the limit, 90 degrees; the binary has no value for
   it. Combat is harder than in the original for it: an enemy behind the player is not hit. Differs from
   the binary since. */
float Enemy::takeHit(int32 targetNumber, float damage, float x, float y, float z, int32 playerState)
{
  float distance;
  float angle;                    /* how far the enemy is from straight ahead of the player, degrees */

  if (playerState == 7 && ignoresState7 != 0)
    return health;
  angle = app->context->directionTo(playerPoint[0], playerPoint[1], position[0], position[1]);
  angle = (angle - ((MotionEntity *)((Game *)app->pGame)->character)->getHeading());
  app->context->wrapAngle(&angle);
  if (angle > FLOAT_HIT_FACING_ANGLE || angle < (-FLOAT_HIT_FACING_ANGLE))
    return health;
  distance = planarDistanceSquared2(position[0], position[1], position[2], x, y);
  if (!((distance < 1.0f)) || hitCooldownLeft > 0)
    return health;
  if (type == 2 || (targetNumber == 0 && field_88 >= 2005 && field_88 <= 2008) ||
      alwaysHurt != 0) {
    health = (health - damage);
    if ((health < 0))
      health = 0;
    app->hud->targetHealth = (int32)health;
    app->hud->targetMaximumHealth = (int32)region->enemyMaximumHealth;
    resetStates();
    field_88 = INTEGER_2004;
    hitCooldownLeft = hitCooldown;
  }
  else if (number == targetNumber) {
    health = (health - damage);
    if ((health < 0))
      health = 0;
  }
  return health;
}

/* ==== 0x0010FA50  (file offset 0x0FA50)  enemy_wait ================================================== */
/* GUESS: name. A one-shot wait of `duration` ms, called once per update with the current time: the first
   call (waitState 5001) sets waitUntil = now + duration and returns 0; later calls return 0 until now
   reaches waitUntil, and then 1, with waitState back to 5001 for the next wait. Used by enemy_update (1000
   ms in state 1004) and the enemy behaviours enemy_hopper_turn (2000 ms) and enemy_turn (1500 ms).
   Verified against the binary under emulation (unicorn, callees stubbed): 766 cases, the same. */
int32 Enemy::wait(int32 now, int32 duration)
{
  if (waitState == 5001) {
    waitUntil = now + duration;
    waitState = INTEGER_5002;
  }
  else if (waitState == 5002 && waitUntil <= now) {
    waitState = INTEGER_5001;
    return 1;
  }
  return 0;
}

/* ==== 0x00110030  (file offset 0x10030)  planar_distance_squared_2 =================================== */
/* GUESS: name. The squared distance between two points in the plane of their first two coordinates: (x1 -
   x2)^2 + (y1 - y2)^2, as float_add(dy*dy, dx*dx) (the add is a tail jump at 0x00110080). z1 (r3) and the
   object are not read; callers pass the first point's third coordinate and the entity the points belong
   to. Ghidra listed float_add's body here. The same code as planar_distance_squared (0x0010FFDC). Verified
   against the binary under emulation (unicorn, callees stubbed): 994 cases, the same. */
float Enemy::planarDistanceSquared2(float x1, float y1, float z1, float x2, float y2)
{
  float dx = (x1 - x2);
  float dy = (y1 - y2);

  dx = (dx * dx);
  return ((dy * dy) + dx);
}

/* ==== 0x00112E84  (file offset 0x12E84)  enemy_fit_walk ============================================== */
/* GUESS: names. Fits the enemy's walk (walk, from walkStart) to what its region allows, by halving: while
   either half of the step is larger than 0.1 (the float compares leave their result in the flags: `bhi` /
   `bhs` / `blo` at 0x00112f58 - 0x00112f88, written after the comma), halves them, and moves the walk's
   end forward when level_object_allows accepts walkStart + walk (at walkStart's height, 0.001 across),
   back when it does not; then steps back once. Returns 0 when the walk is then 0, else whether its end is
   allowed. r1, which Ghidra returned as the high word, is only a register leftover. Called by enemy_roam.
   FIXED (GAME_BUGS.md, "Enemies never walk straight along an axis"): the binary looped only while both
   halves were larger than 0.1, so a walk with one component 0 (four of ENEMY_WALK_DIRECTIONS) never
   entered the loop, was cut to 0 and refused. Here the loop runs while either half is. GUESS: that this is
   what the source meant; enemies now also walk along the axes, which the original never did. Differs from
   the binary since. */
int32 Enemy::fitWalk()
{
  float halfX = walk[0];
  float halfY = walk[1];
  float y;

  while ((((halfX > FLOAT_0_POINT_1)) ||
          ((halfX < (-FLOAT_0_POINT_1)))) ||
         (((halfY > FLOAT_0_POINT_1)) ||
          ((halfY < (-FLOAT_0_POINT_1))))) {
    halfX = (halfX * 0.5f);
    halfY = (halfY * 0.5f);
    y = (walkStart[1] + walk[1]);
    if (((LevelObject *)region)->allows((walkStart[0] + walk[0]), y, walkStart[2], FLOAT_0_POINT_001, FLOAT_0_POINT_001) != 0) {
      walk[0] = (walk[0] + halfX);
      walk[1] = (walk[1] + halfY);
    }
    else {
      walk[0] = (walk[0] - halfX);
      walk[1] = (walk[1] - halfY);
    }
  }
  walk[0] = (walk[0] - halfX);
  walk[1] = (walk[1] - halfY);
  if (((walk[0] == 0)) &&
      ((walk[1] == 0)))
    return 0;
  y = (walkStart[1] + walk[1]);
  return ((LevelObject *)region)->allows((walkStart[0] + walk[0]), y, walkStart[2], FLOAT_0_POINT_001, FLOAT_0_POINT_001) != 0;
}

/* ==== 0x00113524  (file offset 0x13524)  enemy_get_player_point ====================================== */
/* GUESS: names. The point an enemy aims at: the player character's position less ENEMY_PLAYER_POINT_OFFSET
   (0, 0.25, 0; a copy of PLAYER_POINT_OFFSET) turned by the player's heading. The same code as
   hitsphere_get_player_point, with the app at Enemy +0x74. enemy_update stores it in playerPoint every
   frame; six other enemy routines use it for their own aim. Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases, the same. */
void Enemy::getPlayerPoint(float *point)
{
  Character *player = ((Game *)app->pGame)->character;
  float position[3];
  float offset[3];

  ((LevelObject *)player)->getPosition(position);
  offset[0] = ENEMY_PLAYER_POINT_OFFSET[0];
  offset[1] = ENEMY_PLAYER_POINT_OFFSET[1];
  offset[2] = ENEMY_PLAYER_POINT_OFFSET[2];
  ((MotionEntity *)player)->rotateByHeading(offset);
  point[0] = (position[0] - offset[0]);
  point[1] = (position[1] - offset[1]);
  point[2] = (position[2] - offset[2]);
}

/* ==== 0x001136C0  (file offset 0x136C0)  enemy_get_health ============================================ */
/* GUESS: name. The enemy class's slot 6 (+0x18 of VTABLE_00101680): its health (a float, its bits; above 0
   it is alive). Read by combat_region_all_enemies_defeated. Ghidra has no function here (only reached
   through the vtable); written from its disassembly (ldr r0, [r0, #0x3c]; bx lr). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
float Enemy::getHealth()
{
  return health;
}

/* ==== 0x00114A1C  (file offset 0x14A1C)  enemy_hit_player_if_near ==================================== */
/* GUESS: names. An enemy's hit on the player (enemy_leap_attack with field_ec, enemy_swing_attack and
   enemy_near_attack with field_f0 as `reach`): when the point it aims at is below 1.0 (playerPoint[2]) and
   the player's point, from its field_24's position (level_object_get_position), is nearer than `reach`
   (squared, in the plane: planar_distance_squared_2; the binary also stores that position's z where a
   seventh argument would go), the player's character takes the region's damage (CombatRegion.field_11c;
   character_take_hit, the binary's tail jump at 0x00114a88). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
void Enemy::hitPlayerIfNear(float reach)
{
  float position[3];
  float distance;

  if (((playerPoint[2] < 1.0f))) {
    ((LevelObject *)field_24)->getPosition(position);
    distance = planarDistanceSquared2(playerPoint[0], playerPoint[1], playerPoint[2], position[0], position[1]);
    if (((distance < reach)))
      (((Game *)app->pGame)->character)->takeHit(region->field_11c);
  }
}

/* ==== 0x001174AC  (file offset 0x174AC)  enemy_setup_type ============================================ */
/* GUESS: names. The enemy's set-up by type (EnemyVtbl slot 0, `reset`). Defaults: its alive behaviours
   (field_19c enemy_between_turns, field_1a0 enemy_turn), walk pace 450 and range 25.0, field_11c 0.004,
   field_ec 0.5, field_f0 1.75, field_274 1000, hitCooldown 2500 ms, field_278 1, the rest 0. Then by its
   type (field_104; 0 and others keep the defaults and no objects) the user ids of its two models
   (field_24, and field_20 = field_28, game_find_object), of its animations[0] - [4] (animations_find) and
   its floats field_78, field_7c, field_ec, field_f0, field_27c, and for most alwaysHurt and field_108
   (types 2 - 11); type 1 (by its number) its action sequence's animations and field_134; type 2 its ten
   hop spots (hopScripts, their objects' positions in hopSpots), animations[6], the hop behaviours
   (enemy_hop_away, enemy_hopper_turn) and field_2c; types 5 and 8 field_60 / field_64; types 2, 5
   hitCooldown 1500 ms; type 9 ignoresState7, field_278 0. Then: the models' start position
   (startPosition), enemy_spawn, enemy_reset_states, both models' field_4c set and picking off,
   animations[5] (0x08A18ABF), field_6c and field_70 (0x11218F6E, 0x2E48DA58); last type 5 plays field_60,
   type 8 field_64 backwards (speed -1.0), type 9 animations[3] looping. Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void Enemy::reset()
{
  uint32 idleModel = 0;      /* the binary's r6, r5, r7, sl, fp, r8, sb and its two stack words */
  uint32 model = 0;
  uint32 animation0 = 0;
  uint32 animation1 = 0;
  uint32 animation2 = 0;
  uint32 animation3 = 0;
  uint32 animation4 = 0;
  float field78 = 0;
  float field7c = 0;
  int32 i;

  field_19c = Enemy::betweenTurns;
  field_1a0 = Enemy::turn;
  walkPace = INTEGER_450;
  field_11c = FLOAT_0_POINT_004;
  field_ec = 0.5f;
  field_f0 = 1.75f;
  field_274 = 1000;
  field_12c = 0;
  field_108 = 0;
  alwaysHurt = 0;
  field_130 = 0;
  ignoresState7 = 0;
  walkRange = FLOAT_25;
  field_278 = 1;
  field_27c = 0;
  hitCooldownLeft = 0;
  hitCooldown = INTEGER_2500;
  switch (type) {
  case 1:
    idleModel = 0x3C98CA25;
    field78 = 2.0f;
    field7c = 1.25f;
    model = number != 1 ? 0x18C9AD7E : 0x2E2C2521;
    animation0 = 0x321D07F5;
    animation1 = 0x16069583;
    animation2 = 0x30DA3260;
    animation3 = 0x05F2CB9B;
    animation4 = 0x26F0194F;
    actionAnimations[0] = app->animations->find(0x1EC99F85);
    actionAnimations[1] = app->animations->find(0x135FFBD8);
    actionAnimations[2] = app->animations->find(0x020A2432);
    field_134 = ((Game *)app->pGame)->findObject(0x3D8F67C0);
    break;
  case 2:
    hopScripts[0] = 0x02371D2F;
    model = 0x1162331F;
    hopScripts[1] = 0x0742CA62;
    idleModel = model;
    hopScripts[2] = 0x10BCB1F3;
    hopScripts[3] = 0x1A369984;
    hopScripts[4] = 0x23B08115;
    hopScripts[5] = 0x2D2A68A6;
    hopScripts[6] = 0x36A45037;
    hopScripts[7] = 0x001E37C8;
    hopScripts[8] = 0x09981F59;
    hopScripts[9] = 0x1C67FA2B;
    for (i = 0; i < 10; i++)
      (((Game *)app->pGame)->findObject(hopScripts[i]))->getPosition(hopSpots[i]);
    animation1 = 0x1EE299BF;
    animation0 = 0x08FE919D;
    animation3 = 0x1C0CA328;
    animation4 = 0x21E5FC16;
    animation2 = animation1;
    animations[6] = app->animations->find(0x03EABB3E);
    field_19c = (int32 (*)(Enemy *,int32))Enemy::hopAway;
    field_1a0 = Enemy::hopperTurn;
    field_ec = FLOAT_16;
    field_f0 = FLOAT_16;
    field_2c = ((Game *)app->pGame)->findObject(0x3B68CA5D);
    field_108 = 1;
    alwaysHurt = 1;
    field_274 = 4000;
    hitCooldown = INTEGER_1500;
    break;
  case 3:
    field78 = 2.0f;
    field7c = 1.0f;
    model = 0x17A9534F;
    field_ec = 3.0f;
    field_f0 = 3.0f;
    animation0 = 0x33F82B3B;
    animation1 = 0x2CBD096F;
    animation2 = 0x0E72A518;
    animation3 = 0x28C0F86B;
    animation4 = 0x3E3F6D43;
    idleModel = model;
    field_108 = 1;
    alwaysHurt = 1;
    field_27c = 0.75f;
    break;
  case 4:
    field78 = FLOAT_1_POINT_2;
    field7c = FLOAT_1_POINT_2;
    model = 0x2E9E50CA;
    field_ec = FLOAT_2_POINT_5;
    field_f0 = FLOAT_2_POINT_5;
    animation1 = 0x295F33B7;
    field_108 = 1;
    alwaysHurt = 1;
    animation0 = 0x005C2F5D;
    animation3 = 0x360966DC;
    animation4 = 0x04B962AA;
    idleModel = model;
    animation2 = animation1;
    field_27c = 1.0f;
    break;
  case 5:
    field78 = field7c = FLOAT_2_POINT_5;
    model = 0x23AA2F90;
    animation1 = 0x2CAC1C93;
    animation0 = 0x017C378A;
    animation3 = 0x29D625FC;
    animation4 = 0x141C7942;
    idleModel = model;
    animation2 = animation1;
    field_60 = app->animations->find(0x2D335E68);
    field_64 = app->animations->find(0x1C8CAB35);
    field_ec = FLOAT_6_POINT_6;
    field_f0 = FLOAT_6_POINT_6;
    field_274 = INTEGER_3500;
    field_68 = 0;
    field_108 = 1;
    alwaysHurt = 1;
    field_27c = 0.5f;
    hitCooldown = INTEGER_1500;
    break;
  case 6:
    field78 = FLOAT_0_POINT_8;
    field7c = FLOAT_0_POINT_8;
    field_108 = 1;
    field_274 = INTEGER_1500;
    alwaysHurt = 1;
    model = 0x02411B7F;
    animation0 = 0x2F6D981B;
    animation1 = 0x19A4546C;
    animation4 = 0x25D8BC39;
    idleModel = model;
    animation3 = animation0;
    animation2 = animation1;
    field_27c = FLOAT_0_POINT_2;
    break;
  case 7:
    field78 = 1.5f;
    field7c = 1.0f;
    field_ec = 3.0f;
    field_f0 = 3.0f;
    model = 0x3BBF0731;
    field_108 = 1;
    alwaysHurt = 1;
    animation0 = 0x3310565C;
    animation1 = 0x2A422940;
    animation2 = 0x34F936B3;
    animation3 = 0x0B006C66;
    animation4 = 0x1771A3B6;
    idleModel = model;
    break;
  case 8:
    field78 = FLOAT_1_POINT_8;
    animation1 = 0x179CB9BC;
    field7c = 1.5f;
    model = 0x058217BC;
    animation0 = 0x330B8247;
    animation3 = 0x223FF5EF;
    animation2 = animation1;
    animation4 = animation1;
    idleModel = model;
    field_64 = app->animations->find(0x15BD4DA8);
    field_68 = 0;
    field_108 = 1;
    alwaysHurt = 1;
    field_130 = 1;
    field_11c = FLOAT_0_POINT_002;
    walkPace = 0x55;
    field_ec = FLOAT_1_POINT_8;
    field_f0 = FLOAT_2_POINT_5;
    field_27c = FLOAT_1_POINT_2;
    break;
  case 9:
    field78 = field7c = FLOAT_0_POINT_3;
    walkPace = 0x32;
    field_108 = 1;
    field_11c = 0.0005f;
    alwaysHurt = 1;
    field_130 = 1;
    field_278 = 0;
    model = 0x211F0585;
    animation3 = 0x2850567E;
    animation0 = 0x1A44BF58;
    animation4 = 0x31B8F8BC;
    ignoresState7 = 1;
    idleModel = model;
    break;
  case 10:
    field78 = FLOAT_0_POINT_8;
    field7c = FLOAT_0_POINT_8;
    field_274 = INTEGER_1500;
    field_108 = 1;
    field_ec = 3.0f;
    model = 0x23855817;
    animation1 = 0x29D8CC18;
    alwaysHurt = 1;
    field_f0 = 3.0f;
    animation0 = 0x3FBCD43A;
    animation3 = 0x2CAEC2AF;
    animation4 = 0x155E9E13;
    idleModel = model;
    animation2 = animation1;
    break;
  case 11:
    field78 = 2.0f;
    field7c = FLOAT_1_POINT_2;
    model = 0x3197DD02;
    field_ec = 3.0f;
    animation0 = 0x0B7AAABB;
    animation1 = 0x3361FA4C;
    animation2 = 0x00C562E9;
    animation3 = 0x265F63F0;
    animation4 = 0x26A2B37F;
    field_f0 = 3.0f;
    idleModel = model;
    field_108 = 1;
    alwaysHurt = 1;
    field_27c = 0.75f;
    break;
  }
  field_24 = (int32)((Game *)app->pGame)->findObject(idleModel);
  field_20 = field_28 = (int32)((Game *)app->pGame)->findObject(model);
  field_78 = field78;
  field_7c = field7c;
  ((LevelObject *)field_20)->getPosition(startPosition);
  spawn();
  resetStates();
  ((LevelObject *)field_24)->field_4c = 1;
  ((LevelObject *)field_28)->field_4c = 1;
  ((LevelObject *)field_24)->setPicking(0);
  ((LevelObject *)field_28)->setPicking(0);
  animations[0] = app->animations->find(animation0);
  animations[1] = app->animations->find(animation1);
  animations[2] = app->animations->find(animation2);
  animations[3] = app->animations->find(animation3);
  animations[4] = app->animations->find(animation4);
  animations[5] = app->animations->find(0x08A18ABF);
  field_6c = ((Game *)app->pGame)->findObject(0x11218F6E);
  field_70 = ((Game *)app->pGame)->findObject(0x2E48DA58);
  if (type == 5)
    playAnimation(field_60, 0);
  else if (type == 8) {
    app->animations->setSpeed(field_64, FLOAT_MINUS_1);
    playAnimation(field_64, 0);
  }
  else if (type == 9)
    playAnimation(animations[3], 1);
}

/* ==== 0x00119AF4  (file offset 0x19AF4)  enemy_is_waiting ============================================ */
/* GUESS: name. The enemy class's slot 7 (+0x1c of VTABLE_00101680): 1 while the enemy is waiting to appear
   (state 1001, as enemy_create leaves it), else 0. Read by combat_region_all_enemies_waiting and
   combat_region_update_turns. Ghidra has no function here (only reached through the vtable); written from
   its disassembly (the compare with 0x3E9 in two steps, sub #0x300 then subs #0xe9). Verified against the
   binary under emulation (unicorn, callees stubbed): 666 cases, the same. */
int32 Enemy::isWaiting()
{
  return state == 1001;
}

/* ==== 0x0011ABC4  (file offset 0x1ABC4)  enemy_lunge ================================================= */
/* GUESS: names. An enemy's lunge, its action sequence actionSteps[4], run once per update until it returns
   1 (by enemy_lunge_attack, the type 1 enemy). Step 0x65: from its model's position (lungeStart) it aims 2
   units along its heading + 90 degrees (math_cos, math_sin; the binary's 0.0175 for pi / 180), a speed of
   2 / 800 per ms kept in walk[]; when the player's point (enemy_get_player_point) is under 1 unit from
   where it would end, the speed is zeroed (walk - walk). It plays animations[2] and waits 200 ms (step
   0xcd), then moves for 800 ms from lungeStart (step 0x66, level_object_set_position), then goes back to
   0x65 and returns 1; otherwise it returns 0. Verified against the binary under emulation (unicorn,
   callees stubbed): 3,000 cases, the same. */
int32 Enemy::lunge(int32 now)
{
  int32 done = 0;
  float target[3];
  float heading;
  double angle;
  float speedX;
  float speedY;
  float dx;
  float dy;
  float distance;
  float elapsed;
  float x;
  float y;

  if (actionSteps[4] == 0x65) {
    ((LevelObject *)field_20)->getPosition(lungeStart);
    getPlayerPoint(target);
    heading = ((MotionEntity *)field_20)->getHeading();
    /* FIXED (GAME_BUGS.md, "Degrees turned into radians with 0.0175"): the binary multiplies by the double
       0.0175 (the words at 0x0011ADB8), 0.27% more than pi / 180 */
    angle = ((double)(heading + FLOAT_90) * DOUBLE_PI_OVER_180);
    speedX = (float)((Math::cos(angle) * TWO_DOUBLE) / DOUBLE_800);
    walk[0] = speedX;
    speedY = (float)((Math::sin(angle) * TWO_DOUBLE) / DOUBLE_800);
    walk[1] = speedY;
    dx = (target[0] - (lungeStart[0] + speedX));
    dy = (target[1] - (lungeStart[1] + speedY));
    dx = (dx * dx);
    dy = (dy * dy);
    distance = (dy + dx);
    if (((distance < 1.0f))) {   /* 1.0f */
      walk[0] = (walk[0] - walk[0]);
      walk[1] = (walk[1] - walk[1]);
    }
    playAnimation(animations[2], 0);
    lungeUntil = now + 200;
    actionSteps[4] = 0xcd;
  }
  else if (actionSteps[4] == 0x66) {
    if (lungeUntil <= now) {
      actionSteps[4] = 0x65;
      done = 1;
    }
    else {
      elapsed = (float)(800 - (lungeUntil - now));
      y = ((walk[1] * elapsed) + lungeStart[1]);
      x = ((walk[0] * elapsed) + lungeStart[0]);
      ((LevelObject *)field_20)->setPosition(x, y, lungeStart[2]);
    }
  }
  else if (actionSteps[4] == 0xcd && lungeUntil <= now) {
    lungeUntil = now + 800;
    actionSteps[4] = 0x66;
  }
  return done;
}

/* ==== 0x0011C330  (file offset 0x1C330)  enemy_roam ================================================== */
/* GUESS: names. One step of an enemy's roaming, a state machine in field_84 (the enemy's state 2 runs it
   with walkRange, enemy_between_turns with 9.0): 3001: waits for its action sequence (enemy_end_attack),
   then level_object_set_visible(field_28, 1) and 3003; 3003: plans a walk from where it stands
   (walkStart): with the player's point closer than walkRange (squared, planar_distance_squared_2), away
   from the player along a diagonal of ENEMY_WALK_DIRECTIONS (1, 3, 5, 7 by the side the player is on), or,
   already walking away, the next of the eight directions; farther, a random walk of up to 10 across (now *
   number, its remainders by 2000 and 7000). enemy_fit_walk fits it to the region; when it is allowed, the
   enemy turns toward it (direction_to, GUESS: the vector's angle, then motion_entity_start_turn), and the
   walk becomes a speed: walkDuration = |walk| * walkPace (ms), walk / that per ms; then 3002; 3002: walks:
   the model (field_28) at walkStart + elapsed * walk, until walkDuration; plans again (3003) when the walk
   is over, or the player comes closer than walkRange and than before (squared, plus 0.000001), unless
   walking away with the player still 1.0 or more off. walkDistance keeps the squared distance. The float
   compares leave their result in the flags (`bhs` / `blo` / `movlo` at 0x0011c3b4 - 0x0011c678), written
   after the comma. Returns r0:r1 as the binary pops them from where it saved them: the enemy and now, but
   on the 3003 path the stack arguments of its calls overwrite them (the player's point, then the walk's
   y). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void Enemy::roam(int32 now, float walkRange)
{
  float distance;
  float dx;
  float dy;
  float turn;
  float length;
  float duration;
  int32 elapsed;
  float elapsedF;
  float x;
  float y;
  float z;
  int32 seed;

  if (field_84 == 3001) {
    if (endAttack(now) != 0) {
      ((LevelObject *)field_28)->setVisible(1);
      field_84 = INTEGER_3003;
    }
    return;
  }
  if (field_84 == 3002) {           /* walking (0x0011c5f8) */
    dx = (playerPoint[0] - position[0]);
    dy = (playerPoint[1] - position[1]);
    dx = (dx * dx);
    dy = (dy * dy);
    distance = (dy + dx);
    distance = (distance + FLOAT_0_POINT_000001);
    if (((distance < walkRange)) &&
        ((distance < walkDistance))) {   /* the player came closer */
      if (walkAway == 0 ||
          ((distance < 1.0f)))
        field_84 = INTEGER_3003;
    }
    else {
      elapsed = now - walkStartTime;
      if (elapsed < walkDuration) {
        z = walkStart[2];
        elapsedF = (float)elapsed;
        y = ((elapsedF * walk[1]) + walkStart[1]);
        x = ((elapsedF * walk[0]) + walkStart[0]);
        ((LevelObject *)field_28)->setPosition(x, y, z);
      }
      else
        field_84 = INTEGER_3003;     /* the walk is over */
    }
    walkDistance = distance;
    return;
  }
  if (field_84 != 3003)
    return;
  walkStart[0] = position[0];   /* plan a walk (0x0011c374) */
  walkStart[1] = position[1];
  walkStart[2] = position[2];
  distance = planarDistanceSquared2(position[0], position[1], position[2], playerPoint[0], playerPoint[1]);
  if ((distance < walkRange)) {   /* near */
    if (walkAway != 0)
      walkDirection = (walkDirection + 1) % 8;
    else {
      dx = (walkStart[0] - playerPoint[0]);
      if (!(dx >= 0)) {
        dy = (walkStart[1] - playerPoint[1]);
        walkDirection = ((dy >= 0)) ? 1 : 7;
      }
      else {
        dy = (walkStart[1] - playerPoint[1]);
        walkDirection = ((dy >= 0)) ? 3 : 5;
      }
      walkAway = 1;
    }
    walk[0] = ENEMY_WALK_DIRECTIONS[walkDirection * 2];
    walk[1] = ENEMY_WALK_DIRECTIONS[walkDirection * 2 + 1];
  }
  else {                                   /* farther: a random walk (0x0011c48c) */
    seed = now * number;
    walk[0] = ((float)((int32)(seed % 2000) - 1000) / FLOAT_100);
    walk[1] = ((float)((int32)(seed % INTEGER_7000) - 3500) / FLOAT_350);
    walkAway = 0;
  }
  if (fitWalk() == 0)
    return;
  dx = (playerPoint[0] - walkStart[0]);
  dx = (dx * dx);
  dy = (playerPoint[1] - walkStart[1]);
  dy = (dy * dy);
  walkDistance = (dy + dx);
  turn = app->context->directionTo(0, 0, walk[0], walk[1]);
  turn = (turn - ((MotionEntity *)field_20)->getHeading());
  app->context->wrapAngle(&turn);
  ((MotionEntity *)field_20)->startTurn(turn, 1.0f);
  walkStartTime = now;
  dx = (walk[0] * walk[0]);
  dy = (walk[1] * walk[1]);
  length = Math::sqrtf((dy + dx));
  duration = ((float)walkPace * length);
  walk[0] = (walk[0] / duration);
  walk[1] = (walk[1] / duration);
  walkDuration = (int32)duration;
  field_84 = INTEGER_3002;
}

/* ==== 0x0011C860  (file offset 0x1C860)  enemy_close_in ============================================== */
/* GUESS: names. An enemy closes in on the player (field_9c's step; enemy_turn with field_78 or field_7c
   as `reach`): in 4002 its model (field_28) moves from its position towards the player's point at
   field_11c per ms (the time since the last step, lastStepTime), turning to face it (direction_to + 180,
   less its heading, wrapped: motion_entity_start_turn at speed 1.0); once the player is nearer than
   `reach` it stops `reach` short of the point, goes to 4001 and returns 1. In 4001 it waits for
   enemy_end_attack, then shows field_28 and is back in 4002. Returns 0 otherwise; lastStepTime = now.
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of
   its round, the same. */
int32 Enemy::closeIn(int32 now, float reach)
{
  float dx;
  float dy;
  float length;
  float x;
  float y;
  float time;
  float angle;
  int32 reached = 0;

  if (field_9c == 0xfa1) {
    if (endAttack(now) != 0) {
      ((LevelObject *)field_28)->setVisible(1);
      field_9c = INTEGER_4002;
    }
  }
  else if (field_9c == 0xfa2) {
    dx = (playerPoint[0] - position[0]);
    dy = (playerPoint[1] - position[1]);
    x = (dx * dx);
    length = Math::sqrtf(((dy * dy) + x));
    dx = (dx / length);
    dy = (dy / length);
    if (((length < reach))) {
      x = (playerPoint[0] - (dx * reach));
      y = (playerPoint[1] - (dy * reach));
      reached = 1;
      field_9c = 0xfa1;
    }
    else {
      dx = (dx * field_11c);
      time = (float)(now - lastStepTime);
      x = ((time * dx) + position[0]);
      y = ((time * (dy * field_11c)) + position[1]);
    }
    ((LevelObject *)field_28)->setPosition(x, y, position[2]);
    angle = (app->context->directionTo(playerPoint[0], playerPoint[1], x, y) + FLOAT_180);
    angle = (angle - ((MotionEntity *)field_20)->getHeading());
    app->context->wrapAngle(&angle);
    ((MotionEntity *)field_20)->startTurn(angle, 1.0f);
  }
  lastStepTime = now;
  return reached;
}

/* ==== 0x0011CC14  (file offset 0x1CC14)  enemy_play_animation ======================================== */
/* GUESS: names. Plays animation `index` (`loop` set: looping) on the enemy: nothing when that one already
   loops; else its current one is stopped at once (animations_stop) and the new one started
   (animations_play) and remembered. The same code as hitsphere_play_animation, for an enemy. Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void Enemy::playAnimation(int32 index, int32 loop)
{
  if (animation == index && loop != 0)
    return;
  app->animations->stop(animation, 1);
  app->animations->play(index, loop);
  animation = index;
}

/* ==== 0x0011D28C  (file offset 0x1D28C)  enemy_hopper_turn =========================================== */
/* GUESS: names. A type 2 enemy's turn (its field_1a0, enemy_setup_type; the hopping enemy, field_19c
   enemy_hop_away), by field_88, after enemy_set_target(enemy, 1): in 2001 it plays animations[0] looping;
   while the player's point is farther than 4.0 (planar_distance_squared_2 > 16.0) it goes to 2003 and
   returns what float_compare_greater left in r0 (its first argument when no NaN); near, its health is
   shown (when the player has the scan ability, Progress.showEnemyHealth) and it goes to 2010; 2003 waits
   2000 ms (enemy_wait) running field_19c meanwhile (the binary's tail jump at 0x0011d3bc), then goes back
   to 2001; 2004 runs enemy_hurt_step until it ends, then 2001; 2010 attacks (enemy_near_attack) once its
   cool-down field_12c is out, which then restarts at field_274 ms, and goes to 2003. It returns what each
   path leaves in r0 (field_88 in the other states); enemy_update ignores it. Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
int32 Enemy::hopperTurn(Enemy *enemy, int32 now)
{
  float distance;
  int32 result;
  int32 state;

  enemy->setTarget(1);
  state = enemy->field_88;
  if (state == 2001) {
    enemy->playAnimation(enemy->animations[0], 1);
    distance = enemy->planarDistanceSquared2(enemy->playerPoint[0], enemy->playerPoint[1], enemy->playerPoint[2], enemy->position[0], enemy->position[1]);
    result = 0;   /* the original returned distance's bits (float_compare_greater's r0); enemy_update discards it */
    if (distance > 16.0f) {
      enemy->field_88 = INTEGER_2003;
      return result;
    }
    if (enemy->app->progress->showEnemyHealth != 0) {
      enemy->app->hud->targetHealth = (int32)enemy->health;
      enemy->app->hud->targetMaximumHealth = (int32)enemy->region->enemyMaximumHealth;
    }
    enemy->field_88 = INTEGER_2010;
    return INTEGER_2010;
  }
  if (state == 2003) {
    result = enemy->wait(now, 2000);
    if (result == 0)
      return (*enemy->field_19c)(enemy,now);
    enemy->field_88 = INTEGER_2003 - 2;
    return result;
  }
  if (state == 2004) {
    result = enemy->hurtStep(now);
    if (result != 0)
      enemy->field_88 = INTEGER_2003 - 2;
    return result;
  }
  if (state != 2010)
    return state;
  result = enemy->field_12c;
  if (result <= 0) {
    result = enemy->nearAttack(now);
    if (result == 0)
      return 0;
    result = enemy->field_274;
    enemy->field_12c = result;
  }
  enemy->field_88 = INTEGER_2003;
  return result;
}

/* ==== 0x0011D3EC  (file offset 0x1D3EC)  enemy_turn ================================================== */
/* GUESS: names. An enemy's turn (its field_1a0 by default, enemy_setup_type), by field_88: 2001 starts it
   (enemy_set_target 2): without field_130, a player nearer than 2.0 (planar_distance_squared_2 < 4.0)
   makes it roam for 500 ms first (roamUntil, 2003); with field_130 and field_120 set it first waits 1500
   ms (enemy_wait); then field_120 is set, turnCount counted, and the attacks picked: firstAttack 2005
   (leap, enemy_leap_attack) on even turns, else 2006 (swing), secondAttack 2007 (lunge) when bit 2 of the
   count is clear, else 2008 (plain attack), and it goes to 2002; 2002 closes in (enemy_close_in; field_78
   for a leap, else field_7c), then is targeted (enemy_set_target 1), shows its health bar when the player
   has the scan ability (Progress.showEnemyHealth) and goes to firstAttack; 2005 / 2006 run that attack and
   go to secondAttack, 2007 (enemy_lunge_attack) / 2008 (enemy_attack) to 2009; 2009 and the end of a hurt
   step (2004, enemy_hurt_step) end the turn: enemy_set_target 2, the health bar hidden unless field_108,
   roamUntil field_274 ms on (1000 after a hurt), field_84 3001 and 2003; 2003 roams (enemy_roam with
   walkRange; the binary's tail jump at 0x0011d690) until roamUntil passes, at once with field_130 set,
   then 2001. It returns what each path leaves in r0 (field_88 - 2001 in other states, the roam's low
   word); enemy_update ignores it. Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases with the others of its round, the same. */
int32 Enemy::turn(Enemy *enemy, int32 now)
{
  float distance;
  int32 turn;
  int32 result = enemy->field_88 - 2001;

  switch (result) {
  case 0:
    enemy->setTarget(2);
    if (enemy->field_130 == 0) {
      distance = enemy->planarDistanceSquared2(enemy->playerPoint[0], enemy->playerPoint[1], enemy->playerPoint[2], enemy->position[0], enemy->position[1]);
      if (((distance < FLOAT_4))) {
        result = now + 500;
        enemy->roamUntil = result;
        enemy->field_88 = INTEGER_2003;
        break;
      }
    }
    else if (enemy->field_120 != 0 && enemy->wait(now, INTEGER_1500) == 0) {
      result = 0;
      break;
    }
    enemy->field_120 = 1;
    enemy->field_88 = INTEGER_2002;
    turn = enemy->turnCount;
    enemy->turnCount = turn + 1;
    enemy->firstAttack = turn % 2 <= 0 ? INTEGER_2005 : INTEGER_2006;
    result = (turn >> 2) % 2 <= 0 ? INTEGER_2007 : INTEGER_2008;
    enemy->secondAttack = result;
    break;
  case 1:
    result = enemy->closeIn(now, enemy->firstAttack == 2005 ? enemy->field_78 : enemy->field_7c);
    if (result == 0)
      break;
    enemy->setTarget(1);
    if (enemy->app->progress->showEnemyHealth != 0) {
      enemy->app->hud->targetHealth = (int32)enemy->health;
      enemy->app->hud->targetMaximumHealth = (int32)enemy->region->enemyMaximumHealth;
      enemy->app->hud->showTargetGauge = 1;
    }
    result = enemy->firstAttack;
    enemy->field_88 = result;
    break;
  case 2:
    if (enemy->roamUntil >= now && enemy->field_130 == 0)
      { enemy->roam(now, enemy->walkRange); return 0; }   /* the original returned a register leftover; enemy_update discards it */
    result = INTEGER_2001;
    enemy->field_88 = result;
    break;
  case 3:
    result = enemy->hurtStep(now);
    if (result == 0)
      break;
    enemy->setTarget(2);
    if (enemy->field_108 == 0)
      enemy->app->hud->showTargetGauge = 0;
    result = now + 1000;
    enemy->roamUntil = result;
    enemy->field_84 = INTEGER_3001;
    enemy->field_88 = INTEGER_2003;
    break;
  case 4:
    result = enemy->leapAttack(now);
    if (result != 0) {
      result = enemy->secondAttack;
      enemy->field_88 = result;
    }
    break;
  case 5:
    result = enemy->swingAttack(now);
    if (result != 0) {
      result = enemy->secondAttack;
      enemy->field_88 = result;
    }
    break;
  case 6:
    result = enemy->lungeAttack(now);
    if (result != 0) {
      result = INTEGER_2009;
      enemy->field_88 = result;
    }
    break;
  case 7:
    result = enemy->attack(now);
    if (result != 0) {
      result = INTEGER_2009;
      enemy->field_88 = result;
    }
    break;
  case 8:
    enemy->setTarget(2);
    if (enemy->field_108 == 0)
      enemy->app->hud->showTargetGauge = 0;
    result = enemy->field_274 + now;
    enemy->roamUntil = result;
    enemy->field_84 = INTEGER_3001;
    enemy->field_88 = INTEGER_2003;
    break;
  }
  return result;
}

/* ==== 0x0011D6CC  (file offset 0x1D6CC)  enemy_hop_away ============================================== */
/* GUESS: names. A waiting behaviour (Enemy.field_19c, between its turns; set by enemy_setup_type): it
   keeps away from the player by hopping between its ten spots. In field_8c 6001 it plays animations[0]
   (looping), shows its model and takes the model's position as hopStart; while the player's point
   (enemy_get_player_point) is over 3 units away (squared distance above 9.0, planar_distance_squared_2)
   and field_270 is clear, it only turns to face the player (direction_to, wrap_angle,
   motion_entity_start_turn at speed 1.0). Otherwise (field_270, 1 at creation, is cleared) it picks the
   spot, among those over 0.1 (squared) away, whose direction is the furthest from the player's (the
   difference + 360, as an int, % 360, folded to 0 - 180; spot 0 when none), and hops there: hopSpeed is
   the way there over hopDuration, the distance (float_sqrt) * 250 ms, it turns to the way, and field_8c
   becomes 6003. In 6003 it moves along it (thunk_level_object_set_position) until the time is up or a step
   comes 500 ms or more after the last one, then field_8c goes back to 6001 and the spot's script
   (hopScripts[hopSpot], app_context_run_object_script with 0x267C603F) runs. Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void Enemy::hopAway(Enemy *enemy, int32 now)
{
  float target[3];
  float turn;
  float playerDirection;
  float best;
  int32 bestSpot;
  int32 i;
  float value;
  float dx;
  float time;
  int32 elapsed;
  float x;
  float y;

  if (enemy->field_8c == 0x1771) {   /* 6001 */
    enemy->playAnimation(enemy->animations[0], 1);
    enemy->getPlayerPoint(target);
    ((LevelObject *)enemy->field_20)->getPosition(enemy->hopStart);
    ((LevelObject *)enemy->field_20)->setVisible(1);
    value = enemy->planarDistanceSquared2(enemy->hopStart[0], enemy->hopStart[1], enemy->hopStart[2], target[0], target[1]);
    if (((value > FLOAT_9)) && enemy->field_270 == 0) {
      turn = enemy->app->context->directionTo(enemy->hopStart[0], enemy->hopStart[1], target[0], target[1]);
      turn = (turn - ((MotionEntity *)enemy->field_20)->getHeading());
      enemy->app->context->wrapAngle(&turn);
      ((MotionEntity *)enemy->field_20)->startTurn(turn, 1.0f);   /* 1.0f */
      return;
    }
    enemy->field_270 = 0;
    playerDirection = enemy->app->context->directionTo(enemy->hopStart[0], enemy->hopStart[1], target[0], target[1]);
    best = 0;
    bestSpot = 0;
    for (i = 0; i < 10; i++) {
      value = enemy->planarDistanceSquared2(enemy->hopStart[0], enemy->hopStart[1], enemy->hopStart[2], enemy->hopSpots[i][0], enemy->hopSpots[i][1]);
      if (((value > FLOAT_0_POINT_1))) {
        value = enemy->app->context->directionTo(enemy->hopStart[0], enemy->hopStart[1], enemy->hopSpots[i][0], enemy->hopSpots[i][1]);
        value = (float)((int32)((value - playerDirection) + FLOAT_360) % 360);
        if (((value > FLOAT_180)))
          value = (FLOAT_360 - value);
        if (((value > best))) {
          best = value;
          bestSpot = i;
        }
      }
    }
    enemy->hopSpeed[0] = enemy->hopSpots[bestSpot][0];
    enemy->hopSpeed[1] = enemy->hopSpots[bestSpot][1];
    enemy->hopSpeed[2] = enemy->hopSpots[bestSpot][2];
    enemy->hopSpot = bestSpot;
    value = enemy->planarDistanceSquared2(enemy->hopStart[0], enemy->hopStart[1], enemy->hopStart[2], enemy->hopSpeed[0], enemy->hopSpeed[1]);
    enemy->hopDuration = (int32)(Math::sqrtf(value) * FLOAT_250);
    enemy->hopStartTime = now;
    enemy->hopLastStep = now;
    dx = (enemy->hopSpeed[0] - enemy->hopStart[0]);
    time = (float)enemy->hopDuration;
    enemy->hopSpeed[0] = (dx / time);
    enemy->hopSpeed[1] = ((enemy->hopSpeed[1] - enemy->hopStart[1]) / time);
    enemy->hopSpeed[2] = ((enemy->hopSpeed[2] - enemy->hopStart[2]) / time);
    turn = enemy->app->context->directionTo(0, 0, enemy->hopSpeed[0], enemy->hopSpeed[1]);
    turn = (turn - ((MotionEntity *)enemy->field_20)->getHeading());
    enemy->app->context->wrapAngle(&turn);
    ((MotionEntity *)enemy->field_20)->startTurn(turn, 1.0f);   /* 1.0f */
    enemy->field_8c = INTEGER_6003;
  }
  else if (enemy->field_8c == 0x1773) {   /* 6003 */
    elapsed = now - enemy->hopStartTime;
    if (elapsed < enemy->hopDuration && now - enemy->hopLastStep < 500) {
      time = (float)elapsed;
      x = ((time * enemy->hopSpeed[0]) + enemy->hopStart[0]);
      y = ((time * enemy->hopSpeed[1]) + enemy->hopStart[1]);
      ((LevelObject *)enemy->field_20)->setPosition(x, y, ((time * enemy->hopSpeed[2]) + enemy->hopStart[2]));
      enemy->hopLastStep = now;
    }
    else {
      enemy->field_8c = INTEGER_6001;
      enemy->app->context->runObjectScript(enemy->hopScripts[enemy->hopSpot], 0x267C603F);
    }
  }
}

/* ==== 0x0011DAAC  (file offset 0x1DAAC)  enemy_between_turns ========================================= */
/* GUESS: names. An enemy's behaviour between its turns (field_19c by default; enemy_update, mode 2), by
   field_8c: in 6001 it is targeted (enemy_set_target 3), its health bar is hidden unless field_108 is set,
   and once enemy_end_attack reports the attack over field_84 is 3001 and field_8c 6002, returning 6002
   (else 0); in 6002 it roams (enemy_roam with the range 9.0; the binary's tail jump at 0x0011dae0) and
   returns the low word of its result; in other steps it returns field_8c. Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
int32 Enemy::betweenTurns(Enemy *enemy, int32 now)
{
  int32 result;

  if (enemy->field_8c == 0x1771) {
    enemy->setTarget(3);
    if (enemy->field_108 == 0)
      enemy->app->hud->showTargetGauge = 0;
    result = enemy->endAttack(now);
    if (result != 0) {
      enemy->field_84 = INTEGER_3001;
      result = INTEGER_3001 << 1;
      enemy->field_8c = result;
    }
    return result;
  }
  if (enemy->field_8c != 0x1772)
    return enemy->field_8c;
  enemy->roam(now, FLOAT_9);
  return 0;                             /* the original returned a register leftover; enemy_update discards it */
}

/* ==== 0x0011DE70  (file offset 0x1DE70)  enemy_reset_states ========================================== */
/* GUESS: name. Puts each of the enemy's state machines in its first state (each numbers its states in its
   own thousand: field_88 2001, field_84 3001, field_9c 4001, waitState 5001, field_8c 6001, field_90 7001;
   `state`, 1001-1004, is left alone), every action sequence at its first step (0x65), and clears
   field_120. Called when it is created and when it comes in (enemy_update), by its type's set-up
   (enemy_setup_type) and by enemy_take_hit. Verified against the binary under emulation (unicorn, callees
   stubbed): 251 cases, the same. */
void Enemy::resetStates()
{
  int32 i;

  field_84 = INTEGER_3001;
  field_88 = INTEGER_3001 - 1000;
  field_9c = INTEGER_4001;
  waitState = INTEGER_4001 + 1000;
  field_90 = INTEGER_7001;
  field_8c = INTEGER_7001 - 1000;
  for (i = 0; i < 8; i++)
    actionSteps[i] = 0x65;
  field_120 = 0;
}

/* ==== 0x0011DEDC  (file offset 0x1DEDC)  enemy_spawn ================================================= */
/* GUESS: name. Brings an enemy (back) in: full health (its region's enemyMaximumHealth), its object's
   scripts enabled, and, when field_278 is set, its object put back at its start position (the binary's
   tail jump to thunk_level_object_set_position at 0x0011df0c, whose result is returned; 0 otherwise).
   Called by enemy_setup and when its region lets it in (enemy_update, state 1001). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same.
   */
int32 Enemy::spawn()
{
  health = region->enemyMaximumHealth;
  ((LevelObject *)field_28)->scriptsEnabled = 1;
  if (field_278 == 0)
    return 0;
  return ((LevelObject *)field_28)->setPosition(startPosition[0], startPosition[1], startPosition[2]);
}

/* ==== 0x0011E250  (file offset 0x1E250)  enemy_lunge_attack ========================================== */
/* GUESS: names. An enemy's lunge attack (enemy_turn's step 6): a type 1 enemy lunges (enemy_lunge) in
   0x65 of its seventh action sequence (actionSteps[6]), then in 0xc9 waits for enemy_end_attack and is
   back in 0x65, done; types 3 - 11 play animations[0] looping, done at once. Returns 1 when done, else 0
   (and for types 0, 2 and others). Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases with the others of its round, the same. */
int32 Enemy::lungeAttack(int32 now)
{
  switch (type) {
  case 1:
    if (actionSteps[6] == 0x65) {
      if (lunge(now) != 0)
        actionSteps[6] = 0xc9;
    }
    else if (actionSteps[6] == 0xc9 && endAttack(now) != 0) {
      actionSteps[6] = 0x65;
      return 1;
    }
    return 0;
  case 3:
  case 4:
  case 5:
  case 6:
  case 7:
  case 8:
  case 9:
  case 10:
  case 11:
    playAnimation(animations[0], 1);
    return 1;
  default:
    return 0;
  }
}

/* ==== 0x0011E300  (file offset 0x1E300)  enemy_attack ================================================ */
/* GUESS: names. An enemy's plain attack (enemy_turn's step 7): a type 1 enemy returns enemy_end_attack's
   result; types 3 - 11 play animations[0] looping and return 1; others return 0. Verified against the
   binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same.
   */
int32 Enemy::attack(int32 now)
{
  switch (type) {
  case 1:
    return endAttack(now);
  case 3:
  case 4:
  case 5:
  case 6:
  case 7:
  case 8:
  case 9:
  case 10:
  case 11:
    playAnimation(animations[0], 1);
    return 1;
  default:
    return 0;
  }
}

/* ==== 0x0011EC28  (file offset 0x1EC28)  enemy_attack_step =========================================== */
/* GUESS: names. A type 1 enemy's turn-and-attack step (its second action sequence, actionSteps[1]): in
   0x65, once it gets its region's attack token (combat_region_take_attack_token), it swaps to its
   attacking model (enemy_swap_model 1), starts turning towards the player's point (direction_to + 180,
   less its heading, wrapped: motion_entity_start_turn at speed 1.0), plays actionAnimations[1] and waits
   500 ms in 0x66 (actionUntil[1]); when that time has come it is back in 0x65. Returns 1 when the step is
   over (and for other types), else 0: the enemy's turn (enemy_leap_attack, enemy_swing_attack) goes on
   only then. Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the
   same. */
int32 Enemy::attackStep(int32 now)
{
  float point[3];
  float position[3];
  float angle;

  if (type != 1)
    return 1;
  if (actionSteps[1] == 0x65) {
    if (region->takeAttackToken() == 0)
      return 0;
    swapModel(1);
    getPlayerPoint(point);
    ((LevelObject *)field_20)->getPosition(position);
    angle = (app->context->directionTo(point[0], point[1], position[0], position[1]) + FLOAT_180);
    angle = (angle - ((MotionEntity *)field_20)->getHeading());
    app->context->wrapAngle(&angle);
    ((MotionEntity *)field_20)->startTurn(angle, 1.0f);
    playAnimation(actionAnimations[1], 0);
    actionUntil[1] = now + 500;
    actionSteps[1] = 0x66;
    return 0;
  }
  if (actionSteps[1] != 0x66 || actionUntil[1] > now)
    return 0;
  actionSteps[1] = 0x65;
  return 1;
}

/* ==== 0x0011F260  (file offset 0x1F260)  enemy_enter_mode_3 ========================================== */
/* GUESS: name. The enemy class's slot 4 (+0x10 of VTABLE_00101680): mode 3 (an alive enemy then runs its
   field_1a0 behaviour, enemy_update) and all its state machines back at their first states. Called by the
   combat region's turn (combat_region_update_turns) on the enemy whose turn it is. Ghidra has no function
   here (only reached through the vtable); written from its disassembly. Verified against the binary under
   emulation (unicorn, callees stubbed): 258 cases, the same. */
void Enemy::enterMode3()
{
  mode = 3;
  resetStates();          /* the binary's tail jump (0x0011f268) */
}

/* ==== 0x0011F26C  (file offset 0x1F26C)  enemy_enter_mode_2 ========================================== */
/* GUESS: name. The enemy class's slot 3 (+0xc of VTABLE_00101680): mode 2, unless field_130 is set (an
   alive enemy then runs its field_19c behaviour, enemy_update), and all its state machines back at their
   first states. Called for every enemy of a region by combat_region_enemies_enter_mode_2. Ghidra has no
   function here (only reached through the vtable); written from its disassembly. Verified against the
   binary under emulation (unicorn, callees stubbed): 238 cases, the same. */
void Enemy::enterMode2()
{
  if (field_130 == 0)
    mode = 2;
  resetStates();          /* the binary's tail jump (0x0011f27c) */
}

/* ==== 0x0011F624  (file offset 0x1F624)  enemy_enter_mode_1 ========================================== */
/* GUESS: name. The enemy class's slot 2 (+0x8 of VTABLE_00101680): mode 1 (enemy_update then runs the code
   at 0x0011db34, the field_90 states 7001 - 7003, instead of its own) and all its state machines back at
   their first states. Called for every enemy of a region by combat_region_enemies_enter_mode_1 when the
   player leaves during a wave (GUESS: the enemies withdraw). Ghidra has no function here (only reached
   through the vtable); written from its disassembly. Verified against the binary under emulation (unicorn,
   callees stubbed): 214 cases, the same. */
void Enemy::enterMode1()
{
  mode = 1;
  resetStates();          /* the binary's tail jump (0x0011f62c) */
}

/* ==== 0x0011F7D4  (file offset 0x1F7D4)  enemy_swap_model ============================================ */
/* GUESS: names. A type 1 enemy changes models: with `attacking` 1 (enemy_attack_step, on taking its
   region's attack token) from field_28 to field_24, with 0 (enemy_end_attack, giving it back) from
   field_24 to field_28; nothing unless field_20, its current model, is the one it leaves. The two swap
   positions (level_object_get_position, thunk_level_object_set_position), the new one turns by the old
   one's heading minus its own (wrap_angle; motion_entity_start_turn at speed 1.0), the old one is hidden
   and the new one shown (level_object_set_visible), and field_20 becomes the new one. Verified against the
   binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same.
   */
void Enemy::swapModel(int32 attacking)
{
  LevelObject *from;
  LevelObject *to;
  float fromPosition[3];
  float toPosition[3];
  float turn;

  if (attacking == 1) {
    from = (LevelObject *)field_28;
    if ((LevelObject *)field_20 != from)
      return;
    to = (LevelObject *)field_24;
  }
  else {
    from = (LevelObject *)field_24;
    if ((LevelObject *)field_20 != from)
      return;
    to = (LevelObject *)field_28;
  }
  from->getPosition(fromPosition);
  to->getPosition(toPosition);
  from->setPosition(toPosition[0], toPosition[1], toPosition[2]);
  to->setPosition(fromPosition[0], fromPosition[1], fromPosition[2]);
  turn = ((MotionEntity *)from)->getHeading();
  turn = (turn - ((MotionEntity *)to)->getHeading());
  app->context->wrapAngle(&turn);
  ((MotionEntity *)to)->startTurn(turn, 1.0f);   /* 1.0f */
  from->setVisible(0);
  to->setVisible(1);
  field_20 = (int32)to;
}

/* ==== 0x00120024  (file offset 0x20024)  enemy_set_target ============================================ */
/* GUESS: names. Makes one of the enemy's entities what the player's attacks hit: while the character is in
   a combat region, its current target and the enemy's own slot are cleared first; then by `how`, 1: the
   current target is field_24, 2: it is field_28, 3: the enemy's slot (by its number) is field_28; 4 (or
   another) only clears. Its alive behaviours set it, enemy_create and enemy_update clear it. Verified
   against the binary under emulation (unicorn, callees stubbed): 357 cases, the same. */
void Enemy::setTarget(int32 how)
{
  Character *character = ((Game *)app->pGame)->character;

  if (character->combatRegion != (CombatRegion *)0x0) {
    character->targets[0] = 0;
    character->targets[number] = 0;
  }
  if (how == 1)
    character->targets[0] = field_24;
  else if (how == 2)
    character->targets[0] = field_28;
  else if (how == 3)
    character->targets[number] = field_28;
}

/* ==== 0x0012059C  (file offset 0x2059C)  enemy_hurt_step ============================================= */
/* GUESS: names. An enemy's hurt step (its eighth action sequence, actionSteps[7]; enemy_hopper_turn and
   enemy_turn's case 3). In 0x65 it takes its model's position (field_20; type 1 field_134's, 0.5
   higher): at or below 0 health both its models (field_28, field_24) are hidden and it is done at once;
   else the effects' sound 2 plays when the sound is on, the effect field_6c appears there, field_27c
   higher, and plays animations[5] (animations_play), the enemy plays animations[4] once and waits for its
   end (effectUntil, animations_get_duration) in 0x66; then the effect is hidden, and in 0x67 it waits for
   enemy_end_attack and is back in 0x65, done. Returns 1 when done, else 0. Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
int32 Enemy::hurtStep(int32 now)
{
  float position[3];
  int32 done;

  done = 0;
  if (actionSteps[7] == 0x65) {
    if (type == 1) {
      field_134->getPosition(position);
      position[2] = (position[2] + 0.5f);
    }
    else
      ((LevelObject *)field_20)->getPosition(position);
    if (((health <= 0))) {
      ((LevelObject *)field_28)->setVisible(0);
      ((LevelObject *)field_24)->setVisible(0);
      return 1;
    }
    if (0 < app->progress->soundVolume && app->effects != (SoundSet *)0x0)
      app->effects->play(2);
    position[2] = (position[2] + field_27c);
    field_6c->setPosition(position[0], position[1], position[2]);
    field_6c->setVisible(1);
    app->animations->play(animations[5], 0);
    playAnimation(animations[4], 0);
    effectUntil = app->animations->getDuration(animations[4]) + now;
    actionSteps[7] = 0x66;
  }
  else if (actionSteps[7] == 0x66) {
    if (effectUntil <= now) {
      field_6c->setVisible(0);
      actionSteps[7] = 0x67;
    }
  }
  else if (actionSteps[7] == 0x67) {
    if (endAttack(now) != 0) {
      done = 1;
      actionSteps[7] = 0x65;
    }
  }
  return done;
}

/* ==== 0x00122954  (file offset 0x22954)  enemy_update ================================================ */
/* GUESS: name. One update of an enemy (vtable +4, called by combat_region_update with the current time and
   the time passed, in ms): waiting (1001) until its region lets it appear, alive (1002) while its health
   is above 0, dying (1003), gone (1004) for 1000 ms, then waiting again; at the end two countdowns go down
   by `elapsed`. When mode is 1 the binary tail-jumps (0x00122994) to the code at 0x0011db34 instead (no
   Ghidra function there; written inline below). float_compare_less / float_compare_equal are float
   compares whose result is in the condition flags (`bhi` at 0x00122a78, `bne` at 0x00122b28); the tests
   are written after the comma. Verified against the binary under emulation (unicorn, callees stubbed):
   12,000 cases, the same. */
void Enemy::update(int32 now, int32 elapsed)
{
  float angle;
  float position[3];

  getPlayerPoint(playerPoint);
  ((LevelObject *)(field_20))->getPosition(this->position);
  if (mode == 1) {
    /* ---- the code at 0x0011db34 */
    if (field_90 == 0x1b59) {              /* 7001 */
      app->hud->showTargetGauge = 0;
      setTarget(4);
      if (endAttack(now) == 0)
        return;
      if (type == 5 || type == 8) {
        app->animations->setSpeed(field_64, FLOAT_MINUS_1);
        playAnimation(field_64, 0);
        field_90 = INTEGER_7003;
        return;
      }
      if (type != 9)
        ((LevelObject *)field_28)->setVisible(0);
    }
    else {
      if (field_90 != 0x1b5b)              /* 7003 */
        return;
      if (app->animations->getState(field_64) != 4)
        return;
      app->animations->setSpeed(field_64, 1.0f);
      if (field_60 != 0)
        playAnimation(field_60, 1);
      field_68 = 0;
      angle = (app->context->directionTo(playerPoint[0], playerPoint[1], this->position[0], this->position[1]) + FLOAT_180);
      angle = (angle - ((MotionEntity *)field_20)->getHeading());
      app->context->wrapAngle(&angle);
      ((MotionEntity *)field_20)->startTurn(angle, 0.5f);
    }
    field_90 = INTEGER_7002;
    return;
  }
  switch(state) {
  case 1001:                                      /* waiting for the region */
    if (region->takeOne() != 0) {
      spawn();
      resetStates();
      state = INTEGER_1002;
      if (type == 2 || field_108 != 0) {   /* show its health bar */
        app->hud->showTargetGauge = 1;
        app->hud->targetHealth = (int32)health;
        app->hud->targetMaximumHealth = (int32)region->enemyMaximumHealth;
      }
    }
    break;
  case 1002:                                      /* alive */
    if ((!(health <= 0)) || field_88 == 0x7d4) {
      if (mode == 2 && field_130 == 0)
        (*field_19c)(this,now);
      else
        (*field_1a0)(this,now);
    }
    else {
      setTarget(4);
      state = INTEGER_1003;
    }
    break;
  case 1003:                                      /* dying */
    if (dyingStep(now) != 0) {
      app->hud->showTargetGauge = 0;
      state = 0x3ec;
      ((LevelObject *)field_28)->setVisible(0);
      *(int32 *)(field_28 + 0x34) = 0;
      if ((health == 0)) {   /* item drop where it was */
        ((LevelObject *)(field_20))->getPosition(position);
        region->itemDrops->spawnAround(position[0], position[1], position[2]);
      }
    }
    break;
  case 0x3ec:                                     /* 1004 gone: wait 1000 ms */
    if (wait(now, 1000) != 0)
      state = INTEGER_1001;
    break;
  }
  if (hitCooldownLeft > 0 && (hitCooldownLeft -= elapsed) <= 0)
    hitCooldownLeft = 0;
  if (field_12c > 0 && (field_12c -= elapsed) <= 0)
    field_12c = 0;
}

