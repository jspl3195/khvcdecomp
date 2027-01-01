/* text_box.cpp - TextBox */
#include "kh_mod.hpp"

/* ==== 0x00105C98  (file offset 0x05C98)  text_box_destroy ============================================ */
/* GUESS: name. The text box's destructor (vtable slot 0): destroys and frees its lines and its "more"
   line, empties its line and child lists, frees the line list, the style and the tail, and ends with the
   base destructor (the binary's tail jump at 0x00105d44). Ghidra has no function here (only reached
   through the vtable); written from its disassembly. Verified against the binary under emulation (unicorn,
   callees stubbed): 1,450 cases, the same. */
TextBox::~TextBox()
{
  int32 *line;
  int32 i;

  for (i = 0; (line = (int32 *)lines->getEntry(i)) != 0; i++) {
    delete (UIElement *)line;             /* destroy: vtable slot 0 */
  }
  if (moreLine != (TextLine *)0x0) {
    delete (UIElement *)moreLine;
    
    moreLine = (TextLine *)0x0;
  }
  lines->count = 0;
  children->count = 0;
  if (lines != (UIList *)0x0)
    delete lines;
  operator delete[](style);
  if (tail != (AEETriangle *)0x0)
    operator delete[](tail);
}

/* ==== 0x0010673C  (file offset 0x0673C)  text_box_draw =============================================== */
/* GUESS: names. The text box's draw method (vtable slot 4; the lines are its children, drawn after it): a
   type 0 style draws a round-cornered box (12 x 12) filled with the secondary colour and outlined with the
   primary one, and its tail when it has one (a triangle filled, then its two sides from the first point
   outlined; GUESS: a speech bubble's tail); a framed box (styles 1-3) draws a double line along its bottom
   between two corner images of the owner's (owner +0x1c - +0x30, one pair per style), the second line in
   the style's own colour. Written from its disassembly (0x0010673c - 0x00106a84). Verified against the
   binary under emulation (unicorn, callees stubbed): 6,000 cases, the same. */
void TextBox::draw(IDisplay *display, IGraphics *graphics)
{
  ScreenStack *owner = (ScreenStack *)this->owner;
  uint32 primary;
  uint32 secondary;
  uint32 colour;
  AEELine edge;
  int32 left;
  int32 right;
  int32 imageY;
  int16 lineY;

  if (style->type == 0) {
    primary = (uint32)getPrimaryColor();
    secondary = (uint32)getSecondaryColor();
    graphics->SetFillMode(1);
    owner->graphicsSetColor(graphics, secondary, 2);
    owner->graphicsSetColor(graphics, primary, 1);
    graphics->DrawRoundRect(rect, 0xc, 0xc);
    if (tail != (AEETriangle *)0x0) {
      owner->graphicsSetColor(graphics, secondary, 1);
      graphics->SetFillMode(1);
      graphics->DrawTriangle(tail);
      owner->graphicsSetColor(graphics, primary, 1);
      graphics->SetFillMode(0);
      edge.sx = tail->p0.x;
      edge.sy = tail->p0.y;
      edge.ex = tail->p1.x;
      edge.ey = tail->p1.y;
      graphics->DrawLine(&edge);
      edge.ex = tail->p2.x;
      edge.ey = tail->p2.y;
      graphics->DrawLine(&edge);
    }
  }
  if (framed == 0)
    return;
  left = rect->x;
  right = left + rect->dx - 0x2a;
  imageY = rect->y + rect->dy - 0xe;
  lineY = (int16)(rect->y + rect->dy - 3);
  owner->graphicsSetColor(graphics, (uint32)getBorderColor(), 1);
  graphics->SetFillMode(0);
  edge.sx = (int16)(left + 0x2a);
  edge.sy = lineY;
  edge.ex = (int16)(right - 1);
  edge.ey = lineY;
  graphics->DrawLine(&edge);
  edge.sy++;
  edge.ey++;
  if (style->type == 1 || style->type == 3 || style->type == 2) {
    if (style->type == 1) {
      owner->frameImages[0]->Draw(left, imageY);
      owner->frameImages[1]->Draw(right, imageY);
      colour = COLOR_LIGHT_CYAN;
    }
    else if (style->type == 3) {
      owner->frameImages[2]->Draw(left, imageY);
      owner->frameImages[3]->Draw(right, imageY);
      colour = INTEGER_MINUS_19441;
    }
    else {
      owner->frameImages[4]->Draw(left, imageY);
      owner->frameImages[5]->Draw(right, imageY);
      colour = INTEGER_MINUS_15954;
    }
    owner->graphicsSetColor(graphics, colour, 1);
  }
  graphics->DrawLine(&edge);
}

