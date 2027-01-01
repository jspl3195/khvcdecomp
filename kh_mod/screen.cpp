/* screen.cpp - Screen */
#include "kh_mod.hpp"

/* ==== 0x001052DC  (file offset 0x052DC)  screen_resume_nothing ======================================= */
/* GUESS: name. The resume method (vtable slot 8, +0x20) of the plain screen class (VTABLE_00101700, made
   by screen_create): screen_stack_open calls it when the screen is pushed, screen_stack_close_top when it
   is the top again; for this class it does nothing (`bx lr`, 0x001052dc). The game screen's
   (VTABLE_0010165C) is hud_resume. Ghidra has no function here (only reached through the vtable); written
   from its disassembly. Verified against the binary under emulation (unicorn, callees stubbed): 537 cases,
   the same. */
void Screen::resume()
{
  return;
}

/* ==== 0x00105DC8  (file offset 0x05DC8)  screen_destroy ============================================== */
/* GUESS: name. The plain screen's destructor (vtable slot 0 of VTABLE_00101700; the HUD's ends with it):
   frees its soft key entries and ends with the base destructor (the binary's tail jump at 0x00105de0;
   Ghidra had run on into ui_element_destroy's code). Verified against the binary under emulation (unicorn,
   callees stubbed): 3,000 cases with the others of its round, the same. */
Screen::~Screen()
{
  operator delete[](softKeys);
}

/* ==== 0x00106E44  (file offset 0x06E44)  screen_draw ================================================= */
/* GUESS: name. The plain screen's draw method (VTABLE_00101700 slot 4): a framed screen (screen_create's
   `framed`, the menus' dialogs) paints a window behind its elements, three rectangles cleared with
   IGraphics' background colour (ClearRectBg): the whole screen in purple grey, then, above the bottom 15%
   of the display height, a grey lilac border 2% of the display width in from the screen's sides and top,
   and 2% further in the window itself in frameFillColor (pale lavender from screen_create). An unframed
   screen draws nothing. The rectangle is a heap copy of the screen's. `display` is not read. Ends in a tail
   jump to helper_free (0x00106f9c).
   FIXED (GAME_BUGS.md, "The framed screen's draw method checks its allocation only for the copy"): the
   binary skipped only the memcpy when the allocation failed and then wrote through the pointer. Here
   nothing is drawn then. Differs from the binary since (only when out of memory). */
void Screen::draw(IDisplay *display, IGraphics *graphics)
{
  ScreenStack *stack = (ScreenStack *)owner;
  AEERect *frame;
  int16 border;
  int16 window;

  if (framed == 0)
    return;
  frame = (AEERect *)operator new[](8);
  if (frame == (AEERect *)0x0)
    return;
  memcpy(frame,rect,8);
  stack->graphicsSetColor(graphics, COLOR_PURPLE_GREY, 3);
  graphics->ClearRectBg(frame);
  frame->dy -= (int16)stack->scale(150, 1);    /* the bottom 15% of the display */
  border = (int16)stack->scale(20, 2);         /* 2% of the display width */
  window = (int16)stack->scale(20, 2);
  frame->x += border;
  frame->y += border;
  frame->dx -= border * 2;
  frame->dy -= border * 2;
  stack->graphicsSetColor(graphics, COLOR_GREY_LILAC, 3);
  graphics->ClearRectBg(frame);
  frame->x += window;
  frame->y += window;
  frame->dx -= window * 2;
  frame->dy -= window * 2;
  stack->graphicsSetColor(graphics, frameFillColor, 3);
  graphics->ClearRectBg(frame);
  operator delete[](frame);                           /* the binary's tail jump (0x00106f9c) */
  return;
}

/* ==== 0x0010872C  (file offset 0x0872C)  screen_handle_key_nothing =================================== */
/* GUESS: name. The plain screen's own key handler (vtable slot 2 of VTABLE_00101700): returns 0, "not
   handled" (`mov r0, #0; bx lr`), so screen_handle_key goes on to the soft keys and the focused element.
   The same code as ui_element_handle_key_nothing (0x00108734), a second copy for this class. Ghidra has no
   function here (only reached through the vtable); written from its disassembly. Verified against the
   binary under emulation (unicorn, callees stubbed): 959 cases, the same. */
int32 Screen::handleKey(int32 eventCode, int32 keyCode, int32 keyParameter)
{
  return 0;
}

/* ==== 0x0010873C  (file offset 0x0873C)  screen_handle_key =========================================== */
/* GUESS: names. A screen's key handling: the screen's own handler first (vtable slot 2); then the player's
   two soft keys (Progress.softKeys, the left and the right one) send the event of the screen's first or
   second soft key entry to the screen stack (screen_stack_handle_event) and count as handled; a first entry whose event
   is -2 instead passes SELECT to the focused element (not counted as handled); any other key goes to the
   focused element (its slot 2: ui_element_handle_key, text_box_handle_key, ...), whose result is returned.
   Called by screen_stack_handle_key for the top screen. Verified against the binary under emulation
   (unicorn, callees stubbed): 995 cases, the same. */
