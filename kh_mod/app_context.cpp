/* app_context.cpp - AppContext */
#include "kh_mod.hpp"

/* ==== 0x0010C218  (file offset 0x0C218)  app_context_create ========================================== */
/* GUESS: names. The constructor of the app's context (KHApp.context; 0x14 bytes, allocated when `context`
   is 0; returns 0 when out of memory): the object most of the game's functions take first, often without
   reading it. It holds a Swerve Transform (ISwerve::CreateObject, its result in *error: kh_OnAppStart
   passes &KHApp.nErr) and two sound sets, none yet. Verified against the binary under emulation (unicorn,
   callees stubbed): 3,000 cases with the others of its round, the same. */
AppContext::AppContext(int32 *error)   /* 0x14 bytes */
{
  KHApp *app;

                    /* helper[48] void * GetAppInstance(void)  (AEEHelperFuncs +0xc0, via *(base-4)) */
  this->app = app = (KHApp *)(*g_pHelperFuncs->GetAppInstance)();
  transform = (ISwerveObject *)0x0;
                    /* swv21brew: ISwerve_CreateObject (0x0102479c, ISwerve vtbl[4] +0x10) on
                       GetAppInstance()->pSwerve (KHApp+0x64): creates a Transform (class 26 = 0x1a,
                       swv_Create_Transform 0x0103b68c) into context->transform. */
  *error = app->pSwerve->CreateObject(SWV_TRANSFORM, (void **)&transform);
  sounds[0] = (SoundSet *)0x0;
  music = MUSIC_NONE;
  sounds[1] = (SoundSet *)0x0;
}

/* ==== 0x0010CEE4  (file offset 0x0CEE4)  app_context_destroy ========================================= */
/* GUESS: names. The app's context's destructor: releases its Transform, destroys its sound sets
   (sound_set_destroy) and frees it when `freeIt` is set (the binary's tail jump to helper_free at
   0x0010cf44). Called by kh_OnAppStop. Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases with the others of its round, the same. */
AppContext::~AppContext()
{
  if (transform != (ISwerveObject *)0x0)
    transform->Release();
  if (sounds[0] != (SoundSet *)0x0) {
    delete sounds[0];
    sounds[0] = (SoundSet *)0x0;
  }
  if (sounds[1] != (SoundSet *)0x0) {
    delete sounds[1];
    sounds[1] = (SoundSet *)0x0;
  }
}

/* ==== 0x0010D4DC  (file offset 0x0D4DC)  string_to_float ============================================= */
/* GUESS: names. The number written in `text` (the narrow text widened, then BREW's wstrtofloat), as a
   float; 0 when out of memory. `context` (the app's context) is not read. Verified against the
   binary under emulation (unicorn, callees stubbed): 1,040 cases, the same. */
float AppContext::stringToFloat(char *text)
{
  float value = 0;
  int32 size;
  AECHAR *wide;
  double number;

                    /* helper[5] uint32 strlen(const char *s), helper[26] void * malloc(uint32 size) */
  size = (*g_pHelperFuncs->strlen)(text) * 2 + 2;
  wide = (AECHAR *)(*g_pHelperFuncs->malloc)(size);
  if (wide != (AECHAR *)0x0) {
                    /* helper[16] AECHAR * strtowstr(const char *src, AECHAR *dst, int nDstBytes),
                       helper[18] double wstrtofloat(const AECHAR *s), helper[27] void free(void *p) */
    (*g_pHelperFuncs->strtowstr)(text, wide, size);
    number = (*g_pHelperFuncs->wstrtofloat)(wide);
    value = (float)number;
    (*g_pHelperFuncs->free)(wide);
  }
  return value;
}

/* ==== 0x0010E210  (file offset 0x0E210)  string_to_wide ============================================== */
/* GUESS: name. A new wide copy of the narrow string *text, in *wide (the caller frees it); returns it, or
   0 (and *wide 0) when out of memory. Takes the string by reference but only reads it; `context` (the
   app's) is not read. Ghidra had it as void: the binary returns strtowstr's result through its tail jump
   at 0x0010e274, or malloc's 0. Verified against the binary under emulation (unicorn, callees stubbed):
   996 cases, the same. */
AECHAR *AppContext::stringToWide(char **text, AECHAR **wide)
{
  int32 size;

                    /* helper[5] uint32 strlen(const char *s), helper[26] void * malloc(uint32 size)
                       (AEEHelperFuncs +0x14, +0x68, via *(base-4)) */
  size = (*g_pHelperFuncs->strlen)(*text) * 2 + 2;
  *wide = (AECHAR *)(*g_pHelperFuncs->malloc)(size);
  if (*wide == (AECHAR *)0x0)
    return *wide;
                    /* helper[16] AECHAR * strtowstr(const char *src, AECHAR *dst, int nDstBytes)
                       (AEEHelperFuncs +0x40, via *(base-4)) */
  return (*g_pHelperFuncs->strtowstr)(*text, *wide, size);
}

/* ==== 0x0010EEFC  (file offset 0x0EEFC)  script_parse_lines ========================================== */
/* GUESS: names. Parses a script, one command per line ("\r\n"): returns the number of lines and, in
   *commands, a new array of that many commands (script_command_create, script_command_parse with `owner`);
   0 for no text. Used for the scripts of the level objects and of the screens. Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
int32 AppContext::scriptParseLines(char *text, ScriptCommand ***commands, int32 owner)
{
  char **lines;
  int32 count = 0;
  int32 i;

  if (text == (char *)0x0)
    return 0;
  count = stringSplit(text, (char *)STRING_CARRIAGE_RETURN_NEWLINE_00127F08, (char **)0x0, 0);
  lines = (char **)operator new[](count << 2);
  stringSplit(text, (char *)STRING_CARRIAGE_RETURN_NEWLINE_00127F08, lines, count);
  *commands = (ScriptCommand **)operator new[](count << 2);
  for (i = 0; i < count; i++) {
    (*commands)[i] = new ScriptCommand();
    ((*commands)[i])->parse(owner, lines[i]);
  }
  for (i = 0; i < count; i++)
    operator delete[](lines[i]);
  operator delete[](lines);
  return count;
}

/* ==== 0x0010EFD4  (file offset 0x0EFD4)  string_remove_prefix ======================================== */
/* GUESS: name. When `text` begins with `prefix`, copies what follows it into `out` and returns 1; else
   returns 0 and leaves `out` as it is. The terminator is written twice (by strcpy, then by hand), as the
   binary does. The script's parser takes a line's arguments this way ("if ", "loadSounds ", ...); its
   runner strips a condition's "!" in place (out == text: strcpy copies over its own source, which BREW's
   forward copy allows). `context` (the app's) is not read. Verified against the binary under emulation
   (unicorn, callees stubbed): 964 cases, the same. */
