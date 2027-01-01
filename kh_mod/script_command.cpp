/* script_command.cpp - ScriptCommand */
#include "kh_mod.hpp"

/* ==== 0x0010AFC4  (file offset 0x0AFC4)  script_command_create ======================================= */
/* GUESS: names. A script command's constructor (0x50 bytes, allocated when `command` is 0; returns 0 when
   out of memory): type 0x4c, which no command name gives (a line script_command_parse does not know does
   nothing), and its arguments cleared. script_command_parse fills it from a line of a script. Verified
   against the binary under emulation (unicorn, callees stubbed): 876 cases, the same. */
ScriptCommand::ScriptCommand()   /* 0x50 bytes */
{
  type = 0x4c;
  object = (LevelObject *)0x0;
  target = (LevelObject *)0x0;
  value[0] = 0;
  value[1] = 0;
  number[0] = 0;
  number[1] = 0;
  flag[0] = 0;
  flag[1] = 0;
  text = (char *)0x0;
}

/* ==== 0x0010C620  (file offset 0x0C620)  script_command_destroy ====================================== */
/* GUESS: names. A script command's destructor: frees its text and the command itself when `freeIt` is set.
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
ScriptCommand::~ScriptCommand()
{
  if (text != (char *)0x0) {
                    /* helper[27] void free(void *p)  (AEEHelperFuncs +0x6c, via *(base-4)) */
    (*g_pHelperFuncs->free)(text);
    text = (char *)0x0;
  }
}

/* ==== 0x00110924  (file offset 0x10924)  script_command_run ========================================== */
/* GUESS: names. Runs a script command (made by script_command_parse), by its type. Returns 1, except for
   an If (0x10: the progress flags of its condition, "!" negating one, joined by "||" and "&&" from left to
   right) and an IfVar (0x50: two variables or numbers compared), which return whether it holds. The
   binary's cases share some calls (screen_set_soft_key at 0x00111948, sound_set_play at 0x00111df8,
   thunk_level_object_set_position at 0x001121cc, character_set_state at 0x00111f68 and helper_free at
   0x001116c8): each is made once, after the switch (or the inner one), from what the case left in the
   locals softKey ... words. The UI the commands drive (KHApp.hud, `hud`; its struct Hud has only the
   "loading" text so far) is mostly read through offsets. Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases, the same. */
