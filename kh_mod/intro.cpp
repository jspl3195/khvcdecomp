/* intro.cpp - Intro */
#include "kh_mod.hpp"

/* ==== 0x0010BB2C  (file offset 0x0BB2C)  intro_create ================================================ */
/* GUESS: names. Sets up the opening sequence (allocating its 0xa4 bytes when `intro` is 0), at stage 2
   (the title) when `atTitle` is set, else 0, and loads its scene (intro_load_scene, which sets *error);
   returns it, or 0 when out of memory. Created at start-up (stage 0) and on a return to the title
   (app_tick, stage 2). Verified against the binary under emulation (unicorn, callees stubbed): 3,000
   cases with the others of its round, the same. */
Intro::Intro(int32 atTitle, int32 *error)   /* 0xa4 bytes */
{
  app = (KHApp *)(*g_pHelperFuncs->GetAppInstance)();
  character = (ISwerveObject *)0x0;
  characterGroup = (ISwerveObject *)0x0;
  stage = atTitle ? 2 : 0;
  loadScene(error);
  menuOpened = 0;
  running = 0;
}

/* ==== 0x0010CD2C  (file offset 0x0CD2C)  intro_destroy =============================================== */
/* GUESS: names. The opening sequence's destructor (kh_OnAppStop, app_load_level, and the timer tick's
   return to the title, which creates a new one at once): takes the title's character out of its group
   (app_context_remove_object, dropping the animations whose controllers left the World), releases the
   group and the app's World (the intro's scene, intro_load_scene), and frees the intro when `freeIt` is
   set (the binary's tail jump to helper_free at 0x0010cd9c). Ghidra had taken the 1 passed to
   app_context_remove_object (mov r3, #1 at 0x0010cd4c) for a leftover. Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
Intro::~Intro()
{
  if (character != (ISwerveObject *)0x0)
    app->context->removeObject(character, characterGroup, 1);
  if (characterGroup != (ISwerveObject *)0x0)
    characterGroup->Release();
  if (app->pObj6c != (ISwerveObject *)0x0) {
    app->pObj6c->Release();
    app->pObj6c = (ISwerveObject *)0x0;
  }
}

/* ==== 0x00112B4C  (file offset 0x12B4C)  intro_find_animations ======================================= */
/* GUESS: names. Finds the animations of the intro's current stage (intro_start calls it before a stage
   runs): stage 1 its one animation (user id 0x1D28D9CF); stage 2 the timeline's 11, with when each starts
   and ends (ms into the stage), from the tables INTRO_ANIMATION_IDS, _STARTS and _ENDS, which the binary
   first copies onto its stack. Other stages: nothing. Verified against the binary under emulation
   (unicorn, callees stubbed): 430 cases, the same. */
void Intro::findAnimations()
{
  uint32 ids[11];
  uint32 starts[11];
  uint32 ends[11];
  int32 i;

  if (stage == 1)
    animation = app->animations->find(0x1D28D9CF);
  else if (stage == 2) {
    memcpy(ids, (void *)INTRO_ANIMATION_IDS, 0x2c);
    memcpy(starts, (void *)INTRO_ANIMATION_STARTS, 0x2c);
    memcpy(ends, (void *)INTRO_ANIMATION_ENDS, 0x2c);
    for (i = 0; i < 11; i++) {
      timelineAnimations[i] = app->animations->find(ids[i]);
      this->starts[i] = starts[i];
      this->ends[i] = ends[i];
    }
  }
}

/* ==== 0x001195F8  (file offset 0x195F8)  intro_start ================================================= */
/* GUESS: name. Starts the current stage: time 0; stage 0 just runs; stage 1 plays its animation (after
   intro_find_animations and app_context_bind_screen); stage 2 runs after
   app_context_set_music(app->context, 0) and intro_find_animations. Verified against the binary under
   emulation (unicorn, callees stubbed): 1,563 cases, the same. */
void Intro::start()
{
  time = 0;
  if (stage == 0)
    running = 1;
  else if (stage == 1) {
    findAnimations();
    app->context->bindScreen();
    app->animations->play(animation, 0);
  }
  else if (stage == 2) {
    app->context->setMusic(MUSIC_TRAINING);
    running = 1;
    findAnimations();
  }
}