int32 AppContext::stringRemovePrefix(const char *prefix, char *text, char *out)
{
  int32 prefixLength;
  int32 textLength;

                    /* helper[62] boolean strbegins(const char *prefix, const char *s), helper[5] uint32
                       strlen(const char *s), helper[2] char * strcpy(char *dst, const char *src)
                       (AEEHelperFuncs +0xf8, +0x14, +0x08, via *(base-4)) */
  if ((*g_pHelperFuncs->strbegins)(prefix, text) == 0)
    return 0;
  prefixLength = (*g_pHelperFuncs->strlen)(prefix);
  textLength = (*g_pHelperFuncs->strlen)(text);
  (*g_pHelperFuncs->strcpy)(out, text + prefixLength);
  out[textLength - prefixLength] = 0;
  return 1;
}

/* ==== 0x0010FAA8  (file offset 0x0FAA8)  files_remove_by_prefix ====================================== */
/* GUESS: names. Removes every file of the module's folder whose name starts with `prefix` (case-
   insensitive, strnicmp over strlen(prefix)): an IFileMgr from the app's IShell, files only enumerated
   from the root (""), each match removed (IFileMgr Remove). Returns CreateInstance's error, else the last EnumInit's
   result (0 on success). Its only caller, the menus' event 9 (screen_stack_on_web_event), removes the
   downloaded worlds ("island", "wonderland", "agrabah", "castle").
   FIXED (GAME_BUGS.md, "The world files are removed while they are enumerated"): the binary removed each
   match inside one enumeration, which BREW does not define. Here the enumeration is started again after
   each removal, until a pass removes nothing (a file that cannot be removed is passed over). Differs from the
   binary since. */
int32 AppContext::filesRemoveByPrefix(const char *prefix)
{
  int32 result;
  IFileMgr *fileMgr;            /* sp+0x50 */
  FileInfo info;                /* sp+0x04 */
  IShell *shell = app->a.m_pIShell;
  int32 removed;                /* whether the pass removed a file: then the folder is listed again */

  result = shell->CreateInstance(AEECLSID_FILEMGR_VALUE, (void **)&fileMgr);
  if (result == 0) {
    do {
      removed = 0;
      result = fileMgr->EnumInit(STRING_EMPTY_00127F78, 0);
      if (result == 0) {
        while (removed == 0 && fileMgr->EnumNext(&info) != 0) {
          if ((*g_pHelperFuncs->strnicmp)(info.szName, prefix, (*g_pHelperFuncs->strlen)(prefix)) == 0 &&
              fileMgr->Remove(info.szName) == 0)
            removed = 1;
        }
      }
    } while (removed != 0);
    fileMgr->Release();
  }
  return result;
}

/* ==== 0x00110084  (file offset 0x10084)  string_split ================================================ */
/* GUESS: names. Splits `text` at each `separator` character (its first; a longer separator is also
   skipped): returns the number of parts, and with maxParts > 0 stores each part as a new string in parts[0
   ...]. Called first with no array to count the parts, then with an array that many long; its callers pass
   the count they got, except script_sequence_create, which splits each line at ":" into 2. `context` (the
   app's context) is not read. Written from its disassembly (0x00110084 - 0x0011017c).
   FIXED (GAME_BUGS.md, "The string splitter can write one part past its array"): the binary stored part n
   while n <= maxParts, one more than the array has room for. Here it stores while n < maxParts; a part
   whose allocation fails is left 0. Differs from the binary since (only for more parts than maxParts). */
int32 AppContext::stringSplit(char *text, char *separator, char **parts, int32 maxParts)
{
  int32 length;
  int32 size;
  int32 next;
  int32 i = 0;
  int32 start = 0;
  int32 count = 0;

                    /* helper[5] uint32 strlen(const char *s), helper[51] int strncmp(const char *a,
                       const char *b, uint32 n), helper[50] char * strncpy(char *dst, const char *src,
                       uint32 n) */
  length = (*g_pHelperFuncs->strlen)(text);
  for (;;) {
    if ((*g_pHelperFuncs->strncmp)(text + i, separator, 1) == 0 || i == length) {
      size = i - start + 1;
      if (count < maxParts) {
        parts[count] = (char *)operator new[](size);
        if (parts[count] != (char *)0x0) {
          (*g_pHelperFuncs->strncpy)(parts[count], text + start, size - 1);
          parts[count][size - 1] = 0;
        }
      }
      count++;
      next = i + (int32)(*g_pHelperFuncs->strlen)(separator);
      if (next < length)
        i = next - 1;
      start = i + 1;
    }
    if (i == length)
      return count;
    i++;
  }
}

/* ==== 0x001106A0  (file offset 0x106A0)  script_run_if_block ========================================= */
/* GUESS: names. Runs the block after an If / IfVar (0x10 / 0x50) whose result is `holds`, with *index just
   past it: the commands up to the Else (0x11) or the EndIf (0x12) when it holds, else those from the Else
   (the Else itself included, a no-op) to the EndIf; the other branch is skipped, a nested block whole (by
   its depth). A nested If / IfVar recurses with its own result. Leaves *index past the EndIf and returns
   1, or -1 at once for a Break (8), which ends the whole script (script_run). The command count is not
   checked: a block without its EndIf would run past the end. `context` is only passed on
   (level_object_run_script passes the app's context, app_context_run_object_script its own object).
   Verified against the binary under emulation (unicorn, callees stubbed): 4,586 cases, the same. */
int32 AppContext::scriptRunIfBlock(int32 *index, int32 holds, ScriptCommand **commands)
{
  int32 depth = 0;
  int32 type;
  int32 result;

  if (holds == 0) {
    while ((type = commands[*index]->type) != 0x11) {          /* skip to the Else */
      if (type == 0x12) {                                      /* there is none */
        (*index)++;
        return 1;
      }
      do {
        type = commands[*index]->type;
        if (type == 0x10 || type == 0x50)
          depth++;
        else if (type == 0x12)
          depth--;
        (*index)++;
      } while (depth != 0);
    }
    do {                                                       /* run the Else branch */
      result = (commands[*index])->run();
      type = commands[*index]->type;
      if (type == 0x10 || type == 0x50) {
        (*index)++;
        if (scriptRunIfBlock(index, result, commands) == -1)
          return -1;
      }
      else if (type == 8)
        return -1;
      else
        (*index)++;
    } while (commands[*index]->type != 0x12);
  }
  else {
    while ((type = commands[*index]->type) != 0x11 && type != 0x12) {   /* run the If branch */
      result = (commands[*index])->run();
      type = commands[*index]->type;
      if (type == 0x10 || type == 0x50) {
        (*index)++;
        if (scriptRunIfBlock(index, result, commands) == -1)
          return -1;
      }
      else if (type == 8)
        return -1;
      else
        (*index)++;
    }
    while (commands[*index]->type != 0x12) {                   /* skip to the EndIf */
      do {
        type = commands[*index]->type;
        if (type == 0x10 || type == 0x50)
          depth++;
        else if (type == 0x12)
          depth--;
        (*index)++;
      } while (depth != 0);
    }
  }
  (*index)++;                                                  /* past the EndIf */
  return 1;
}

