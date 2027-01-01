/* progress.cpp - Progress */
#include "kh_mod.hpp"

/* ==== 0x0010B4E4  (file offset 0x0B4E4)  progress_create ============================================= */
/* GUESS: names. Progress's constructor (0x72c bytes, INTEGER_1836, allocated when `progress` is 0; returns
   0 when out of memory): the app (GetAppInstance) and no saved-game copy; then, unless `skipSetup` is set
   (kh_OnAppStart passes 0), empty status, variable and record tables, no user id (one already there is
   freed), both volumes (soundVolume, musicVolume) 40, launchCount 1, playTime 0, the new game's values
   (progress_new_game, progress_reset, progress_set_default_controls), and the saved settings and records
   loaded (settings_load with "settings.dat", records_load). progress_destroy is its destructor. Verified
   against the binary under emulation (unicorn, callees stubbed): 3,249 cases, the same. */
Progress::Progress(int32 skipSetup)   /* INTEGER_1836 bytes */
{
  int32 i;

                    /* helper[48] void * GetAppInstance(void)  (AEEHelperFuncs +0xc0, via *(base-4)) */
  app = (KHApp *)(*g_pHelperFuncs->GetAppInstance)();
  saveCopy = (uint8 *)0x0;
  if (skipSetup != 0)
    return;
  for (i = 0; i < 100; i++) {
    statusFlags[i] = 0;
    statusTexts[i] = (char *)0x0;
    variableValues[i] = 0;
    variableNames[i] = (char *)0x0;
  }
  for (i = 0; i < 25; i++) {
    recordNames[i] = (char *)0x0;
    records[i].best = 0;
    records[i].downloaded = 0;
  }
  if (userId != (char *)0x0)
    operator delete[](userId);
  userId = (char *)0x0;
  soundVolume = 40;
  summaryPending = 0;
  musicVolume = 40;
  launchCount = 1;
  playTime = 0;
  collectablesText = (AECHAR *)0x0;               /* not in the binary: progress_new_game now frees it */
  newGame();
  reset();
  setDefaultControls();
  settingsLoad(STRING_SETTINGS_DOT_DAT_001278D8);
  recordsLoad();
}

/* ==== 0x0010C800  (file offset 0x0C800)  progress_destroy ============================================ */
/* GUESS: name. Progress's destructor: clears the named states (progress_clear_states), frees the user id,
   the collectables' name, the saved-game copy and the 25 record names, then, when `freeSelf` is set, the
   object itself (the binary's conditional tail jump to helper_free, 0x0010c8ac). kh_OnAppStop destroys the
   app's with freeSelf 1. Verified against the binary under emulation (unicorn, callees stubbed): 3,000
   cases, the same. */
Progress::~Progress()
{
  int32 i;

  clearStates();
                    /* helper[27] void free(void *p)  (AEEHelperFuncs +0x6c, via *(base-4)) */
  if (userId != (char *)0x0) {
    (*g_pHelperFuncs->free)(userId);
    userId = (char *)0x0;
  }
  if (collectablesText != (AECHAR *)0x0) {
    (*g_pHelperFuncs->free)(collectablesText);
    collectablesText = (AECHAR *)0x0;
  }
  if (saveCopy != (uint8 *)0x0) {
    (*g_pHelperFuncs->free)(saveCopy);
    saveCopy = (uint8 *)0x0;
  }
  for (i = 0; i < 25; i++)
    if (recordNames[i] != (char *)0x0) {
      (*g_pHelperFuncs->free)(recordNames[i]);
      recordNames[i] = (char *)0x0;
    }
}

/* ==== 0x0010CFC4  (file offset 0x0CFC4)  progress_add_experience ===================================== */
/* GUESS: name. Adds `amount` experience; when it reaches the current level's threshold, applies that
   level's reward, shows a level-up message (app_context_run_object_script with a text id per reward) and
   goes up one level. Nothing happens past level 8. One level-up per call at most. Verified against the
   binary under emulation (unicorn, callees stubbed): 963 cases, the same. */
void Progress::addExperience(int32 amount)
{
  ProgressLevel *next;
  int32 message;

  if (level > 8)
    return;
  next = &levels[level];
  experience += amount;
  if (experience < next->experienceNeeded)
    return;
  switch(next->reward) {
  case 1:
    maximumHealth = (maximumHealth + 1.0f);   /* + 1.0f */
    message = 0x2CB8343A;
    break;
  case 2:
    levelRewardTwoCount++;
    message = 0x150C956D;
    break;
  case 3:
    levelRewardThreeCount++;
    message = 0x0B96B9C5;
    break;
  default:
    message = next->experienceNeeded;   /* as in the binary: r2 still holds the threshold (0x0010d02c) */
    break;
  }
  app->context->runObjectScript(0x21BF9442, message);
  level++;
}

/* ==== 0x0010D074  (file offset 0x0D074)  progress_add_health ========================================= */
/* GUESS: names. Adds `amount` (a float, its bits; negative for damage) to the player's health, kept at
   most maximumHealth. When it is then at or below 0 (and above -maximumHealth: no revival from a deeper
   blow) an item revives the player and marks it on the character (field_224): first field_5b0 (one less)
   to the app's progress's maximumHealth, else field_5ac (one less) to (maximumHealth + 1.0) * 0.5. Still
   at or below 0, the health is 0, the HUD's text slots 1, 2, 3 and 0 are emptied (hud_remove_text) and the
   player dies (character_die; the binary's tail jump at 0x0010d188). Used by the script's adjustValue
   "health", the hits on the character (amount -damage / defence) and the item drops (+1.0). Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void Progress::addHealth(float amount)
{
  health = (health + amount);
  if (((health > maximumHealth)))
    health = maximumHealth;
  if ((((-maximumHealth) < health)) &&
      ((health <= 0))) {
    if (field_5b0 > 0) {
      field_5b0 = field_5b0 - 1;
      health = app->progress->maximumHealth;
      ((Game *)app->pGame)->character->field_224 = 1;
    }
    else if (field_5ac > 0) {
      field_5ac = field_5ac - 1;
      health = ((maximumHealth + 1.0f) * 0.5f);
      ((Game *)app->pGame)->character->field_224 = 1;
    }
  }
  if (((health <= 0))) {
    health = 0;
    app->hud->removeText(1);
    app->hud->removeText(2);
    app->hud->removeText(3);
    app->hud->removeText(0);
    (((Game *)app->pGame)->character)->die();
  }
}

/* ==== 0x0010D18C  (file offset 0x0D18C)  progress_add_magic_points =================================== */
/* GUESS: name. Adds `amount` MP (negative to spend), kept between 0 and maximumMagicPoints, and keeps the
   "Out of magic" status text on while MP is 0. The binary computes outOfMagic (rsbs / movlo at 0x0010d1c4)
   and tail-jumps (0x0010d1d8) to progress_set_status(app->progress, "OUT_OF_MAGIC", outOfMagic), which
   with the flag clear removes the text from the status table, with it set stores the text in a free slot
   (progress_find_free_status). Called with +1 by an item drop. Verified against the binary under emulation
   (unicorn, callees stubbed): 1,016 cases, the same. */
