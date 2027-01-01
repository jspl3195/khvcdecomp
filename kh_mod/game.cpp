/* game.cpp - Game */
#include "kh_mod.hpp"

/* ==== 0x0010A5D8  (file offset 0x0A5D8)  game_create ================================================= */
/* GUESS: names. The game's constructor (0x23c bytes, allocated when `game` is 0; made by the level's
   start, app_load_level, which keeps it in KHApp.pGame): loads "base.m3g" as the app's World
   (m3g_load_world, KHApp.pObj6c), finds its root (user id 0x1922F406) and adds "character_grp" and
   "general_scripts" to it (app_context_add_object), creates the camera from the root's node 0x038AD7F2
   (camera_create "Camera") and the player's character from 0x0AD65F3D (character_create "Character"), each
   node released after, hides the fade plane (0x334C8936: picking and rendering off), then adds the level
   `levelName` (field_04; KHApp.progress->levelLoaded set, or the error 501 when it is missing). With the
   root found, its level objects are created (game_create_objects) and the HUD opened (hud_create,
   screen_stack_open). Last the 13 sound effects (sora_jump.qcp ... magic_cast.qcp, through string_replace)
   become KHApp.effects (sound_set_create, at the progress's sound volume), the names freed. `*error`: 0,
   501 without the level, or -1 when base.m3g, its root, a scene or a node is missing. The binary also
   tests the m3g failure's -1 against 501 before skipping the objects. Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases, the same. */
Game::Game(const char *levelName, int32 *error)   /* 0x23c bytes */
{
  int32 status;
  KHApp *app;
  ISwerveObject *world;
  ISwerveObject *node;
  char **names;
  int32 i;

  status = 0;
  this->app = (KHApp *)(*g_pHelperFuncs->GetAppInstance)();
  character = (Character *)0x0;
  camera = (Camera *)0x0;
  actionObject = (LevelObject *)0x0;
  fadePlane = (ISwerveObject *)0x0;
  fadeTime = 0;
  fadeAlpha = 0;
  terrainLevelSet = 0;
  for (i = 0; i < 120; i++)
    objects[i] = (LevelObject *)0x0;
  field_20c = 0;
  for (i = 0; i < 5; i++)
    sequences[i] = (ScriptSequence *)0x0;
  world = this->app->context->m3gLoadWorld(STRING_BASE_DOT_M3G);
  this->app->pObj6c = world;
  if (world == (ISwerveObject *)0x0)
    status = -1;
  root = (ISwerveObject *)0x0;
  if (status == 0) {
    world = this->app->pObj6c;
    ((ISwerveObject3D *)world)->Find(0x1922F406, &root);
    status = -1;
    if (root != (ISwerveObject *)0x0 &&
        (characterGroup = this->app->context->addObject(STRING_CHARACTER_GRP_001277DC, root, 0, 0)) != (ISwerveObject *)0x0 &&
        (generalScripts = this->app->context->addObject(STRING_GENERAL_SCRIPTS, root, 0, 0)) != (ISwerveObject *)0x0) {
      node = (ISwerveObject *)0x0;
      ((ISwerveObject3D *)root)->Find(0x038AD7F2, &node);
      if (node != (ISwerveObject *)0x0) {
        camera = new Camera(node, (char *)STRING_CAMERA);
        node->Release();
        ((ISwerveObject3D *)root)->Find(0x334C8936, &fadePlane);
        if (fadePlane != (ISwerveObject *)0x0) {
          ((ISwerveNode *)fadePlane)->SetPickingEnable(0);
          ((ISwerveNode *)fadePlane)->SetRenderingEnable(0);
        }
        node = (ISwerveObject *)0x0;
        ((ISwerveObject3D *)root)->Find(0x0AD65F3D, &node);
        if (node != (ISwerveObject *)0x0) {
          character = new Character(node, (char *)STRING_CHARACTER);
          node->Release();
          field_04 = this->app->context->addObject(levelName, root, 0, 0);
          if (field_04 != (ISwerveObject *)0x0) {
            this->app->progress->levelLoaded = 1;
            status = 0;
          }
          else
            status = INTEGER_501;
        }
      }
    }
  }
  if (status == 0 || status == 501) {
    createObjects(root, (LevelObject *)0x0);
    app = this->app;
    app->hud = new Hud(app->screens);
    this->app->screens->open((int32 *)this->app->hud);
  }
  names = (char **)operator new[](0x34);
  this->app->context->stringReplace(STRING_SORA_JUMP_DOT_QCP, &names[0]);
  this->app->context->stringReplace(STRING_SORA_HIT_DOT_QCP, &names[1]);
  this->app->context->stringReplace(STRING_ENEMY_HIT_DOT_QCP, &names[2]);
  this->app->context->stringReplace(STRING_SORA_SWIPE_DOT_QCP, &names[3]);
  this->app->context->stringReplace(STRING_BAD_DOT_MID, &names[4]);
  this->app->context->stringReplace(STRING_GOOD_DOT_MID, &names[5]);
  this->app->context->stringReplace(STRING_KEYBLADE_DOT_MID, &names[6]);
  this->app->context->stringReplace(STRING_EXPLODE_DOT_QCP, &names[7]);
  this->app->context->stringReplace(STRING_WATER_DOT_QCP, &names[8]);
  this->app->context->stringReplace(STRING_THUD_DOT_QCP, &names[9]);
  this->app->context->stringReplace(STRING_TRANSITION_DOT_QCP, &names[10]);
  this->app->context->stringReplace(STRING_MAGIC_ALERT_DOT_MID, &names[11]);
  this->app->context->stringReplace(STRING_MAGIC_CAST_DOT_QCP, &names[12]);
  this->app->effects = new SoundSet(names, 13, 1);
  this->app->effects->setVolume(this->app->progress->soundVolume);
  for (i = 0; i < 13; i++)
    operator delete[](names[i]);
  operator delete[](names);
  *error = status;
}

