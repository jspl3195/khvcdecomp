/* combat_region.cpp - CombatRegion */
#include "kh_mod.hpp"

/* ==== 0x0010B478  (file offset 0x0B478)  combat_region_create ======================================== */
/* GUESS: name. Sets up a "CombatRegion" level object (kind 4, 0x158 bytes, allocated when `region` is 0):
   inactive, waiting (state 1), no enemies yet (combat_region_setup makes them); returns it, or 0 when out
   of memory. Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the
   others of its round, the same. */
CombatRegion::CombatRegion(ISwerveObject *node, char *name) : LevelObject(node,name)   /* 0x158 bytes */
{
  active = 0;
  state = 1;
  turnTime = 0;
  turnPhase = 1;
  enemies = (Enemy **)0x0;
  field_148 = 1;
  turnEnemy = attackToken = 0;
  kind = 4;
}

/* ==== 0x0010C790  (file offset 0x0C790)  combat_region_destroy ======================================= */
/* GUESS: names. The combat region's destructor (kind 4; game_clear and game_destroy_children pick it by
   LevelObject.kind): each of its enemies (enemy_destroy), the enemies' array (not cleared), its item drops
   (item_drops_destroy), then the LevelObject part (level_object_destroy), and the region itself when
   `freeIt` is set (the binary's tail jump to helper_free at 0x0010c7f8). Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases, the same. */
CombatRegion::~CombatRegion()
{
  int32 i;

  for (i = 0; i < enemyCount; i++) {
    if (enemies[i] != (Enemy *)0x0)
      delete enemies[i];
  }
  operator delete[](enemies);
  if (itemDrops != (ItemDrops *)0x0)
    delete itemDrops;
}

/* ==== 0x0010D2FC  (file offset 0x0D2FC)  combat_region_all_enemies_defeated ========================== */
/* GUESS: names. 1 when no enemy of the region has health above 0 left (vtable slot +0x18,
   enemy_get_health), else 0 (float_compare_greater, then `bls` at 0x0010d330, written after the comma).
   Ghidra had dropped the enemy passed to the slot. Verified against the binary under emulation (unicorn,
   callees stubbed): 557 cases, the same. */
int32 CombatRegion::allEnemiesDefeated()
{
  float health;
  int32 i;

  for (i = 0; i < enemyCount; i++) {
    health = enemies[i]->getHealth();
    if ((health > 0))
      return 0;
  }
  return 1;
}

/* ==== 0x0010D354  (file offset 0x0D354)  combat_region_all_enemies_waiting =========================== */
/* GUESS: names. 1 when every enemy of the region is waiting to appear again (its class's slot 7,
   isWaiting: enemy_is_waiting for a plain enemy), or the region has none; 0 at the first one that is not.
   combat_region_update calls it in state 3 (the pause after the region stopped being active): with no
   enemies left in the wave and all of them waiting, the region goes back to state 1 for the next wave.
   Verified against the binary under emulation (unicorn, callees stubbed): 609 cases, the same. */
int32 CombatRegion::allEnemiesWaiting()
{
  int32 i;

  for (i = 0; i < enemyCount; i++) {
    if (enemies[i]->isWaiting() == 0)
      return 0;
  }
  return 1;
}

/* ==== 0x0010F2CC  (file offset 0x0F2CC)  combat_region_take_one ====================================== */
/* GUESS: name. Lets one more enemy of the current wave appear: takes one from enemiesLeftInWave and
   returns 1, or returns 0 when none is left. Called by every waiting enemy (enemy_update, state 1001).
   Verified against the binary under emulation (unicorn, callees stubbed): 622 cases, the same. */
int32 CombatRegion::takeOne()
{
  if (enemiesLeftInWave <= 0)
    return 0;
  enemiesLeftInWave--;
  return 1;
}

/* ==== 0x00114910  (file offset 0x14910)  combat_region_take_attack_token ============================= */
/* GUESS: names. Takes the region's attack token when no enemy holds it: returns 1 then, 0 when another
   enemy has it. Within a combat region only one enemy of type 1 at a time goes through its turn-and-act
   sequence (enemy_attack_step takes the token, enemy_end_attack gives it back with
   combat_region_release_attack_token; GUESS: an attack). Verified against the binary under emulation
   (unicorn, callees stubbed): 305 cases, the same. */
int32 CombatRegion::takeAttackToken()
{
  if (attackToken != 0)
    return 0;
  attackToken = 1;
  return 1;
}