void Progress::addMagicPoints(int32 amount)
{
  magicPoints += amount;
  if (magicPoints > maximumMagicPoints)
    magicPoints = app->progress->maximumMagicPoints;
  if (magicPoints < 1)
    magicPoints = 0;
  app->progress->setStatus(STRING_OUT_OF_MAGIC_001278F4, magicPoints == 0);
}

/* ==== 0x0010D1E0  (file offset 0x0D1E0)  progress_add_munny ========================================== */
/* GUESS: name. Adds `amount` munny (it never goes below 0) and shows the new total as "<label>=<munny>":
   the label is the text 0x16A5390B (text_table_get_text, GUESS: "Munny"), turned into a wide string
   (string_to_wide) and shown on the app's HUD (KHApp.hud) for 2000 ms (hud_show_scrolling_text). Verified
   against the binary under emulation (unicorn, callees stubbed): 1,021 cases, the same. */
void Progress::addMunny(int32 amount)
{
  KHApp *app = this->app;
  void *label = (void *)0x0;
  void *text;
  void *wideText = (void *)0x0;

  app->progress->munny += amount;
  if (app->progress->munny < 1)
    app->progress->munny = 0;
  app->texts->getText(TEXT_MUNNY, (char **)&label);
  if (label == (void *)0x0 || (text = operator new[](0x20)) == (void *)0x0)
    return;
  (*g_pHelperFuncs->sprintf)((char *)text, (const char *)STRING_PERCENT_S_EQUALS_PERCENT_D, label, app->progress->munny);
  /* Ghidra: (**(code **)(*(int *)(-53860 + 0x10d260) + 0x6c))(...): -53860 + 0x10d260 = 0x000ffffc,
     the helper table pointer at module base - 4, slot +0x6c = free (here and for wideText below) */
  (*g_pHelperFuncs->free)(label);
  app->context->stringToWide((char **)&text, (AECHAR **)&wideText);
  operator delete[](text);
  if (wideText != (void *)0x0) {
    ((Hud *)app->hud)->showScrollingText((AECHAR *)wideText, 3);
    app->hud->messageTime = 2000;
    (*g_pHelperFuncs->free)(wideText);
  }
}

/* ==== 0x0010E1F8  (file offset 0x0E1F8)  progress_score ============================================== */
/* GUESS: name. munny + 100 * experience (0x0010e1f8: experience * 25, shifted left by 2, plus munny). Used
   for a ranking entry (progress_set_record, with the player's name pBufc4), a results screen
   (web_request_post_rank) and a status screen (screen_stack_handle_event). Verified against the binary under emulation
   (unicorn, callees stubbed): 584 cases, the same. */
int32 Progress::score()
{
  return munny + experience * 100;
}

/* ==== 0x0010F880  (file offset 0x0F880)  progress_reset ============================================== */
/* GUESS: name. The values of a new game: health 5.0 of 5.0, MP 5 of 5, no munny or experience, level 0.
   Called by the Progress constructor (progress_create) and when Training starts (screen_stack_handle_event, 0x3d).
   Verified against the binary under emulation (unicorn, callees stubbed): 752 cases, the same. */
void Progress::reset()
{
  health = maximumHealth = FLOAT_5;
  gaugeFullHealth = 9.0f;
  lowHealth = 2.0f;              /* 2.0f */
  magicPoints = maximumMagicPoints = 5;
  munny = 0;
  levelRewardTwoCount = 1;
  experience = 0;
  levelRewardThreeCount = 1;
  level = 0;
  spells[0] = spells[1] = spells[2] = 0;
  field_5ac = field_5b0 = field_5b4 = field_5b8 = 0;
}

/* ==== 0x0010F8E8  (file offset 0x0F8E8)  progress_set_default_controls =============================== */
/* GUESS: name. The default key bindings: the Controls keys 2, 8, 4, 6, 5, 0 and * (Forwards, Backwards,
   Left, Right, Action, Status, Magic; the binary loads AVK_2, AVK_4, AVK_5 and AVK_STAR, INTEGER_57379 -
   INTEGER_57387, and adds the rest), and, when the app has its text table, the soft keys AVK_SOFT1 and
   AVK_SOFT2 (INTEGER_57398) - swapped when the text 0x052F918F exists (GUESS: a layout the text file
   selects; its copy is freed). Called by progress_create. Verified against the binary under emulation
   (unicorn, callees stubbed): 740 cases, the same. */
void Progress::setDefaultControls()
{
  TextTable *texts = app->texts;
  char *text;

  controls[0] = AVK_2;
  controls[1] = AVK_2 + 6;          /* AVK_8 */
  controls[2] = AVK_4;
  controls[3] = AVK_4 + 2;          /* AVK_6 */
  controls[4] = AVK_5;
  controls[5] = AVK_5 - 5;          /* AVK_0 */
  controls[6] = AVK_STAR;
  if (texts == (TextTable *)0x0)
    return;
  text = (char *)0x0;
  texts->getText(0x052F918F, &text);
  if (text == (char *)0x0) {
    softKeys[0] = AVK_SOFT1;
    softKeys[1] = AVK_SOFT1 + 1;    /* AVK_SOFT2 */
  }
  else {
                    /* helper[27] void free(void *p)  (AEEHelperFuncs +0x6c, via *(base-4)) */
    (*g_pHelperFuncs->free)(text);
    softKeys[0] = AVK_SOFT1 + 1;
    softKeys[1] = AVK_SOFT1;
  }
}

/* ==== 0x0010F9A4  (file offset 0x0F9A4)  progress_new_game =========================================== */
/* GUESS: name. Progress's reset for a new game (with progress_reset): the named states cleared
   (progress_clear_states), the level-up table (levels 0 - 8: 4, 8, 50, 100, 150, 200, 300, 400 and 500
   experience, the rewards 1, 2, 3 in turn; levels[9] 500 and 0, GUESS: an entry nothing reads), the enemy
   health shown, no collectables and no level loaded. The stores are in the binary's order. Called by
   progress_create, by the menu when there is no saved game to load (event 0x3e) and by app_tick (case 2).
   FIXED (GAME_BUGS.md, "A new game drops the collectables' name without freeing it"): the binary cleared
   collectablesText without freeing it. Here it is freed first, except on the call from the constructor,
   where the field is not set yet (progress_create clears it before). Differs from the binary since. */
