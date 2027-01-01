/* screen_stack.cpp - ScreenStack */
#include "kh_mod.hpp"

/* ==== 0x00101AD8  (file offset 0x01AD8)  screen_stack_handle_event =================================== */
/* GUESS: names. The menus' event handler: the events of the screen stack (KHApp.screens) and the select
   events of its screens' elements (UIElement.selectEvent, sent to their owner, the stack: the soft keys,
   the buttons, ui_element_handle_key, screen_handle_key), also sent by the web listener
   (screen_stack_on_web_event), the opening (0x5a), app_tick, the HUD and itself. Returns 1 for an event it
   handles, 0 for any other (0, 10, 0xd, 0x77 - 0x7b, 0x86, 0x87 among those of its jump tables).
   - Requests for app_tick (KHApp.field_cc): 2 a save (4), 5 (0x10), 8 the paused game resumed (the object
     script 0x21BF9442 with 0x3C5A569E; 5), 0x41 quit (0xd, the top screen closed), 0x71 the new level (the
     timer restarted; 0xe), 0x74 the saved level (0xf); 6 end the game (on a screen with the question box
     0x2d it asks first: Yes is 7), 7, 0x72 (the music stopped) and 0x73 (the request ended too) back to
     the opening: every screen closed, 1.
   - Screens: 1 Status, 3 Options, 4 the shop (4 items in a panel, id 300), 0xb Controls (7 key pickers,
     ids 400 - 406, over a ring of 13 key options: ScreenStack.keyOptions), 0xe Help, 0xf About (a
     scrolling box of the text with its key names filled in), 0x15 Items, 0x29 - 0x2c a shop item (Buy with
     enough munny), 0x5a the title menu, 0x40 / 0x83 the high scores (0x40 can update them, 0x82), 0x6a /
     0x6b the level's Jiminy page (ro_<level>_jtext.m3g; without one the picture: 0x6e, or 0x70 for 0x6b),
     0x6e / 0x6f / 0x70 / 0x7f the level's picture (ro_<level>_splash.png; 0x6f the downloaded level's,
     with Download / End; 0x7f with Download (0x81) / Back; 0x6e a new level: full health and MP, the
     states cleared, the game saved as replaygame.dat), 0x75 / 0x7e the level's summary (the game
     autosaved; 0x75 offers to send a score better than the level's record, 0x7c), 0x7c a new high score,
     0x88 a failed download.
   - Settings: 0xc / 0x11 cycle the sound / music volume 0, 20, 40, 60 (Progress.soundVolume, musicVolume;
     any other value stays) and set it on their sound sets; 0x46 / 0x48 the Controls' Save / Back (Back
     first gives every picker its key back), which close them (0x1f, the key options freed) once every
     control has a key; 0x10 back from the shop to the HUD's soft keys.
   - The game: 0x33 - 0x36 buy a shop item (10, 15, 10, 15 munny; Progress +0x5ac - +0x5b8) and back to the
     shop (0x84: two screens closed, 4); 0x3d Training (a reset progress, level "training"); 0x3e Continue
     (savegame.dat: without it a new game in "training", else its summary, its level's download offer or
     the level); 0x3f Replay (replaygame.dat); 0x76 the summary's Continue into the downloaded level
     (pBufc8, if its file is there, else the offer 0x6f).
   - The server: 0x64 / 0x81 download the level pBufc8 (field_60 0) or the level's update (1)
     (web_request_download, the old name kept in ScreenStack.savedLevelName), 0x7d send the score
     (web_request_post_rank, state 2), 0x82 send the records' names and best scores
     (web_request_post_rank_ex); each destroys the previous request first. 0x56 ends the request and closes
     its screen (0x85: with the opening's `running` set first, GUESS), 0x80 closes a download message and
     gives the screen under it a Menu soft key (7).
   Several events end by running another one (the binary calls itself: 0x00104de8). The texts of some soft
   keys and headings (TEXT_SELECT, TEXT_SAVE, TEXT_CONTINUE, TEXT_MENU, TEXT_REPLAY, TEXT_SUMMARY,
   TEXT_BUY_HEADING, TEXT_OF) and the volumes 40 and 60 are loaded into registers by the dispatch before
   the cases. Binary details kept: the Help / About box's height is kept in the slot then passed for its
   text (sp+0xb8), so a missing text (text_table_get_text leaves it) is that number; the high-score rows'
   line has the screen's height (dy) as its width; the Help / About else branch (text_box_set_text_id) is
   dead.
   Evidence: 0x00101af8 - 0x00101d58 (the compare tree and its jump tables `addls pc, pc, r2, lsl #2` for
   -1..16, 0x6d..0x72 and 0x74..0x88), 0x00101afc / 0x0010518c (`str r0, [sp, #0xbc]`: 1, and 0 for an
   event not handled), 0x00104364 (`str r0, [r1, #0xcc]`, field_cc), 0x00104de8 (`bl #0x101ad8`),
   0x00104240 (`bl #0x1090b8`, screen_stack_open), 0x00103818 (`add r1, r6, #100, #30`: ids 400 - 406),
   0x001045ec - 0x00104658 (the ring of 13 key options), 0x0010241c - 0x00102440 (`ldrsh r3, [r1, #6]` of
   the screen's rect), 0x0010492c / 0x00104998 (`str r0, [sp, #0xb8]`, then `add r2, sp, #0xb8`),
   0x00104bb8 - 0x00104c60 (`strne r0, [r4, #0x60]` / `streq r5, [r4, #0x60]`). Verified against the binary
   under emulation (unicorn, callees stubbed): 9 configurations by event, 3,000 cases each, the same. */
