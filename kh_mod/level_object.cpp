/* level_object.cpp - LevelObject */
#include "kh_mod.hpp"

/* ==== 0x0010B8CC  (file offset 0x0B8CC)  level_object_create ========================================= */
/* GUESS: name. Sets up a plain level object (allocating its 0x110 bytes when `object` is 0) for the scene
   node `node` (AddRef'd) named `name`; returns it, or 0 when out of memory. The other level object
   constructors start with it. Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases with the others of its round, the same. */
LevelObject::LevelObject(ISwerveObject *node, char *name)   /* 0x110 bytes */
{
  app = (KHApp *)(*g_pHelperFuncs->GetAppInstance)();
  kind = 0;
  this->node = node;
  node->AddRef();
  nameId = app->context->stringHash((const char *)name);
  parent = (LevelObject *)0x0;
  field_10 = (ISwerveObject *)0x0;
  scriptsEnabled = 1;
  field_30 = 0;
  field_38 = field_3c = 1;
  field_40 = field_44 = field_48 = field_4c = 0;
  field_50 = hasTriggerScripts = playerInside = needsFacing = 0;
  clipartNode = (ISwerveObject *)0x0;
  clipart = (char *)0x0;
  clipartLoaded = 0;
  sceneShapeCount = 0;
  shapeCount = 0;
  scripts[0] = scripts[1] = scripts[2] = scripts[3] =
    (ScriptCommand **)0x0;
  scriptLengths[0] = scriptLengths[1] = scriptLengths[2] =
    scriptLengths[3] = 0;
}

/* ==== 0x0010CAB0  (file offset 0x0CAB0)  level_object_destroy ======================================== */
/* GUESS: names. A level object's destructor (kind 0, and the base of the other kinds' destructors, which
   call it with 0): releases its field_10 node, unloads its clipart when loaded (clipartLoaded with a
   clipartNode: level_object_unload_clipart with field_20 and field_24), frees its clipart's name (the
   helper table's free) and clears it, releases its node, destroys the commands of each of its four event
   scripts (script_command_destroy) and frees the script, destroys its scene shapes and its shapes
   (collision_shape_destroy), then frees the object itself when `freeIt` is set (the binary's tail jump to
   helper_free at 0x0010cc90). The binary repeats the script loop once per script. Verified against the
   binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
LevelObject::~LevelObject()
{
  int32 script;
  int32 i;

  if (field_10 != (ISwerveObject *)0x0)
    field_10->Release();
  if (clipartLoaded != 0 && clipartNode != (ISwerveObject *)0x0)
    unloadClipart(field_20, field_24);
  if (clipart != (char *)0x0) {
    (*g_pHelperFuncs->free)(clipart);
    clipart = (char *)0x0;
  }
  if (node != (ISwerveObject *)0x0)
    node->Release();
  for (script = 0; script < 4; script++) {
    if (scripts[script] != (ScriptCommand **)0x0) {
      for (i = 0; i < scriptLengths[script]; i++) {
        if (scripts[script][i] != (ScriptCommand *)0x0)
          delete scripts[script][i];
      }
      operator delete[](scripts[script]);
    }
  }
  for (i = 0; i < sceneShapeCount; i++) {
    if (sceneShapes[i] != (CollisionShape *)0x0)
      delete sceneShapes[i];
  }
  for (i = 0; i < shapeCount; i++) {
    if (shapes[i] != (CollisionShape *)0x0)
      delete shapes[i];
  }
}

/* ==== 0x00110860  (file offset 0x10860)  level_object_run_script ===================================== */
/* GUESS: name. Runs one of a level object's event scripts (script_run, the binary's tail jump, whose
   result it returns): 0 onInit (level_object_setup, once they are loaded), 1 onEntry and 2 onExit (the
   collision handler level_object_update_trigger; character_update), 3 onUIAction (the key handler
   game_on_key, for Game.actionObject on the Action key or SELECT). The names are the scene node's user
   parameters the scripts are read from (their string_hash). Another `which` runs `which` commands from
   address 0: no caller passes one. Verified against the binary under emulation (unicorn, callees stubbed):
   402 cases, the same. */
int32 LevelObject::runScript(int32 which)
{
  ScriptCommand **commands = (ScriptCommand **)0x0;
  int32 count = which;

  if (which >= 0 && which < 4) {
    count = scriptLengths[which];
    commands = scripts[which];
  }
  return app->context->scriptRun(count, commands);   /* the binary's tail jump */
}