void Progress::newGame()
{
  clearStates();
  levels[0].experienceNeeded = 4;
  levels[0].reward = 1;
  levels[1].experienceNeeded = 8;
  levels[1].reward = 2;
  levels[2].experienceNeeded = 50;
  levels[2].reward = 3;
  levels[3].experienceNeeded = 100;
  levels[3].reward = 1;
  levels[4].experienceNeeded = 150;
  levels[4].reward = 2;
  levels[5].experienceNeeded = 200;
  levels[5].reward = 3;
  levels[6].experienceNeeded = 300;
  levels[6].reward = 1;
  levels[7].experienceNeeded = 400;
  levels[7].reward = 2;
  levels[8].reward = 3;
  levels[8].experienceNeeded = 500;
  showEnemyHealth = 1;
  levels[9].reward = 0;
  levels[9].experienceNeeded = 500;
  if (collectablesText != (AECHAR *)0x0)
    (*g_pHelperFuncs->free)(collectablesText);
  collectablesText = (AECHAR *)0x0;
  collectables = 0;
  levelLoaded = 0;
}

/* ==== 0x00112A98  (file offset 0x12A98)  progress_file_exists ======================================== */
/* GUESS: name. Whether a level's file is installed: copies the name into a strlen + 5 byte allocation (not
   checked), adds ".m3g" when `addExtension` is 1, and asks progress_read_file with no buffer, which is
   true when BREW's Read(NULL) reports bytes left in the file (khvcemu's File.Read does the same). The copy
   is freed. Called with the level names (KHApp pBufc4 / pBufc8). Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
int32 Progress::fileExists(const char *name, int32 addExtension)
{
  int32 exists = 0;
  char *path;

  path = (char *)(*g_pHelperFuncs->malloc)((*g_pHelperFuncs->strlen)(name) + 5);
  (*g_pHelperFuncs->strcpy)(path, name);
  if (addExtension == 1)
    (*g_pHelperFuncs->strcat)(path, STRING_DOT_M3G_00127910);
  if (app->progress->readFile(path, (void *)0x0, 0) != 0)
    exists = 1;
  if (path != (char *)0x0)
    (*g_pHelperFuncs->free)(path);
  return exists;
}

/* ==== 0x00112D54  (file offset 0x12D54)  progress_find_free_status =================================== */
/* GUESS: name. The first free slot of the player's status texts (no text, or an empty one), or -1 when all
   100 are in use. Used by progress_set_status to add a status text. Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases, the same. */
int32 Progress::findFreeStatus()
{
  int32 i;

                    /* helper[4] int strcmp(const char *a, const char *b)  (AEEHelperFuncs +0x10,
                       via *(base-4)) */
  for (i = 0; i < 100; i++)
    if (statusTexts[i] == (char *)0x0 ||
        (*g_pHelperFuncs->strcmp)(statusTexts[i], STRING_EMPTY_001278E8) == 0)
      return i;
  return -1;
}

/* ==== 0x00114120  (file offset 0x14120)  progress_find_record ======================================== */
/* GUESS: names (and that the first value is a best score). The saved record with the name `name` (a
   level's, e.g. KHApp.pBufc4): its two values in *best and *second and 1; 0 when there is none, the
   outputs left as they are (the callers clear them first). The menu code (screen_stack_handle_event) reads it after a
   level, to store a better score with progress_set_record, and to list the records. Verified against the
   binary under emulation (unicorn, callees stubbed): 795 cases, the same. */
int32 Progress::findRecord(const char *name, int32 *best, int32 *second)
{
  int32 i;

                    /* helper[4] int strcmp(const char *a, const char *b)  (AEEHelperFuncs +0x10,
                       via *(base-4)) */
  for (i = 0; i < 25; i++)
    if (recordNames[i] != (char *)0x0 &&
        (*g_pHelperFuncs->strcmp)(name, recordNames[i]) == 0) {
      *best = records[i].best;
      *second = records[i].downloaded;
      return 1;
    }
  return 0;
}

/* ==== 0x00114198  (file offset 0x14198)  progress_get_status ========================================= */
/* GUESS: names. The flag byte of the player's status text `name` (statusFlags[i] of the statusTexts[i]
   equal to it), or 0 when there is no such text: the status texts double as named flags, set by
   progress_set_status (the script's setState, "Out of magic") and read here by the script's `if`. Verified
   against the binary under emulation (unicorn, callees stubbed): 678 cases, the same. */
uint8 Progress::getStatus(const char *name)
{
  int32 i;

                    /* helper[4] int strcmp(const char *a, const char *b)  (AEEHelperFuncs +0x10,
                       via *(base-4)) */
  for (i = 0; i < 100; i++)
    if (statusTexts[i] != (char *)0x0 &&
        (*g_pHelperFuncs->strcmp)(statusTexts[i], name) == 0)
      return statusFlags[i];
  return 0;
}

/* ==== 0x001146F0  (file offset 0x146F0)  progress_find_variable ====================================== */
/* GUESS: names. The value of the level script's variable `name` (a pointer into Progress.variableValues,
   which the caller may change), or 0 when there is no such variable. Used by the script's incVar, decVar
   and ifVar, and for "COLLECTABLES" by the menu code. Verified against the binary under emulation
   (unicorn, callees stubbed): 777 cases, the same. */
int32 *Progress::findVariable(const char *name)
{
  int32 i;

                    /* helper[4] int strcmp(const char *a, const char *b)  (AEEHelperFuncs +0x10,
                       via *(base-4)) */
  for (i = 0; i < 100; i++)
    if (variableNames[i] != (char *)0x0 &&
        (*g_pHelperFuncs->strcmp)(variableNames[i], name) == 0)
      return &variableValues[i];
  return 0;
}

/* ==== 0x0011B0CC  (file offset 0x1B0CC)  progress_read_file ========================================== */
/* GUESS: names. Reads up to `size` bytes of the file `name` into `buffer`: an IFileMgr from the app's
   IShell (the progress's app), the file opened for reading, read and released; returns 1 when the read
   gave any bytes (a short read counts), else 0. With no buffer, BREW's Read gives the bytes left, which
   progress_file_exists uses as its test. FIXED (GAME_BUGS.md, "The file reader releases a file manager it never got"): in
   the binary the file manager's word on the stack was where `size` (r3) was pushed at entry, and it was
   released even when CreateInstance failed (0x0011b15c). Here it starts as 0 and is released only when it
   was created. Differs from the binary since (only when CreateInstance fails). */
int32 Progress::readFile(const char *name, void *buffer, uint32 size)
{
  IFileMgr *fileMgr = (IFileMgr *)0x0;
  IFile *file;
  int32 result;

  if (app->a.m_pIShell->CreateInstance(AEECLSID_FILEMGR_VALUE, (void **)&fileMgr) == 0 &&
      fileMgr != (IFileMgr *)0x0 &&
      (file = fileMgr->OpenFile(name, 1)) != (IFile *)0x0) {
    result = file->Read(buffer, size) != 0;
    file->Release();
  }
  else
    result = 0;
  if (fileMgr != (IFileMgr *)0x0)
    fileMgr->Release();
  return result;
}