/* ==== 0x001108AC  (file offset 0x108AC)  script_run ================================================== */
/* GUESS: names. Runs a script: its `count` commands in order (script_command_run); after an If / IfVar,
   the block that follows (script_run_if_block, with the condition's result). A Break inside a block ends
   the script (-1 returned); one outside any block is only run, and the script goes on. Otherwise returns
   the index it stopped at (count). `context` is only passed on to the blocks. Used by
   level_object_run_script (an object's scripts) and app_context_run_object_script. Verified against the
   binary under emulation (unicorn, callees stubbed): 2,914 cases, the same. */
int32 AppContext::scriptRun(int32 count, ScriptCommand **commands)
{
  int32 index = 0;
  int32 result;

  while (index < count) {
    result = commands[index]->run();
    if (commands[index]->type == 0x10 || commands[index]->type == 0x50) {
      index++;
      if (scriptRunIfBlock(&index, result, commands) == -1)
        return -1;
    }
    else
      index++;
  }
  return index;
}

/* ==== 0x001132A8  (file offset 0x132A8)  app_context_bind_screen ===================================== */
/* GUESS: name. Binds the Graphics3D (KHApp.pSwerveTarget) to the screen bitmap and the view rectangle
   (BindTarget with the screen IDIB's cx, cy, nPitch, pBmp and rcView, as kh_OnAppStart does; JSR-184 1.1,
   Graphics3D.bindTarget), its result kept in KHApp.nErr, and makes the camera's aspect ratio the view's
   width over its height (camera_set_perspective; -1.0 keeps the field of view and the clipping planes).
   Called by the intro and the screen stack when 3D drawing starts again. Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
void AppContext::bindScreen()
{
  KHApp *app = this->app;
  float width;
  float height;

  this->app->nErr =
       app->pSwerveTarget->BindTarget(app->pScreenDIB->cx, app->pScreenDIB->cy, app->pScreenDIB->nPitch, app->pScreenDIB->pBmp, app->rcView.x, app->rcView.y, app->rcView.dx, app->rcView.dy);
  app = this->app;
  width = (float)app->rcView.dx;
  height = (float)app->rcView.dy;
  cameraSetPerspective(FLOAT_MINUS_1, (width / height), FLOAT_MINUS_1, FLOAT_MINUS_1);
}

/* ==== 0x00113374  (file offset 0x13374)  direction_to ================================================ */
/* GUESS: names. The direction from (x2, y2) toward (x1, y1) (floats, their bits), in degrees, -180..180:
   the angle of d = (x1 - x2, y1 - y2) from +y, counter-clockwise positive (atan2(-dx, dy)), worked out as
   acos(dy / |d|), clamped to -1..1 first (rounding can take it past), times FLOAT_RADIANS_TO_DEGREES and
   negated when dx > 0. 0 when the points are the same. The compares are the binary's beq, movhi, ldrcc and
   bls, written after the comma. r1, which Ghidra returned as the high word, is only dx popped back from
   the stack vector. 23 call sites: turning enemies, the camera and hitspheres toward points,
   motion_entity_turn's orbit. Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases, the same. */
float AppContext::directionTo(float x1, float y1, float x2, float y2)
{
  float vector[3];
  float length;
  float cosine;
  float angle;
  double wide;

  vector[0] = (x1 - x2);
  vector[1] = (y1 - y2);
  vector[2] = 0;
  length = vectorLength(vector);
  if ((length == 0))
    return 0;
  cosine = (vector[1] / length);
  wide = (double)cosine;
  if ((ONE_DOUBLE < wide))
    cosine = 1.0f;
  wide = (double)cosine;
  if ((wide < DOUBLE_MINUS_ONE))
    cosine = FLOAT_MINUS_1;
  angle = (float)(Math::acos((double)cosine));
  angle = (angle * FLOAT_RADIANS_TO_DEGREES);
  wide = (double)vector[0];
  if ((ZERO_DOUBLE < wide))
    angle = -angle;
  return angle;
}

/* ==== 0x00113654  (file offset 0x13654)  string_hash ================================================= */
/* GUESS: name. The game's name hash: every name in the scenes, level data and scripts is turned into a
   number by it (LevelObject.nameId, ScriptCommand.hash, animation user ids, text parameters). From the
   last character back to the first, h = h * 1664525 + c + 1013904223; then the absolute value (as a signed
   word), kept to 30 bits. The two constants (0x0019660D, 0x3C6EF35F) are the well-known linear
   congruential generator multiplier and increment from Numerical Recipes, here used with each character
   mixed in. "Camera" gives 0x2E6723BD and "Character" 0x10C617E4, the hashes game_find_object tests; ""
   gives 0. `context` (the app's) is not read. Verified against the binary under emulation (unicorn,
   callees stubbed): 3,000 cases, the same. */
uint32 AppContext::stringHash(const char *text)
{
  uint32 hash = 0;
  int32 length;

                    /* helper[5] uint32 strlen(const char *s)  (AEEHelperFuncs +0x14, via *(base-4)) */
  length = (*g_pHelperFuncs->strlen)(text);
  while (length-- > 0)
    hash = hash * 0x0019660D + (uint8)text[length] + 0x3C6EF35F;
  if ((int32)hash < 0)
    hash = -hash;
  return hash & 0x3fffffff;
}

