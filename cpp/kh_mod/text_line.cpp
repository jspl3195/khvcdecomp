/* text_line.cpp - TextLine */
#include "kh_mod.hpp"

/* ==== 0x00105D48  (file offset 0x05D48)  text_line_destroy =========================================== */
/* GUESS: name. The text line's destructor (vtable slot 0): frees its text and ends with the base
   destructor (the binary's tail jump at 0x00105d74). Verified against the binary under emulation (unicorn,
   callees stubbed): 1,550 cases, the same. */
TextLine::~TextLine()
{
  if (text != (AECHAR *)0x0)
    (*g_pHelperFuncs->free)(text);
}

/* ==== 0x00106A94  (file offset 0x06A94)  text_line_draw ============================================== */
/* GUESS: names. The text line's draw method (vtable slot 4): when it has a text, places it in its
   rectangle by its alignment (bits 4 left, 2 right, else centred; 0x20 top, 0x10 bottom, else in the
   middle), keeps the place (+0x44, +0x48), sets the display's colours (primary 1, secondary 2:
   display_set_color) and draws the text transparently (IDisplay DrawText, IDF_TEXT_TRANSPARENT). Verified
   against the binary under emulation (unicorn, callees stubbed): 9,000 cases, the same. */
void TextLine::draw(IDisplay *display, IGraphics *graphics)
{
  AEERect *rect = this->rect;

  if (text == (AECHAR *)0x0)
    return;
  if (alignment & 4)
    textX = rect->x;
  else if (alignment & 2)
    textX = rect->x + rect->dx - textWidth;
  else
    textX = rect->x + (rect->dx - textWidth) / 2;
  if (alignment & 0x20)
    textY = rect->y;
  else if (alignment & 0x10)
    textY = rect->y + rect->dy - height;
  else
    textY = rect->y + (rect->dy - height) / 2;
  ((ScreenStack *)owner)->displaySetColor(display, 1, (uint32)getPrimaryColor());
  ((ScreenStack *)owner)->displaySetColor(display, 2, (uint32)getSecondaryColor());
  display->DrawText(font, text, -1, textX, textY, (AEERect *)0x0, 0x8000);
}

/* ==== 0x00109F48  (file offset 0x09F48)  text_line_set_text ========================================== */
/* GUESS: name. Sets a text line's text (copied; 0 for none) and its width (IDisplay MeasureTextEx).
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void TextLine::setText(AECHAR *text)
{
  ScreenStack *owner = (ScreenStack *)this->owner;

  textWidth = 0;
  if (this->text != (AECHAR *)0x0) {
                    /* helper[27] void free(void *p)  (AEEHelperFuncs +0x6c, via *(base-4)) */
    (*g_pHelperFuncs->free)(this->text);
    this->text = (AECHAR *)0x0;
  }
  if (text == (AECHAR *)0x0)
    return;
                    /* helper[12] int wstrlen(const AECHAR *s), helper[26] void * malloc(uint32 size),
                       helper[9] AECHAR * wstrcpy(AECHAR *dst, const AECHAR *src) */
  this->text = (AECHAR *)(*g_pHelperFuncs->malloc)((*g_pHelperFuncs->wstrlen)(text) * 2 + 2);
  (*g_pHelperFuncs->wstrcpy)(this->text, text);
  textWidth = owner->display->MeasureTextEx(font, this->text, -1, -1, 0);
}

/* ==== 0x00109FF8  (file offset 0x09FF8)  text_line_set_text_id ======================================= */
/* GUESS: name. Sets a text line's text to the text with the id `textId` (screen_stack_get_text: its
   owner's list of texts, else the resource file), then frees that copy (the binary's tail call at
   0x0010a034). Verified against the binary under emulation (unicorn, callees stubbed): 435 cases, the
   same. */
void TextLine::setTextId(int32 textId)
{
  AECHAR *text = ((ScreenStack *)owner)->getText(textId);

  setText(text);
                    /* helper[27] void free(void *p)  (AEEHelperFuncs +0x6c, via *(base-4)) */
  (*g_pHelperFuncs->free)(text);
}

/* ==== 0x0010B650  (file offset 0x0B650)  text_line_create ============================================ */
/* GUESS: names. A text line's constructor (VTABLE_001016C0, 0x4c bytes, allocated when `line` is 0;
   returns 0 when out of memory): a UI element with its alignment (bits 4 left, 2 right, else centred; 0x20
   top, 0x10 bottom, else in the middle), AEE_FONT_NORMAL and that font's height (ascent + descent,
   IDisplay GetFontMetrics), and the text with the id `textId` when not 0 (text_line_set_text_id). Text
   boxes make one per line; the menus use them as labels. Verified against the binary under emulation
   (unicorn, callees stubbed): 6,238 cases, the same. */
TextLine::TextLine(int32 x, int32 y, int32 width, int32 height, int32 *owner, int32 textId, uint32 alignment) : UIElement((int16)x,(int16)y,(int16)width,(int16)height,owner)   /* 0x4c bytes */
{
  int ascent;
  int descent;

  this->alignment = alignment;
  text = (AECHAR *)0x0;
  font = 0x8000;
  (((ScreenStack *)this->owner)->display)->GetFontMetrics(0x8000, &ascent, &descent);
  this->height = ascent + descent;
  textWidth = 0;
  if (textId != 0)
    setTextId(textId);
}

