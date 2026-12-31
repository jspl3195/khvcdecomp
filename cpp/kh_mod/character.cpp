/* character.cpp - Character */
#include "kh_mod.hpp"

/* ==== 0x0010B70C  (file offset 0x0B70C)  character_create ============================================ */
/* GUESS: names. The player's character's constructor (0x338 bytes, allocated when `character` is 0;
   returns 0 when out of memory): a motion entity (motion_entity_create) of kind 2, in state 0xc,
   controllable, with a random spell selected (8) and no animations (-1); the rest cleared (its scene
   objects are found later, by character_setup). Made once, by the game's set-up, from the scene node with
   user id 0x0AD65F3D, named "Character" (Game.character). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
Character::Character(ISwerveObject *node, char *name) : MotionEntity(node,name)   /* 0x338 bytes */
{
  int32 i;

  kind = 2;
  state = 0xc;
  field_1cc = 10;
  controllable = 1;
  layered = 0;
  forwardsHeld = 0;
  backwardsHeld = 0;
  leftHeld = 0;
  rightHeld = 0;
  actionHeld = 0;
  animation = -1;
  field_290 = 0;
  channelTwoAnimation = -1;
  channelThreeAnimation = -1;
  field_228 = 7;
  selectedSpell = 8;
  field_224 = 0;
  spellEffect = (LevelObject *)0x0;
  for (i = 0; i < 3; i++)
    targets[i] = 0;
  attackTime = 0;
  combatRegion = (CombatRegion *)0x0;
  bossCombatRegion = (BossCombatRegion *)0x0;
  field_1dc = (ISwerveObject *)0x0;
  field_1e0 = (ISwerveObject *)0x0;
  field_1e4 = (ISwerveObject *)0x0;
  field_1e8 = (ISwerveObject *)0x0;
  field_1ec = (ISwerveObject *)0x0;
  field_244 = 0;
  carried = (LevelObject *)0x0;
  mirrorObject = (LevelObject *)0x0;
  field_120 = 0;
  field_124 = 0;
  field_284 = 0;
}

/* ==== 0x0010C92C  (file offset 0x0C92C)  character_destroy =========================================== */
/* GUESS: name. The player character's destructor (kind 2; the game's teardown, for Game.character): takes
   its shadow out of the game's scene (app_context_remove_object from Game.root, keeping its animations),
   releases its Swerve objects field_1e0, field_1e4, field_1e8, field_1ec and field_1dc, then the
   MotionEntity part (motion_entity_destroy with 0) and the character itself when `freeIt` is set (the
   binary's tail jump to helper_free at 0x0010c9d4). Verified against the binary under emulation (unicorn,
   callees stubbed): 3,000 cases with the others of its round, the same. */
Character::~Character()
{
  if (shadow != (ISwerveObject *)0x0)
    app->context->removeObject(shadow, ((Game *)app->pGame)->root, 0);
  if (field_1e0 != (ISwerveObject *)0x0)
    field_1e0->Release();
  if (field_1e4 != (ISwerveObject *)0x0)
    field_1e4->Release();
  if (field_1e8 != (ISwerveObject *)0x0)
    field_1e8->Release();
  if (field_1ec != (ISwerveObject *)0x0)
    field_1ec->Release();
  if (field_1dc != (ISwerveObject *)0x0)
    field_1dc->Release();
}

/* ==== 0x0010DB04  (file offset 0x0DB04)  character_attack ============================================ */
/* GUESS: names. Starts the player's attack `attack` (field_228): 7 the keyblade, 0 - 2 a spell (the Magic
   key, character_on_key, and the script's attack). Only in states 0, 1, 0xc and 0xe. With a target
   (targets[0]) it faces it (its position kept in targetPosition) and the distance is to it; without one
   the distance is the time's (field_88) remainder by 30, over 10. The keyblade (field_1cc 10: free to act;
   else animation 19 on channel 2, 300 ms): within 1.0 animation 17 (700 ms) or 19 (300 ms, odd times) on
   channel 2 and 18 on 3; within 2.0 animations 15 and 16 (300 ms); farther 21 on channel 0 (250 ms). A
   spell needs field_1cc 10 and MP: its effect object (0x24D6C48B, 0x36420037, 0x2DF1CDEC; spellEffect) is
   shown at field_1ec's world position, facing the character's heading, and its animation (0x14A090F6,
   0x387C837A, 0x254FCFF2) plays; spells 0 and 1 with a target last the distance * 100 ms, and spell 0 also
   sends 0x3361CE32 to the target (motion_entity_move_to, 300 ms delay); spell 2 lasts 750 ms. Then sound
   12, one MP off ("OUT_OF_MAGIC" at 0), animation 15 on channel 2 and 16 (farther than 1.0) or 18 on 3.
   Either way the state becomes 0xd and the shadow is hidden (SetRenderingEnable 0, the binary's tail jump
   at 0x0010e054); the keyblade's sound 3 is the binary's tail jump to sound_set_play (0x0010dd38).
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void Character::attack(int32 attack)
{
  float distance;
  double distanceDouble;
  float length;
  int32 animation;
  LevelObject *object;
  float position[3];
  float dz;
  float dy;
  int32 state;

  state = this->state;
  if (state != 0xc && state != 0xe && state != 0 && state != 1)
    return;
  if (state == 0xd)
    return;
  field_228 = attack;
  if (targets[0] != 0) {
    ((LevelObject *)targets[0])->getPosition(targetPosition);
    setHeading(app->context->directionTo(this->position[0], this->position[1], targetPosition[0], targetPosition[1]));
    dz = (this->position[2] - targetPosition[2]);
    dy = (this->position[1] - targetPosition[1]);
    distance = app->context->vectorLength3((this->position[0] - targetPosition[0]), dy, dz);
  }
  else
    distance = ((float)((int32)(this->updateTime % 30)) / FLOAT_10);
  if (field_228 == 7) {
    stopAnimations();
    if (field_1cc != 10) {
      playAnimation(animations[19], 2, 0);
      attackTime = 300;
    }
    else {
      distanceDouble = (double)distance;
      if (((distanceDouble <= ONE_DOUBLE))) {
        if ((this->updateTime & 1) == 0) {
          playAnimation(animations[17], 2, 0);
          attackTime = 700;
        }
        else {
          playAnimation(animations[19], 2, 0);
          attackTime = 300;
        }
        playAnimation(animations[18], 3, 0);
      }
      else if (((distanceDouble <= TWO_DOUBLE))) {
        playAnimation(animations[15], 2, 0);
        playAnimation(animations[16], 3, 0);
        attackTime = 300;
      }
      else {
        playAnimation(animations[21], 0, 0);
        attackTime = 250;
      }
    }
    this->state = 0xd;
    ((ISwerveNode *)shadow)->SetRenderingEnable(0);
    if (app->progress->soundVolume > 0 && app->effects != (SoundSet *)0x0)
      app->effects->play(3);
    return;
  }
  if (field_1cc != 10 || app->progress->magicPoints <= 0)
    return;
  animation = -1;
  if (field_228 == 0) {
    spellEffect = ((Game *)app->pGame)->findObject(0x24D6C48B);
    animation = app->animations->find(0x14A090F6);
  }
  else if (field_228 == 1) {
    spellEffect = ((Game *)app->pGame)->findObject(0x36420037);
    animation = app->animations->find(0x387C837A);
  }
  else if (field_228 == 2) {
    spellEffect = ((Game *)app->pGame)->findObject(0x2DF1CDEC);
    animation = app->animations->find(0x254FCFF2);
  }
  if (spellEffect != (LevelObject *)0x0) {
    app->context->nodeGetWorldPosition(position, field_1ec);
    spellEffect->setVisible(1);
    spellEffect->setPosition(position[0], position[1], position[2]);
    ((MotionEntity *)spellEffect)->setHeading(heading);
    app->animations->play(animation, 0);
    if (field_228 == 0 || field_228 == 1) {
      if (targets[0] != 0) {
        dz = (targetPosition[2] - position[2]);
        dy = (targetPosition[1] - position[1]);
        length = app->context->vectorLength3((targetPosition[0] - position[0]), dy, dz);
        attackTime = (int32)(length * FLOAT_100);
        if (field_228 == 0) {
          object = ((Game *)app->pGame)->findObject(0x3361CE32);
          if (object != (LevelObject *)0x0) {
            object->setVisible(0);
            object->setPosition(position[0], position[1], position[2]);
            ((MotionEntity *)object)->beginMoveTo(targetPosition[0], targetPosition[1], targetPosition[2], 0, 0, 0, 0, 300, 0xffffffff, FLOAT_10, 0xff, 0xff, 0, 0, 0, (LevelObject *)0x0);
          }
        }
      }
    }
    else if (field_228 == 2)
      attackTime = INTEGER_750;
  }
  if (app->progress->soundVolume > 0 && app->effects != (SoundSet *)0x0)
    app->effects->play(12);
  app->progress->magicPoints--;
  if (app->progress->magicPoints == 0)
    app->progress->setStatus(STRING_OUT_OF_MAGIC_00126FBC, 1);
  stopAnimations();
  playAnimation(animations[15], 2, 0);
  distanceDouble = (double)distance;
  if (((ONE_DOUBLE < distanceDouble)))
    animation = animations[16];
  else
    animation = animations[18];
  playAnimation(animation, 3, 0);
  this->state = 0xd;
  ((ISwerveNode *)shadow)->SetRenderingEnable(0);
}

/* ==== 0x0010E448  (file offset 0x0E448)  character_block_move ======================================== */
/* GUESS: names. Stops the character's move (`move`, x, y, z floats) at the game's blocking shapes and
   returns 1 when a part was blocked (else 0). In states 0 - 3, 0xc, 0xe and 0x10, or with field_1cc 8 or
   0xb: the X move, then the Y move, then (when neither was blocked) both, each blocked only when a shape
   is found both at its height and at its height plus the move's z (game_find_blocking_shape; for both,
   plus field_288 too); a blocked part is zeroed (all three for both) and the character turns by 5 degrees
   the way the first shape gives (collision_shape_turn_direction, motion_entity_turn), once per call, so it
   slides along the wall. In the climbing states 4 - 6, rising with its middle (z plus half its height,
   level_object_get_height) above climbTop, or sinking below climbBase (the move then stops at it;
   orbitCenter and field_244 cleared), it steps off: field_1cc 0xb, state 0, and a step of radius (times -2
   with half its height up, when rising) along its heading (motion_entity_rotate_by_heading,
   motion_entity_move_by). Then, in states 0 - 2 with field_1cc not 8 or 0xb and neither field_298 nor
   field_29c set, it enters state 0xe when it is in an active (combat or boss) region, else 0xc
   (character_set_state). Verified against the binary under emulation (unicorn, callees stubbed): 3,000
   cases, the same. */
