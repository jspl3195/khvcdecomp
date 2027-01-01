/* ui_element.cpp - UIElement */
#include "kh_mod.hpp"

/* ==== 0x001054D8  (file offset 0x054D8)  ui_element_add_child ======================================== */
/* GUESS: name. Adds `child` to `parent` under the id `id`. When id is 0 or already in use, the child gets
   the next automatic id instead (-1, -2, ...; parent->nextAutomaticId). Stores the child in the parent's
   children list (list_set_entry), and the id and parent in the child. Returns the id used, or 0 when child
   is the parent itself. Verified against the binary under emulation (unicorn, callees stubbed): 491 cases,
   the same. */
int32 UIElement::addChild(UIElement *child, int32 id)
{
  if (child == this)
    return 0;
  if (id == 0 || children->findEntry(id) != 0)
    id = --nextAutomaticId;
  children->setEntry(id, (int32)child);
  child->id = id;
  child->parent = this;
  return id;
}

/* ==== 0x00105DE4  (file offset 0x05DE4)  ui_element_destroy ========================================== */
/* GUESS: name. The destructor (vtable slot 0) of the base UI element (VTABLE_00101724), which every other
   class's destructor ends with: destroys and frees each child (their own slot 0), frees the child list
   (list_destroy) and the rectangle; the element itself is freed by whoever destroys it. Ghidra has no
   function here (only reached through the vtable and as the tail of screen_destroy / text_box_destroy);
   written from its disassembly (0x00105de4 - 0x00105e40). Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases, the same. */
UIElement::~UIElement()
{
  int32 *child;
  int32 i;

  for (i = 0; (child = (int32 *)children->getEntry(i)) != 0; i++) {
    delete (UIElement *)child;           /* destroy: vtable slot 0 */
  }
  if (children != (UIList *)0x0)
    delete children;
  operator delete[](rect);                     /* the binary's tail jump (0x00105e40) */
}

/* ==== 0x00106FA8  (file offset 0x06FA8)  ui_element_draw_nothing ===================================== */
/* GUESS: name. The draw method (vtable slot 4, +0x10) of the base UI element (VTABLE_00101724): a plain
   element has no content of its own (`bx lr`, 0x00106fa8). ui_element_draw paints its background (when
   hasBackground is set), calls this, draws its children and calls slot 3; screen_stack_handle_event makes plain
   elements (ui_element_create) as containers for rows and buttons. Called with the element's display and
   graphics objects (+0x20 -> +0xc, +0x10; GUESS: display). Ghidra has no function here (only reached
   through the vtable); written from its disassembly. Verified against the binary under emulation (unicorn,
   callees stubbed): 1,516 cases, the same. */
void UIElement::draw(IDisplay *display, IGraphics *graphics)
{
  return;
}

/* ==== 0x00106FAC  (file offset 0x06FAC)  ui_element_update_nothing =================================== */
/* GUESS: name. Vtable slot 1 (+0x04) of every UI class (VTABLE_0010165C - VTABLE_00101724): does nothing
   (`bx lr`, 0x00106fac). In the other classes with these relative vtables slot 1 is the update: the
   enemies' enemy_update(enemy, now, elapsed), called each frame by combat_region_update, and the
   hitspheres' hitsphere_update (VTABLE_00101650), so the UI elements share that base layout (slot 0 the
   destructor, slot 1 the update) and keep the empty update. Nothing in kh.mod calls a UI element's slot 1
   (checked in the binary: the only calls through +0x04 are on enemies, in combat_region_update and
   boss_combat_region_update), so the parameters are what an update gets. Ghidra has no function here (only
   reached through the vtables); written from its disassembly. Verified against the binary under emulation
   (unicorn, callees stubbed): 1,490 cases, the same. */
void UIElement::update(int32 now, int32 elapsed)
{
  return;
}

/* ==== 0x001077CC  (file offset 0x077CC)  ui_element_draw_over_children_nothing ======================= */
/* GUESS: name. The "draw over the children" method (vtable slot 3, +0x0c) of the UI classes that draw
   nothing there (VTABLE_0010165C, VTABLE_001016C0, VTABLE_00101700, VTABLE_00101724): ui_element_draw
   draws an element (slot 4, +0x10), then its children, then calls this with the element's display and
   graphics objects (+0x20 -> +0xc, +0x10; GUESS: display); it does nothing (`bx lr`, 0x001077cc). Ghidra
   has no function here (only reached through the vtables); written from its disassembly. Verified against
   the binary under emulation (unicorn, callees stubbed): 1,525 cases, the same. */