/* ==== 0x001136C8  (file offset 0x136C8)  level_object_get_surface ==================================== */
/* GUESS: names. Whether the point (x, y) (floats, their bits) is over one of the object's solid scene
   shapes (kind 2): one that a body of `radius`, no height, just under the shape's top (0.05 below it)
   would overlap (collision_shape_allows says no). Then *bottom and *top are that shape's z range (its
   position plus its box's minimum and maximum z); the last such shape counts. 1 when there is one, else 0.
   The ground and ceiling query game_get_surface_height asks every object that has collision (+0x38) for
   it. Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
int32 LevelObject::getSurface(float x, float y, float *bottom, float *top, float radius)
{
  CollisionShape *shape;
  float shapeTop;
  float shapeBottom;
  int32 found = 0;
  int32 i;

  for (i = 0; i < sceneShapeCount; i++) {
    shape = sceneShapes[i];
    if (shape->kind != 2)
      continue;
    shapeTop = (shape->position[2] + shape->maximum[2]);
    shapeBottom = (shape->position[2] + shape->minimum[2]);
    if (shape->allows(x, y, (shapeTop - FLOAT_0_POINT_05), radius, 0) == 0) {
      *top = shapeTop;
      found = 1;
      *bottom = shapeBottom;
    }
  }
  return found;
}

/* ==== 0x00113784  (file offset 0x13784)  level_object_get_height ===================================== */
/* GUESS: name. The height (a float, its bits) of a level object's first collision shape: the first one of
   its scene, else the first one its level data lists; 0 without one. Callers add half of it to the
   object's z (+0x70) for the middle of its body. Verified against the binary under emulation (unicorn,
   callees stubbed): 3,000 cases, the same. */
float LevelObject::getHeight()
{
  CollisionShape *shape = sceneShapes[0] != (CollisionShape *)0x0 ? sceneShapes[0] : shapes[0];

  return shape != (CollisionShape *)0x0 ? shape->height : 0;
}

/* ==== 0x00113CC4  (file offset 0x13CC4)  level_object_get_position =================================== */
/* GUESS: name. Copies a level object's position (x, y, z floats) to `position`. Verified against the
   binary under emulation (unicorn, callees stubbed): 6,000 cases, the same. */
void LevelObject::getPosition(float *position)
{
  position[0] = this->position[0];
  position[1] = this->position[1];
  position[2] = this->position[2];
}

/* ==== 0x00114750  (file offset 0x14750)  level_object_is_visible ===================================== */
/* GUESS: names. Whether a level object's scene node has its own rendering flag set: asks the node (slot
   34, JSR-184 1.1, Node.isRenderingEnabled: the local flag, not the effective status, which a disabled
   ancestor clears) into `visible` and returns it. Used by boss_combat_region_pick_marker. Verified against
   the binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the
   same. */
int32 LevelObject::isVisible()
{
  ((ISwerveNode *)node)->IsRenderingEnabled(&visible);
  return visible;
}