int32 Character::blockMove(float *move)
{
  CollisionShape *shape;
  double wide;
  float step[3];
  float x;
  float y;
  float z;
  float heading;
  float half;
  int32 direction;
  int32 blocked = 0;
  int32 turned = 0;
  int32 blockedX = 0;
  int32 blockedY = 0;
  int32 stepOff = 0;

  if (state == 0xc || state == 0xe || state == 0 ||
      state == 1 || state == 2 || state == 3 ||
      state == 0x10 || field_1cc == 8 || field_1cc == 0xb) {
    wide = (double)move[0];
    if ((!(wide == ZERO_DOUBLE))) {
      shape = ((Game *)app->pGame)->findBlockingShape((position[0] + move[0]), position[1], position[2]);
      if (shape != (CollisionShape *)0x0) {
        z = (position[2] + move[2]);
        if (((Game *)app->pGame)->findBlockingShape((position[0] + move[0]), position[1], z) != (CollisionShape *)0x0) {
          heading = getHeading();
          x = position[0];
          direction = shape->turnDirection(x, position[1], (x + move[0]), position[1], heading);
          if (direction != 0) {
            turn(((float)direction * FLOAT_5));
            turned = 1;
          }
          blocked = 1;
          blockedX = 1;
          move[0] = 0;
        }
      }
    }
    wide = (double)move[1];
    if ((!(wide == ZERO_DOUBLE))) {
      shape = ((Game *)app->pGame)->findBlockingShape(position[0], (position[1] + move[1]), position[2]);
      if (shape != (CollisionShape *)0x0) {
        z = (position[2] + move[2]);
        if (((Game *)app->pGame)->findBlockingShape(position[0], (position[1] + move[1]), z) != (CollisionShape *)0x0) {
          if (turned == 0) {
            heading = getHeading();
            y = position[1];
            direction = shape->turnDirection(position[0], y, position[0], (y + move[1]), heading);
            if (direction != 0) {
              turn(((float)direction * FLOAT_5));
              turned = 1;
            }
          }
          blocked = 1;
          blockedY = 1;
          move[1] = 0;
        }
      }
    }
    if ((blockedX | blockedY) == 0) {
      y = (position[1] + move[1]);
      x = (position[0] + move[0]);
      shape = ((Game *)app->pGame)->findBlockingShape(x, y, position[2]);
      if (shape != (CollisionShape *)0x0) {
        z = ((position[2] + move[2]) + field_288);
        y = (position[1] + move[1]);
        x = (position[0] + move[0]);
        if (((Game *)app->pGame)->findBlockingShape(x, y, z) != (CollisionShape *)0x0) {
          if (turned == 0) {
            heading = getHeading();
            y = position[1];
            z = (y + move[1]);
            x = position[0];
            direction = shape->turnDirection(x, y, (x + move[0]), z, heading);
            if (direction != 0)
              turn(((float)direction * FLOAT_5));
          }
          move[0] = 0;
          move[1] = 0;
          move[2] = 0;
          blocked = 1;
        }
      }
    }
  }
  if (state == 4 || state == 6 || state == 5) {
    wide = (double)move[2];
    if (((ZERO_DOUBLE < wide))) {
      half = (getHeight() * 0.5f);   /* 0.5f */
      z = ((position[2] + half) + move[2]);
      if (((z > climbTop))) {
        field_1cc = 0xb;
        state = 0;
        step[0] = 0;
        step[1] = 0;
        step[2] = 0;
        step[1] = (radius * -2.0f);   /* -2.0f */
        step[2] = half;
        stepOff = 1;
      }
    }
    else {
      wide = (double)move[2];
      if (((wide < ZERO_DOUBLE))) {
        z = (position[2] + move[2]);
        if (((z < climbBase))) {
          move[2] = (climbBase - position[2]);
          field_1cc = 0xb;
          state = 0;
          orbitCenter = (LevelObject *)0x0;
          field_244 = 0;
          step[0] = 0;
          step[1] = 0;
          step[2] = 0;
          step[1] = radius;
          stepOff = 1;
        }
      }
    }
    if (stepOff != 0) {
      rotateByHeading(step);
      moveBy(step[0], step[1], step[2], 0);
    }
  }
  if ((state == 0 || state == 1 || state == 2) &&
      field_1cc != 8 && field_1cc != 0xb &&
      field_29c == 0 && field_298 == 0)
    setState((combatRegion != (CombatRegion *)0x0 &&
                         combatRegion->active != 0) ||
                        (bossCombatRegion != (BossCombatRegion *)0x0 &&
                         bossCombatRegion->active != 0) ? 0xe : 0xc);
  return blocked;
}

