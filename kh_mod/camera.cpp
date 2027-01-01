/* camera.cpp - Camera */
#include "kh_mod.hpp"

/* ==== 0x0010B3E8  (file offset 0x0B3E8)  camera_create =============================================== */
/* GUESS: names. The camera's constructor (0x214 bytes, allocated when `camera` is 0; returns 0 when out of
   memory): a motion entity (motion_entity_create) of kind 3, with the standard view (90, 0, 10, as the
   script's setCameraFocus STANDARD_VIEW) and distance 3.5, the rest cleared. Made once, by the game's
   set-up, from the scene node with user id 0x038AD7F2, named "Camera" (Game.camera). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same.
   */
Camera::Camera(ISwerveObject *node, char *name) : MotionEntity(node,name)   /* 0x214 bytes */
{
  kind = 3;
  view[0] = FLOAT_90;
  view[1] = 0;
  fixedView = 0;
  view[2] = FLOAT_10;
  field_1c8 = (ISwerveObject *)0x0;
  target = (LevelObject *)0x0;
  field_204 = (ISwerveObject *)0x0;
  activeRotation = 0;
  distance = 3.5f;   /* 3.5; the binary takes 0xc00000 off FLOAT_10 */
  groundOffset = 0;
  pitch = 0;
  yaw = 0;
  skipCollision = 0;
}

/* ==== 0x0010C73C  (file offset 0x0C73C)  camera_destroy ============================================== */
/* GUESS: name. The camera's destructor (kind 3; the game's teardown, for Game.camera): releases its two
   Swerve objects (field_1c8, the pitch node's grandchild, a Camera (game_activate_camera makes it the
   World's active camera: JSR-184 1.1, World.setActiveCamera), and field_204, the RayIntersection (class
   0x15) its set-up camera_setup creates), then the MotionEntity part (motion_entity_destroy with 0) and
   the camera itself when `freeIt` is set (the binary's tail jump to helper_free at 0x0010c788). Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round,
   the same. */
Camera::~Camera()
{
  if (field_1c8 != (ISwerveObject *)0x0)
    field_1c8->Release();
  if (field_204 != (ISwerveObject *)0x0)
    field_204->Release();
}

/* ==== 0x0010E280  (file offset 0x0E280)  camera_avoid_walls ========================================== */
/* GUESS: names. Keeps the camera out of walls: casts a ray from `from` (its position) toward `to` (where
   it goes) through the game's root scene (slot +0xbc, JSR-184 1.1, Group.pick, scope 1) into field_204, a
   RayIntersection, and when it hits (field_204's slot +0xc gives the distance: JSR-184 1.1,
   RayIntersection.getDistance, in lengths of the ray's direction, normalized here, so in world units)
   closer than the way + 1.1, pulls `to` in to 1.1 short of the hit along the ray and points the yaw from
   the target to it (+ 90). The distance test is the binary's float_compare_less and bcs,
   written after the comma. Called by camera_update unless skipCollision or fixedView is set.
   FIXED (GAME_BUGS.md, "The wall check pulls the camera in only flat"): the binary worked out the
   pulled-in point for x, y and z (0x0010e3ac - 0x0010e3d4) but stored only x and y, so z kept the planned
   height and the point was off the ray. Here z is stored too. GUESS: that the source meant it; the camera
   can now sit lower or higher near walls than in the original. Differs from the binary since.
   FIXED (GAME_BUGS.md, "A camera that stands still reads an unset byte"): `hit` is cleared before the
   pick, which the engine refuses when the direction is 0. */
void Camera::avoidWalls(float *from, float *to)
{
  ISwerveObject *root;
  float direction[3];
  float origin[3];
  float move[3];
  float reach;
  float distance;
  uint8 hit[4];   /* the pick's result (JSR-184 1.1, Group.pick: a Mesh was hit); its first byte is read */

  direction[0] = (to[0] - from[0]);
  direction[1] = (to[1] - from[1]);
  direction[2] = (to[2] - from[2]);
  reach = (app->context->vectorLength(direction) + FLOAT_1_POINT_1);
  app->context->vectorNormalize(direction);
  origin[0] = from[0];
  origin[1] = from[1];
  origin[2] = from[2];
  if (field_204 == (ISwerveObject *)0x0)
    return;
  root = ((Game *)app->pGame)->root;
  hit[0] = 0;   /* a refused pick does not write it */
  ((ISwerveGroup *)root)->Pick(1, origin, direction, field_204, hit);
  if (hit[0] == 0)
    return;
  ((ISwerveRayIntersection *)field_204)->GetDistance(&distance);
  if ((distance < reach)) {
    distance = (distance - FLOAT_1_POINT_1);
    move[0] = (direction[0] * distance);
    move[1] = (direction[1] * distance);
    move[2] = (direction[2] * distance);
    to[0] = (from[0] + move[0]);
    to[1] = (from[1] + move[1]);
    to[2] = (from[2] + move[2]);
    yaw = (app->context->directionTo(target->position[0], target->position[1], to[0], to[1]) + FLOAT_90);
    app->context->wrapAngle(&yaw);
  }
}

