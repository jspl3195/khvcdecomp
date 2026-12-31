/* item_drops.cpp - ItemDrops */
#include "kh_mod.hpp"

/* ==== 0x0010B014  (file offset 0x0B014)  item_drops_create =========================================== */
/* GUESS: name. The item drops' constructor (100 bytes, allocated when `drops` is 0; returns 0 when out of
   memory): the app (GetAppInstance), the munny a pickup gives (a float, its bits: 1.0 or 2.0, by the
   combat region's field_120), the ten balls (item_drops_find_balls) and all ten slots free. Made by
   combat_region_create and boss_combat_region_setup; item_drops_destroy is its destructor. Verified
   against the binary under emulation (unicorn, callees stubbed): 842 cases, the same. */
ItemDrops::ItemDrops(float munnyPerPickup)   /* 100 bytes */
{
  int32 i;

                    /* helper[48] void * GetAppInstance(void)  (AEEHelperFuncs +0xc0, via *(base-4)) */
  app = (KHApp *)(*g_pHelperFuncs->GetAppInstance)();
  this->munnyPerPickup = munnyPerPickup;
  findBalls();
  for (i = 0; i < 10; i++)
    timeLeft[i] = 0;
}

/* ==== 0x0010C66C  (file offset 0x0C66C)  item_drops_destroy ========================================== */
/* GUESS: name. The item drops' destructor: finds the ten balls again (item_drops_find_balls) and hides
   each one there is (level_object_set_visible with 0, as the script's setVis), then, when `freeSelf` is
   set, frees the object (the binary's conditional tail jump to helper_free, 0x0010c6ac). Called with 1 by
   the combat regions' destructors combat_region_destroy and boss_combat_region_destroy. Verified against
   the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
ItemDrops::~ItemDrops()
{
  int32 i;

  findBalls();
  for (i = 0; i < 10; i++)
    if (entities[i] != 0)
      ((LevelObject *)entities[i])->setVisible(0);
}

/* ==== 0x0010F244  (file offset 0x0F244)  item_drops_get_chances ====================================== */
/* GUESS: names. The chances (floats, their bits; they add up to 1.0) that a dropped item is of each kind
   (ItemDrops.kinds): [0] health, 1 - the health fraction; [1] MP, the rest times the MP missing; [2]
   munny, what is left. item_drops_spawn compares a random value with them for each item it drops. The
   binary computes the health fraction back from chances[0], and reads app->progress twice (the same
   pointer). Verified against the binary under emulation (unicorn, callees stubbed): 743 cases, the same.
   */
void ItemDrops::getChances(float *chances)
{
  Progress *progress = app->progress;
  float health;
  float points;
  float magic;

  health = (progress->health / progress->maximumHealth);
  chances[0] = (1.0f - health);   /* 1.0 - health */
  health = (1.0f - chances[0]);   /* 1.0 - chances[0]: the fraction again */
  points = (float)progress->magicPoints;
  magic = (points / (float)progress->maximumMagicPoints);   /* points / maximum */
  chances[1] = ((1.0f - magic) * health);  /* (1 - magic) * health */
  chances[2] = (health - chances[1]);
}

/* ==== 0x0010FB90  (file offset 0x0FB90)  item_drops_spawn_around ===================================== */
/* GUESS: name. Drops up to three items around (x, y, z) at no particular heading (item_drops_spawn with
   heading 0, any side, spread 2.0 and at least 0.1 out): the enemies' death (enemy_update). Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round,
   the same. */
void ItemDrops::spawnAround(float x, float y, float z)
{
  spawn(x, y, z, 0, 0, 0, 2.0f, FLOAT_0_POINT_1, 0);
}