/* ==== 0x0010F1FC  (file offset 0x0F1FC)  character_die =============================================== */
/* GUESS: name. The player's death (from progress_add_health when the health drops to 0, at 0x0010d188, and
   character_update_animations at 0x0011c310, both by tail jumps; a routine Ghidra has no function for,
   written from its disassembly, 0x0010f1fc - 0x0010f238): the sequence 0x0493FC17 of the object
   0x21BF9442's node starts (game_find_object, game_start_sequence), then the death music
   (app_context_set_music MUSIC_DEATH, "death.mid"; the binary's tail jump at 0x0010f238). Verified against
   the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void Character::die()
{
  LevelObject *object = ((Game *)app->pGame)->findObject(0x21BF9442);

  ((Game *)app->pGame)->startSequence(object->node, 0x0493FC17);
  app->context->setMusic(MUSIC_DEATH);
}

/* ==== 0x00110190  (file offset 0x10190)  character_fit_move ========================================== */
/* GUESS: names. Fits the player's move `move` (x, y, z, floats) for this update to the ground, from its
   update (character_update); returns the new field_1cc (the movement mode), or -1 to keep it. Rising, a
   ceiling closer than its height + 0.1 above the target stops the climb (move z 0; a
   game_get_surface_height upwards). Only in states 0 - 3, 0xc - 0xe and 0x10. The ground under the target,
   looked for from its height above it (3.0 in state 3, swimming; 0.001 in modes 8 and 0xb), is handed back
   in `ground` when asked; `drop` is the fall this update (the elapsed time * field_294, 0 swimming) and
   `step` field_288 (0 when swimming with swimNoClimb). Swimming: found, not below, it climbs up to `step`
   (move z the rise) or stops (the move cleared). Falling (0xb): below, it falls at most `drop`; above,
   more than `step` stops it in x and y, else it lands on it (z less the rise; mode 10 with field_29c, else
   9). On the ground (10): when it falls away by more than `drop` (not 0) the character lets go of what it
   carries (character_drop; with field_29c it first steps 0.5 forwards in state 2, backwards otherwise:
   motion_entity_move_to) and starts falling (0xb); else it climbs up to `step` or stops. Verified against
   the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
int32 Character::fitMove(float *move, float *ground)
{
  float height;
  float drop;
  float step;
  float x;
  float y;
  float z;
  float surface;
  float rise;
  float offset[3];
  int32 found;
  int32 state;
  int32 mode;

  mode = -1;
  height = getHeight();
  if (((move[2] > 0))) {
    z = (position[2] + move[2]);
    y = (position[1] + move[1]);
    x = (position[0] + move[0]);
    rise = (((Game *)app->pGame)->getSurfaceHeight(x, y, z, 1.0f, &found, 0, radius, 1) - position[2]);
    if (found != 0) {
      rise = (rise - (height + FLOAT_0_POINT_1));
      if (((rise < 0)))
        move[2] = 0;
    }
  }
  state = this->state;
  if (state != 0xc && state != 0xe && state != 0 && state != 1 && state != 2 && state != 3 &&
      state != 0x10 && state != 0xd)
    return mode;
  drop = ((float)updateElapsed * field_294);
  if (state == 3) {
    height = FLOAT_3;
    drop = 0;
  }
  step = field_288;
  if (field_1cc == 8 || field_1cc == 0xb)
    height = FLOAT_0_POINT_001;
  z = ((position[2] + move[2]) + height);
  y = (position[1] + move[1]);
  x = (position[0] + move[0]);
  surface = ((Game *)app->pGame)->getSurfaceHeight(x, y, z, FLOAT_MINUS_1, &found, 1, radius, 1);
  rise = (surface - position[2]);
  if (ground != 0)
    *ground = surface;
  if (this->state == 3) {
    if (swimNoClimb != 0)
      step = 0;
    if (found == 0 || ((rise < 0)))
      return mode;
    if (((rise > step)))
      move[0] = move[1] = move[2] = 0;
    else
      move[2] = rise;
  }
  else if (field_1cc == 0xb) {
    if (((rise < 0))) {
      if (!((rise > drop))) {
        move[2] = drop;
        return mode;
      }
      move[2] = rise;
    }
    else {
      if (((rise > step))) {
        move[0] = move[1] = 0;
        return mode;
      }
      move[2] = (move[2] - rise);
    }
    mode = field_29c != 0 ? 10 : 9;
  }
  else if (field_1cc == 10) {
    if (((rise < drop)) &&
        !((drop == 0))) {
      mode = 0xb;
      if (field_29c != 0) {
        offset[0] = 0;
        offset[1] = this->state == 2 ? 0.5f : -0.5f;
        offset[2] = 0;
        rotateByHeading(offset);
        offset[0] = (offset[0] + position[0]);
        offset[1] = (offset[1] + position[1]);
        offset[2] = (offset[2] + position[2]);
        beginMoveTo(offset[0], offset[1], offset[2], 0, 0, 0, 0, 0, 0xffffffff, FLOAT_5, 0xff, 0xff, 0xff, 0, 0, (LevelObject *)0x0);
      }
      dropItem(0, carried);
    }
    else if (((rise > step)))
      move[0] = move[1] = move[2] = 0;
    else
      move[2] = rise;
  }
  return mode;
}

/* ==== 0x00110564  (file offset 0x10564)  character_drop ============================================== */
/* GUESS: names. Puts down what the character carries (character_lift), if anything: the lifting animation
   rewound, the character back to state 0xc (character_set_state), and the carried object moved
   (motion_entity_move_to) either to `target`'s position or to a point near the character: an offset of (0,
   -5.0, 0), or (0, 1.5, 0) when `notBehind` is 0 (the script's DROP BEHIND), turned by its heading, from
   its position at its top (position z plus its height). motion_entity_move_to's fifth argument is 1 for
   that computed point and 0 for a target. The script's DROP passes its flag 0 and object; the character's
   update passes its carried object as the target. Verified against the binary under emulation (unicorn,
   callees stubbed): 3,000 cases, the same. */
void Character::dropItem(int32 notBehind, LevelObject *target)
{
  float offset[3];
  float position[3];
  int32 computed = 1;

  if (carried == (LevelObject *)0x0)
    return;
  app->animations->rewind(animations[25]);
  setState(0xc);
  if (target != (LevelObject *)0x0) {
    target->getPosition(position);
    computed = 0;
  }
  else {
    offset[0] = 0;
    offset[1] = 0;
    offset[2] = 0;
    offset[1] = notBehind != 0 ? FLOAT_MINUS_5 : 1.5f;   /* -5.0, or 1.5 */
    rotateByHeading(offset);
    position[0] = (this->position[0] + offset[0]);
    position[1] = (this->position[1] + offset[1]);
    position[2] = ((getHeight() + this->position[2]) + offset[2]);
  }
  ((MotionEntity *)carried)->beginMoveTo(position[0], position[1], position[2], computed, 2, 2, 1, 0, 0xffffffff, FLOAT_7_POINT_5, 1, 1, 1, 0, 0, carried);
  carried = (LevelObject *)0x0;
}

