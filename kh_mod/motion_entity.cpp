/* motion_entity.cpp - MotionEntity */
#include "kh_mod.hpp"

/* ==== 0x0010B5E8  (file offset 0x0B5E8)  motion_entity_create ======================================== */
/* GUESS: name. Sets up a "MotionEntity" level object (kind 1, 0x1c8 bytes, allocated when `entity` is 0);
   returns it, or 0 when out of memory. Also the start of the kind 2 and 3 constructors. Verified against
   the binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the
   same. */
MotionEntity::MotionEntity(ISwerveObject *node, char *name) : LevelObject(node,name)   /* 0x1c8 bytes */
{
  kind = 1;
  orbitCenter = (LevelObject *)0x0;
  field_12c = 0;
  pitchNode = (ISwerveObject *)0x0;
  turning = 0;
  speeds = speedsCopy = 0;
  turnAngle = turnSpeed = 0;
}

/* ==== 0x0010C8B8  (file offset 0x0C8B8)  motion_entity_destroy ======================================= */
/* GUESS: names. The MotionEntity's destructor (kind 1, and the base of the character's and the camera's
   destructors, which call it with 0): frees its speeds and their copy (the helper table's free) when set,
   releases its pitchNode, then the LevelObject part (level_object_destroy), and the entity itself when
   `freeIt` is set (the binary's tail jump to helper_free at 0x0010c920). Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
MotionEntity::~MotionEntity()
{
  if (speeds != 0)
    (*g_pHelperFuncs->free)(speeds);
  if (speedsCopy != 0)
    (*g_pHelperFuncs->free)(speedsCopy);
  if (pitchNode != (ISwerveObject *)0x0)
    pitchNode->Release();
}

/* ==== 0x0010ECB8  (file offset 0x0ECB8)  motion_entity_rotate_by_heading ============================= */
/* GUESS: name. Turns the 2-D vector (x, y; floats, their bits) by the entity's heading, in place: an
   offset given relative to where it faces becomes one in the world (x cos - y sin, x sin + y cos). A z
   after them is left as it is. The binary leaves the new y in r0; no caller reads it. Verified against the
   binary under emulation (unicorn, callees stubbed): 756 cases, the same. */
void MotionEntity::rotateByHeading(float *vector)
{
  float x = vector[0];
  float y = vector[1];
  float angle;
  float sine;
  float cosine;
  float xCosine;
  float xSine;

  angle = (heading * FLOAT_DEGREES_TO_RADIANS);   /* degrees to radians: pi / 180 */
  sine = Math::sinf(angle);
  cosine = Math::cosf(angle);
  xCosine = (x * cosine);
  vector[0] = (xCosine - (y * sine));
  xSine = (x * sine);
  vector[1] = ((y * cosine) + xSine);
}

/* ==== 0x0011316C  (file offset 0x1316C)  motion_entity_move_to ======================================= */
/* GUESS: names. Starts a scripted move of the entity to (x, y, z), run by its update
   (motion_entity_update): with `onGround` the target's z drops to the surface under it
   (game_get_surface_height from 5 above, the entity hidden meanwhile when visible, and field_38 cleared).
   `curveX` / `curveY` / `curveZ` shape each axis (0 linear, 1 1 - cos, 2 sin); `delay` ms pass first
   (moveTime starts at -delay); `duration` is the move's length in ms, or, when negative, the distance over
   `speed` (units per second, kept per ms). At the end field_38, scriptsEnabled and the visibility take
   `endField38`, `endScriptsEnabled` and `endVisible` (0 or 1; 0xff leaves them; only 0 hides), and
   `scriptObject`, when set, runs its script 0x03AD1271. `bounceHeight` / `bounceDamping` start a bounce
   once it has stopped (0 none). Used by the script's moveTo, the throw and the drop of a carried object,
   the item drops and the enemies' hits. Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases, the same. */