/* ==== 0x00114A94  (file offset 0x14A94)  combat_region_hit_enemies =================================== */
/* GUESS: names. A player attack (character_update) against a combat region: every enemy takes the hit
   (enemy_take_hit, vtable slot +0x14, with `targetNumber`, the damage, the attack's position and the
   player's state; GUESS: `targetNumber` is 0 for an ordinary swing, else the locked target's number). When
   that leaves every enemy defeated and none left to come in the wave, the region shows its message
   (app_context_run_object_script with its nameId: 0x11E3EE3E while waves remain, as combat_region_update
   does when a wave starts; GUESS: 0x14F1CDC1 when it is cleared), goes back to waiting (state 1) and 1 is
   returned; else 0. Ghidra had built a 64-bit return from a leftover r1 (the restored `targetNumber`); the
   callers read only the low word. boss_combat_region_hit_target is the boss region's counterpart. Verified
   against the binary under emulation (unicorn, callees stubbed): 4,029 cases, the same. */
int32 CombatRegion::hitEnemies(int32 targetNumber, float damage, float x, float y, float z, int32 playerState)
{
  int32 i;

  for (i = 0; i < enemyCount; i++)
    enemies[i]->takeHit(targetNumber, damage, x, y, z, playerState);
  if (!allEnemiesDefeated() || enemiesLeftInWave != 0)
    return 0;
  app->context->runObjectScript(nameId, (wavesLeft != 0 ? 0x11E3EE3E : 0x14F1CDC1));
  state = 1;
  return 1;
}

/* ==== 0x00117DD8  (file offset 0x17DD8)  combat_region_setup ========================================= */
/* GUESS: name. Sets up a region from the level data (read from its scene node, node): the enemy type from
   the enemy name, the number of waves, enemies per wave, the enemies' maximum health (default 5.0 when the
   data gives 0), field_11c (default 1.0), field_120; then creates its enemies and its item drops. The two
   defaults are tested with float_compare_equal, a float compare that leaves its result in the condition
   flags (`streq` after it at 0x00117fdc / 0x00118000), as written after the comma. Verified against the
   binary under emulation (unicorn, callees stubbed): 1,437 cases, the same. */
void CombatRegion::setup(int32 context)
{
  int32 type;
  int32 i;

  LevelObject::setup((int32 *)context);
  if (app->context->nodeHasTag(node, STRING_SOLDIER) != 0)
    type = 3;
  else if (app->context->nodeHasTag(node, STRING_FLYINGSOLDIER) != 0)
    type = 4;
  else if (app->context->nodeHasTag(node, STRING_FLYINGMOOK) == 1)
    type = 2;
  else if (app->context->nodeHasTag(node, STRING_PURPLECROC) == 1)
    type = 5;
  else if (app->context->nodeHasTag(node, STRING_UMBRELLABIRD) == 1)
    type = 6;
  else if (app->context->nodeHasTag(node, STRING_BANDIT) == 1)
    type = 7;
  else if (app->context->nodeHasTag(node, STRING_POTSPIDER) == 1)
    type = 8;
  else if (app->context->nodeHasTag(node, STRING_MUMMY) == 1)
    type = 9;
  else if (app->context->nodeHasTag(node, STRING_DARKBALL) == 1)
    type = 10;
  else if (app->context->nodeHasTag(node, STRING_PIGSOLDIER) == 1)
    type = 0xb;
  else
    type = 1;                                     /* no name matched */
  enemyCount = type == 1 ? 2 : 1;
  app->context->userParameterGetInt(node, 0x369F84CA, &waves);
  wavesLeft = waves;
  app->context->userParameterGetInt(node, 0x0B63154F, &enemiesPerWave);
  if (enemyCount > enemiesPerWave)
    enemyCount = enemiesPerWave;
  app->context->userParameterGetFloat(node, 0x2E46DCB0, &enemyMaximumHealth);
  if ((enemyMaximumHealth == 0))
    enemyMaximumHealth = FLOAT_5;
  app->context->userParameterGetFloat(node, 0x13ADA166, &field_11c);
  if ((field_11c == 0))
    field_11c = 1.0f;              /* 1.0f */
  app->context->userParameterGetInt(node, 0x26B58FD6, &field_120);
  enemies = (Enemy * *)operator new[](enemyCount << 2);
  for (i = 0; i < enemyCount; i++)
    enemies[i] = new Enemy(i + 1, this, type);
  itemDrops = new ItemDrops(field_120 < 5 ? 1.0f : 2.0f);
}