int32 ScriptCommand::run()
{
  KHApp *app;
  Game *game;
  Character *player;
  Hud *hud;
  int32 context;
  int32 result = 1;
  int32 count;
  int32 half;
  int32 i;
  int32 negate;
  int32 value;
  float ground;
  int32 index;
  int32 found;
  int32 textId;
  int32 selectEvent = 0;
  int32 softKey = 0;
  SoundSet *sound = (SoundSet *)0x0;
  int32 soundId;
  int32 moveObject = 0;
  int32 state = 0;
  int32 *variable;
  int32 *source;
  int32 *destination;
  int32 *element;
  int32 sourceCount;
  int32 destinationCount;
  int32 left;
  int32 right;
  uint32 width;
  uint32 height;
  uint32 red;
  uint32 green;
  uint32 blue;
  uint8 shown[4];
  float position[3];
  char **words = (char **)0x0;
  char *name;
  AECHAR *wideText;
  LevelObject *object;

                    /* helper[48] void * GetAppInstance(void)  (AEEHelperFuncs +0xc0, via *(base-4)) */
  app = (KHApp *)(*g_pHelperFuncs->GetAppInstance)();
  game = (Game *)app->pGame;
  player = game->character;
  hud = app->hud;
  context = (int32)app->context;
                    /* helper[4] int strcmp(const char *a, const char *b), helper[27] void free(void *p)
                       (AEEHelperFuncs +0x10, +0x6c, via *(base-4)) */
  switch (type) {
  case 3:   /* addSoftkey: the HUD's soft key number[0], its label and the event (screen) it opens */
    if (app->texts == (TextTable *)0x0)
      break;
    if ((*g_pHelperFuncs->strcmp)(text, STRING_SAVE) == 0) {
      selectEvent = 2;
      textId = TEXT_SAVE;
    }
    else if ((*g_pHelperFuncs->strcmp)(text, STRING_SHOP) == 0) {
      selectEvent = 4;
      textId = TEXT_SHOP;
    }
    else if ((*g_pHelperFuncs->strcmp)(text, STRING_OPTIONS) == 0) {
      selectEvent = 3;
      textId = TEXT_OPTIONS_ENTRY;
    }
    else if ((*g_pHelperFuncs->strcmp)(text, STRING_MAIN_MENU) == 0) {
      selectEvent = 6;
      textId = TEXT_END;
    }
    else if ((*g_pHelperFuncs->strcmp)(text, STRING_RESTART_GAME) == 0) {
      selectEvent = 5;
      textId = TEXT_CONTINUE;
    }
    else if ((*g_pHelperFuncs->strcmp)(text, STRING_UNPAUSE) == 0) {
      selectEvent = 9;
      textId = TEXT_CONTINUE;
    }
    else
      break;
    softKey = 1;
    break;
  case 4:   /* addUIAction: shows the action's name; the action key then acts on the object */
    if (hud != 0 && app->texts != (TextTable *)0x0) {
      if ((*g_pHelperFuncs->strcmp)(text, STRING_ACTIVATE) == 0)
        textId = TEXT_ACTIVATE;
      else if ((*g_pHelperFuncs->strcmp)(text, STRING_ATTACK) == 0)
        textId = TEXT_ATTACK;
      else if ((*g_pHelperFuncs->strcmp)(text, STRING_DROP) == 0)
        textId = TEXT_THROW;
      else if ((*g_pHelperFuncs->strcmp)(text, STRING_GRAB) == 0)
        textId = TEXT_GRAB;
      else if ((*g_pHelperFuncs->strcmp)(text, STRING_LIFT_001273C4) == 0)
        textId = TEXT_LIFT;
      else if ((*g_pHelperFuncs->strcmp)(text, STRING_LOCK) == 0)
        textId = TEXT_LOCK;
      else if ((*g_pHelperFuncs->strcmp)(text, STRING_OPEN) == 0)
        textId = TEXT_OPEN;
      else if ((*g_pHelperFuncs->strcmp)(text, STRING_TALK) == 0)
        textId = TEXT_TALK;
      else if ((*g_pHelperFuncs->strcmp)(text, STRING_PLACE) == 0)
        textId = TEXT_PLACE;
      else
        textId = 0;
      if (textId != 0) {
        wideText = (AECHAR *)0x0;
        app->texts->getWideText(textId, &wideText);
        if (wideText != (AECHAR *)0x0) {
          hud->showScrollingText((AECHAR *)wideText, 2);
          (*g_pHelperFuncs->free)(wideText);
        }
      }
    }
    game->actionObject = this->object;
    break;
  case 5:   /* addUIInfo / addUIText: the object's text (its parameter `hash`), shown in a box */
    if (this->object == (LevelObject *)0x0)
      break;
    ((AppContext *)context)->userParameterGetText2((ISwerveObject *)this->object->node, hash, (char **)&text);
    if (text == (char *)0x0)
      break;
    ((AppContext *)context)->textExpandKeyNames(&text);
    wideText = (AECHAR *)0x0;
    ((AppContext *)context)->stringToWide(&text, &wideText);
    if (wideText != (AECHAR *)0x0) {
      value = flag[3] == 0;
      if (number[1] == -2)
        hud->showScrollingText((AECHAR *)wideText, value);
      else {
        height = (int32)this->value[1];
        width = (int32)this->value[0];
        hud->showText(wideText, number[0], number[1], number[2], number[3], width, height, value);
      }
      (*g_pHelperFuncs->free)(wideText);
      if (flag[1] != 0)
        game->field_20c = 1;
      else if (flag[2] != 0)
        app->field_cc = 5;
    }
    (*g_pHelperFuncs->free)(text);
    text = (char *)0x0;
    break;
  case 6:   /* adjustValue: adds to one of the player's values */
    if ((*g_pHelperFuncs->strcmp)(text, STRING_HEALTH) == 0)
      app->progress->addHealth(this->value[0]);
    else if ((*g_pHelperFuncs->strcmp)(text, STRING_MAGIC) == 0)
      app->progress->addMagicPoints(number[0]);
    else if ((*g_pHelperFuncs->strcmp)(text, STRING_MUNNY) == 0)
      app->progress->addMunny(number[0]);
    else if ((*g_pHelperFuncs->strcmp)(text, STRING_EXP) == 0)
      app->progress->addExperience(number[0]);
    else if ((*g_pHelperFuncs->strcmp)(text, STRING_POTION) == 0) {
      app->progress->field_5ac += number[0];
      if (app->progress->field_5ac <= 0)
        app->progress->field_5ac = 0;
    }
    else if ((*g_pHelperFuncs->strcmp)(text, STRING_HIPOTION) == 0) {
      app->progress->field_5b0 += number[0];
      if (app->progress->field_5b0 <= 0)
        app->progress->field_5b0 = 0;
    }
    else if ((*g_pHelperFuncs->strcmp)(text, STRING_ETHER) == 0) {
      app->progress->field_5b4 += number[0];
      if (app->progress->field_5b4 <= 0)
        app->progress->field_5b4 = 0;
    }
    else if ((*g_pHelperFuncs->strcmp)(text, STRING_ELIXIR) == 0) {
      app->progress->field_5b8 += number[0];
      if (app->progress->field_5b8 <= 0)
        app->progress->field_5b8 = 0;
    }
    else if ((*g_pHelperFuncs->strcmp)(text, STRING_FIRE) == 0)
      app->progress->spells[0] = number[0] != 0;
    else if ((*g_pHelperFuncs->strcmp)(text, STRING_BLIZZARD) == 0)
      app->progress->spells[1] = number[0] != 0;
    else if ((*g_pHelperFuncs->strcmp)(text, STRING_THUNDER) == 0)
      app->progress->spells[2] = number[0] != 0;
    break;
  case 0xe:   /* fade */
    ((Game *)game)->fade(this->value[0], this->value[1], (uint32)number[0], number[1]);
    break;
  case 0xf:   /* fireProjectile: from the object, at the target or at an offset from the object */
    if (this->object == (LevelObject *)0x0)
      break;
    if (flag[0] == 0) {
      this->object->getPosition(position);
      position[0] = (position[0] + vector[0]);
      position[1] = (position[1] + vector[1]);
      position[2] = (position[2] + vector[2]);
    }
    else if (target != (LevelObject *)0x0)
      target->getPosition(position);
    else   /* FIXED (GAME_BUGS.md, "fireProjectile at a missing target uses an unset position"): the binary
              fired all the same, at whatever the stack held (0x0011112c); here nothing is fired */
      break;
                    /* the binary also stores 0xff, 0xff, 0xff, 0, 0 and 0 after these arguments */
    ((MotionEntity *)this->object)->beginMoveTo(position[0], position[1], position[2], 0, 0, 0, 0, 0, number[0], FLOAT_MINUS_1, 0xff, 0xff, 0xff, 0, 0, (LevelObject *)0x0);
    break;
  case 0x10:   /* if */
    count = ((AppContext *)context)->stringSplit(text, (char *)DATA_AT_0012710C, (char **)0x0, 0);   /* " " */
    words = (char **)operator new[](count << 2);
    ((AppContext *)context)->stringSplit(text, (char *)DATA_AT_0012710C, words, count);
    negate = ((AppContext *)context)->stringRemovePrefix((const char *)DATA_AT_001276CC, words[0], words[0]);   /* "!" */
    result = app->progress->getStatus(words[0]) != 0;
    half = count / 2;
    if (negate != 0)
      result = 1 - result;
    for (i = 0; i < half; i++) {
      negate = ((AppContext *)context)->stringRemovePrefix((const char *)DATA_AT_001276CC, words[i * 2 + 2], words[i * 2 + 2]);
      value = app->progress->getStatus(words[i * 2 + 2]) != 0;
      if (negate != 0)
        value = 1 - value;
      if ((*g_pHelperFuncs->strcmp)(words[i * 2 + 1], STRING_BAR_BAR) == 0)
        result = result | value;
      if ((*g_pHelperFuncs->strcmp)(words[i * 2 + 1], STRING_AND_AND) == 0)
        result = result != 0 && value != 0;
    }
    for (i = 0; i < count; i++)
      operator delete[](words[i]);
    break;
  case 0x13:   /* link */
    if (this->object != (LevelObject *)0x0 && target != (LevelObject *)0x0)
      ((MotionEntity *)this->object)->field_12c = (int32)target;
    break;
  case 0x14:   /* loadClipart: loads the object's clipart once */
    if (this->object != (LevelObject *)0x0 && this->object->clipart == (char *)0x0) {
      ((AppContext *)context)->stringReplace(text, &this->object->clipart);
      this->object->loadClipart(flag[0], flag[1], flag[2], flag[3], &app->nErr);
    }
    break;
  case 0x15:   /* loadScene: replaces the level's second scene */
    if (text != (char *)0x0) {
      app->animations->releaseControllers();
      ((Game *)app->pGame)->clear();
      app->animations->dropMissing();
      object = (LevelObject *)((AppContext *)context)->addObject(text, game->root, 1, 0);
      game->field_04 = (ISwerveObject *)object;
      ((Game *)app->pGame)->createObjects((ISwerveObject *)object, (LevelObject *)0x0);
      ((Game *)app->pGame)->setupObjects((int32 *)&app->nErr);
    }
    break;
  case 0x16:   /* loadSounds: the level's sounds (KHApp.levelSounds) */
    if (app->levelSounds != (SoundSet *)0x0) {
      delete app->levelSounds;
      app->levelSounds = (SoundSet *)0x0;
    }
    if (text == (char *)0x0)
      break;
    count = ((AppContext *)context)->stringSplit(text, (char *)DATA_AT_0012710C, (char **)0x0, 0);
    words = (char **)operator new[](count << 2);
    ((AppContext *)context)->stringSplit(text, (char *)DATA_AT_0012710C, words, count);
    if (count > 0) {
      app->levelSounds = new SoundSet(words, count, 1);
      app->levelSounds->setVolume(app->progress->soundVolume);
    }
    for (i = 0; i < count; i++)
      operator delete[](words[i]);
    break;
  case 0x17:   /* matchPosition: puts the object where the target is (on the ground with TERRAIN) */
    if (this->object == (LevelObject *)0x0 || target == (LevelObject *)0x0)
      break;
    target->getPosition(position);
    object = this->object;
    if (object->nameId == 0x2E6723BD && ((Camera *)object)->target != (LevelObject *)0x0 &&
        ((Camera *)object)->target->nameId == 0x10C617E4) {
                    /* the camera following the player: it looks at the target's middle instead */
      position[2] = ((target->getHeight() * 0.5f) + position[2]);
      ((Camera *)object)->focus[0] = position[0];
      ((Camera *)object)->focus[1] = position[1];
      ((Camera *)object)->focus[2] = position[2];
      ((Camera *)this->object)->pitch = FLOAT_10;
      break;
    }
    if (flag[0] != 0) {
      ground = ((Game *)app->pGame)->getSurfaceHeight(position[0], position[1], FLOAT_1000, FLOAT_MINUS_1, (int32 *)&found, 1, 0, 1);
      if (found != 0)
        position[2] = ground;
    }
    moveObject = 1;
    break;
  case 0x19:   /* playAnim */
    index = app->animations->find(number[0]);
    app->animations->play(index, flag[0]);
    break;
  case 0x1a:   /* playSequence: starts the object's timed script */
    if (this->object != (LevelObject *)0x0)
      game->startSequence(this->object->node, number[0]);
    break;
  case 0x1b:   /* playSound: a game sound (flag 0, KHApp.effects) or a level one (levelSounds) */
    if (flag[0] != 0) {
      if (app->progress->soundVolume > 0 && app->effects != (SoundSet *)0x0)
        sound = app->effects;
    }
    else if (app->progress->soundVolume > 0 && app->levelSounds != (SoundSet *)0x0)
      sound = app->levelSounds;
    soundId = number[0];
    break;
  case 0x1c:   /* removeSoftkey */
    if (hud != 0) {
      textId = 0;
      softKey = 1;
    }
    break;
  case 0x1d:   /* removeUIAction */
    if (hud->texts[2] != 0) {
      if (hud->scrolling[2] != 0) {
        hud->scrolling[2] = 0;
        hud->leaving[2] = 1;
      }
      else
        hud->removeText(2);
    }
    game->actionObject = (LevelObject *)0x0;
    break;
  case 0x1e:   /* removeUIText */
    if (hud == 0)
      break;
    value = 0;
    if (hud->texts[1] != 0) {
      if (hud->scrolling[1] != 0) {
        hud->scrolling[1] = 0;
        hud->leaving[1] = 1;
        break;
      }
      value = 1;
    }
    hud->removeText(value);
    break;
  case 0x1f:   /* resetKeys: the player's held keys */
    if (this->object != (LevelObject *)0x0 && this->object->nameId == 0x10C617E4)
      player->freezeHeldKeys();
    break;
  case 0x22:   /* saveGame: to "savegame.dat", or (TEMP) not to a file */
    ((Progress *)app->progress)->save((const char *)(flag[0] == 0 ? (int)DATA_AT_001276FC : 0));
    break;
  case 0x23:   /* setAnimSpeed */
    index = app->animations->find(number[0]);
    app->animations->setSpeed(index, this->value[0]);
    break;
  case 0x24:   /* setAnimPosition: a time, or END */
    index = app->animations->find(number[0]);
    if (index != -1) {
      if (number[1] == -1)
        app->animations->finish(index);
      else
        app->animations->setPosition(index, number[1]);
      if (flag[0] != 0)
        ((Animations *)app->animations)->animate();
    }
    break;
  case 0x25:   /* setAppearance: copies the appearances of one scene object (by user id) to the object's
                  (JSR-184 1.1, Mesh.getAppearance / setAppearance, submesh by submesh; the source's first
                  to every submesh when the submesh counts differ) */
    if (this->object == (LevelObject *)0x0)
      break;
    element = 0;
    destination = 0;
    source = 0;
    ((ISwerveObject3D *)app->pObj6c)->Find(number[0], (ISwerveObject **)&source);
    ((ISwerveObject3D *)this->object->node)->Find(number[1], (ISwerveObject **)&destination);
    if (source == 0 || destination == 0)
      break;
    ((ISwerveMesh *)((ISwerveObject *)source))->GetSubmeshCount(&sourceCount);
    ((ISwerveMesh *)((ISwerveObject *)destination))->GetSubmeshCount(&destinationCount);
    if (sourceCount != destinationCount)
      ((ISwerveMesh *)((ISwerveObject *)source))->GetAppearance(0, &element);
    for (i = 0; i < destinationCount; i++) {
      if (sourceCount == destinationCount) {
        if (element != 0) {
          ((ISwerveObject *)element)->Release();
          element = 0;
        }
        ((ISwerveMesh *)((ISwerveObject *)source))->GetAppearance(i, &element);
      }
      ((ISwerveMesh *)((ISwerveObject *)destination))->SetAppearance(i, element);
    }
    if (element != 0)
      ((ISwerveObject *)element)->Release();
    ((ISwerveObject *)source)->Release();
    ((ISwerveObject *)destination)->Release();
    break;
  case 0x26:   /* setBackground: the Background of the World loaded from "<name>.m3g" (JSR-184 1.1,
                  World.getBackground / setBackground), or a colour for the current one (JSR-184 1.1,
                  Background.setColor) */
    element = 0;
    if (text == (char *)0x0) {
      ((ISwerveWorld *)app->pObj6c)->GetBackground(&element);
      if (element != 0) {
        ((ISwerveBackground *)((ISwerveObject *)element))->SetColor(number[0]);
        ((ISwerveObject *)element)->Release();
      }
    }
    else {
                    /* helper[5] strlen, helper[26] malloc, helper[2] strcpy, helper[3] strcat
                       (AEEHelperFuncs +0x14, +0x68, +0x08, +0x0c, via *(base-4)) */
      name = (char *)(*g_pHelperFuncs->malloc)((*g_pHelperFuncs->strlen)(text) + 5);
      (*g_pHelperFuncs->strcpy)(name, text);
      (*g_pHelperFuncs->strcat)(name, STRING_DOT_M3G_0012770C);
      source = (int32 *)((AppContext *)context)->m3gLoadLastObject((const char *)name);
      (*g_pHelperFuncs->free)(name);
      if (source != 0) {
        ((ISwerveWorld *)((ISwerveObject *)source))->GetBackground(&element);
        if (element != 0) {
          ((ISwerveWorld *)app->pObj6c)->SetBackground(element);
          ((ISwerveObject *)element)->Release();
        }
        ((ISwerveObject *)source)->Release();
      }
    }
    break;
  case 0x27:   /* setCameraFocus: a named view, or an object */
    if (flag[0] != 0) {
      game->camera->view[0] = vector[0];
      game->camera->view[1] = vector[1];
      game->camera->view[2] = vector[2];
    }
    else
      game->camera->setFocus(this->object, flag[2], this->value[0], flag[1]);
    break;
  case 0x29:   /* setCharacterMode: the player's mode (number 0) */
    switch (number[0]) {
    case 1:   /* ATTACK */
      ((Character *)player)->attack(7);
      break;
    case 2:   /* SWIM */
      player->setState(3);
      player->swimNoClimb = flag[0];
      if (player->field_1e4 != (ISwerveObject *)0x0)
        ((ISwerveNode *)player->field_1e4)->SetRenderingEnable(1);
      if (app->progress->soundVolume > 0 && app->effects != (SoundSet *)0x0) {
        sound = app->effects;
        soundId = 8;
      }
      break;
    case 3:   /* NOSWIM */
      player->setState(0xc);
      if (player->field_1e4 != (ISwerveObject *)0x0)
        ((ISwerveNode *)player->field_1e4)->SetRenderingEnable(0);
      break;
    case 4:   /* CLIMB_TREE */
      if (this->object != (LevelObject *)0x0) {
        player->field_244 = (int32)this->object;
        state = 6;
      }
      break;
    case 5:   /* CLIMB_TREE_NO_ROT */
      if (this->object != (LevelObject *)0x0) {
        player->field_244 = (int32)this->object;
        state = 5;
      }
      break;
    case 6:   /* CLIMB_LADDER */
      if (this->object != (LevelObject *)0x0) {
        player->field_244 = (int32)this->object;
        state = 4;
      }
      break;
    case 9:   /* LIFT */
      if (this->object != (LevelObject *)0x0)
        player->lift(this->object);
      break;
    case 10:   /* DROP */
      player->dropItem(flag[0], this->object);
      break;
    case 0xb:   /* HANG */
      if (this->object != (LevelObject *)0x0) {
        player->field_12c = (int32)this->object;
        player->hangTarget = target;
        state = 0x11;
      }
      break;
    case 0xc:   /* STATIC_HANG */
      if (this->object != (LevelObject *)0x0) {
        player->field_12c = (int32)this->object;
        state = 0x12;
      }
      break;
    case 0xd:   /* UNHANG: from either hang, dropped half its height */
      if (player->state == 0x11 || player->state == 0x12) {
        player->field_12c = 0;
        player->field_1cc = 0xb;
        player->state = 0;
        position[0] = 0;
        position[1] = player->radius;
        position[2] = (((LevelObject *)player)->getHeight() * 0.5f);
        ((MotionEntity *)player)->rotateByHeading(position);
        ((MotionEntity *)player)->moveBy(position[0], position[1], position[2], 0);
      }
      break;
    case 0xe:   /* HIT */
      player->takeHit(this->value[0]);
      break;
    case 0xf:   /* IDLE */
      state = 0xc;
      break;
    case 0x10:   /* RESET */
      state = 0x14;
      break;
    }
    if (state != 0)   /* 0x00111f68 */
      player->setState(state);
    break;
  case 0x2c:   /* setCollectables: the collectables' name (an object's text) and number */
    if (flag[0] != 0 && text != (char *)0x0) {
      this->object = findObject(text);
      if (this->object != (LevelObject *)0x0)
        ((AppContext *)context)->userParameterGetText2((ISwerveObject *)this->object->node, number[1], (char **)&text);
      else {
        (*g_pHelperFuncs->free)(text);
        text = (char *)0x0;
      }
    }
    if (app->progress->collectablesText != (AECHAR *)0x0) {
      (*g_pHelperFuncs->free)(app->progress->collectablesText);
      app->progress->collectablesText = (AECHAR *)0x0;
    }
    if (text != (char *)0x0)
      ((AppContext *)context)->stringToWide(&text, &app->progress->collectablesText);
    app->progress->collectables = number[0];
    break;
  case 0x2d:   /* setCollisionOn */
    if (this->object != (LevelObject *)0x0)
      this->object->field_38 = 1;
    break;
  case 0x2e:   /* setCollisionOff */
    if (this->object != (LevelObject *)0x0)
      this->object->field_38 = 0;
    break;
  case 0x2f:   /* setCombatRegion: the region the player fights in, or none */
    if (player->combatRegion != (CombatRegion *)0x0)
      player->combatRegion->active = 0;
    if (player->bossCombatRegion != (BossCombatRegion *)0x0)
      player->bossCombatRegion->active = 0;
    object = this->object;
    if (object == (LevelObject *)0x0)
      player->field_284 = 1;
    else if (object->kind == 4) {
      player->combatRegion = (CombatRegion *)object;
      ((CombatRegion *)object)->active = 1;
    }
    else if (object->kind == 5) {
      player->bossCombatRegion = (BossCombatRegion *)object;
      ((BossCombatRegion *)object)->active = 1;
    }
    break;
  case 0x30:   /* setKeysOn */
    if (this->object != (LevelObject *)0x0 && this->object->nameId == 0x10C617E4)
      player->controllable = 1;
    break;
  case 0x31:   /* setKeysOff */
    if (this->object != (LevelObject *)0x0 && this->object->nameId == 0x10C617E4)
      player->controllable = 0;
    break;
  case 0x32:   /* setLevelUp: level (1-9) and the experience it needs */
    index = number[0] - 1;
    if ((uint32)index < 9)
      app->progress->levels[index].experienceNeeded = number[1];
    if (index == 8)                 /* level 9 also sets the unread tenth entry (GUESS) */
      app->progress->levels[9].experienceNeeded = number[1];
    break;
  case 0x33:   /* setMirror */
    player->mirrorObject = this->object;
    player->mirrorOffset[0] = vector[0];
    player->mirrorOffset[1] = vector[1];
    player->mirrorOffset[2] = vector[2];
    player->mirrorFlags[0] = flag[0];
    player->mirrorFlags[1] = flag[1];
    player->mirrorFlags[2] = flag[2];
    player->mirrorAngle = this->value[0];
    player->mirrorFlags[3] = flag[3];
    break;
  case 0x35:   /* setMovingCamera */
    game->activateCamera();
    break;
  case 0x36:   /* setPosition: x, y (NULL keeps them), z (NULL keeps it, TERRAIN the ground) */
    if (this->object == (LevelObject *)0x0)
      break;
    this->object->getPosition(position);
    if (flag[0] != 1)
      position[0] = vector[0];
    if (flag[1] != 1)
      position[1] = vector[1];
    if (number[0] == 0)
      position[2] = vector[2];
    else if (number[0] == -1) {
      ground = ((Game *)app->pGame)->getSurfaceHeight(position[0], position[1], FLOAT_1000, FLOAT_MINUS_1, (int32 *)&found, 1, 0, 1);
      if (found != 0)
        position[2] = ground;
    }
    moveObject = 1;
    break;
  case 0x38:   /* setScreenMode: CINEMATIC or not */
    hud->setCinematic(number[0]);
    break;
  case 0x39:   /* setScriptOn */
    if (this->object != (LevelObject *)0x0)
      this->object->scriptsEnabled = 1;
    break;
  case 0x3a:   /* setScriptOff */
    if (this->object != (LevelObject *)0x0)
      this->object->scriptsEnabled = 0;
    break;
  case 0x3b:   /* setShadowVis */
    if (player->shadow != (ISwerveObject *)0x0) {
      value = number[0] != 0;
      player->hasShadow = value;
      ((ISwerveNode *)game->character->shadow)->SetRenderingEnable(value);
    }
    break;
  case 0x3c:   /* setSpellType */
    player->selectedSpell = number[0];
    break;
  case 0x3d:   /* setState: a progress flag (progress_set_status), or ALL cleared */
    if (text != (char *)0x0) {
      if ((*g_pHelperFuncs->strcmp)(text, STRING_ALL_00127714) == 0) {
        if (number[0] == 0)
          app->progress->clearStates();
      }
      else
        app->progress->setStatus(text, number[0] & 0xff);
    }
    break;
  case 0x3e:   /* setStaticCamera */
    game->setStaticCamera(number[0]);
    break;
  case 0x3f:   /* setTerrainLevel: the ground at an object's height, or none */
    if (this->object == (LevelObject *)0x0)
      game->terrainLevelSet = 0;
    else {
      game->terrainLevelSet = 1;
      this->object->getPosition(vector);
      game->terrainLevel = vector[2];
    }
    break;
  case 0x40:   /* setUpdateOn */
    if (this->object != (LevelObject *)0x0)
      this->object->field_3c = 1;
    break;
  case 0x41:   /* setUpdateOff */
    if (this->object != (LevelObject *)0x0) {
      if (this->object->nameId == 0x10C617E4)
        player->stopAnimations();
      this->object->field_3c = 0;
    }
    break;
  case 0x42:   /* setUIVis: which of the health, magic and enemy bars show ("!" hides one; ALL / SHOW,
                  !ALL / HIDE), or LOADING r g b / !LOADING */
    if (text == (char *)0x0 || hud == 0)
      break;
    count = ((AppContext *)context)->stringSplit(text, (char *)DATA_AT_0012710C, (char **)0x0, 0);
    words = (char **)operator new[](count << 2);
    ((AppContext *)context)->stringSplit(text, (char *)DATA_AT_0012710C, words, count);
    shown[3] = 0;
    shown[0] = hud->showPlayerGauge;
    shown[1] = hud->showMagicPoints;
    shown[2] = hud->showTargetGauge;
                    /* helper[62] boolean strbegins(const char *prefix, const char *s), helper[63]
                       boolean strends(const char *suffix, const char *s)  (AEEHelperFuncs +0xf8, +0xfc) */
    for (i = 0; i < count; i++) {
      if ((*g_pHelperFuncs->strends)(STRING_HEALTH, words[i]) != 0)
        index = 0;
      else if ((*g_pHelperFuncs->strends)(STRING_MAGIC, words[i]) != 0)
        index = 1;
      else if ((*g_pHelperFuncs->strends)(STRING_ENEMY, words[i]) != 0)
        index = 2;
      else {
        if ((*g_pHelperFuncs->strcmp)(words[i], STRING_ALL_00127714) == 0 ||
            (*g_pHelperFuncs->strcmp)(words[i], STRING_SHOW) == 0) {
          shown[0] = 1;
          shown[1] = 1;
          shown[2] = 1;
        }
        else if ((*g_pHelperFuncs->strcmp)(words[i], STRING_ALL_00127728) == 0 ||
                 (*g_pHelperFuncs->strcmp)(words[i], STRING_HIDE) == 0) {
          shown[0] = 0;
          shown[1] = 0;
          shown[2] = 0;
        }
        else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_LOADING_00127738) == 0) {
          red = (int32)(((AppContext *)context)->stringToFloat(words[1]));
          green = (int32)(((AppContext *)context)->stringToFloat(words[2]));
          blue = (int32)(((AppContext *)context)->stringToFloat(words[3]));
          hud->showLoading(red << 16 | green << 8 | blue);
          break;
        }
        else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_LOADING_00127740) == 0) {
          hud->hideLoading();
          break;
        }
        continue;
      }
      shown[index] = (*g_pHelperFuncs->strbegins)((const char *)DATA_AT_001276CC, words[i]) == 0;
    }
    hud->showPlayerGauge = shown[0];
    hud->showMagicPoints = shown[1];
    hud->showTargetGauge = shown[2];
    for (i = 0; i < count; i++)
      operator delete[](words[i]);
    break;
  case 0x43:   /* setVictim: the player's target */
    player->targets[0] = (int32)this->object;
    break;
  case 0x44:   /* setVis */
    if (this->object != (LevelObject *)0x0)
      this->object->setVisible(flag[0]);
    break;
  case 0x46:   /* setXRot */
    if (this->object != (LevelObject *)0x0) {
      if (this->object->nameId == 0x2E6723BD)
        ((Camera *)this->object)->pitch = this->value[0];
      else
        ((MotionEntity *)this->object)->setPitch(this->value[0]);
    }
    break;
  case 0x47:   /* setYRot */
    if (this->object != (LevelObject *)0x0) {
      if (this->object->nameId == 0x2E6723BD)
        ((Camera *)this->object)->setYaw(this->value[0]);
      else
        ((MotionEntity *)this->object)->setHeading(this->value[0]);
    }
    break;
  case 0x48:   /* stopAnim */
    index = app->animations->find(number[0]);
    app->animations->stop(index, flag[0]);
    break;
  case 0x49:   /* summary: the level's summary screen (event 0x75), its name in KHApp.pBufc8 */
    hud->setCinematic(0);
    if (text != (char *)0x0) {
      if (app->pBufc8 != (char *)0x0) {
        (*g_pHelperFuncs->free)(app->pBufc8);
        app->pBufc8 = (char *)0x0;
      }
      ((AppContext *)context)->stringReplace(text, &app->pBufc8);
    }
    app->screens->handleEvent(0x75);
    break;
  case 0x4a:   /* unlink */
    if (this->object != (LevelObject *)0x0)
      ((MotionEntity *)this->object)->field_12c = 0;
    break;
  case 0x4b:   /* unloadClipart */
    if (this->object != (LevelObject *)0x0 && this->object->clipartLoaded != 0 &&
        this->object->clipartNode != (ISwerveObject *)0x0)
      this->object->unloadClipart(flag[0], flag[1]);
    break;
  case 0x4d:   /* setVar */
    if (text != (char *)0x0)
      app->progress->setVariable(text, number[0]);
    break;
  case 0x4e:   /* incVar */
    if (text != (char *)0x0) {
      variable = app->progress->findVariable(text);
      if (variable != 0)
        *variable = *variable + number[0];
    }
    break;
  case 0x4f:   /* decVar */
    if (text != (char *)0x0) {
      variable = app->progress->findVariable(text);
      if (variable != 0)
        *variable = *variable - number[0];
    }
    break;
  case 0x50:   /* ifVar: <variable or number> <==, !=, <, <=, >, >=> <variable or number>; ENGINE_VER
                 is 1 */
    count = ((AppContext *)context)->stringSplit(text, (char *)DATA_AT_0012710C, (char **)0x0, 0);
    words = (char **)operator new[](count << 2);
    ((AppContext *)context)->stringSplit(text, (char *)DATA_AT_0012710C, words, count);
    if ((*g_pHelperFuncs->strcmp)(words[0], STRING_ENGINE_VER) == 0)
      left = 1;
    else if ((variable = app->progress->findVariable(words[0])) != 0)
      left = *variable;
    else   /* FIXED (GAME_BUGS.md, "ifVar reads its left number from the wrong word"): the binary parsed
              words[2], the right side's word (0x001113d8) */
      left = (int32)(((AppContext *)context)->stringToFloat(words[0]));
    if ((variable = app->progress->findVariable(words[2])) != 0)
      right = *variable;
    else
      right = (int32)(((AppContext *)context)->stringToFloat(words[2]));
    result = 0;
    if ((*g_pHelperFuncs->strcmp)(words[1], STRING_EQUALS_EQUALS) == 0)
      result = left == right;
    else if ((*g_pHelperFuncs->strcmp)(words[1], STRING_EQUALS_001276E8) == 0)   /* "!=" */
      result = left != right;
    else if ((*g_pHelperFuncs->strcmp)(words[1], (const char *)DATA_AT_001276EC) == 0)   /* "<" */
      result = left < right;
    else if ((*g_pHelperFuncs->strcmp)(words[1], STRING_EQUALS_001276F0) == 0)   /* "<=" */
      result = left <= right;
    else if ((*g_pHelperFuncs->strcmp)(words[1], (const char *)DATA_AT_001276F4) == 0)   /* ">" */
      result = left > right;
    else if ((*g_pHelperFuncs->strcmp)(words[1], STRING_EQUALS_001276F8) == 0)   /* ">=" */
      result = left >= right;
    for (i = 0; i < count; i++)
      operator delete[](words[i]);
    break;
  case 0x52:   /* setKeyDir: -1 reverses the movement keys */
    player->setControlDirection(number[0]);
    break;
  case 0x53:   /* setActiveRotOn */
    game->camera->activeRotation = 1;
    break;
  case 0x54:   /* setActiveRotOff */
    game->camera->activeRotation = 0;
    break;
  }
  if (softKey != 0)   /* 0x00111948 */
    ((Screen *)hud)->setSoftKey(number[0], textId, selectEvent);
  if (sound != (SoundSet *)0x0)   /* 0x00111df8 */
    sound->play(soundId);
  if (moveObject != 0)   /* 0x001121cc */
    ((LevelObject *)this->object)->setPosition(position[0], position[1], position[2]);
  if (words != (char **)0x0)   /* 0x001116c8 */
    operator delete[](words);
  return result;
}