/* ==== 0x0010FBF4  (file offset 0x0FBF4)  item_drops_spawn ============================================ */
/* GUESS: names. Drops up to three items (fewer when the slots run out: item_drops_find_free_slot) from (x,
   y, z + 1.0): with 15 random floats (random_floats), five per item, the first's magnitude against the
   chances (item_drops_get_chances) picks its kind (health, MP, munny: kinds, item_drops_show_kind), the
   next two times `spread` its offset (x, y) at the heading `heading` + `headingOffset`, pushed out to at
   least `minimum` either way and, for `signX` / `signY` not 0, made that sign; the fourth makes the move's
   time (500 - 600 ms: motion_entity_move_to to the ground there, game_get_surface_height) and the fifth
   its time on the ground (timeLeft, 15 - 20 s). The random floats are freed (the helper table's free).
   Used by the hitspheres (hitsphere_take_hit) and item_drops_spawn_around. Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
void ItemDrops::spawn(float x, float y, float z, float heading, int32 signX, int32 signY, float spread, float minimum, float headingOffset)
{
  float chances[3];
  float *random;
  float *row;
  float negativeMinimum;
  float direction;
  float dx;
  float dy;
  float sum;
  float height;
  float offset[3];
  int32 duration;
  int32 life;
  int32 found;
  int32 slot;
  int32 i;
  LevelObject *entity;

  z = (float)((double)z + ONE_DOUBLE);
  getChances(chances);
  random = app->context->randomFloats(15);
  negativeMinimum = -minimum;
  direction = (heading + headingOffset);
  for (i = 0; i < 3; i++) {
    slot = findFreeSlot();
    if (slot != -1 && entities[slot] != 0) {
      entity = (LevelObject *)entities[slot];
      entity->setPosition(x, y, z);
      row = random + 5 * i;
      if (((row[0] < 0)))
        row[0] = -row[0];
      if (((row[0] < chances[0])))
        kinds[slot] = 0;
      else {
        sum = (chances[0] + chances[1]);
        kinds[slot] = ((sum > row[0])) ? 1 : 2;
      }
      showKind(entity->node, kinds[slot]);
      dx = (spread * row[1]);
      dy = (spread * row[2]);
      duration = (int32)(row[3] * FLOAT_100) + 500;
      life = (int32)(row[4] * FLOAT_5000) + 15000;
      ((MotionEntity *)entity)->setHeading(direction);
      if (((dx >= 0)) &&
          ((dx < minimum)))
        dx = minimum;
      else if (((dx < 0)) &&
               ((negativeMinimum > dx)))
        dx = negativeMinimum;
      if (((dy >= 0)) &&
          ((dy < minimum)))
        dy = minimum;
      else if (((dy < 0)) &&
               ((negativeMinimum > dy)))
        dy = negativeMinimum;
      if (signX < 0) {
        if (((dx > 0)))
          dx = -dx;
      }
      else if (signX > 0 && ((dx < 0)))
        dx = -dx;
      if (signY < 0) {
        if (((dy > 0)))
          dy = -dy;
      }
      else if (signY > 0 && ((dy < 0)))
        dy = -dy;
      offset[0] = dx;
      offset[1] = dy;
      offset[2] = 0;
      ((MotionEntity *)entity)->rotateByHeading(offset);
      offset[0] = (offset[0] + x);
      offset[1] = (offset[1] + y);
      offset[2] = z;
      entity->setVisible(0);
      height = (offset[2] + FLOAT_5);
      height = ((Game *)app->pGame)->getSurfaceHeight(offset[0], offset[1], height, FLOAT_MINUS_1, &found, 0, FLOAT_0_POINT_001, 1);
      entity->setVisible(1);
      if (found != 0)
        offset[2] = height;
      ((MotionEntity *)entity)->beginMoveTo(offset[0], offset[1], offset[2], 0, 2, 2, 1, 0, duration, FLOAT_MINUS_1, 0xff, 0xff, 0xff, FLOAT_0_POINT_4, 0.5f, (LevelObject *)0x0);
      timeLeft[slot] = life;
    }
  }
  (*g_pHelperFuncs->free)(random);
}

/* ==== 0x00112C18  (file offset 0x12C18)  item_drops_find_free_slot =================================== */
/* GUESS: name. The first of the 10 item-drop slots whose timeLeft is 0, or -1 when all are in use. Called
   by item_drops_spawn (dropping items). Verified against the binary under emulation (unicorn, callees
   stubbed): 1,413 cases, the same. */
int32 ItemDrops::findFreeSlot()
{
  int32 i;

  for (i = 0; i < 10; i++)
    if (timeLeft[i] == 0)
      return i;
  return -1;
}

/* ==== 0x00112C44  (file offset 0x12C44)  item_drops_find_balls ======================================= */
/* GUESS: name. Finds the item drops' ten objects in the level: the balls "ball1" - "ball10"
   (ITEM_DROP_BALL_HASHES, their string_hash; copied to the stack first, as the binary does). Called by the
   constructor item_drops_create and the destructor item_drops_destroy. Verified against the binary under
   emulation (unicorn, callees stubbed): 421 cases, the same. */