void MotionEntity::beginMoveTo(float x, float y, float z, int32 onGround, int32 curveX, int32 curveY, int32 curveZ, int32 delay, int32 duration, float speed, int32 endField38, int32 endScriptsEnabled, int32 endVisible, float bounceHeight, float bounceDamping, LevelObject *scriptObject)
{
  int32 wasVisible;
  float height;
  int32 found;

  moveTo[0] = x;
  moveTo[1] = y;
  moveTo[2] = z;
  this->bounceHeight = bounceHeight;
  this->bounceDamping = bounceDamping;
  if (onGround != 0) {
    field_38 = 0;
    wasVisible = 0;
    if (visible != 0) {
      setVisible(0);
      wasVisible = 1;
    }
    height = (moveTo[2] + FLOAT_5);
    height = ((Game *)app->pGame)->getSurfaceHeight(moveTo[0], moveTo[1], height, FLOAT_MINUS_1, &found, 1, FLOAT_0_POINT_001, 1);
    if (wasVisible != 0)
      setVisible(1);
    if (found != 0)
      moveTo[2] = height;
  }
  moveCurves[0] = curveX;
  moveCurves[1] = curveY;
  moveCurves[2] = curveZ;
  moveTime = delay > 0 ? -delay : 0;
  moveDuration = duration;
  moveSpeed = (speed / FLOAT_1000);
  this->endField38 = (uint8)endField38;
  this->endScriptsEnabled = (uint8)endScriptsEnabled;
  this->endVisible = (uint8)endVisible;
  moveStarted = 0;
  moving = 1;
  moveScriptObject = scriptObject;
}

/* ==== 0x00114898  (file offset 0x14898)  motion_entity_get_pitch ===================================== */
/* GUESS: name. The pitch of a moving level object (its up/down angle; a float, its bits, in degrees).
   Verified against the binary under emulation (unicorn, callees stubbed): 279 cases, the same. */
float MotionEntity::getPitch()
{
  return pitch;
}

/* ==== 0x001148A0  (file offset 0x148A0)  motion_entity_get_heading =================================== */
/* GUESS: name. The heading of a moving level object (the direction it faces; a float, its bits, in
   degrees). Verified against the binary under emulation (unicorn, callees stubbed): 299 cases, the same.
   */
float MotionEntity::getHeading()
{
  return heading;
}

/* ==== 0x001180C4  (file offset 0x180C4)  motion_entity_setup ========================================= */
/* GUESS: names. The MotionEntity's set-up from its scene node (kind 1, game_setup_objects, and the start
   of the character's and the camera's): pitchNode is its node's first child as a Group (JSR-184 1.1,
   Group.getChild; QueryInterface 9, SWV_GROUP), the orientations reset (pitch 0 about x, heading 0 about
   z; Transformable.setOrientation on pitchNode and its node), the stored pitch and heading applied
   (field_120, field_124: motion_entity_pitch_by, motion_entity_turn), the LevelObject set-up
   (level_object_setup, which sets *error), then its speeds from its node's user parameter 0x3488ACED (one
   value per line, string_to_float, divided by 1000: per ms), kept twice (speeds and speedsCopy; the words
   freed), field_118 and field_11c from 0x1DED5D32 (user_parameter_get_float, divided by 1000; without it
   the binary divides what its stack slot holds, the saved second argument `error`), field_40 set (it
   moves: level_object_update reads its position) and its node's translation kept (restTranslation;
   Transformable.getTranslation). Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases, the same. */
void MotionEntity::setup(int32 *error)
{
  ISwerveObject *child;
  char *text;
  char **words;
  int32 count;
  int32 i;
  float speed;
  float value;

  child = (ISwerveObject *)0x0;
  ((ISwerveGroup *)node)->GetChild(0, &child);
  if (child != (ISwerveObject *)0x0) {
    child->QueryInterface(SWV_GROUP, (void **)&pitchNode);
    child->Release();
  }
  pitchAxis[1] = 0;
  pitchAxis[0] = 1.0f;
  pitchAxis[2] = 0;
  pitch = 0;
  headingAxis[0] = 0;
  headingAxis[1] = 0;
  headingAxis[2] = 1.0f;
  heading = 0;
  if (pitchNode != (ISwerveObject *)0x0)
    ((ISwerveTransformable *)pitchNode)->SetOrientation(&pitch);
  ((ISwerveTransformable *)node)->SetOrientation(&heading);
  pitchBy(field_120);
  turn(field_124);
  LevelObject::setup(error);
  text = (char *)0x0;
  app->context->userParameterGetText2(node, 0x3488ACED, &text);
  if (text != (char *)0x0) {
    count = app->context->stringSplit(text, (char *)STRING_CARRIAGE_RETURN_NEWLINE_001270F8, (char **)0x0, 0);
    if (0 < count) {
      speeds = (float *)operator new[](count << 2);
      speedsCopy = (float *)operator new[](count << 2);
      words = (char **)operator new[](count << 2);
      app->context->stringSplit(text, (char *)STRING_CARRIAGE_RETURN_NEWLINE_001270F8, words, count);
      for (i = 0; i < count; i++) {
        speed = (app->context->stringToFloat(words[i]) / FLOAT_1000);
        speeds[i] = speed;
        speedsCopy[i] = speed;
      }
      for (i = 0; i < count; i++)
        operator delete[](words[i]);
      operator delete[](words);
    }
    (*g_pHelperFuncs->free)(text);
    text = (char *)0x0;
  }
  value = Math::floatFromBits((uint32)error);   /* the stack slot's saved r1 */
  app->context->userParameterGetFloat(node, 0x1DED5D32, &value);
  field_118 = (value / FLOAT_1000);
  field_11c = field_118;
  field_40 = 1;
  ((ISwerveTransformable *)node)->GetTranslation(restTranslation);
}