/* ==== 0x0011B178  (file offset 0x1B178)  progress_load =============================================== */
/* GUESS: name. Loads the player's progress in progress_save's format: from the file `name`
   ("savegame.dat", "replaygame.dat"; progress_read_file, 0x800 bytes), or with no name from saveCopy.
   Returns 0 when there is nothing to load (the read failed, or no name and no saveCopy). Otherwise clears the states (progress_clear_states) and reads the
   record back (save_read_*): health, MP, munny, experience, level, spells (bytes, '0' = unset), the
   level's names (KHApp.pBufc4 / pBufc8, the old strings freed), the status flags and texts and the script
   variables (each list a count, then its entries; old strings freed), and field_5b8; frees the buffer and
   returns 1.
   FIXED (GAME_BUGS.md, "The saved-progress loader leaks its buffer"): the binary returned without freeing
   its buffer when there was no saveCopy, and did not check the allocation. Here the buffer is freed, and 0
   returned when it cannot be allocated. Differs from the binary since. */
int32 Progress::load(const char *name)
{
  uint8 *data;
  int32 position;
  int32 count;
  int32 i;

  data = (uint8 *)(*g_pHelperFuncs->malloc)(SAVE_BUFFER_SIZE);
  if (data == (uint8 *)0x0)
    return 0;
  if (name == (const char *)0x0) {
    if (saveCopy == (uint8 *)0x0) {
      (*g_pHelperFuncs->free)(data);
      return 0;
    }
    (*g_pHelperFuncs->memmove)(data, saveCopy, SAVE_BUFFER_SIZE);
  }
  else if (readFile(name, data, SAVE_BUFFER_SIZE) == 0) {
    (*g_pHelperFuncs->free)(data);
    return 0;
  }
  clearStates();
  position = 0;
  health = saveReadFloat(data, &position);
  maximumHealth = saveReadFloat(data, &position);
  magicPoints = saveReadInt(data, &position);
  maximumMagicPoints = saveReadInt(data, &position);
  munny = saveReadInt(data, &position);
  levelRewardTwoCount = saveReadInt(data, &position);
  levelRewardThreeCount = saveReadInt(data, &position);
  experience = saveReadInt(data, &position);
  level = saveReadInt(data, &position);
  field_5ac = saveReadInt(data, &position);
  field_5b0 = saveReadInt(data, &position);
  field_5b4 = saveReadInt(data, &position);
  for (i = 0; i < 3; i++)
    spells[i] = saveReadByte(data, &position) != '0';
  showEnemyHealth = saveReadByte(data, &position) != '0';
  if (app->pBufc4 != (char *)0x0) {
    (*g_pHelperFuncs->free)(app->pBufc4);
    app->pBufc4 = (char *)0x0;
  }
  app->pBufc4 = saveReadString(data, &position);
  if (app->pBufc8 != (char *)0x0) {
    (*g_pHelperFuncs->free)(app->pBufc8);
    app->pBufc8 = (char *)0x0;
  }
  app->pBufc8 = saveReadString(data, &position);
  summaryPending = saveReadByte(data, &position) != '0';
  levelLoaded = saveReadByte(data, &position) != '0';
  count = saveReadInt(data, &position);
  for (i = 0; i < count; i++) {
    statusFlags[i] = (uint8)saveReadByte(data, &position);
    if (statusTexts[i] != (char *)0x0) {
      (*g_pHelperFuncs->free)(statusTexts[i]);
      statusTexts[i] = (char *)0x0;
    }
    statusTexts[i] = saveReadString(data, &position);
  }
  count = saveReadInt(data, &position);
  for (i = 0; i < count; i++) {
    variableValues[i] = saveReadInt(data, &position);
    if (variableNames[i] != (char *)0x0) {
      (*g_pHelperFuncs->free)(variableNames[i]);
      variableNames[i] = (char *)0x0;
    }
    variableNames[i] = saveReadString(data, &position);
  }
  field_5b8 = saveReadInt(data, &position);
  if (data != (uint8 *)0x0)
    (*g_pHelperFuncs->free)(data);
  return 1;
}

/* ==== 0x0011B5F0  (file offset 0x1B5F0)  records_load ================================================ */
/* GUESS: name. Loads the 25 records (each one's name, best and downloaded; save_read_*) from
   "scoredata.dat" through a 0x800-byte buffer (progress_read_file), as records_save wrote them; each old
   name is freed first. Returns 1, or 0 when the file could not be read (the records are then kept).
   FIXED (GAME_BUGS.md, "The save writers do not check the buffer's size"): the buffer's allocation is
   checked, which the binary did not do. Differs from the binary since (only when out of memory). */
int32 Progress::recordsLoad()
{
  uint8 *data;
  int32 position;
  int32 i;

  data = (uint8 *)(*g_pHelperFuncs->malloc)(SAVE_BUFFER_SIZE);   /* helper[26] (AEEHelperFuncs +0x68) */
  if (data == (uint8 *)0x0)
    return 0;
  if (readFile(STRING_SCOREDATA_DOT_DAT, data, SAVE_BUFFER_SIZE) == 0) {
    (*g_pHelperFuncs->free)(data);   /* helper[27] (AEEHelperFuncs +0x6c) */
    return 0;
  }
  position = 0;
  for (i = 0; i < 25; i++) {
    if (recordNames[i] != (char *)0x0) {
      (*g_pHelperFuncs->free)(recordNames[i]);
      recordNames[i] = (char *)0x0;
    }
    recordNames[i] = saveReadString(data, &position);
    records[i].best = saveReadInt(data, &position);
    records[i].downloaded = saveReadInt(data, &position);
  }
  if (data != (uint8 *)0x0)
    (*g_pHelperFuncs->free)(data);
  return 1;
}

/* ==== 0x0011B6F0  (file offset 0x1B6F0)  settings_load =============================================== */
/* GUESS: name. Loads the settings file `name` ("settings.dat") through a SETTINGS_BUFFER_SIZE buffer
   (progress_read_file), as settings_save wrote them: the 7 controls, the sound and music volumes, the user
   id (the old one freed first), the time played and the launch count, which goes up by one when the app
   has just started (KHApp.bStarted, which is then cleared). When the file cannot be read only the buffer
   is freed (the binary's tail jump at 0x0011b744).
   FIXED (GAME_BUGS.md, "The save writers do not check the buffer's size"): the binary's buffer was 0x40
   bytes, which a user id of more than 19 characters overran when saved and cut when loaded, and was not
   checked. Here it is SETTINGS_BUFFER_SIZE (a shorter file reads the same) and checked. Differs from the
   binary since. */