/* ==== 0x001137D4  (file offset 0x137D4)  vector_length =============================================== */
/* GUESS: name. The length of a 3-component float vector: sqrt(x*x + y*y + z*z), as
   float_sqrt(float_add(z*z, float_add(y*y, x*x))) (the square root is a tail jump at 0x0011381c).
   `context` (KHApp.context) is not read. Ghidra listed float_sqrt's body here. Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
float AppContext::vectorLength(float *vector)
{
  float sum = (vector[0] * vector[0]);

  sum = ((vector[1] * vector[1]) + sum);
  return Math::sqrtf(((vector[2] * vector[2]) + sum));
}

/* ==== 0x00113820  (file offset 0x13820)  vector_length3 ============================================== */
/* GUESS: name. The length sqrt(x*x + y*y + z*z) of a vector given by its 3 float components, as
   float_sqrt(float_add(z*z, float_add(y*y, x*x))) (the square root is a tail jump at 0x00113868).
   `context` (KHApp.context) is not read. Ghidra listed float_sqrt's body here. Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
float AppContext::vectorLength3(float x, float y, float z)
{
  float sum = (x * x);

  sum = ((y * y) + sum);
  return Math::sqrtf(((z * z) + sum));
}

/* ==== 0x00113CFC  (file offset 0x13CFC)  random_floats =============================================== */
/* GUESS: name. `count` random floats (their bits) in a new array the caller frees: random words
   (aee_GetRand) % 1000 / 1000.0. The % is the signed rt_sdiv's remainder, so a word with its top bit set
   gives a negative value: they lie in (-0.999, 0.999), and the callers take the absolute value where they
   need it. The mallocs are not checked. `context` (the app's) is not read. Verified against the binary
   under emulation (unicorn, callees stubbed): 750 cases, the same. */
float *AppContext::randomFloats(int32 count)
{
  int32 size = count << 2;
  int32 *random;
  float *values;
  int32 i;

                    /* helper[26] void * malloc(uint32 size), helper[42] void aee_GetRand(uint8 *buf, int
                       n), helper[27] void free(void *p)  (AEEHelperFuncs +0x68, +0xa8, +0x6c, via
                       *(base-4)) */
  random = (int32 *)(*g_pHelperFuncs->malloc)(size);
  values = (float *)(*g_pHelperFuncs->malloc)(size);
  (*g_pHelperFuncs->aee_GetRand)((uint8 *)random, size);
  for (i = 0; i < count; i++)
    values[i] = ((float)((int32)(random[i] % 1000)) / FLOAT_1000);   /* % 1000 */
  (*g_pHelperFuncs->free)(random);
  return values;
}

/* ==== 0x0011442C  (file offset 0x1442C)  vector_normalize ============================================ */
/* GUESS: name. Makes the 3-D vector (floats, their bits) one long, in place: each component divided by its
   length (vector_length); a vector of length 0 becomes (0, 0, 0). `context` (the app's) is only passed on
   to vector_length. Verified against the binary under emulation (unicorn, callees stubbed): 327 cases, the
   same. */
void AppContext::vectorNormalize(float *vector)
{
  float length = vectorLength(vector);

  if ((length == 0)) {
    vector[0] = 0;
    vector[1] = 0;
    vector[2] = 0;
    return;
  }
  vector[0] = (vector[0] / length);
  vector[1] = (vector[1] / length);
  vector[2] = (vector[2] / length);
}

/* ==== 0x0011448C  (file offset 0x1448C)  user_parameter_get_text ===================================== */
/* GUESS: names. Reads the user parameter `id` of a scene object (the M3G file's user parameters: JSR-184
   1.1, Object3D.getUserObject; GetUserParameter, slot 12, 0x01035114) as a new string in *text: its length
   is asked first (size 0), then a buffer of length + 1 bytes is allocated (the helper table's malloc) and
   stored in *text before it is filled. Nothing is allocated, and *text is left as it is, when the object
   is 0 or the parameter is empty. Returns the second GetUserParameter's result, the length when it is not
   above 0, or `context` (not otherwise read) when there is no object. Used by the text table
   (text_table_get_text and its wide form) and the menu handler. Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
int32 AppContext::userParameterGetText(ISwerveObject *object, int32 id, char **text)
{
  int32 length;
  char *buffer;

  if (object == (ISwerveObject *)0x0)
    return (int32)this;                 /* the original left its context pointer in r0 */
  length = 0;
  ((ISwerveObject3D *)object)->GetUserParameter(id, 0, (void *)0x0, &length);
  if (length < 1)
    return length;
  buffer = (char *)(*g_pHelperFuncs->malloc)(length + 1);   /* helper[26] (AEEHelperFuncs +0x68) */
  *text = buffer;
  return ((ISwerveObject3D *)object)->GetUserParameter(id, length, buffer, &length);
}

/* ==== 0x00114520  (file offset 0x14520)  user_parameter_get_text_2 =================================== */
/* GUESS: names. Reads the user parameter `id` of a scene object (the M3G file's user parameters: JSR-184
   1.1, Object3D.getUserObject; GetUserParameter, slot 12, 0x01035114) as a new string in *text: its length
   is asked first (size 0), then a buffer of length + 1 bytes is allocated (the helper table's malloc) and
   stored in *text before it is filled. Nothing is allocated, and *text is left as it is, when the object
   is 0 or the parameter is empty. Returns the second GetUserParameter's result, the length when it is not
   above 0, or `context` (not otherwise read) when there is no object. The same code as
   user_parameter_get_text, a second copy in kh.mod; used by most of the game (scripts, level objects,
   characters). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with
   the others of its round, the same. */
int32 AppContext::userParameterGetText2(ISwerveObject *object, int32 id, char **text)
{
  int32 length;
  char *buffer;

  if (object == (ISwerveObject *)0x0)
    return (int32)this;                 /* the original left its context pointer in r0 */
  length = 0;
  ((ISwerveObject3D *)object)->GetUserParameter(id, 0, (void *)0x0, &length);
  if (length < 1)
    return length;
  buffer = (char *)(*g_pHelperFuncs->malloc)(length + 1);   /* helper[26] (AEEHelperFuncs +0x68) */
  *text = buffer;
  return ((ISwerveObject3D *)object)->GetUserParameter(id, length, buffer, &length);
}

/* ==== 0x001145B4  (file offset 0x145B4)  user_parameter_get_float ==================================== */
/* GUESS: name. Reads the node's user parameter `id` as a float: its text (user_parameter_get_text_2),
   converted by string_to_float, is stored at `value` (its bits) and freed; without the parameter `value`
   is left as it was. Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases
   with the others of its round, the same. */
void AppContext::userParameterGetFloat(ISwerveObject *node, int32 id, float *value)
{
  char *text = (char *)0x0;

  userParameterGetText2(node, id, &text);
  if (text != (char *)0x0) {
    *value = app->context->stringToFloat(text);
    (*g_pHelperFuncs->free)(text);
  }
}

/* ==== 0x00114610  (file offset 0x14610)  user_parameter_get_int ====================================== */
/* GUESS: name. Reads the node's user parameter `id` as an integer: user_parameter_get_float into a float
   that starts at 0, then float_to_int, stored at `value` (0 without the parameter). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same.
   */
void AppContext::userParameterGetInt(ISwerveObject *node, int32 id, int32 *value)
{
  float number = 0;

  userParameterGetFloat(node, id, &number);
  *value = (int32)number;
}