/* ==== 0x0011386C  (file offset 0x1386C)  character_move_by_keys ====================================== */
/* GUESS: names. The character's move from the held movement keys (character_update; `move` the x, y, z
   step it builds, in the character's frame until motion_entity_rotate_by_heading turns it): with
   controlDirection -1 forwards and backwards, and left and right, swap. field_298 (it turned) and
   field_29c (it moved) are cleared first; a turn is updateElapsed * field_118 degrees (motion_entity_turn,
   left positive). In states 0xc and 0xe backwards enters state 2, and any other key state 0
   (character_set_state). In states 0 - 2, while field_1cc is 10, left / right turn, and forwards in state
   0 (walk) or 1, or backwards in 2, steps along y at speeds[0], [1] or [2] times updateElapsed (back:
   positive, the walk animations animations[5] and [6] at speed -1.0; state 0 sets them to 1.0); in state
   0x10 the same at speeds[0] once animations[25] has ended (animations_get_state 4); in state 3 left /
   right turn (reading the raw keys) and forwards steps at speeds[3] (backwards only marks the move); in
   states 4 - 6 (6 turns the other way) forwards climbs at speeds[4] and backwards descends at speeds[5]
   (state 5 or 6) or [4]. Then with field_1cc 8 or 0xb a fall step of speeds[6] times updateElapsed is
   taken, and with 8 it is spent from field_290 (from field_28c when the last update's field_1cc,
   field_1d4, was not 8) down and back; once field_290 runs out field_1cc becomes 0xb. Verified against the
   binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void Character::moveByKeys(float *move)
{
  MotionEntity *entity = this;
  float turn;
  float step;
  uint8 forwards;
  uint8 backwards;
  uint8 left;
  uint8 right;
  int32 mode;

  turn = ((float)updateElapsed * entity->field_118);
  field_298 = 0;
  field_29c = 0;
  forwards = forwardsHeld;
  backwards = backwardsHeld;
  left = leftHeld;
  right = rightHeld;
  if (controlDirection == -1) {
    forwards = backwardsHeld;
    backwards = forwardsHeld;
    left = rightHeld;
    right = leftHeld;
  }
  if (state == 0xc || state == 0xe) {
    if (backwards == 1)
      state = 2;
    else if (left == 1 || right == 1 || forwards == 1 || actionHeld == 1)
      setState(0);
  }
  if (state == 0 || state == 1 || state == 2) {
    if (field_1cc == 10) {
      if (left == 1) {
        entity->turn(turn);
        if (right == 1)
          entity->turn(-turn);
        field_298 = 1;
      }
      else if (right == 1) {
        entity->turn(-turn);
        field_298 = 1;
      }
      if (state == 0) {
        if (forwards == 1) {
          step = field_1cc == 8 ? 0 :
                 ((float)updateElapsed * entity->speeds[0]);
          move[1] = -step;
          field_29c = 1;
          entity->rotateByHeading(move);
          app->animations->setSpeed(animations[5], 1.0f);   /* 1.0 */
          app->animations->setSpeed(animations[6], 1.0f);
        }
      }
      else if (state == 1) {
        if (forwards == 1) {
          step = field_1cc == 8 ? 0 :
                 ((float)updateElapsed * entity->speeds[1]);
          move[1] = -step;
          field_29c = 1;
          entity->rotateByHeading(move);
        }
      }
      else if (backwards == 1) {
        move[1] = ((float)updateElapsed * entity->speeds[2]);
        app->animations->setSpeed(animations[5], FLOAT_MINUS_1);
        app->animations->setSpeed(animations[6], FLOAT_MINUS_1);
        field_29c = 1;
        entity->rotateByHeading(move);
      }
    }
  }
  else if (state == 0x10) {
    if (app->animations->getState(animations[25]) == 4) {
      if (left == 1) {
        entity->turn(turn);
        if (right == 1)
          entity->turn(-turn);
        field_298 = 1;
      }
      else if (right == 1) {
        entity->turn(-turn);
        field_298 = 1;
      }
      if (forwards == 1) {
        step = ((float)updateElapsed * entity->speeds[0]);
        move[1] = -step;
        field_29c = 1;
        entity->rotateByHeading(move);
      }
    }
  }
  else if (state == 3) {
    if (left == 1 || right == 1) {
      if (leftHeld == 1)
        entity->turn(turn);
      if (rightHeld == 1)
        entity->turn(-turn);
      field_298 = 1;
      field_29c = 1;
    }
    if (forwards == 1) {
      step = ((float)updateElapsed * entity->speeds[3]);
      move[1] = -step;
      field_29c = 1;
      entity->rotateByHeading(move);
    }
    else if (backwards == 1) {
      field_29c = 1;
      entity->rotateByHeading(move);
    }
  }
  else if (state == 6 || state == 5 || state == 4) {
    if (state == 6) {
      if (left == 1) {
        entity->turn(-turn);
        if (right == 1)
          entity->turn(turn);
        field_298 = 1;
      }
      else if (right == 1) {
        entity->turn(turn);
        field_298 = 1;
      }
    }
    if (forwards == 1 || backwards == 1) {
      if (forwards == 1)
        move[2] = ((float)updateElapsed * entity->speeds[4]);
      if (backwards == 1) {
        if (state == 6 || state == 5)
          step = ((float)updateElapsed * entity->speeds[5]);
        else
          step = ((float)updateElapsed * entity->speeds[4]);
        move[2] = -step;
      }
      field_29c = 1;
    }
  }
  mode = field_1cc;
  if (mode == 8 || mode == 0xb) {
    step = ((float)updateElapsed * entity->speeds[6]);
    if (mode == 8) {
      if (field_1d4 != 8)
        field_290 = field_28c;
      if (((step > field_290))) {
        step = field_290;
        field_290 = 0;
        field_1cc = 0xb;
      }
      else
        field_290 = (field_290 - step);
      move[2] = step;
      move[1] = -step;
      entity->rotateByHeading(move);
    }
  }
}

/* ==== 0x0011492C  (file offset 0x1492C)  character_stop_animations =================================== */
/* GUESS: name. Stops the character's current animations at once (animations_stop, `immediately` 1) and
   forgets them (-1): its channel-0 animation, or, while `layered`, those of channels 3 and 2. `layered` is
   left as it is. Called before another animation is started, and by the script's setUpdateOff. Verified
   against the binary under emulation (unicorn, callees stubbed): 304 cases, the same. */
void Character::stopAnimations()
{
  if (layered == 0) {
    app->animations->stop(animation, 1);
    animation = -1;
  }
  else {
    app->animations->stop(channelThreeAnimation, 1);
    app->animations->stop(channelTwoAnimation, 1);
    channelTwoAnimation = -1;
    channelThreeAnimation = -1;
  }
}

/* ==== 0x0011498C  (file offset 0x1498C)  character_take_hit ========================================== */
/* GUESS: names. The player's character is hit for `damage` (a float, its bits): it is pushed 0.25 along y
   (motion_entity_translate_by, relative), plays animations[22] (channel 0, once), the effects' sound 1
   plays when the sound is on, the player loses damage / Progress.levelRewardThreeCount (its defence;
   progress_add_health with the negated damage) and it is in state 0xf (set directly, not through
   character_set_state). Used by the script's HIT command and enemy_hit_player_if_near. Verified against
   the binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the
   same. */
void Character::takeHit(float damage)
{
  Progress *progress;

  translateBy(0, 0.25f, 0, 1);
  playAnimation(animations[22], 0, 0);
  if (0 < app->progress->soundVolume && app->effects != (SoundSet *)0x0)
    app->effects->play(1);
  progress = app->progress;
  progress->addHealth((-damage / (float)progress->levelRewardThreeCount));
  state = 0xf;
}

/* ==== 0x00118318  (file offset 0x18318)  character_setup ============================================= */
/* GUESS: name. Sets up the player's character (called with game->character by game_setup; `error` is
   passed on to the MotionEntity set-up, motion_entity_setup): - three parameters from its level data
   (user_parameter_get_float): field_28c, field_288, and field_294 from float_divide of a value and 1000.0;
   - the indexes of its 29 animations by user id (the table at 0x00126EA8), the priorities of 16 of them
   (animation slots from the table at 0x00126F1C, priorities from 0x00126F5C), speed 2.0 for animations
   9-12 and 1.5 for 19, 21 and 27; - five objects of the game's scene by user id (Find, JSR-184 1.1,
   Object3D.find), the "CharacterShadow" scene (app_context_add_object) and two level objects by name hash
   (game_find_object); then level_object_set_picking(character, 0). Ghidra dropped the fifth Find's output
   (+0x1ec) and the 0 passed to slots +0x8c and +0x94 (JSR-184 1.1, Node.setRenderingEnable and
   Node.setPickingEnable). Verified against the binary under emulation (unicorn, callees stubbed): 3,000
   cases, the same. */
void Character::setup(int32 *error)
{
  Animations *animations = app->animations;
  ISwerveObject *scene = *(ISwerveObject **)app->pGame;   /* Game.root */
  int32 userIds[29];
  int32 slots[16];
  int32 priorities[16];
  float value;
  int32 i;

  MotionEntity::setup(error);
  app->context->userParameterGetFloat(node, 0x2073D363, &field_28c);
  app->context->userParameterGetFloat(node, 0x1932DEDD, &value);
  field_294 = (value / FLOAT_1000);
  app->context->userParameterGetFloat(node, 0x1218EC09, &field_288);

  memcpy(userIds, (void *)DATA_AT_00126EA8, 0x74);
  for (i = 0; i < 29; i++)
    this->animations[i] = animations->find(userIds[i]);
  memcpy(slots, (void *)DATA_AT_00126F1C, 0x40);
  memcpy(priorities, (void *)DATA_AT_00126F5C, 0x40);
  for (i = 0; i < 16; i++)
    animations->setPriority(this->animations[slots[i]], (uint8)priorities[i]);
  for (i = 9; i <= 12; i++)
    animations->setSpeed(this->animations[i], 2.0f);   /* 2.0f */
  animations->setSpeed(this->animations[19], 1.5f);   /* 1.5f */
  animations->setSpeed(this->animations[21], 1.5f);
  animations->setSpeed(this->animations[27], 1.5f);

  ((ISwerveObject3D *)scene)->Find(0x0F846A96, &field_1dc);
  ((ISwerveObject3D *)scene)->Find(0x0D44B786, &field_1e0);
  ((ISwerveObject3D *)scene)->Find(0x1DFBEC7F, &field_1e4);
  ((ISwerveObject3D *)scene)->Find(0x314D49C5, &field_1e8);
  ((ISwerveObject3D *)scene)->Find(0x0A893452, &field_1ec);
  if (field_1e4 != (ISwerveObject *)0x0)
    ((ISwerveNode *)field_1e4)->SetRenderingEnable(0);
  ((ISwerveTransformable *)field_1dc)->GetTranslation(restTranslation);
  shadow =
      app->context->addObject(STRING_CHARACTER_SHADOW, (ISwerveObject *)scene, 0, 0);
  if (shadow != (ISwerveObject *)0x0) {
    ((ISwerveNode *)shadow)->SetPickingEnable(0);
    hasShadow = 1;
  }
  targetEffects[0] = ((Game *)app->pGame)->findObject(0x2BB0C920);
  targetEffects[1] = ((Game *)app->pGame)->findObject(0x19DB98DB);
  field_4c = 1;
  setPicking(0);
}

