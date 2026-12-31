/* ext_object.cpp - ExtObject */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x010041EC  (file offset 0x041EC)  swvExt_AddRef =============================================== */
/* GUESS: name. AddRef, slot 0 of both extension classes' vtables (Ext100, Ext101: SwvExtObject):
   adds one to the reference count and returns the new count, as BREW's AddRef does. Evidence
   (0x010041ec - 0x010041fc): `ldr r0, [r0, #4]` / `add r0, r0, #1` / `str r0, [r1, #4]` / `bx lr`,
   r0 left holding the count (Ghidra had typed it void). Not called directly: swv_Create_Ext100
   (0x0102d8ac, the SWVARC archive) and swv_Create_Ext101 (0x0102d990, an archive entry stream) store
   it in their vtables. The engine's other
   objects use swvObj_AddRef (0x01011f8c) instead. */
uint32 ExtObject::addRef(ExtObject *object)
{
  return ++object->m_nRefs;
}

/* ==== 0x01004200  (file offset 0x04200)  swvExt_Release ============================================== */
/* GUESS: name. Release, slot 1 of both extension classes' vtables (Ext100, Ext101: SwvExtObject):
   takes one from the reference count and, at 0, releases the object's IFile (+0x08), frees its buffer
   (+0x0c), releases the ISwerve object (the reference the constructor took) and frees the object.
   Returns the new count (r5, kept across the frees). Evidence: 0x01004200 - 0x0100424c. */
uint32 ExtObject::release(ExtObject *object)
{
  uint32 refs = --object->m_nRefs;

  if (refs == 0) {
    if (object->pFile != NULL)
      object->pFile->Release();
    if (object->pBuffer != NULL)
      operator delete(object->pBuffer);
    ISwerve_Release(swv_GetSwerveObject());
    operator delete(object);
  }
  return refs;
}

/* ==== 0x01004250  (file offset 0x04250)  swvArchiveEntry_Read ======================================== */
/* GUESS: name. Slot 2 of the archive entry stream's vtable (Ext101Vtbl, SwvExtObject): reads at most count
   bytes into buffer from the entry's region of the archive's IFile: seeks (IFILE_Seek, _SEEK_START) to
   start (field_10) + position (field_18), reads min(count, size (field_14) - position) bytes (unsigned)
   and advances the position by what IFILE_Read returned, which it returns (r0 is left holding it: Ghidra
   had typed the function void and given it a fourth argument from a register leftover). Evidence:
   0x01004250 - 0x010042b8 (`sub r1, r1, r0` / `cmp r1, r2` / `movhi r1, r2`, `mov r1, #0` / `add r2, r1,
   r0`, the Seek slot +0x1c and the Read slot +0xc `blx r3`, `add r1, r1, r0` / `str r1, [r4, #0x18]`). */
int32 ExtObject::read(ExtObject *entry, void *buffer, uint32 count)
{
  IFile *file = entry->pFile;
  uint32 available = entry->field_14 - entry->field_18;
  int32 read;

  if (available > count)
    available = count;
  file->Seek(0, (int32)(entry->field_10 + entry->field_18));
  read = file->Read(buffer, available);
  entry->field_18 += read;
  return read;
}

/* ==== 0x010042BC  (file offset 0x042BC)  swvArchive_EnumInit ========================================= */
/* GUESS: name. Slot 2 of the SWVARC archive's vtable (Ext100Vtbl, SwvExtObject): starts the directory
   listing over, as BREW's EnumInit does for swvArchive_EnumNext (slot 3), by setting its index
   (field_14) back to 0 when an archive is open (pFile set by swvArchive_Open). Evidence (0x010042bc -
   0x010042cc): `ldr r1, [r0, #8]` / `cmp r1, #0` / `movne r1, #0` / `strne r1, [r0, #0x14]` / `bx lr`;
   r0 is left as it came (no result). Not called directly: swv_Create_Ext100 stores it. */
void ExtObject::enumInit(ExtObject *archive)
{
  if (archive->pFile != NULL)
    archive->field_14 = 0;
}

/* ==== 0x010042D0  (file offset 0x042D0)  swvArchive_EnumNext ========================================= */
/* GUESS: name. Slot 3 of the SWVARC archive's vtable (Ext100Vtbl, SwvExtObject): the next directory entry
   of the listing swvArchive_EnumInit starts (index field_14, advanced here): *name gets a strdup of the
   entry's name, *size (when not NULL) its data size; returns 1, or 0 at the end, with no archive open
   (pFile NULL) or when strdup fails (*name is NULL then). The directory (pBuffer): a 32-bit count, then
   entries {entry size, ?, data size (+8), name hash (+0xc), name (+0x10)}, every value little-endian
   (swv_ReadLE32); entry index is reached by adding up the entry sizes. Evidence: 0x010042d0 - 0x01004378
   (`str r0, [r2]` with 0, `ldr r0, [r8, #8]` / `cmp r0, #0`, `cmp r0, r5` / `bls` (unsigned), `add r0, r5,
   #1` / `str r0, [r8, #0x14]`, the `sub r5, r5, #1` / `bne` walk, the strdup slot +0xf4 `blx r1` on entry
   + 0x10, `cmp r6, #0`, `add r0, r4, #8`). */
