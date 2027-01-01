/* menu_item.cpp - MenuItem */
#include "kh_mod.hpp"

/* ==== 0x00105224  (file offset 0x05224)  ui_element_set_focus ======================================== */
/* GUESS: name. Gives `element` the keyboard focus on `screen`: the element keeps its screen (+0x64) and
   the screen sends it the keys it does not handle itself (Screen.focus, screen_handle_key). The element is
   marked focused (flags bit 1) and gets its highlight colours by type: types 3, 4, 7 and any other light
   lavender on slate grey; 5 light yellow on dark grey; 6 light grey on black (its unfocused pair swapped);
   types 2 and 8 (key picker) keep theirs, and 9 and 10 activate their text control instead (SetActive). It
   is then redrawn. The element that had the focus is left as it is: ui_element_handle_key clears its bit,
   deactivates its control and gives it the unfocused colours. Called by ui_element_handle_key when a key
   moves the focus, and by screen_stack_handle_event and menu_add_buttons for the first row of a new menu. Returns what
   ui_element_draw returns (the binary's tail jump). Verified against the binary under emulation (unicorn,
   callees stubbed): 500 cases, the same. */
int32 MenuItem::setFocus(Screen *screen)
{
  this->screen = screen;
  screen->focus = this;
  flags |= UI_ELEMENT_FOCUSED;
  switch(type) {
  case 2:
  case 8:
    break;
  case 5:
    primaryColor = 0xffffff60;           /* light yellow (mvn r0, #0x9f) */
    secondaryColor = COLOR_DARK_GREY;
    break;
  case 6:
    primaryColor = COLOR_LIGHT_GREY;
    secondaryColor = 0xff000000;
    break;
  case 9:
  case 10:
    listener->SetActive(1);
    break;
  default:                                      /* 3, 4, 7 and any other type */
    primaryColor = COLOR_PALE_LAVENDER;
    secondaryColor = COLOR_SLATE_GREY;
    break;
  }
  return render();              /* the binary's tail jump (0x001052c8) */
}

/* ==== 0x001056EC  (file offset 0x056EC)  ui_element_set_key_target =================================== */
/* GUESS: name. Links two UI elements for keyboard navigation: when `element` has the focus and the player
   presses `keyCode`, ui_element_handle_key finds `target` in the element's key map (+0x60) and moves the
   focus to it (ui_element_set_focus). The binary is `ldr r0, [r0, #0x60]` and a tail jump to
   list_set_entry, which adds the entry or replaces the one for that key; returns its result, the number of
   entries (0 with no key map: GAME_BUGS.md, "A menu item's key map is not checked"). Callers link each new row (or button) of a menu with the previous one both ways: AVK_UP /
   AVK_DOWN in a column, AVK_LEFT / AVK_RIGHT in a row (screen_stack_handle_event, menu_add_buttons). Verified against
   the binary under emulation (unicorn, callees stubbed): 491 cases, the same. */
int32 MenuItem::setKeyTarget(int32 keyCode, UIElement *target)
{
  if (keyMap == (UIList *)0x0)
    return 0;
  return keyMap->setEntry(keyCode, (int32)target);
}

/* ==== 0x001056F4  (file offset 0x056F4)  key_picker_restore_original ================================= */
/* GUESS: name. Undoes a key picker's changes: selects again the option whose key code is the value the
   setting had when key_picker_setup ran (+0x68) and writes it back to the setting. The left / right keys
   change the setting at once (ui_element_handle_key), so this is what leaving the Controls screen without
   confirming does: screen_stack_handle_event (event 0x48) and screen_stack_destroy call it for the 7 pickers, ids
   400-406. The value must be in the ring: the search has no end test. The label is not redrawn. Verified
   against the binary under emulation (unicorn, callees stubbed): 485 cases, the same. */
void MenuItem::keyPickerRestoreOriginal()
{
  KeyOption *option = options;

  for (selectedOption = 0; selectedOption == 0; option = option->next)
    if (option->keyCode == originalKeyCode)
      selectedOption = option;
  *setting = selectedOption->keyCode;
}