/* ==== 0x0011A4D8  (file offset 0x1A4D8)  character_on_key ============================================ */
/* GUESS: names. A key pressed, for the player's character (game_on_key, with game->character). Nothing
   while it is not controllable. Each of these takes the key when it is the move's Controls binding or its
   fixed key and the move is not held already (else the next one is tried): left, right, backwards: set the
   held flag; forwards: also, in state 0x11, goes to state 0x13; action: sets its flag; in states 4, 5, 6,
   0x11 and 0x12 starts an attack (state 0, field_1cc 0xb, motion_entity_rotate_by_heading and
   motion_entity_move_by with an offset of 0, the radius, half the height); else, unless the state is 3,
   0x10 or 0x13 or field_1cc is 0xb, sets field_1cc to 8 and, while Progress.soundVolume is above 0, plays
   sound 0 of the app's effects (KHApp.effects, sound_set_play; the binary tail-jumps, 0x0011a6a4). The
   Magic binding (controls[6]) uses magic: with no MP left, one item of field_5b8 refills all of it, else
   one of field_5b4 half of it ((maximum + 1) / 2), and "Out of magic" is cleared (progress_set_status);
   with MP, the selected spell is cast when the player has it (character_attack; the binary tail-jumps,
   0x0011a770), and the "random" choice 8 casts one of the player's spells: the (field_88 / 1000) % count
   th (rt_sdiv divides: quotient in the low word, remainder in the high word). The rest of Ghidra's listing
   was its copy of character_attack and of sound_set_play, which the binary jumps to. Verified against the
   binary under emulation (unicorn, callees stubbed): 9,000 cases, the same. */
void Character::onKey(int32 key)
{
  Progress *progress;
  float offset[3];
  int32 known[3];
  int32 count;
  int32 i;

  if (!controllable)
    return;
  progress = app->progress;
  if ((key == progress->controls[2] || key == AVK_LEFT) && !leftHeld) {
    leftHeld = 1;
    return;
  }
  if ((key == progress->controls[3] || key == AVK_RIGHT) && !rightHeld) {
    rightHeld = 1;
    return;
  }
  if ((key == progress->controls[0] || key == AVK_UP) && !forwardsHeld) {
    if (state == 0x11) {
      state = 0x13;
      field_12c = 0;
    }
    forwardsHeld = 1;
    return;
  }
  if ((key == progress->controls[1] || key == AVK_DOWN) && !backwardsHeld) {
    backwardsHeld = 1;
    return;
  }
  if ((key == progress->controls[4] || key == AVK_SELECT) && !actionHeld) {
    actionHeld = 1;
    if (state == 6 || state == 5 || state == 4 ||
        state == 0x11 || state == 0x12) {
      if (state == 0x11 || state == 0x12)
        field_12c = 0;
      field_1cc = 0xb;
      state = 0;
      orbitCenter = (LevelObject *)0x0;
      field_244 = 0;
      offset[0] = 0;
      offset[1] = radius;
      offset[2] = (getHeight() * 0.5f);   /* * 0.5 */
      rotateByHeading(offset);
      moveBy(offset[0], offset[1], offset[2], 0);
      return;
    }
    if (state == 3 || state == 0x10 || state == 0x13 ||
        field_1cc == 0xb)
      return;
    field_1cc = 8;
    if (progress->soundVolume > 0 && app->effects != (SoundSet *)0x0)
      app->effects->play(0);
    return;
  }
  if (key != progress->controls[6])
    return;
  if (progress->magicPoints == 0) {
    if (progress->field_5b8 > 0) {
      progress->field_5b8--;
      progress->magicPoints = progress->maximumMagicPoints;
    }
    else if (progress->field_5b4 > 0) {
      progress->field_5b4--;
      progress->magicPoints = (progress->maximumMagicPoints + 1) / 2;
    }
    else
      return;
    progress->setStatus(STRING_OUT_OF_MAGIC_00126FBC, 0);
    field_224 = 1;
    return;
  }
  if (selectedSpell != 8) {
    if (progress->spells[selectedSpell] != 0)
      attack(selectedSpell);
    return;
  }
  count = 0;
  for (i = 0; i < 3; i++)
    if (progress->spells[i] != 0)
      known[count++] = i;
  if (count <= 0)
    return;
  attack(known[(int32)(((this->updateTime / 1000)) % count)]);
}

/* ==== 0x0011AAD0  (file offset 0x1AAD0)  character_on_key_release ==================================== */
/* GUESS: name. A key released: clears the held flag of the movement it stands for, its Controls binding
   (Progress.controls: Forwards, Backwards, Left, Right, Action) or its fixed key (the arrows, and select
   for the action); the first match counts, in the binary's order: left, right, forwards, backwards,
   action. Nothing while the character is not controllable. Called by kh_OnKeyRelease. Verified against the
   binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void Character::onKeyRelease(int32 key)
{
  int32 *controls;

  if (!controllable)
    return;
  controls = app->progress->controls;
  if (key == controls[2] || key == AVK_LEFT)
    leftHeld = 0;
  else if (key == controls[3] || key == AVK_RIGHT)
    rightHeld = 0;
  else if (key == controls[0] || key == AVK_UP)
    forwardsHeld = 0;
  else if (key == controls[1] || key == AVK_DOWN)
    backwardsHeld = 0;
  else if (key == controls[4] || key == AVK_SELECT)
    actionHeld = 0;
}

/* ==== 0x0011AB60  (file offset 0x1AB60)  character_freeze_held_keys ================================== */
/* GUESS: name. When play stops or restarts (a screen opens or closes, a script command, ...): every key
   still held (1) becomes frozen (2), so it does nothing until it is released and pressed again
   (character_move_by_keys moves only on 1, character_on_key sets only a released flag). A character that
   is not controllable has all its keys released instead. Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases, the same. */
void Character::freezeHeldKeys()
{
  if (!controllable) {
    forwardsHeld = backwardsHeld = leftHeld = rightHeld = 0;
    actionHeld = 0;
    return;
  }
  if (forwardsHeld == 1)
    forwardsHeld = 2;
  if (backwardsHeld == 1)
    backwardsHeld = 2;
  if (leftHeld == 1)
    leftHeld = 2;
  if (rightHeld == 1)
    rightHeld = 2;
  if (actionHeld == 1)
    actionHeld = 2;
}

/* ==== 0x0011ADD0  (file offset 0x1ADD0)  character_lift ============================================== */
/* GUESS: names. The script's setCharacterMode LIFT: when the character is free to act (field_1cc 10,
   GUESS) it picks `object` up: state 0x10, `carried` the object, the object's script and collision
   switched off (scriptsEnabled and field_38, as setScriptOff / setCollisionOff do), and the lifting
   animation (animations[25]) played on channel 0, once; returns what character_play_animation returns (the
   binary's tail jump at 0x0011ae00), or r0 as kh.mod leaves it, the character. character_drop puts it
   down. Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
int32 Character::lift(LevelObject *object)
{
  if (field_1cc != 10)
    return (int32)this;
  state = 0x10;
  carried = object;
  object->scriptsEnabled = 0;
  carried->field_38 = 0;
  return playAnimation(animations[25], 0, 0);
}

/* ==== 0x0011BB9C  (file offset 0x1BB9C)  character_update_animations ================================= */
/* GUESS: names. Plays the character's animations for its state and movement mode (character_update, after
   the move; `move` the x, y, z step, floats; animations[n] by index, character_play_animation with channel
   and loop). A mode change starts the fall animations 11 / 12 (8), the landing 13 / 14 (9), or on 0xb
   (unless still falling with 12 not at 2) stops them all and makes the state 0. Then by state (the last
   update's state is field_1d0): 0xc idle: [0] looped when it ends, field_2a8 the 5 s countdown to the
   fidget [1]; 0 and 2 walk: while it moves (field_29c or field_298) in mode 10, the walk 5 / 6 (field_2a8
   750) or, standing on, after field_2a8 the stop 9 / 10 and state 1; 1: the turn 7 / 8 after 10; 3: 23 or
   24 by whether x or y is 0; 5, 6: climb [2] up, [3] down, held at [2]'s end; 4: [4] at speed 1.0 / -1.0
   by z, stopped at 0; 0x10: 25 then the walk [6] or a stop; 0x11, 0x12: [26]; 0x13: [27], then the move to
   hangTarget (or the root offset) and state 0xc; 0xd: after [21] or channel 2, state 0xe in an active
   region else 0xc; 0xe: mode 10 when 14 ends; 0xf: after [22], death with health <= 0 (the binary's tail
   jump to character_die at 0x0011c310) else state 0xe. Ghidra listed r2 / r3 as inputs and an int result:
   they are only the stack slots of the push. Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases, the same. */