int32 ScreenStack::handleEvent(int32 event)
{
  Screen *screen;
  Screen *top;
  UIElement *element;
  UIElement *item;
  UIElement *previous;
  UIElement *panel;
  TextLine *line;
  TextLine *nameLine;
  TextBox *box;
  TextStyle *style;
  AEERect *rect;
  ISwerveObject *object;
  KeyOption *options;
  int32 *variable;
  int32 *settings[7];
  AECHAR *wide;
  AECHAR *part;
  AECHAR *first;
  char *text;
  char *names;
  char *scores;
  char *number;
  int32 textIds[7];
  int32 numbers[7];
  int32 colors[7];
  int32 selectEvents[5];
  int32 ids[5];
  int32 keyTexts[13];
  int32 keyCodes[13];
  int32 result;
  int32 i;
  int32 count;
  int32 x;
  int32 y;
  int32 width;
  int32 height;
  int32 gap;
  int32 margin;
  int32 rowY;
  int32 itemX;
  int32 itemWidth;
  int32 inset;
  int32 score;
  int32 best;
  int32 second;
  int32 textId;
  int32 bodyId;
  int32 price;
  int32 buyEvent;

  result = 1;
  switch (event) {
  case -1:   /* close the top screen */
    closeTop(1);
    break;
  case 1:   /* the Status screen: health, MP, the level rewards, experience, to the next level, level */
    app->gamePause();
    screen = new Screen(this, 1);
    screenAddHeading((UIElement *)screen, 0, TEXT_STATUS, 0);
    screen->setSoftKey(1, TEXT_NEXT, 0x15);
    screen->setSoftKey(2, TEXT_BACK, -1);
    memset(numbers, 0,0x1c);
    numbers[0] = (int32)app->progress->health;
    numbers[1] = app->progress->magicPoints;
    numbers[2] = app->progress->levelRewardTwoCount;
    numbers[3] = app->progress->levelRewardThreeCount;
    numbers[4] = app->progress->experience;
    numbers[5] = app->progress->levels[app->progress->level].experienceNeeded -
                 app->progress->experience;
    numbers[6] = app->progress->level;
    x = (int32)scale(0x96, 2);
    width = (int32)scale(700, 2);
    y = (int32)scale(0x82, 1);
    memcpy(textIds, (void *)DATA_AT_00127B6C, 0x1c);
    memcpy(colors, (void *)DATA_AT_00127B88, 0x1c);
    for (i = 0; i < 7; i++) {
      line = new TextLine(x, y, width, 0, (int32 *)this, textIds[i], 0x24);
      ((UIElement *)line)->primaryColor = (uint32)colors[i];
      screen->addChild((UIElement *)line, 0);
      line = new TextLine(x, y, width, 0, (int32 *)this, 0, 0x22);
      wide = (AECHAR *)operator new[](0x40);
      part = integerToWide(numbers[i]);
      if (part != (AECHAR *)0x0)
        (*g_pHelperFuncs->wstrcat)(wide, part);
      (*g_pHelperFuncs->free)(part);
      if (i < 2) {   /* health and MP: " of " their maximum */
        part = getText(TEXT_OF);
        (*g_pHelperFuncs->wstrcat)(wide, part);
        (*g_pHelperFuncs->free)(part);
        part = integerToWide(i == 0 ? (int32)app->progress->maximumHealth :
                                                     app->progress->maximumMagicPoints);
        if (part != (AECHAR *)0x0)
          (*g_pHelperFuncs->wstrcat)(wide, part);
        (*g_pHelperFuncs->free)(part);
      }
      line->setText(wide);
      operator delete[](wide);
      ((UIElement *)line)->primaryColor = (uint32)colors[i];
      screen->addChild((UIElement *)line, 0);
      y = (int32)scale(10, 1) + line->height + y;
      element = new UIElement((int16)x, (int16)y, (int16)width, 1, (int32 *)this);
      element->hasBackground = 1;
      element->primaryColor = 0xff000000;
      screen->addChild(element, 0);
      y = (int32)scale(10, 1) + element->rect->dy + y;
    }
    open((int32 *)screen);
    break;
  case 2:   /* save the game (app_tick) */
    app->field_cc = 4;
    break;
  case 3:   /* the Options menu */
    if (app->effects != (SoundSet *)0x0)
      app->effects->stop();
    if (app->levelSounds != (SoundSet *)0x0)
      app->levelSounds->stop();
    screen = new Screen(this, 1);
    screenAddHeading((UIElement *)screen, 0, TEXT_OPTIONS, 0);
    screen->setSoftKey(1, TEXT_SELECT, -2);
    screen->setSoftKey(2, TEXT_BACK, -1);
    memcpy(textIds, (void *)DATA_AT_00127BD4, 0x14);
    memcpy(selectEvents, (void *)DATA_AT_00127BE8, 0x14);
    memcpy(ids, (void *)DATA_AT_00127BFC, 0x14);
    if (app->progress->soundVolume == 0x14)   /* any other volume keeps the table's text */
      textIds[1] = TEXT_SOUND_LOW;
    else if (app->progress->soundVolume == 0x28)
      textIds[1] = TEXT_SOUND_MEDIUM;
    else if (app->progress->soundVolume == 0x3c)
      textIds[1] = TEXT_SOUND_HIGH;
    if (app->progress->musicVolume == 0x14)
      textIds[2] = TEXT_MUSIC_LOW;
    else if (app->progress->musicVolume == 0x28)
      textIds[2] = TEXT_MUSIC_MEDIUM;
    else if (app->progress->musicVolume == 0x3c)
      textIds[2] = TEXT_MUSIC_HIGH;
    x = (int32)scale(0x96, 2);
    y = (int32)scale(0xb4, 1);
    width = (int32)scale(700, 2);
    height = (int32)scale(0x5a, 1);
    menuAddButtons(screen, 5, (const int32 *)textIds, (const int32 *)selectEvents, (const int32 *)ids, MENU_ITEM_BUTTON, x, y, width, height, (int32)scale(0x10, 1), 1);
    app->context->setMusic(MUSIC_TRAINING);
    open((int32 *)screen);
    break;
  case 4:   /* the shop: four items with their prices in a framed panel, and the munny */
    app->gamePause();
    screen = new Screen(this, 1);
    screenAddHeading((UIElement *)screen, 0, TEXT_BUY_HEADING, TEXT_SELECT_AN_ITEM);
    screen->setSoftKey(1, TEXT_SELECT, -2);
    screen->setSoftKey(2, TEXT_BACK, 0x10);
    margin = (int32)scale(100, 2);
    y = (int32)scale(0x118, 1);
    width = ((UIElement *)screen)->rect->dx - margin * 2;
    panel = new UIElement((int16)margin, (int16)y, (int16)width, 0, (int32 *)this);
    panel->secondaryColor = COLOR_LIGHT_GREY;
    panel->primaryColor = 0xff000000;
    panel->hasBackground = 1;
    inset = (int32)scale(0x14, 2);
    gap = (int32)scale(0x14, 1);
    itemX = margin + inset;
    y = y + gap;
    itemWidth = width - inset * 2;
    line = new TextLine(itemX + inset, y, itemWidth - inset * 2, 0, (int32 *)this, TEXT_ITEM_HEADING, 0x24);
    panel->addChild((UIElement *)line, 0);
    line = new TextLine(itemX + inset, y, itemWidth - inset * 2, 0, (int32 *)this, TEXT_VALUE_HEADING, 0x22);
    panel->addChild((UIElement *)line, 0);
    y = (int32)scale(0x1e, 1) + line->height + y;
    textIds[0] = (int32)DATA_AT_00127C10[0];   /* the items' names: 4 words (ldm) */
    textIds[1] = (int32)DATA_AT_00127C10[1];
    textIds[2] = (int32)DATA_AT_00127C10[2];
    textIds[3] = (int32)DATA_AT_00127C1C[0];
    numbers[0] = (int32)DATA_AT_00127C20[0];   /* their prices */
    numbers[1] = (int32)DATA_AT_00127C20[1];
    numbers[2] = (int32)DATA_AT_00127C20[2];
    numbers[3] = (int32)DATA_AT_00127C20[3];
    selectEvents[0] = (int32)DATA_AT_00127C30[0];   /* their events (0x29 - 0x2c) */
    selectEvents[1] = (int32)DATA_AT_00127C30[1];
    selectEvents[2] = (int32)DATA_AT_00127C30[2];
    selectEvents[3] = (int32)DATA_AT_00127C30[3];
    previous = (UIElement *)0x0;
    for (i = 0; i < 4; i++) {
      item = new MenuItem(itemX, y, itemWidth, 0, (int32 *)this, MENU_ITEM_ROW, selectEvents[i], 1);
      ((MenuItem *)item)->label->setTextId(textIds[i]);
      ((UIElement *)((MenuItem *)item)->label)->rect->x = (int16)(((UIElement *)((MenuItem *)item)->label)->rect->x + inset);
      line = new TextLine(itemX, y, itemWidth - inset, 0, (int32 *)this, 0, 0x22);
      wide = integerToWide(numbers[i]);
      line->setText(wide);
      (*g_pHelperFuncs->free)(wide);
      item->addChild((UIElement *)line, 0);
      panel->addChild(item, 0);
      y = y + line->height;
      item->rect->dy = (int16)line->height;
      if (i == 0)
        ((MenuItem *)item)->setFocus(screen);
      else {
        ((MenuItem *)item)->setKeyTarget(AVK_UP, previous);
        ((MenuItem *)previous)->setKeyTarget(AVK_DOWN, item);
      }
      previous = item;
    }
    rowY = (int32)scale(0x2a8, 1);   /* the munny */
    line = new TextLine((int32)scale(500, 2), rowY, 0, 0, (int32 *)this, TEXT_MUNNY, 0x21);
    screen->addChild((UIElement *)line, 0);
    text = (char *)operator new[](0x20);
    (*g_pHelperFuncs->sprintf)(text, STRING_PERCENT_D, app->progress->munny);
    rowY = (int32)scale(INTEGER_735, 1);
    line = new TextLine((int32)scale(500, 2), rowY, 0, 0, (int32 *)this, 0, 0x21);
    app->context->stringToWide(&text, &wide);
    line->setText(wide);
    operator delete[](text);
    if (wide != (AECHAR *)0x0) {
      (*g_pHelperFuncs->free)(wide);
      wide = (AECHAR *)0x0;
    }
    screen->addChild((UIElement *)line, 0);
    panel->rect->dy = (int16)(y + gap - panel->rect->y);
    screen->addChild(panel, 300);
    open((int32 *)screen);
    break;
  case 5:   /* GUESS: "Loading" first (app_tick) */
    app->field_cc = 0x10;
    break;
  case 6:   /* end the game: asks first when the top screen has the question box (0x2d), else at once */
    app->context->stopMusic();
    top = (Screen *)topScreen();
    box = (TextBox *)top->findChild(0x2d);
    if (box != (TextBox *)0x0) {
      box->setTextId(TEXT_CONFIRM_END_GAME);
      top->setSoftKey(2, TEXT_BACK, 8);
      top->setSoftKey(1, TEXT_YES, 7);
    }
    else {
      closeAll();
      app->field_cc = 1;
    }
    break;
  case 0x73:   /* cancel a download: the request ends, then as 0x72 */
    if (webRequest != (WebRequest *)0x0)
      delete webRequest;
    webRequest = (WebRequest *)0x0;
    /* falls through */
  case 0x72:   /* leave the picture: the music stops, then as 7 */
    app->context->stopMusic();
    /* falls through */
  case 7:   /* back to the opening: every screen closes */
    if (app->hud != (Hud *)0x0)
      app->hud->setCinematic(0);
    closeAll();
    app->field_cc = 1;
    break;
  case 8:   /* GUESS: resume the paused game (the object script 0x21BF9442 with 0x3C5A569E) */
    app->context->runObjectScript(0x21BF9442, 0x3C5A569E);
    app->field_cc = 5;
    break;
  case 9:
    app->resume();
    break;
  case 0xb:   /* the Controls screen: 7 labels and their key pickers over a ring of 13 key options */
    screen = new Screen(this, 1);
    screenAddHeading((UIElement *)screen, 0, TEXT_CONTROLS, 0);
    screen->setSoftKey(1, TEXT_SAVE, 0x46);
    screen->setSoftKey(2, TEXT_BACK, 0x48);
    memcpy(textIds, (void *)DATA_AT_00127C40, 0x1c);
    x = (int32)scale(0x50, 2);
    y = (int32)scale(0xa0, 1);
    width = (int32)scale(0x348, 2);
    gap = (int32)scale(10, 1);
    for (i = 0; i < 7; i++) {
      line = new TextLine(x, y, 0, 0, (int32 *)this, textIds[i], 0x24);
      screen->addChild((UIElement *)line, 0);
      height = line->height;
      y = height + gap + y;
      element = new UIElement((int16)x, (int16)y, (int16)width, 1, (int32 *)this);
      element->hasBackground = 1;
      element->primaryColor = COLOR_PALE_LILAC;
      screen->addChild(element, 0);
      y = y + gap;
    }
    memset(settings, 0,0x1c);
    for (i = 0; i < 7; i++)
      settings[i] = &app->progress->controls[i];
    memcpy(keyTexts, (void *)DATA_AT_00127C5C, 0x34);
    memcpy(keyCodes, (void *)DATA_AT_00127C90, 0x34);
    keyOptions = (KeyOption *)operator new[](0xd0);
    for (i = 0; i < 13; i++) {
      keyOptions[i].label = keyTexts[i];
      keyOptions[i].keyCode = keyCodes[i];
      if (i > 0) {   /* linked in a ring of 13 */
        keyOptions[i - 1].next = &keyOptions[i];
        keyOptions[i].previous = &keyOptions[i - 1];
        if (i == 12) {
          options = keyOptions;
          options[12].next = options;
          options = keyOptions;
          options[0].previous = &options[12];
        }
      }
    }
    x = (int32)scale(0x230, 2);
    y = (int32)scale(0xa0, 1);
    width = (int32)scale(0x140, 2);
    previous = (UIElement *)0x0;
    for (i = 0; i < 7; i++) {
      /* the pickers' height is the last label's */
      item = new MenuItem(x, y, width, height, (int32 *)this, MENU_ITEM_KEY_PICKER, 0, 0);
      ((MenuItem *)item)->keyPickerSetup(keyOptions, (int32 *)settings[i], i);
      screen->addChild(item, i + 400);
      keyPickers[i] = item;
      y = item->rect->dy + gap + gap + y;
      if (i == 0)
        ((MenuItem *)item)->setFocus(screen);
      else {
        ((MenuItem *)item)->setKeyTarget(AVK_UP, previous);
        ((MenuItem *)previous)->setKeyTarget(AVK_DOWN, item);
      }
      previous = item;
    }
    open((int32 *)screen);
    break;
  case 0xc:   /* the Options' sound volume: 0, 20, 40, 60, 0, ... (any other value stays) */
    textId = 0;
    if (app->progress->soundVolume == 0) {
      app->progress->soundVolume = 0x14;
      textId = TEXT_SOUND_LOW;
    }
    else if (app->progress->soundVolume == 0x14) {
      app->progress->soundVolume = 0x28;
      textId = TEXT_SOUND_MEDIUM;
    }
    else if (app->progress->soundVolume == 0x28) {
      app->progress->soundVolume = 0x3c;
      textId = TEXT_SOUND_HIGH;
    }
    else if (app->progress->soundVolume == 0x3c) {
      app->progress->soundVolume = 0;
      textId = TEXT_SOUND_OFF;
    }
    element = (UIElement *)((UIElement *)topScreen())->findChild(200);
    ((MenuItem *)element)->label->setTextId(textId);
    if (app->effects != (SoundSet *)0x0)
      app->effects->setVolume(app->progress->soundVolume);
    if (app->levelSounds != (SoundSet *)0x0)
      app->levelSounds->setVolume(app->progress->soundVolume);
    break;
  case 0xe:   /* Help and About: a scrolling text box of the text, with its key names filled in */
  case 0xf:
    textId = TEXT_HELP;
    bodyId = TEXT_HELP_BODY;
    if (event == 0xf) {
      textId = TEXT_ABOUT;
      bodyId = TEXT_ABOUT_BODY;
    }
    screen = new Screen(this, 1);
    screenAddHeading((UIElement *)screen, 0, textId, 0);
    screen->setSoftKey(2, TEXT_BACK, -1);
    style = new TextStyle(5);
    style->alignment = 0x24;
    style->fillColor = COLOR_LIGHT_GREY;
    /* the binary keeps the height in the slot it then passes for the text (sp+0xb8): a missing text
       (text_table_get_text leaves it) is that number */
    text = (char *)scale(600, 1);
    width = (int32)scale(800, 2);
    y = (int32)scale(200, 1);
    box = new TextBox((int32)scale(100, 2), y, width, (int32)text, (int32 *)this, style);
    if (event == 0xe || event == 0xf) {
      app->texts->getText(bodyId, &text);
      app->context->textExpandKeyNames(&text);
      app->context->stringToWide(&text, &wide);
      box->setText(wide, 0);
      (*g_pHelperFuncs->free)(text);
      (*g_pHelperFuncs->free)(wide);
    }
    else
      box->setTextId(bodyId);   /* dead: only 0xe and 0xf come here */
    screen->addChild((UIElement *)box, 0);
    screen->focus = (UIElement *)box;
    open((int32 *)screen);
    break;
  case 0x10:   /* leave the shop: the HUD's soft keys again */
    closeTop(1);
    app->hud->setSoftKey(1, TEXT_SAVE, 2);
    app->hud->setSoftKey(2, TEXT_SHOP, 4);
    break;
  case 0x11:   /* the Options' music volume, as 0xc */
    textId = 0;
    if (app->progress->musicVolume == 0) {
      app->progress->musicVolume = 0x14;
      textId = TEXT_MUSIC_LOW;
    }
    else if (app->progress->musicVolume == 0x14) {
      app->progress->musicVolume = 0x28;
      textId = TEXT_MUSIC_MEDIUM;
    }
    else if (app->progress->musicVolume == 0x28) {
      app->progress->musicVolume = 0x3c;
      textId = TEXT_MUSIC_HIGH;
    }
    else if (app->progress->musicVolume == 0x3c) {
      app->progress->musicVolume = 0;
      textId = TEXT_MUSIC_OFF;
    }
    element = (UIElement *)((UIElement *)topScreen())->findChild(0xc9);
    ((MenuItem *)element)->label->setTextId(textId);
    if (app->context->sounds[0] != (SoundSet *)0x0)
      app->context->sounds[0]->setVolume(app->progress->musicVolume);
    if (app->context->sounds[1] != (SoundSet *)0x0)
      app->context->sounds[1]->setVolume(app->progress->musicVolume);
    break;
  case 0x15:   /* the Items screen: munny, the four items' counts and the script's collectables */
    screen = new Screen(this, 1);
    screenAddHeading((UIElement *)screen, 0, TEXT_ITEMS, 0);
    screen->setSoftKey(2, TEXT_BACK, 0x1f);
    memcpy(textIds, (void *)DATA_AT_00127BA4, 0x18);
    variable = app->progress->findVariable(STRING_COLLECTABLES);
    count = 0;
    if (variable != 0)
      count = *variable;
    memset(numbers, 0,0x18);
    numbers[0] = app->progress->munny;
    numbers[1] = app->progress->field_5ac;
    numbers[2] = app->progress->field_5b0;
    numbers[3] = app->progress->field_5b4;
    numbers[4] = app->progress->field_5b8;
    numbers[5] = count;
    memcpy(colors, (void *)DATA_AT_00127BBC, 0x18);
    x = (int32)scale(0x96, 2);
    y = (int32)scale(0x82, 1);
    width = (int32)scale(700, 2);
    count = (app->progress->collectablesText != (AECHAR *)0x0 &&
             app->progress->collectables > 0) ? 6 : 5;
    for (i = 0; i < count; i++) {
      line = new TextLine(x, y, width, 0, (int32 *)this, textIds[i], 0x24);
      ((UIElement *)line)->primaryColor = (uint32)colors[i];
      if (i == 5)   /* the collectables' name */
        line->setText(app->progress->collectablesText);
      screen->addChild((UIElement *)line, 0);
      line = new TextLine(x, y, width, 0, (int32 *)this, 0, 0x22);
      wide = (AECHAR *)operator new[](0x40);
      part = integerToWide(numbers[i]);
      if (part != (AECHAR *)0x0)
        (*g_pHelperFuncs->wstrcat)(wide, part);
      if (i == 5) {   /* " of " their number */
        first = getText(TEXT_OF);
        (*g_pHelperFuncs->wstrcat)(wide, first);
        (*g_pHelperFuncs->free)(first);
        first = integerToWide(app->progress->collectables);
        if (first != (AECHAR *)0x0)
          (*g_pHelperFuncs->wstrcat)(wide, first);
        (*g_pHelperFuncs->free)(first);
      }
      line->setText(wide);
      (*g_pHelperFuncs->free)(wide);
      (*g_pHelperFuncs->free)(part);
      screen->addChild((UIElement *)line, 0);
      y = (int32)scale(10, 1) + line->height + y;
      element = new UIElement((int16)x, (int16)y, (int16)width, 1, (int32 *)this);
      element->hasBackground = 1;
      element->primaryColor = 0xff000000;
      screen->addChild(element, 0);
      y = (int32)scale(10, 1) + element->rect->dy + y;
    }
    open((int32 *)screen);
    break;
  case 0x48:   /* the Controls' Back: every picker gets its key back, then as Save */
    for (i = 0; i < 7; i++)
      ((MenuItem *)((UIElement *)topScreen())->findChild(i + 400))->keyPickerRestoreOriginal();
    /* falls through */
  case 0x46:   /* the Controls' Save: stays open while a control has no key */
    top = (Screen *)topScreen();
    keyPickerUnbindDuplicates(((MenuItem *)top->focus)->index);
    if (allKeysBound() == 0)
      break;
    /* falls through */
  case 0x1f:   /* close the Controls (or Items) screen and free the key options */
    closeTop(1);
    operator delete[](keyOptions);
    keyOptions = (KeyOption *)0x0;
    break;
  case 0x29:   /* the shop's items: a Potion, a Hi-Potion, an Ether and an Elixir */
  case 0x2a:
  case 0x2b:
  case 0x2c:
    bodyId = TEXT_POTION_HELP;
    price = 10;
    buyEvent = 0x33;
    if (event == 0x2a) {
      buyEvent = 0x34;
      price = 15;
      bodyId = TEXT_HI_POTION_HELP;
    }
    else if (event == 0x2b) {
      bodyId = TEXT_ETHER_HELP;
      buyEvent = 0x35;
    }
    else if (event == 0x2c) {
      bodyId = TEXT_ELIXIR_HELP;
      price = 15;
      buyEvent = 0x36;
    }
    screen = new Screen(this, 1);
    screenAddHeading((UIElement *)screen, 0, TEXT_BUY_HEADING, 0);
    screen->setSoftKey(2, TEXT_BACK, 0x84);
    if (app->progress->munny >= price)
      screen->setSoftKey(1, TEXT_BUY, buyEvent);
    rect = ((UIElement *)((UIElement *)topScreen())->findChild(300))->rect;
    style = new TextStyle(5);
    style->alignment = 0x24;
    style->fillColor = COLOR_LIGHT_GREY;
    box = new TextBox(rect->x, rect->y, rect->dx, rect->dy, (int32 *)this, style);
    box->setTextId(bodyId);
    screen->addChild((UIElement *)box, 0);
    rowY = (int32)scale(0x2a8, 1);   /* the munny */
    line = new TextLine((int32)scale(500, 2), rowY, 0, 0, (int32 *)this, TEXT_MUNNY, 0x21);
    screen->addChild((UIElement *)line, 0);
    text = (char *)operator new[](0x20);
    (*g_pHelperFuncs->sprintf)(text, STRING_PERCENT_D, app->progress->munny);
    rowY = (int32)scale(INTEGER_735, 1);
    line = new TextLine((int32)scale(500, 2), rowY, 0, 0, (int32 *)this, 0, 0x21);
    app->context->stringToWide(&text, &wide);
    line->setText(wide);
    operator delete[](text);
    if (wide != (AECHAR *)0x0) {
      (*g_pHelperFuncs->free)(wide);
      wide = (AECHAR *)0x0;
    }
    screen->addChild((UIElement *)line, 0);
    open((int32 *)screen);
    break;
  case 0x33:   /* buy a Potion (10 munny) */
    app->progress->munny = app->progress->munny - 10;
    app->progress->field_5ac = app->progress->field_5ac + 1;
    handleEvent(0x84);
    break;
  case 0x34:   /* buy a Hi-Potion (15) */
    app->progress->munny = app->progress->munny - 15;
    app->progress->field_5b0 = app->progress->field_5b0 + 1;
    handleEvent(0x84);
    break;
  case 0x35:   /* buy an Ether (10) */
    app->progress->munny = app->progress->munny - 10;
    app->progress->field_5b4 = app->progress->field_5b4 + 1;
    handleEvent(0x84);
    break;
  case 0x36:   /* buy an Elixir (15) */
    app->progress->munny = app->progress->munny - 15;
    app->progress->field_5b8 = app->progress->field_5b8 + 1;
    handleEvent(0x84);
    break;
  case 0x3d:   /* Training: a reset progress in the level "training" */
    app->progress->reset();
    app->context->stringReplace(STRING_TRAINING_00127D10, &app->pBufc4);
    handleEvent(0x6a);
    break;
  case 0x3e:   /* Continue: the saved game, its summary, its download or its level */
    if (app->progress->load(STRING_SAVEGAME_DOT_DAT_00127CF4) == 0) {
      app->context->stringReplace(STRING_TRAINING_00127D10, &app->pBufc4);
      app->progress->newGame();
      handleEvent(0x6a);
    }
    else if (app->progress->summaryPending != 0)
      handleEvent(0x70);
    else if (app->progress->fileExists(app->pBufc4, 1) == 0) {
      if (app->pBufc8 != (char *)0x0) {
        (*g_pHelperFuncs->free)(app->pBufc8);
        app->pBufc8 = (char *)0x0;
      }
      app->context->stringReplace(app->pBufc4, &app->pBufc8);
      handleEvent(0x7f);
    }
    else if (app->progress->levelLoaded != 0)
      handleEvent(0x70);
    else
      handleEvent(0x6b);
    break;
  case 0x3f:   /* Replay: the game saved before the level */
    closeTop(1);
    app->progress->load(STRING_REPLAYGAME_DOT_DAT);
    handleEvent(0x6b);
    break;
  case 0x41:   /* GUESS: quit (app_tick) */
    closeTop(1);
    app->field_cc = 0xd;
    break;
  case 0x5a:   /* the title menu: a column of 5 buttons */
    screen = new Screen(this, 0);
    screen->kind = SCREEN_TITLE;
    memcpy(textIds, (void *)DATA_AT_00127ADC, 0x14);
    memcpy(selectEvents, (void *)DATA_AT_00127AF0, 0x14);
    x = (int32)scale(0x208, 2);
    y = (int32)scale(400, 1);
    width = (int32)scale(0x208, 2);
    height = (int32)scale(0x5a, 1);
    menuAddButtons(screen, 5, (const int32 *)textIds, (const int32 *)selectEvents, (const int32 *)0x0, MENU_ITEM_TITLE_BUTTON, x, y, width, height, (int32)scale(0x1e, 1), 1);
    open((int32 *)screen);
    break;
  case 0x85:   /* GUESS: as 0x56, with the opening running again first */
    if (app->intro != (Intro *)0x0)
      app->intro->running = 1;
    /* falls through */
  case 0x56:   /* cancel a ranking: the request ends and its screen closes */
    if (webRequest != (WebRequest *)0x0)
      delete webRequest;
    webRequest = (WebRequest *)0x0;
    closeTop(1);
    break;
  case 0x64:   /* download the level (field_60 0), or 0x81 its update (field_60 1) */
  case 0x81:
    top = (Screen *)topScreen();
    top->setSoftKey(2, TEXT_CANCEL, 0x73);
    top->setSoftKey(1, 0, 0);
    height = (int32)scale(100, 1);
    width = ((UIElement *)top)->rect->dx - (int32)scale(100, 2) * 2;
    y = (int32)scale(INTEGER_790, 1);
    item = new MenuItem((int32)scale(100, 2), y, width, height, (int32 *)this, MENU_ITEM_PROGRESS_BAR, 0, 1);
    top->addChild(item, 700);
    style = new TextStyle(6);
    style->alignment = 0x21;
    box = new TextBox(0, (int32)scale(800, 1), ((UIElement *)top)->rect->dx, ((UIElement *)top)->rect->dy, (int32 *)this, style);
    box->setTextId(TEXT_DOWNLOADING);
    top->addChild((UIElement *)box, 500);
    if (savedLevelName != (char *)0x0) {
      (*g_pHelperFuncs->free)(savedLevelName);
      savedLevelName = (char *)0x0;
    }
    app->context->stringReplace(app->pBufc4, &savedLevelName);
    app->context->stringReplace(app->pBufc8, &app->pBufc4);
    if (app->pBufc8 != (char *)0x0) {
      (*g_pHelperFuncs->free)(app->pBufc8);
      app->pBufc8 = (char *)0x0;
    }
    field_60 = event != 100;
    if (webRequest != (WebRequest *)0x0)
      delete webRequest;
    webRequest = new WebRequest((int32)this, (WebRequestListener)ScreenStack::onWebEvent);
    app->progress->addPlayTime();
    webRequest->download(app->pBufc4, 0, app->progress->userId, app->progress->playTime);
    break;
  case 0x6a:   /* the level's Jiminy page (ro_<level>_jtext.m3g), if it has one */
  case 0x6b:
    text = (char *)operator new[](0x20);
    (*g_pHelperFuncs->sprintf)(text, STRING_PERCENT_S_PERCENT_S_PERCENT_S_00127D44, STRING_RO, app->pBufc4, STRING_JTEXT_DOT_M3G);
    object = app->context->m3gLoadLastObject(text);
    operator delete[](text);
    if (object == (ISwerveObject *)0x0)
      handleEvent(event == 0x6b ? 0x70 : 0x6e);
    else {
      app->gamePause();
      screen = new Screen(this, 0);
      item = new MenuItem(0, 0, this->rect->dx, this->rect->dy, (int32 *)this, MENU_ITEM_PICTURE, 0, 1);
      screen->addChild(item, 0);
      item = new MenuItem(0, 0, 0x1e, 0x33, (int32 *)this, MENU_ITEM_PICTURE, 0, 1);
      ((MenuItem *)item)->loadImage(STRING_JIMINY_ICON_DOT_PNG);
      screen->addChild(item, 0);
      text = (char *)0x0;
      app->context->userParameterGetText(object, 0x0AE069A1, &text);
      object->Release();
      if (text != (char *)0x0) {
        style = new TextStyle(6);
        style->alignment = 0x24;
        height = (int32)scale(600, 1);
        width = (int32)scale(800, 2);
        box = new TextBox(0x19, (int32)scale(200, 1), width, height, (int32 *)this, style);
        app->context->stringToWide(&text, &wide);
        box->setText(wide, 0);
        (*g_pHelperFuncs->free)(text);
        (*g_pHelperFuncs->free)(wide);
        screen->addChild((UIElement *)box, 800);
      }
      screen->setSoftKey(1, TEXT_CONTINUE, 0x6c);
      open((int32 *)screen);
    }
    break;
  case 0x6c:   /* Continue on the Jiminy page: its next page (box 800), or the level's picture */
  case 0x6d:
    top = (Screen *)topScreen();
    if (((TextBox *)top->findChild(800))->scrollDown() == 1)
      top->render();
    else
      handleEvent(event == 0x6d ? 0x70 : 0x6e);
    break;
  case 0x6e:   /* the level's picture (ro_<level>_splash.png): 0x6e a new level, 0x70 a saved one, */
  case 0x6f:   /* 0x6f the download's (pBufc8) offer, 0x7f the level's update offer */
  case 0x70:
  case 0x7f:
    screen = new Screen(this, 0);
    screen->kind = SCREEN_PICTURE;
    item = new MenuItem(0, 0, this->rect->dx, this->rect->dy, (int32 *)this, MENU_ITEM_PICTURE, 0, 1);
    text = (char *)operator new[](0x20);
    (*g_pHelperFuncs->sprintf)(text, STRING_PERCENT_S_PERCENT_S_PERCENT_S_00127D44, STRING_RO, event == 0x6f ? app->pBufc8 : app->pBufc4, STRING_SPLASH_DOT_PNG);
    ((MenuItem *)item)->loadImage(text);
    operator delete[](text);
    screen->addChild(item, 0);
    if (event == 0x6f) {
      screen->setSoftKey(1, TEXT_DOWNLOAD, 100);
      screen->setSoftKey(2, TEXT_END, 0x72);
    }
    else if (event == 0x7f) {
      screen->setSoftKey(1, TEXT_DOWNLOAD, 0x81);
      screen->setSoftKey(2, TEXT_BACK, -1);
    }
    else {
      app->context->setMusic(MUSIC_LEVEL);
      screen->setSoftKey(2, 0, 0);
      if (event == 0x70)
        screen->setSoftKey(1, TEXT_CONTINUE, 0x74);
      else {   /* a new level: full health and MP, no states, the game saved for a replay */
        screen->setSoftKey(1, TEXT_CONTINUE, 0x71);
        app->progress->health = app->progress->maximumHealth;
        app->progress->magicPoints = app->progress->maximumMagicPoints;
        app->progress->clearStates();
        app->progress->setStatus(STRING_OUT_OF_MAGIC_00127D78, 0);
        app->progress->save(STRING_REPLAYGAME_DOT_DAT);
      }
    }
    open((int32 *)screen);
    break;
  case 0x71:   /* start the new level (app_tick) */
    app->restartTimer();
    app->field_cc = 0xe;
    break;
  case 0x74:   /* continue the saved level (app_tick) */
    app->field_cc = 0xf;
    break;
  case 0x75:   /* the level's summary: the game saved (autosave), munny, the rewards, experience, level, */
               /* score; a better score than the level's record offers to send it (0x7c) */
    app->gamePause();
    if (app->progress->summaryPending == 0 && app->pBufc8 != (char *)0x0) {
      app->progress->summaryPending = 1;
      app->progress->save(STRING_SAVEGAME_DOT_DAT_00127CF4);
    }
    app->progress->summaryPending = 0;
    screen = new Screen(this, 1);
    screenAddHeading((UIElement *)screen, 0, TEXT_SUMMARY, TEXT_GAME_AUTOSAVED);
    if (app->pBufc8 != (char *)0x0 && (*g_pHelperFuncs->strlen)(app->pBufc8) != 0)
      screen->setSoftKey(1, TEXT_CONTINUE, 0x76);
    else {
      app->progress->summaryPending = 1;
      app->progress->save(STRING_SAVEGAME_DOT_DAT_00127CF4);
      screen->setSoftKey(1, TEXT_MENU, 6);
    }
    screen->setSoftKey(2, TEXT_REPLAY, 0x3f);
    score = app->progress->score();
    memset(numbers, 0,0x18);
    numbers[0] = app->progress->munny;
    numbers[1] = app->progress->levelRewardTwoCount;
    numbers[2] = app->progress->levelRewardThreeCount;
    numbers[3] = app->progress->experience;
    numbers[4] = app->progress->level;
    numbers[5] = score;
    x = (int32)scale(0x96, 2);
    width = (int32)scale(700, 2);
    y = (int32)scale(0xfa, 1);
    memcpy(textIds, (void *)DATA_AT_00127B04, 0x18);
    memcpy(colors, (void *)DATA_AT_00127B1C, 0x18);
    for (i = 0; i < 6; i++) {
      line = new TextLine(x, y, width, 0, (int32 *)this, textIds[i], 0x24);
      ((UIElement *)line)->primaryColor = (uint32)colors[i];
      screen->addChild((UIElement *)line, 0);
      line = new TextLine(x, y, width, 0, (int32 *)this, 0, 0x22);
      wide = (AECHAR *)operator new[](0x40);
      part = integerToWide(numbers[i]);
      if (part != (AECHAR *)0x0)
        (*g_pHelperFuncs->wstrcat)(wide, part);
      (*g_pHelperFuncs->free)(part);
      line->setText(wide);
      operator delete[](wide);
      ((UIElement *)line)->primaryColor = (uint32)colors[i];
      screen->addChild((UIElement *)line, 0);
      y = (int32)scale(10, 1) + line->height + y;
      element = new UIElement((int16)x, (int16)y, (int16)width, 1, (int32 *)this);
      element->hasBackground = 1;
      screen->addChild(element, 0);
      y = (int32)scale(10, 1) + element->rect->dy + y;
    }
    open((int32 *)screen);
    if ((*g_pHelperFuncs->strcmp)(app->pBufc4, STRING_TRAINING_00127D10) != 0) {
      best = 0;
      app->progress->findRecord(app->pBufc4, &best, &second);
      if (score > best) {
        app->progress->setRecord(app->pBufc4, score, -1);
        handleEvent(0x7c);
      }
    }
    /* FIXED (GAME_BUGS.md, "A better score for a known level is not saved at once"): the binary saved the
       records before the new best was stored (0x00102dc4 follows records_save), so a better score for a
       level that had a record was written only by a later save. Here the save comes after. */
    app->progress->recordsSave();
    break;
  case 0x76:   /* the summary's Continue: the downloaded level (pBufc8) becomes the level */
    if (app->progress->fileExists(app->pBufc8, 1) == 0)
      handleEvent(0x6f);
    else {
      app->context->stringReplace(app->pBufc8, &app->pBufc4);
      (*g_pHelperFuncs->free)(app->pBufc8);
      app->pBufc8 = (char *)0x0;
      app->progress->levelLoaded = 0;
      app->progress->save(STRING_SAVEGAME_DOT_DAT_00127CF4);
      handleEvent(0x6a);
    }
    break;
  case 0x7c:   /* a new high score: send it? */
    screen = new Screen(this, 1);
    screenAddHeading((UIElement *)screen, 0, TEXT_HIGH_SCORE, TEXT_NEW_HIGH_SCORE);
    screen->setSoftKey(1, TEXT_YES, 0x7d);
    screen->setSoftKey(2, TEXT_NO, -1);
    open((int32 *)screen);
    break;
  case 0x7d:   /* send the level's score (web_request_post_rank, state 2) */
    top = (Screen *)topScreen();
    style = new TextStyle(6);
    style->alignment = 0x21;
    box = new TextBox(0, (int32)scale(700, 1), ((UIElement *)top)->rect->dx, ((UIElement *)top)->rect->dy, (int32 *)this, style);
    box->setTextId(TEXT_SENDING);
    top->addChild((UIElement *)box, 500);
    top->setSoftKey(1, 0, 0);
    top->setSoftKey(2, TEXT_CANCEL, 0x56);
    if (webRequest != (WebRequest *)0x0)
      delete webRequest;
    webRequest = new WebRequest((int32)this, (WebRequestListener)ScreenStack::onWebEvent);
    score = app->progress->score();
    app->progress->addPlayTime();
    webRequest->postRank(2, app->progress->userId, score, app->pBufc4, app->progress->playTime, app->progress->launchCount, (char *)0x0);
    top->render();
    break;
  case 0x7e:   /* the summary after the ranking: as 0x75, with the level's record and its rank */
    screen = new Screen(this, 1);
    screenAddHeading((UIElement *)screen, 0, TEXT_SUMMARY, TEXT_GAME_AUTOSAVED);
    if (app->pBufc8 != (char *)0x0 && (*g_pHelperFuncs->strlen)(app->pBufc8) != 0)
      screen->setSoftKey(1, TEXT_CONTINUE, 0x76);
    else {
      app->progress->summaryPending = 1;
      app->progress->save(STRING_SAVEGAME_DOT_DAT_00127CF4);
      screen->setSoftKey(1, TEXT_MENU, 6);
    }
    screen->setSoftKey(2, TEXT_REPLAY, 0x3f);
    best = 0;
    second = 0;
    app->progress->findRecord(app->pBufc4, &best, &second);
    memset(numbers, 0,0x1c);
    numbers[0] = app->progress->munny;
    numbers[1] = app->progress->levelRewardTwoCount;
    numbers[2] = app->progress->levelRewardThreeCount;
    numbers[3] = app->progress->experience;
    numbers[4] = app->progress->level;
    numbers[5] = best;
    numbers[6] = second;
    x = (int32)scale(0x96, 2);
    width = (int32)scale(700, 2);
    y = (int32)scale(0xfa, 1);
    memcpy(textIds, (void *)DATA_AT_00127B34, 0x1c);
    memcpy(colors, (void *)DATA_AT_00127B50, 0x1c);
    for (i = 0; i < 7; i++) {
      line = new TextLine(x, y, width, 0, (int32 *)this, textIds[i], 0x24);
      ((UIElement *)line)->primaryColor = (uint32)colors[i];
      screen->addChild((UIElement *)line, 0);
      line = new TextLine(x, y, width, 0, (int32 *)this, 0, 0x22);
      wide = (AECHAR *)operator new[](0x40);
      part = integerToWide(numbers[i]);
      if (part != (AECHAR *)0x0)
        (*g_pHelperFuncs->wstrcat)(wide, part);
      (*g_pHelperFuncs->free)(part);
      line->setText(wide);
      operator delete[](wide);
      ((UIElement *)line)->primaryColor = (uint32)colors[i];
      screen->addChild((UIElement *)line, 0);
      y = (int32)scale(10, 1) + line->height + y;
      element = new UIElement((int16)x, (int16)y, (int16)width, 1, (int32 *)this);
      element->hasBackground = 1;
      element->primaryColor = 0xff000000;
      screen->addChild(element, 0);
      y = (int32)scale(10, 1) + element->rect->dy + y;
    }
    open((int32 *)screen);
    break;
  case 0x80:   /* back from a download message: the screen under it gets its Menu soft key */
    closeTop(1);
    ((Screen *)topScreen())->setSoftKey(1, TEXT_MENU, 7);
    break;
  case 0x82:   /* send the records (web_request_post_rank_ex): their names and best scores, "~"-joined */
    top = (Screen *)topScreen();
    style = new TextStyle(6);
    style->alignment = 0x21;
    box = new TextBox(0, (int32)scale(700, 1), ((UIElement *)top)->rect->dx, ((UIElement *)top)->rect->dy, (int32 *)this, style);
    box->setTextId(TEXT_DOWNLOADING);
    top->addChild((UIElement *)box, 500);
    names = (char *)operator new[](0x100);
    scores = (char *)operator new[](0x80);
    count = 0;
    for (i = 0; i < 25; i++)
      if (app->progress->recordNames[i] != (char *)0x0 &&
          (*g_pHelperFuncs->strcmp)(app->progress->recordNames[i], (const char *)DATA_AT_00127D2C) != 0) {
        if (count != 0) {
          (*g_pHelperFuncs->strcat)(names, (const char *)DATA_AT_00127D30);
          (*g_pHelperFuncs->strcat)(scores, (const char *)DATA_AT_00127D30);
        }
        (*g_pHelperFuncs->strcat)(names, app->progress->recordNames[i]);
        best = 0;
        second = 0;
        app->progress->findRecord(app->progress->recordNames[i], &best, &second);
        number = (char *)operator new[](0x40);
        (*g_pHelperFuncs->sprintf)(number, STRING_PERCENT_D, best);
        (*g_pHelperFuncs->strcat)(scores, number);
        operator delete[](number);
        count = count + 1;
      }
    top->setSoftKey(1, 0, 0);
    top->setSoftKey(2, TEXT_CANCEL, 0x56);
    if (webRequest != (WebRequest *)0x0)
      delete webRequest;
    webRequest = new WebRequest((int32)this, (WebRequestListener)ScreenStack::onWebEvent);
    app->progress->addPlayTime();
    webRequest->postRankEx(app->progress->userId, names, scores, app->progress->playTime, app->progress->launchCount);
    operator delete[](names);
    operator delete[](scores);
    top->render();
    break;
  case 0x40:   /* the high scores: the records, newest first, with their best score and rank; */
  case 0x83:   /* 0x40 can update them (0x82), 0x83 (after an update) cannot */
    screen = new Screen(this, 1);
    screen->kind = SCREEN_HIGH_SCORES;
    screenAddHeading((UIElement *)screen, 0, TEXT_HIGH_SCORES, TEXT_SCORE_FORMULA);
    y = (int32)scale(0xfa, 1);
    line = new TextLine((int32)scale(0x32, 2), y, 0, 0, (int32 *)this, TEXT_LEVEL, 0x24);
    screen->addChild((UIElement *)line, 0);
    line = new TextLine(0, (int32)scale(0xfa, 1), ((UIElement *)screen)->rect->dx, 0, (int32 *)this, TEXT_SCORE, 0x21);
    screen->addChild((UIElement *)line, 0);
    y = (int32)scale(0xfa, 1);
    line = new TextLine((int32)scale(0x3b6, 2), y, 0, 0, (int32 *)this, TEXT_RANK, 0x22);
    screen->addChild((UIElement *)line, 0);
    count = 1;
    for (i = 24; i >= 0; i--)
      if (app->progress->recordNames[i] != (char *)0x0 &&
          (*g_pHelperFuncs->strcmp)(app->progress->recordNames[i], (const char *)DATA_AT_00127D2C) != 0) {
        rowY = count * 100 + 0xfa;
        y = (int32)scale(rowY, 1);
        nameLine = new TextLine((int32)scale(0x32, 2), y, 0, 0, (int32 *)this, 0, 0x24);
        wide = (AECHAR *)operator new[](0x80);
        (*g_pHelperFuncs->strtowstr)(app->progress->recordNames[i], wide, 0x40);
        first = (AECHAR *)operator new[](4);   /* the name's first letter in capitals */
        first[0] = wide[0];
        (*g_pHelperFuncs->wstrupper)(first);
        wide[0] = first[0];
        operator delete[](first);
        nameLine->setText(wide);
        operator delete[](wide);
        screen->addChild((UIElement *)nameLine, 0);
        best = 0;
        second = 0;
        app->progress->findRecord(app->progress->recordNames[i], &best, &second);
        line = new TextLine(0, (int32)scale(rowY, 1), ((UIElement *)screen)->rect->dx, 0, (int32 *)this, 0, 0x21);
        wide = (AECHAR *)operator new[](0x80);
        number = (char *)operator new[](0x40);
        (*g_pHelperFuncs->sprintf)(number, STRING_PERCENT_D, best);
        (*g_pHelperFuncs->strtowstr)(number, wide, 0x40);
        line->setText(wide);
        operator delete[](wide);
        operator delete[](number);
        screen->addChild((UIElement *)line, 0);
        if (second != -1) {   /* a rank from the server */
          y = (int32)scale(rowY, 1);
          line = new TextLine((int32)scale(0x3b6, 2), y, 0, 0, (int32 *)this, 0, 0x22);
          wide = (AECHAR *)operator new[](0x80);
          number = (char *)operator new[](0x40);
          (*g_pHelperFuncs->sprintf)(number, STRING_PERCENT_D, second);
          (*g_pHelperFuncs->strtowstr)(number, wide, 0x40);
          line->setText(wide);
          operator delete[](wide);
          operator delete[](number);
          screen->addChild((UIElement *)line, 0);
        }
        /* a line under the row; GUESS: its width, the screen's height, is the binary's slip for dx */
        element = new UIElement(0, (int16)(((UIElement *)nameLine)->rect->y + nameLine->height + 2), ((UIElement *)screen)->rect->dy, 1, (int32 *)this);
        element->hasBackground = 1;
        element->primaryColor = COLOR_PALE_LILAC;
        screen->addChild(element, 0);
        count = count + 1;
      }
    if (event == 0x83) {
      screen->setSoftKey(2, TEXT_BACK, -1);
      screen->setSoftKey(1, 0, 0);
    }
    else {
      if (count == 1)   /* no records: nothing to update */
        screen->setSoftKey(1, 0, 0);
      else
        screen->setSoftKey(1, TEXT_UPDATE, 0x82);
      screen->setSoftKey(2, TEXT_BACK, -1);
    }
    open((int32 *)screen);
    break;
  case 0x84:   /* back to the shop from an item */
    closeTop(1);
    closeTop(1);
    handleEvent(4);
    break;
  case 0x88:   /* a download failed: a message screen (box 1000) */
    closeTop(1);
    screen = new Screen(this, 1);
    screen->setSoftKey(2, TEXT_CANCEL, 0x73);
    screen->setSoftKey(1, 0, 0);
    style = new TextStyle(6);
    style->alignment = 9;
    style->fillColor = COLOR_LIGHT_GREY;
    height = (int32)scale(600, 1);
    width = (int32)scale(800, 2);
    y = (int32)scale(200, 1);
    box = new TextBox((int32)scale(100, 2), y, width, height, (int32 *)this, style);
    box->setTextId(TEXT_DOWNLOAD_ERROR);
    screen->addChild((UIElement *)box, 1000);
    open((int32 *)screen);
    break;
  default:   /* not a menu event */
    result = 0;
    break;
  }
  return result;
}