/* ==== 0x001135DC  (file offset 0x135DC)  camera_find_target ========================================== */
/* GUESS: name. Finds the camera's target by name: the string its node's user parameter
   WORD_HEXADECIMAL_39B9295D holds (user_parameter_get_text_2 allocates it), hashed (string_hash) and
   looked up in the game (game_find_object), then freed. Nothing changes when the node has no such
   parameter. Called by the camera's setup and by camera_update while the camera has no target. Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void Camera::findTarget()
{
  char *name = (char *)0x0;
  uint32 nameId;

  app->context->userParameterGetText2((ISwerveObject *)node, 0x39B9295D, (char **)&name);
  if (name == (char *)0x0)
    return;
  nameId = app->context->stringHash(name);
  target = ((Game *)app->pGame)->findObject(nameId);
                    /* helper[27] void free(void *p)  (AEEHelperFuncs +0x6c, via *(base-4)) */
  (*g_pHelperFuncs->free)(name);
}

/* ==== 0x00117D30  (file offset 0x17D30)  camera_setup ================================================ */
/* GUESS: name. The camera's set-up (game_setup, for Game.camera): the MotionEntity part
   (motion_entity_setup), then a RayIntersection (class 0x15, ISwerve's CreateObject into field_204, for
   camera_avoid_walls; its result is *error). Made, it takes its Swerve Camera, field_1c8, as the first
   child of the first child of its pitchNode (JSR-184 1.1, Group.getChild) and sets its pitch to view[2]
   (motion_entity_set_pitch). Either way it then finds its target (camera_find_target; the binary's tail
   jump at 0x00117dd4). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases
   with the others of its round, the same. */
void Camera::setup(int32 *error)
{
  ISwerve *swerve;
  ISwerveObject *pitchNode;
  ISwerveObject *child;

  MotionEntity::setup(error);
  swerve = app->pSwerve;
  *error = swerve->CreateObject((SwerveClassId)0x15, (void **)&field_204);
  if (*error == 0) {
    child = (ISwerveObject *)0x0;
    pitchNode = this->pitchNode;
    if (pitchNode != (ISwerveObject *)0x0) {
      ((ISwerveGroup *)pitchNode)->GetChild(0, &child);
      if (child != (ISwerveObject *)0x0) {
        ((ISwerveGroup *)child)->GetChild(0, &field_1c8);
        child->Release();
      }
    }
    setPitch(view[2]);
  }
  findTarget();
}

/* ==== 0x0011A4A0  (file offset 0x1A4A0)  camera_on_key =============================================== */
/* GUESS: name. A routine Ghidra has no function for (only reached by game_on_key's tail jump at
   0x0011a490, so Ghidra pasted its code there): written from its disassembly (0x0011a4a0 - 0x0011a4d0).
   The Forwards or Backwards key (Progress.controls[0] / [1]) or AVK_UP / AVK_DOWN sets the camera's
   recenterHeld. AVK_UP is the binary's literal word (INTEGER_57393); the rest are immediates. Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round,
   the same. */
void Camera::onKey(int32 key)
{
  Progress *progress = app->progress;

  if (progress->controls[0] == key || key == INTEGER_57393 /* AVK_UP */ || progress->controls[1] == key ||
      key == AVK_DOWN)
    recenterHeld = 1;
}