/* ==== 0x0011CA70  (file offset 0x1CA70)  motion_entity_move_by ======================================= */
/* GUESS: name. motion_entity_translate_by with the same arguments; returns its result. Verified against
   the binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the
   same. */
int32 MotionEntity::moveBy(float dx, float dy, float dz, int32 relative)
{
  return translateBy(dx, dy, dz, relative);
}

/* ==== 0x0011CA8C  (file offset 0x1CA8C)  motion_entity_translate_by ================================== */
/* GUESS: names. Moves the entity by (dx, dy, dz) and hands the position to its node (slot +0x4c, JSR-184
   1.1, Transformable.setTranslation; the binary's tail jump at 0x0011cb30, so its result is returned).
   With `relative` the x, y offset is first turned by the entity's heading (motion_entity_rotate_by_heading
   on (dx, dy, dz)); z always moves by dz as given. Called through motion_entity_move_by, and directly by
   the character and enemy movement. Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases with the others of its round, the same. */
int32 MotionEntity::translateBy(float dx, float dy, float dz, int32 relative)
{
  float offset[3];

  if (relative == 0) {
    position[0] = (position[0] + dx);
    position[1] = (position[1] + dy);
  }
  else {
    offset[0] = dx;
    offset[1] = dy;
    offset[2] = dz;
    rotateByHeading(offset);
    position[0] = (position[0] + offset[0]);
    position[1] = (position[1] + offset[1]);
  }
  position[2] = (position[2] + dz);
  return ((ISwerveTransformable *)node)->SetTranslation(position);
}

/* ==== 0x0011E07C  (file offset 0x1E07C)  motion_entity_reset ========================================= */
/* GUESS: name. Puts a motion entity back at the origin, unrotated: position (0, 0, 0)
   (level_object_set_position), pitch and heading 0 (the binary tail-jumps to motion_entity_set_heading,
   0x0011e0b0). Used on the game's camera when the game is torn down. Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
void MotionEntity::reset()
{
  setPosition(0, 0, 0);
  setPitch(0);
  setHeading(0);
}

/* ==== 0x0011E36C  (file offset 0x1E36C)  motion_entity_pitch_by ====================================== */
/* GUESS: name. Tilts by `angle` degrees (a float, its bits; float_add adds): the pitch wrapped into
   -180..180 is handed to pitchNode (slot +0x5c, JSR-184 1.1, Transformable.setOrientation, an angle in
   degrees about an axis; the binary tail-jumps to it, 0x0011e3b8). Nothing without a pitchNode. The camera
   (camera_update) tilts with it to look at its target's middle. Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
void MotionEntity::pitchBy(float angle)
{
  if (pitchNode == (ISwerveObject *)0x0)
    return;
  pitch = (pitch + angle);
  app->context->wrapAngle(&pitch);
  ((ISwerveTransformable *)pitchNode)->SetOrientation(&pitch);
}

/* ==== 0x0011E3C0  (file offset 0x1E3C0)  motion_entity_turn ========================================== */
/* GUESS: names. Turns by `angle` degrees (a float, its bits). Without an orbit centre the heading simply
   grows by `angle`; with one (the camera's target), the entity moves around it: the new heading is the
   direction from the entity to the centre (direction_to) plus `angle`, and the entity goes to the point at
   the same distance (vector_length3) on that line, x = centre x - distance * cos, y = centre y + distance
   * sin (the heading in radians: times FLOAT_DEGREES_TO_RADIANS = pi/180; GUESS: float_sin cosine,
   float_cos sine), handed to its node (slot +0x4c, JSR-184 1.1, Transformable.setTranslation). Then the
   heading, wrapped into -180..180, goes to its node (slot +0x5c, JSR-184 1.1,
   Transformable.setOrientation; the binary tail-jumps to it, 0x0011e528). Ghidra's listing had read the
   centre's y from the wrong stack slot (in_r2). Verified against the binary under emulation (unicorn,
   callees stubbed): 3,000 cases with the others of its round, the same. */