/* ==== 0x001053A8  (file offset 0x053A8)  menu_add_buttons ============================================ */
/* GUESS: names. Adds `count` menu buttons to a screen, in a column (`vertical` 1) or a row: each a menu
   item (menu_item_create, enabled) of `width` x `height` at (x, y), of `type`, sending selectEvents[i]
   when chosen, captioned textIds[i] (text_line_set_text_id on its label), added to the screen with ids[i]
   (or an automatic id when `ids` is 0; ui_element_add_child); the next one `gap` pixels below or to the
   right. The first takes the focus (ui_element_set_focus), and each other is linked both ways with the one
   before it (ui_element_set_key_target: AVK_UP / AVK_DOWN in a column, AVK_LEFT / AVK_RIGHT in a row, the
   binary's AVK_UP / AVK_DOWN plus 2); the last is not linked back to the first. The items are not checked.
   Returns r0 as kh.mod leaves it: `count`, reloaded for the loop's last compare (0x001054bc); no caller
   reads it. Used by the menus (screen_stack_handle_event) for their 5-button columns. Verified against the binary under
   emulation (unicorn, callees stubbed): 974 cases, the same. */
int32 ScreenStack::menuAddButtons(Screen *screen, int32 count, const int32 *textIds, const int32 *selectEvents, const int32 *ids, int32 type, int32 x, int32 y, int32 width, int32 height, int32 gap, int32 vertical)
{
  int32 nextKey = AVK_DOWN;       /* a column */
  int32 previousKey = AVK_UP;
  UIElement *item;
  UIElement *before = (UIElement *)0x0;
  int32 i;

  if (vertical != 1) {            /* a row */
    nextKey = AVK_RIGHT;
    previousKey = AVK_LEFT;
  }
  for (i = 0; i < count; i++) {
    item = new MenuItem(x, y, width, height, (int32 *)this, type, selectEvents[i], 1);
    ((MenuItem *)item)->label->setTextId(textIds[i]);
    if (i == 0)
      ((MenuItem *)item)->setFocus(screen);
    else {
      ((MenuItem *)item)->setKeyTarget(previousKey, before);
      ((MenuItem *)before)->setKeyTarget(nextKey, item);
    }
    if (vertical == 1)
      y += height + gap;
    else
      x += width + gap;
    screen->addChild(item, ids != (const int32 *)0x0 ? ids[i] : 0);
    before = item;
  }
  return count;
}