/* ==== 0x0010C2C4  (file offset 0x0C2C4)  game_destroy ================================================ */
/* GUESS: name. The game's destructor (app_load_level, kh_OnAppStop and the timer tick's return to the
   title): destroys the app's effects and level sounds (sound_set_destroy; both cleared), the running timed
   scripts (script_sequence_destroy), empties the level (game_clear), releases the fade plane, destroys the
   character and the camera, takes generalScripts and characterGroup out of the root scene
   (app_context_remove_object, with their animations), releases the root and the app's World (pObj6c,
   cleared) and frees the game when `freeIt` is set (the binary's tail jump to helper_free at 0x0010c3f0).
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of
   its round, the same. */
Game::~Game()
{
  int32 i;

  if (app->effects != (SoundSet *)0x0) {
    delete app->effects;
    app->effects = (SoundSet *)0x0;
  }
  if (app->levelSounds != (SoundSet *)0x0) {
    delete app->levelSounds;
    app->levelSounds = (SoundSet *)0x0;
  }
  for (i = 0; i < 5; i++) {
    if (sequences[i] != (ScriptSequence *)0x0)
      delete sequences[i];
  }
  clear();
  if (fadePlane != (ISwerveObject *)0x0)
    fadePlane->Release();
  if (character != (Character *)0x0)
    delete character;
  if (camera != (Camera *)0x0)
    delete camera;
  if (generalScripts != (ISwerveObject *)0x0)
    app->context->removeObject(generalScripts, root, 1);
  if (characterGroup != (ISwerveObject *)0x0)
    app->context->removeObject(characterGroup, root, 1);
  if (root != (ISwerveObject *)0x0)
    root->Release();
  if (app->pObj6c != (ISwerveObject *)0x0) {
    app->pObj6c->Release();
    app->pObj6c = (ISwerveObject *)0x0;
  }
}

/* ==== 0x0010ED54  (file offset 0x0ED54)  game_start_sequence ========================================= */
/* GUESS: name. Starts a node's timed script: the text of the node's user parameter `id`
   (user_parameter_get_text_2) becomes a script sequence (script_sequence_create) in the game's first free
   one of its five sequences; with all five busy the text is dropped. The text is freed. Nothing for no
   node or no such parameter. Used by the script's playSequence and by the character's death
   (character_die, the death camera, 0x21BF9442 / 0x0493FC17). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
void Game::startSequence(ISwerveObject *node, int32 id)
{
  char *text;
  int32 i;

  if (node == (ISwerveObject *)0x0)
    return;
  text = (char *)0x0;
  app->context->userParameterGetText2(node, id, &text);
  if (text == (char *)0x0)
    return;
  for (i = 0; i < 5; i++)
    if (sequences[i] == (ScriptSequence *)0x0) {
      sequences[i] = new ScriptSequence(text);
      break;
    }
  if (text != (char *)0x0)
    (*g_pHelperFuncs->free)(text);
}

/* ==== 0x0011295C  (file offset 0x1295C)  game_fade =================================================== */
/* GUESS: names. Starts a fade (the script's fade command): the fade plane's alpha factor goes from `from`
   to `to` (floats) over `time` ms, a step of (to - from) / time per ms (game_update_objects moves it on).
   The material of the root's mesh with user id 0x2BAC0EE7 (its appearance 0) takes `color` as its emissive
   colour (JSR-184 1.1, Material.setColor, EMISSIVE 0x1000; swvMaterial_SetColor 0x01033b4c), and the fade
   plane (Game.fadePlane) is drawn (JSR-184 1.1, Node.setRenderingEnable) at alpha `from`
   (Node.setAlphaFactor). The mesh, appearance and material found are released again. Returns r0 as kh.mod
   leaves it (its pop takes r0 back from the stack): the game. Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases, the same. */
int32 Game::fade(float from, float to, uint32 color, int32 time)
{
  ISwerveObject *mesh;
  ISwerveObject *appearance;
  ISwerveObject *material;
  float change;

  fadeAlpha = from;
  fadeTarget = to;
  fadeTime = time;
  change = (to - from);
  fadeStep = (change / (float)time);
  mesh = (ISwerveObject *)0x0;
  ((ISwerveObject3D *)root)->Find(0x2BAC0EE7, &mesh);
  if (mesh != (ISwerveObject *)0x0) {
    appearance = (ISwerveObject *)0x0;
    ((ISwerveMesh *)mesh)->GetAppearance(0, &appearance);
    if (appearance != (ISwerveObject *)0x0) {
      material = (ISwerveObject *)0x0;
      ((ISwerveAppearance *)appearance)->GetMaterial(&material);
      if (material != (ISwerveObject *)0x0) {
        ((ISwerveMaterial *)material)->SetColor(0x1000, color);
        material->Release();
      }
      appearance->Release();
    }
    mesh->Release();
  }
  if (fadePlane != (ISwerveObject *)0x0) {
    ((ISwerveNode *)fadePlane)->SetRenderingEnable(1);
    ((ISwerveNode *)fadePlane)->SetAlphaFactor(from);
  }
  return (int32)this;
}

