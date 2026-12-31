/* script_sequence.cpp - ScriptSequence */
#include "kh_mod.hpp"

/* ==== 0x0010B080  (file offset 0x0B080)  script_sequence_create ====================================== */
/* GUESS: names. A timed script (0x14 bytes, allocated when `sequence` is 0; returns 0 when out of memory)
   from `text`: lines "<time>:<command>" (times in ms, string_to_float); the last line only gives the time
   the sequence ends. script_sequence_update runs the commands as their times come. Made by
   game_start_sequence for the game (up to five at a time, game +0x218). Verified against the binary under
   emulation (unicorn, callees stubbed): 3,244 cases, the same. */
ScriptSequence::ScriptSequence(char *text)   /* 0x14 bytes */
{
  KHApp *app;
  char **lines;
  char **parts;
  int32 i;

  commands = (ScriptCommand **)0x0;
  times = 0;
  elapsed = 0;
  next = 0;
                    /* helper[48] void * GetAppInstance(void)  (AEEHelperFuncs +0xc0, via *(base-4)) */
  app = (KHApp *)(*g_pHelperFuncs->GetAppInstance)();
  count = app->context->stringSplit(text, (char *)STRING_CARRIAGE_RETURN_NEWLINE_00127780, (char **)0x0, 0) - 1;
  lines = (char **)operator new[](count * 4 + 4);
  app->context->stringSplit(text, (char *)STRING_CARRIAGE_RETURN_NEWLINE_00127780, lines, count + 1);
  times = (int32 *)operator new[](count * 4 + 4);
  commands = (ScriptCommand * *)operator new[](count << 2);
  for (i = 0; i < count + 1; i++) {
    parts = (char **)operator new[](8);
    app->context->stringSplit(lines[i], (char *)DATA_AT_00127784, parts, 2);   /* ":" */
    times[i] = (int32)(app->context->stringToFloat(parts[0]));
    if (count != i) {
      commands[i] = new ScriptCommand();
      commands[i]->parse(0, parts[1]);
    }
    operator delete[](parts[0]);
    operator delete[](parts[1]);
    operator delete[](parts);
  }
  for (i = 0; i < count + 1; i++)
    operator delete[](lines[i]);
  operator delete[](lines);
}

/* ==== 0x0010C6B4  (file offset 0x0C6B4)  script_sequence_destroy ===================================== */
/* GUESS: names. A timed script's destructor: destroys its commands and frees its arrays, and the sequence
   itself when `freeIt` is set (the binary's tail jump to helper_free at 0x0010c718). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
ScriptSequence::~ScriptSequence()
{
  int32 i;

  if (commands != (ScriptCommand **)0x0) {
    for (i = 0; i < count; i++)
      if (commands[i] != (ScriptCommand *)0x0)
        delete commands[i];
    operator delete[](commands);
  }
  if (times != 0)
    operator delete[](times);
}

/* ==== 0x0012289C  (file offset 0x2289C)  script_sequence_update ====================================== */
/* GUESS: names. Advances a timed script by `elapsed` ms: runs (script_command_run) each command whose time
   has come, in order; an If / IfVar (0x10, 0x50) that fails skips the commands up to the next Else or
   EndIf (0x11, 0x12; not nested), and an Else reached after a true branch skips to the next one too; type
   8 ends the sequence. Returns 1 when the sequence has ended (its last time reached, or type 8), else 0.
   `now` is not read. Written from its disassembly (0x0012289c - 0x00122948). Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
int32 ScriptSequence::update(int32 now, int32 elapsed)
{
  int32 running = 1;
  int32 type;
  int32 result;

  while (times[next] <= this->elapsed) {
    if (next == count)
      return 1;
    if (running != 0) {
      result = commands[next]->run();
      type = commands[next]->type;
      if (type == 0x10 || type == 0x50)
        running = result;
      else if (type == 0x11)
        running = 0;
      else if (type == 8)
        return 1;
    }
    else {
      type = commands[next]->type;
      if (type == 0x11 || type == 0x12)
        running = 1;
    }
    next++;
  }
  this->elapsed += elapsed;
  return 0;
}