/* ==== 0x001055C4  (file offset 0x055C4)  screen_add_heading ========================================== */
/* GUESS: names. Adds a heading to a menu screen, and a text below it when bodyId is not 0: the heading a
   text line across the display's width, 9% (90 thousandths, screen_stack_scale) down, the text with the id
   titleId, centred (alignment 9); the text a text box from 11% down to the bottom with a margin of 10% of
   the width on each side, its style type 6 with its lines from the top (alignment 0x21), filled with the
   text bodyId. Each gets `color` as its primary colour when it is not 0 (no caller passes one). Both go to
   the screen as its children with the id 0. The menus (screen_stack_handle_event) call it for each screen they build.
   Verified against the binary under emulation (unicorn, callees stubbed): 983 cases, the same. */
void ScreenStack::screenAddHeading(UIElement *screen, uint32 color, int32 titleId, int32 bodyId)
{
  TextLine *line;
  TextBox *box;
  TextStyle *style;
  int32 top;
  int32 margin;

  top = (int32)scale(0x5a, 1);
  line = new TextLine(0, top, rect->dx, 0, (int32 *)this, titleId, 9);
  if (color != 0)
    ((UIElement *)line)->primaryColor = color;
  screen->addChild((UIElement *)line, 0);
  if (bodyId != 0) {
    top = (int32)scale(0x6e, 1);
    margin = (int32)scale(100, 2);
    style = new TextStyle(6);
    style->alignment = 0x21;
    box = new TextBox(margin, top, rect->dx - margin * 2, rect->dy - top, (int32 *)this, style);
    box->setTextId(bodyId);
    if (color != 0)
      ((UIElement *)box)->primaryColor = color;
    screen->addChild((UIElement *)box, 0);
  }
}