void UIElement::drawOverChildren(IDisplay *display, IGraphics *graphics)
{
  return;
}

/* ==== 0x00107ADC  (file offset 0x07ADC)  ui_element_draw_box ========================================= */
/* GUESS: names. Draws a box with its corners cut `cut` pixels back (an octagon in `rect`), or half of its
   outline, for the menu items (VTABLE_001016E0: menu_item_draw, menu_item_draw_over_children). Its 8
   points, in a 32-byte block from malloc, run clockwise from the lower end of the left side. Mode 1: the
   whole box (DrawPolygon, 8 points, the count from DATA_AT_00127A68), filled with `fillColour` when that
   colour's alpha byte is not 0, outlined in `lineColour` when its alpha byte is not 0, else in
   `fillColour`. Mode 2: the light half of a bevel, up the left side, round the top-left corner and along
   the top (DrawPolyline, 4 points, unfilled, in `lineColour`); mode 3: the dark half, down the right side,
   round the bottom-right corner and along the bottom; the two leave out the top-right and bottom-left
   corners. Any other mode draws nothing. `display` is not read. Written from its disassembly (0x00107adc -
   0x00107d18): Ghidra's listing outlined mode 1 in `fillColour` always.
   FIXED (GAME_BUGS.md, "The menu items' box drawer does not check its allocation"): the binary wrote the
   points into the block without testing it. Here nothing is drawn when the allocation fails. Differs from
   the binary since (only when out of memory). */
void UIElement::drawBox(int32 mode, IDisplay *display, IGraphics *graphics, AEERect *rect, uint32 lineColour, uint32 fillColour, int16 cut)
{
  int16 right = rect->x + rect->dx;
  int16 bottom = rect->y + rect->dy;
  int32 first = 0;
  AEEPoint *points;
  AEEPolygon outline;

  points = (AEEPoint *)(*g_pHelperFuncs->malloc)(0x20);     /* helper[26] (AEEHelperFuncs +0x68) */
  if (points == (AEEPoint *)0x0)
    return;
  points[0].x = rect->x;                        /* the left side's lower end */
  points[0].y = bottom - cut;
  points[1].x = rect->x;
  points[1].y = rect->y + cut;
  points[2].x = rect->x + cut;                  /* the top */
  points[2].y = rect->y;
  points[3].x = right - cut;
  points[3].y = rect->y;
  points[4].x = right;                          /* the right side */
  points[4].y = rect->y + cut;
  points[5].x = right;
  points[5].y = bottom - cut;
  points[6].x = right - cut;                    /* the bottom */
  points[6].y = bottom;
  points[7].x = rect->x + cut;
  points[7].y = bottom;
  if (mode == 1) {
    graphics->SetFillMode((fillColour & 0xff000000) != 0);
    ((ScreenStack *)owner)->graphicsSetColor(graphics, fillColour, 2);
    ((ScreenStack *)owner)->graphicsSetColor(graphics, (lineColour & 0xff000000) != 0 ? lineColour : fillColour, 1);
    outline.len = (int16)DATA_AT_00127A68[0];   /* 8 points */
    outline.pad = 0;
    outline.points = points;
    graphics->DrawPolygon(&outline);
  }
  else if (mode == 2 || mode == 3) {
    if (mode == 3)
      first = 4;
    graphics->SetFillMode(0);
    ((ScreenStack *)owner)->graphicsSetColor(graphics, lineColour, 1);
    outline.len = (int16)DATA_AT_00127A68[2];   /* 4 points (the word at 0x00127A70) */
    outline.pad = 0;
    outline.points = points + first;
    graphics->DrawPolyline(&outline);
  }
  (*g_pHelperFuncs->free)(points);              /* helper[27]; the binary's tail jump (0x00107cb0) */
  return;
}