/* ==== 0x00106FB0  (file offset 0x06FB0)  text_box_draw_scroll_bar ==================================== */
/* GUESS: names. The text box's "draw over the children" method (vtable slot 3): for a scrolling box, a bar
   11 pixels wide along its right edge (filled with the secondary colour, outlined with the primary; its
   rectangle from DATA_AT_00127D88, {0, 0, 11, 0}), with an up arrow at its top when lines are above and a
   down arrow at its bottom when lines are below (filled with the primary colour). Written from its
   disassembly (0x00106fb0 - 0x00107228). Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases, the same. */
void TextBox::drawOverChildren(IDisplay *display, IGraphics *graphics)
{
  uint32 primary;
  uint32 secondary;
  AEERect bar;
  AEETriangle arrow;
  int16 right;
  int16 bottom;

  if (scrollable == 0)
    return;
  primary = (uint32)getPrimaryColor();
  secondary = (uint32)getSecondaryColor();
  ((ScreenStack *)owner)->graphicsSetColor(graphics, primary, 1);
  ((ScreenStack *)owner)->graphicsSetColor(graphics, secondary, 2);
  graphics->SetFillMode(1);
  memcpy(&bar,(void *)DATA_AT_00127D88,8);
  bar.x = rect->x + rect->dx - 0xb;
  bar.y = rect->y;
  bar.dy = rect->dy;
  graphics->DrawRect(&bar);
  ((ScreenStack *)owner)->graphicsSetColor(graphics, primary, 2);
  right = rect->x + rect->dx;
  bottom = rect->y + rect->dy;
  if (firstLine > 0) {                       /* lines above: an up arrow */
    arrow.p0.x = right - 9;
    arrow.p0.y = rect->y + 8;
    arrow.p1.x = right - 3;
    arrow.p1.y = rect->y + 8;
    arrow.p2.x = right - 6;
    arrow.p2.y = rect->y + 2;
    graphics->DrawTriangle(&arrow);
  }
  if (firstLine + visibleLines < lines->count) {   /* lines below: a down arrow */
    arrow.p0.x = right - 9;
    arrow.p0.y = bottom - 9;
    arrow.p1.x = right - 3;
    arrow.p1.y = bottom - 9;
    arrow.p2.x = right - 6;
    arrow.p2.y = bottom - 3;
    graphics->DrawTriangle(&arrow);
  }
}

/* ==== 0x00107F88  (file offset 0x07F88)  text_box_get_content_height ================================= */
/* GUESS: name. The height of a text box's text: (the first line's height + the line spacing) per line,
   plus the vertical margin above and below. Verified against the binary under emulation (unicorn, callees
   stubbed): 1,517 cases, the same. */
int32 TextBox::getContentHeight()
{
  TextLine *first = (TextLine *)lines->getEntry(0);
  int32 pitch = 0;

  if (first != (TextLine *)0x0)
    pitch = first->height + style->lineSpacing;
  return pitch * lines->count + style->verticalMargin * 2;
}

/* ==== 0x001084E4  (file offset 0x084E4)  text_box_handle_key ========================================= */
/* GUESS: name. The text box's key handler (vtable slot 2): UP scrolls up a page, DOWN and SELECT down;
   returns 1 for those keys (handled, even when the box cannot scroll), else 0. Verified against the binary
   under emulation (unicorn, callees stubbed): 1,483 cases, the same. */
int32 TextBox::handleKey(int32 eventCode, int32 keyCode, int32 keyParameter)
{
  if (keyCode == AVK_UP) {
    scrollUp();
    return 1;
  }
  if (keyCode != AVK_DOWN && keyCode != AVK_SELECT)
    return 0;
  scrollDown();
  return 1;
}

/* ==== 0x00108E8C  (file offset 0x08E8C)  text_box_scroll_down ======================================== */
/* GUESS: name. Scrolls a text box down by a page when there are lines after it, lays it out and redraws
   it; returns whether it could. Verified against the binary under emulation (unicorn, callees stubbed):
   402 cases, the same. */
int32 TextBox::scrollDown()
{
  int32 first = firstLine + visibleLines;
  int32 more = first < lines->count;

  if (more) {
    firstLine = first;
    layout();
    render();
  }
  return more;
}