/* ==== 0x00107ECC  (file offset 0x07ECC)  integer_to_wide ============================================= */
/* GUESS: names. `value` as a decimal wide string, in a block the caller frees: sprintf "%d" into a 16-byte
   narrow buffer, then strtowstr into a block of (strlen + 1) * 2 bytes; the narrow buffer is freed. The
   menu handler screen_stack_handle_event appends the numbers of its pages to their labels with it (wstrcat), or shows
   one on its own. `owner` (the screen stack the callers pass) is not read. Ghidra's listing gave sprintf
   two more arguments: r3 holds sprintf's own address at the call (0x00107f00), and the format takes one.
   FIXED (GAME_BUGS.md, "The number-to-text helper does not check its allocations"): the binary wrote into
   both blocks without testing them. Here 0 is returned when either fails, and the callers that append the
   number (wstrcat) pass over a missing one. Differs from the binary since (only when out of memory). */
AECHAR *ScreenStack::integerToWide(int32 value)
{
  char *text;
  uint32 size;
  AECHAR *wide;

  text = (char *)operator new[](0x10);
  if (text == (char *)0x0)
    return (AECHAR *)0x0;
  (*g_pHelperFuncs->sprintf)(text, STRING_PERCENT_D, value);   /* helper[8] (AEEHelperFuncs +0x20) */
  size = ((*g_pHelperFuncs->strlen)(text) + 1) * 2;          /* helper[5] (+0x14) */
  wide = (AECHAR *)operator new[](size);
  if (wide != (AECHAR *)0x0)
    (*g_pHelperFuncs->strtowstr)(text, wide, size);            /* helper[16] (+0x40) */
  operator delete[](text);
  return wide;
}