void Progress::settingsLoad(const char *name)
{
  uint8 *data;
  int32 position;

  data = (uint8 *)(*g_pHelperFuncs->malloc)(SETTINGS_BUFFER_SIZE);   /* helper[26] (AEEHelperFuncs +0x68) */
  if (data == (uint8 *)0x0)
    return;
  if (readFile(name, data, SETTINGS_BUFFER_SIZE) == 0) {
    (*g_pHelperFuncs->free)(data);   /* helper[27] (AEEHelperFuncs +0x6c) */
    return;
  }
  position = 0;
  controls[0] = saveReadInt(data, &position);
  controls[1] = saveReadInt(data, &position);
  controls[2] = saveReadInt(data, &position);
  controls[3] = saveReadInt(data, &position);
  controls[4] = saveReadInt(data, &position);
  controls[5] = saveReadInt(data, &position);
  controls[6] = saveReadInt(data, &position);
  soundVolume = saveReadInt(data, &position);
  musicVolume = saveReadInt(data, &position);
  if (userId != (char *)0x0) {
    (*g_pHelperFuncs->free)(userId);
    userId = (char *)0x0;
  }
  userId = saveReadString(data, &position);
  playTime = saveReadInt(data, &position);
  launchCount = saveReadInt(data, &position);
  if (app->bStarted != 0)
    launchCount = launchCount + 1;
  app->bStarted = 0;
  (*g_pHelperFuncs->free)(data);
}

/* ==== 0x0011DC9C  (file offset 0x1DC9C)  save_read_byte ============================================== */
/* GUESS: names. The next byte of the saved game (`data` at *position, which it advances): a flag saved as
   the character '0' or '1', or a status flag. The byte is set to '0' first and then always copied over (by
   memmove, one byte). `progress` (what the loader progress_load fills) is not read. Ghidra had five
   arguments for the memmove (r3 only held its address) and built the byte from an unset register. Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
uint32 Progress::saveReadByte(const uint8 *data, int32 *position)
{
  uint8 byte = '0';

                    /* helper[0] void * memmove(void *dst, const void *src, uint32 n)  (AEEHelperFuncs
                       +0x0, via *(base-4)) */
  (*g_pHelperFuncs->memmove)(&byte, data + *position, 1);
  *position = *position + 1;
  return byte;
}

/* ==== 0x0011DCE8  (file offset 0x1DCE8)  save_read_float ============================================= */
/* GUESS: names. The next word of the saved game (`data` at *position, which it advances by 4), a float
   (its bits): health, maximum health; copied with memmove, so it need not be aligned. The same code as
   save_read_int. `progress` (what the loaders fill) is not read. Ghidra had five arguments for the memmove
   (r3 only held its address). Verified against the binary under emulation (unicorn, callees stubbed): 271
   cases, the same. */
float Progress::saveReadFloat(const uint8 *data, int32 *position)
{
  float value = 0;

                    /* helper[0] void * memmove(void *dst, const void *src, uint32 n)  (AEEHelperFuncs
                       +0x0, via *(base-4)) */
  (*g_pHelperFuncs->memmove)(&value, data + *position, 4);
  *position = *position + 4;
  return value;
}

/* ==== 0x0011DD34  (file offset 0x1DD34)  save_read_int =============================================== */
/* GUESS: names. The next word of the saved game (`data` at *position, which it advances by 4), an integer;
   copied with memmove, so it need not be aligned. The same code as save_read_float. `progress` (what the
   loaders fill) is not read. Ghidra had five arguments for the memmove (r3 only held its address).
   Verified against the binary under emulation (unicorn, callees stubbed): 254 cases, the same. */
int32 Progress::saveReadInt(const uint8 *data, int32 *position)
{
  int32 value = 0;

                    /* helper[0] void * memmove(void *dst, const void *src, uint32 n)  (AEEHelperFuncs
                       +0x0, via *(base-4)) */
  (*g_pHelperFuncs->memmove)(&value, data + *position, 4);
  *position = *position + 4;
  return value;
}

/* ==== 0x0011DD80  (file offset 0x1DD80)  save_read_string ============================================ */
/* GUESS: names. The next string of the saved game (`data` at *position, zero-terminated), as a new copy;
   *position is moved past its terminator. The terminator is written again after the copy, as the binary
   does. `progress` (what the loaders fill) is not read.
   FIXED (GAME_BUGS.md, "The saved game's string reader does not check its allocation"): the binary copied
   into the block without testing it. Here a failed allocation returns 0 (the loaders' fields then hold no
   string), with *position still moved on. Differs from the binary since (only when out of memory). */
char *Progress::saveReadString(const uint8 *data, int32 *position)
{
  int32 size = 0;
  char *text;

  while (data[*position + size++] != 0)
    ;
                    /* helper[26] void * malloc(uint32 size), helper[0] void * memmove(void *dst, const
                       void *src, uint32 n)  (AEEHelperFuncs +0x68, +0x0, via *(base-4)) */
  text = (char *)(*g_pHelperFuncs->malloc)(size);
  if (text != (char *)0x0) {
    (*g_pHelperFuncs->memmove)(text, data + *position, size);
    text[size - 1] = 0;
  }
  *position = *position + size;
  return text;
}

/* ==== 0x0011E010  (file offset 0x1E010)  progress_clear_states ======================================= */
/* GUESS: name. Clears all the player's named states: the 100 status texts and the 100 script variables
   (their names freed, their values 0). The status flag bytes are left as they are (out of reach without
   their texts, and set again when a slot is reused). Used by the script's setState ALL 0, the menu's
   restart, the saved-game loader (progress_load) and Progress's reset and destructor (progress_new_game,
   progress_destroy). Verified against the binary under emulation (unicorn, callees stubbed): 260 cases,
   the same. */
void Progress::clearStates()
{
  int32 i;

                    /* helper[27] void free(void *p)  (AEEHelperFuncs +0x6c, via *(base-4)) */
  for (i = 0; i < 100; i++) {
    if (statusTexts[i] != (char *)0x0) {
      (*g_pHelperFuncs->free)(statusTexts[i]);
      statusTexts[i] = (char *)0x0;
    }
    if (variableNames[i] != (char *)0x0) {
      (*g_pHelperFuncs->free)(variableNames[i]);
      variableNames[i] = (char *)0x0;
    }
    variableValues[i] = 0;
  }
}

/* ==== 0x0011E574  (file offset 0x1E574)  progress_write_file ========================================= */
/* GUESS: names. Writes `size` bytes of `data` to the file `name` through "tmp.dat": an IFileMgr from the
   app's IShell (none: returns 0), "tmp.dat" opened for reading and writing and emptied (Truncate 0) or
   else created, the data written and the file released; on success the old `name` is set aside as "bak.dat",
   "tmp.dat" renamed to `name` and "bak.dat" removed; otherwise "tmp.dat" is removed. Returns 1, or 0 when
   the file could not be opened, not all of the data was written or the rename failed (the old file then
   gets its name back). The savers: progress_save, records_save, settings_save.
   FIXED (GAME_BUGS.md, "A save cut short or a failed rename loses the save"): the binary counted any write
   of more than 0 bytes as done, and removed the old file before the rename, so a full disk or a failed
   rename lost the save. Differs from the binary since. */