/* ==== 0x00112CDC  (file offset 0x12CDC)  game_collect_collision_shapes =============================== */
/* GUESS: name. Collects the collision shapes of a level object's scene `node` into `shapes`
   (game_add_collision_shapes from depth 0) and returns how many there are. Called by level_object_setup
   with LevelObject.sceneShapes. Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases with the others of its round, the same. */
int32 Game::collectCollisionShapes(ISwerveObject *node, CollisionShape **shapes)
{
  int32 count;

  count = 0;
  addCollisionShapes(node, shapes, &count, 0);
  return count;
}

/* ==== 0x00112CFC  (file offset 0x12CFC)  game_find_free_object_slot ================================== */
/* GUESS: name. The first free one of the game's 120 level object slots, or -1 when all are in use. Called
   by game_create_objects. Verified against the binary under emulation (unicorn, callees stubbed): 1,443
   cases, the same. */
int32 Game::findFreeObjectSlot()
{
  int32 i;

  for (i = 0; i < 120; i++)
    if (objects[i] == (LevelObject *)0x0)
      return i;
  return -1;
}

/* ==== 0x00112DBC  (file offset 0x12DBC)  game_find_object ============================================ */
/* GUESS: name. The level object with the name hash `nameId`: the player's character (0x10C617E4) and the
   camera (0x2E6723BD), which are not in the object table, else the first of the game's 120 objects with
   that name; 0 when there is none. Verified against the binary under emulation (unicorn, callees stubbed):
   6,000 cases, the same. */
LevelObject *Game::findObject(uint32 nameId)
{
  int32 i;

  if (nameId == 0x10C617E4)   /* the player */
    return (LevelObject *)character;
  if (nameId == 0x2E6723BD)   /* the camera */
    return (LevelObject *)camera;
  for (i = 0; i < 120; i++)
    if (objects[i] != (LevelObject *)0x0 && objects[i]->nameId == nameId)
      return objects[i];
  return (LevelObject *)0x0;
}

/* ==== 0x00113474  (file offset 0x13474)  game_extend_bounds ========================================== */
/* GUESS: name. Grows the box `minimum` - `maximum` by `node`'s children (game_extend_bounds_by_children):
   collision_shape_setup with "use verts" (the entity's own box) and character_set_state. Verified against
   the binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the
   same. */
void Game::extendBounds(ISwerveObject *node, float *minimum, float *maximum, int32 useVertices)
{
  extendBoundsByChildren(node, minimum, maximum, useVertices);
}

/* ==== 0x00114240  (file offset 0x14240)  game_get_surface_height ===================================== */
/* GUESS: names. The height of the ground (`direction` -1.0) or the ceiling (+1.0) at (x, y) from height z:
   with `useTerrainLevel` and a script terrain level set (Game.terrainLevelSet), that level. Otherwise a
   ray is cast (JSR-184 1.1, Group.pick, scope 1, into a new RayIntersection, ISwerve class 0x15: swv
   ISwerve_CreateObject 0x0102479c) from (x, y, z) along (0, 0, direction) through the game's root, and a
   hit gives z + direction * its distance (JSR-184 1.1, RayIntersection.getDistance: in lengths of the
   direction, so world units); without one, direction * 999999.0 (WORD_HEXADECIMAL_497423F0). With
   `withObjects`, the 120 level objects (those with field_38 set) may then give a nearer surface between
   that height and z (level_object_get_surface with `radius`: a shape's top for the ground, its bottom for
   the ceiling). *found tells whether anything was found. The compares leave their result in the flags
   (`blo` / `bhs` / `bls` at 0x001143b8 - 0x00114400), written after the comma. Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases, the same.
   FIXED (GAME_BUGS.md, "A script's terrain level is returned without saying it was found"): *found is set
   with the terrain level. Differs from the binary since. */
