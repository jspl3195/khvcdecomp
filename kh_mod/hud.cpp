/* hud.cpp - Hud */
#include "kh_mod.hpp"

/* ==== 0x001051D4  (file offset 0x051D4)  hud_resume ================================================== */
/* GUESS: names. The HUD screen's resume method (vtable VTABLE_0010165C slot 8, +0x20; screen_stack_open /
   screen_stack_close_top call it when it is the top screen again): while its key handler has not run
   (keyPressed 0) and the app is paused (KHApp.field_cc 5, set when a menu opens over the game), resumes
   the app (thunk_app_resume), runs the object script 0x21BF9442 with 0x1FEB4DB8
   (app_context_run_object_script) and clears field_cc. Ghidra listed r1 as a second input: kh.mod
   overwrites it before reading it. Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases, the same. */
void Hud::resume()
{
  if (keyPressed != 0 || app->field_cc != 5)
    return;
  app->resume();
  app->context->runObjectScript(0x21BF9442, 0x1FEB4DB8);
  app->field_cc = 0;
}

/* ==== 0x001052E0  (file offset 0x052E0)  hud_show_text =============================================== */
/* GUESS: names. Shows a script text on the HUD in text slot `slot` (0 - 4): the slot is emptied first
   (hud_remove_text), and slots 0 and 1 also empty each other; a text box (text_box_create) of the
   rectangle left, top, right, bottom in the style whose type is the slot (text_style_create; sized to its
   text when top == bottom, style not checked) holds `text` (wide), and slot 0's gets a speech bubble's
   tail pointing at (tailX, tailY) (text_box_set_tail). Returns the box's id as a child of the HUD, 0x2c +
   slot (ui_element_add_child, the binary's tail jump at 0x001053a4). Called by the script's addUIInfo /
   addUIText (script_command_run) and by hud_show_scrolling_text. Verified against the binary under
   emulation (unicorn, callees stubbed): 1,043 cases, the same. */
int32 Hud::showText(AECHAR *text, int32 left, int32 top, int32 right, int32 bottom, int32 tailX, int32 tailY, int32 slot)
{
  TextStyle *style;

  removeText(slot);
  if (slot == 0)
    removeText(1);
  else if (slot == 1)
    removeText(0);
  style = new TextStyle(slot);
  if (top == bottom)
    style->autoSize = 1;
  texts[slot] = new TextBox(left, top, right - left, bottom - top, owner, style);
  texts[slot]->setText(text, 0);
  if (slot == 0)
    texts[0]->setTail(tailX, tailY);
  return addChild((UIElement *)texts[slot], slot + 0x2c);
}

/* ==== 0x00105538  (file offset 0x05538)  hud_show_scrolling_text ===================================== */
/* GUESS: names. Shows a text across the whole width, as tall as its text (hud_show_text with 0, 0,
   devInfo.cxScreen, 0), in slot `slot`, and makes it scroll: its scrolling flag set, its speed its content
   height / 500.0 and its position its box's top (floats). Used by the script's addUIText with a top of -2
   (slot 0 or 1), by another script command for a place name text (slot 2) and by progress_add_munny (slot
   3, for 2 s: messageTime). Verified against the binary under emulation (unicorn, callees stubbed): 3,000
   cases with the others of its round, the same. */
void Hud::showScrollingText(AECHAR *text, int32 slot)
{
  showText(text, 0, 0, app->devInfo.cxScreen, 0, 0, 0, slot);
  scrolling[slot] = 1;
  scrollSpeeds[slot] = ((float)(texts[slot]->getContentHeight()) / FLOAT_500);
  scrollPositions[slot] = (float)(((UIElement *)texts[slot])->rect->y);
}

/* ==== 0x001056D0  (file offset 0x056D0)  hud_show_loading ============================================ */
/* GUESS: names. The HUD (KHApp.hud) shows its "loading" text (the hidden child 900 its constructor
   hud_create makes, text 0x254DA109) and takes `color` (0xRRGGBB) as its primary colour, the old one kept
   in savedColor; then it is drawn (the binary's tail jump to ui_element_draw, 0x001056e8), whose result it
   returns. The level script's "LOADING r g b"; hud_hide_loading ("!LOADING") undoes it. The text is tested
   first, which the binary does not do (GAME_BUGS.md, "The screen clear does not check its allocation", the
   HUD's "loading" text). */