/* ==== 0x00108ED8  (file offset 0x08ED8)  text_box_scroll_up ========================================== */
/* GUESS: name. Scrolls a text box up by a page (its visible lines, not before the first line), lays it out
   and redraws it; returns whether it could. Verified against the binary under emulation (unicorn, callees
   stubbed): 381 cases, the same. */
int32 TextBox::scrollUp()
{
  int32 first = firstLine;

  if (first > 0) {
    firstLine = first - visibleLines;
    if (firstLine < 0)
      firstLine = 0;
    layout();
    render();
  }
  return first > 0;
}

/* ==== 0x0010955C  (file offset 0x0955C)  text_box_set_tail =========================================== */
/* GUESS: names. Gives a text box a tail pointing at (x, y) outside it, a speech bubble's (text_box_draw
   draws it under a type 0 box): the tip is the point, the base 10 pixels on the side the point is outside
   (the top, the bottom, the left or the right; past a corner, the side it is further outside), placed at
   the point but at least 7 pixels from the start of the side and 17 from its end. A point inside the box
   gives no tail. Called by hud_show_text for a screen's first text-box row, with a point from the level's
   script (script_command_run, two floats of the command). Written from its disassembly (0x0010955c -
   0x00109740).
   FIXED (GAME_BUGS.md, "A text box's tail can be left dangling"): the binary freed the old tail and, for a
   point inside the box, returned with box->tail still pointing at it. Here the pointer is cleared when the
   tail is freed, and the new tail's allocation is checked. Differs from the binary since. */
void TextBox::setTail(int32 x, int32 y)
{
  AEERect *rect = this->rect;
  int32 above;
  int32 below;
  int32 leftOf;
  int32 rightOf;
  int32 side;                                     /* 1 top, 2 bottom, 4 left, 8 right */
  int32 base;

  if (tail != (AEETriangle *)0x0)
    operator delete[](tail);
  tail = (AEETriangle *)0x0;
  above = rect->y - y;
  below = y - (rect->y + rect->dy);
  rightOf = x - (rect->x + rect->dx);
  leftOf = rect->x - x;
  if (above > 0)
    side = leftOf > 0 ? (leftOf > above ? 4 : 1) : rightOf > 0 && rightOf > above ? 8 : 1;
  else if (below > 0)
    side = leftOf > 0 ? (leftOf > below ? 4 : 2) : rightOf > 0 && rightOf > below ? 8 : 2;
  else if (leftOf > 0)
    side = 4;
  else if (rightOf > 0)
    side = 8;
  else
    return;                                       /* inside: no tail */
  tail = (AEETriangle *)operator new[](0xc);
  if (tail == (AEETriangle *)0x0)
    return;
  tail->p0.x = (int16)x;
  tail->p0.y = (int16)y;
  if (side == 1 || side == 2) {
    base = x > rect->x + rect->dx - 0x11 ? rect->x + rect->dx - 0x11 : x >= rect->x + 7 ? x : rect->x + 7;
    tail->p1.x = (int16)base;
    tail->p2.x = (int16)(base + 10);
    tail->p1.y = tail->p2.y = side == 1 ? rect->y : rect->y + rect->dy - 1;
  }
  else {
    base = y > rect->y + rect->dy - 0x11 ? rect->y + rect->dy - 0x11 : y >= rect->y + 7 ? y : rect->y + 7;
    tail->p1.y = (int16)base;
    tail->p2.y = (int16)(base + 10);
    tail->p1.x = tail->p2.x = side == 4 ? rect->x : rect->x + rect->dx - 1;
  }
}

/* ==== 0x00109B4C  (file offset 0x09B4C)  text_box_set_text =========================================== */
/* GUESS: names. Sets a text box's text (a wide string; 0 for none): destroys its lines, then wraps the
   text into lines no wider than the box minus its horizontal margins (10 pixels less with `narrow`, room
   for the scroll bar), breaking at spaces and at "\n": a word that does not fit starts the next line
   (unless it is the line's only word); each line is a text line (text_line_create) in the box's list. With
   the first line it works out how many lines are visible (the box's height minus the vertical margins,
   divided by the line height + spacing; 10000 with auto-size). With auto-size the box takes the text's
   height (text_box_get_content_height), keeping its centre (or starting at 0, or above 0, when its y and
   height are 0). Then it lays the box out from the first line; a scrolling style (type 5) with more lines
   than fit scrolls, and then the text is wrapped again, narrow (the binary's tail jump to itself,
   0x00109edc). Returns whether the box scrolls (r0 as the binary leaves it). Written from its disassembly
   (0x00109b4c - 0x00109ee4). Verified against the binary under emulation (unicorn, callees stubbed): 3,000
   cases, the same. */