/* ==== 0x00112E20  (file offset 0x12E20)  script_command_find_object ================================== */
/* GUESS: names. Finds the object a level script names: "ME" (strcmp, case-sensitive) is the command's
   owner, the object or screen whose script it is (0 in a sequence); any other name is looked up by its
   hash in the game's objects (string_hash, game_find_object), 0 when there is none. Used by
   script_command_parse for a command's object and target, and by setCollectables (script_command_run) when
   it runs. Ghidra had passed strcmp three more arguments and listed r3 as an input. Verified against the
   binary under emulation (unicorn, callees stubbed): 6,000 cases, the same. */
LevelObject *ScriptCommand::findObject(const char *name)
{
  if ((*g_pHelperFuncs->strcmp)(name, STRING_ME) == 0)
    return (LevelObject *)owner;
  return ((Game *)app->pGame)->findObject(app->context->stringHash(name));
}

/* ==== 0x00115118  (file offset 0x15118)  script_command_parse ======================================== */
/* GUESS: names. Parses one line of a script into `command`: the words (split at " "), the first one the
   command's name, which gives its type; the others its arguments, by command (objects by name,
   script_command_find_object; names hashed, string_hash; numbers, string_to_float, made integers by
   float_to_int; texts copied, string_replace). A command needs its number of words, else only its type is
   set; an unknown name gives type 0x4c, which does nothing. `owner` is the object or screen whose script
   it is (0 for a sequence's). The binary's branches share their last steps (jumps to 0x00115800,
   0x00116828, 0x00116654, 0x00116e68, 0x00116e74, 0x00116f14, 0x0011705c, 0x001171a0 and 0x00117258): each
   is done once, at the end, from what the branch left in the locals objectName ... copyName. Its words are
   freed at the end (the binary's tail jump to helper_free at 0x001173c4). Verified against the binary
   under emulation (unicorn, callees stubbed): 9,000 cases, the same. */