/* ==== 0x00118910  (file offset 0x18910)  level_object_setup ========================================== */
/* GUESS: names. A level object's set-up from its scene node (game_setup_objects for kind 0, and the
   set-ups of the MotionEntity, the combat region and the boss region): field_30 is set, the position and
   previousPosition are its node's world position (node_get_world_position), then its user parameters
   (their texts, user_parameter_get_text_2; each text is freed): 0x178BD97D: words split at " "
   (string_split): its clipart's name (clipart, string_replace), then "1" or not for field_20 - field_2c
   (level_object_load_clipart's flags; the words freed); 0x18FC8335: the name of its second node, field_10
   (string_hash; the World's Find, JSR-184 1.1, Object3D.find); 0x3310A2A1, 0x0B090BAC, 0x08E8548D,
   0x19631267: its onInit, onEntry, onExit and onUIAction scripts (script_parse_lines into scripts[0] -
   [3], their lengths); onEntry and onExit set hasTriggerScripts; 0x2101870D: lines (split at "\r\n"), one
   collision shape each in shapes (collision_shape_create, collision_shape_setup; the binary frees the text
   again, already 0, per line); 0x32CA0CC6: needsFacing and facingAngle (string_to_float). Then the shapes
   of its scene (game_collect_collision_shapes into sceneShapes): none clears field_38, some set field_48
   and make the first one's radius its radius (else 0). With a clipart name it loads it
   (level_object_load_clipart, which sets *error). Last its tags (node_has_tag): "Moving" field_40, "Align"
   field_44, "NonTerrain" field_4c, "TerrainOnly" field_50; it reads and sets its visibility
   (level_object_is_visible, level_object_set_visible) and runs its onInit script (level_object_run_script
   0). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void LevelObject::setup(int32 *error)
{
  char *text;
  char **words;
  int32 count;
  int32 i;
  uint32 hash;
  CollisionShape *shape;

  field_30 = 1;
  app->context->nodeGetWorldPosition(position, node);
  previousPosition[0] = position[0];
  previousPosition[1] = position[1];
  previousPosition[2] = position[2];
  text = (char *)0x0;
  app->context->userParameterGetText2(node, 0x178BD97D, &text);
  if (text != (char *)0x0) {
    count = app->context->stringSplit(text, (char *)DATA_AT_0012774C, (char **)0x0, 0);
    words = (char **)operator new[](count << 2);
    app->context->stringSplit(text, (char *)DATA_AT_0012774C, words, count);
    app->context->stringReplace(words[0], &clipart);
    if (1 < count)
      field_20 = (*g_pHelperFuncs->strcmp)(words[1], (char *)DATA_AT_00127750) == 0;
    if (2 < count)
      field_24 = (*g_pHelperFuncs->strcmp)(words[2], (char *)DATA_AT_00127750) == 0;
    field_28 = 0;
    if (3 < count && (*g_pHelperFuncs->strcmp)(words[3], (char *)DATA_AT_00127750) == 0)
      field_28 = 1;
    field_2c = 0;
    if (4 < count && (*g_pHelperFuncs->strcmp)(words[4], (char *)DATA_AT_00127750) == 0)
      field_2c = 1;
    (*g_pHelperFuncs->free)(text);
    text = (char *)0x0;
    for (i = 0; i < count; i++)
      operator delete[](words[i]);
    operator delete[](words);
  }
  app->context->userParameterGetText2(node, 0x18FC8335, &text);
  if (text != (char *)0x0) {
    hash = app->context->stringHash(text);
    ((ISwerveObject3D *)app->pObj6c)->Find(hash, &field_10);
    (*g_pHelperFuncs->free)(text);
    text = (char *)0x0;
  }
  app->context->userParameterGetText2(node, 0x3310A2A1, &text);
  if (text != (char *)0x0) {
    scriptLengths[0] = app->context->scriptParseLines(text, &scripts[0], (int32)this);
    (*g_pHelperFuncs->free)(text);
    text = (char *)0x0;
  }
  app->context->userParameterGetText2(node, 0x0B090BAC, &text);
  if (text != (char *)0x0) {
    scriptLengths[1] = app->context->scriptParseLines(text, &scripts[1], (int32)this);
    (*g_pHelperFuncs->free)(text);
    text = (char *)0x0;
    hasTriggerScripts = 1;
  }
  app->context->userParameterGetText2(node, 0x08E8548D, &text);
  if (text != (char *)0x0) {
    scriptLengths[2] = app->context->scriptParseLines(text, &scripts[2], (int32)this);
    (*g_pHelperFuncs->free)(text);
    text = (char *)0x0;
    hasTriggerScripts = 1;
  }
  app->context->userParameterGetText2(node, 0x19631267, &text);
  if (text != (char *)0x0) {
    scriptLengths[3] = app->context->scriptParseLines(text, &scripts[3], (int32)this);
    (*g_pHelperFuncs->free)(text);
    text = (char *)0x0;
  }
  app->context->userParameterGetText2(node, 0x2101870D, &text);
  if (text != (char *)0x0) {
    shapeCount = app->context->stringSplit(text, (char *)STRING_CARRIAGE_RETURN_NEWLINE_00127754, (char **)0x0, 0);
    words = (char **)operator new[](shapeCount << 2);
    app->context->stringSplit(text, (char *)STRING_CARRIAGE_RETURN_NEWLINE_00127754, words, shapeCount);
    for (i = 0; i < shapeCount; i++) {
      shape = new CollisionShape();
      shapes[i] = shape;
      shape->setup(node, words[i]);
      (*g_pHelperFuncs->free)(text);
      text = (char *)0x0;
      operator delete[](words[i]);
    }
    operator delete[](words);
  }
  app->context->userParameterGetText2(node, 0x32CA0CC6, &text);
  if (text != (char *)0x0) {
    needsFacing = 1;
    facingAngle = app->context->stringToFloat(text);
    (*g_pHelperFuncs->free)(text);
    text = (char *)0x0;
  }
  sceneShapeCount = ((Game *)app->pGame)->collectCollisionShapes(node, sceneShapes);
  radius = 0;
  if (sceneShapeCount <= 0)
    field_38 = 0;
  else {
    field_48 = 1;
    radius = sceneShapes[0]->radius;
  }
  if (clipart != (char *)0x0)
    loadClipart(field_20, field_24, field_28, field_2c, error);
  field_40 = app->context->nodeHasTag(node, STRING_MOVING);
  field_44 = app->context->nodeHasTag(node, STRING_ALIGN);
  field_4c = app->context->nodeHasTag(node, STRING_NONTERRAIN);
  field_50 = app->context->nodeHasTag(node, STRING_TERRAINONLY);
  isVisible();
  setVisible(visible);
  runScript(0);
}

/* ==== 0x00119C10  (file offset 0x19C10)  level_object_allows ========================================= */
/* GUESS: name. Whether the object's first shape (shapes[0], the first its node's user parameter 0x2101870D
   lists) allows a body at (x, y, z) with `radius` and `height` (collision_shape_allows): 1 or 0, and 0
   when it has no shapes. A second shape is not tested. The enemies' step finder enemy_fit_walk asks it of
   the enemy's combat region, whose shape holds them in. Ghidra's 7th parameter is a stack word the binary
   passes on and collision_shape_allows does not read; the high word it returned is r1 reloaded. Verified
   against the binary under emulation (unicorn, callees stubbed): 578 cases, the same. */