/* ==== 0x001147EC  (file offset 0x147EC)  node_get_world_position ===================================== */
/* GUESS: names. Where a scene node is in the game's root scene: the point (0, 0, 0, 1) (DATA_AT_00127EC4)
   is carried through the node's transform to the root (JSR-184 1.1, Node.getTransformTo, into the
   context's Transform; swvNode_GetTransformTo 0x010349b8) by that Transform (Transform.transform,
   TransformVector 0x0103be9c, 4 floats), and its x, y and z are stored in `position`. Without a node or a
   context Transform, `position` gets (0, 0, 0). GetTransformTo's result is not read. r0 is left as a stack
   address; Ghidra declared it void. Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases, the same. */
void AppContext::nodeGetWorldPosition(float *position, ISwerveObject *node)
{
  float point[4];
  uint32 found;   /* GetTransformTo's result (sp+8), not read */
  int32 i;

  for (i = 0; i < 4; i++)
    point[i] = DATA_AT_00127EC4[i];
  if (node != (ISwerveObject *)0x0 && transform != (ISwerveObject *)0x0) {
    ((ISwerveNode *)node)->GetTransformTo(((Game *)app->pGame)->root, transform, &found);
    ((ISwerveTransform *)transform)->TransformVector(4, point);
  }
  for (i = 0; i < 3; i++)
    position[i] = point[i];
}

/* ==== 0x00119B0C  (file offset 0x19B0C)  node_has_tag ================================================ */
/* GUESS: name. Whether the node is tagged `tag`: its user parameter 0x018B5704 lists tags one per line
   ("\r\n", string_split, called once to count them and once to fill them in), each compared with `tag`
   (strcmp); the text, every part and the list are freed. 1 when one matches, else 0 (also with no such
   parameter). The level's classes ("MotionEntity", "CombatRegion", "DeadEnd", "clockwise", the enemy
   kinds, ...) are such tags. Verified against the binary under emulation (unicorn, callees stubbed): 3,000
   cases with the others of its round, the same. */
int32 AppContext::nodeHasTag(ISwerveObject *node, const char *tag)
{
  char *text = (char *)0x0;
  int32 found = 0;
  int32 count;
  char **parts;
  int32 i;

  userParameterGetText2(node, 0x018B5704, &text);
  if (text != (char *)0x0) {
    count = stringSplit(text, (char *)STRING_CARRIAGE_RETURN_NEWLINE_00127F08, (char **)0x0, 0);
    parts = (char **)operator new[]((uint32)count << 2);
    stringSplit(text, (char *)STRING_CARRIAGE_RETURN_NEWLINE_00127F08, parts, count);
    for (i = 0; i < count; i++)
      if ((*g_pHelperFuncs->strcmp)(parts[i], tag) == 0) {
        found = 1;
        break;
      }
    (*g_pHelperFuncs->free)(text);
    for (i = 0; i < count; i++)
      operator delete[](parts[i]);
    operator delete[](parts);
  }
  return found;
}

/* ==== 0x0011AE04  (file offset 0x1AE04)  app_context_add_object ====================================== */
/* GUESS: names. Adds the model `name` to `group` (the counterpart of app_context_remove_object): the World
   (KHApp.pObj6c) is searched for the user id of "<name>Transform" (string_hash; JSR-184 1.1,
   Object3D.find); when it is there and `duplicate` is set, that object is copied (JSR-184 1.1,
   Object3D.duplicate), otherwise "<name>.m3g" is loaded (m3g_load_last_object) and the found object, if
   any, released. The copy or the load, when there is one, is added to `group` as a node (QueryInterface
   SWV_NODE; JSR-184 1.1, Group.addChild), and its Group interface (QueryInterface SWV_GROUP) is what is
   returned, holding its reference; the object itself is released. With `addAnimations` the returned
   group's animations are added to the app's (thunk_animations_add_from_scene). Last, the app's
   lastFrameTime and frameTime are set to aee_GetUpTimeMS(), so the time spent here does not count as a
   frame's. Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the
   others of its round, the same. */
ISwerveObject *AppContext::addObject(const char *name, ISwerveObject *group, int32 addAnimations, int32 duplicate)
{
  ISwerveObject *result = (ISwerveObject *)0x0;
  ISwerveObject *node = (ISwerveObject *)0x0;
  ISwerveObject *object = (ISwerveObject *)0x0;
  ISwerveObject *found = (ISwerveObject *)0x0;
  ISwerveObject *world;
  char *path;
  uint32 userId;
  uint32 now;

  path = (char *)(*g_pHelperFuncs->malloc)((*g_pHelperFuncs->strlen)(name) + 10);
  (*g_pHelperFuncs->strcpy)(path, name);
  (*g_pHelperFuncs->strcat)(path, STRING_TRANSFORM);
  userId = app->context->stringHash(path);
  (*g_pHelperFuncs->free)(path);
  world = app->pObj6c;
  if (world != (ISwerveObject *)0x0)
    ((ISwerveObject3D *)world)->Find((int32)userId, &found);
  if (found == (ISwerveObject *)0x0 || duplicate == 0) {
    path = (char *)(*g_pHelperFuncs->malloc)((*g_pHelperFuncs->strlen)(name) + 5);
    (*g_pHelperFuncs->strcpy)(path, name);
    (*g_pHelperFuncs->strcat)(path, STRING_DOT_M3G_00127F00);
    object = m3gLoadLastObject(path);
    (*g_pHelperFuncs->free)(path);
    if (found != (ISwerveObject *)0x0)
      found->Release();
  }
  else {
    ((ISwerveObject3D *)found)->Duplicate(&object);
    found->Release();
  }
  if (object != (ISwerveObject *)0x0) {
    if (object->QueryInterface(SWV_NODE, (void **)&node) == 0) {
      ((ISwerveGroup *)group)->AddChild(node);
      node->Release();
    }
    object->QueryInterface(SWV_GROUP, (void **)&result);
    object->Release();
  }
  if (addAnimations != 0)
    app->animations->addFromScene(result);
  now = (*g_pHelperFuncs->aee_GetUpTimeMS)();
  app->frameTime = now;
  app->lastFrameTime = now;
  return result;
}