int32 Progress::writeFile(const char *name, const void *data, uint32 size)
{
  IFileMgr *fileMgr;              /* [sp] */
  IFile *file;
  int32 result = 1;
  int32 setAside;                 /* whether the old file was renamed to "bak.dat" */

  if (app->a.m_pIShell->CreateInstance(AEECLSID_FILEMGR_VALUE, (void **)&fileMgr) != 0)
    return 0;
  file = fileMgr->OpenFile(STRING_TMP_DOT_DAT, 2);
  if (file != (IFile *)0x0)
    file->Truncate(0);
  else {
    file = fileMgr->OpenFile(STRING_TMP_DOT_DAT, 4);
    if (file == (IFile *)0x0)
      result = 0;
  }
  if (file != (IFile *)0x0) {
    if (file->Write(data, size) != size)
      result = 0;
    file->Release();
  }
  if (result != 0) {
    fileMgr->Remove(STRING_BAK_DOT_DAT);
    setAside = fileMgr->Rename(name, STRING_BAK_DOT_DAT) == 0;   /* fails when there is no old file */
    if (fileMgr->Rename(STRING_TMP_DOT_DAT, name) != 0) {
      result = 0;
      if (setAside != 0)
        fileMgr->Rename(STRING_BAK_DOT_DAT, name);
      fileMgr->Remove(STRING_TMP_DOT_DAT);
    }
    else
      fileMgr->Remove(STRING_BAK_DOT_DAT);
  }
  else
    fileMgr->Remove(STRING_TMP_DOT_DAT);
  fileMgr->Release();
  return result;
}

/* ==== 0x0011E6B8  (file offset 0x1E6B8)  progress_save =============================================== */
/* GUESS: name. Saves the player's progress: writes the record (health, MP, munny, experience, level,
   spells, the level's names, the status flags and texts, the script variables; save_write_*) into a
   0x800-byte buffer (the helper table's malloc), copies it to saveCopy (allocated the first time) and,
   when `name` names a file ("savegame.dat", "replaygame.dat"), writes it there (progress_write_file),
   returning that result; else returns 1. The buffer is freed.
   FIXED (GAME_BUGS.md, "The save writers do not check the buffer's size"): the binary's writers have no
   limit and its allocations were not checked. Here the record's size is worked out first, and 0 returned
   (nothing saved) when it is more than the buffer or an allocation fails. Differs from the binary since. */
int32 Progress::save(const char *name)
{
  uint8 *data;
  int32 position;
  int32 result = 1;
  int32 count;
  int32 i;
  uint32 size;                    /* the record's size: 66 bytes and the strings */

  size = 66 + 2;
  if (app->pBufc4 != (char *)0x0)
    size += (*g_pHelperFuncs->strlen)(app->pBufc4);
  if (app->pBufc8 != (char *)0x0)
    size += (*g_pHelperFuncs->strlen)(app->pBufc8);
  for (i = 0; i < 100; i++) {
    if (statusFlags[i] != 0)
      size += 2 + (statusTexts[i] != (char *)0x0 ? (*g_pHelperFuncs->strlen)(statusTexts[i]) : 0);
    if (variableNames[i] != (char *)0x0)
      size += 5 + (*g_pHelperFuncs->strlen)(variableNames[i]);
  }
  if (size > SAVE_BUFFER_SIZE)
    return 0;
  data = (uint8 *)(*g_pHelperFuncs->malloc)(SAVE_BUFFER_SIZE);   /* helper[26] (AEEHelperFuncs +0x68) */
  if (data == (uint8 *)0x0)
    return 0;
  position = 0;
  saveWriteFloat(health, data, &position);
  saveWriteFloat(maximumHealth, data, &position);
  saveWriteInt(magicPoints, data, &position);
  saveWriteInt(maximumMagicPoints, data, &position);
  saveWriteInt(munny, data, &position);
  saveWriteInt(levelRewardTwoCount, data, &position);
  saveWriteInt(levelRewardThreeCount, data, &position);
  saveWriteInt(experience, data, &position);
  saveWriteInt(level, data, &position);
  saveWriteInt(field_5ac, data, &position);
  saveWriteInt(field_5b0, data, &position);
  saveWriteInt(field_5b4, data, &position);
  for (i = 0; i < 3; i++)
    saveWriteByte(spells[i] != 0 ? '1' : '0', data, &position);
  saveWriteByte(showEnemyHealth != 0 ? '1' : '0', data, &position);
  saveWriteString(app->pBufc4, data, &position);
  saveWriteString(app->pBufc8, data, &position);
  saveWriteByte(summaryPending != 0 ? '1' : '0', data, &position);
  saveWriteByte(levelLoaded != 0 ? '1' : '0', data, &position);
  count = 0;
  for (i = 0; i < 100; i++) {
    if (statusFlags[i] != 0)
      count++;
  }
  saveWriteInt(count, data, &position);
  for (i = 0; i < 100; i++) {
    if (statusFlags[i] != 0) {
      saveWriteByte(statusFlags[i], data, &position);
      saveWriteString(statusTexts[i], data, &position);
    }
  }
  count = 0;
  for (i = 0; i < 100; i++) {
    if (variableNames[i] != (char *)0x0)
      count++;
  }
  saveWriteInt(count, data, &position);
  for (i = 0; i < 100; i++) {
    if (variableNames[i] != (char *)0x0) {
      saveWriteInt(variableValues[i], data, &position);
      saveWriteString(variableNames[i], data, &position);
    }
  }
  saveWriteInt(field_5b8, data, &position);
  if (saveCopy == (uint8 *)0x0)
    saveCopy = (uint8 *)(*g_pHelperFuncs->malloc)(SAVE_BUFFER_SIZE);
  if (saveCopy == (uint8 *)0x0) {
    (*g_pHelperFuncs->free)(data);
    return 0;
  }
  (*g_pHelperFuncs->memmove)(saveCopy, data, SAVE_BUFFER_SIZE);   /* helper[0] (AEEHelperFuncs +0x0) */
  if (name != (const char *)0x0)
    result = writeFile(name, data, position);
  (*g_pHelperFuncs->free)(data);   /* helper[27] (AEEHelperFuncs +0x6c) */
  return result;
}

/* ==== 0x0011EA18  (file offset 0x1EA18)  records_save ================================================ */
/* GUESS: name. Saves the 25 records (each one's name, best and downloaded; save_write_*) through a
   0x800-byte buffer to "scoredata.dat" (progress_write_file), returning that result; records_load reads
   them back.
   FIXED (GAME_BUGS.md, "The save writers do not check the buffer's size"): as progress_save, the size is
   worked out first and 0 returned when it is more than the buffer or the allocation fails. Differs from
   the binary since. */
int32 Progress::recordsSave()
{
  uint8 *data;
  int32 position;
  int32 result;
  int32 i;
  uint32 size = 25 * 9;           /* each record: a terminator and two words, and its name */

  for (i = 0; i < 25; i++)
    if (recordNames[i] != (char *)0x0)
      size += (*g_pHelperFuncs->strlen)(recordNames[i]);
  if (size > SAVE_BUFFER_SIZE)
    return 0;
  data = (uint8 *)(*g_pHelperFuncs->malloc)(SAVE_BUFFER_SIZE);   /* helper[26] (AEEHelperFuncs +0x68) */
  if (data == (uint8 *)0x0)
    return 0;
  position = 0;
  for (i = 0; i < 25; i++) {
    saveWriteString(recordNames[i], data, &position);
    saveWriteInt(records[i].best, data, &position);
    saveWriteInt(records[i].downloaded, data, &position);
  }
  result = writeFile(STRING_SCOREDATA_DOT_DAT, data, position);
  (*g_pHelperFuncs->free)(data);   /* helper[27] (AEEHelperFuncs +0x6c) */
  return result;
}