int32 LevelObject::allows(float x, float y, float z, float radius, float height)
{
  if (shapeCount < 1)
    return 0;
  return shapes[0]->allows(x, y, z, radius, height) != 0;
}

/* ==== 0x00119CE0  (file offset 0x19CE0)  level_object_find_blocking_shape ============================ */
/* GUESS: name. The first of the object's scene shapes (sceneShapes, any kind) that does not allow a body
   at (x, y, z) with `radius` and `height` (collision_shape_allows), or 0 when none blocks it. The binary
   passes a third stack word, 0, that collision_shape_allows does not read. Used by
   game_find_blocking_shape for the player character. Verified against the binary under emulation (unicorn,
   callees stubbed): 606 cases, the same. */
CollisionShape *LevelObject::findBlockingShape(float x, float y, float z, float radius, float height)
{
  int32 i;

  for (i = 0; i < sceneShapeCount; i++)
    if (sceneShapes[i]->allows(x, y, z, radius, height) == 0)
      return sceneShapes[i];
  return (CollisionShape *)0x0;
}

/* ==== 0x0011B044  (file offset 0x1B044)  level_object_load_clipart =================================== */
/* GUESS: names. Loads a level object's clipart (its `clipart` name) into its scene node as its clipartNode
   (app_context_add_object, with `addAnimations` and `duplicate`; the script's loadClipart with its flags,
   and the LevelObject set-up level_object_setup with field_20 - field_2c). Loaded, it is marked
   (clipartLoaded) and, with `createObjects`, the clipart's level objects are created (game_create_objects,
   this object their parent) and set up (game_setup_objects, which sets *error); not loaded, *error is
   0x110 unless `optional` is set. Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases, the same. */
void LevelObject::loadClipart(int32 addAnimations, int32 createObjects, int32 duplicate, int32 optional, int32 *error)
{
  clipartNode = app->context->addObject(clipart, node, addAnimations, duplicate);
  if (clipartNode == (ISwerveObject *)0x0) {
    if (optional == 0)
      *error = 0x110;
  }
  else {
    clipartLoaded = 1;
    if (createObjects != 0) {
      ((Game *)app->pGame)->createObjects(clipartNode, this);
      ((Game *)app->pGame)->setupObjects(error);
    }
  }
}

