/* kh_app.cpp - KHApp */
#include "kh_mod.hpp"

/* ==== 0x0010A080  (file offset 0x0A080)  app_restart_timer =========================================== */
/* GUESS: name. Restarts the app's 0x28 ms timer (app_tick): cancels it, then sets it again, both
   through the IShell (ISHELL_CancelTimer, ISHELL_SetTimer). The set is the binary's tail jump (bx ip at
   0x0010a0c8), so its result is the function's. The menu handler (screen_stack_handle_event) calls it for event 0x71.
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of
   its round, the same. */
int32 KHApp::restartTimer()
{
  PFNNOTIFY timer = (PFNNOTIFY)((int32)KHApp::tick);   /* app_tick, a PC-relative address */

  a.m_pIShell->CancelTimer(timer, this);
  return a.m_pIShell->SetTimer(0x28, timer, this);
}

/* ==== 0x0010A124  (file offset 0x0A124)  game_pause ================================================== */
/* GUESS: name. Pauses the game: the binary is `mov r1, #0; b 0x0012056c`, app_pause(app, 0), which sets
   the app's state word field_cc to 5 (GUESS: 5 = paused) and, with 0, does not cancel the app's timer
   (app_tick, the 0x28 ms tick; kh_HandleEvent calls app_pause(pMe, 1) on EVT_APP_SUSPEND, which does).
   When the menu that was opened over the game closes, screen_stack_close_top sees field_cc == 5 and
   resumes. Called 4 times by screen_stack_handle_event (the screen stack's event handler). Verified against the binary
   under emulation (unicorn, callees stubbed): 417 cases, the same. */
void KHApp::gamePause()
{
  pause(0);
}

/* ==== 0x0010EA64  (file offset 0x0EA64)  app_update ================================================== */
/* GUESS: name. The app's frame (the timer tick, app_tick): times it (lastFrameTime, frameTime from
   aee_GetUpTimeMS; elapsed, at most 200 ms, added to gameTime), then, stopping at the first error (nErr),
   runs the animations' first pass (animations_update with animate 0), the game's objects
   (game_update_objects, with a game), the opening sequence (intro_update, with one), the animations
   (animate 1) and, with a game, the player's carrier, character and camera (game_update_carried_player;
   the binary's tail jump at 0x0010eb68). The binary also stores &nErr where a fifth argument of
   animations_update would go. Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases with the others of its round, the same. */
void KHApp::update()
{
  lastFrameTime = frameTime;
  frameTime = (*g_pHelperFuncs->aee_GetUpTimeMS)();
  elapsed = frameTime - lastFrameTime;
  if (200 < (int32)elapsed)
    elapsed = 200;
  gameTime = gameTime + elapsed;
  if (nErr != 0)
    return;
  animations->update(gameTime, elapsed, 0);
  if (nErr != 0)
    return;
  if (pGame != (void *)0x0) {
    ((Game *)pGame)->updateObjects(gameTime, elapsed);
    if (nErr != 0)
      return;
  }
  if (intro != (Intro *)0x0) {
    intro->update(gameTime, elapsed, &nErr);
    if (nErr != 0)
      return;
  }
  animations->update(gameTime, elapsed, 1);
  if (nErr != 0)
    return;
  if (pGame != (void *)0x0)
    ((Game *)pGame)->updateCarriedPlayer(gameTime, elapsed);
}