/* ==== 0x00105D7C  (file offset 0x05D7C)  menu_item_destroy =========================================== */
/* GUESS: name. The menu item's destructor (vtable slot 0 of VTABLE_001016E0): destroys its key map,
   releases its BREW control and its picture, and ends with the base destructor (the binary's tail jump at
   0x00105dc4; Ghidra had run on into ui_element_destroy's code). Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
MenuItem::~MenuItem()
{
  if (keyMap != (UIList *)0x0)
    delete keyMap;
  if (listener != (ITextCtl *)0x0)
    listener->Release();
  if (image != (IImage *)0x0)
    image->Release();
}

/* ==== 0x00106BD4  (file offset 0x06BD4)  menu_item_draw ============================================== */
/* GUESS: names. The menu item's draw method (slot 4 of VTABLE_001016E0): its background, in its secondary
   colour (getSecondaryColor), by type. A row (MENU_ITEM_ROW): a filled IGraphics rectangle (the binary's
   tail jump to DrawRect at 0x00106c80). An enabled key picker: a box on a copy of its rectangle
   (helper_malloc_2), with a COLOR_SLATE_GREY frame and the box inset by 3
   pixels when it has the focus (ui_element_draw_box). The text entries and the progress bar: nothing here
   (their text control draws itself, the bar is menu_item_draw_over_children's). A picture: a white
   backdrop of its size, at the screen's origin rather than at the item (the game's pictures are all at 0,
   0), and its image centred on the item. Any other type: the usual cut-corner box (ui_element_draw_box,
   cut 4).
   FIXED (GAME_BUGS.md, "The screen clear does not check its allocation", the key picker's draw): the
   binary inset the copy and drew with it when its allocation had failed. Here the picker then draws no
   box. Differs from the binary since (only when out of memory). */
void MenuItem::draw(IDisplay *display, IGraphics *graphics)
{
  uint32 colour = getSecondaryColor();
  uint32 fill;
  AEERect *inset;
  AEERect backdrop;               /* sp+0x10 */
  AEEImageInfo info;              /* sp+0x04 */
  int16 cut;

  switch (type) {
  case MENU_ITEM_ROW:
    ((ScreenStack *)owner)->graphicsSetColor(graphics, colour, 2);
    ((ScreenStack *)owner)->graphicsSetColor(graphics, colour, 1);
    graphics->SetFillMode(1);
    graphics->DrawRect(rect);
    return;
  case MENU_ITEM_KEY_PICKER:
    if (enabled == 0)
      break;
    inset = (AEERect *)operator new[](8);
    if (inset == (AEERect *)0x0)
      break;
    memcpy(inset,rect,8);
    cut = 4;
    if ((flags & UI_ELEMENT_FOCUSED) != 0) {
      drawBox(1, display, graphics, rect, COLOR_SLATE_GREY, COLOR_SLATE_GREY, 4);
      cut = 2;
      inset->x += 3;
      inset->y += 3;
      inset->dx -= 6;
      inset->dy -= 6;
    }
    fill = getSecondaryColor();
    drawBox(1, display, graphics, inset, fill, fill, cut);
    operator delete[](inset);
    break;
  case MENU_ITEM_TEXT_ENTRY:
  case MENU_ITEM_NUMBER_ENTRY:
  case MENU_ITEM_PROGRESS_BAR:
    break;
  case MENU_ITEM_PICTURE:
    backdrop.x = 0;
    backdrop.y = 0;
    backdrop.dx = rect->dx;
    backdrop.dy = rect->dy;
    display->DrawRect(&backdrop, 0xffffffff, 0xffffff00, 2);   /* white, IDF_RECT_FILL */
    if (image != (IImage *)0x0) {
      image->GetInfo(&info);
      image->Draw(rect->x + (rect->dx - (int32)info.cx) / 2, rect->y + (rect->dy - (int32)info.cy) / 2);
    }
    break;
  default:
    drawBox(1, display, graphics, rect, colour, colour, 4);
    break;
  }
  return;
}