/* ==== 0x0011FC80  (file offset 0x1FC80)  level_object_set_picking ==================================== */
/* GUESS: names. Turns picking of a level object on or off (JSR-184 1.1, Node.setPickingEnable): its node
   and, when it has one, its second node field_10 (the binary's tail jump at 0x0011fcbc). Used to keep the
   character's own models out of the camera and ground rays. Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
void LevelObject::setPicking(int32 enable)
{
  ((ISwerveNode *)node)->SetPickingEnable(enable);
  if (field_10 != (ISwerveObject *)0x0)
    ((ISwerveNode *)field_10)->SetPickingEnable(enable);
}

/* ==== 0x0011FD90  (file offset 0x1FD90)  level_object_set_position =================================== */
/* GUESS: name. Moves a level object to (x, y, z) (floats, their bits): its position is set and handed to
   its node (slot +0x4c, JSR-184 1.1, Transformable.setTranslation; the binary's tail jump at 0x0011fdb8,
   so its result is returned). Without a node nothing is set, and r0 is left as the object. Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round,
   the same. */
int32 LevelObject::setPosition(float x, float y, float z)
{
  if (node == (ISwerveObject *)0x0)
    return (int32)this;
  position[0] = x;
  position[1] = y;
  position[2] = z;
  return ((ISwerveTransformable *)node)->SetTranslation(position);
}

/* ==== 0x001201CC  (file offset 0x201CC)  level_object_set_visible ==================================== */
/* GUESS: name. Shows or hides a level object (the script's setVis): `visible` is kept and handed to its
   node's rendering flag (slot +0x8c, JSR-184 1.1, Node.setRenderingEnable) and to field_10's, and to its
   picking (level_object_set_picking; the binary's tail jump at 0x00120240). With field_50 set the node is
   never drawn (rendering 0) but its picking still follows `visible`; with field_4c set (and field_50
   clear) it is drawn as asked but never pickable. Verified against the binary under emulation (unicorn,
   callees stubbed): 3,000 cases with the others of its round, the same. */
void LevelObject::setVisible(int32 visible)
{
  int32 rendering = 0;
  int32 picking = 0;

  this->visible = visible;
  if (field_50 != 0)
    picking = visible;
  else if (field_4c == 0)
    rendering = picking = visible;
  else
    rendering = visible;
  ((ISwerveNode *)node)->SetRenderingEnable(rendering);
  if (field_10 != (ISwerveObject *)0x0)
    ((ISwerveNode *)field_10)->SetRenderingEnable(this->visible);
  setPicking(picking);
}

/* ==== 0x001213FC  (file offset 0x213FC)  level_object_update_trigger ================================= */
/* GUESS: names. A level object's trigger, for the player (game_update_objects, for each object with
   hasTriggerScripts; the player character's position, radius, height and heading): while the player is
   outside, entering its first shape (collision_shape_allows, the player as a point: radius 0, `radius` is
   not read) and, with needsFacing, facing it (the direction from the player to the object minus `heading`
   within +-facingAngle) runs its onEntry script (level_object_run_script 1, while scriptsEnabled) and
   marks the player inside; while inside, facing away (with needsFacing) or entering its second shape runs
   onExit (2) and marks the player outside. Returns r0 as kh.mod leaves it, which no caller reads: the binary pops the r0 it pushed
   (`object`), but that stack word is also the first stack argument of the calls, so it is 0 after a
   collision_shape_allows call and the object's position[1] after a direction_to call (`result`); Ghidra
   had built a 64-bit value. Written from the disassembly (0x001213fc - 0x00121580).
   FIXED (GAME_BUGS.md, "A trigger's facing angle is not wrapped"): the binary tested the difference as it
   was, so facing an object across the +-180 degree line counted as facing away. Here it is brought into
   -180..180 first (wrap_angle). Differs from the binary since. */