/* ==== 0x0011B518  (file offset 0x1B518)  m3g_load_last_object ======================================== */
/* GUESS: names. Loads the M3G file `name` with a new Swerve Loader (ISwerve::CreateObject, SWV_LOADER 14;
   JSR-184 1.1, Loader.load; swvLoader_Load 0x01039aac) and returns its last root object (GetObjectCount,
   GetObject 0x010399c4): each object fetched releases the one before, so only the last stays held. The
   walk stops at the first GetObject that fails, and the Loader is released. Returns 0 when the Loader
   cannot be created, the file does not load or it holds no objects. The count's word on the stack is where
   `name` (r1) was pushed at entry, so a GetObjectCount that fails before writing it leaves the count as
   that pointer. Used for "language.m3g" (the text table's source), "intro.m3g" scenes and the scenes the
   script loads. r1 is left as the count; callers read r0 only. Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
ISwerveObject *AppContext::m3gLoadLastObject(const char *name)
{
  ISwerveObject *loader;
  ISwerveObject *object = (ISwerveObject *)0x0;
  int32 count = (int32)name;   /* [sp]: r1 pushed at entry, until GetObjectCount writes it */
  int32 result;
  int32 i;

  if (app->pSwerve->CreateObject(SWV_LOADER, (void **)&loader) != 0)
    return object;
  result = ((ISwerveLoader *)loader)->Load((void *)name);
  if (result == 0) {
    ((ISwerveLoader *)loader)->GetObjectCount(&count);
    for (i = 0; i < count && result == 0; i++) {
      if (object != (ISwerveObject *)0x0) {
        object->Release();
        object = (ISwerveObject *)0x0;
      }
      result = ((ISwerveLoader *)loader)->GetObject(i, &object);
    }
  }
  loader->Release();
  return object;
}

/* ==== 0x0011BA0C  (file offset 0x1BA0C)  m3g_load_world ============================================== */
/* GUESS: names. Loads the M3G file `name` with a new Swerve Loader (ISwerve::CreateObject, SWV_LOADER 14;
   JSR-184 1.1, Loader.load) and returns its World: each root object (GetObjectCount, GetObject) is asked
   for the World interface (QueryInterface, SWV_WORLD 31) into the result and released again. The walk goes
   on only while those calls succeed, so it ends at the first object that is not a World (its
   QueryInterface gives 3), and a later World replaces an earlier one without releasing it. The Loader is
   released. Returns 0 when nothing is found. Used for "base.m3g" (KHApp +0x6c, game creation) and the
   intro scenes. Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with
   the others of its round, the same. */
ISwerveObject *AppContext::m3gLoadWorld(const char *name)
{
  ISwerveObject *loader = (ISwerveObject *)0x0;
  ISwerveObject *world = (ISwerveObject *)0x0;
  ISwerveObject *object;
  int32 count;
  int32 result;
  int32 i;

  if (app->pSwerve->CreateObject(SWV_LOADER, (void **)&loader) != 0)
    return world;
  result = ((ISwerveLoader *)loader)->Load((void *)name);
  if (result == 0) {
    ((ISwerveLoader *)loader)->GetObjectCount(&count);
    for (i = 0; i < count && result == 0; i++) {
      result = ((ISwerveLoader *)loader)->GetObject(i, &object);
      if (result == 0) {
        result = object->QueryInterface(SWV_WORLD, (void **)&world);
        object->Release();
      }
    }
  }
  loader->Release();
  return world;
}

/* ==== 0x0011CB34  (file offset 0x1CB34)  wrap_angle ================================================== */
/* GUESS: name. Wraps an angle in degrees (a float, its bits) into -180..180: subtracts 360 while it is
   above 180, adds 360 while it is below -180. The work is done in doubles: float_to_double widens the
   float, double_subtract / double_add subtract / add 360.0, double_to_float narrows back;
   double_compare_greater and double_compare_less compare with 180.0 and -180.0 and leave the result in the
   flags (`bhi` at 0x0011cb70, `bcc` at 0x0011cba4), written after the commas. The first argument,
   app->context, is never read. Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases, the same. */
void AppContext::wrapAngle(float *angle)
{
  double value;   /* the angle as a double, r0:r1 */

  while (value = (double)(*angle),
         (DOUBLE_180 < value)) {
    value = (double)(*angle);
    value = (value - DOUBLE_360);
    *angle = (float)value;
  }
  while (value = (double)(*angle),
         (value < DOUBLE_MINUS_180)) {
    value = (double)(*angle);
    value = (value + DOUBLE_360);
    *angle = (float)value;
  }
}

/* ==== 0x0011CFDC  (file offset 0x1CFDC)  app_context_play_music ====================================== */
/* GUESS: names. Plays the music file `fileName` in the app context's second sound set (sounds[1]): the old
   set is destroyed, a one-file set created from memory (sound_set_create; the name is a one-entry list on
   the stack) at the music volume (Progress musicVolume), made to loop when `loop` is set (sound_set_loop)
   and started (sound_set_play), whose result is returned. Called by app_context_set_music for the level's
   music and the death music. Verified against the binary under emulation (unicorn, callees stubbed): 3,000
   cases with the others of its round, the same. */
int32 AppContext::playMusic(char *fileName, int32 loop)
{
  char *names[1];

  names[0] = fileName;
  if (sounds[1] != (SoundSet *)0x0)
    delete sounds[1];
  sounds[1] = new SoundSet(names, 1, 1);
  sounds[1]->setVolume(app->progress->musicVolume);
  if (loop != 0)
    sounds[1]->loop(0);
  return sounds[1]->play(0);
}

/* ==== 0x0011D040  (file offset 0x1D040)  app_context_run_object_script =============================== */
/* GUESS: name. Runs a script kept in a level object's user parameter: the object named `objectName`
   (game_find_object; 0x21BF9442 for most callers) gives the text of its parameter `parameter`
   (user_parameter_get_text_2; for 0x21BF9442 the game's messages, e.g. 0x3C5A569E / 0x1FEB4DB8 on suspend
   and resume, or a level-up text), which is parsed (script_parse_lines) and run (script_run); the
   commands, their list and the text are freed. Nothing without the object or the parameter. Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round,
   the same. */
void AppContext::runObjectScript(uint32 objectName, int32 parameter)
{
  LevelObject *object;
  char *text;
  ScriptCommand **commands;
  int32 count;
  int32 i;

  object = ((Game *)app->pGame)->findObject(objectName);
  if (object == (LevelObject *)0x0)
    return;
  text = (char *)0x0;
  app->context->userParameterGetText2(object->node, parameter, &text);
  if (text == (char *)0x0)
    return;
  count = app->context->scriptParseLines(text, &commands, 0);
  scriptRun(count, commands);
  for (i = 0; i < count; i++)
    if (commands[i] != (ScriptCommand *)0x0)
      delete commands[i];
  operator delete[](commands);
  (*g_pHelperFuncs->free)(text);
}