float Game::getSurfaceHeight(float x, float y, float z, float direction, int32 *found, int32 useTerrainLevel, float radius, int32 withObjects)
{
  ISwerveObject *ray;
  float origin[3];
  float along[3];
  float distance;
  uint8 hit[4];   /* the pick's result (JSR-184 1.1, Group.pick: a Mesh was hit); its first byte is read */
  float bottom;
  float top;
  float height;
  LevelObject *object;
  int32 i;

  if (useTerrainLevel != 0 && terrainLevelSet != 0) {
    *found = 1;
    return terrainLevel;
  }
  height = (direction * 999999.0f);
  *found = 0;
  if (app->pSwerve->CreateObject(SWV_RAYINTERSECTION, (void **)&ray)
      == 0) {
    origin[0] = x;
    origin[1] = y;
    origin[2] = z;
    along[0] = 0;
    along[1] = 0;
    along[2] = direction;
    ((ISwerveGroup *)root)->Pick(1, origin, along, ray, hit);
    if (hit[0] != 0) {
      ((ISwerveRayIntersection *)ray)->GetDistance(&distance);
      *found = 1;
      height = ((direction * distance) + z);
    }
    ray->Release();
  }
  if (withObjects == 0)
    return height;
  for (i = 0; i < 120; i++) {
    object = objects[i];
    if (object == (LevelObject *)0x0 || object->field_38 == 0 ||
        object->getSurface(x, y, &bottom, &top, radius) == 0)
      continue;
    if ((direction < 0)) {
      if (((top > height)) &&
          ((top < z))) {
        height = top;
        *found = 1;
      }
    }
    else if (((bottom < height)) &&
             ((bottom > z))) {
      height = bottom;
      *found = 1;
    }
  }
  return height;
}

/* ==== 0x001150D0  (file offset 0x150D0)  game_setup ================================================== */
/* GUESS: name. Sets up the game after its scene is loaded (`error` is KHApp.nErr): the player's character
   (character_setup) and the camera (camera_setup), keeps the camera's Swerve Camera (Camera.field_1c8) in
   field_1f4 and, without an error, sets up the level objects (game_setup_objects; the binary's tail jump
   at 0x00115110). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with
   the others of its round, the same. */
void Game::setup(int32 *error)
{
  character->setup(error);
  camera->setup(error);
  field_1f4 = camera->field_1c8;
  if (*error == 0)
    setupObjects(error);
}

/* ==== 0x00119A28  (file offset 0x19A28)  game_setup_objects ========================================== */
/* GUESS: name. Sets up the game's level objects (objects[0] - [119]) whose field_30 is 0, by their kind: 0
   level_object_setup, 1 motion_entity_setup, 4 combat_region_setup, 5 boss_combat_region_setup (2 and 3,
   the character and the camera, are set up by game_setup); it stops at the first error (*error). Called by
   game_setup, the script (after a scene is added) and level_object_load_clipart. Verified against the
   binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same.
   */
void Game::setupObjects(int32 *error)
{
  int32 i;
  LevelObject *object;

  for (i = 0; i < 0x78; i++) {
    object = objects[i];
    if (object != (LevelObject *)0x0 && object->field_30 == 0) {
      if (object->kind == 0)
        object->setup(error);
      else if (object->kind == 1)
        ((MotionEntity *)object)->setup(error);
      else if (object->kind == 4)
        ((CombatRegion *)object)->setup((int32)error);
      else if (object->kind == 5)
        ((BossCombatRegion *)object)->setup(error);
    }
    if (*error != 0)
      return;
  }
}

/* ==== 0x00119C60  (file offset 0x19C60)  game_find_blocking_shape ==================================== */
/* GUESS: name. What the player character would bump into standing at (x, y, z) (floats, their bits): for
   each of the game's 120 objects that has field_48 and field_38 set (GUESS: active and solid), the first
   of its scene shapes that does not allow the character there, with the character's radius and height
   (level_object_find_blocking_shape); 0 when nothing blocks. Ghidra's high word was r1 reloaded. The
   character's movement character_block_move tries its steps with it. Verified against the binary under
   emulation (unicorn, callees stubbed): 578 cases, the same. */
CollisionShape *Game::findBlockingShape(float x, float y, float z)
{
  LevelObject *object;
  CollisionShape *shape;
  float height;
  int32 i;

  for (i = 0; i < 0x78; i++) {
    object = objects[i];
    if (object == (LevelObject *)0x0 || object->field_48 == 0 || object->field_38 == 0)
      continue;
    height = ((LevelObject *)character)->getHeight();
    shape = object->findBlockingShape(x, y, z, ((LevelObject *)character)->radius, height);
    if (shape != (CollisionShape *)0x0)
      return shape;
  }
  return (CollisionShape *)0x0;
}

/* ==== 0x0011A3EC  (file offset 0x1A3EC)  game_on_key ================================================= */
/* GUESS: names. A key pressed during the game (kh_HandleEvent, when no screen took it and the app is not
   in its status message state): AVK_SOFT1 or AVK_SOFT2 shows the pause message (0x3C5A569E,
   app_context_run_object_script) and sets the app's state to 5; the Action key (Progress.controls[4]) or
   AVK_SELECT runs the action object's script 3 (level_object_run_script; the binary's tail jump at
   0x0011a45c), when there is one; otherwise the character (character_on_key) and then the camera
   (camera_on_key, tail jump 0x0011a490) are handed the key, each while its field_3c is set. kh.mod also
   leaves the key's dwParam in r2 for both; neither reads it. Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
void Game::onKey(int32 key, uint32 dwParam)
{
  if (key == AVK_SOFT1 || key == AVK_SOFT2) {
    app->context->runObjectScript(0x21BF9442, 0x3C5A569E);
    app->field_cc = 5;
    return;
  }
  if ((app->progress->controls[4] == key || key == AVK_SELECT) &&
      actionObject != (LevelObject *)0x0) {
    actionObject->runScript(3);
    return;
  }
  if (((LevelObject *)character)->field_3c != 0)
    character->onKey(key);
  if (((LevelObject *)camera)->field_3c != 0)
    camera->onKey(key);
}

/* ==== 0x0011DF14  (file offset 0x1DF14)  game_clear ================================================== */
/* GUESS: name. Empties the game's level (game_destroy, and the script's loadScene before it replaces the
   level's scene): no action object (actionObject), each level object destroyed by its kind (0
   level_object_destroy, 1 motion_entity_destroy, 4 combat_region_destroy, 5 boss_combat_region_destroy; 2
   and 3, the character and the camera, are kept) and its slot cleared, the level's scene (field_04) taken
   out of the root (app_context_remove_object, with its animations) and cleared, the character and the
   camera reset (character_reset, motion_entity_reset) and the progress's collectables' name freed and
   cleared. Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the
   others of its round, the same. */