void Character::updateAnimations(float *move)
{
  float position[3];
  int32 mode;
  int32 state;
  int32 restart;

  app->animations->getState(animations[0]);   /* not used */
  mode = field_1cc;
  if (mode != field_1d4) {
    if (mode == 8) {
      playAnimation(animations[11], 2, 0);
      playAnimation(animations[12], 3, 0);
    }
    else if (mode == 0xb &&
             (field_1d4 != 8 ||
              app->animations->getState(animations[12]) == 2)) {
      stopAnimations();
      app->animations->finish(animations[12]);
      app->animations->finish(animations[11]);
      this->state = 0;
    }
    else if (field_1cc == 9) {
      playAnimation(animations[13], 2, 0);
      playAnimation(animations[14], 3, 0);
    }
  }
  state = this->state;
  if (state == 0xc) {
    if (field_1cc == 9 &&
        app->animations->getState(animations[14]) == 4)
      field_1cc = 10;
    restart = 0;
    if (layered != 0)
      restart = app->animations->getState(channelThreeAnimation) != 2;
    else if (animation == animations[1] &&
             app->animations->getState(animation) == 4)
      restart = 1;
    else if (animation == -1)
      restart = 1;
    if (restart) {
      field_2a8 = INTEGER_5000;
      playAnimation(animations[0], 0, 1);
    }
    if (animation != animations[0] || field_2a8 <= 0)
      return;
    field_2a8 = field_2a8 - updateElapsed;
    if (field_2a8 <= 0)
      playAnimation(animations[1], 0, 0);
  }
  else if (state == 0 || state == 2) {
    if ((field_29c == 0 && field_298 == 0) || field_1cc != 10)
      return;
    if (field_1d0 == 0 && field_1d4 == 10) {
      if (backwardsHeld != 0 || field_2a8 <= 0 || field_29c == 0)
        return;
      field_2a8 = field_2a8 - updateElapsed;
      if (field_2a8 > 0)
        return;
      this->state = 1;
      playAnimation(animations[9], 2, 0);
      playAnimation(animations[10], 3, 0);
    }
    else {
      field_2a8 = INTEGER_750;
      playAnimation(animations[5], 2, 1);
      playAnimation(animations[6], 3, 1);
    }
  }
  else if (state == 1) {
    if ((field_29c == 0 && field_298 == 0) || field_1cc != 10 ||
        app->animations->getState(animations[10]) != 4)
      return;
    playAnimation(animations[7], 2, 1);
    playAnimation(animations[8], 3, 1);
  }
  else if (state == 3) {
    if (app->animations->getState(animations[28]) == 4)
      app->animations->play(animations[28], 0);
    if (((move[0] == 0)) ||
        ((move[1] == 0))) {
      if (app->animations->getState(animations[23]) == 4)
        playAnimation(animations[23], 0, 0);
    }
    else if (app->animations->getState(animations[24]) == 4)
      playAnimation(animations[24], 0, 0);
  }
  else if (state == 6 || state == 5) {
    if (field_1d0 != 6 && field_1d0 != 5) {
      stopAnimations();
      app->animations->rewind(animations[2]);
    }
    if (((move[2] > 0)) || field_298 != 0) {
      if (app->animations->getState(animations[2]) == 4)
        playAnimation(animations[2], 0, 0);
    }
    else if (((move[2] < 0))) {
      if (animation != animations[3] &&
          app->animations->getState(animations[3]) == 4)
        playAnimation(animations[3], 0, 0);
    }
    else if (((move[2] == 0)) &&
             animation != animations[2]) {
      playAnimation(animations[2], 0, 0);
      app->animations->finish(animations[2]);
    }
  }
  else if (state == 4) {
    if (field_1d0 != 4) {
      stopAnimations();
      app->animations->rewind(animations[4]);
    }
    if (((move[2] > 0))) {
      app->animations->setSpeed(animations[4], 1.0f);   /* 1.0 */
      if (app->animations->getState(animations[4]) == 4)
        playAnimation(animations[4], 0, 1);
    }
    else if (((move[2] < 0))) {
      app->animations->setSpeed(animations[4], FLOAT_MINUS_1);
      if (app->animations->getState(animations[4]) == 4)
        playAnimation(animations[4], 0, 1);
    }
    else if (((move[2] == 0)))
      app->animations->setSpeed(animations[4], 0);
  }
  else if (state == 0x10) {
    if (app->animations->getState(animations[25]) != 4)
      return;
    if (field_29c == 0 && field_298 == 0) {
      app->animations->stop(animations[6], 1);
      app->animations->finish(animations[25]);
    }
    else {
      app->animations->setSpeed(animations[6], 1.0f);   /* 1.0 */
      playAnimation(animations[6], 3, 1);
    }
  }
  else if (state == 0x11 || state == 0x12) {
    if (field_1d0 != 0x11 && field_1d0 != 0x12)
      playAnimation(animations[26], 0, 0);
  }
  else if (state == 0x13) {
    if (field_1d0 == 0x11)
      playAnimation(animations[27], 0, 0);
    else if (app->animations->getState(animations[27]) == 4) {
      if (hangTarget == (LevelObject *)0x0)
        getRootOffset(move);
      else {
        hangTarget->getPosition(position);
        move[0] = (position[0] - this->position[0]);
        move[1] = (position[1] - this->position[1]);
        move[2] = (position[2] - this->position[2]);
        hangTarget = (LevelObject *)0x0;
      }
      setState(0xc);
    }
  }
  else if (state == 0xd) {
    if (animation == animations[21]) {
      if (app->animations->getState(animation) != 4)
        return;
      getRootOffset(move);
    }
    else if (app->animations->getState(channelTwoAnimation) != 4)
      return;
    setState(((combatRegion != (CombatRegion *)0x0 &&
                          combatRegion->active != 0) ||
                         (bossCombatRegion != (BossCombatRegion *)0x0 &&
                          bossCombatRegion->active != 0)) ? 0xe : 0xc);
  }
  else if (state == 0xe) {
    if (field_1cc == 9 &&
        app->animations->getState(animations[14]) == 4)
      field_1cc = 10;
  }
  else if (state == 0xf) {
    if (app->animations->getState(animations[22]) != 4)
      return;
    if (((app->progress->health <= 0)))
      (((Game *)app->pGame)->character)->die();
    else {
      getRootOffset(move);
      setState(0xe);
    }
  }
}

/* ==== 0x0011CC64  (file offset 0x1CC64)  character_play_animation ==================================== */
/* GUESS: names. Plays animation `index` (looping with `loop`) on one of the character's channels: channel
   0: stops what plays on channels 2 and 3 (or the previous channel 0 animation, when it is a different
   one) and plays `index` there, unless it is -1; channel 2 or 3 (or another, used as 3): after a channel 0
   animation, stops it and plays `index`; otherwise the channel's animation is dropped when it has stopped
   (state 4), and `index` replaces a different one only when its priority is not lower (it is stopped
   first). Returns 1 when `index` was played. Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases, the same. */