int32 ExtObject::enumNext(ExtObject *archive, uint32 *size, char **name)
{
  const uint8 *entry = (const uint8 *)archive->pBuffer;
  int32 found = 0;
  uint32 count;
  uint32 index;

  *name = NULL;
  if (archive->pFile != NULL) {
    count = swv::readLE32(entry);
    index = archive->field_14;
    if (count > index) {
      archive->field_14 = index + 1;
      entry += 4;
      for (; index != 0; index--)
        entry += swv::readLE32(entry);
      *name = (*g_pHelperFuncs->strdup)((const char *)entry + 0x10);
      if (*name != NULL) {
        if (size != NULL)
          *size = swv::readLE32(entry + 8);
        found = 1;
      }
    }
  }
  return found;
}

/* ==== 0x01004380  (file offset 0x04380)  swvArchive_Open ============================================= */
/* GUESS: name. Slot 4 of the SWVARC archive's vtable (Ext100Vtbl, SwvExtObject): opens the archive file
   (path, IFileMgr OpenFile, read-only) and checks it: the 12-byte magic AB 53 57 56 41 52 43 BB 0D 0A 1A
   0A ("\xabSWVARC\xbb\r\n\x1a\n", PNG-like; at 0x0103faac), byte 0x0c 0, the header and directory size
   (0x0d), the file size (0x11, against IFile GetInfo) and the adler32 (0x1d, of the header and directory
   with that field zeroed, read 0x400 bytes at a time; zlib's adler32, thunk_adler32); then reads the
   directory (from 0x21) into pBuffer and keeps pFile and the data's start (field_10, the header and
   directory size). Returns 0, 0xd with an archive already open, 2 with no memory, IShell CreateInstance's
   or IFileMgr GetLastError's error, IFile Seek's (the archive is then kept but its file released, as the
   binary does) or 0x1000b (GUESS: bad archive). The first read's checks all run, whatever failed before.
   When OpenFile fails and GetLastError returns 0, the binary would go on with r6 / r7 as its caller left
   them (read and headerSize, not set on that path; Ghidra's unaff_r6 / unaff_r7). No file of the game's
   data has the magic: kh.mod never creates class 100. Evidence: 0x01004380 - 0x01004620 (`movne r0, #0xd`,
   the CreateInstance slot +8 `blx` with sp + 0x50, OpenFile +8 with 1, GetLastError +0x24, `bl
   0x01039598` 0x400, Read +0xc, `cmp r0, #0x26` / `ldrlo r4`, the memcmp slot +0xdc, `bl 0x01038624`
   +0xd / +0x11 / +0x1d, GetInfo +0x18 with sp (dwSize sp + 8), `bl 0x01039df0`; Ghidra had dropped
   thunk_adler32's length: `cmp r7, r6` / `movhs r2, r6` / `movlo r2, r7` / `mov r0, #1` / `bl
   0x01039594`, and in the loop `sub r0, r7, r6` / `cmp r0, r8` / `movhi r0, r8` / `mov r2, r0`; and the
   free slot +0x6c's argument, `movne r0, sb`; the Release +4, `sub r8, r7, #0x21`, Seek +0x1c with 0,
   0x21, `stm r0, {r5, r6, r7}` at +8, `bl 0x010398d0`). */