/* ==== 0x00107FD0  (file offset 0x07FD0)  screen_stack_scale ========================================== */
/* GUESS: names. `amount` thousandths of the display's width (axis 2) or height (any other axis; the
   callers pass 1) in pixels: ScreenStack.rect's dx or dy times amount, divided by 1000 (the binary's tail
   jump to rt_sdiv, whose result it returns: the pixels in the low word, the remainder in the high). The
   menus lay out their screens with it, so they scale to the handset's display. Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
int32 ScreenStack::scale(int32 amount, int32 axis)
{
  int16 size;

  if (axis == 2)
    size = rect->dx;
  else
    size = rect->dy;
  return ((size * amount) / 1000);   /* the binary's tail jump (0x00107fe8) */
}

/* ==== 0x00107FEC  (file offset 0x07FEC)  screen_stack_get_text ======================================= */
/* GUESS: names. A copy of the text with the id `textId` (a wide string the caller frees): one of the key
   glyphs the screen stack keeps (keyTexts: the ids -1000 - -1011 give "0" - "9", "*", "#",
   screen_stack_create), else the text table's (text_table_get_wide_text); 0 when there is none. Used for
   the labels (text_line_set_text_id) and the Controls screen's keys. Verified against the binary under
   emulation (unicorn, callees stubbed): 1,033 cases, the same. */
AECHAR *ScreenStack::getText(int32 textId)
{
  AECHAR *glyph = (AECHAR *)keyTexts->findEntry(textId);
  AECHAR *text = (AECHAR *)0x0;

  if (glyph != (AECHAR *)0x0)
                    /* helper[28] AECHAR * wstrdup(const AECHAR *s)  (AEEHelperFuncs +0x70, via
                       *(base-4)) */
    text = (*g_pHelperFuncs->wstrdup)(glyph);
  else
    texts->getWideText(textId, &text);
  return text;
}

/* ==== 0x001080AC  (file offset 0x080AC)  screen_stack_top ============================================ */
/* GUESS: name. The screen on top of the screen stack (the one shown), or 0 when none is open: the binary
   (0x001080ac-0x001080c4) returns 0 when stack->depth is 0, else tail-jumps to list_find_entry with
   stack->screens and the id depth - 1. 28 callers; most cases of screen_stack_handle_event start with it. Verified
   against the binary under emulation (unicorn, callees stubbed): 957 cases, the same. */
int32 ScreenStack::topScreen()
{
  if (depth == 0)
    return 0;
  return screens->findEntry(depth - 1);
}

/* ==== 0x001083D8  (file offset 0x083D8)  screen_stack_handle_key ===================================== */
/* GUESS: name. Gives a key to the screen on top of the screen stack (screen_handle_key); 0 when no screen
   is open. Called by kh_OnKey. Verified against the binary under emulation (unicorn, callees stubbed):
   1,010 cases, the same. */
