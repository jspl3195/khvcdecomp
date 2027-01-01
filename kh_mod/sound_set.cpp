/* sound_set.cpp - SoundEntry, SoundSet */
#include "kh_mod.hpp"

/* ==== 0x00108F28  (file offset 0x08F28)  sound_set_play ============================================== */
/* GUESS: names. Starts sound `index` of the set: the entry takes the set's volume, becomes the set's
   current sound, and is played (IMedia Play) and then set to that volume (SetMediaParm MM_PARM_VOLUME, 4;
   the binary's tail jump at 0x00108f98). An index out of range does nothing. Most callers play the app's
   effects (KHApp.effects) while Progress.soundVolume is above 0. Returns r0 as kh.mod leaves it:
   SetMediaParm's result, or, for an index out of range, the set (index below 0) or the count. Verified
   against the binary under emulation (unicorn, callees stubbed): 399 cases, the same. */
int32 SoundSet::play(int32 index)
{
  SoundEntry *entry;

  if (index < 0)
    return (int32)this;
  if (count <= index)
    return count;
  entries[index]->volume = volume;
  current = index;
  entries[index]->media->Play();
  entry = entries[index];
  return entry->media->SetMediaParm(4, entry->volume, 0);
}

/* ==== 0x00109780  (file offset 0x09780)  sound_set_load_file ========================================= */
/* GUESS: names. Loads a sound file whole into memory for entry `index` of a set (sound_set_create, for a
   set made with its last argument set): a file manager (IShell CreateInstance AEECLSID_FILEMGR), the
   file's size (IFileMgr GetInfo into a 0x4c-byte FileInfo), a block of that size in set->data[index], and
   the file read into it (OpenFile _OFM_READ, IFile Read). Returns the size when all of it was read;
   otherwise the block is freed, data[index] is 0 and it returns -1, and sound_set_create gives the IMedia
   the file name instead of the buffer. A missing file has size 0 in the zeroed FileInfo (BREW's MALLOC)
   and ends at -1 the same way. Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases, the same. */
int32 SoundSet::loadFile(const char *fileName, int32 index)
{
  IShell *shell = app->a.m_pIShell;
  int32 result = -1;
  IFileMgr *fileMgr;   /* [sp]: the caller's r3 until CreateInstance writes it (0x00109790) */
  FileInfo *info;
  uint32 size;
  IFile *file;
  int32 read;

  shell->CreateInstance(AEECLSID_FILEMGR_VALUE, (void **)&fileMgr);
  if (fileMgr == (IFileMgr *)0x0)
    return -1;
  info = (FileInfo *)(*g_pHelperFuncs->malloc)(0x4c);
  if (info != (FileInfo *)0x0) {
    fileMgr->GetInfo(fileName, info);
    size = info->dwSize;
    data[index] = (*g_pHelperFuncs->malloc)(size);
    if (data[index] != (void *)0x0) {
      file = fileMgr->OpenFile(fileName, 1);   /* _OFM_READ */
      if (file != (IFile *)0x0) {
        read = file->Read(data[index], size);
        file->Release();
      }
      if (file != (IFile *)0x0 && (uint32)read == size)
        result = (int32)size;
      else {
        (*g_pHelperFuncs->free)(data[index]);
        data[index] = (void *)0x0;
      }
    }
    (*g_pHelperFuncs->free)(info);
  }
  fileMgr->Release();
  return result;
}

/* ==== 0x0010A03C  (file offset 0x0A03C)  sound_set_set_volume ======================================== */
/* GUESS: names. Sets the set's volume (MM_PARM_VOLUME, 4) for the sounds it starts from now on, and for
   its current sound (the last started) at once: that entry takes it and its IMedia is set to it (the
   binary's tail jump at 0x0010a07c). The menu calls it with Progress.soundVolume or musicVolume. Returns
   r0 as kh.mod leaves it: SetMediaParm's result, or the set when there is no current sound; Ghidra had
   declared it void. Verified against the binary under emulation (unicorn, callees stubbed): 413 cases, the
   same. */
int32 SoundSet::setVolume(int32 volume)
{
  SoundEntry *entry;

  this->volume = volume;
  if (current == -1)
    return (int32)this;
  entry = entries[current];
  entry->volume = volume;
  return entry->media->SetMediaParm(4, volume, 0);
}