int32 Hud::showLoading(uint32 color)
{
  if (loadingText != (UIElement *)0x0)
    loadingText->visible = 1;
  savedColor = primaryColor;
  primaryColor = color;
  return render();   /* the binary's tail jump (0x001056e8) */
}

/* ==== 0x00105C5C  (file offset 0x05C5C)  hud_destroy ================================================= */
/* GUESS: name. The HUD's destructor (vtable slot 0 of VTABLE_0010165C): releases the player's and the
   target's gauge icons and ends with the screen's destructor (the binary's tail jump at 0x00105c94).
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of
   its round, the same. */
Hud::~Hud()
{
  if (playerIcon != (IImage *)0x0)
    playerIcon->Release();
  if (targetIcon != (IImage *)0x0)
    targetIcon->Release();
}

/* ==== 0x00106398  (file offset 0x06398)  hud_draw ==================================================== */
/* GUESS: names. The HUD's draw method (slot 4 of VTABLE_0010165C), only while a game runs. Every 350 ms
   (aee_GetUpTimeMS against blinkTime, which moves on by 350 a frame, so it catches up a frame at a time
   after a pause) blinkOn flips. Unless the HUD is cinematic (hud_set_cinematic) or the game's float +0x210
   is not 0, it draws: the MP as five 45 degree slices of a disc of radius 19, 25 pixels in from the HUD's
   far corner (HUD_MAGIC_ARC; start angles 135, 90, 45, 0 and -45), blue for the points left and black from
   progress magicPoints on; the player's gauge (hud_draw_gauge, right; a health between 0 and 1 shows as
   1); and, in a combat or boss region, the target's gauge (left). Then it moves the texts that scroll
   (hud_show_scrolling_text) by the frame's elapsed time times their speed: in while above the top, out
   once `leaving` is set (slot 3, the munny message, when its messageTime runs out). A text that has
   scrolled out (its bottom above the screen) is removed. Written from the disassembly (0x00106398 -
   0x0010672c).
   FIXED (GAME_BUGS.md, "A scrolled-out HUD text is never removed"): the binary tested the box's height
   minus its y below 0 (0x001066fc - 0x0010671c), which never holds for a box moving up. Here the test is
   y + height below 0. Differs from the binary since. */
void Hud::draw(IDisplay *display, IGraphics *graphics)
{
  AEEArc arc;                     /* [sp] */
  Progress *progress;
  Character *player;
  TextBox *box;
  int32 health;
  uint32 maximum;
  uint32 fullScale;
  uint32 low;
  float step;
  int16 y;
  int32 dy;
  int32 i;

  if (app->pGame == (void *)0x0)
    return;
  if ((*g_pHelperFuncs->aee_GetUpTimeMS)() - (uint32)blinkTime > 350) {
    blinkOn = blinkOn > 1 ? 0 : (uint8)(1 - blinkOn);
    blinkTime += 350;
  }
  if (cinematic == 0 &&
      app->pGame->fadeAlpha == 0) {
    if (showMagicPoints != 0) {
      graphics->SetFillMode(1);
      ((ScreenStack *)owner)->graphicsSetColor(graphics, COLOR_ROYAL_BLUE, 2);
      ((ScreenStack *)owner)->graphicsSetColor(graphics, 0xff000000, 1);
      memcpy(&arc,(void *)HUD_MAGIC_ARC,10);
      arc.cx = rect->dx - 25;
      arc.cy = rect->dy - 25;
      arc.r = 19;
      for (i = 0; i < 5; i++) {
        if (app->progress->magicPoints == i)
          ((ScreenStack *)owner)->graphicsSetColor(graphics, 0xff000000, 2);
        arc.startAngle = (int16)(135 - i * 45);
        graphics->DrawArc(&arc);
      }
    }
    if (showPlayerGauge != 0) {
      progress = app->progress;
      if (((progress->health > 0)) &&
          ((progress->health < 1.0f)))
        health = 1;
      else
        health = (int32)progress->health;
      progress = app->progress;
      low = (int32)progress->lowHealth;
      fullScale = (int32)progress->gaugeFullHealth;
      maximum = (int32)progress->maximumHealth;
      drawGauge(graphics, 1, health, (int32)maximum, (int32)fullScale, (int32)low);
    }
    player = ((Game *)app->pGame)->character;
    if ((player->combatRegion != (CombatRegion *)0x0 ||
         player->bossCombatRegion != (BossCombatRegion *)0x0) &&
        showTargetGauge != 0 && targetMaximumHealth > 0)
      drawGauge(graphics, 0, targetHealth, targetMaximumHealth, targetMaximumHealth, targetLowHealth);
  }
  for (i = 0; i < 5; i++) {
    if (texts[i] == (TextBox *)0x0)
      continue;
    if (i == 3 && messageTime > 0 &&
        (messageTime -= (int32)app->elapsed) <= 0) {
      scrolling[3] = 0;
      leaving[3] = 1;
    }
    step = ((float)((int32)app->elapsed) * scrollSpeeds[i]);
    if (scrolling[i] != 0) {
      box = texts[i];
      if (((UIElement *)box)->rect->y < 0) {
        scrollPositions[i] = (scrollPositions[i] + step);
        y = ((UIElement *)box)->rect->y;
        dy = (int32)(scrollPositions[i] - (float)y);
        if (y + dy > 0)           /* not past the top */
          dy = -y;
        box->moveBy((int16)dy);
      }
    }
    else if (leaving[i] == 1) {
      scrollPositions[i] = (scrollPositions[i] - step);
      box = texts[i];
      dy = (int32)(scrollPositions[i] - (float)(((UIElement *)box)->rect->y));
      box->moveBy((int16)dy);
      if (((UIElement *)texts[i])->rect->y + ((UIElement *)texts[i])->rect->dy < 0) {
        leaving[i] = 0;
        removeText(i);
      }
    }
  }
  return;
}