int32 Character::playAnimation(int32 index, int32 channel, int32 loop)
{
  Animations *animations = app->animations;
  int32 *current;
  int32 played = 0;

  if (channel == 0) {
    if (!layered) {
      if (animation != index) {
        animations->stop(animation, 1);
        animation = -1;
      }
    }
    else {
      animations->stop(channelThreeAnimation, 1);
      animations->stop(channelTwoAnimation, 1);
      channelTwoAnimation = channelThreeAnimation = -1;
    }
    if (index != -1) {
      animations->play(index, loop);
      played = 1;
      animation = index;
    }
    layered = 0;
    return played;
  }
  current = channel == 2 ? &channelTwoAnimation : &channelThreeAnimation;
  if (!layered) {
    animations->stop(animation, 1);
    animation = -1;
    animations->play(index, loop);
    *current = index;
    played = 1;
  }
  else {
    if (animations->getState(*current) == 4)
      *current = -1;
    if (*current != index &&
        animations->getPriority(index) >= animations->getPriority(*current)) {
      animations->stop(*current, 1);
      *current = -1;
    }
    if (*current == -1) {
      animations->play(index, loop);
      played = 1;
      *current = index;
    }
  }
  layered = channel == 2 || channel == 3;
  return played;
}

/* ==== 0x0011DE04  (file offset 0x1DE04)  character_get_root_offset =================================== */
/* GUESS: names. How far the character's root bone (field_1dc, the scene object with user id 0x0F846A96)
   has moved from where character_setup found it (restTranslation): its translation now (slot +0x48,
   JSR-184 1.1, Transformable.getTranslation) minus that, turned by the character's heading
   (motion_entity_rotate_by_heading), into `offset`. Used by the character's state update when an animation
   ends, so the character can be moved by what the animation moved it. Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
void Character::getRootOffset(float *offset)
{
  float translation[3];

  ((ISwerveTransformable *)field_1dc)->GetTranslation(translation);
  offset[0] = (translation[0] - restTranslation[0]);
  offset[1] = (translation[1] - restTranslation[1]);
  offset[2] = (translation[2] - restTranslation[2]);
  rotateByHeading(offset);
}

/* ==== 0x0011E0B4  (file offset 0x1E0B4)  character_reset ============================================= */
/* GUESS: name. motion_entity_reset's three calls for the character, which then carries nothing and has no
   mirror object, with field_244 and field_12c cleared. Used on the game's character when the game is torn
   down. Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the
   others of its round, the same. */
void Character::reset()
{
  setPosition(0, 0, 0);
  setPitch(0);
  setHeading(0);
  carried = (LevelObject *)0x0;
  field_244 = 0;
  field_12c = 0;
  mirrorObject = (LevelObject *)0x0;
}

/* ==== 0x0011F66C  (file offset 0x1F66C)  character_set_control_direction ============================= */
/* GUESS: name. -1 reverses the character's movement keys (forwards and backwards swap, and left and right;
   the action key is not affected), anything else makes them normal (1). Script command 0x4f of
   script_command_run, with game->character and the command's argument. GUESS: for a camera that faces the
   character from the front. Verified against the binary under emulation (unicorn, callees stubbed): 243
   cases, the same. */
void Character::setControlDirection(int32 direction)
{
  controlDirection = direction == -1 ? -1 : 1;
}

/* ==== 0x0011F8E0  (file offset 0x1F8E0)  character_set_state ========================================= */
/* GUESS: names. Puts the player's character in `state` (Character.state). Its shadow (when loaded) is
   hidden in states 3 - 6, 0xd - 0xf and 0x11 - 0x13 and shown in the others (JSR-184 1.1,
   Node.setRenderingEnable). Entering 0xc (standing) plays animations[0] looping (channel 0), sets
   field_2a8 to 5000 and lets go of what it climbed (orbitCenter, field_244); entering 0xe (when field_1d0
   is not 0xe either) stops its animations and plays animations[17] on channel 2, finished at once
   (animations_finish), and animations[18] on channel 3; 3 sets field_1cc to 10. Entering 4, 5 or 6 with a
   climbed object (field_244): field_1cc 10, the object's box (game_extend_bounds from its node's world
   position, by its vertices) gives climbTop (its top z) and climbBase (its bottom + half the character's
   height); 5 and 6 also orbit it; the character steps 0.35 forwards (CHARACTER_CLIMB_OFFSET, turned by its
   heading) and, when its middle would be above the top, down to the top less its height. Entering 0x11 or
   0x12 with field_1e8 and a carrier (field_12c): its animations stop, animations[26] is rewound and it
   moves by the carrier's position less field_1e8's world position; field_1cc 10. 0x14 clears orbitCenter,
   field_244, field_12c and moving, rewinds animations[0], sets field_1cc 10 and becomes 0xc. Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round,
   the same. */
void Character::setState(int32 state)
{
  float position[3];
  float minimum[3];
  float maximum[3];
  float offset[3];
  float z;
  float dx;
  float dy;

  if (shadow != (ISwerveObject *)0x0 && hasShadow != 0) {
    if (state == 3 || state == 4 || state == 5 || state == 6 || state == 0xd || state == 0xe ||
        state == 0xf || state == 0x11 || state == 0x12 || state == 0x13)
      ((ISwerveNode *)shadow)->SetRenderingEnable(0);
    else
      ((ISwerveNode *)shadow)->SetRenderingEnable(1);
  }
  if (state == 0xc) {
    if (this->state != 0xc) {
      playAnimation(animations[0], 0, 1);
      field_2a8 = INTEGER_5000;
      orbitCenter = (LevelObject *)0x0;
      field_244 = 0;
    }
  }
  else if (state == 0xe) {
    if (this->state != 0xe && field_1d0 != 0xe) {
      stopAnimations();
      playAnimation(animations[17], 2, 0);
      app->animations->finish(animations[17]);
      playAnimation(animations[18], 3, 0);
    }
  }
  else if (state == 3)
    field_1cc = 10;
  else {
    if ((state == 6 || state == 5 || state == 4) && this->state != state &&
        field_244 != 0) {
      field_1cc = 10;
      app->context->nodeGetWorldPosition(position, (ISwerveObject *)((LevelObject *)field_244)->node);
      minimum[0] = position[0];
      minimum[1] = position[1];
      minimum[2] = position[2];
      maximum[0] = position[0];
      maximum[1] = position[1];
      maximum[2] = position[2];
      ((Game *)app->pGame)->extendBounds((ISwerveObject *)((LevelObject *)field_244)->node, minimum, maximum, 1);
      climbTop = maximum[2];
      climbBase = minimum[2];
      climbBase = ((getHeight() * 0.5f) + climbBase);
      if (state == 6 || state == 5)
        orbitCenter = (LevelObject *)field_244;
      offset[0] = CHARACTER_CLIMB_OFFSET[0];
      offset[1] = CHARACTER_CLIMB_OFFSET[1];
      offset[2] = CHARACTER_CLIMB_OFFSET[2];
      rotateByHeading(offset);
      position[0] = (position[0] + offset[0]);
      position[1] = (position[1] + offset[1]);
      z = ((getHeight() * 0.5f) + this->position[2]);
      if (((z > maximum[2])))
        position[2] = (maximum[2] - getHeight());
      else
        position[2] = this->position[2];
      setPosition(position[0], position[1], position[2]);
    }
    if ((state == 0x11 || state == 0x12) && this->state != state &&
        field_1e8 != (ISwerveObject *)0x0 && field_12c != 0) {
      stopAnimations();
      app->animations->rewind(animations[26]);
      app->context->nodeGetWorldPosition(position, field_1e8);
      ((LevelObject *)field_12c)->getPosition(minimum);
      z = (minimum[2] - position[2]);
      dy = (minimum[1] - position[1]);
      dx = (minimum[0] - position[0]);
      translateBy(dx, dy, z, 0);
      field_1cc = 10;
    }
    if (state == 0x14) {
      orbitCenter = (LevelObject *)0x0;
      field_244 = 0;
      field_1cc = 10;
      field_12c = 0;
      app->animations->rewind(animations[0]);
      state = 0xc;
      moving = 0;
    }
  }
  this->state = state;
}