/* ==== 0x0010A0D0  (file offset 0x0A0D0)  sound_set_stop ============================================== */
/* GUESS: names. Stops every sound of the set (IMedia Stop), clears their looping flags (so the notify
   callback sound_entry_on_notify does not start them again) and leaves the set with no current sound.
   Returns r0 as kh.mod leaves it: -1, the value stored last (0x0010a118); Ghidra had declared it void.
   Verified against the binary under emulation (unicorn, callees stubbed): 480 cases, the same. */
int32 SoundSet::stop()
{
  int32 i;

  for (i = 0; i < count; i++) {
    entries[i]->looping = 0;
    entries[i]->media->Stop();
  }
  current = -1;
  return -1;
}

/* ==== 0x0010BEC4  (file offset 0x0BEC4)  sound_set_create ============================================ */
/* GUESS: names. A sound set (0x34 bytes, allocated when `set` is 0; returns 0 when out of memory) of
   `count` files named in `names`: each gets an entry (0x0c bytes) whose IMedia is created by class from
   the name's ending (strends): "mp3" AEECLSID_MEDIAMP3, "mid" AEECLSID_MEDIAMIDI, "qcp" AEECLSID_MEDIAPMD
   after the name itself is rewritten to end in "pmd" (its first strlen - 3 characters copied, then "pmd";
   the copy is freed). Any other ending keeps the class of the previous file, and for the first file the
   module's base address (0x00100000, AEEMod_Load), as kh.mod leaves r8. The media data is set
   (MM_PARM_MEDIA_DATA, 1): with `fromMemory` the file is loaded (sound_set_load_file) and played from
   memory (MMD_BUFFER, 1: set->data[i] and the size it returned), else, or when that load returns -1, from
   the file (MMD_FILE_NAME, 0). Each entry starts not looping at volume 50, and so does the set, with no
   sound started (current -1). The first CreateInstance or SetMediaParm that fails stops the loop; the set is
   returned either way.
   FIXED (GAME_BUGS.md, "A sound set is destroyed without checking its sounds"): the binary checked none of
   its allocations, kept an entry whose IMedia could not be created and left the later entries unmade with
   the count unchanged, so sound_set_play, _loop, _stop, _set_volume and _destroy went through address 0.
   Here the set's count becomes the number of entries that have an IMedia (an entry without one is freed),
   so the later sounds are out of range for them, and the allocations are checked. Differs from the binary
   since. */
SoundSet::SoundSet(char **names, int32 count, int32 fromMemory)   /* 0x34 bytes */
{
  AEECLSID cls = (AEECLSID)AEEMod_Load;
  AEEMediaData media;
  int32 result = 0;
  int32 length;
  int32 size;
  char *name;
  int32 i;

  app = (KHApp *)(*g_pHelperFuncs->GetAppInstance)();
  this->count = count;
  current = -1;
  entries = (SoundEntry **)(*g_pHelperFuncs->malloc)((uint32)count << 2);
  if (entries == (SoundEntry **)0x0)
    count = 0;
  if (fromMemory == 0)
    data = (void **)0x0;
  else {
    data = (void **)(*g_pHelperFuncs->malloc)((uint32)count << 2);
    if (data == (void **)0x0)
      fromMemory = 0;
  }
  for (i = 0; i < count && result == 0; i++) {
    entries[i] = (SoundEntry *)(*g_pHelperFuncs->malloc)(0xc);
    if (entries[i] == (SoundEntry *)0x0)
      break;
    if ((*g_pHelperFuncs->strends)(STRING_MP3, names[i]) != 0)
      cls = AEECLSID_MEDIAMP3_VALUE;
    else if ((*g_pHelperFuncs->strends)(STRING_MID, names[i]) != 0)
      cls = AEECLSID_MEDIAMIDI_VALUE;
    else if ((*g_pHelperFuncs->strends)(STRING_QCP, names[i]) != 0) {
      length = (int32)(*g_pHelperFuncs->strlen)(names[i]);
      name = (char *)(*g_pHelperFuncs->malloc)((uint32)(length + 1));
      if (name == (char *)0x0) {
        (*g_pHelperFuncs->free)(entries[i]);
        entries[i] = (SoundEntry *)0x0;
        break;
      }
      (*g_pHelperFuncs->strncpy)(name, names[i], (uint32)(length - 3));
      (*g_pHelperFuncs->strcat)(name, STRING_PMD);
      (*g_pHelperFuncs->strcpy)(names[i], name);
      (*g_pHelperFuncs->free)(name);
      cls = AEECLSID_MEDIAPMD_VALUE;
    }
    result = app->a.m_pIShell->CreateInstance(cls, (void **)&entries[i]->media);
    if (result == 0) {
      size = -1;
      if (fromMemory != 0) {
        size = loadFile(names[i], i);
        media.clsData = 1;
        media.pData = data[i];
        media.dwSize = (uint32)size;
      }
      if (size == -1) {
        media.clsData = 0;
        media.pData = names[i];
        media.dwSize = 0;
      }
      result = entries[i]->media->SetMediaParm(1, (int32)&media, 0);
    }
    entries[i]->looping = 0;
    entries[i]->volume = 50;
    if (entries[i]->media == (IMedia *)0x0) {     /* no IMedia: not an entry of the set */
      (*g_pHelperFuncs->free)(entries[i]);
      entries[i] = (SoundEntry *)0x0;
      break;
    }
  }
  this->count = i;                                /* the entries made */
  volume = 50;
}