int32 ExtObject::open(ExtObject *archive, const char *path)
{
  int32 result = 0xd;
  IShell *shell;
  IFileMgr *fileMgr;
  IFile *file;
  uint8 *buffer = NULL;
  void *directory;
  uint32 read;
  uint32 headerSize;
  uint32 got;
  uint32 adler;
  uint32 expected;
  FileInfo info;

  if (archive->pFile == NULL) {
    shell = ((AEEApplet *)helper_GetAppInstance())->m_pIShell;
    result = shell->CreateInstance(AEECLSID_FILEMGR_VALUE, (void * *) & fileMgr);
    if (result == 0) {
      file = fileMgr->OpenFile(path, 1);
      if (file == NULL)
        result = fileMgr->GetLastError();
      else {
        buffer = (uint8 *)operator new(0x400);
        read = (uint32)file->Read(buffer, 0x400);
        if (read < 0x26)
          result = 0x0001000b;
        if ((*g_pHelperFuncs->memcmp)(buffer,(const void *)SWVARC_SIGNATURE,0xc) != 0)
          result = 0x0001000b;
        if (buffer[0xc] != 0)
          result = 0x0001000b;
        headerSize = swv::readLE32(buffer + 0xd);
        file->GetInfo(&info);
        if (swv::readLE32(buffer + 0x11) != info.dwSize)
          result = 0x0001000b;
        expected = swv::readLE32(buffer + 0x1d);
        memset(buffer + 0x1d, 0, 4);
      }
      if (result == 0) {
        adler = adler32(1, buffer, headerSize < read ? headerSize : read);
        while (read < headerSize && result == 0) {
          got = (uint32)file->Read(buffer, 0x400);
          if (got == 0)
            result = 0x0001000b;
          else {
            adler = adler32(adler, buffer, headerSize - read > got ? got : headerSize - read);
            read += got;
          }
        }
        if (read >= headerSize && adler != expected)
          result = 0x0001000b;
      }
      fileMgr->Release();
      if (buffer != NULL)
        (*g_pHelperFuncs->free)(buffer);
      if (result == 0) {
        directory = operator new(headerSize - 0x21);
        if (directory == NULL)
          result = 2;
        else {
          result = file->Seek(0, 0x21);
          if ((uint32)file->Read(directory, headerSize - 0x21) == headerSize - 0x21) {
            archive->pFile = file;
            archive->pBuffer = directory;
            archive->field_10 = headerSize;
          }
          else {
            operator delete(directory);
            result = 0x0001000b;
          }
        }
      }
      if (result != 0 && file != NULL)
        file->Release();
    }
  }
  return result;
}

/* ==== 0x01004638  (file offset 0x04638)  swvArchive_OpenEntry ======================================== */
/* GUESS: name. Slot 5 of the SWVARC archive's vtable (Ext100Vtbl, SwvExtObject): opens the entry named
   name as an archive entry stream (class 101, swv_Create_Ext101) in *ppEntry, its size in *size (when not
   NULL). The name is copied (helper strdup) and lowercased (helper strlower, on the copy: Ghidra had
   dropped that argument) and hashed from its last character to its first, h = h * 0x19660d + c +
   0x3c6ef35f (the multiplier and increment of the quick LCG in Numerical Recipes in C, 2nd ed., ch. 7.1),
   the copy freed; the entry with that hash (+0xc) is found by walking the directory (pBuffer: a count,
   then entries of their own size +0), adding up the data sizes (+8) for its offset from field_10. The
   stream shares the archive's IFile (AddRef) and gets its start (field_10) and size (field_14). Returns 0,
   0xd with no archive open, 2 when the copy fails, swv_Create_Ext101's error, or 0x101 when no entry
   matches. Evidence: 0x01004638 - 0x01004794 (`str r0, [r3]` with 0, `moveq r0, #0xd`, the strdup slot
   +0xf4 and the strlower slot +0x114 `blx` with r0 the copy, `movs r8, r0` / `moveq r0, #2`, the strlen
   +0x14, `mulgt` / `ldrbgt lr, [r2, #-1]!` / `addgt`, the free +0x6c, `cmp r0, r6` / `bne`, `bl
   0x0102d990`, the AddRef slot +0 `blx`, `str` +8 / +0x10 / +0x14, `strne r0, [r10]`, `ldr r0,
   [0x10047ac]` 0x101). */
int32 ExtObject::openEntry(ExtObject *archive, const char *name, uint32 *size, ExtObject **ppEntry)
{
  int32 result = 0xd;
  int32 found = 0;
  const uint8 *entry;
  uint32 count;
  uint32 offset;
  uint32 hash = 0;
  uint32 entrySize;
  int32 length;
  char *lower;
  ExtObject *stream;

  *ppEntry = NULL;
  if (archive->pFile != NULL) {
    entry = (const uint8 *)archive->pBuffer;
    count = swv::readLE32(entry);
    entry += 4;
    offset = archive->field_10;
    lower = (*g_pHelperFuncs->strlower)((*g_pHelperFuncs->strdup)(name));
    if (lower == NULL)
      result = 2;
    else {
      for (length = (int32)(*g_pHelperFuncs->strlen)(lower); length > 0; length--)
        hash = 0x0019660d * hash + (uint8)lower[length - 1] + 0x3c6ef35f;
      (*g_pHelperFuncs->free)(lower);
      result = 257;
      for (; count != 0 && !found; count--) {
        if (swv::readLE32(entry + 0xc) == hash) {
          found = 1;
          result = swv_Create_Ext101((void **)ppEntry);
          if (result == 0) {
            stream = *ppEntry;
            archive->pFile->AddRef();
            stream->pFile = archive->pFile;
            stream->field_10 = offset;
            entrySize = swv::readLE32(entry + 8);
            stream->field_14 = entrySize;
            if (size != NULL)
              *size = entrySize;
          }
        }
        else {
          offset += swv::readLE32(entry + 8);
          entry += swv::readLE32(entry);
        }
      }
    }
  }
  return result;
}

}   /* namespace swv */