/* ==== 0x0011F394  (file offset 0x1F394)  camera_set_focus ============================================ */
/* GUESS: names. The script's setCameraFocus with an object: the camera follows `target` (Camera.target,
   with field_1d0 and targetHeading as given); its active rotation is off for the player's character (kind
   2) and on for anything else or no object. With `snap` the camera is put on the target at once: at its
   position, z raised by half its height (level_object_get_position three times, level_object_get_height,
   float_multiply, float_add; slot +0x4c, JSR-184 1.1, Transformable.setTranslation), and turned to the
   target's orientation (slot +0x58, Transformable.getOrientation; an axis with negative z is flipped with
   the angle, double_compare_less on float_to_double): the heading is its angle
   (motion_entity_set_heading). When the target's node has a first child (slot +0xb0, Group.getChild), the
   pitch is that child's angle (motion_entity_set_pitch), read with the target's node briefly set to the
   identity rotation (angle 0 about x, slot +0x5c, Transformable.setOrientation) and then set back.
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void Camera::setFocus(LevelObject *target, int32 field_1d0, float targetHeading, int32 snap)
{
  ISwerveObject *child;
  float orientation[4];
  float childOrientation[4];
  float position[3];
  float z;
  double axisZ;

  this->target = target;
  this->field_1d0 = field_1d0;
  this->targetHeading = targetHeading;
  if (target != (LevelObject *)0x0 && target->kind == 2)
    activeRotation = 0;
  else
    activeRotation = 1;
  if (snap == 0)
    return;
  this->target->getPosition(position);
  this->position[0] = position[0];
  this->target->getPosition(position);
  this->position[1] = position[1];
  this->target->getPosition(position);
  z = position[2];
  this->position[2] =
       ((this->target->getHeight() * 0.5f) + z);   /* 0.5 */
  ((ISwerveTransformable *)node)->SetTranslation(this->position);
  childOrientation[0] = 0;   /* the identity rotation: angle 0 about (1, 0, 0) */
  childOrientation[1] = 1.0f;
  childOrientation[2] = 0;
  childOrientation[3] = 0;
  ((ISwerveTransformable *)this->target->node)->GetOrientation(orientation);
  axisZ = (double)orientation[3];
  if ((axisZ < DOUBLE_0_AT_0011F538)) {
    orientation[3] = -orientation[3];
    orientation[0] = -orientation[0];
  }
  child = (ISwerveObject *)0x0;
  ((ISwerveGroup *)this->target->node)->GetChild(0, &child);
  if (child != (ISwerveObject *)0x0) {
    ((ISwerveTransformable *)this->target->node)->SetOrientation(childOrientation);
    ((ISwerveTransformable *)child)->GetOrientation(childOrientation);
    ((ISwerveTransformable *)this->target->node)->SetOrientation(orientation);
  }
  setHeading(orientation[0]);
  if (child != (ISwerveObject *)0x0)
    setPitch(childOrientation[0]);
}

/* ==== 0x0011F680  (file offset 0x1F680)  camera_move_focus =========================================== */
/* GUESS: name. Moves the camera's look-at point (focus) toward (x, y, z) (floats, their bits) for
   `elapsed` ms: each axis moves by its distance to the target, at most step = elapsed * (distance / 0.85)
   * speed, so it eases in, faster when far away. `speed` is a float the camera's MotionEntity +0x110
   points at (GUESS: its follow speed). The camera's update (camera_update) calls it with the middle of the
   object it follows. The clamps are the binary's float_compare_greater and movhi, written after the comma.
   Verified against the binary under emulation (unicorn, callees stubbed): 6,000 cases, the same. */
void Camera::moveFocus(float x, float y, float z, int32 elapsed)
{
  float dx = (x - focus[0]);
  float dy = (y - focus[1]);
  float dz = (z - focus[2]);
  float sum;
  float step;
  float minusStep;

  sum = (dx * dx);
  sum = ((dy * dy) + sum);
  sum = ((dz * dz) + sum);
  step = (Math::sqrtf(sum) / FLOAT_0_POINT_85);
  step = ((float)elapsed * step);
  step = (step * speeds[0]);
  minusStep = -step;
  if ((dx > step))
    dx = step;
  if ((minusStep > dx))
    dx = minusStep;
  if ((dy > step))
    dy = step;
  if ((minusStep > dy))
    dy = minusStep;
  if ((dz > step))
    dz = step;
  if ((minusStep > dz))
    dz = minusStep;
  focus[0] = (focus[0] + dx);
  focus[1] = (focus[1] + dy);
  focus[2] = (focus[2] + dz);
}

/* ==== 0x001202CC  (file offset 0x202CC)  camera_set_yaw ============================================== */
/* GUESS: name. The script's setYRot for the camera: its yaw around the focus point is the angle minus 90
   (degrees; camera_update places it at focus - (cos yaw, sin yaw) * cos pitch * distance, up by sin pitch
   * distance), and the next update skips the wall check (camera_avoid_walls) once, so the new angle is not
   turned back. Verified against the binary under emulation (unicorn, callees stubbed): 371 cases, the
   same. */
void Camera::setYaw(float angle)
{
  yaw = (angle - FLOAT_90);
  skipCollision = 1;
}