/* ==== 0x0011ED3C  (file offset 0x1ED3C)  text_expand_key_names ======================================= */
/* GUESS: names. Puts the player's keys into a text (`*text`, a heap string, replaced): every "#UP",
   "#DOWN", "#LEFT", "#RIGHT", "#ACTION", "#INV" and "#MAGIC" (found with stristr, so in any case) becomes
   the label of the key bound to that control (Progress.controls[0..6]: "0".."9", "*" or "#" for
   AVK_0..AVK_9, AVK_STAR and AVK_POUND), and "#VER" (code -1, KEY_NAME_CODES) the string resource 8 of no
   file (IShell LoadResString with NULL): BREW then reads the applet's MIF, whose string 8 is the version,
   "1.1.1" (11839.mif). Each match rebuilds the text: the part before it (strncpy, which writes no
   terminator: BREW's MALLOC zeroes the block), the label and the rest, then frees the old text and copies
   the new one into a second allocation of the same size. Used for the help screens
   (screen_stack_handle_event, 0xe / 0xf) and the script's addUIInfo / addUIText. The binary picks the
   label by a binary search over the key codes (0x0011eec4 - 0x0011ef74).
   FIXED (GAME_BUGS.md, "A key with no label shows the previous one"): in the binary another key code
   copied no label, so the previous one (or the uninitialised buffer) was used, and no allocation was
   checked. Here another key code gives an empty label; a failed first allocation leaves the text as it is,
   a failed second one keeps the first block as the text. Differs from the binary since. */
void AppContext::textExpandKeyNames(char **text)
{
  char tags[8][8];                /* sp+0xa4 */
  int32 codes[8];                 /* sp+0x84 */
  char label[32];                 /* sp+0x64 */
  AECHAR wide[32];                /* sp+0x24 */
  char narrow[32];                /* sp+0x04 */
  char *tag;                      /* sp+0xe8 */
  char *found;
  char *expanded;
  uint32 foundLength;
  uint32 prefixLength;
  uint32 tagLength;
  int32 size;                     /* sp+0xe4 */
  int32 i;

  (*g_pHelperFuncs->strcpy)(tags[0], STRING_HASH_UP);
  (*g_pHelperFuncs->strcpy)(tags[1], STRING_HASH_DOWN);
  (*g_pHelperFuncs->strcpy)(tags[2], STRING_HASH_LEFT);
  (*g_pHelperFuncs->strcpy)(tags[3], STRING_HASH_RIGHT);
  (*g_pHelperFuncs->strcpy)(tags[4], STRING_HASH_ACTION);
  (*g_pHelperFuncs->strcpy)(tags[5], STRING_HASH_INV);
  (*g_pHelperFuncs->strcpy)(tags[6], STRING_HASH_MAGIC);
  (*g_pHelperFuncs->strcpy)(tags[7], STRING_HASH_VER);
  memcpy(codes, (void *)KEY_NAME_CODES, 0x20);
  for (i = 0; i < 7; i++)
    codes[i] = app->progress->controls[i];
  for (i = 0; i < 8; i++) {
    tag = tags[i];
    for (found = (*g_pHelperFuncs->stristr)(*text, tag); found != (char *)0x0;
         found = (*g_pHelperFuncs->stristr)(*text, tag)) {
      switch (codes[i]) {
      case AVK_0:
        (*g_pHelperFuncs->strcpy)(label, STRING_0_00127F48);
        break;
      case AVK_1:
        (*g_pHelperFuncs->strcpy)(label, STRING_1_00127F4C);
        break;
      case AVK_2:
        (*g_pHelperFuncs->strcpy)(label, STRING_2_00127F50);
        break;
      case AVK_3:
        (*g_pHelperFuncs->strcpy)(label, STRING_3_00127F54);
        break;
      case AVK_4:
        (*g_pHelperFuncs->strcpy)(label, STRING_4_00127F58);
        break;
      case AVK_5:
        (*g_pHelperFuncs->strcpy)(label, STRING_5_00127F5C);
        break;
      case AVK_6:
        (*g_pHelperFuncs->strcpy)(label, STRING_6_00127F60);
        break;
      case AVK_7:
        (*g_pHelperFuncs->strcpy)(label, STRING_7_00127F64);
        break;
      case AVK_8:
        (*g_pHelperFuncs->strcpy)(label, STRING_8_00127F68);
        break;
      case AVK_9:
        (*g_pHelperFuncs->strcpy)(label, STRING_9_00127F6C);
        break;
      case AVK_STAR:
        (*g_pHelperFuncs->strcpy)(label, STRING_STAR_00127F70);
        break;
      case AVK_POUND:
        (*g_pHelperFuncs->strcpy)(label, STRING_HASH_00127F74);
        break;
      case -1:
        app->a.m_pIShell->LoadResString((const char *)0x0, 8, wide, 0x40);   /* no file: the applet's MIF */
        (*g_pHelperFuncs->wstrtostr)(wide, narrow, 0x20);
        (*g_pHelperFuncs->strcpy)(label, narrow);
        break;
      default:                                    /* a control with no key, or a key with no label */
        label[0] = 0;
        break;
      }
      foundLength = (*g_pHelperFuncs->strlen)(found);
      prefixLength = (*g_pHelperFuncs->strlen)(*text) - foundLength;
      tagLength = (*g_pHelperFuncs->strlen)(tag);
      size = (int32)(prefixLength + foundLength - tagLength + (*g_pHelperFuncs->strlen)(label) + 1);
      expanded = (char *)(*g_pHelperFuncs->malloc)(size);
      if (expanded == (char *)0x0)
        return;
      (*g_pHelperFuncs->strncpy)(expanded, *text, prefixLength);
      (*g_pHelperFuncs->strcat)(expanded, label);
      (*g_pHelperFuncs->strcat)(expanded, found + tagLength);
      (*g_pHelperFuncs->free)(*text);
      *text = (char *)(*g_pHelperFuncs->malloc)(size);
      if (*text == (char *)0x0) {
        *text = expanded;
        return;
      }
      (*g_pHelperFuncs->strcpy)(*text, expanded);
      (*g_pHelperFuncs->free)(expanded);
    }
  }
  return;
}

/* ==== 0x0011F540  (file offset 0x1F540)  camera_set_perspective ====================================== */
/* GUESS: names. Changes the active camera's perspective (of the app's World, KHApp.pObj6c; JSR-184 1.1,
   World.getActiveCamera): its projection is read (Camera.getProjection, 4 parameters) and each of fovy,
   aspect, near and far given as other than -1.0 replaces the one read (float_compare_equal, its result in
   the flags: the binary's strne), then Camera.setPerspective is called with them and the camera is
   released. Nothing without a World or an active camera. The script's setFieldOfView passes only the field
   of view. Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the
   others of its round, the same. */