/* ==== 0x001077D0  (file offset 0x077D0)  hud_draw_gauge ============================================== */
/* GUESS: names. Draws one of the HUD's two health gauges, 25 pixels in from the HUD's bottom-left corner
   (`side` 0, the target's) or bottom-right corner (1, the player's): a ring of radius 13 around a round
   icon that goes on as a bar. Lengths are in units, 80 for `fullScale`: the first 52 are the ring (270
   degrees; from 180 degrees clockwise on the right, from 0 counter-clockwise on the left, so the two
   mirror each other), the rest the bar, away from the ring. The track (`maximum` long) is drawn black; the
   value on it in green, or in red when it is below `lowThreshold`, and then only while the HUD's blink is
   on (blinkOn, flipped every 350 ms by hud_draw), with a black hub of radius 7 (DATA_AT_00127A78) that
   leaves a ring. Last the icon is drawn in the hub: the heart (playerIcon) or the Heartless face
   (targetIcon). Called by the HUD's draw method hud_draw for the player (Progress health, maximumHealth,
   gaugeFullHealth, lowHealth) and for the target (the Hud's target fields). Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void Hud::drawGauge(IGraphics *graphics, int32 side, int32 value, int32 maximum, int32 fullScale, int32 lowThreshold)
{
  int32 owner = (int32)this->owner;
  int16 cx = side == 0 ? 25 : rect->dx - 25;
  int16 cy = rect->dy - 25;
  int32 trackLength;
  int32 valueLength;
  int32 sweep;
  uint32 colour;
  AEEArc ring;
  AEERect bar;
  AEECircle hub;
  IImage *icon;

  trackLength = (int32)((maximum * 80) / fullScale);
  valueLength = (int32)((value * 80) / fullScale);
  graphics->SetFillMode(1);
  ((ScreenStack *)owner)->graphicsSetColor(graphics, 0xff000000, 1);
  ((ScreenStack *)owner)->graphicsSetColor(graphics, 0xff000000, 2);
  sweep = INTEGER_270;
  if (trackLength <= 52)
    sweep = (int32)((INTEGER_270 * trackLength) / 52);
  ring.cx = cx;
  ring.cy = cy;
  ring.r = 13;
  ring.startAngle = side != 0 ? 180 : 0;
  ring.arcAngle = (int16)(side != 0 ? -sweep : sweep);
  graphics->DrawArc(&ring);
  if (trackLength > 52) {                       /* the track's bar */
    memcpy(&bar,(void *)DATA_AT_00127A7E,8);    /* {0, 0, 0, 7} */
    bar.x = side == 0 ? cx + 1 : cx - (trackLength - 52);
    bar.y = cy + 7;
    bar.dx = (int16)(trackLength - 52);
    graphics->DrawRect(&bar);
  }
  if (value >= lowThreshold || blinkOn != 0) {
    colour = value >= lowThreshold ? COLOR_GREEN : COLOR_RED;
    ((ScreenStack *)owner)->graphicsSetColor(graphics, colour, 2);
    sweep = INTEGER_270;
    if (valueLength <= 52)
      sweep = (int32)((INTEGER_270 * valueLength) / 52);
    ring.arcAngle = (int16)(side != 0 ? -sweep : sweep);
    graphics->DrawArc(&ring);
    if (valueLength > 52) {                     /* the value's bar, inside the track's */
      memcpy(&bar,(void *)DATA_AT_00127A86,8);  /* {0, 0, 0, 5} */
      bar.x = side == 0 ? cx : cx - (valueLength - 52) + 1;
      bar.y = cy + 8;
      bar.dx = (int16)(valueLength - 52);
      ((ScreenStack *)owner)->graphicsSetColor(graphics, colour, 1);
      graphics->DrawRect(&bar);
    }
    ((ScreenStack *)owner)->graphicsSetColor(graphics, 0xff000000, 1);
    ((ScreenStack *)owner)->graphicsSetColor(graphics, 0xff000000, 2);
    hub = *(const AEECircle *)DATA_AT_00127A78; /* {0, 0, 7} */
    hub.cx = cx;
    hub.cy = cy;
    graphics->DrawCircle(&hub);
  }
  icon = side == 0 ? targetIcon : playerIcon;
  if (icon != (IImage *)0x0)
    icon->Draw(cx - 7, cy - 7);
  return;
}