/* ==== 0x00107230  (file offset 0x07230)  menu_item_draw_over_children ================================ */
/* GUESS: names. The menu item's drawOverChildren method (slot 3 of VTABLE_001016E0), drawn over its label,
   on a copy of its rectangle (helper_malloc_2, not checked; freed by the binary's tail jump to helper_free
   at 0x001077a4). Buttons and soft keys: an inner and an outer frame (ui_element_draw_box modes 2 and 3),
   a soft key's in fixed colours, a button's inset by 1 pixel and coloured by its focus. A title-menu
   button: a box in its primary colour with no fill (0x00FF00FF, alpha 0). An enabled key picker: the same
   frames on a second copy; its label red while its setting is AVK_UNDEFINED, else charcoal; and an arrow
   each side (IGraphics DrawTriangle; 1 pixel larger when it has no focus), with a highlight edge on each
   when it has the focus (DrawLine). A text entry: its text control's Redraw. The progress bar: a frame
   (IGraphics DrawRect) and, inside it, progressValue / progressMaximum of its width (helper f_op FO_DIV on
   doubles) filled with the background colour (ClearRectBg). khvcemu does not implement f_op, so there the
   bar is always empty.
   FIXED (GAME_BUGS.md, "The screen clear does not check its allocation", "The download bar divides 0 by 0
   before the size is known"): the binary wrote to the copies when their allocation had failed, and divided
   0 by 0 while progressMaximum was 0. Here nothing is drawn without the copy, a key picker without its
   second copy has no frames, and the bar is only framed until the size is known. Differs from the binary
   since. */
