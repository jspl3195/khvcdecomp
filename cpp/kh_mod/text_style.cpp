/* text_style.cpp - TextStyle */
#include "kh_mod.hpp"

/* ==== 0x0010BA08  (file offset 0x0BA08)  text_style_create =========================================== */
/* GUESS: names. A text style's constructor (0x28 bytes, allocated when `style` is 0; returns 0 when out of
   memory): alignment 9 (centred), margins 6 x 4, no line spacing, AEE_FONT_NORMAL, no auto-size, and the
   colours of its type: 0 a light grey box (drawn with round corners by text_box_draw), 1 blue, 2 red, 3
   orange (these three framed, margins 15 x 6), 5 pale yellow, 4 and 6 (and any other) off-white; the text
   black unless framed. Verified against the binary under emulation (unicorn, callees stubbed): 3,276
   cases, the same. */
TextStyle::TextStyle(int32 type)   /* 0x28 bytes */
{
  uint32 fill = COLOR_PALE_LAVENDER;

  alignment = 9;
  horizontalMargin = 6;
  verticalMargin = 4;
  lineSpacing = 0;
  this->type = type;
  font = 0x8000;
  autoSize = 0;
  switch (type) {
  case 0:
    fill = COLOR_LIGHT_GREY;
    break;
  case 1:
    fillColor = COLOR_PALE_GREEN;
    primaryColor = COLOR_DARK_BLUE;
    borderColor = COLOR_BLUE;
    verticalMargin = 6;
    horizontalMargin = 0xf;
    return;
  case 2:
    fillColor = INTEGER_MINUS_28807;
    primaryColor = COLOR_DARK_PLUM;
    borderColor = COLOR_RUST;
    verticalMargin = 6;
    horizontalMargin = 0xf;
    return;
  case 3:
    fillColor = INTEGER_MINUS_6560;
    primaryColor = COLOR_BROWN;
    borderColor = COLOR_OCHRE;
    verticalMargin = 6;
    horizontalMargin = 0xf;
    return;
  case 5:
    fill = COLOR_CREAM;
    break;
  }
  fillColor = fill;
  primaryColor = 0xff000000u;
  borderColor = 0xff000000u;
}