void Game::clear()
{
  int32 i;
  LevelObject *object;

  actionObject = (LevelObject *)0x0;
  for (i = 0; i < 0x78; i++) {
    object = objects[i];
    if (object != (LevelObject *)0x0) {
      if (object->kind == 0)
        delete object;
      else if (object->kind == 1)
        delete ((MotionEntity *)object);
      else if (object->kind == 4)
        delete ((CombatRegion *)object);
      else if (object->kind == 5)
        delete ((BossCombatRegion *)object);
      objects[i] = (LevelObject *)0x0;
    }
  }
  if (field_04 != (ISwerveObject *)0x0) {
    app->context->removeObject(field_04, root, 1);
    field_04 = (ISwerveObject *)0x0;
  }
  if (character != (Character *)0x0)
    character->reset();
  if (camera != (Camera *)0x0)
    ((MotionEntity *)camera)->reset();
  if (app->progress != (Progress *)0x0 && app->progress->collectablesText != (AECHAR *)0x0) {
    (*g_pHelperFuncs->free)(app->progress->collectablesText);
    app->progress->collectablesText = (AECHAR *)0x0;
  }
}

/* ==== 0x0011F8AC  (file offset 0x1F8AC)  game_activate_camera ======================================== */
/* GUESS: name. The script's setMovingCamera: the camera's Swerve camera (Camera.field_1c8) becomes the
   World's active one (KHApp.pObj6c, slot +0xc8, JSR-184 1.1, World.setActiveCamera), then the screen is
   bound again (app_context_bind_screen; the binary's tail jump at 0x0011f8dc). Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
void Game::activateCamera()
{
  ISwerveObject *world = app->pObj6c;

  ((ISwerveWorld *)world)->SetActiveCamera((void *)camera->field_1c8);
  app->context->bindScreen();
}

/* ==== 0x0011FFC0  (file offset 0x1FFC0)  game_set_static_camera ====================================== */
/* GUESS: name. The script's setStaticCamera: the object with user id `userId` in the game's scene
   (Game.root; JSR-184 1.1, Object3D.find), when there is one, becomes the World's active camera
   (KHApp.pObj6c, slot +0xc8, JSR-184 1.1, World.setActiveCamera) and is released; then the screen is bound
   again (app_context_bind_screen). The moving camera's counterpart is game_activate_camera. Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round,
   the same. */
void Game::setStaticCamera(int32 userId)
{
  ISwerveObject *camera = (ISwerveObject *)0x0;
  ISwerveObject *world;

  ((ISwerveObject3D *)root)->Find(userId, &camera);
  if (camera != (ISwerveObject *)0x0) {
    world = app->pObj6c;
    ((ISwerveWorld *)world)->SetActiveCamera(camera);
    camera->Release();
  }
  app->context->bindScreen();
}

/* ==== 0x0012070C  (file offset 0x2070C)  game_destroy_children ======================================= */
/* GUESS: names. Destroys the game's level objects whose parent is `parent`, each one's own children first
   (itself, recursively): the first of the player character's references to it (its combat region, boss
   combat region, carried object, mirror object, else any of its targets) is cleared, and when it is the
   action object, the HUD's action text (slot 2) scrolls out (or is removed) and the action object is
   cleared; then it is destroyed by its kind (level_object_destroy, motion_entity_destroy,
   combat_region_destroy, boss_combat_region_destroy; a character or a camera is only dropped) and its slot
   cleared. Used when an object's clipart is unloaded (level_object_unload_clipart). Verified against the
   binary under emulation (unicorn, callees stubbed): 5,000 cases, the same. */