void MenuItem::drawOverChildren(IDisplay *display, IGraphics *graphics)
{
  AEERect *copy;
  AEERect *pickerCopy;
  AEETriangle arrow;              /* sp+0x08 */
  AEELine edge;                   /* [sp] */
  AEERect frame;                  /* sp+0x14 */
  AEERect bar;                    /* sp+0x0c */
  uint32 inner;
  uint32 outer = COLOR_DARK_PURPLE;
  uint32 fill;
  uint32 highlight;
  float width;
  int32 focused;
  int32 margin;
  int32 left;
  int32 right;
  int32 middle;
  double maximum;
  double value;
  double ratio;

  copy = (AEERect *)operator new[](8);
  if (copy == (AEERect *)0x0)
    return;
  memcpy(copy,rect,8);
  switch (type) {
  case 1:
  case MENU_ITEM_SOFT_KEY:
  case MENU_ITEM_BUTTON:
    if (type == MENU_ITEM_SOFT_KEY) {
      inner = outer;
      outer = COLOR_GREY_LILAC;
    }
    else {
      focused = (flags & UI_ELEMENT_FOCUSED) != 0;
      inner = focused ? COLOR_PALE_LILAC : COLOR_PALE_LAVENDER;
      copy->x += 1;
      copy->y += 1;
      if (!focused)
        outer = COLOR_SLATE_GREY;
      copy->dx -= 2;
      copy->dy -= 2;
    }
    drawBox(2, display, graphics, copy, inner, 0, 4);
    drawBox(3, display, graphics, copy, outer, 0, 4);
    break;
  case MENU_ITEM_TITLE_BUTTON:
    drawBox(1, display, graphics, copy, getPrimaryColor(), 0x00FF00FF, 4);
    break;
  case MENU_ITEM_KEY_PICKER:
    if (enabled != 0) {
      pickerCopy = (AEERect *)operator new[](8);
      if (pickerCopy != (AEERect *)0x0) {
        memcpy(pickerCopy,rect,8);
        pickerCopy->x += 1;
        pickerCopy->y += 1;
        pickerCopy->dx -= 2;
        pickerCopy->dy -= 2;
        inner = (flags & UI_ELEMENT_FOCUSED) == 0 ? COLOR_PALE_LAVENDER : COLOR_PALE_LILAC;
        drawBox(2, display, graphics, pickerCopy, inner, 0, 4);
        drawBox(3, display, graphics, pickerCopy, (flags & UI_ELEMENT_FOCUSED) == 0 ? COLOR_SLATE_GREY : outer, 0, 4);
        operator delete[](pickerCopy);
      }
    }
    ((UIElement *)label)->primaryColor =
        *setting == AVK_UNDEFINED ? COLOR_RED : COLOR_CHARCOAL;   /* an unbound key in red */
    focused = flags & UI_ELEMENT_FOCUSED;
    left = rect->x - 2;
    middle = rect->y + rect->dy / 2;
    if (focused == 0)
      outer = COLOR_PALE_LAVENDER;
    fill = focused != 0 ? COLOR_SLATE_GREY : COLOR_PALE_LAVENDER;
    margin = focused == 0;        /* the arrows are 1 pixel larger without the focus */
    highlight = COLOR_PALE_LILAC;
    ((ScreenStack *)owner)->graphicsSetColor(graphics, outer, 1);
    ((ScreenStack *)owner)->graphicsSetColor(graphics, fill, 2);
    graphics->SetFillMode(1);
    arrow.p0.x = (int16)(left - 6 - margin);   /* the left arrow */
    arrow.p0.y = (int16)middle;
    arrow.p1.x = (int16)left;
    arrow.p1.y = (int16)(middle - 4 - margin);
    arrow.p2.x = (int16)left;
    arrow.p2.y = (int16)(middle + margin + 4);
    edge.sx = arrow.p0.x;
    edge.sy = arrow.p0.y;
    edge.ex = arrow.p1.x;
    edge.ey = arrow.p1.y;
    graphics->DrawTriangle(&arrow);
    right = (uint16)rect->x + (uint16)rect->dx + 2;
    arrow.p0.x = (int16)(right + margin + 6);   /* the right arrow */
    arrow.p1.x = (int16)right;
    arrow.p2.x = (int16)right;
    if (focused != 0) {
      ((ScreenStack *)owner)->graphicsSetColor(graphics, highlight, 1);
      graphics->DrawLine(&edge);
    }
    graphics->DrawTriangle(&arrow);
    if (focused != 0) {
      edge.sx = arrow.p0.x;
      edge.sy = arrow.p0.y;
      edge.ex = arrow.p2.x;
      edge.ey = arrow.p2.y;
      ((ScreenStack *)owner)->graphicsSetColor(graphics, outer, 1);
      graphics->DrawLine(&edge);
    }
    break;
  case MENU_ITEM_TEXT_ENTRY:
  case MENU_ITEM_NUMBER_ENTRY:
    if (listener != (ITextCtl *)0x0)
      listener->Redraw();
    break;
  case MENU_ITEM_PROGRESS_BAR:
    ((ScreenStack *)owner)->graphicsSetColor(graphics, outer, 1);
    frame.x = rect->x;
    frame.y = rect->y;
    frame.dx = rect->dx;
    frame.dy = rect->dy;
    graphics->DrawRect(&frame);
    graphics->SetFillMode(1);
    ((ScreenStack *)owner)->graphicsSetColor(graphics, COLOR_SLATE_GREY, 3);
    if (progressMaximum == 0)                     /* the size is not known yet: no 0 / 0 */
      break;
    maximum = (double)progressMaximum;
    value = (double)progressValue;
    /* helper[37] f_op (AEEHelperFuncs +0x94): v1 in r0:r1, v2 in r2:r3, the operation at [sp]
       (`mov r3, #3; str r3, [sp]` at 0x001076fc, FO_DIV); see brew_types.h. khvcemu does not
       implement it (it returns 0), so there the bar is always empty. */
    *(double *)&ratio = (*g_pHelperFuncs->f_op)(*(double *)&value, *(double *)&maximum, FO_DIV);
    width = (float)ratio;
    width = ((float)rect->dx * width);
    bar.x = rect->x + 1;
    bar.y = rect->y + 1;
    bar.dx = (int16)((int32)width - 2);
    bar.dy = rect->dy - 2;
    graphics->ClearRectBg(&bar);
    break;
  }
  operator delete[](copy);
  return;
}