void ScriptCommand::parse(int32 owner, char *text)
{
  KHApp *app;
  int32 context;
  char **words;
  int32 count;
  int32 i;
  int32 length;
  int32 textEnd = 0;
  int32 isXRotation;
  int32 roundNumber = 0;
  int32 copyName = 0;
  float number = 0;
  float value;
  float width;
  float height;
  uint32 red;
  uint32 green;
  uint32 blue;
  char *objectName = (char *)0x0;
  char *numberWord = (char *)0x0;
  char *number2Word = (char *)0x0;
  char *valueWord = (char *)0x0;
  char *hashWord = (char *)0x0;
  const char *prefix = (const char *)0x0;
  const char *one = (const char *)DATA_AT_00127134;   /* "1" */

  this->owner = owner;
                    /* helper[48] void * GetAppInstance(void)  (AEEHelperFuncs +0xc0, via *(base-4)) */
  this->app = app = (KHApp *)(*g_pHelperFuncs->GetAppInstance)();
  context = (int32)app->context;
  count = ((AppContext *)context)->stringSplit(text, (char *)DATA_AT_0012710C, (char **)0x0, 0);   /* " " */
  words = (char **)operator new[](count << 2);
  ((AppContext *)context)->stringSplit(text, (char *)DATA_AT_0012710C, words, count);
                    /* helper[4] int strcmp(const char *a, const char *b), helper[5] uint32 strlen(const
                       char *s), helper[26] void * malloc(uint32 size)  (AEEHelperFuncs +0x10, +0x14,
                       +0x68, via *(base-4)) */
  if ((*g_pHelperFuncs->strcmp)(words[0], STRING_ADDSOFTKEY) == 0) {
    type = 3;
    if (count >= 3) {
      ((AppContext *)context)->stringReplace(words[1], &this->text);
      this->number[0] = (int32)(((AppContext *)context)->stringToFloat(words[2]));
      if (count >= 4)
        objectName = words[2];
    }
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_ADDUIACTION) == 0) {
    type = 4;
    if (count >= 3) {
      ((AppContext *)context)->stringReplace(words[1], &this->text);
      objectName = words[2];
    }
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_ADDUIINFO) == 0) {
    type = 5;
    if (count >= 3) {
      this->number[1] = -2;
      object = findObject(words[1]);
      hash = ((AppContext *)context)->stringHash(words[2]);
    }
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_ADDUITEXT) == 0) {
    type = 5;
    if (count >= 7) {   /* a rectangle in fractions of the screen, made pixels */
      value = ((AppContext *)context)->stringToFloat(words[1]);
      width = (float)((int16)app->devInfo.cxScreen);
      this->number[0] = (int32)(width * value);
      value = ((AppContext *)context)->stringToFloat(words[2]);
      height = (float)((int16)app->devInfo.cyScreen);
      this->number[1] = (int32)(height * value);
      this->number[2] = (int32)(width * ((AppContext *)context)->stringToFloat(words[3]));
      this->number[3] = (int32)(height * ((AppContext *)context)->stringToFloat(words[4]));
      if (this->number[1] == this->number[3])
        flag[0] = 1;
      object = findObject(words[5]);
      hash = ((AppContext *)context)->stringHash(words[6]);
      if (count >= 8) {
        if ((*g_pHelperFuncs->strcmp)(words[7], one) == 0)
          flag[1] = 1;
        else if ((*g_pHelperFuncs->strcmp)(words[7], (const char *)DATA_AT_00127138) == 0)   /* "2" */
          flag[2] = 1;
      }
      if (count >= 10) {
        flag[3] = 1;
        this->value[0] = (width * ((AppContext *)context)->stringToFloat(words[8]));
        this->value[1] = (height * ((AppContext *)context)->stringToFloat(words[9]));
      }
    }
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_ADJUSTVALUE) == 0) {
    type = 6;
    if (count >= 3) {
      ((AppContext *)context)->stringReplace(words[1], &this->text);
      this->value[0] = number = ((AppContext *)context)->stringToFloat(words[2]);
      roundNumber = 1;
    }
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_BREAK) == 0)
    type = 8;
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_FADE) == 0) {
    type = 0xe;
    if (count >= 7) {
      this->value[0] = ((AppContext *)context)->stringToFloat(words[1]);
      this->value[1] = ((AppContext *)context)->stringToFloat(words[2]);
      red = (int32)(((AppContext *)context)->stringToFloat(words[3]));
      green = (int32)(((AppContext *)context)->stringToFloat(words[4]));
      blue = (int32)(((AppContext *)context)->stringToFloat(words[5]));
      this->number[0] = red << 16 | green << 8 | blue;
      number2Word = words[6];
    }
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_FIREPROJECTILE) == 0) {
    type = 0xf;
    if (count == 4) {
      object = findObject(words[1]);
      target = findObject(words[2]);
      this->number[0] = (int32)(((AppContext *)context)->stringToFloat(words[3]));
      flag[0] = 1;
    }
    else if (count == 6) {
      object = findObject(words[1]);
      vector[0] = ((AppContext *)context)->stringToFloat(words[2]);
      vector[1] = ((AppContext *)context)->stringToFloat(words[3]);
      vector[2] = ((AppContext *)context)->stringToFloat(words[4]);
      numberWord = words[5];
    }
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_IF_00127168) == 0) {
    type = 0x10;
    if (count >= 2) {   /* the condition: the line after "if " */
      length = (*g_pHelperFuncs->strlen)(text);
      this->text = (char *)(*g_pHelperFuncs->malloc)(length - 1);
      prefix = STRING_IF_0012716C;
      textEnd = length - 2;
    }
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_IFVAR_00127170) == 0) {
    type = 0x50;
    if (count >= 2) {
      length = (*g_pHelperFuncs->strlen)(text);
      this->text = (char *)(*g_pHelperFuncs->malloc)(length - 1);
      prefix = STRING_IFVAR_00127178;
      textEnd = length - 2;
    }
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_ELSE) == 0)
    type = 0x11;
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_ENDIF) == 0)
    type = 0x12;
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_LIFT_00127190) == 0) {
    type = 0x29;   /* setCharacterMode LIFT */
    this->number[0] = 9;
    if (count >= 2)
      objectName = words[1];
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_LINK) == 0) {
    type = 0x13;
    if (count >= 3) {
      object = findObject(words[1]);
      target = findObject(words[2]);
    }
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_LOADCLIPART) == 0) {
    type = 0x14;
    if (count >= 5) {
      object = findObject(words[1]);
      ((AppContext *)context)->stringReplace(words[2], &this->text);
      if ((*g_pHelperFuncs->strcmp)(words[3], one) == 0)
        flag[0] = 1;
      if ((*g_pHelperFuncs->strcmp)(words[4], one) == 0)
        flag[1] = 1;
      if (count >= 6) {
        /* FIXED (GAME_BUGS.md, "loadClipart tests its fifth word twice"): the binary had this test twice
           (the stores at 0x00115928 and 0x00115944); the second one is dropped */
        if ((*g_pHelperFuncs->strcmp)(words[5], one) == 0)
          flag[2] = 1;
        if (count >= 7 && (*g_pHelperFuncs->strcmp)(words[6], one) == 0)
          flag[3] = 1;
      }
    }
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_LOADSCENE) == 0) {
    type = 0x15;
    if (count >= 2)
      copyName = 1;
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_LOADSOUNDS_001271B8) == 0) {
    type = 0x16;
    if (count >= 2) {   /* the sound names: the line after "loadSounds " */
      this->number[0] = count - 1;
      this->text = (char *)(*g_pHelperFuncs->malloc)((*g_pHelperFuncs->strlen)(text) - 9);
      ((AppContext *)context)->stringRemovePrefix(STRING_LOADSOUNDS_001271C4, text, this->text);
    }
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_MATCHPOSITION) == 0) {
    type = 0x17;
    if (count >= 3) {
      object = findObject(words[1]);
      target = findObject(words[2]);
      if (count >= 4 && (*g_pHelperFuncs->strcmp)(words[3], STRING_TERRAIN) == 0)
        flag[0] = 1;
    }
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_PLAYANIM) == 0) {
    type = 0x19;
    if (count >= 2) {
      this->number[0] = ((AppContext *)context)->stringHash(words[1]);
      if (count >= 3 && (*g_pHelperFuncs->strcmp)(words[2], STRING_LOOP) == 0)
        flag[0] = 1;
    }
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_PLAYSEQUENCE) == 0) {
    type = 0x1a;
    if (count >= 3) {
      object = findObject(words[1]);
      hashWord = words[2];
    }
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_PLAYSOUND) == 0) {
    type = 0x1b;
    if (count >= 2) {   /* a named game sound (flag 0), else a number */
      if((*g_pHelperFuncs->strcmp)(words[1], STRING_BAD) == 0)
        this->number[0] = 4;
      else if ((*g_pHelperFuncs->strcmp)(words[1], STRING_GOOD) == 0)
        this->number[0] = 5;
      else if ((*g_pHelperFuncs->strcmp)(words[1], STRING_KEYBLADE) == 0)
        this->number[0] = 6;
      else if ((*g_pHelperFuncs->strcmp)(words[1], STRING_EXPLODE) == 0)
        this->number[0] = 7;
      else if ((*g_pHelperFuncs->strcmp)(words[1], STRING_WATER) == 0)
        this->number[0] = 8;
      else if ((*g_pHelperFuncs->strcmp)(words[1], STRING_JUMP) == 0)
        this->number[0] = 0;
      else if ((*g_pHelperFuncs->strcmp)(words[1], STRING_THUD) == 0)
        this->number[0] = 9;
      else if ((*g_pHelperFuncs->strcmp)(words[1], STRING_TRANSITION) == 0)
        this->number[0] = 10;
      else if ((*g_pHelperFuncs->strcmp)(words[1], STRING_MAGIC_ALERT) == 0)
        this->number[0] = 0xb;
      else if ((*g_pHelperFuncs->strcmp)(words[1], STRING_MAGIC_CAST) == 0)
        this->number[0] = 0xc;
      else
        numberWord = words[1];
      if (numberWord == (char *)0x0)
        flag[0] = 1;
    }
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_REMOVESOFTKEY) == 0) {
    type = 0x1c;
    if (count >= 2)
      numberWord = words[1];
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_REMOVEUIACTION) == 0)
    type = 0x1d;
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_REMOVEUITEXT) == 0)
    type = 0x1e;
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_RESETKEYS) == 0) {
    type = 0x1f;
    if (count >= 2)
      objectName = words[1];
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_SAVEGAME) == 0) {
    type = 0x22;
    if (count >= 2 && (*g_pHelperFuncs->strcmp)(words[1], STRING_TEMP) == 0)
      flag[0] = 1;
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_SETANIMSPEED) == 0) {
    type = 0x23;
    if (count >= 3) {
      this->number[0] = ((AppContext *)context)->stringHash(words[1]);
      valueWord = words[2];
    }
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_SETANIMPOSITION) == 0) {
    type = 0x24;
    if (count >= 3) {
      this->number[0] = ((AppContext *)context)->stringHash(words[1]);
      if ((*g_pHelperFuncs->strcmp)(words[2], STRING_END) == 0)
        this->number[1] = -1;
      else
        this->number[1] = (int32)(((AppContext *)context)->stringToFloat(words[2]));
      if (count >= 4 && (*g_pHelperFuncs->strcmp)(words[3], one) == 0)
        flag[0] = 1;
    }
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_SETAPPEARANCE) == 0) {
    type = 0x25;
    if (count >= 4) {
      this->number[0] = ((AppContext *)context)->stringHash(words[1]);
      object = findObject(words[2]);
      this->number[1] = ((AppContext *)context)->stringHash(words[3]);
    }
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_SETBACKGROUND) == 0) {
    type = 0x26;
    if (count == 2)   /* an image */
      copyName = 1;
    else if (count >= 4) {   /* a colour 0xRRGGBB */
      red = (int32)(((AppContext *)context)->stringToFloat(words[1]));
      green = (int32)(((AppContext *)context)->stringToFloat(words[2]));
      blue = (int32)(((AppContext *)context)->stringToFloat(words[3]));
      this->number[0] = red << 16 | green << 8 | blue;
    }
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_SETCAMERAFOCUS) == 0) {
    type = 0x27;
    if (count == 2) {   /* a named view: vector = its three angles / distances */
      flag[0] = 1;
      if ((*g_pHelperFuncs->strcmp)(words[1], STRING_STANDARD_VIEW) == 0) {
        vector[0] = FLOAT_90;
        vector[1] = 0;
        vector[2] = FLOAT_10;
      }
      else if ((*g_pHelperFuncs->strcmp)(words[1], STRING_HIGH_VIEW) == 0) {
        vector[0] = FLOAT_60;
        vector[1] = 45.0f;   /* 45.0 */
        vector[2] = 45.0f;
      }
      else if ((*g_pHelperFuncs->strcmp)(words[1], STRING_PLAN_VIEW) == 0) {
        vector[0] = FLOAT_80;
        vector[1] = FLOAT_60;
        vector[2] = FLOAT_60;
      }
      else if ((*g_pHelperFuncs->strcmp)(words[1], STRING_MED_VIEW) == 0) {
        vector[0] = FLOAT_60;
        vector[1] = FLOAT_25;
        vector[2] = FLOAT_25;
      }
      else if ((*g_pHelperFuncs->strcmp)(words[1], STRING_LOW_VIEW) == 0) {
        vector[0] = FLOAT_MINUS_5;
        vector[1] = -25.0f;   /* -25.0 */
        vector[2] = -25.0f;
      }
    }
    else if (count >= 3) {   /* an object */
      object = findObject(words[1]);
      if ((*g_pHelperFuncs->strcmp)(words[2], one) == 0)
        flag[1] = 1;
      if (count >= 4) {
        flag[2] = 1;
        valueWord = words[3];
      }
    }
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_SETCHARACTERMODE) == 0) {
    type = 0x29;
    if (count >= 2) {   /* the mode (number 0), then the object */
      if ((*g_pHelperFuncs->strcmp)(words[1], STRING_ATTACK) == 0)
        this->number[0] = 1;
      else if ((*g_pHelperFuncs->strcmp)(words[1], STRING_SWIM) == 0)
        this->number[0] = 2;
      else if ((*g_pHelperFuncs->strcmp)(words[1], STRING_SWIM_NO_CLIMB) == 0) {
        this->number[0] = 2;
        flag[0] = 1;
      }
      else if ((*g_pHelperFuncs->strcmp)(words[1], STRING_NOSWIM) == 0)
        this->number[0] = 3;
      else if ((*g_pHelperFuncs->strcmp)(words[1], STRING_CLIMB_TREE) == 0)
        this->number[0] = 4;
      else if ((*g_pHelperFuncs->strcmp)(words[1], STRING_CLIMB_TREE_NO_ROT) == 0)
        this->number[0] = 5;
      else if ((*g_pHelperFuncs->strcmp)(words[1], STRING_CLIMB_LADDER) == 0)
        this->number[0] = 6;
      else if ((*g_pHelperFuncs->strcmp)(words[1], STRING_LIFT_001273C4) == 0)
        this->number[0] = 9;
      else if ((*g_pHelperFuncs->strcmp)(words[1], STRING_DROP) == 0) {
        this->number[0] = 10;
        flag[0] = 1;
        if (count >= 3 && (*g_pHelperFuncs->strcmp)(words[2], STRING_BEHIND) == 0)
          flag[0] = 0;
      }
      else if ((*g_pHelperFuncs->strcmp)(words[1], STRING_HANG) == 0) {
        this->number[0] = 0xb;
        if (count >= 4)
          target = findObject(words[3]);
      }
      else if ((*g_pHelperFuncs->strcmp)(words[1], STRING_STATIC_HANG) == 0)
        this->number[0] = 0xc;
      else if ((*g_pHelperFuncs->strcmp)(words[1], STRING_UNHANG) == 0)
        this->number[0] = 0xd;
      else if ((*g_pHelperFuncs->strcmp)(words[1], STRING_HIT) == 0) {
        this->number[0] = 0xe;
        if (count >= 3)
          this->value[0] = ((AppContext *)context)->stringToFloat(words[2]);
      }
      else if ((*g_pHelperFuncs->strcmp)(words[1], STRING_IDLE) == 0)
        this->number[0] = 0xf;
      else if ((*g_pHelperFuncs->strcmp)(words[1], STRING_RESET) == 0)
        this->number[0] = 0x10;
      if (count >= 3)
        objectName = words[2];
    }
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_SETCOLLECTABLES) == 0) {
    type = 0x2c;
    if (count == 3)
      copyName = 2;
    else if (count == 4) {
      flag[0] = 1;
      ((AppContext *)context)->stringReplace(words[1], &this->text);
      this->number[1] = ((AppContext *)context)->stringHash(words[2]);
      numberWord = words[3];
    }
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_SETCOLLISIONON) == 0) {
    type = 0x2d;
    if (count >= 2)
      objectName = words[1];
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_SETCOLLISIONOFF) == 0) {
    type = 0x2e;
    if (count >= 2)
      objectName = words[1];
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_SETCOMBATREGION) == 0) {
    type = 0x2f;
    if (count >= 2)
      objectName = words[1];
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_SETKEYSON) == 0) {
    type = 0x30;
    if (count >= 2)
      objectName = words[1];
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_SETKEYSOFF) == 0) {
    type = 0x31;
    if (count >= 2)
      objectName = words[1];
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_SETLEVELUP) == 0) {
    type = 0x32;
    if (count >= 3) {
      this->number[0] = (int32)(((AppContext *)context)->stringToFloat(words[1]));
      number2Word = words[2];
    }
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_SETMIRROR) == 0) {
    type = 0x33;
    if (count >= 2) {
      if ((*g_pHelperFuncs->strcmp)(words[1], STRING_NULL) != 0)
        object = findObject(words[1]);
      if (count >= 10) {
        if ((*g_pHelperFuncs->strcmp)(words[2], STRING_DASH_X) == 0)
          flag[0] = 1;
        if ((*g_pHelperFuncs->strcmp)(words[3], STRING_DASH_Y) == 0)
          flag[1] = 1;
        if ((*g_pHelperFuncs->strcmp)(words[4], STRING_DASH_Z) == 0)
          flag[2] = 1;
        if ((*g_pHelperFuncs->strcmp)(words[5], STRING_DASH_R) == 0)
          flag[3] = 1;
        vector[0] = ((AppContext *)context)->stringToFloat(words[6]);
        vector[1] = ((AppContext *)context)->stringToFloat(words[7]);
        vector[2] = ((AppContext *)context)->stringToFloat(words[8]);
        valueWord = words[9];
      }
    }
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_SETMOVINGCAMERA) == 0)
    type = 0x35;
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_SETPOSITION) == 0) {
    type = 0x36;
    if (count >= 5) {   /* x y z, each NULL to keep it (z also TERRAIN: on the ground; number 0) */
      object = findObject(words[1]);
      if ((*g_pHelperFuncs->strcmp)(words[2], STRING_NULL) == 0)
        flag[0] = 1;
      else
        vector[0] = ((AppContext *)context)->stringToFloat(words[2]);
      if ((*g_pHelperFuncs->strcmp)(words[3], STRING_NULL) == 0)
        flag[1] = 1;
      else
        vector[1] = ((AppContext *)context)->stringToFloat(words[3]);
      if ((*g_pHelperFuncs->strcmp)(words[4], STRING_NULL) == 0)
        this->number[0] = 1;
      else if ((*g_pHelperFuncs->strcmp)(words[4], STRING_TERRAIN) == 0)
        this->number[0] = -1;
      else
        vector[2] = ((AppContext *)context)->stringToFloat(words[4]);
    }
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_SETSCREENMODE) == 0) {
    type = 0x38;
    /* FIXED (GAME_BUGS.md, "setScreenMode reads a word the line may not have"): the binary read words[1]
       without testing the count */
    if (count >= 2 && (*g_pHelperFuncs->strcmp)(words[1], STRING_CINEMATIC) == 0)
      this->number[0] = 1;
    else
      this->number[0] = 0;
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_SETSCRIPTON) == 0) {
    type = 0x39;
    if (count >= 2)
      objectName = words[1];
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_SETSCRIPTOFF) == 0) {
    type = 0x3a;
    if (count >= 2)
      objectName = words[1];
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_SETSHADOWVIS) == 0) {
    type = 0x3b;
    if (count >= 2)
      numberWord = words[1];
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_SETSPELLTYPE) == 0) {
    type = 0x3c;
    if (count >= 2) {
      if ((*g_pHelperFuncs->strcmp)(words[1], STRING_FIRE) == 0)
        this->number[0] = 0;
      else if ((*g_pHelperFuncs->strcmp)(words[1], STRING_BLIZZARD) == 0)
        this->number[0] = 1;
      else if ((*g_pHelperFuncs->strcmp)(words[1], STRING_THUNDER) == 0)
        this->number[0] = 2;
      else
        this->number[0] = 8;
    }
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_SETSTATE) == 0) {
    type = 0x3d;
    if (count >= 3)
      copyName = 2;
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_SETVAR) == 0) {
    type = 0x4d;
    if (count >= 3)
      copyName = 2;
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_INCVAR) == 0) {
    type = 0x4e;   /* by number 0: 1 without an amount */
    if (count >= 2)
      ((AppContext *)context)->stringReplace(words[1], &this->text);
    if (count >= 3)
      numberWord = words[2];
    else
      this->number[0] = 1;
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_DECVAR) == 0) {
    type = 0x4f;
    if (count >= 2)
      ((AppContext *)context)->stringReplace(words[1], &this->text);
    if (count >= 3)
      numberWord = words[2];
    else
      this->number[0] = 1;
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_SETSTATICCAMERA) == 0) {
    type = 0x3e;
    if (count >= 2)
      hashWord = words[1];
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_SETTERRAINLEVEL) == 0) {
    type = 0x3f;
    if (count >= 2)
      objectName = words[1];
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_SETUPDATEON) == 0) {
    type = 0x40;
    if (count >= 2)
      objectName = words[1];
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_SETUPDATEOFF) == 0) {
    type = 0x41;
    if (count >= 2)
      objectName = words[1];
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_SETUIVIS_00127584) == 0) {
    type = 0x42;
    if (count >= 2) {   /* the line after "setUIVis " */
      length = (*g_pHelperFuncs->strlen)(text);
      this->text = (char *)(*g_pHelperFuncs->malloc)(length - 7);
      prefix = STRING_SETUIVIS_00127590;
      textEnd = length - 8;
    }
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_SETVICTIM) == 0) {
    type = 0x43;
    if (count >= 2 && (*g_pHelperFuncs->strcmp)(words[1], STRING_NULL) != 0)
      objectName = words[1];
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_SETVIS) == 0) {
    type = 0x44;
    if (count >= 3) {
      object = findObject(words[1]);
      if ((*g_pHelperFuncs->strcmp)(words[2], one) == 0)
        flag[0] = 1;
    }
  }
  else if ((isXRotation = (*g_pHelperFuncs->strcmp)(words[0], STRING_SETXROT) == 0) != 0 ||
           (*g_pHelperFuncs->strcmp)(words[0], STRING_SETYROT) == 0) {
    type = isXRotation != 0 ? 0x46 : 0x47;
    if (count >= 3) {
      object = findObject(words[1]);
      valueWord = words[2];
    }
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_STOPANIM) == 0) {
    type = 0x48;
    if (count >= 2) {
      this->number[0] = ((AppContext *)context)->stringHash(words[1]);
      if (count >= 3 && (*g_pHelperFuncs->strcmp)(words[2], STRING_NOW) == 0)
        flag[0] = 1;
    }
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_SUMMARY) == 0) {
    type = 0x49;
    if (count >= 2)
      copyName = 1;
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_UNLINK) == 0) {
    type = 0x4a;
    if (count >= 2)
      objectName = words[1];
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_UNLOADCLIPART) == 0) {
    type = 0x4b;
    if (count >= 4) {
      object = findObject(words[1]);
      if ((*g_pHelperFuncs->strcmp)(words[2], one) == 0)
        flag[0] = 1;
      if ((*g_pHelperFuncs->strcmp)(words[3], one) == 0)
        flag[1] = 1;
    }
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_SETKEYDIR) == 0) {
    type = 0x52;
    if (count >= 2)
      numberWord = words[1];
  }
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_SETACTIVEROTON) == 0)
    type = 0x53;
  else if ((*g_pHelperFuncs->strcmp)(words[0], STRING_SETACTIVEROTOFF) == 0)
    type = 0x54;
  else
    type = 0x4c;
  if (copyName == 1)   /* 0x00117258: a name */
    ((AppContext *)context)->stringReplace(words[1], &this->text);
  else if (copyName == 2) {   /* 0x00116654: a name, then a number */
    ((AppContext *)context)->stringReplace(words[1], &this->text);
    numberWord = words[2];
  }
  if (numberWord != (char *)0x0) {   /* 0x00116e68 */
    number = ((AppContext *)context)->stringToFloat(numberWord);
    roundNumber = 1;
  }
  if (roundNumber != 0)   /* 0x00116e74 */
    this->number[0] = (int32)number;
  if (hashWord != (char *)0x0)   /* 0x00116f14 */
    this->number[0] = ((AppContext *)context)->stringHash(hashWord);
  if (number2Word != (char *)0x0)   /* 0x00116828 */
    this->number[1] = (int32)(((AppContext *)context)->stringToFloat(number2Word));
  if (valueWord != (char *)0x0)   /* 0x001171a0 */
    this->value[0] = ((AppContext *)context)->stringToFloat(valueWord);
  if (prefix != (const char *)0x0) {   /* 0x0011705c: the rest of the line, its last character cut */
    ((AppContext *)context)->stringRemovePrefix(prefix, text, this->text);
    this->text[textEnd] = 0;
  }
  if (objectName != (char *)0x0)   /* 0x00115800 */
    object = findObject(objectName);
  for (i = 0; i < count; i++)
    operator delete[](words[i]);
  operator delete[](words);
}