void Game::destroyChildren(LevelObject *parent)
{
  Character *player;
  Hud *hud;
  LevelObject *object;
  int32 i;
  int32 j;

  if (parent == (LevelObject *)0x0)
    return;
  for (i = 0; i < 120; i++) {
    if (objects[i] == (LevelObject *)0x0 || objects[i]->parent != parent)
      continue;
    destroyChildren(objects[i]);
    player = character;
    if (player != (Character *)0x0) {
      if (objects[i] == (LevelObject *)player->combatRegion)
        player->combatRegion = (CombatRegion *)0x0;
      else if (objects[i] == (LevelObject *)player->bossCombatRegion)
        player->bossCombatRegion = (BossCombatRegion *)0x0;
      else if (objects[i] == player->carried)
        player->carried = (LevelObject *)0x0;
      else if (objects[i] == player->mirrorObject)
        player->mirrorObject = (LevelObject *)0x0;
      else {
        for (j = 0; j < 3; j++) {
          if (character->targets[j] == (int32)objects[i])
            character->targets[j] = 0;
        }
      }
    }
    if (objects[i] == actionObject) {
      hud = app->hud;
      if (hud != (Hud *)0x0 && hud->texts[2] != (TextBox *)0x0) {
        if (hud->scrolling[2] != 0) {   /* scrolling in: send it out */
          hud->scrolling[2] = 0;
          app->hud->leaving[2] = 1;
        }
        else
          hud->removeText(2);
      }
      actionObject = (LevelObject *)0x0;
    }
    object = objects[i];
    switch (object->kind) {
    case 0:
      delete object;
      break;
    case 1:
      delete ((MotionEntity *)object);
      break;
    case 4:
      delete ((CombatRegion *)object);
      break;
    case 5:
      delete ((BossCombatRegion *)object);
      break;
    }
    objects[i] = (LevelObject *)0x0;
  }
}

/* ==== 0x00120BE8  (file offset 0x20BE8)  game_extend_bounds_by_children ============================== */
/* GUESS: names. Grows the box `minimum` - `maximum` (floats, their bits) by `group`'s children, unless
   `group` has the "DeadEnd" tag (node_has_tag): a child that is a Group (QueryInterface SWV_GROUP) adds
   its world position (node_get_world_position) and then, recursively, its own children; with `useVertices`
   a child that is a Mesh (SWV_MESH) adds its vertices instead: their positions (VertexBuffer.getPositions,
   JSR-184 1.1, VertexBuffer.getPositions, with its scale and bias) are copied into a buffer through a new
   Transform (ISwerve::CreateObject SWV_TRANSFORM; JSR-184 1.1, Transform.transform with W), the Transform
   becomes the mesh's to the game's scene (JSR-184 1.1, Node.getTransformTo; its result not read), and each
   vertex, scaled and biased with w 1.0, is transformed (Transform.transformVector) and added. Called
   through game_extend_bounds. Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases with the others of its round, the same. */
void Game::extendBoundsByChildren(ISwerveObject *group, float *minimum, float *maximum, int32 useVertices)
{
  int32 count;
  int32 i;
  int32 j;
  int32 k;
  int32 vertexCount;
  int32 result;
  ISwerveObject *child;
  ISwerveObject *childGroup;
  ISwerveObject *mesh;
  ISwerveObject *vertexBuffer;
  ISwerveObject *positions;
  ISwerveObject *transform;
  float position[3];
  float scaleBias[4];
  float vector[4];
  float *points;

  if (app->context->nodeHasTag(group, STRING_DEADEND) != 0)
    return;
  count = 0;
  ((ISwerveGroup *)group)->GetChildCount(&count);
  for (i = 0; i < count; i++) {
    ((ISwerveGroup *)group)->GetChild(i, &child);
    if (child->QueryInterface(SWV_GROUP, (void **)&childGroup) == 0) {
      app->context->nodeGetWorldPosition(position, childGroup);
      for (k = 0; k < 3; k++) {
        if (((position[k] < minimum[k])))
          minimum[k] = position[k];
        if (((position[k] > maximum[k])))
          maximum[k] = position[k];
      }
      extendBoundsByChildren(childGroup, minimum, maximum, useVertices);
      childGroup->Release();
    }
    else if (useVertices != 0 && child->QueryInterface(SWV_MESH, (void **)&mesh) == 0) {
      ((ISwerveMesh *)mesh)->GetVertexBuffer(&vertexBuffer);
      ((ISwerveVertexBuffer *)vertexBuffer)->GetVertexCount(&vertexCount);
      ((ISwerveVertexBuffer *)vertexBuffer)->GetPositions(4, scaleBias, &positions);
      if (app->pSwerve->CreateObject(SWV_TRANSFORM, (void **)&transform) ==
          0) {
        points = (float *)operator new[](vertexCount << 4);
        ((ISwerveTransform *)transform)->TransformArray(positions, vertexCount << 2, points, 1);
        ((ISwerveNode *)mesh)->GetTransformTo(root, transform, &result);
        for (j = 0; j < vertexCount; j++) {
          vector[0] = ((points[j * 4] * scaleBias[0]) + scaleBias[1]);
          vector[1] = ((points[j * 4 + 1] * scaleBias[0]) + scaleBias[2]);
          vector[2] = ((points[j * 4 + 2] * scaleBias[0]) + scaleBias[3]);
          vector[3] = 1.0f;   /* 1.0f */
          ((ISwerveTransform *)transform)->TransformVector(4, vector);
          for (k = 0; k < 3; k++) {
            if (((vector[k] < minimum[k])))
              minimum[k] = vector[k];
            if (((vector[k] > maximum[k])))
              maximum[k] = vector[k];
          }
        }
        operator delete[](points);
        transform->Release();
      }
      positions->Release();
      vertexBuffer->Release();
      mesh->Release();
    }
    child->Release();
  }
}