/* ==== 0x00108524  (file offset 0x08524)  ui_element_handle_key ======================================= */
/* GUESS: name. Key handler of every UI element. A key picker (type 8) takes LEFT / RIGHT itself: the
   previous / next key of its ring, shown at once and written to the setting at once; UP / DOWN go to
   key_picker_unbind_duplicates with the picker's row, then on as for every element. SELECT sends the
   element's event to its owner (screen_stack_handle_event). Any other key is looked up in the element's key map
   (list_find_entry); without a match it goes to the element's listener (vtable +8), with one the element
   loses the focus (flags bit 1 cleared, its control deactivated) and the found element gets it
   (ui_element_set_focus). Finally the element's two colours are set from its type (its unfocused colours)
   unless it has the focus, and it is redrawn (ui_element_draw) if anything changed. Returns 1 when the key
   was handled. The element constructor (menu_item_create) calls it with AVK_UNDEFINED just to set the
   colours. Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same.
   */
int32 MenuItem::handleKey(int32 eventCode, int32 keyCode, int32 keyParameter)
{
  int32 handled = 0;
  int32 redraw = 0;
  int32 target;

  if (type == 8 && (keyCode == AVK_LEFT || keyCode == AVK_RIGHT)) {
    selectedOption =
         keyCode == AVK_RIGHT ? selectedOption->next : selectedOption->previous;
    label->setTextId(selectedOption->label);
    *setting = selectedOption->keyCode;
    handled = redraw = 1;
  }
  else {
    if (type == 8 && (keyCode == AVK_UP || keyCode == AVK_DOWN))
      ((ScreenStack *)owner)->keyPickerUnbindDuplicates(index);
    if (keyCode == AVK_SELECT) {
      ((ScreenStack *)owner)->handleEvent(selectEvent);
      handled = 1;
    }
    else if (keyMap == (UIList *)0x0 || (target = keyMap->findEntry(keyCode)) == 0) {
      if (listener != (ITextCtl *)0x0)
        handled = listener->HandleEvent(eventCode, keyCode, keyParameter);
    }
    else {
      flags &= ~UI_ELEMENT_FOCUSED;
      if (listener != (ITextCtl *)0x0)
        listener->SetActive(0);
      redraw = 1;
      ((MenuItem *)target)->setFocus(screen);
      handled = 1;
    }
  }
  if ((flags & UI_ELEMENT_FOCUSED) == 0) {
    switch(type) {
    case 2:
      primaryColor = COLOR_PALE_LAVENDER;
      secondaryColor = COLOR_DARK_PURPLE;
      break;
    case 5:
      primaryColor = COLOR_DARK_YELLOW;
      secondaryColor = 0xff000000;
      break;
    case 6:
      primaryColor = 0xff000000;
      secondaryColor = COLOR_LIGHT_GREY;
      break;
    case 8:
      primaryColor = enabled ? COLOR_DARK_PURPLE : 0xffffffff;
      secondaryColor = enabled ? COLOR_PALE_LILAC : 0xffffffff;
      break;
    case 9:
    case 10:
      primaryColor = COLOR_CHARCOAL;
      secondaryColor = COLOR_PALE_LAVENDER;
      break;
    default:                                    /* 3, 4, 7 and any other type */
      primaryColor = COLOR_CHARCOAL;
      secondaryColor = COLOR_PALE_LILAC;
      break;
    }
  }
  if (redraw)
    render();
  return handled;
}

/* ==== 0x00109750  (file offset 0x09750)  ui_element_load_image ======================================= */
/* GUESS: names. Loads an image file for a picture item (a menu item of type 0xc, menu_item_create): IShell
   LoadResObject with resource 0 and class 0, how ISHELL_LoadImage(pIShell, "file.png") reaches the shell
   (the whole file is the image), with the applet's IShell (the element's screen stack's applet). The image
   is kept at +0x6c; the item's draw method menu_item_draw draws it centred in the item and its destructor
   menu_item_destroy releases it. A missing file leaves 0. Used by the menu handler screen_stack_handle_event for a
   level's splash picture ("ro_<name>_splash.png") and the Jiminy icon. Returns the image (r0 as kh.mod
   leaves it); Ghidra had declared it void. Verified against the binary under emulation (unicorn, callees
   stubbed): 344 cases, the same. */
IImage *MenuItem::loadImage(const char *fileName)
{
  IShell *shell = ((ScreenStack *)owner)->applet->a.m_pIShell;

  image = (IImage *)shell->LoadResObject(fileName, 0, 0);
  return image;
}