/* ==== 0x00121780  (file offset 0x21780)  camera_pitch_over_ground ==================================== */
/* GUESS: names. Tilts the camera so it stays above the ground near `point` (its x and y; its z is the
   target's middle): groundOffset becomes how far above the target's middle the camera must be, 1.5 above
   the ground a ray finds under the point from 50 above it (game_get_surface_height), or 1.5 above the
   target's feet when it finds none, plus the target's height less the flat distance to it when that is
   shorter. The wanted pitch is that offset's elevation angle (acos of the flat distance over the slant
   one, negative below), held between view[0] and view[1]; the pitch eases toward it by at most elapsed *
   |difference / 60| * the camera's +0x118 * 3, and, while the target stands still (its +0x74, GUESS: its
   last position, equals its position), only upward. The compares are the binary's bls, bcs, ldrhi, ldrcc,
   strhi and bleq / bne, written after the comma. Called by camera_update unless fixedView is set. Verified
   against the binary under emulation (unicorn, callees stubbed): 2,476 cases, the same. */
void Camera::pitchOverGround(float *point, int32 elapsed)
{
  float *last = (float *)((uint8 *)target + 0x74);
  float eye;
  float middle;
  float ground;
  float flat;
  float half;
  float slant;
  float value;
  float angle;
  float turn;
  float step;
  int32 hit;
  double wide;

  eye = (target->position[2] + 1.5f);   /* 1.5 */
  value = (target->getHeight() * 0.5f);
  middle = (value + target->position[2]);
  groundOffset = (eye - middle);
  ground = ((Game *)app->pGame)->getSurfaceHeight(point[0], point[1], (point[2] + 50.0f), -1.0f, (int32 *)&hit, 0, 0, 0);   /* 50 above, down (-1.0) */
  value = (position[1] - target->position[1]);
  flat = (position[0] - target->position[0]);
  flat = app->context->vectorLength3(flat, value, 0);
  half = (target->getHeight() * 0.5f);
  if (hit != 0) {
    ground = (ground + 1.5f);
    groundOffset = (ground - (target->position[2] + half));
  }
  value = target->getHeight();
  if ((value > flat)) {
    value = (target->getHeight() - flat);
    groundOffset = (value + groundOffset);
  }
  value = (point[0] - target->position[0]);
  slant = (value * value);
  value = (point[1] - target->position[1]);
  slant = ((value * value) + slant);
  slant = Math::sqrtf(((groundOffset * groundOffset) + slant));
  value = (point[0] - target->position[0]);
  flat = (value * value);
  value = (point[1] - target->position[1]);
  flat = Math::sqrtf(((value * value) + flat));
  angle = (float)(Math::acos((double)(flat / slant)));
  angle = (angle * FLOAT_RADIANS_TO_DEGREES);
  if ((groundOffset < 0))
    angle = -angle;
  if ((angle > view[0]))
    angle = view[0];
  if ((angle < view[1]))
    angle = view[1];
  turn = (angle - pitch);
  app->context->wrapAngle(&turn);
  step = (turn / FLOAT_60);
  wide = (double)step;
  if ((wide < ZERO_DOUBLE))
    step = -step;
  step = ((float)elapsed * step);
  step = (step * field_118);
  step = (step * FLOAT_3);
  if ((turn > step))
    turn = step;
  else {
    step = -step;
    if ((step > turn))
      turn = step;
  }
  if (!((last[0] == target->position[0])) ||
      !((last[1] == target->position[1])) ||
      ((turn > 0)))
    pitch = (pitch + turn);
}

/* ==== 0x00121B98  (file offset 0x21B98)  camera_recenter_yaw ========================================= */
/* GUESS: name. Turns the camera's yaw toward behind its target (targetHeading - 90, the yaw being the
   angle minus 90; see camera_set_yaw) for `elapsed` ms: by the wrapped difference, at most elapsed *
   |difference / 60| * the camera's +0x118 (GUESS: its turn speed) either way. The sign test is the
   binary's double_compare_less and bcs, the clamps its float_compare_greater and strhi, written after the
   comma. Called by camera_update while the target moves and the recentre key is held or activeRotation is
   set. Verified against the binary under emulation (unicorn, callees stubbed): 1,524 cases, the same. */
void Camera::recenterYaw(int32 elapsed)
{
  float turn = ((targetHeading - FLOAT_90) - yaw);
  float step;
  double wide;

  app->context->wrapAngle(&turn);
  step = (turn / FLOAT_60);
  wide = (double)step;
  if ((wide < ZERO_DOUBLE))
    step = -step;
  step = ((float)elapsed * step);
  step = (step * field_118);
  if ((turn > step))
    turn = step;
  else {
    step = -step;
    if ((step > turn))
      turn = step;
  }
  yaw = (yaw + turn);
  app->context->wrapAngle(&yaw);
}