void AppContext::cameraSetPerspective(float fovy, float aspect, float nearZ, float farZ)
{
  ISwerveObject *world = app->pObj6c;
  ISwerveObject *camera;
  float params[4];
  int32 type;   /* the projection type, not read */

  if (world == (ISwerveObject *)0x0)
    return;
  camera = (ISwerveObject *)0x0;
  ((ISwerveWorld *)world)->GetActiveCamera(&camera);
  if (camera == (ISwerveObject *)0x0)
    return;
  ((ISwerveCamera *)camera)->GetProjection(4, params, &type);
  if (!(fovy == FLOAT_MINUS_1))
    params[0] = fovy;
  if (!(aspect == FLOAT_MINUS_1))
    params[1] = aspect;
  if (!(nearZ == FLOAT_MINUS_1))
    params[2] = nearZ;
  if (!(farZ == FLOAT_MINUS_1))
    params[3] = farZ;
  ((ISwerveCamera *)camera)->SetPerspective(params[0], params[1], params[2], params[3]);
  camera->Release();
}

/* ==== 0x0012031C  (file offset 0x2031C)  app_context_set_music ======================================= */
/* GUESS: names. Switches the music and keeps which one plays in AppContext.music: MUSIC_TRAINING
   "training.mid" in sounds[0] (created once, from memory, at the music volume, looping; the title and the
   training level), MUSIC_LEVEL the level's music ("<level>.mid" from KHApp pBufc4, unless coming from
   MUSIC_TRAINING into the "training" level, which keeps it playing), MUSIC_DEATH "death.mid"; those two
   through app_context_play_music (looping, in sounds[1]). Any other value is only stored. kh_HandleEvent
   replays the current one on resume. Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases, the same. */
void AppContext::setMusic(int32 music)
{
  char *names[1];
  char *fileName;

  if (music == MUSIC_TRAINING) {
    if (sounds[0] == (SoundSet *)0x0) {
      names[0] = (char *)STRING_TRAINING_DOT_MID;
      sounds[0] = new SoundSet(names, 1, 1);
      sounds[0]->setVolume(app->progress->musicVolume);
      sounds[0]->loop(0);
      sounds[0]->play(0);
    }
  }
  else if (music == MUSIC_LEVEL) {
    if (this->music != MUSIC_TRAINING ||
        (*g_pHelperFuncs->strcmp)(app->pBufc4, STRING_TRAINING_00127F8C) != 0) {
      fileName = (char *)operator new[](0x20);
      (*g_pHelperFuncs->sprintf)(fileName, STRING_PERCENT_S_PERCENT_S, app->pBufc4, STRING_DOT_MID);
      playMusic(fileName, 1);
      operator delete[](fileName);
    }
  }
  else if (music == MUSIC_DEATH)
    playMusic((char *)STRING_DEATH_DOT_MID, 1);
  this->music = music;
}

/* ==== 0x00120450  (file offset 0x20450)  app_context_stop_music ====================================== */
/* GUESS: names. Stops the music: no music (MUSIC_NONE) and each of the app context's two music sets
   stopped (sound_set_stop), destroyed (sound_set_destroy) and cleared. EVT_APP_SUSPEND (kh_HandleEvent)
   keeps `music` across it, so that EVT_APP_RESUME starts the same music again (app_context_set_music).
   Also called by the menus (screen_stack_handle_event), when a screen closes (screen_stack_close_top) and on a state
   change (app_load_level). Verified against the binary under emulation (unicorn, callees stubbed): 377
   cases, the same. */
void AppContext::stopMusic()
{
  music = MUSIC_NONE;
  if (sounds[0] != (SoundSet *)0x0) {
    sounds[0]->stop();
    if (sounds[0] != (SoundSet *)0x0)
      delete sounds[0];
    sounds[0] = (SoundSet *)0x0;
  }
  if (sounds[1] != (SoundSet *)0x0) {
    sounds[1]->stop();
    if (sounds[1] != (SoundSet *)0x0)
      delete sounds[1];
    sounds[1] = (SoundSet *)0x0;
  }
}

/* ==== 0x001204F0  (file offset 0x204F0)  string_replace ============================================== */
/* GUESS: name. Replaces the heap string in *slot by a copy of `text` (the old one freed first) and returns
   the copy (r0 is strcpy's result). The terminator is written again after the strcpy, as the binary does.
   `context` (the app's, at every call) is not read.
   FIXED (GAME_BUGS.md, "The string setter does not check its allocation"): the binary copied into the
   block without testing it. Here a failed allocation leaves *slot 0 and returns 0. Differs from the binary
   since (only when out of memory). */
char *AppContext::stringReplace(const char *text, char **slot)
{
  uint32 length;

                    /* helper[27] void free(void *p), helper[5] uint32 strlen(const char *s), helper[26]
                       void * malloc(uint32 size), helper[2] char * strcpy(char *dst, const char *src)
                       (AEEHelperFuncs +0x6c, +0x14, +0x68, +0x8, via *(base-4)) */
  if (*slot != (char *)0x0) {
    (*g_pHelperFuncs->free)(*slot);
    *slot = (char *)0x0;
  }
  length = (*g_pHelperFuncs->strlen)(text);
  *slot = (char *)(*g_pHelperFuncs->malloc)(length + 1);
  if (*slot == (char *)0x0)
    return *slot;
  (*g_pHelperFuncs->strcpy)(*slot, text);
  (*slot)[length] = 0;
  return *slot;
}

/* ==== 0x00121584  (file offset 0x21584)  app_context_remove_object =================================== */
/* GUESS: names. Takes an object out of its group: with `dropAnimations` set the app's animation
   controllers are released first (animations_release_controllers); the object's node (QueryInterface
   SWV_NODE) is removed from `group` (slot +0xb8, JSR-184 1.1, Group.removeChild) and released, and the
   object itself released; then, with `dropAnimations`, the animations whose controllers left the World are
   freed (animations_drop_missing). Last, the app's lastFrameTime and frameTime are set to
   aee_GetUpTimeMS(), so the time spent here does not count as a frame's. Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
void AppContext::removeObject(ISwerveObject *object, ISwerveObject *group, int32 dropAnimations)
{
  ISwerveObject *node = (ISwerveObject *)0x0;
  uint32 now;

  if (dropAnimations != 0 && app->animations != (Animations *)0x0)
    app->animations->releaseControllers();
  if (object != (ISwerveObject *)0x0) {
    if (object->QueryInterface(SWV_NODE, (void **)&node) == 0) {
      ((ISwerveGroup *)group)->RemoveChild(node);
      node->Release();
    }
    object->Release();
  }
  if (dropAnimations != 0 && app->animations != (Animations *)0x0)
    app->animations->dropMissing();
  now = (*g_pHelperFuncs->aee_GetUpTimeMS)();
  app->frameTime = now;
  app->lastFrameTime = now;
}