int32 TextBox::setText(AECHAR *text, int32 narrow)
{
  TextLine *line;
  AECHAR *buffer;
  AECHAR *rest;
  AECHAR character;
  int32 lineCount = 0;
  int32 bufferLength;
  int32 maximumWidth;
  int32 remaining;
  int32 words;
  int32 lastBreak;
  int32 width;
  int32 height;
  int32 i;

  for (i = 0; (line = (TextLine *)lines->getEntry(i)) != (TextLine *)0x0; i++) {
    delete (UIElement *)line;   /* destroy: vtable slot 0 */
  }
  lines->count = 0;
  children->count = 0;
  if (text != (AECHAR *)0x0) {
    rest = text;
                    /* helper[12] int wstrlen(const AECHAR *s)  (AEEHelperFuncs +0x30, via *(base-4)) */
    bufferLength = (*g_pHelperFuncs->wstrlen)(rest) + 1;
    buffer = (AECHAR *)operator new[](bufferLength * 2);
    maximumWidth = rect->dx - style->horizontalMargin * 2;
    if (narrow != 0)
      maximumWidth -= 10;
    while ((remaining = (*g_pHelperFuncs->wstrlen)(rest)) > 0) {
      words = 0;
      lastBreak = 0;
      line = (TextLine *)0x0;
      for (i = 0; i <= remaining && i < bufferLength && line == (TextLine *)0x0; i++) {
        character = rest[i];
        if (character != 0 && character != ' ' && character != '\n')
          continue;
                    /* helper[32] AECHAR * wstrncopyn(AECHAR *dst, int nDstChars, const AECHAR *src,
                       int nCount)  (AEEHelperFuncs +0x80, via *(base-4)) */
        (*g_pHelperFuncs->wstrncopyn)(buffer, bufferLength, rest, character == '\n' ? i - 1 : i);
        words++;
        width = (((ScreenStack *)owner)->display)->MeasureTextEx(style->font, buffer, -1, -1, 0);
        if (i != remaining && width < maximumWidth && rest[i] != '\n') {
          lastBreak = i;                          /* still fits: try the next word */
          continue;
        }
        if (width >= maximumWidth && words > 1) {  /* the last word does not fit: up to the space before */
          (*g_pHelperFuncs->wstrncopyn)(buffer, bufferLength, rest, lastBreak);
          rest += lastBreak + 1;
        }
        else
          rest += i != remaining ? i + 1 : i;
        line = new TextLine(0, 0, maximumWidth, 0, owner, 0, style->alignment);
        line->setText(buffer);
        lines->setEntry(lineCount, (int32)line);
        lineCount++;
        if (visibleLines < 0)
          visibleLines =
               style->autoSize != 0 ? INTEGER_10000 :
               (int32)((rect->dy - style->verticalMargin * 2) / (line->height + style->lineSpacing));
      }
    }
                    /* helper[27] void free(void *p)  (AEEHelperFuncs +0x6c, via *(base-4)) */
    (*g_pHelperFuncs->free)(buffer);
  }
  if (style->autoSize != 0) {
    height = getContentHeight();
    if ((uint16)rect->y == 0 && (uint16)rect->dy == 0)
      rect->y = (int16)-height;
    else if (rect->y < 0 && (uint16)rect->dy == 0)
      rect->y = 0;
    else
      rect->y = (int16)((rect->dy + rect->y * 2) / 2 - height / 2);
    rect->dy = (int16)height;
  }
  firstLine = 0;
  layout();
  scrollable = style->type == 5 && visibleLines < lines->count;
  if (narrow == 0 && scrollable != 0)
    return setText(text, 1);
  return scrollable;
}

/* ==== 0x00109F00  (file offset 0x09F00)  text_box_set_text_id ======================================== */
/* GUESS: name. Sets a text box's text to the text with the id `textId` (screen_stack_get_text: its owner's
   key glyphs, else the text table), wide (text_box_set_text with narrow 0), then frees that copy (the
   binary's tail call at 0x00109f40). The text-box twin of text_line_set_text_id. Verified against the
   binary under emulation (unicorn, callees stubbed): 410 cases, the same. */