void ItemDrops::findBalls()
{
  uint32 names[10];
  int32 i;

  memcpy(names, ITEM_DROP_BALL_HASHES, 0x28);
  for (i = 0; i < 10; i++)
    entities[i] = (int32)((Game *)app->pGame)->findObject(names[i]);
}

/* ==== 0x0011F2BC  (file offset 0x1F2BC)  item_drops_show_kind ======================================== */
/* GUESS: names. Shows the model of a dropped item's kind: of the item entity's three models (the user ids
   in DATA_AT_00126E14: health, MP, munny; Find, JSR-184 1.1, Object3D.find) only the one numbered `kind`
   is drawn (JSR-184 1.1, Node.setRenderingEnable), and the munny model (kind 2) is first scaled to
   munnyPerPickup on all three axes (Transformable.setScale). Each model found is released again; Find's
   result is not checked. Called by item_drops' spawning (item_drops_spawn). Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
void ItemDrops::showKind(ISwerveObject *item, int32 kind)
{
  uint32 ids[3];
  ISwerveObject *model;
  float scale[3];
  int32 shown;
  int32 i;

  for (i = 0; i < 3; i++)
    ids[i] = DATA_AT_00126E14[i];
  for (i = 0; i < 3; i++) {
    ((ISwerveObject3D *)item)->Find(ids[i], &model);
    shown = kind == i;
    if (shown && kind == 2) {
      scale[0] = munnyPerPickup;
      scale[1] = munnyPerPickup;
      scale[2] = munnyPerPickup;
      ((ISwerveTransformable *)model)->SetScale(scale);
    }
    ((ISwerveNode *)model)->SetRenderingEnable(shown);
    model->Release();
  }
}

/* ==== 0x001226E8  (file offset 0x226E8)  item_drops_update =========================================== */
/* GUESS: names. Updates the item drops (combat_region_update tail-jumps here with region->itemDrops at
   0x00123124; `now` is not read): each item's time runs down and it disappears at 0; one not moving
   (MotionEntity.moving) within 1.0 of the player (|dx| + |dy|, compared as a double) is picked up: health
   + 1.0, MP + 1 or munny, by its kind, and sound 5 of the app's effects plays (while soundVolume is above
   0, sound_set_play); in its last 5000 ms an item blinks (shown while time % 200 >= 100; rt_sdiv divides,
   the remainder in the high word). A moving item stays shown. Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
void ItemDrops::update(int32 now, int32 elapsed)
{
  float player[3];
  float item[3];
  float offsetX;
  float offsetY;
  double distance;
  int32 visible;
  int32 i;

  ((LevelObject *)((Game *)app->pGame)->character)->getPosition(player);
  for (i = 0; i < 10; i++) {
    if (timeLeft[i] <= 0)
      continue;
    timeLeft[i] -= elapsed;
    if (timeLeft[i] <= 0) {
      timeLeft[i] = 0;
      visible = 0;
    }
    else if (((MotionEntity *)entities[i])->moving != 0)
      visible = 1;
    else {
      ((LevelObject *)entities[i])->getPosition(item);
      offsetX = (player[0] - item[0]);
      offsetY = (player[1] - item[1]);
      if (((offsetX < 0)))
        offsetX = -offsetX;
      if (((offsetY < 0)))
        offsetY = -offsetY;
      distance = (double)(offsetX + offsetY);
      if (((distance < ONE_DOUBLE))) {   /* picked up */
        if (app->progress->soundVolume > 0 && app->effects != (SoundSet *)0x0)
          app->effects->play(5);
        if (kinds[i] == 0)
          app->progress->addHealth(1.0f);   /* health + 1.0 */
        else if (kinds[i] == 1)
          app->progress->addMagicPoints(1);
        else
          app->progress->addMunny((int32)(munnyPerPickup * 1.0f));
        timeLeft[i] = 0;
      }
      visible = timeLeft[i] >= 5000 ||               /* the last 5000 ms: blinking */
                (int32)(timeLeft[i] % 200) >= 100;
    }
    ((LevelObject *)entities[i])->setVisible(visible);
  }
}