/* ==== 0x00120F8C  (file offset 0x20F8C)  game_add_collision_shapes =================================== */
/* GUESS: names. Adds the collision shapes of `node`'s scene to `shapes` (from *count on, counting them): a
   node with the user parameter 0x019E5BAF (its text, user_parameter_get_text_2) gets a new shape
   (collision_shape_create, collision_shape_setup with that text; the text is freed). Unless it has the
   "DeadEnd" tag (node_has_tag), its children are walked too (the node is a Group: JSR-184 1.1,
   Group.getChildCount / getChild), a child Group at `depth` + 1. Below the top (`depth` above 0) a node
   with a name (the user parameter 0x009660B3, a level object of its own) is skipped. Called by
   game_collect_collision_shapes; nothing bounds the count (LevelObject.sceneShapes has 20 slots). Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round,
   the same. */
void Game::addCollisionShapes(ISwerveObject *node, CollisionShape **shapes, int32 *count, int32 depth)
{
  int32 length;
  char *text;
  CollisionShape *shape;
  int32 children;
  int32 i;
  ISwerveObject *child;
  ISwerveObject *group;

  if (0 < depth) {
    length = 0;
    ((ISwerveObject3D *)node)->GetUserParameter(0x009660B3, 0, (void *)0x0, &length);
    if (0 < length)
      return;
  }
  text = (char *)0x0;
  app->context->userParameterGetText2(node, 0x019E5BAF, &text);
  if (text != (char *)0x0) {
    shape = new CollisionShape();
    shapes[*count] = shape;
    shape->setup(node, text);
    *count = *count + 1;
    (*g_pHelperFuncs->free)(text);
  }
  if (app->context->nodeHasTag(node, STRING_DEADEND) != 0)
    return;
  children = 0;
  ((ISwerveGroup *)node)->GetChildCount(&children);
  for (i = 0; i < children; i++) {
    ((ISwerveGroup *)node)->GetChild(i, &child);
    if (child->QueryInterface(SWV_GROUP, (void **)&group) == 0) {
      addCollisionShapes(group, shapes, count, depth + 1);
      group->Release();
    }
    child->Release();
  }
}

/* ==== 0x00121134  (file offset 0x21134)  game_create_objects ========================================= */
/* GUESS: name. Creates the level objects of a scene, from `node` down. A node with a name (its user
   parameter 0x009660B3, read by user_parameter_get_text_2) gets a level object in a free slot, of the
   class its tags name (node_has_tag): "MotionEntity", "CombatRegion", "BossCombatRegion", else a plain
   one. Its parent is `parent`, or 0 with the "NoParent" tag. Unless the node has the "DeadEnd" tag, its
   children are walked too (the node is a Group: JSR-184 1.1, Group.getChildCount / getChild), with the new
   object, if any, as their parent: a child Group directly, a child SkinnedMesh through its skeleton
   (JSR-184 1.1, SkinnedMesh.getSkeleton). Called by game_create (the game's root scene),
   script_command_run (after a scene is loaded, app_context_add_object) and level_object_load_clipart (a
   level object's own scene, with that object as the parent). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
void Game::createObjects(ISwerveObject *node, LevelObject *parent)
{
  char *name = (char *)0x0;
  int32 slot = -1;
  int32 count = 0;
  int32 i;
  ISwerveObject *child;
  ISwerveObject *group;
  ISwerveObject *skinnedMesh;
  ISwerveObject *skeleton;

  app->context->userParameterGetText2((ISwerveObject *)node, 0x009660B3, (char **)&name);
  if (name != (char *)0x0) {
    slot = findFreeObjectSlot();
    if (slot != -1) {
      if (app->context->nodeHasTag(node, STRING_MOTIONENTITY) != 0)
        objects[slot] = (LevelObject *)new MotionEntity(node, name);
      else if (app->context->nodeHasTag(node, STRING_COMBATREGION) != 0)
        objects[slot] = (LevelObject *)new CombatRegion(node, name);
      else if (app->context->nodeHasTag(node, STRING_BOSSCOMBATREGION) != 0)
        objects[slot] = (LevelObject *)new BossCombatRegion(node, name);
      else
        objects[slot] = new LevelObject(node, name);
      objects[slot]->parent =
           app->context->nodeHasTag(node, STRING_NOPARENT) != 0 ?
           (LevelObject *)0x0 : parent;
    }
    (*g_pHelperFuncs->free)(name);
  }
  if (app->context->nodeHasTag(node, STRING_DEADEND) != 0)
    return;
  if (slot != -1)
    parent = objects[slot];
  ((ISwerveGroup *)node)->GetChildCount(&count);
  for (i = 0; i < count; i++) {
    child = (ISwerveObject *)0x0;
    if (((ISwerveGroup *)node)->GetChild(i, &child) != 0)
      continue;
    group = skinnedMesh = skeleton = (ISwerveObject *)0x0;
    if (child->QueryInterface(SWV_GROUP, (void **)&group) == 0) {
      createObjects(group, parent);
      group->Release();
    }
    else if (child->QueryInterface(SWV_SKINNEDMESH, (void **)&skinnedMesh) == 0) {
      ((ISwerveSkinnedMesh *)skinnedMesh)->GetSkeleton(&skeleton);
      createObjects(skeleton, parent);
      skeleton->Release();
      skinnedMesh->Release();
    }
    child->Release();
  }
}

/* ==== 0x0012171C  (file offset 0x2171C)  game_update_carried_player ================================== */
/* GUESS: name. A routine Ghidra has no function for (it is only reached by app_update's tail jump at
   0x0010eb68, so Ghidra pasted its code there): written from its disassembly (0x0012171c - 0x0012177c).
   While the player's character rides on an object (field_12c, MotionEntity's carrier) the game updates
   that object (level_object_update), then the character (character_update) and the camera (camera_update,
   the binary's tail jump at 0x00121778) when their field_3c is set; now and elapsed are app_update's +0x84
   and +0x88 (KHApp.gameTime and the frame's elapsed time). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
void Game::updateCarriedPlayer(int32 now, int32 elapsed)
{
  if (character->field_12c == 0)
    return;
  ((LevelObject *)character->field_12c)->update(now, elapsed);
  if (((LevelObject *)character)->field_3c != 0)
    character->update(now, elapsed);
  if (((LevelObject *)camera)->field_3c != 0)
    camera->update(now, elapsed);
}

/* ==== 0x00122450  (file offset 0x22450)  game_update_objects ========================================= */
/* GUESS: name. The game's update (app_update, with a game): unless field_20c is set, its 5 script
   sequences run (script_sequence_update; each that ends is destroyed); then each of its 120 objects that
   is active (field_3c) and not the one the player rides on (field_12c): its update by kind (0
   level_object_update, 1 motion_entity_update, 4 combat_region_update, 5 boss_combat_region_update) and,
   with hasTriggerScripts, its trigger for the player (level_object_update_trigger, with the character's
   position, radius, height and heading). Unless riding, the active character and camera are updated
   (character_update, camera_update). While fadeAlpha is above 0 the fade plane follows the World's active
   camera (GetActiveCamera; node_get_world_position; SetTranslation; Release). A fade under way (fadeTime)
   moves fadeAlpha by elapsed * fadeStep; at its end fadeAlpha is fadeTarget, and a target of 0 stops
   drawing the plane (SetRenderingEnable 0); the plane gets the alpha (SetAlphaFactor, the binary's tail
   jump at 0x001226d4). Verified against the binary under emulation (unicorn, callees stubbed): 3,000
   cases, the same. */