/* ==== 0x0011EAD4  (file offset 0x1EAD4)  settings_save =============================================== */
/* GUESS: name. Saves the settings (the 7 controls, the sound and music volumes, the user id, the time
   played and the launch count; save_write_*) through a SETTINGS_BUFFER_SIZE buffer to the file `name`,
   "settings.dat" (progress_write_file), returning that result; settings_load reads them back.
   FIXED (GAME_BUGS.md, "The save writers do not check the buffer's size"): the binary's buffer was 0x40
   bytes, unchecked, which a user id of more than 19 characters overran. Here the buffer is
   SETTINGS_BUFFER_SIZE, and 0 is returned when the settings do not fit or the allocation fails. Differs
   from the binary since. */
int32 Progress::settingsSave(const char *name)
{
  uint8 *data;
  int32 position;
  int32 result;

  if (userId != (char *)0x0 && (*g_pHelperFuncs->strlen)(userId) + 45 > SETTINGS_BUFFER_SIZE)
    return 0;                                     /* 11 words, the id and its terminator */
  data = (uint8 *)(*g_pHelperFuncs->malloc)(SETTINGS_BUFFER_SIZE);   /* helper[26] (AEEHelperFuncs +0x68) */
  if (data == (uint8 *)0x0)
    return 0;
  position = 0;
  saveWriteInt(controls[0], data, &position);
  saveWriteInt(controls[1], data, &position);
  saveWriteInt(controls[2], data, &position);
  saveWriteInt(controls[3], data, &position);
  saveWriteInt(controls[4], data, &position);
  saveWriteInt(controls[5], data, &position);
  saveWriteInt(controls[6], data, &position);
  saveWriteInt(soundVolume, data, &position);
  saveWriteInt(musicVolume, data, &position);
  saveWriteString(userId, data, &position);
  saveWriteInt(playTime, data, &position);
  saveWriteInt(launchCount, data, &position);
  result = writeFile(name, data, position);
  (*g_pHelperFuncs->free)(data);   /* helper[27] (AEEHelperFuncs +0x6c) */
  return result;
}

/* ==== 0x0011FDDC  (file offset 0x1FDDC)  progress_set_record ========================================= */
/* GUESS: names. Stores the record of the level `name`: a record with that name (strcmp) gets `best`
   (unless it is -1) and `downloaded`, and 1 is returned, without saving; otherwise the last free slot
   (name 0 or "") gets the name (string_replace), `best` (even -1) and `downloaded`, the records are saved
   (records_save) and 1 is returned; 0 when all 25 slots are taken. Used after a level for a better score
   (screen_stack_handle_event's level summary, which saves the records after it: GAME_BUGS.md, "A better
   score for a known level is not saved at once"), by the ranking's reply (screen_stack_on_web_event, cases 6
   and 7: the downloaded list's name~value pairs). Verified against the binary under emulation (unicorn,
   callees stubbed): 9,000 cases, the same. */
int32 Progress::setRecord(const char *name, int32 best, int32 downloaded)
{
  int32 freeSlot = -1;
  int32 i;

  for (i = 0; i < 25; i++) {
    if (recordNames[i] == (char *)0x0 ||
        (*g_pHelperFuncs->strcmp)(recordNames[i], STRING_EMPTY_001278E8) == 0)
      freeSlot = i;
    else if ((*g_pHelperFuncs->strcmp)(name, recordNames[i]) == 0) {
      if (best != -1)
        records[i].best = best;
      records[i].downloaded = downloaded;
      return 1;
    }
  }
  if (freeSlot == -1)
    return 0;
  if (recordNames[freeSlot] != (char *)0x0) {
    (*g_pHelperFuncs->free)(recordNames[freeSlot]);
    recordNames[freeSlot] = (char *)0x0;
  }
  app->context->stringReplace(name, &recordNames[freeSlot]);
  records[freeSlot].best = best;
  records[freeSlot].downloaded = downloaded;
  recordsSave();
  return 1;
}

/* ==== 0x0011FEF4  (file offset 0x1FEF4)  progress_set_status ========================================= */
/* GUESS: names. Sets the player's status text `name` (a named flag, progress_get_status): with `flag` 0,
   removes the first text equal to it (its flag cleared, the text freed); else stores a copy of it with the
   flag (its low byte) in a free slot (progress_find_free_status), when there is one and `name` is not
   empty. Used for "OUT_OF_MAGIC" and by the script's setState.
   FIXED (GAME_BUGS.md, "Setting a status flag again adds a second copy"): the binary did not look for the
   name first. Here a text already stored only gets the new flag. Differs from the binary since. */
void Progress::setStatus(const char *name, int32 flag)
{
  int32 i;

                    /* helper[4] int strcmp(const char *a, const char *b), helper[27] void free(void
                       *p), helper[5] uint32 strlen(const char *s)  (AEEHelperFuncs +0x10, +0x6c,
                       +0x14, via *(base-4)) */
  if (flag == 0) {
    for (i = 0; i < 100; i++)
      if (statusTexts[i] != (char *)0x0 &&
          (*g_pHelperFuncs->strcmp)(statusTexts[i], name) == 0) {
        statusFlags[i] = 0;
        (*g_pHelperFuncs->free)(statusTexts[i]);
        statusTexts[i] = (char *)0x0;
        return;
      }
    return;
  }
  for (i = 0; i < 100; i++)
    if (statusTexts[i] != (char *)0x0 &&
        (*g_pHelperFuncs->strcmp)(statusTexts[i], name) == 0) {
      statusFlags[i] = (uint8)flag;
      return;
    }
  i = findFreeStatus();
  if (i == -1 || (*g_pHelperFuncs->strlen)(name) == 0)
    return;
  app->context->stringReplace(name, &statusTexts[i]);
  statusFlags[i] = (uint8)flag;
}

/* ==== 0x001200AC  (file offset 0x200AC)  progress_set_user_id ======================================== */
/* GUESS: name. Stores a copy of the online user id a server reply gave (web_request_parse_reply, for a
   download's and a ranking's reply), unless the player has one already (not 0, not ""): it is the uid= of
   the web requests (screen_stack_handle_event) and is saved with the game (settings_save, settings_load). Returns
   nothing: r0 is strcmp's result on the early exit, strcpy's after the tail jump, and no caller reads it.
   FIXED (GAME_BUGS.md, "Storing the online user id leaks an empty one"): the binary overwrote a stored ""
   without freeing it and did not check the allocation. Here the "" is freed, and the copy made only when
   the allocation worked. Differs from the binary since. */