/* ==== 0x00107D24  (file offset 0x07D24)  ui_element_draw ============================================= */
/* GUESS: name. Draws a UI element and everything in it, when it is visible: its background when it has one
   (hasBackground: its rectangle filled with the secondary colour and outlined with the border colour,
   graphics_set_color with 2 and 1 setting IGraphics' fill and line colours, then SetFillMode and
   DrawRect), then the element itself (vtable slot 4, +0x10), its children in order (recursively), and what
   goes over them (slot 3, +0x0c), both with its screen stack's display and graphics objects; then the
   binary tail-jumps (0x00107e40) to IGraphics Flush. Written from its disassembly (0x00107d24 -
   0x00107e44): Ghidra dropped Flush's argument. Returns Flush's result, or 0 (the visible byte) when not
   visible. Called whenever a screen opens or changes (screen_stack_open, screen_stack_close_top,
   ui_element_handle_key). Verified against the binary under emulation (unicorn, callees stubbed): 3,000
   cases, the same. */
int32 UIElement::render()
{
  ScreenStack *owner = (ScreenStack *)this->owner;
  UIElement *child;
  int32 i;

  if (visible == 0)
    return 0;
  if (hasBackground != 0) {
    owner->graphicsSetColor(owner->graphics, getBorderColor(), 1);
    owner->graphicsSetColor(owner->graphics, getSecondaryColor(), 2);
    owner->graphics->SetFillMode(1);
    owner->graphics->DrawRect(rect);
  }
  draw(owner->display, owner->graphics);
  for (i = 0; (child = (UIElement *)children->getEntry(i)) != (UIElement *)0x0; i++)
    child->render();
  drawOverChildren(owner->display, owner->graphics);
  return owner->graphics->Flush();
}

/* ==== 0x00107EC4  (file offset 0x07EC4)  ui_element_find_child ======================================= */
/* GUESS: name. The child of a UI element (often the current screen) whose id is `id`, or 0: the binary
   loads element->children and tail-jumps to list_find_entry (0x00107ec8). The ids are the screens' own
   numbers for their controls: 400-406 the Controls key pickers, and 45, 200, 201, 300, 500, 600, 700, 800
   and 1000 elsewhere. Verified against the binary under emulation (unicorn, callees stubbed): 476 cases,
   the same. */
int32 UIElement::findChild(int32 id)
{
  return children->findEntry(id);
}

/* ==== 0x00107F58  (file offset 0x07F58)  ui_element_get_border_color ================================= */
/* GUESS: name. Vtable slot 7 (+0x1c) of every UI class: the element's border colour (+0x18, the outline of
   its background in ui_element_draw), its own when set, else its parent's (the same slot of the parent's
   vtable: the binary's tail call), else 0xFF000000 when it has no parent. The colours are 0xAARRGGBB
   words; -1 means "not set" (ui_element_create sets all three to -1). Ghidra has no function here (only
   reached through the vtables); written from its disassembly (0x00107f58). Verified against the binary
   under emulation (unicorn, callees stubbed): 984 cases, the same. */
uint32 UIElement::getBorderColor()
{
  if (borderColor != 0xffffffffu)
    return borderColor;
  if (parent == (UIElement *)0x0)
    return 0xff000000u;
  return (uint32)parent->getBorderColor();
}

/* ==== 0x00108048  (file offset 0x08048)  ui_element_get_secondary_color ============================== */
/* GUESS: name. Vtable slot 6 (+0x18) of every UI class: the element's secondary colour (+0x14, the fill of
   its background in ui_element_draw), its own when set, else its parent's (the same slot of the parent's
   vtable: the binary's tail call), else 0xFFEBEBF7 when it has no parent. The colours are 0xAARRGGBB
   words; -1 means "not set" (ui_element_create sets all three to -1). Ghidra has no function here (only
   reached through the vtables); written from its disassembly (0x00108048). Verified against the binary
   under emulation (unicorn, callees stubbed): 1,005 cases, the same. */
uint32 UIElement::getSecondaryColor()
{
  if (secondaryColor != 0xffffffffu)
    return secondaryColor;
  if (parent == (UIElement *)0x0)
    return COLOR_PALE_LAVENDER;
  return (uint32)parent->getSecondaryColor();
}