/* ==== 0x00108414  (file offset 0x08414)  hud_handle_key ============================================== */
/* GUESS: names. The HUD screen's key handler (vtable VTABLE_0010165C slot 2, +0x08; `eventCode` is not
   read). While the app is paused (KHApp.field_cc 5) only key 0xE021 (AVK_0) counts: it opens the menu 6
   (screen_stack_handle_event on the app's screens) and returns 1. Otherwise a soft key (Progress.softKeys) whose entry
   is empty (Screen.softKeys) only marks keyPressed (hud_resume reads it), returning 0; with a text in slot
   0 (texts[0]) the Action key (controls[4]) or AVK_SELECT (0xE035) scrolls it down (text_box_scroll_down)
   and, at its end, removes it (hud_remove_text); the Status key (controls[5]) opens the menu 1 (the
   screen's owner, UIElement.owner; screen_stack_handle_event). Returns 1 when the key was used, else 0. Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round,
   the same. */
int32 Hud::handleKey(int32 eventCode, int32 keyCode, int32 keyParameter)
{
  KHApp *app;
  Progress *progress;

  app = this->app;
  if (app->field_cc == 5) {
    if (keyCode != 0xe021)
      return 0;
    app->screens->handleEvent(6);
    return 1;
  }
  progress = app->progress;
  if ((progress->softKeys[0] == keyCode && softKeys[0] == (UIElement *)0x0) ||
      (progress->softKeys[1] == keyCode && softKeys[1] == (UIElement *)0x0)) {
    keyPressed = 1;
    return 0;
  }
  if (texts[0] != (TextBox *)0x0 && (progress->controls[4] == keyCode || keyCode == 0xe035)) {
    if (texts[0]->scrollDown() == 0)
      removeText(0);
    return 1;
  }
  if (progress->controls[5] != keyCode)
    return 0;
  ((ScreenStack *)owner)->handleEvent(1);
  return 1;
}

/* ==== 0x001092C0  (file offset 0x092C0)  hud_remove_text ============================================= */
/* GUESS: names. Removes the HUD's text in slot `slot` (0 - 4): when there is one, it is removed from the
   HUD's children and destroyed (ui_element_remove_child), the slot's text, scrolling and leaving flags and
   scroll speed cleared (not its scroll position) and the HUD cleared (screen_clear). Ghidra had listed r3
   as an input. Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the
   same. */
void Hud::removeText(int32 slot)
{
  if (texts[slot] == (TextBox *)0x0)
    return;
  removeChild(((UIElement *)texts[slot])->id, 1);
  texts[slot] = (TextBox *)0x0;
  scrolling[slot] = 0;
  leaving[slot] = 0;
  scrollSpeeds[slot] = 0;
  clear();
}

/* ==== 0x00109368  (file offset 0x09368)  hud_hide_loading ============================================ */
/* GUESS: names. Undoes hud_show_loading: hides the HUD's "loading" text, puts its primary colour back and
   clears its rectangle (screen_clear, the binary's tail jump at 0x0010937c). The level script's
   "!LOADING". The text is tested first, which the binary does not do (GAME_BUGS.md, "The screen clear does
   not check its allocation", the HUD's "loading" text). */
void Hud::hideLoading()
{
  if (loadingText != (UIElement *)0x0)
    loadingText->visible = 0;
  primaryColor = savedColor;
  clear();          /* the binary's tail jump (0x0010937c) */
}