/* ==== 0x00123588  (file offset 0x23588)  character_update ============================================ */
/* GUESS: names. The player character's update (game_update_objects, and the carried-player update when it
   rides on an object): motion_entity_update first (its `moving`, a scripted move, read before), then a
   setCombatRegion without a region (field_284) clears both regions and the targets. A scripted move that
   shifted it in x or y since lastPosition is taken back and redone against the walls
   (character_block_move, motion_entity_move_by). Then the key move (character_move_by_keys) is fitted to
   the ground (character_fit_move, the new movement mode unless -1) and the walls; blocked, it is fitted
   again with its z restored. The animations (character_update_animations) may change the move: a changed x
   or y is blocked again, then the move is made. The shadow goes to its x, y at the ground or its z, the
   lower (SetTranslation, slot +0x4c, while hasShadow), a carried object to field_1e0's world position with
   its heading (SetOrientation, slot +0x5c), and the mirror object to its position reflected on the flagged
   axes about mirrorOffset (2 * offset - position) with the heading (negated by the -R flag) plus
   mirrorAngle, and pitch 180 when -Z. When attackTime runs out: after a spell (field_228 9) spellEffect is
   hidden, the targetEffects shown, and the state goes back to 7; outside any region it runs targets[0]'s
   object script 0x14FF65C5 (spells 0 - 2) or 0x25491361; else the keyblade (7) hits at field_1ec's world
   position, spells 0 and 1 at targetPosition, and spell 2 at up to two targets each with its targetEffects
   object, until one hits, then plays the animation 0x22735D97; all with Progress +0x530 as the damage
   (combat_region_hit_enemies, else boss_combat_region_hit_target); a hit runs the region's script 2 and
   leaves both regions; the attack then becomes 9 for 2 s. field_224 starts the sequence 0x1812C1C3 of the
   object 0x21BF9442 (game_find_object, game_start_sequence). Last, field_1d0 and field_1d4 keep the state
   and mode, and lastPosition the position. Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases, the same. */
void Character::update(int32 now, int32 elapsed)
{
  MotionEntity *entity = this;
  float move[3];
  float shadowAt[3];
  float position[3];
  int32 moving;
  int32 mode;
  int32 attack;
  int32 hit;
  float damage;
  int32 count;
  int32 i;
  float x;
  float y;
  float z;

  moving = entity->moving;
  entity->update(now, elapsed);
  move[0] = 0;
  move[1] = 0;
  move[2] = 0;
  if (field_284 != 0) {
    combatRegion = (CombatRegion *)0x0;
    bossCombatRegion = (BossCombatRegion *)0x0;
    for (i = 0; i < 3; i++)
      targets[i] = 0;
    field_284 = 0;
  }
  if (moving != 0 &&
      (!((this->position[0] == lastPosition[0])) ||
       !((this->position[1] == lastPosition[1])))) {
    move[0] = (this->position[0] - lastPosition[0]);
    move[1] = (this->position[1] - lastPosition[1]);
    move[2] = (this->position[2] - lastPosition[2]);
    setPosition(lastPosition[0], lastPosition[1], lastPosition[2]);
    blockMove(move);
    entity->moveBy(move[0], move[1], move[2], 0);
    move[0] = 0;
    move[1] = 0;
    move[2] = 0;
  }
  moveByKeys(move);
  z = move[2];
  mode = fitMove(move, &shadowAt[2]);
  if (mode != -1)
    field_1cc = mode;
  if (blockMove(move) != 0) {
    move[2] = z;
    mode = fitMove(move, &shadowAt[2]);
    if (mode != -1)
      field_1cc = mode;
  }
  x = move[0];
  y = move[1];
  updateAnimations(move);
  if (!((x == move[0])) ||
      !((y == move[1])))
    blockMove(move);
  entity->moveBy(move[0], move[1], move[2], 0);
  shadowAt[0] = this->position[0];
  shadowAt[1] = this->position[1];
  if (((shadowAt[2] > this->position[2])))
    shadowAt[2] = this->position[2];
  if (shadow != (ISwerveObject *)0x0 && hasShadow != 0)
    ((ISwerveTransformable *)shadow)->SetTranslation(shadowAt);
  if (carried != (LevelObject *)0x0) {
    app->context->nodeGetWorldPosition(position, field_1e0);
    carried->setPosition(position[0], position[1], position[2]);
    ((ISwerveTransformable *)carried->node)->SetOrientation(&entity->heading);
  }
  if (mirrorObject != (LevelObject *)0x0) {
    position[0] = this->position[0];
    position[1] = this->position[1];
    position[2] = this->position[2];
    if (mirrorFlags[0] != 0)
      position[0] = ((mirrorOffset[0] * 2.0f) - position[0]);
    if (mirrorFlags[1] != 0)
      position[1] = ((mirrorOffset[1] * 2.0f) - position[1]);
    if (mirrorFlags[2] != 0)
      position[2] = ((mirrorOffset[2] * 2.0f) - position[2]);
    mirrorObject->setPosition(position[0], position[1], position[2]);
    x = entity->getHeading();
    if (mirrorFlags[3] != 0)
      x = -x;
    ((MotionEntity *)mirrorObject)->setHeading((x + mirrorAngle));
    if (mirrorFlags[2] != 0)
      ((MotionEntity *)mirrorObject)->setPitch(FLOAT_180);
  }
  if (attackTime > 0) {
    attackTime = attackTime - elapsed;
    if (attackTime <= 0) {
      attack = field_228;
      if (attack == 9) {
        if (spellEffect != (LevelObject *)0x0)
          spellEffect->setVisible(0);
        for (i = 0; i < 2; i++) {
          if (targetEffects[i] != (LevelObject *)0x0)
            targetEffects[i]->setVisible(1);
        }
        field_228 = 7;
        attackTime = 0;
      }
      else if (combatRegion == (CombatRegion *)0x0 &&
               bossCombatRegion == (BossCombatRegion *)0x0) {
        if (targets[0] != 0)
          app->context->runObjectScript(((LevelObject *)targets[0])->nameId, (attack == 0 || attack == 1 || attack == 2) ?
                                        0x14FF65C5 : 0x25491361);
      }
      else {
        hit = 0;
        if (attack == 7) {
          app->context->nodeGetWorldPosition(position, field_1ec);
          damage = (float)app->progress->levelRewardTwoCount;
          if (combatRegion != (CombatRegion *)0x0)
            hit = combatRegion->hitEnemies(0, damage, position[0], position[1], position[2], field_228);
          else
            hit = bossCombatRegion->hitTarget(0, damage, position[0], position[1], position[2], field_228);
        }
        else if (attack == 0 || attack == 1) {
          damage = (float)app->progress->levelRewardTwoCount;
          if (combatRegion != (CombatRegion *)0x0)
            hit = combatRegion->hitEnemies(0, damage, targetPosition[0], targetPosition[1], targetPosition[2], attack);
          else
            hit = bossCombatRegion->hitTarget(0, damage, targetPosition[0], targetPosition[1], targetPosition[2], attack);
        }
        else if (attack == 2) {
          count = 0;
          for (i = 0; i < 3; i++) {
            if (targets[i] != 0 && count < 2 &&
                targetEffects[count] != (LevelObject *)0x0 && hit == 0) {
              ((LevelObject *)targets[i])->getPosition(position);
              targetEffects[count]->setVisible(1);
              targetEffects[count]->setPosition(position[0], position[1], position[2]);
              damage = (float)app->progress->levelRewardTwoCount;
              if (combatRegion != (CombatRegion *)0x0)
                hit = combatRegion->hitEnemies(i, damage, position[0], position[1], position[2], field_228);
              else
                hit = bossCombatRegion->hitTarget(i, damage, position[0], position[1], position[2], field_228);
              count++;
            }
          }
          app->animations->play(app->animations->find(0x22735D97), 0);
        }
        if (hit != 0) {
          (combatRegion != (CombatRegion *)0x0 ?
                                  (LevelObject *)combatRegion :
                                  (LevelObject *)bossCombatRegion)->runScript(2);
          combatRegion = (CombatRegion *)0x0;
          bossCombatRegion = (BossCombatRegion *)0x0;
        }
        field_228 = 9;
        attackTime = 2000;
      }
    }
  }
  if (field_224 != 0) {
    ((Game *)app->pGame)->startSequence(((Game *)app->pGame)->findObject(0x21BF9442)->node, 0x1812C1C3);
    field_224 = 0;
  }
  field_1d0 = state;
  field_1d4 = field_1cc;
  lastPosition[0] = this->position[0];
  lastPosition[1] = this->position[1];
  lastPosition[2] = this->position[2];
}