int32 ScreenStack::handleKey(int32 eventCode, int32 keyCode, int32 keyParameter)
{
  Screen *screen = (Screen *)topScreen();

  if (screen == (Screen *)0x0)
    return 0;
  return screen->dispatchKey(eventCode, keyCode, keyParameter);
}

/* ==== 0x0010888C  (file offset 0x0888C)  screen_stack_on_web_event =================================== */
/* GUESS: names. The screen stack's web request listener (web_request_create's, through web_request_notify;
   `stack` the request's context): 1 progress shows `value` of `detail` on the progress bar (child 700)
   while downloading (state 3); 2 a reply: a finished download (1) closes the screen and runs menu event
   0x6b (screen_stack_handle_event), a message (2, `extra` the text, freed) replaces the bar and the status (500) with a
   new text box of it under the soft keys Back / Menu (when field_60 is 0), and ends the request; 3 a retry
   shows "%s %d/%d" with TEXT_RETRY; 4 no network moves the status up 150 (scaled) to say so and drops the
   bar; 5 a failure ends the request and, by `value`, reopens the menu (event 0x88; 1, 2 as is, 5 "no room
   to download", or the picture and high-score screens "network unavailable" on child 1000), or says
   "network unavailable" in place (6: with only a Back soft key); 6 the ranking reply records the level's
   score; 7 the ranking list (`value` "name~value" strings in `extra`) is recorded and saved; 9 the
   downloaded worlds are deleted. Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases, the same. */
void ScreenStack::onWebEvent(ScreenStack *stack, int32 event, int32 value, int32 detail, int32 extra)
{
  Screen *screen;
  Screen *top;
  UIElement *element;
  TextBox *box;
  TextStyle *style;
  AECHAR *wide;
  char *text;
  char *name;
  char *entry;
  char *separator;
  char *recordName;
  int32 i;

  screen = (Screen *)stack->topScreen();
  switch (event) {
  case 1:   /* progress: bytes received, content length */
    if (stack->webRequest->state == 3) {
      element = (UIElement *)screen->findChild(700);
      ((MenuItem *)element)->progressValue = value;
      ((MenuItem *)element)->progressMaximum = detail;
    }
    break;
  case 2:   /* a reply: 1 a download, 2 a message */
    if (value == 1) {
      stack->closeTop(1);
      stack->handleEvent(0x6b);
    }
    else if (value == 2) {
      wide = (AECHAR *)operator new[](0x100);
      (*g_pHelperFuncs->strtowstr)((const char *)extra, wide, 0x80);
      top = (Screen *)stack->topScreen();
      top->removeChild(700, 1);
      top->removeChild(500, 1);
      if (stack->field_60 == 0) {
        top->setSoftKey(2, TEXT_BACK, 0x80);
        top->setSoftKey(1, TEXT_MENU, 0x73);
      }
      style = new TextStyle(6);
      style->alignment = 0x21;
      box = new TextBox(0, (int32)stack->scale(800, 1), ((UIElement *)screen)->rect->dx, ((UIElement *)screen)->rect->dy, (int32 *)stack, style);
      box->setText(wide, 0);
      top->addChild((UIElement *)box, 500);
      operator delete[](wide);
      (*g_pHelperFuncs->free)((void *)extra);
      if (stack->webRequest != (WebRequest *)0x0)
        delete stack->webRequest;
      stack->webRequest = (WebRequest *)0x0;
    }
    break;
  case 3:   /* a retry: `value` of `detail` */
    element = (UIElement *)screen->findChild(500);
    text = (char *)operator new[](0x20);
    name = (char *)operator new[](0x20);
    stack->texts->getText(TEXT_RETRY, &name);
    (*g_pHelperFuncs->sprintf)(text, STRING_PERCENT_S_PERCENT_D_SLASH_PERCENT, name, value, detail);
    operator delete[](name);
    wide = (AECHAR *)operator new[](0x40);
    stack->app->context->stringToWide(&text, &wide);
    operator delete[](text);
    ((TextBox *)element)->setText(wide, 0);
    operator delete[](wide);
    break;
  case 4:   /* no network */
    element = (UIElement *)screen->findChild(500);
    element->rect->y = element->rect->y - (int16)stack->scale(0x96, 1);
    ((TextBox *)element)->setTextId(TEXT_NETWORK_UNAVAILABLE);
    screen->removeChild(700, 1);
    break;
  case 5:   /* a failure, `value` the reason */
    if (stack->webRequest != (WebRequest *)0x0)
      delete stack->webRequest;
    stack->webRequest = (WebRequest *)0x0;
    if (value == 2 || value == 1) {
      stack->handleEvent(0x88);
      screen = (Screen *)stack->topScreen();
    }
    else if (value == 5) {
      stack->handleEvent(0x88);
      screen = (Screen *)stack->topScreen();
      ((TextBox *)screen->findChild(1000))->setTextId(TEXT_NO_ROOM_TO_DOWNLOAD);
    }
    else if (value == 6) {
      element = (UIElement *)screen->findChild(500);
      element->rect->y = element->rect->y - (int16)stack->scale(0x96, 1);
      ((TextBox *)element)->setTextId(TEXT_NETWORK_UNAVAILABLE);
      screen->setSoftKey(1, 0, 0);
      screen->setSoftKey(2, TEXT_BACK, -1);
    }
    else if (screen->kind == SCREEN_PICTURE || screen->kind == SCREEN_HIGH_SCORES) {
      stack->handleEvent(0x88);
      screen = (Screen *)stack->topScreen();
      ((TextBox *)screen->findChild(1000))->setTextId(TEXT_NETWORK_UNAVAILABLE);
    }
    else {
      element = (UIElement *)screen->findChild(500);
      element->rect->y = element->rect->y - (int16)stack->scale(0x96, 1);
      ((TextBox *)element)->setTextId(TEXT_NETWORK_UNAVAILABLE);
    }
    screen->render();
    break;
  case 6:   /* GUESS: the ranking's reply for this level: the score and the value sent back */
    stack->app->progress->setRecord(stack->app->pBufc4, stack->app->progress->score(), value);
    stack->closeTop(1);
    stack->closeTop(1);
    stack->handleEvent(0x7e);
    break;
  case 7:   /* GUESS: the downloaded ranking list: name~value pairs, stored and saved */
    for (i = 0; i < value; i++) {
      entry = ((char **)extra)[i];
      separator = (*g_pHelperFuncs->strchrend)(entry, '~');
      recordName = (char *)operator new[]((uint32)(separator - entry) + 1);
      (*g_pHelperFuncs->strncpy)(recordName, entry, (uint32)(separator - entry));
      stack->app->progress->setRecord(recordName, -1, (*g_pHelperFuncs->atoi)(separator + 1));
      operator delete[](recordName);
    }
    stack->app->progress->recordsSave();
    stack->closeTop(1);
    stack->handleEvent(0x83);
    break;
  case 9:
    ((TextBox *)screen->findChild(500))->setTextId(TEXT_SAVING);
    stack->app->progress->levelLoaded = 0;
    /* GUESS: the downloaded worlds are deleted: the game is saved, then every file of the four worlds is
       removed */
    stack->app->progress->save(STRING_SAVEGAME_DOT_DAT_00127CF4);
    stack->app->context->filesRemoveByPrefix(STRING_ISLAND);
    stack->app->context->filesRemoveByPrefix(STRING_WONDERLAND);
    stack->app->context->filesRemoveByPrefix(STRING_AGRABAH);
    stack->app->context->filesRemoveByPrefix(STRING_CASTLE);
    if (stack->savedLevelName != (char *)0x0) {
      (*g_pHelperFuncs->free)(stack->savedLevelName);
      stack->savedLevelName = (char *)0x0;
    }
    break;
  }
}

/* ==== 0x00108FA0  (file offset 0x08FA0)  screen_stack_close_all ====================================== */
/* GUESS: name. Closes every open screen, top first, without redrawing. Verified against the binary under
   emulation (unicorn, callees stubbed): 1,030 cases, the same. */
void ScreenStack::closeAll()
{
  while (topScreen() != 0)
    closeTop(0);
}

/* ==== 0x00108FCC  (file offset 0x08FCC)  screen_stack_close_top ====================================== */
/* GUESS: name. Closes the top screen: removes it from the stack, destroys and frees it, and resumes the
   screen below (redrawn when `redraw` is set). When the new top screen is the app's HUD (KHApp.hud), the
   binary then tail-jumps (0x001090b0) to thunk_app_resume (0x001093f4 -> 0x0011e154) with the app, which
   ends a status message state (field_cc 5) and restarts the app's 0x28 ms timer (app_tick). Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void ScreenStack::closeTop(int32 redraw)
{
  KHApp *app = this->app;
  Screen *screen = (Screen *)topScreen();
  int32 wasCurrent;

  if (screen != 0) {
    screens->removeEntry(depth - 1);     /* take it off the list */
    depth--;
    wasCurrent = app->hud == screen;
    if (screen->kind == SCREEN_PICTURE)
      app->context->stopMusic();
    delete screen;
    if (wasCurrent)
      app->hud = 0;
    screen = (Screen *)topScreen();                  /* the screen below is the top now */
    if (screen != 0) {
      if (app->hud == screen)
        app->context->stopMusic();
      screen->resume();
      if (redraw)
        screen->render();
    }
  }
  if (app->hud == (Screen *)topScreen())
    app->resume();
}

/* ==== 0x001090B8  (file offset 0x090B8)  screen_stack_open =========================================== */
/* GUESS: name. Opens a screen on top of the screen stack: stores it under the id `depth` (its position),
   the count returned becomes the new depth; then resumes it (vtable +0x20) and redraws it. The opposite of
   screen_stack_close_top. Verified against the binary under emulation (unicorn, callees stubbed): 997
   cases, the same. */
void ScreenStack::open(int32 *screen)
{
  if (screen == 0)
    return;
  depth = screens->setEntry(depth, (int32)screen);
  ((Screen *)screen)->resume();   /* resume: vtable +0x20 */
  ((UIElement *)screen)->render();
}

/* ==== 0x0010A3E8  (file offset 0x0A3E8)  graphics_set_color ========================================== */
/* GUESS: name. Sets an IGraphics colour from a 0xAARRGGBB word (red, green, blue and alpha its bytes):
   `which` 1 the line colour (SetColor), 2 the fill colour (SetFillColor), 3 the background (SetBackground,
   no alpha; the binary's tail call at 0x0010a434). Returns what IGraphics returns (the colour before), or,
   for another `which`, r0 as the binary leaves it: the graphics object. `owner` (the screen stack) is not
   read. Ghidra had lost the arguments of SetFillColor and SetBackground. Verified against the binary under
   emulation (unicorn, callees stubbed): 395 cases, the same. */