void Game::updateObjects(int32 now, int32 elapsed)
{
  LevelObject *object;
  ISwerveObject *camera;
  float height;
  double alpha;
  float position[3];
  float cameraPosition[3];
  int32 i;

  if (field_20c == 0) {
    for (i = 0; i < 5; i++) {
      if (sequences[i] != (ScriptSequence *)0x0 &&
          sequences[i]->update(now, elapsed) != 0) {
        if (sequences[i] != (ScriptSequence *)0x0)
          delete sequences[i];
        sequences[i] = (ScriptSequence *)0x0;
      }
    }
  }
  for (i = 0; i < 0x78; i++) {
    object = objects[i];
    if (object != (LevelObject *)0x0 && object->field_3c != 0 &&
        (LevelObject *)character->field_12c != object) {
      if (object->kind == 0)
        object->update(now, elapsed);
      else if (object->kind == 1)
        ((MotionEntity *)object)->update(now, elapsed);
      else if (object->kind == 4)
        ((CombatRegion *)object)->update(now, elapsed);
      else if (object->kind == 5)
        ((BossCombatRegion *)object)->update(now, elapsed);
      if (objects[i]->hasTriggerScripts != 0) {
        height = ((LevelObject *)character)->getHeight();
        ((LevelObject *)character)->getPosition(position);
        objects[i]->updateTrigger(position[0], position[1], position[2], ((LevelObject *)character)->radius, height, ((MotionEntity *)character)->heading);
      }
    }
  }
  if (character->field_12c == 0) {
    if (((LevelObject *)character)->field_3c != 0)
      character->update(now, elapsed);
    if (((LevelObject *)this->camera)->field_3c != 0)
      this->camera->update(now, elapsed);
  }
  alpha = (double)fadeAlpha;
  if (((ZERO_DOUBLE < alpha)) &&
      fadePlane != (ISwerveObject *)0x0) {
    camera = (ISwerveObject *)0x0;
    ((ISwerveWorld *)app->pObj6c)->GetActiveCamera(&camera);
    if (camera != (ISwerveObject *)0x0) {
      app->context->nodeGetWorldPosition(cameraPosition, camera);
      ((ISwerveTransformable *)fadePlane)->SetTranslation(cameraPosition);
      camera->Release();
    }
  }
  if (fadeTime > 0) {
    fadeTime = fadeTime - elapsed;
    fadeAlpha = (((float)elapsed * fadeStep) + fadeAlpha);
    if (fadeTime <= 0) {
      fadeTime = 0;
      fadeAlpha = fadeTarget;
      if (((fadeTarget == 0)))
        ((ISwerveNode *)fadePlane)->SetRenderingEnable(0);
    }
    if (fadePlane != (ISwerveObject *)0x0)
      ((ISwerveNode *)fadePlane)->SetAlphaFactor(fadeAlpha);
  }
}