void MotionEntity::turn(float angle)
{
  float center[3];
  float centerX;
  float centerY;
  float direction;
  float offsetY;
  float distance;
  float radians;
  float cosine;
  float sine;

  if (orbitCenter == (LevelObject *)0x0)
    heading = (heading + angle);
  else {
    orbitCenter->getPosition(center);
    centerX = center[0];
    orbitCenter->getPosition(center);
    centerY = center[1];
    direction = app->context->directionTo(position[0], position[1], centerX, centerY);
    offsetY = (position[1] - centerY);
    distance = app->context->vectorLength3((position[0] - centerX), offsetY, 0);
    heading = (direction + angle);
    radians = (heading * FLOAT_DEGREES_TO_RADIANS);
    cosine = Math::sinf(radians);
    sine = Math::cosf(radians);
    orbitCenter->getPosition(center);
    position[0] = (center[0] - (distance * cosine));
    orbitCenter->getPosition(center);
    position[1] = ((distance * sine) + center[1]);
    ((ISwerveTransformable *)node)->SetTranslation(position);
  }
  app->context->wrapAngle(&heading);
  ((ISwerveTransformable *)node)->SetOrientation(&heading);
}

/* ==== 0x0011E530  (file offset 0x1E530)  motion_entity_start_turn ==================================== */
/* GUESS: name. Starts a turn by `angle` degrees at `speed` (floats, their bits): turning is set, and the
   angle left is kept positive, its sign moved into the speed (float_compare_less leaves C set for angle >=
   0, or a NaN: `ldmiacs` at 0x0011e554, written after the comma). An enemy turns towards its target with
   speed 0.5. Verified against the binary under emulation (unicorn, callees stubbed): 253 cases, the same.
   */
void MotionEntity::startTurn(float angle, float speed)
{
  turning = 1;
  turnAngle = angle;
  turnSpeed = speed;
  if (!(angle < 0))
    return;
  turnSpeed = -turnSpeed;
  turnAngle = -turnAngle;
}

/* ==== 0x00120244  (file offset 0x20244)  motion_entity_set_pitch ===================================== */
/* GUESS: name. Sets the pitch (a float, its bits, in degrees), wrapped into -180..180, and hands it to
   pitchNode (slot +0x5c, JSR-184 1.1, Transformable.setOrientation; the binary tail-jumps to it,
   0x00120288). Nothing without a pitchNode. Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases with the others of its round, the same. */
void MotionEntity::setPitch(float pitch)
{
  if (pitchNode == (ISwerveObject *)0x0)
    return;
  this->pitch = pitch;
  app->context->wrapAngle(&this->pitch);
  ((ISwerveTransformable *)pitchNode)->SetOrientation(&this->pitch);
}

/* ==== 0x00120290  (file offset 0x20290)  motion_entity_set_heading =================================== */
/* GUESS: name. Sets the heading (a float, its bits, in degrees), wrapped into -180..180, and hands it to
   the scene node (slot +0x5c, JSR-184 1.1, Transformable.setOrientation; the binary tail-jumps to it,
   0x001202c8). Unlike motion_entity_set_pitch there is no check for the node. Used by the script's setYRot
   for anything but the camera (camera_set_yaw is the camera's), and by 10 other call sites (GUESS: to face
   a point or another object). Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases with the others of its round, the same. */
void MotionEntity::setHeading(float heading)
{
  this->heading = heading;
  app->context->wrapAngle(&this->heading);
  ((ISwerveTransformable *)node)->SetOrientation(&this->heading);
}

/* ==== 0x0012312C  (file offset 0x2312C)  motion_entity_update ======================================== */
/* GUESS: names. A moving entity's update (after level_object_update): when it rides on an object
   (field_12c) it moves by that object's last step (position - previousPosition;
   motion_entity_translate_by). A scripted move (moving; motion_entity_move_to) counts its time (moveTime
   += elapsed): once the delay is over it starts (moveFrom, moveDelta, the duration from the distance and
   moveSpeed when negative; shown), then each update places it at moveFrom + moveDelta * curve(time /
   duration) per axis (moveCurves: 0 the fraction, 2 sin, 1 1 - cos, of fraction * pi/2) until the fraction
   reaches 1.0: then at moveTo, with its end settings (field_38, scriptsEnabled, hidden when endVisible is
   0, moveScriptObject's script 0x03AD1271) and the bounce armed (bounceOffset = bounceHeight, from its z).
   Not moving, a bounce (a height above 0 and above its base) moves z by elapsed * moveSpeed * 2.0 up while
   bounceOffset is positive, down while negative; at the top it falls back from base + height, at the
   bottom the height shrinks by bounceDamping (0 below 0.01). Either way the position is set
   (thunk_level_object_set_position). Last, a turn under way (turning) turns by elapsed * turnSpeed until
   turnAngle is used up, the last step cut to what was left (motion_entity_turn). Used by the character,
   camera and region updates. Verified against the binary under emulation (unicorn, callees stubbed): 3,000
   cases, the same. */