uint32 ScreenStack::graphicsSetColor(IGraphics *graphics, uint32 color, int32 which)
{
  uint8 red = (uint8)(color >> 16);
  uint8 green = (uint8)(color >> 8);
  uint8 blue = (uint8)color;
  uint8 alpha = (uint8)(color >> 24);

  if (which == 1)
    return graphics->SetColor(red, green, blue, alpha);
  if (which == 2)
    return graphics->SetFillColor(red, green, blue, alpha);
  if (which == 3)
    return graphics->SetBackground(red, green, blue);
  return (uint32)graphics;
}

/* ==== 0x0010A46C  (file offset 0x0A46C)  display_set_color =========================================== */
/* GUESS: name. Sets an IDisplay colour (IDisplay SetColor; `which` 1 the text, 2 its background, as
   text_line_draw uses it) from a 0xAARRGGBB word, as BREW's RGBVAL 0xBBGGRR00; the binary's tail call at
   0x0010a494. Returns the colour before. `owner` (the screen stack) is not read. Verified against the
   binary under emulation (unicorn, callees stubbed): 450 cases, the same. */
uint32 ScreenStack::displaySetColor(IDisplay *display, int32 which, uint32 color)
{
  return display->SetColor(which, (color & 0xff) << 24 | (color & 0xff00) << 8 | (color >> 8 & 0xff00));
}

/* ==== 0x0010A498  (file offset 0x0A498)  key_picker_unbind_duplicates ================================ */
/* GUESS: name. On the Controls screen, unbinds the key a picker's row now shares with another: every other
   of the seven key pickers (ScreenStack.keyPickers) whose shown key is that row's is stepped on (its own
   key handler, with the event 0x7000 and AVK_RIGHT, INTEGER_57396) until its setting is AVK_UNDEFINED.
   ui_element_handle_key calls it for UP / DOWN on a picker, the menu handler (screen_stack_handle_event) with the
   focused picker's row. Verified against the binary under emulation (unicorn, callees stubbed): 3,000
   cases with the others of its round, the same. */
void ScreenStack::keyPickerUnbindDuplicates(int32 row)
{
  int32 keyCode = ((MenuItem *)keyPickers[row])->selectedOption->keyCode;
  int32 i;

  for (i = 0; i < 7; i++) {
    if (i != row && ((MenuItem *)keyPickers[i])->selectedOption->keyCode == keyCode) {
      while (*((MenuItem *)keyPickers[i])->setting != AVK_UNDEFINED)
        keyPickers[i]->handleKey(0x7000, INTEGER_57396, 0);
    }
  }
}

/* ==== 0x0010AC6C  (file offset 0x0AC6C)  screen_stack_create ========================================= */
/* GUESS: names. The screen stack's constructor (KHApp.screens, made by kh_OnAppStart with the app):
   allocates its 0x68 bytes when `stack` is 0 (returns 0 when out of memory); keeps the app (at +0x04
   first, at +0x00 later) and its text table; an empty list of screens; the applet's IDisplay (AddRef'd)
   and a new IGraphics (IShell CreateInstance AEECLSID_GRAPHICS); the display's rectangle {0, 0, cxScreen,
   cyScreen} from IShell GetDeviceInfo (into a temporary 0x40-byte block, freed); the key glyphs "0" - "9",
   "*", "#" as one-character wide strings (strtowstr limited to 4 bytes) in a list by the ids -1000 - -1011
   (DATA_AT_00127AA0, DATA_AT_00127AD0); and the six corner images of the framed text boxes (kh.bar 5003 -
   5008). keyPickers and field_60 are not written: 0 only because BREW's MALLOC zeroes the block.
   FIXED (GAME_BUGS.md, "The screen stack's constructor checks only its own allocation", "The screen size
   is read without setting wStructSize"): the binary checked none of the allocations after the first, and
   left the device info's wStructSize 0. Here wStructSize is set to the block's size, the rectangle is
   filled only when it and the info were allocated (without the rectangle or the list of screens the app's
   start fails: kh_OnAppStart tests them), and a glyph or the glyph list that cannot be allocated is passed over. The IGraphics is
   stored as CreateInstance leaves it (0 when it fails; the destructor tests it). Differs from the binary
   since. */
ScreenStack::ScreenStack(KHApp *app)   /* 0x68 bytes */
{
  IGraphics *graphics = (IGraphics *)0x0;   /* [sp+0x3c]: CreateInstance's result */
  AEEDeviceInfo *info;
  uint32 ids[12];
  uint32 keys[3];
  AECHAR *glyph;
  int32 i;

  applet = app;
  texts = app->texts;
  screens = new UIList(0x10, 0x10);
  depth = 0;
  display = applet->a.m_pIDisplay;
  display->AddRef();
  applet->a.m_pIShell->CreateInstance(AEECLSID_GRAPHICS_VALUE, (void **)&graphics);
  this->graphics = graphics;
  info = (AEEDeviceInfo *)(*g_pHelperFuncs->malloc)(0x40);
  if (info != (AEEDeviceInfo *)0x0) {
    info->wStructSize = 0x40;
    applet->a.m_pIShell->GetDeviceInfo(info);
  }
  rect = (AEERect *)operator new[](8);
  if (rect != (AEERect *)0x0 && info != (AEEDeviceInfo *)0x0) {
    rect->x = 0;
    rect->y = 0;
    rect->dx = info->cxScreen;
    rect->dy = info->cyScreen;
  }
  (*g_pHelperFuncs->free)(info);
  this->app = app;
  webRequest = (WebRequest *)0x0;
  keyOptions = (KeyOption *)0x0;
  keyTexts = new UIList(0x10, 0x10);
  memcpy(ids, (void *)DATA_AT_00127AA0, 0x30);   /* the ids -1000 - -1011 */
  keys[0] = DATA_AT_00127AD0[0];                            /* "0123456789*#" */
  keys[1] = DATA_AT_00127AD0[1];
  keys[2] = DATA_AT_00127AD0[2];
  for (i = 0; i < 12 && keyTexts != (UIList *)0x0; i++) {
    glyph = (AECHAR *)operator new[](4);
    if (glyph != (AECHAR *)0x0) {
      (*g_pHelperFuncs->strtowstr)((const char *)keys + i, glyph, 4);
      keyTexts->setEntry((int32)ids[i], (int32)glyph);
    }
  }
  frameImages[0] = (IImage *)this->app->a.m_pIShell->LoadResObject(STRING_KH_DOT_BAR_00127CC4, INTEGER_5003, 0);
  frameImages[1] = (IImage *)this->app->a.m_pIShell->LoadResObject(STRING_KH_DOT_BAR_00127CC4, INTEGER_5004, 0);
  frameImages[2] = (IImage *)this->app->a.m_pIShell->LoadResObject(STRING_KH_DOT_BAR_00127CC4, INTEGER_5005, 0);
  frameImages[3] = (IImage *)this->app->a.m_pIShell->LoadResObject(STRING_KH_DOT_BAR_00127CC4, INTEGER_5006, 0);
  frameImages[4] = (IImage *)this->app->a.m_pIShell->LoadResObject(STRING_KH_DOT_BAR_00127CC4, INTEGER_5007, 0);
  frameImages[5] = (IImage *)this->app->a.m_pIShell->LoadResObject(STRING_KH_DOT_BAR_00127CC4, INTEGER_5008, 0);
  savedLevelName = (char *)0x0;
}

/* ==== 0x0010C3F8  (file offset 0x0C3F8)  screen_stack_destroy ======================================== */
/* GUESS: names. The screen stack's destructor (kh_OnAppStop): with a screen open, the key pickers of the
   top screen (ids 400 - 406) get their original keys back (key_picker_restore_original), so a Controls
   screen left open does not keep half-edited keys; the key glyphs are freed and their list destroyed; the
   current web request is destroyed; the Controls screen's key options and the saved level name are freed;
   every screen is closed (screen_stack_close_all) and the list of screens destroyed; the rectangle is
   freed, the IGraphics and IDisplay released, and the six frame images released; the stack
   itself is freed when `freeIt` is set (the binary's tail jump to helper_free at 0x0010c58c).
   FIXED (GAME_BUGS.md, "The screen stack's destructor tests the glyph list after using it", "The screen
   stack releases its graphics without checking them"): the binary read the glyph list's count before it
   tested the list (0x0010c454, then 0x0010c460), and released the IGraphics and IDisplay untested. Here
   the list is tested first and both are tested. Differs from the binary since. */
ScreenStack::~ScreenStack()
{
  int32 i;
  UIElement *picker;

  if (topScreen() != 0) {
    for (i = 0; i < 7; i++) {
      picker = (UIElement *)((UIElement *)topScreen())->findChild(i + 400);
      if (picker != (UIElement *)0x0)
        ((MenuItem *)picker)->keyPickerRestoreOriginal();
    }
  }
  if (keyTexts != (UIList *)0x0) {
    for (i = 0; i < keyTexts->count; i++)
      operator delete[]((void *)keyTexts->getEntry(i));
    delete keyTexts;
  }
  if (webRequest != (WebRequest *)0x0) {
    delete webRequest;
    webRequest = (WebRequest *)0x0;
  }
  if (keyOptions != (KeyOption *)0x0) {
    operator delete[](keyOptions);
    keyOptions = (KeyOption *)0x0;
  }
  if (savedLevelName != (char *)0x0) {
    (*g_pHelperFuncs->free)(savedLevelName);   /* helper[27] (AEEHelperFuncs +0x6c) */
    savedLevelName = (char *)0x0;
  }
  closeAll();
  if (screens != (UIList *)0x0)
    delete screens;
  operator delete[](rect);
  if (graphics != (IGraphics *)0x0)
    graphics->Release();
  if (display != (IDisplay *)0x0)
    display->Release();
  for (i = 0; i < 6; i++) {
    if (frameImages[i] != (IImage *)0x0)
      frameImages[i]->Release();
  }
  return;
}

/* ==== 0x00119ABC  (file offset 0x19ABC)  screen_stack_all_keys_bound ================================= */
/* GUESS: name. 1 when each of the Controls screen's 7 key pickers has a key bound (its setting, a
   Progress.controls[] entry, is not AVK_UNDEFINED), else 0; all 7 are checked. The Controls screen
   (screen_stack_handle_event, events 0x46 and 0x48) stays open while it is 0. The binary compares with 0xE010 as `sub
   ip, r2, #0xe000; subs ip, ip, #0x10`. Verified against the binary under emulation (unicorn, callees
   stubbed): 572 cases, the same. */
int32 ScreenStack::allKeysBound()
{
  int32 bound = 1;
  int32 i;

  for (i = 0; i < 7; i++)
    if (*((MenuItem *)keyPickers[i])->setting == AVK_UNDEFINED)
      bound = 0;
  return bound;
}