int32 Screen::dispatchKey(int32 eventCode, int32 keyCode, int32 keyParameter)
{
  int32 handled;
  int32 event;
  UIElement *softKey;

  handled = handleKey(eventCode, keyCode, keyParameter);
  if (handled != 0)
    return handled;
  if (app->progress->softKeys[0] == keyCode) {
    softKey = softKeys[0];
    if (softKey == (UIElement *)0x0)
      return 0;
    if (((MenuItem *)softKey)->selectEvent == -2) {
      if (focus != (UIElement *)0x0)
        focus->handleKey(eventCode, AVK_SELECT, keyParameter);
      return 0;
    }
    event = ((MenuItem *)softKey)->selectEvent;
  }
  else if (app->progress->softKeys[1] == keyCode) {
    softKey = softKeys[1];
    if (softKey == (UIElement *)0x0)
      return 0;
    event = ((MenuItem *)softKey)->selectEvent;
  }
  else {
    if (focus == (UIElement *)0x0)
      return 0;
    return focus->handleKey(eventCode, keyCode, keyParameter);
  }
  ((ScreenStack *)owner)->handleEvent(event);
  return 1;
}

/* ==== 0x00109A10  (file offset 0x09A10)  screen_set_soft_key ========================================= */
/* GUESS: names. Sets a screen's soft key `slot` (1 or 2, Screen.softKeys[slot - 1]): the old one is
   removed and destroyed (ui_element_remove_child); with a `textId`, a new one (menu_item_create,
   MENU_ITEM_SOFT_KEY, enabled, not checked) captioned `textId` and sending `selectEvent` (-1: none) is
   added: 330 x 90 (scaled to the display, screen_stack_scale) at the bottom, 20 in from the edges, slot 1
   on the left and 2 on the right, or the other way round when the player's first soft key is AVK_SOFT2
   (Progress.softKeys). The menus (screen_stack_handle_event) set theirs with it, the script's addSoftkey /
   removeSoftkey the HUD's. r0 is left as ui_element_add_child or the remove leaves it; no caller reads it.
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void Screen::setSoftKey(int32 slot, int32 textId, int32 selectEvent)
{
  ScreenStack *stack = (ScreenStack *)owner;
  UIElement *key;
  int32 width;
  int32 height;
  int32 marginX;
  int32 marginY;
  int32 left;
  int32 right;

  if (softKeys[slot - 1] != (UIElement *)0x0) {
    removeChild(softKeys[slot - 1]->id, 1);
    softKeys[slot - 1] = (UIElement *)0x0;
  }
  if (textId == 0)
    return;
  width = (int32)stack->scale(330, 2);
  height = (int32)stack->scale(90, 1);
  marginX = (int32)stack->scale(20, 2);
  marginY = (int32)stack->scale(20, 1);
  left = marginX;
  right = rect->dx - marginX - width;
  if (app->progress->softKeys[0] == AVK_SOFT2) {   /* the soft keys swapped */
    left = right;
    right = marginX;
  }
  key = new MenuItem(slot == 1 ? left : right, rect->dy - marginY - height, width, height, owner, MENU_ITEM_SOFT_KEY, selectEvent, 1);
  softKeys[slot - 1] = key;
  ((MenuItem *)key)->label->setTextId(textId);
  addChild(softKeys[slot - 1], 0);
}

/* ==== 0x0010BD7C  (file offset 0x0BD7C)  screen_create =============================================== */
/* GUESS: names. The plain screen's constructor (VTABLE_00101700; 0x48 bytes, allocated when `screen` is 0;
   returns 0 when out of memory): a UI element covering the display (ScreenStack.rect's size), owned by the
   stack, with the app, no focus, two empty soft key entries (their 8-byte block's malloc is not checked)
   and, when `framed` is set, a window frame drawn by screen_draw with frameFillColor (COLOR_PALE_LAVENDER)
   inside. The menu handler screen_stack_handle_event makes its pages (0) and dialogs (1) with it; the HUD's constructor
   hud_create builds on it. Verified against the binary under emulation (unicorn, callees stubbed): 833
   cases, the same. */
Screen::Screen(ScreenStack *stack, uint8 framed) : UIElement(0,0,stack->rect->dx,stack->rect->dy,(int32 *)stack)   /* 0x48 bytes */
{
  app = stack->app;
  focus = (UIElement *)0x0;
  this->framed = framed;
  softKeys = (UIElement * *)operator new[](8);
  softKeys[0] = (UIElement *)0x0;
  softKeys[1] = (UIElement *)0x0;
  kind = SCREEN_PLAIN;
  frameFillColor = COLOR_PALE_LAVENDER;
}

/* ==== 0x0010EA00  (file offset 0x0EA00)  screen_clear ================================================ */
/* GUESS: name. Clears a screen's rectangle to black: copies the rectangle (8 bytes, helper_malloc_2 and
   memcpy), sets the screen stack's IGraphics background to 0 (graphics_set_color, which 3) and fills the
   copy with it (IGraphics ClearRectBg), then frees the copy (the binary's tail jump to helper_free at
   0x0010ea60). The screens are the display's size, so the HUD's covers the whole view; every caller passes
   the HUD (KHApp.hud).
   FIXED (GAME_BUGS.md, "The screen clear does not check its allocation"): in the binary ClearRectBg got no
   rectangle when the allocation failed. Here it then gets the screen's own rectangle. Differs from the
   binary since (only when out of memory). */
void Screen::clear()
{
  AEERect *rect = (AEERect *)operator new[](8);

  if (rect != (AEERect *)0x0)
    memcpy(rect,this->rect,8);
  app->screens->graphicsSetColor(app->screens->graphics, 0, 3);
  app->screens->graphics->ClearRectBg(rect != (AEERect *)0x0 ? rect : this->rect);
  operator delete[](rect);
  return;
}