/* ==== 0x001098D8  (file offset 0x098D8)  key_picker_setup ============================================ */
/* GUESS: name. Connects a key picker (a type 8 UI element) to its ring of options and to the setting it
   edits, selects the option whose key code is the setting's current value (it must be in the ring), shows
   that option's label, and remembers the value as the original (for key_picker_restore_original). Called
   by screen_stack_handle_event (event 0xb, the Controls screen) for the 7 settings Forwards, Backwards, Left, Right,
   Action, Status and Magic: setting = game settings + 0x5cc + 4 * index. Verified against the binary under
   emulation (unicorn, callees stubbed): 369 cases, the same. */
void MenuItem::keyPickerSetup(KeyOption *options, int32 *setting, int32 index)
{
  if (type != 8)
    return;
  this->options = options;
  this->setting = setting;
  this->index = index;
  for (selectedOption = 0; selectedOption == 0; options = options->next)
    if (options->keyCode == *setting)
      selectedOption = options;
  label->setTextId(selectedOption->label);
  originalKeyCode = selectedOption->keyCode;
}

/* ==== 0x0010BBA0  (file offset 0x0BBA0)  menu_item_create ============================================ */
/* GUESS: names. The menu item's constructor (VTABLE_001016E0; 0x70 bytes, allocated when `item` is 0;
   returns 0 when out of memory): a plain element (ui_element_create) of the given type and select event,
   with a label covering it (a text line in style 0x24 for type 6, else 9, added as its child), no text
   control and no image. Type 8 (key picker) starts with no selected option; types 9 and 10 (text entry)
   get a text control (IShell CreateInstance 0x01003009; GUESS: an ITextCtl) set to the item's rectangle,
   inactive, with properties 0x10000, and type 10 input mode 5; type 0xb (the download progress bar) starts
   at 0 of 0. Then `enabled`, a key map (list_create), flags 1 (bit 0; meaning
   unknown, the focus bit 1 clear), and its unfocused colours (ui_element_handle_key with the undefined key
   0xE010). The menus make every row, button, picture and field with it (screen_stack_handle_event, menu_add_buttons).
   FIXED (GAME_BUGS.md, "A menu item's key map is not checked"): the binary used the key map without
   testing it. The constructor is as the binary has it; ui_element_set_key_target and ui_element_handle_key
   now pass over a missing map. */
MenuItem::MenuItem(int32 x, int32 y, int32 width, int32 height, int32 *owner, int32 type, int32 selectEvent, uint8 enabled) : UIElement((int16)x,(int16)y,(int16)width,(int16)height,owner)   /* 0x70 bytes */
{
  AEERect rect;
  IShell *shell;

  this->type = type;
  this->selectEvent = selectEvent;
  listener = (ITextCtl *)0x0;
  image = (IImage *)0x0;
  label = new TextLine(this->rect->x, this->rect->y, this->rect->dx, this->rect->dy, owner, 0, type == MENU_ITEM_ROW ? 0x24 : 9);
  if (type == MENU_ITEM_KEY_PICKER)
    selectedOption = (KeyOption *)0x0;
  else if (type == MENU_ITEM_TEXT_ENTRY || type == MENU_ITEM_NUMBER_ENTRY) {
    shell = ((ScreenStack *)owner)->applet->a.m_pIShell;
    if (shell->CreateInstance(CLASS_IDENTIFIER_HEXADECIMAL_01003009, (void **)&listener)
        == 0) {
      rect.x = (int16)x;
      rect.y = (int16)y;
      rect.dx = (int16)width;
      rect.dy = (int16)height;
      listener->SetRect(&rect);
      listener->SetActive(0);
      listener->SetProperties(0x10000);
      if (type == MENU_ITEM_NUMBER_ENTRY)
        listener->SetInputMode(5);
    }
  }
  else if (type == MENU_ITEM_PROGRESS_BAR) {
    progressValue = 0;
    progressMaximum = 0;
  }
  this->enabled = enabled;
  addChild((UIElement *)label, 0);
  keyMap = new UIList(0x10, 0x10);
  flags = 1;
  handleKey(0x7000, INTEGER_57360, 0);
}