/* ==== 0x0010807C  (file offset 0x0807C)  ui_element_get_primary_color ================================ */
/* GUESS: name. Vtable slot 5 (+0x14) of every UI class: the element's primary colour (+0x10, restyled by
   ui_element_handle_key), its own when set, else its parent's (the same slot of the parent's vtable: the
   binary's tail call), else 0xFF000000 when it has no parent. The colours are 0xAARRGGBB words; -1 means
   "not set" (ui_element_create sets all three to -1). Ghidra has no function here (only reached through
   the vtables); written from its disassembly (0x0010807c). Verified against the binary under emulation
   (unicorn, callees stubbed): 1,011 cases, the same. */
uint32 UIElement::getPrimaryColor()
{
  if (primaryColor != 0xffffffffu)
    return primaryColor;
  if (parent == (UIElement *)0x0)
    return 0xff000000u;
  return (uint32)parent->getPrimaryColor();
}

/* ==== 0x00108734  (file offset 0x08734)  ui_element_handle_key_nothing =============================== */
/* GUESS: name. The key handler (vtable slot 2, +0x08) of the base UI element (VTABLE_00101724) and of
   VTABLE_001016C0: returns 0, "not handled" (0x00108734); screen_handle_key then offers the key to the
   children. Called with the element, the event and the key. Ghidra has no function here (only reached
   through the vtables); written from its disassembly. Verified against the binary under emulation
   (unicorn, callees stubbed): 1,046 cases, the same. */
int32 UIElement::handleKey(int32 eventCode, int32 keyCode, int32 keyParameter)
{
  return 0;
}

/* ==== 0x00108840  (file offset 0x08840)  ui_element_move_by ========================================== */
/* GUESS: name. Moves a UI element `dy` pixels down (up when negative): its rectangle's y and the y of each
   of its direct children's rectangles; grandchildren stay where they are, which is enough for a text box
   and its lines. Used by hud_draw to slide the game screen's message panels in and out. Verified against
   the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void UIElement::moveBy(int16 dy)
{
  UIElement *child;
  int32 i;

  rect->y += dy;
  for (i = 0; (child = (UIElement *)children->getEntry(i)) != (UIElement *)0x0; i++)
    child->rect->y += dy;
}

/* ==== 0x00109308  (file offset 0x09308)  ui_element_remove_child ===================================== */
/* GUESS: name. Removes the child with id `id` from a UI element; with `destroy` set, also destroys it
   (vtable slot 0) and frees it. Returns 1 when the child was destroyed, 0 otherwise. Verified against the
   binary under emulation (unicorn, callees stubbed): 1,487 cases, the same. */
int32 UIElement::removeChild(int32 id, int32 destroy)
{
  int32 *child = (int32 *)children->findEntry(id);

  if (child == 0)
    return 0;
  children->removeEntry(id);
  if (!destroy)
    return 0;
  delete (UIElement *)child;    /* destroy: vtable slot 0 */
  return 1;
}

/* ==== 0x0010C168  (file offset 0x0C168)  ui_element_create =========================================== */
/* GUESS: name. The base UI element's constructor: allocates the 0x30 bytes of a plain element when
   `element` is 0 (returns 0 when out of memory), installs VTABLE_00101724 and sets the owner screen, the
   rectangle (x, y, width, height), an empty child list (16 entries, growing by 16), the three colours to
   -1 ("not set": the parent's), no parent, no background, visible. Every other UI class's constructor
   calls it first and then installs its own vtable (menu_item_create, screen_create, ...); screen_stack_handle_event
   makes plain elements with it as containers. Verified against the binary under emulation (unicorn,
   callees stubbed): 6,000 cases, the same. */
UIElement::UIElement(int16 x, int16 y, int16 width, int16 height, int32 *owner)   /* 0x30 bytes */
{
  this->owner = owner;
  rect = (AEERect *)operator new[](8);
  rect->x = x;
  rect->y = y;
  rect->dx = width;
  rect->dy = height;
  nextAutomaticId = 0;
  children = new UIList(0x10, 0x10);
  primaryColor = 0xffffffffu;
  parent = (UIElement *)0x0;
  secondaryColor = 0xffffffffu;
  borderColor = 0xffffffffu;
  hasBackground = 0;
  visible = 1;
}