void TextBox::setTextId(int32 textId)
{
  AECHAR *text = ((ScreenStack *)owner)->getText(textId);

  setText(text, 0);
                    /* helper[27] void free(void *p)  (AEEHelperFuncs +0x6c, via *(base-4)) */
  (*g_pHelperFuncs->free)(text);
}

/* ==== 0x0010A214  (file offset 0x0A214)  text_box_layout ============================================= */
/* GUESS: name. Lays a text box out: removes its "more" line, then makes the lines from firstLine its
   children, one under the other (each the first line's height + the line spacing high, indented by the
   horizontal margin), as many as are visible, from the top (alignment bit 0x20: after the vertical
   margin), the bottom (bit 0x10: from the vertical margin above the bottom) or centred; when more lines
   follow and the box does not scroll, adds a "more" line (text 0x3D1D22E8, GUESS: "...") at the bottom
   right. Returns the box (r0 as the binary leaves it). Written from its disassembly (0x0010a214 -
   0x0010a3e0). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the
   same. */
TextBox *TextBox::layout()
{
  TextLine *line;
  int32 count;
  int32 pitch;
  int32 shown;
  int32 more = 0;
  int32 y;
  int32 i;

  if (moreLine != (TextLine *)0x0) {
    if (removeChild(((UIElement *)moreLine)->id, 1) == 0) {
      delete (UIElement *)moreLine;   /* destroy: vtable slot 0 */
    }
    moreLine = (TextLine *)0x0;
  }
  children->count = 0;
  count = lines->count;
  if (count <= 0)
    return this;
  line = (TextLine *)lines->getEntry(0);
  pitch = line->height + style->lineSpacing;
  shown = count - firstLine;
  if (visibleLines < shown) {
    shown = visibleLines;
    more = 1;
  }
  if (style->alignment & 0x20)
    y = style->verticalMargin;
  else if (style->alignment & 0x10)
    y = rect->dy - style->verticalMargin;
  else
    y = (rect->dy - pitch * shown) / 2;
  for (i = 0; i < shown; i++) {
    line = (TextLine *)lines->getEntry(firstLine + i);
    ((UIElement *)line)->rect->x = rect->x + style->horizontalMargin;
    ((UIElement *)line)->rect->y = rect->y + y;
    ((UIElement *)line)->rect->dy = (int16)pitch;
    y += pitch;
    addChild((UIElement *)line, 0);
  }
  if (scrollable == 0 && more) {
    moreLine = new TextLine(rect->x + rect->dx - style->horizontalMargin * 2, rect->y + rect->dy - style->verticalMargin * 2, 0, 0, owner, TEXT_DOTS, 9);
    addChild((UIElement *)moreLine, 0);
    return (TextBox *)0x0;   /* r0: text_line_create's height argument, stored over the saved r0 (0x0010a3b8) */
  }
  return this;
}

/* ==== 0x0010B2DC  (file offset 0x0B2DC)  text_box_create ============================================= */
/* GUESS: names. A text box's constructor (0x50 bytes, allocated when `box` is 0; returns 0 when out of
   memory): a UI element (ui_element_create) with VTABLE_001016A0, its style (a type 6 one when 0), an
   empty list of lines, as many visible lines as fit (5000 when the height is 0, else -1: computed by
   text_box_set_text), its colours from the style, a background unless the style is of type 0 or 6 (type 0
   draws its own, text_box_draw), and the frame of styles 1-3. Verified against the binary under emulation
   (unicorn, callees stubbed): 3,235 cases, the same. */
TextBox::TextBox(int32 x, int32 y, int32 width, int32 height, int32 *owner, TextStyle *style) : UIElement((int16)x,(int16)y,(int16)width,(int16)height,owner)   /* 0x50 bytes */
{

  this->style = style != (TextStyle *)0x0 ? style : new TextStyle(6);
  firstLine = 0;
  lines = new UIList(0x10, 0x10);
  visibleLines = height == 0 ? INTEGER_5000 : -1;
  tail = (AEETriangle *)0x0;
  secondaryColor = this->style->fillColor;
  primaryColor = this->style->primaryColor;
  borderColor = this->style->borderColor;
  if (this->style->type != 0 && this->style->type != 6)
    hasBackground = 1;
  scrollable = 0;
  moreLine = (TextLine *)0x0;
  framed = this->style->type == 1 || this->style->type == 3 || this->style->type == 2;
}