/* ==== 0x0010EDEC  (file offset 0x0EDEC)  app_load_level ============================================== */
/* GUESS: name. Starts the level named pBufc4 (the timer tick, app_tick, on a new game, a load or a
   level change): gameTime is 0; with a name, the animations are reset, the old game (game_destroy) and the
   opening sequence (intro_destroy) destroyed and a new game created (game_create, its error in nErr).
   Error 0x1F5 opens the menu 0x6F (screen_stack_handle_event on the app's screens) and is cleared; without an error the
   scene's animations are added (animations_set_scene, the World pObj6c), run once (animations_update, time
   0) and the game set up (game_setup); with one the new game, if any, is destroyed, nErr is 0x100 and
   there is no game. Either way the music stops (app_context_stop_music). Last, without an error, the app
   resumes (app_resume; the binary's tail jump at 0x0010eef4). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
void KHApp::loadLevel()
{
  Game *game;

  gameTime = 0;
  if (pBufc4 != (char *)0x0) {
    if (animations != (Animations *)0x0)
      animations->reset();
    if (pGame != (void *)0x0) {
      delete ((Game *)pGame);
      pGame = 0;
    }
    if (intro != (Intro *)0x0) {
      delete intro;
      intro = (Intro *)0x0;
    }
    game = new Game(pBufc4, &nErr);
    pGame = game;
    if (nErr == 0x1f5) {
      screens->handleEvent(0x6f);
      nErr = 0;
    }
    if (nErr == 0) {
      animations->setScene(pObj6c);
      animations->update(0, 0, 1);
      if (nErr == 0)
        ((Game *)pGame)->setup(&nErr);
    }
    else {
      if (game != (Game *)0x0)
        delete game;
      nErr = 0x100;
      pGame = 0;
    }
    context->stopMusic();
  }
  if (nErr == 0)
    resume();
}

/* ==== 0x0011E154  (file offset 0x1E154)  app_resume ================================================== */
/* GUESS: name and what it does. Ends a status message state (field_cc 5): when the game and the app's HUD
   are there, clears that screen (screen_clear), freezes the held keys and shows one of two messages
   (app_context_run_object_script), keeping state 5 when the app was suspended and the player's health is
   above 0; then restarts the app's 0x28 ms timer (app_tick). Reached by tail jumps: from
   thunk_app_resume (screen_stack_close_top), app_load_level and kh_OnKey. Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
void KHApp::resume()
{
  int32 state = 0;
  PFNNOTIFY timer;

  if (field_cc == 5 && pGame != (void *)0x0 && hud != (Hud *)0x0) {
    ((Screen *)hud)->clear();
    (*(Character **)((int32)pGame + 0x1f8))->freezeHeldKeys();
    /* float_compare_greater compares two floats and leaves the result in the condition flags; the binary
       branches on it (`bls` at 0x0011e1b0), which is the test written after the comma */
    if (bSuspended != 0 &&
        ((progress->health > 0))) {
      context->runObjectScript(0x21BF9442, 0x3C5A569E);
      state = 5;
    }
    else
      context->runObjectScript(0x21BF9442, 0x1FEB4DB8);
  }
  field_cc = state;
  frameTime = lastFrameTime = (*g_pHelperFuncs->aee_GetUpTimeMS)();
  timer = (PFNNOTIFY)((int32)KHApp::tick);   /* app_tick */
  a.m_pIShell->CancelTimer(timer, this);
  a.m_pIShell->SetTimer(0x28, timer, this);
  bSuspended = 0;
}

/* ==== 0x0012056C  (file offset 0x2056C)  app_pause =================================================== */
/* GUESS: name. Marks the game paused (KHApp.field_cc = 5; screen_stack_close_top resumes on it) and, with
   `cancelTimer`, cancels the app's 0x28 ms tick (ISHELL_CancelTimer of app_tick; the binary's tail
   jump at 0x00120590, so its result is returned). kh_HandleEvent passes 1 on EVT_APP_SUSPEND, game_pause
   0. Without the cancel r0 is left as 5. Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases with the others of its round, the same. */
int32 KHApp::pause(int32 cancelTimer)
{
  field_cc = 5;
  if (cancelTimer == 0)
    return 5;
  return a.m_pIShell->CancelTimer((PFNNOTIFY)((int32)KHApp::tick), this);
}

/* ==== 0x001242B4  (file offset 0x242B4)  app_tick ==================================================== */
/* GUESS: name. The app's timer tick (ISHELL_SetTimer's callback: it sets itself again each time). First
   the request in field_cc: 1 back to the opening (animations_reset, the game destroyed, a new opening at
   the title, intro_create 1, with the error 263 when out of memory, then animations_set_scene and
   intro_start), 2 a new game (screen_stack_close_all, progress_new_game, app_load_level), 3 the next level
   (progress_save with no name, app_load_level, and the summary, menu event 0x75, when summaryPending), 4 a
   save ("savegame.dat"; the object 0x21BF9442's script 0x38618576 when it worked, 0x262EA0D8 when not), 7
   a saved game (progress_load), 0xd quit (CloseApplet, the binary's tail jump at 0x0012464c; nothing else
   runs), 0xe / 0xf / 0x10 the "Loading" line (TEXT_LOADING, centred near the bottom of the top screen,
   light grey for 0x10, no soft keys) before 2 / 3 / 7 on the next tick; 1 and 4 clear it. With no request
   left the frame runs (app_update). An error (nErr) is shown instead of drawing (kh_show_error, a tail
   jump at 0x00124508). Unless the top screen is framed, the World is rendered (Render) - after clearing
   the HUD screen in a cinematic (screen_clear) - and the screen bitmap filled (FillRect, rop 7); the top
   screen is drawn. The backlight is kept on every 250 ms (field_ac), the next tick set 40 ms after this
   one started, at least field_8c (SetTimer), and the display updated (Update, the binary's tail jump at
   0x00124600). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the
   same. */