/* ==== 0x0011A7DC  (file offset 0x1A7DC)  intro_on_key ================================================ */
/* GUESS: name. The select key (AVK_SELECT, 0xE035) on the title, before the menu has opened, skips the
   timeline to 5000 ms, so the next update opens the menu. Called by kh_OnKey for keys no screen has taken.
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void Intro::onKey(int32 key)
{
  if (stage == 2 && !menuOpened && key == AVK_SELECT)
    time = INTEGER_5000;
}

/* ==== 0x0011B890  (file offset 0x1B890)  intro_load_scene ============================================ */
/* GUESS: name. Loads the opening sequence's scene for its stage into the app's World (KHApp.pObj6c), after
   resetting the animations and releasing the old World: stage 0 "disney.m3g", 1 "swerve.m3g", else
   "intro.m3g", in which it also finds the group 0x3E11FC00 (Intro.characterGroup), loads "character_grp"
   into it (app_context_add_object; Intro.character) and hides the object 0x1DFBEC7F (JSR-184 1.1,
   Node.setRenderingEnable); error 263 when "intro.m3g" does not load (then it returns at once) or the
   character does not. Then, without an error, adds the scene's animations (animations_set_scene; the
   binary's tail jump at 0x0011b9e8). Called by intro_create and intro_start. Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void Intro::loadScene(int32 *error)
{
  ISwerveObject *world;
  ISwerveObject *object;

  if (app->pObj6c != (ISwerveObject *)0x0) {
    app->animations->reset();
    app->pObj6c->Release();
    app->pObj6c = (ISwerveObject *)0x0;
  }
  if (stage == 0)
    app->pObj6c = app->context->m3gLoadWorld(STRING_DISNEY_DOT_M3G);
  else if (stage == 1)
    app->pObj6c = app->context->m3gLoadWorld(STRING_SWERVE_DOT_M3G);
  else {
    world = app->context->m3gLoadWorld(STRING_INTRO_DOT_M3G);
    app->pObj6c = world;
    if (world == (ISwerveObject *)0x0) {
      *error = INTEGER_263;
      return;
    }
    ((ISwerveObject3D *)world)->Find(0x3E11FC00, &characterGroup);
    if (characterGroup != (ISwerveObject *)0x0) {
      character = app->context->addObject(STRING_CHARACTER_GRP_001279C0, characterGroup, 0, 0);
      if (character == (ISwerveObject *)0x0)
        *error = INTEGER_263;
      object = (ISwerveObject *)0x0;
      ((ISwerveObject3D *)characterGroup)->Find(0x1DFBEC7F, &object);
      if (object != (ISwerveObject *)0x0) {
        ((ISwerveNode *)object)->SetRenderingEnable(0);
        object->Release();
      }
    }
  }
  if (*error == 0)
    app->animations->setScene(app->pObj6c);
}

/* ==== 0x001241A8  (file offset 0x241A8)  intro_update ================================================ */
/* GUESS: names. Advances the opening sequence by `elapsed` ms (called every frame from app_update, with
   `worldTime`, which it never reads): stage 0 ends after 2000 ms, stage 1 when its animation has finished
   (state 4); a stage change loads the next stage's scene (intro_load_scene with `error`) and starts it, by
   a tail jump to intro_start (0x0012422c). In stage 2, each timeline animation inside its window is shown
   at time - start; at 4200 ms the title menu opens once (screen_stack_handle_event(app->screens, 0x5a); GUESS: the
   menu), and from 13802 ms the timeline goes back to 4467 ms. Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases, the same. */
void Intro::update(int32 worldTime, int32 elapsed, int32 *error)
{
  int32 i;

  if (!running)
    return;
  time += elapsed;
  if (stage == 0) {
    if (time <= 2000)
      return;
    stage = 1;
  }
  else if (stage == 1) {
    if (app->animations->getState(animation) != 4)
      return;
    stage = 2;
  }
  else {
    for (i = 0; i < 11; i++)
      if (time >= starts[i] && time <= ends[i])
        app->animations->setPosition(timelineAnimations[i], time - starts[i]);
    if (time >= 4200 && !menuOpened) {
      menuOpened = 1;
      app->screens->handleEvent(0x5a);
    }
    if (time >= 13802)
      time = INTEGER_4467;
    return;
  }
  loadScene(error);
  start();
}