LevelObject *LevelObject::updateTrigger(float x, float y, float z, float radius, float height, float heading)
{
  float angle;
  float limit;   /* facingAngle, read again for each compare by the binary */
  LevelObject *result = this;   /* the pushed r0, the calls' first stack argument */

  if (playerInside == 0) {
    if (shapeCount <= 0)
      return result;
    result = (LevelObject *)0x0;
    if (shapes[0]->allows(x, y, z, 0, height) == 0)
      return result;
    if (needsFacing != 0) {
      /* the binary leaves position[1]'s bits in r0 here; game_update discards the result */
      angle = (app->context->directionTo(x, y, position[0], position[1]) - heading);
      app->context->wrapAngle(&angle);
      limit = facingAngle;
      if ((((-limit) > angle)) ||
          ((angle > limit)))
        return result;
    }
    if (scriptsEnabled != 0)
      runScript(1);
    playerInside = 1;
    return result;
  }
  if (needsFacing != 0) {
    /* the binary leaves position[1]'s bits in r0 here; game_update discards the result */
    angle = (app->context->directionTo(x, y, position[0], position[1]) - heading);
    app->context->wrapAngle(&angle);
    limit = facingAngle;
    if (!((((-limit) > angle)) ||
          ((angle > limit)))) {
      if (shapeCount <= 1)
        return result;
      result = (LevelObject *)0x0;
      if (shapes[1]->allows(x, y, z, 0, height) == 0)
        return result;
    }
  }
  else {
    if (shapeCount <= 1)
      return result;
    result = (LevelObject *)0x0;
    if (shapes[1]->allows(x, y, z, 0, height) == 0)
      return result;
  }
  if (scriptsEnabled != 0)
    runScript(2);
  playerInside = 0;
  return result;
}

/* ==== 0x0012164C  (file offset 0x2164C)  level_object_unload_clipart ================================= */
/* GUESS: name. Unloads a level object's clipart (the script's unloadClipart, and level_object_destroy):
   when it has a clipartNode, with `destroyChildren` its children are destroyed first
   (game_destroy_children), then the clipartNode is taken out of its node (app_context_remove_object;
   `dropAnimations` drops the animations whose controllers left the World) and cleared; then the clipart's
   name, if any, is freed and cleared. Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases, the same. */
void LevelObject::unloadClipart(int32 dropAnimations, int32 destroyChildren)
{
  if (clipartNode != (ISwerveObject *)0x0) {
    if (destroyChildren != 0)
      ((Game *)app->pGame)->destroyChildren(this);
    app->context->removeObject(clipartNode, node, dropAnimations);
    clipartNode = (ISwerveObject *)0x0;
  }
  if (clipart != (char *)0x0) {
    (*g_pHelperFuncs->free)(clipart);
    clipart = (char *)0x0;
  }
}

/* ==== 0x0012407C  (file offset 0x2407C)  level_object_update ========================================= */
/* GUESS: names. The update every level object has (game_update_objects, and the kinds' own updates:
   combat_region_update, motion_entity_update, boss_combat_region_update, game_update_carried_player): while field_40 is
   set, the position is kept as previousPosition and read again from its clipart's scene, or its node when
   there is none (node_get_world_position); every scene shape and shape then takes it as its position, and
   a "poly" (form 8) has its box worked out again (collision_shape_update_bounds; kh.mod also leaves the
   node in r1). While field_44 is set its node is aligned to the World's active camera (JSR-184 1.1,
   World.getActiveCamera, Node.align). Last, `now` and `elapsed` are kept. Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void LevelObject::update(int32 now, int32 elapsed)
{
  int32 i;
  ISwerveObject *camera;

  if (field_40 != 0) {
    previousPosition[0] = position[0];
    previousPosition[1] = position[1];
    previousPosition[2] = position[2];
    app->context->nodeGetWorldPosition(position, clipartNode != (ISwerveObject *)0x0 ? clipartNode :
                            node);
    for (i = 0; i < sceneShapeCount; i++) {
      sceneShapes[i]->position[0] = position[0];
      sceneShapes[i]->position[1] = position[1];
      sceneShapes[i]->position[2] = position[2];
      if (sceneShapes[i]->form == 8)
        sceneShapes[i]->updateBounds();
    }
    for (i = 0; i < shapeCount; i++) {
      shapes[i]->position[0] = position[0];
      shapes[i]->position[1] = position[1];
      shapes[i]->position[2] = position[2];
      if (shapes[i]->form == 8)
        shapes[i]->updateBounds();
    }
  }
  if (field_44 != 0) {
    camera = (ISwerveObject *)0x0;
    ((ISwerveWorld *)app->pObj6c)->GetActiveCamera(&camera);
    if (camera != (ISwerveObject *)0x0) {
      ((ISwerveNode *)node)->Align(camera);
      camera->Release();
    }
  }
  updateTime = now;
  updateElapsed = elapsed;
}