/* ==== 0x0010CE08  (file offset 0x0CE08)  sound_set_destroy =========================================== */
/* GUESS: names. The sound set's destructor: for each entry its IMedia is released, its loaded data freed
   (when the set keeps data) and the entry freed and cleared; then the count is 0, the entries and data
   arrays are freed and cleared, the app forgotten, and the set freed when `freeIt` is set (the binary's
   tail jump to helper_free at 0x0010ced8; every other free goes through the helper table).
   FIXED (GAME_BUGS.md, "A sound set is destroyed without checking its sounds"): the binary released an
   entry's media before it tested the entry, and never tested the media (0x0010ce28 - 0x0010ce60). Here
   both are tested first. Differs from the binary since. */
SoundSet::~SoundSet()
{
  int32 i;

  for (i = 0; i < count; i++) {
    if (entries[i] != (SoundEntry *)0x0 && entries[i]->media != (IMedia *)0x0)
      entries[i]->media->Release();
    if (data != (void **)0x0)
      (*g_pHelperFuncs->free)(data[i]);
    if (entries[i] != (SoundEntry *)0x0) {
      (*g_pHelperFuncs->free)(entries[i]);
      entries[i] = (SoundEntry *)0x0;
    }
  }
  count = 0;
  if (entries != (SoundEntry **)0x0) {
    (*g_pHelperFuncs->free)(entries);
    entries = (SoundEntry **)0x0;
  }
  if (data != (void **)0x0) {
    (*g_pHelperFuncs->free)(data);
    data = (void **)0x0;
  }
  app = (KHApp *)0x0;
  return;
}

/* ==== 0x0011BB00  (file offset 0x1BB00)  sound_entry_on_notify ======================================= */
/* GUESS: names. A looping sound's IMedia notify callback (registered by sound_set_loop with the entry as
   its user data): when the media reports its play done (nCmd 4 MM_CMD_PLAY, nStatus 2 MM_STATUS_DONE) and
   the entry is still looping (sound_set_stop clears it), plays it again (IMedia Play) and sets its volume
   (SetMediaParm MM_PARM_VOLUME, 4; the binary's tail jump at 0x0011bb54). This is how the music loops.
   Returns r0 as kh.mod leaves it: the command, or the status, when it is not a finished play, 0 when not
   looping, else SetMediaParm's result; BREW does not read it. Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases, the same. */
int32 SoundEntry::onNotify(SoundEntry *entry, AEEMediaCmdNotify *notify)
{
  if (notify->nCmd != 4)
    return notify->nCmd;
  if (notify->nStatus != 2)
    return notify->nStatus;
  if (entry->looping == 0)
    return 0;
  entry->media->Play();
  return entry->media->SetMediaParm(4, entry->volume, 0);
}

/* ==== 0x0011BB58  (file offset 0x1BB58)  sound_set_loop ============================================== */
/* GUESS: names. Makes sound `index` of the set loop: for 0 <= index < count, sets its entry's looping flag
   and registers sound_entry_on_notify on its IMedia, with the entry as user data (the binary's tail jump
   to RegisterNotify at 0x0011bb94), returning RegisterNotify's result; otherwise returns `set` as r0 holds
   it. The music players (app_context_play_music, app_context_set_music) call it for their one-file sets.
   Ghidra had listed r2, which holds the count, as an input. Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases, the same. */
int32 SoundSet::loop(int32 index)
{
  if (index < 0 || count <= index)
    return (int32)this;
  entries[index]->looping = 1;
  return entries[index]->media->RegisterNotify((PFNMEDIANOTIFY)SoundEntry::onNotify, entries[index]);
}