/* ==== 0x00122B90  (file offset 0x22B90)  camera_update =============================================== */
/* GUESS: names. The camera's update, once a frame (game_update_carried_player and the game's frame
   routine, while its +0x3c is set). After the entity's own update (motion_entity_update) it finds its
   target when it has none (camera_find_target; the focus then snaps to the target and the pitch is 10),
   and returns when there is still none. It then: - eases the focus toward the target's middle
   (camera_move_focus); - saves the target's heading (targetHeading) and, while the target moves (its
   +0x40) and the recentre key is held or activeRotation is set, turns the yaw behind it
   (camera_recenter_yaw); - eases the distance toward 3.5 by elapsed * (3.5 - distance) * speed and caps it
   at 3.5 (the binary's float_compare_greater and strhi, written after the comma); - places itself at focus
   - (cos yaw, sin yaw) * cos pitch * distance, up by sin pitch * distance; in between, unless fixedView is
   set, camera_pitch_over_ground tilts the pitch to clear the ground (it reads the point's z, here still
   the target's middle), and unless skipCollision or fixedView is set, camera_avoid_walls pulls the point
   in front of a wall (skipCollision is cleared instead); - moves there, turns to face the focus and tilts
   toward it (direction_to), and keeps the real distance to the focus. The point's first x and y, 2 *
   position - focus, are overwritten before anything reads them (GUESS: leftover code); their calls are the
   binary's. Verified against the binary under emulation (unicorn, callees stubbed): 6,000 cases, the same.
   */
void Camera::update(int32 now, int32 elapsed)
{
  float middle[3];     /* the target's middle */
  float point[3];      /* where the camera goes */
  float toCamera[3];   /* from the focus to the point, flat */
  float offset[3];     /* from the focus to the point */
  float value;
  float cosine;
  float turn;
  float tilt;

  MotionEntity::update(now, elapsed);
  if (target == (LevelObject *)0x0) {
    findTarget();
    target->getPosition(focus);
    pitch = FLOAT_10;
    if (target == (LevelObject *)0x0)
      return;
  }
  middle[0] = target->position[0];
  middle[1] = target->position[1];
  value = (target->getHeight() * 0.5f);
  middle[2] = (value + target->position[2]);
  moveFocus(middle[0], middle[1], middle[2], elapsed);
  value = (focus[0] - position[0]);
  point[0] = (position[0] - value);
  value = (focus[1] - position[1]);
  point[1] = (position[1] - value);
  value = (target->getHeight() * 0.5f);
  point[2] = (value + target->position[2]);
  targetHeading = ((MotionEntity *)target)->getHeading();
  if (target->field_40 != 0 && (recenterHeld != 0 || activeRotation != 0))
    recenterYaw(elapsed);
  value = (3.5f - distance);   /* 3.5 - distance */
  value = ((float)elapsed * value);
  value = (value * speeds[0]);
  distance = (distance + value);
  if ((distance > 3.5f))
    distance = 3.5f;
  value = Math::cosf((yaw * FLOAT_DEGREES_TO_RADIANS));
  cosine = Math::cosf((pitch * FLOAT_DEGREES_TO_RADIANS));
  value = ((cosine * value) * distance);
  point[0] = (focus[0] - value);
  value = Math::sinf((yaw * FLOAT_DEGREES_TO_RADIANS));
  cosine = Math::cosf((pitch * FLOAT_DEGREES_TO_RADIANS));
  value = ((cosine * value) * distance);
  point[1] = (focus[1] - value);
  if (fixedView == 0)
    pitchOverGround(point, elapsed);
  value = Math::sinf((pitch * FLOAT_DEGREES_TO_RADIANS));
  point[2] = ((value * distance) + focus[2]);
  if (skipCollision == 0 && fixedView == 0)
    avoidWalls(position, point);
  else
    skipCollision = 0;
  setPosition(point[0], point[1], point[2]);
  turn = app->context->directionTo(focus[0], focus[1], point[0], point[1]);
  turn = ((turn + FLOAT_180) - heading);
  app->context->wrapAngle(&turn);
  this->turn(turn);
  toCamera[0] = (point[0] - focus[0]);
  toCamera[1] = (point[1] - focus[1]);
  toCamera[2] = 0;
  value = app->context->vectorLength(toCamera);
  tilt = app->context->directionTo(value, (point[2] - focus[2]), 0, 0);
  tilt = ((FLOAT_90 - getPitch()) + tilt);
  app->context->wrapAngle(&tilt);
  pitchBy(tilt);
  offset[0] = (point[0] - focus[0]);
  offset[1] = (point[1] - focus[1]);
  offset[2] = (point[2] - focus[2]);
  distance = app->context->vectorLength(offset);
}