void MotionEntity::update(int32 now, int32 elapsed)
{
  LevelObject *carrier;
  float dx;
  float dy;
  float step;
  float time;
  float progress;
  float angle;
  float curve;
  float bounce;
  float turn;
  float position[3];
  double value;
  int32 i;

  LevelObject::update(now, elapsed);
  carrier = (LevelObject *)field_12c;
  if (carrier != (LevelObject *)0x0) {
    dx = (carrier->position[0] - carrier->previousPosition[0]);
    dy = (carrier->position[1] - carrier->previousPosition[1]);
    translateBy(dx, dy, (carrier->position[2] - carrier->previousPosition[2]), 0);
  }
  step = (float)elapsed;
  if (moving != 0) {
    moveTime = moveTime + elapsed;
    if (moveStarted == 0) {
      if (moveTime >= 0) {
        moveFrom[0] = this->position[0];
        moveFrom[1] = this->position[1];
        moveFrom[2] = this->position[2];
        moveDelta[0] = (moveTo[0] - this->position[0]);
        moveDelta[1] = (moveTo[1] - this->position[1]);
        moveDelta[2] = (moveTo[2] - this->position[2]);
        if (moveDuration < 0)
          moveDuration =
               (int32)(app->context->vectorLength3(moveDelta[0], moveDelta[1], moveDelta[2]) / moveSpeed);
        setVisible(1);
        moveStarted = 1;
      }
    }
    else {
      time = (float)moveTime;
      progress = (time / (float)moveDuration);
      value = (double)progress;
      if (((ONE_DOUBLE <= value))) {
        if (endField38 == 0)
          field_38 = 0;
        else if (endField38 == 1)
          field_38 = 1;
        if (endScriptsEnabled == 0)
          scriptsEnabled = 0;
        else if (endScriptsEnabled == 1)
          scriptsEnabled = 1;
        if (endVisible == 0)
          setVisible(0);
        if (moveScriptObject != (LevelObject *)0x0)
          app->context->runObjectScript(moveScriptObject->nameId, 0x03AD1271);
        moving = 0;
        this->position[0] = moveTo[0];
        this->position[1] = moveTo[1];
        this->position[2] = moveTo[2];
      }
      else {
        angle = (progress * 1.570796f);
        for (i = 0; i < 3; i++) {
          curve = progress;
          if (moveCurves[i] == 2)
            curve = Math::sinf(angle);
          if (moveCurves[i] == 1)
            curve = (float)(ONE_DOUBLE - (double)(Math::cosf(angle)));
          position[i] = ((moveDelta[i] * curve) + moveFrom[i]);
        }
        this->position[0] = position[0];
        this->position[1] = position[1];
        this->position[2] = position[2];
      }
      if (moving == 0) {
        bounceOffset = bounceHeight;
        bounceBase = this->position[2];
      }
      setPosition(this->position[0], this->position[1], this->position[2]);
    }
  }
  else if ((!(bounceHeight == 0)) &&
           ((bounceHeight > bounceBase))) {
    bounce = ((step * moveSpeed) * 2.0f);
    if (((bounce < 0)))
      bounce = -bounce;
    if (((bounceOffset < 0)))
      bounce = -bounce;
    this->position[2] = (this->position[2] + bounce);
    bounceOffset = (bounceOffset - bounce);
    if (((bounce > 0)) &&
        ((bounceOffset <= 0))) {
      this->position[2] = (bounceBase + bounceHeight);
      bounceOffset = -bounceHeight;
    }
    else if (((bounce < 0)) &&
             ((bounceOffset >= 0))) {
      this->position[2] = bounceBase;
      bounceHeight = (bounceHeight * bounceDamping);
      value = (double)bounceHeight;
      if (((value < DOUBLE_0_POINT_01)))
        bounceHeight = 0;
      bounceOffset = bounceHeight;
    }
    setPosition(this->position[0], this->position[1], this->position[2]);
  }
  if (turning != 0) {
    turn = (step * turnSpeed);
    angle = turn;
    if (((turn < 0)))
      angle = -turn;
    turnAngle = (turnAngle - angle);
    if (((turnAngle <= 0))) {
      angle = turnAngle;
      if (((turn < 0)))
        angle = -angle;
      turn = (turn + angle);
      turning = 0;
    }
    this->turn(turn);
  }
}