/* ==== 0x0011A2F4  (file offset 0x1A2F4)  combat_region_update_turns ================================== */
/* GUESS: names. Gives a fighting region's enemies their turns, one at a time (combat_region_update, state
   2, every tick while the region is active). Between turns (turnPhase 1), once `now` is past turnTime, the
   next enemy (turnEnemy + 1, % enemyCount, rt_sdiv) gets its turn: mode 3 (enemy_enter_mode_3), and the
   turn lasts 5 s plus 1 s per point of its health then (enemy_get_health, float_to_int). During a turn
   (turnPhase 2) it ends when the time is up or the enemy is waiting to appear (enemy_is_waiting, asked
   only before the time is up), unless the enemy's field_130 is set; then every enemy goes back to mode 2
   (combat_region_enemies_enter_mode_2) and the next turn starts on a later tick. The binary reloads
   enemies[turnEnemy] for each call; r0 is left as those calls leave it, read by no caller. Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void CombatRegion::updateTurns(int32 now)
{
  if (turnPhase == 1) {
    if (turnTime >= now)
      return;
    turnEnemy = (int32)((turnEnemy + 1) % enemyCount);   /* % enemyCount */
    enemies[turnEnemy]->enterMode3();
    turnTime = now +
        (int32)(enemies[turnEnemy]->getHealth()) * 1000 + 5000;
    turnPhase = 2;
  }
  else if (turnPhase == 2) {
    if (turnTime >= now &&
        enemies[turnEnemy]->isWaiting() == 0)
      return;
    if (enemies[turnEnemy]->field_130 != 0)
      return;
    enemiesEnterMode2();
    turnTime = now;
    turnPhase = 1;
  }
  return;
}

/* ==== 0x0011DE64  (file offset 0x1DE64)  combat_region_release_attack_token ========================== */
/* GUESS: name. Gives the region's attack token back (see combat_region_take_attack_token). Verified
   against the binary under emulation (unicorn, callees stubbed): 266 cases, the same. */
void CombatRegion::releaseAttackToken()
{
  attackToken = 0;
}

/* ==== 0x0011F280  (file offset 0x1F280)  combat_region_enemies_enter_mode_2 ========================== */
/* GUESS: name. Puts every enemy of the region in mode 2 (their slot 3, enemy_enter_mode_2). Called by
   combat_region_update (state 3, before fighting again) and by the region's turn
   (combat_region_update_turns). Ghidra had dropped the enemy passed to the slot (r0, ldr r0, [r0, r4, lsl
   #2] at 0x0011f294). Verified against the binary under emulation (unicorn, callees stubbed): 1,512 cases,
   the same. */
void CombatRegion::enemiesEnterMode2()
{
  int32 i;

  for (i = 0; i < enemyCount; i++)
    enemies[i]->enterMode2();
}

/* ==== 0x0011F630  (file offset 0x1F630)  combat_region_enemies_enter_mode_1 ========================== */
/* GUESS: name. Puts every enemy of the region in mode 1 (their slot 2, enemy_enter_mode_1). Called by
   combat_region_update when the region stops being active while fighting (state 2 -> 3). Ghidra had
   dropped the enemy passed to the slot (r0, ldr r0, [r0, r4, lsl #2] at 0x0011f644). Verified against the
   binary under emulation (unicorn, callees stubbed): 1,488 cases, the same. */
void CombatRegion::enemiesEnterMode1()
{
  int32 i;

  for (i = 0; i < enemyCount; i++)
    enemies[i]->enterMode1();
}

/* ==== 0x00122F98  (file offset 0x22F98)  combat_region_update ======================================== */
/* GUESS: name. One update of a region (`now` is the current time and `elapsed` the time passed since the
   last update, in ms): resets its enemies when asked (field_148), runs the wave state machine, updates
   every enemy (vtable +4, enemy_update), then its item drops: the binary tail-jumps (0x00123124) to
   item_drops_update with region->itemDrops. Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases, the same. */
void CombatRegion::update(int32 now, int32 elapsed)
{
  int32 i;

  LevelObject::update(now, elapsed);
  if (field_148 != 0) {
    for (i = 0; i < enemyCount; i++) {
      enemies[i]->reset();
      enemies[i]->enterMode2();
    }
    field_148 = 0;
  }
  switch(state) {
  case 1:                                         /* waiting: start a wave */
    if (active != 0 && wavesLeft > 0) {
      state = 2;
      wavesLeft--;
      enemiesLeftInWave = enemiesPerWave;
    }
    break;
  case 2:                                         /* fighting */
    if (active == 0) {
      state = 3;
      enemiesEnterMode1();
      turnPhase = 1;
    }
    else
      updateTurns(now);
    break;
  case 3:
    if (active == 0)
      break;
    if (enemiesLeftInWave == 0 && allEnemiesWaiting() != 0) {
      state = 1;
      app->context->runObjectScript(nameId, 0x11E3EE3E);
    }
    else {
      enemiesEnterMode2();
      state = 2;
    }
    break;
  }
  for (i = 0; i < enemyCount; i++)
    enemies[i]->update(now, elapsed);   /* vtable +4: enemy_update */
  itemDrops->update(now, elapsed);
}