void KHApp::tick(KHApp *app)
{
  Screen *top;
  uint32 start;
  uint32 now;
  int32 delay;
  int32 state;

  start = (*g_pHelperFuncs->aee_GetUpTimeMS)();
  state = app->field_cc;
  if (state != 0) {
    if (state == 1) {   /* back to the opening */
      app->animations->reset();
      if (app->pGame != (void *)0x0) {
        delete ((Game *)app->pGame);
        app->pGame = 0;
      }
      if (app->intro != (Intro *)0x0)
        delete app->intro;
      app->intro = new Intro(1, &app->nErr);
      if (app->intro == (Intro *)0x0)
        app->nErr = INTEGER_263;
      else if (app->nErr == 0) {
        app->animations->setScene(app->pObj6c);
        app->intro->start();
        app->field_cc = 0;
      }
    }
    else if (state == 2) {   /* a new game */
      app->screens->closeAll();
      app->progress->newGame();
      app->loadLevel();
    }
    else if (state == 3) {   /* the next level */
      app->progress->save((const char *)0x0);
      app->loadLevel();
      if (app->progress->summaryPending != 0)
        app->screens->handleEvent(0x75);
    }
    else if (state == 4) {   /* a save */
      app->context->runObjectScript(0x21BF9442, app->progress->save(STRING_SAVEGAME_DOT_DAT) == 0 ?
                                    0x38618576 : 0x262EA0D8);
      app->field_cc = 0;
    }
    else if (state == 7) {   /* a saved game */
      app->screens->closeAll();
      app->progress->load((const char *)0x0);
      app->loadLevel();
    }
    else if (state == 0xd) {   /* quit: the binary's tail jump at 0x0012464c */
      app->a.m_pIShell->CloseApplet(0);
      return;
    }
    else if (state == 0xe || state == 0xf || state == 0x10) {   /* "Loading" first, then 2, 3 or 7 */
      top = (Screen *)app->screens->topScreen();
      if (top != (Screen *)0x0) {
        top->setSoftKey(1, 0, 0);
        top->setSoftKey(2, 0, 0);
        top->addChild((UIElement *)new TextLine(((UIElement *)top)->rect->dx / 2, ((UIElement *)top)->rect->dy - 10, 0, 0, (int32 *)app->screens, TEXT_LOADING, 9), 0);
        if (app->field_cc == 0x10)
          ((UIElement *)top)->primaryColor = COLOR_LIGHT_GREY;
        top->render();
      }
      state = app->field_cc;
      if (state == 0xe)
        app->field_cc = 2;
      else if (state == 0xf)
        app->field_cc = 3;
      else if (state == 0x10)
        app->field_cc = 7;
    }
  }
  if (app->field_cc == 0)
    app->update();
  if (app->nErr != 0) {
    kh_show_error(app, app->nErr);   /* the binary's tail jump at 0x00124508 */
    return;
  }
  top = (Screen *)app->screens->topScreen();
  if (top == (Screen *)0x0 || top->framed == 0) {
    if (top != (Screen *)0x0 && top->kind == SCREEN_HUD && app->hud->cinematic == 1)
      app->hud->clear();
    app->pSwerveTarget->Render(app->pObj6c);
    app->pScreenDIB->FillRect(&app->rcView, 0, AEE_RO_TRANSPARENT);
  }
  if (top != (Screen *)0x0)
    top->render();
  now = (*g_pHelperFuncs->aee_GetUpTimeMS)();
  if ((int32)(now - app->field_ac) > 0xfa) {
    app->a.m_pIDisplay->Backlight(1);
    app->field_ac = now;
  }
  delay = 0x28 - (int32)(now - start);
  if (app->field_8c > delay)
    delay = app->field_8c;
  app->a.m_pIShell->SetTimer(delay, (PFNNOTIFY)((int32)KHApp::tick), app);
  app->a.m_pIDisplay->Update(1);   /* the binary's tail jump at 0x00124600 */
}