/* ==== 0x00109940  (file offset 0x09940)  hud_set_cinematic =========================================== */
/* GUESS: name. Sets the HUD's screen mode (Hud.cinematic: the script's setScreenMode, CINEMATIC or not; 0
   when the menus or a level reset it) and lays the app's view (KHApp.rcView) out for it: 0 the whole
   screen bitmap; 1 letterboxed, the screen's width and width / 1.1 high (int_to_double, double_divide,
   double_to_int), centred vertically; any other mode keeps the view. The screen is then cleared and the
   Graphics3D bound again (app_context_bind_screen; the binary's tail jump at 0x001099d0). hud_draw draws
   no gauges while it is set. Verified against the binary under emulation (unicorn, callees stubbed): 3,000
   cases with the others of its round, the same. */
void Hud::setCinematic(int32 cinematic)
{
  this->cinematic = cinematic;
  if (cinematic == 0) {
    app->rcView.x = 0;
    app->rcView.y = 0;
    app->rcView.dx = app->pScreenDIB->cx;
    app->rcView.dy = app->pScreenDIB->cy;
  }
  else if (cinematic == 1) {
    app->rcView.dx = app->pScreenDIB->cx;
    app->rcView.dy =
         (int16)(int32)((double)app->pScreenDIB->cx / DOUBLE_1_POINT_1);
    app->rcView.x = 0;
    app->rcView.y =
         (int16)(((int32)app->pScreenDIB->cy - app->rcView.dy) / 2);
  }
  clear();
  app->context->bindScreen();
}

/* ==== 0x0010AA8C  (file offset 0x0AA8C)  hud_create ================================================== */
/* GUESS: names. The HUD's constructor (its 0xe4 bytes allocated when `hud` is 0; 0 when out of memory): a
   plain unframed screen (screen_create) of kind SCREEN_HUD with the HUD's vtable (VTABLE_0010165C:
   hud_draw), its blink clock started, no key pressed yet, the target's low-health threshold from the
   progress, the MP and the player's gauge shown, the target's hidden, its five text slots empty (their
   scroll speeds are not cleared: BREW's MALLOC zeroes them), the two gauge icons "kh.bar" 5001 and 5002
   (IShell LoadResObject; IImage SetParm 3, 7: IPARM_ROP (GUESS), AEE_RO_TRANSPARENT), its hidden "loading"
   text in the middle (text_line_create, child 900) and the full view (hud_set_cinematic 0).
   Made for each level by game_create (KHApp.hud).
   FIXED (GAME_BUGS.md, "The screen clear does not check its allocation", the HUD's "loading" text): the
   binary added and hid the text line without testing it. Here a missing one is passed over. Differs from
   the binary since (only when out of memory). */
Hud::Hud(ScreenStack *stack) : Screen(stack,0)   /* 0xe4 bytes */
{
  int32 i;

  blinkTime = (int32)(*g_pHelperFuncs->aee_GetUpTimeMS)();
  keyPressed = 0;
  blinkOn = 1;
  kind = SCREEN_HUD;
  targetLowHealth = (int32)app->progress->lowHealth;
  showMagicPoints = 1;
  showPlayerGauge = 1;
  showTargetGauge = 0;
  for (i = 0; i < 5; i++) {
    texts[i] = (TextBox *)0x0;
    scrolling[i] = 0;
    leaving[i] = 0;
    scrollPositions[i] = 0;
  }
  messageTime = 0;
  playerIcon = (IImage *)stack->app->a.m_pIShell->LoadResObject(STRING_KH_DOT_BAR_00127A98, (uint16)INTEGER_5001, 0);
  targetIcon = (IImage *)stack->app->a.m_pIShell->LoadResObject(STRING_KH_DOT_BAR_00127A98, (uint16)INTEGER_5002, 0);
  if (playerIcon != (IImage *)0x0)
    playerIcon->SetParm(3, AEE_RO_TRANSPARENT, 0);
  if (targetIcon != (IImage *)0x0)
    targetIcon->SetParm(3, AEE_RO_TRANSPARENT, 0);
  loadingText = (UIElement *)new TextLine(rect->dx / 2, rect->dy / 2, 0, 0, (int32 *)app->screens, (int32)TEXT_LOADING, 9);
  if (loadingText != (UIElement *)0x0) {
    addChild(loadingText, 900);
    loadingText->visible = 0;
  }
  setCinematic(0);
}