void Progress::setUserId(const char *userId)
{
                    /* helper[4] int strcmp(const char *a, const char *b), helper[5] uint32 strlen(const
                       char *s), helper[2] char * strcpy(char *dst, const char *src)  (AEEHelperFuncs
                       +0x10, +0x14, +0x8, via *(base-4)) */
  if (this->userId != (char *)0x0 &&
      (*g_pHelperFuncs->strcmp)(this->userId, STRING_EMPTY_001278E8) != 0)
    return;
  if (this->userId != (char *)0x0)
    operator delete[](this->userId);
  this->userId = (char *)operator new[]((*g_pHelperFuncs->strlen)(userId) + 1);
  if (this->userId != (char *)0x0)
    (*g_pHelperFuncs->strcpy)(this->userId, userId);
}

/* ==== 0x00120120  (file offset 0x20120)  progress_set_variable ======================================= */
/* GUESS: names. Sets the level script's variable `name` to `value` (the script's setVar): the existing
   one, else a new one in the first free slot (a copy of the name, string_replace); nothing when all 100
   are in use. The binary keeps a flag for the second search that is always set (r8 = 1 at 0x00120130,
   tested at 0x0012017c). Verified against the binary under emulation (unicorn, callees stubbed): 2,000
   cases, the same. */
void Progress::setVariable(const char *name, int32 value)
{
  int32 i;

                    /* helper[4] int strcmp(const char *a, const char *b)  (AEEHelperFuncs +0x10,
                       via *(base-4)) */
  for (i = 0; i < 100; i++)
    if (variableNames[i] != (char *)0x0 &&
        (*g_pHelperFuncs->strcmp)(variableNames[i], name) == 0) {
      variableValues[i] = value;
      return;
    }
  for (i = 0; i < 100; i++)
    if (variableNames[i] == (char *)0x0) {
      app->context->stringReplace(name, &variableNames[i]);
      variableValues[i] = value;
      return;
    }
}

/* ==== 0x001216C4  (file offset 0x216C4)  progress_add_play_time ====================================== */
/* GUESS: name. Adds the whole seconds since the app's dwStartTimeMS (set at EVT_APP_START) to the time
   played (playTime), then moves dwStartTimeMS on by those seconds, so the next call counts from there.
   kh_OnAppStop calls it before saving the settings, and the online menu (screen_stack_handle_event) before
   each request that sends playTime as t=.
   FIXED (GAME_BUGS.md, "The time played falls behind"): the binary dropped the leftover milliseconds by
   reading the clock a second time for the new start. Here the start moves on by the seconds counted only,
   so the leftover stays for the next call. Differs from the binary since. */
void Progress::addPlayTime()
{
  uint32 now;
  uint32 seconds;

                    /* helper[43] uint32 aee_GetTimeMS(void)  (AEEHelperFuncs +0xac, via *(base-4))
                        */
  now = (*g_pHelperFuncs->aee_GetTimeMS)();
  seconds = (uint32)(now - app->dwStartTimeMS) / 1000;
  playTime = playTime + seconds;
  app->dwStartTimeMS = app->dwStartTimeMS + seconds * 1000;
}

/* ==== 0x00124674  (file offset 0x24674)  save_write_byte ============================================= */
/* GUESS: name. Appends one byte to the saved game being written (`data` at *position, which it advances):
   a flag as the character '0' or '1', or a status flag. The byte is copied by memmove from the argument's
   stack slot (the binary spills r0 - r3 for it). `progress` (what the writer progress_save saves) is not
   read. Returns nothing: r0 is only reloaded from that spill (Ghidra's undefined8), and no caller reads
   it. Verified against the binary under emulation (unicorn, callees stubbed): 757 cases, the same. */
void Progress::saveWriteByte(uint8 byte, uint8 *data, int32 *position)
{
                    /* helper[0] void * memmove(void *dst, const void *src, uint32 n)  (AEEHelperFuncs
                       +0x0, via *(base-4)) */
  (*g_pHelperFuncs->memmove)(data + *position, &byte, 1);
  *position = *position + 1;
}

/* ==== 0x001246B4  (file offset 0x246B4)  save_write_float ============================================ */
/* GUESS: name. Appends a float (its bits) to the saved game being written (`data` at *position, which it
   advances by 4): health, maximum health. Copied with memmove, so it need not be aligned; the same code as
   save_write_int. `progress` is not read. Returns nothing: r0 is only reloaded from the spill of r0 - r3.
   Ghidra had dropped the memmove's size (r2 = 4). Verified against the binary under emulation (unicorn,
   callees stubbed): 758 cases, the same. */
void Progress::saveWriteFloat(float value, uint8 *data, int32 *position)
{
                    /* helper[0] void * memmove(void *dst, const void *src, uint32 n)  (AEEHelperFuncs
                       +0x0, via *(base-4)) */
  (*g_pHelperFuncs->memmove)(data + *position, &value, 4);
  *position = *position + 4;
}

/* ==== 0x001246F4  (file offset 0x246F4)  save_write_int ============================================== */
/* GUESS: name. Appends a word to the saved game being written (`data` at *position, which it advances by
   4): a count, a key code, a record's values. Copied with memmove, so it need not be aligned; the same
   code as save_write_float. `progress` is not read. Returns nothing: r0 is only reloaded from the spill of
   r0 - r3. Ghidra had dropped the memmove's size (r2 = 4). Verified against the binary under emulation
   (unicorn, callees stubbed): 754 cases, the same. */
void Progress::saveWriteInt(int32 value, uint8 *data, int32 *position)
{
                    /* helper[0] void * memmove(void *dst, const void *src, uint32 n)  (AEEHelperFuncs
                       +0x0, via *(base-4)) */
  (*g_pHelperFuncs->memmove)(data + *position, &value, 4);
  *position = *position + 4;
}

/* ==== 0x00124734  (file offset 0x24734)  save_write_string =========================================== */
/* GUESS: name. Appends a string with its terminator to the saved game being written (`data` at *position,
   which it advances past it); a null one is written as "", so that save_read_string gives back an empty
   string: level names, status texts, variable and record names, the user id. There is no check against the
   buffer's size: the savers work the size out before they write (GAME_BUGS.md, "The save writers do not
   check the buffer's size"). `progress` is not read. Returns the new position (r0
   is what it stores last); no caller reads it. Verified against the binary under emulation (unicorn,
   callees stubbed): 731 cases, the same. */
int32 Progress::saveWriteString(const char *text, uint8 *data, int32 *position)
{
  int32 size;

  if (text == (const char *)0x0)
    text = STRING_EMPTY_001278E8;
                    /* helper[5] uint32 strlen(const char *s), helper[0] void * memmove(void *dst, const
                       void *src, uint32 n)  (AEEHelperFuncs +0x14, +0x0, via *(base-4)) */
  size = (*g_pHelperFuncs->strlen)(text) + 1;
  (*g_pHelperFuncs->memmove)(data + *position, text, size);
  *position = *position + size;
  return *position;
}

