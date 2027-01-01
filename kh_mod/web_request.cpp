/* web_request.cpp - WebRequest */
#include "kh_mod.hpp"

/* ==== 0x00105734  (file offset 0x05734)  web_request_parse_reply ===================================== */
/* GUESS: names. Parses the server's reply (request->data), once web_request_read has read it to its end,
   and tells the listener; then the request is cancelled and its buffers freed. `caller` and `request` are
   the same request: the binary reads the data through r1 and, for a download, notifies and cancels with
   r0. A download's reply (state 3) is "<kind>|<id>|<rest>", a leading space skipped. Unless what follows
   the first "|" is "invalidentry", the id is stored (progress_set_user_id, in the player's progress) and
   the kind says what the rest is: "*d" data - notify 9, then download_save_files saves its files and its
   result is the event (value 1); "*t" text - event 2, value 2, with a copy of the rest; anything else,
   event 5. The event is sent with value 2 for event 5, and the copy (or 0) as the last argument. The copy
   of the kind gets no terminator of its own: BREW's MALLOC zeroes the memory. A ranking's reply (any other
   state) is "|"-separated fields, a leading space skipped: "*r", not "invalidentry", an id up to "~"
   (stored by progress_set_user_id), ...; with state 4 (rankex) event 7 with the number of fields from the
   fourth on and those fields; otherwise event 6 with the number after the "~" of the fourth field; a reply
   of another form gives event 5, value 6. Written from its disassembly (0x00105734 - 0x00105c08). Verified
   against the binary under emulation (unicorn, callees stubbed): 6,000 cases, the same. */
void WebRequest::parseReply(WebRequest *request)
{
  char *reply = request->data;
  char *end;
  char *kind;
  char *id;
  char *rest;
  char *copy = (char *)0x0;
  char **fields;
  int32 length;
  int32 event;
  int32 value = 0;
  int32 i;
  int32 count;

  if (request->state == 3) {
    end = (*g_pHelperFuncs->strchrend)(reply, '|');
    if ((*g_pHelperFuncs->strncmp)(reply, STRING_SPACE, 1) == 0)
      reply++;
    length = end - reply;
    kind = (char *)(*g_pHelperFuncs->malloc)(length + 1);
    (*g_pHelperFuncs->strncpy)(kind, reply, length);
    reply = end + 1;
    end = (*g_pHelperFuncs->strchrend)(reply, '|');
    length = end - reply;
    if ((*g_pHelperFuncs->stricmp)(reply, STRING_INVALIDENTRY) == 0)
      event = 5;
    else {
      id = (char *)operator new[](length + 1);
      (*g_pHelperFuncs->strncpy)(id, reply, length);
      request->app->progress->setUserId(id);
      operator delete[](id);
      rest = end + 1;
      if ((*g_pHelperFuncs->strcmp)(kind, STRING_STAR_D) == 0) {
        notify(9, 0, 0, 0);
        event = downloadSaveFiles(request, (const uint8 *)rest);
        value = 1;
      }
      else if ((*g_pHelperFuncs->strcmp)(kind, STRING_STAR_T) == 0) {
        length = (*g_pHelperFuncs->strlen)(rest);
        copy = (char *)(*g_pHelperFuncs->malloc)(length + 1);
        (*g_pHelperFuncs->strncpy)(copy, rest, length);
        event = 2;
        value = 2;
      }
      else
        event = 5;
    }
    (*g_pHelperFuncs->free)(kind);
    cancel(request);
    freeBuffers(request);
    request->retries = 0;
    if (event == 5)
      value = 2;
    notify(event, value, 0, (int32)copy);
    return;
  }
  length = (*g_pHelperFuncs->strlen)(reply);
  count = 0;
  for (i = 0; i < length; i++)
    if (request->data[i] == '|')
      count++;
  if (count > 0)
    count++;
  fields = (char **)(*g_pHelperFuncs->malloc)(count << 2);
  reply = request->data;
  if ((*g_pHelperFuncs->strncmp)(reply, STRING_SPACE, 1) == 0)
    reply++;
  for (i = 0; i < count; i++) {
    end = (*g_pHelperFuncs->strchrend)(reply, '|');
    length = end - reply;
    fields[i] = (char *)(*g_pHelperFuncs->malloc)(length + 1);
    (*g_pHelperFuncs->strncpy)(fields[i], reply, length);
    fields[i][length] = 0;
    reply = end + 1;
  }
  freeBuffers(request);
  if ((*g_pHelperFuncs->stricmp)(fields[0], STRING_STAR_R) != 0 ||
      (*g_pHelperFuncs->stricmp)(fields[1], STRING_INVALIDENTRY) == 0) {
    event = 5;
    value = 6;
    copy = (char *)0x0;
  }
  else {
    end = (*g_pHelperFuncs->strchrend)(fields[2], '~');
    length = end - fields[2];
    id = (char *)operator new[](length + 1);
    (*g_pHelperFuncs->strncpy)(id, fields[2], length);
    request->app->progress->setUserId(id);
    operator delete[](id);
    if (request->state == 4) {
      event = 7;
      value = count - 3;
      copy = (char *)(fields + 3);
    }
    else {
      event = 6;
      value = (*g_pHelperFuncs->atoi)((*g_pHelperFuncs->strchrend)(fields[3],'~') + 1);
      copy = (char *)0x0;
    }
  }
  request->notify(event, value, 0, (int32)copy);
  cancel(request);
  for (i = 0; i < count; i++)
    (*g_pHelperFuncs->free)(fields[i]);
  (*g_pHelperFuncs->free)(fields);                /* the binary's tail call (0x00105c08) */
}

/* ==== 0x00105E44  (file offset 0x05E44)  web_request_read ============================================ */
/* GUESS: names. The response callback (request->callback, set by web_request_download and the two ranking
   requests): reads the response 1 KB at a time (ISource Read) into request->data, allocated from the
   content length on the first read (with a check that the file system has room for it, IFileMgr
   GetFreeSpace) and grown by 1 KB when a read does not fit; asks to be called again when more can be read
   (Readable), reports progress every 20 reads (notify 1: bytes received, content length), and at the end
   of the data terminates it, reports it and hands it to web_request_parse_reply. An HTTP status outside
   200-299 (or no response information), or a read error, sets the 1000 ms retry timer (web_request_retry).
   Out of memory (notify 5, 1) or no room (5, 5) is reported. Written from its disassembly (0x00105e44 -
   0x00106120).
   FIXED (GAME_BUGS.md, "The web response reader leaks its read buffer on failure"): the binary returned
   without freeing its 1 KB buffer on those failures (only the failed grow freed it first); here the buffer
   is freed once on every path, before the listener is told, and its own allocation is checked. Differs
   from the binary since. */
void WebRequest::read(WebRequest *request)
{
  char *buffer;
  WebRespInfo *info;
  ISource *source;
  int32 count;
  int32 space;
  int32 reason = 0;                               /* why it failed (notify 5), 0 when it did not */
  char *grown;

  buffer = (char *)(*g_pHelperFuncs->malloc)(0x400);
  if (buffer == (char *)0x0) {
    request->notify(5, 1, 0, 0);
    return;
  }
  info = request->response->GetInfo();
  if (info == (WebRespInfo *)0x0 || info->nCode < 200 || info->nCode >= 300)
    request->shell->SetTimer(1000, (PFNNOTIFY)WebRequest::retry, request);
  else {
    source = info->pisMessage;
    count = source->Read(buffer, 0x400);
    if (request->started == 0) {
      request->started = 1;
      if (info->lContentLength != -1 && request->received == 0) {
        request->data = (char *)(*g_pHelperFuncs->malloc)(info->lContentLength + 1);
        if (request->data == (char *)0x0)
          reason = 1;
        else {
          request->dataSize = info->lContentLength;
          request->data[info->lContentLength] = 0;
          if (request->fileMgr != (IFileMgr *)0x0 &&
              (space = (int32)request->fileMgr->GetFreeSpace(0)) <
              info->lContentLength + 1 && space >= 0)
            reason = 5;
        }
      }
    }
    if (reason == 0) {
      if (count == -2)                            /* nothing to read yet */
        source->Readable(&request->callback);
      else if (count == -1)                       /* a read error */
        request->shell->SetTimer(1000, (PFNNOTIFY)WebRequest::retry, request);
      else if (count == 0) {                      /* the end of the data */
        request->data[request->received < request->dataSize ? request->received : request->dataSize] = 0;
        request->notify(1, request->received, info->lContentLength, 0);
        request->parseReply(request);
      }
      else {
        if (request->received + count > request->dataSize) {
          grown = (char *)(*g_pHelperFuncs->realloc)(request->data, request->dataSize + 0x400);
          if (grown == (char *)0x0)
            reason = 1;
          else {
            request->data = grown;
            request->dataSize = request->dataSize + 0x400;
          }
        }
        if (reason == 0) {
          if (request->received + count <= request->dataSize) {
            (*g_pHelperFuncs->memmove)(request->data + request->received, buffer, count);
            request->received = request->received + count;
          }
          if (((request->readCount++) % 0x14) == 0)    /* every 20 reads */
            request->notify(1, request->received, info->lContentLength, 0);
          source->Readable(&request->callback);
        }
      }
    }
  }
  (*g_pHelperFuncs->free)(buffer);
  if (reason != 0)
    request->notify(5, reason, 0, 0);
}

/* ==== 0x00106130  (file offset 0x06130)  web_request_download ======================================== */
/* GUESS: names. Starts (position 0) or resumes a download of `fileName`.dat from
   http://swervenet.superscape.com/disney/download.php: with position 0 it builds the base URL
   (?f=<file>.dat&uid=<userId>&aid=KH&t=<time>; userId "" when 0) and starts the counts at 0; then the URL
   is the base URL with &s=<position>, the retry timer is cancelled and the IWeb asked for the response
   (web_request_read reads it). Needs the IFileMgr it creates and the IWeb, else tells the listener (5, 3).
   State 3: downloading.
   FIXED with the retry (GAME_BUGS.md, "The web request's retry never retries"), which calls this again:
   the IFileMgr is created only when the request has none (the binary created another one each call and
   lost the first), and the base URL is rebuilt only when a file name is given (the retry passes none, so a
   retry from position 0 keeps it; the binary would have built it from the old URL). Differs from the
   binary since. */
void WebRequest::download(char *fileName, int32 position, char *userId, int32 time)
{
  char *file;

  state = 3;
  if (fileMgr == (IFileMgr *)0x0)
    shell->CreateInstance(AEECLSID_FILEMGR_VALUE, (void **)&fileMgr);
  if (fileMgr == (IFileMgr *)0x0 || web == (IWeb *)0x0) {
    notify(5, 3, 0, 0);
    return;
  }
  if (position == 0 && fileName != (char *)0x0) {
    if (baseUrl != (char *)0x0)
      operator delete[](baseUrl);
    baseUrl = (char *)0x0;
    baseUrl = (char *)operator new[](0x100);
    file = (char *)operator new[](0x80);
                    /* helper[2] char * strcpy(char *dst, const char *src)  (AEEHelperFuncs +0x8,
                       via *(base-4)) */
    (*g_pHelperFuncs->strcpy)(file, fileName);
                    /* helper[3] char * strcat(char *dst, const char *src)  (AEEHelperFuncs +0xc,
                       via *(base-4)) */
    (*g_pHelperFuncs->strcat)(file, STRING_DOT_DAT);
    if (userId == (char *)0x0)
      userId = (char *)STRING_EMPTY;          /* "" */
                    /* helper[8] int sprintf(char *dst, const char *fmt, ...)  (AEEHelperFuncs
                       +0x20, via *(base-4)) */
    (*g_pHelperFuncs->sprintf)(baseUrl, STRING_PERCENT_S_PERCENT_S_PERCENT_S_00127DC0, STRING_HTTP_COLON_SLASH_SLASH_SWERVENET_DOT, STRING_DISNEY_SLASH_DOWNLOAD_DOT_PHP_QUESTION, file, userId, STRING_KH, time);
    operator delete[](file);
    received = 0;
    readCount = 0;
  }
  if (url != (char *)0x0)
    operator delete[](url);
  url = (char *)0x0;
  url = (char *)operator new[](0x100);
                    /* helper[8] int sprintf(char *dst, const char *fmt, ...)  (AEEHelperFuncs
                       +0x20, via *(base-4)) */
  (*g_pHelperFuncs->sprintf)(url, STRING_PERCENT_S_AND_S_EQUALS_PERCENT, baseUrl, position);
  {
    shell->CancelTimer((PFNNOTIFY)WebRequest::retry, this);
    if (callback.pfnCancel != (PFNNOTIFY)0x0)
      (*callback.pfnCancel)(&callback);
    callback.pfnNotify = (PFNNOTIFY)WebRequest::read;
    callback.pNotifyData = this;
    started = 0;
    web->GetResponse(&response, &callback, url, 0x00010002 + 0x10000, this, 0x00010002, (int32)STRING_X_METHOD_GET, 0);
  }
}

/* ==== 0x00106354  (file offset 0x06354)  web_request_cancel ========================================== */
/* GUESS: name. Stops a web request: its state becomes 1 (idle), its callback is cancelled and its response
   released. The state is set in `request`, the rest in `pending`; every caller passes the same request
   twice. Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void WebRequest::cancel(WebRequest *pending)
{
  state = 1;
  if (pending->callback.pfnCancel != (PFNNOTIFY)0x0)
    (*pending->callback.pfnCancel)(&pending->callback);
  if (pending->response != (IWebResp *)0x0) {
    pending->response->Release();
    pending->response = (IWebResp *)0x0;
  }
}

/* ==== 0x00107E48  (file offset 0x07E48)  web_request_free_buffers ==================================== */
/* GUESS: name. Frees a web request's URL and the data received, and resets the counts of bytes received
   and of the buffer. `caller` is not read; every caller passes the request itself (the reply parser passes
   its own first parameter, the same request). Verified against the binary under emulation (unicorn,
   callees stubbed): 479 cases, the same. */
void WebRequest::freeBuffers(WebRequest *request)
{
  if (request->url != (char *)0x0) {
                    /* helper[27] void free(void *p)  (AEEHelperFuncs +0x6c, via *(base-4)) */
    (*g_pHelperFuncs->free)(request->url);
    request->url = (char *)0x0;
  }
  if (request->data != (char *)0x0) {
                    /* helper[27] void free(void *p)  (AEEHelperFuncs +0x6c, via *(base-4)) */
    (*g_pHelperFuncs->free)(request->data);
    request->data = (char *)0x0;
  }
  request->received = 0;
  request->dataSize = 0;
}

/* ==== 0x0010810C  (file offset 0x0810C)  web_request_post_rank_ex ==================================== */
/* GUESS: names. Sends a ranking to http://swervenet.superscape.com/disney/rankex.php
   (?uid=<userId>&aid=KH&lid=<levelId>&s=<score>&t=<time>&u1=<value>; userId "" when 0, the score a
   string), state 4; the reply is read by web_request_read. Without the IWeb it tells the listener (5, 3).
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void WebRequest::postRankEx(char *userId, char *levelId, char *score, int32 time, int32 value)
{
  state = 4;
  if (url != (char *)0x0) {
                    /* helper[27] void free(void *p)  (AEEHelperFuncs +0x6c, via *(base-4)) */
    (*g_pHelperFuncs->free)(url);
    url = (char *)0x0;
  }
                    /* helper[26] void * malloc(uint32 size)  (AEEHelperFuncs +0x68, via *(base-4))
                        */
  url = (char *)(*g_pHelperFuncs->malloc)(0x100);
  if (userId == (char *)0x0)
    userId = (char *)STRING_EMPTY;            /* "" */
                    /* helper[8] int sprintf(char *dst, const char *fmt, ...)  (AEEHelperFuncs
                       +0x20, via *(base-4)) */
  (*g_pHelperFuncs->sprintf)(url, STRING_PERCENT_S_PERCENT_S_QUESTION_MARK_00127E70, STRING_HTTP_COLON_SLASH_SLASH_SWERVENET_DOT, STRING_DISNEY_SLASH_RANKEX_DOT_PHP, userId, STRING_KH, levelId, score, time, value);
  if (web == (IWeb *)0x0)
    notify(5, 3, 0, 0);
  else {
    shell->CancelTimer((PFNNOTIFY)WebRequest::retry, this);
    if (callback.pfnCancel != (PFNNOTIFY)0x0)
      (*callback.pfnCancel)(&callback);
    callback.pfnNotify = (PFNNOTIFY)WebRequest::read;
    callback.pNotifyData = this;
    started = 0;
    if (response != (IWebResp *)0x0) {
      response->Release();
      response = (IWebResp *)0x0;
    }
    web->GetResponse(&response, &callback, url, 0x00010002 + 0x10000, this, 0x00010002, (int32)STRING_X_METHOD_GET, 0);
  }
}

/* ==== 0x001082E0  (file offset 0x082E0)  web_request_post_rank ======================================= */
/* GUESS: names. Sends a ranking to http://swervenet.superscape.com/disney/rank.php
   (?uid=<userId>&aid=KH&lid=<levelId>&s=<score>&t=<time>&u1=<value>&u2=<text>; userId and text "" when 0),
   with the state `state` (2 from screen_stack_handle_event); the reply is read by web_request_read. Without the IWeb it
   tells the listener (5, 3). Verified against the binary under emulation (unicorn, callees stubbed): 3,000
   cases, the same. */
void WebRequest::postRank(int32 state, char *userId, int32 score, char *levelId, int32 time, int32 value, char *text)
{
  this->state = state;
  if (url != (char *)0x0) {
                    /* helper[27] void free(void *p)  (AEEHelperFuncs +0x6c, via *(base-4)) */
    (*g_pHelperFuncs->free)(url);
    url = (char *)0x0;
  }
                    /* helper[26] void * malloc(uint32 size)  (AEEHelperFuncs +0x68, via *(base-4))
                        */
  url = (char *)(*g_pHelperFuncs->malloc)(0x100);
  if (text == (char *)0x0)
    text = (char *)STRING_EMPTY;              /* "" */
  if (userId == (char *)0x0)
    userId = (char *)STRING_EMPTY;
                    /* helper[8] int sprintf(char *dst, const char *fmt, ...)  (AEEHelperFuncs
                       +0x20, via *(base-4)) */
  (*g_pHelperFuncs->sprintf)(url, STRING_PERCENT_S_PERCENT_S_QUESTION_MARK_00127E30, STRING_HTTP_COLON_SLASH_SLASH_SWERVENET_DOT, STRING_DISNEY_SLASH_RANK_DOT_PHP, userId, STRING_KH, levelId, score, time, value, text);
  if (web == (IWeb *)0x0)
    notify(5, 3, 0, 0);
  else {
    shell->CancelTimer((PFNNOTIFY)WebRequest::retry, this);
    if (callback.pfnCancel != (PFNNOTIFY)0x0)
      (*callback.pfnCancel)(&callback);
    callback.pfnNotify = (PFNNOTIFY)WebRequest::read;
    callback.pNotifyData = this;
    started = 0;
    if (response != (IWebResp *)0x0) {
      response->Release();
      response = (IWebResp *)0x0;
    }
    web->GetResponse(&response, &callback, url, 0x00010002 + 0x10000, this, 0x00010002, (int32)STRING_X_METHOD_GET, 0);
  }
}

/* ==== 0x001091FC  (file offset 0x091FC)  web_request_retry =========================================== */
/* GUESS: name. The retry timer (set by web_request_read when the server does not answer or the read fails,
   1000 ms): sends a download (state 3) again from the bytes already received, at most 3 times, telling the
   listener each time (notify 3), and gives up after that (notify 4); a failed ranking request frees its
   buffers and reports the failure (notify 5, 4).
   FIXED (GAME_BUGS.md, "The web request's retry never retries"): the binary tested the state after
   web_request_cancel had set it to 1 (0x0010920c), so it always took the second branch and one failed read
   ended a download. Here the state is read before the cancel. The resend passes no file name (see
   web_request_download). Differs from the binary since. */
void WebRequest::retry(WebRequest *request)
{
  int32 event;
  int32 value;
  int32 detail;
  int32 state = request->state;                   /* before the cancel sets it to 1 */

  request->cancel(request);
  if (state == 3) {
    if (request->retries < 3) {
      request->retries++;
      request->notify(3, request->retries, 3, 0);
      request->download((char *)0x0, request->received, (char *)0x0, request->app->progress->playTime);
      return;
    }
    request->retries = -1;
    request->freeBuffers(request);
    event = 4;
    value = 0;
    detail = 3;
  }
  else {
    request->freeBuffers(request);
    event = 5;
    value = 4;
    detail = 0;
  }
  request->notify(event, value, detail, 0);
}

/* ==== 0x001093F8  (file offset 0x093F8)  download_write_file ========================================= */
/* GUESS: names. Saves one file of a downloaded bundle (download_save_files): the path is "" (an empty
   prefix; GUESS: a directory left empty) followed by `name`; an existing file is opened (IFileMgr
   OpenFile, _OFM_READWRITE) and emptied (IFile Truncate 0), else it is created (_OFM_CREATE); `size` bytes
   of `data` are written (IFile Write) and the file released. Returns the web event: 2 done, or 5 when the
   file cannot be opened or not all of it was written. `caller` and `request` are the same request
   (web_request_parse_reply); the file manager is the caller's, `request` is not read.
   FIXED (GAME_BUGS.md, "A downloaded file cut short counts as saved", "The download's file writers do not
   check their allocations"): the binary failed only on a write of 0 bytes, so a short write passed and an
   empty file failed, and it did not check the path's allocation. Here the write must be `size` bytes and a
   failed allocation gives event 5. Differs from the binary since. */
int32 WebRequest::downloadWriteFile(WebRequest *request, const char *name, uint32 size, const void *data)
{
  int32 event = 2;
  uint32 prefixLength;
  char *path;
  IFile *file;

  prefixLength = (*g_pHelperFuncs->strlen)(STRING_EMPTY);
  path = (char *)(*g_pHelperFuncs->malloc)(prefixLength + (*g_pHelperFuncs->strlen)(name) + 1);
  if (path == (char *)0x0)
    return 5;
  (*g_pHelperFuncs->strcpy)(path, STRING_EMPTY);
  (*g_pHelperFuncs->strcat)(path, name);
  file = fileMgr->OpenFile(path, 2);   /* _OFM_READWRITE */
  if (file != (IFile *)0x0)
    file->Truncate(0);
  else
    file = fileMgr->OpenFile(path, 4);   /* _OFM_CREATE */
  if (file == (IFile *)0x0)
    event = 5;
  else {
    if (file->Write(data, size) != size)
      event = 5;
    file->Release();
  }
  (*g_pHelperFuncs->free)(path);
  return event;
}

/* ==== 0x00109534  (file offset 0x09534)  web_request_notify ========================================== */
/* GUESS: name. Tells the request's listener (screen_stack_on_web_event) about an event, with its context:
   progress (1, bytes received, content length), a reply (2, 6, 7, 9 by its kind), a failure (5, reason: 1
   out of memory, 3 no IWeb or IFileMgr, 4 the server did not answer, 5 no room or a bad reply). Verified
   against the binary under emulation (unicorn, callees stubbed): 354 cases, the same. */
void WebRequest::notify(int32 event, int32 value, int32 detail, int32 extra)
{
  if (listener != (WebRequestListener)0x0)
    (*listener)(context,event,value,detail,extra);
}

/* ==== 0x0010A12C  (file offset 0x0A12C)  download_save_files ========================================= */
/* GUESS: names. Saves the files of a downloaded bundle, the rest of a "*d" reply
   (web_request_parse_reply): a count byte, then for each file a name length byte, the name, 4 bytes that
   are skipped, the size as a big-endian word and the data. Each name is copied into a block of its own
   (malloc, strncpy, a terminator) and the file written with download_write_file; the first event other
   than 2 (done) stops the loop. Returns the last file's event, which becomes the reply's.
   FIXED (GAME_BUGS.md, "A bundle with no files reports a garbage event", "The download's file writers do
   not check their allocations"): the binary returned r9 as its caller left it for a bundle with no files,
   and did not check the name's allocation. Here an empty bundle is done (event 2) and a failed allocation
   gives event 5. Differs from the binary since. */
int32 WebRequest::downloadSaveFiles(WebRequest *request, const uint8 *bundle)
{
  int32 count = bundle[0];
  int32 position = 1;
  int32 i;
  int32 nameLength;
  int32 size;
  char *name;
  int32 event = 2;                                /* done, also for a bundle with no files */

  for (i = 0; i < count; i++) {
    nameLength = bundle[position];
    name = (char *)(*g_pHelperFuncs->malloc)(nameLength + 1);
    if (name == (char *)0x0)
      return 5;
    (*g_pHelperFuncs->strncpy)(name, (const char *)bundle + position + 1, nameLength);
    name[nameLength] = 0;
    position += 1 + nameLength;                 /* then 4 bytes not read */
    size = (int32)((uint32)bundle[position + 4] << 24 | (uint32)bundle[position + 5] << 16 |
                   (uint32)bundle[position + 6] << 8 | (uint32)bundle[position + 7]);
    position += 8;
    event = downloadWriteFile(request, name, (uint32)size, bundle + position);
    position += size;
    (*g_pHelperFuncs->free)(name);
    if (event != 2)
      break;
  }
  return event;
}

/* ==== 0x0010AF3C  (file offset 0x0AF3C)  web_request_create ========================================== */
/* GUESS: names. A web request's constructor: allocates its 0x5c bytes when `request` is 0 (returns 0 when
   out of memory), keeps the app, its IShell, the listener and its context (the screen stack, for
   screen_stack_on_web_event), and creates the IWeb (AEECLSID_WEB). Made by screen_stack_handle_event for the downloads
   and the rankings (KHApp's screen stack +0x18). Verified against the binary under emulation (unicorn,
   callees stubbed): 830 cases, the same. */
WebRequest::WebRequest(int32 context, WebRequestListener listener)   /* 0x5c bytes */
{
  IShell *shell;

  app = (KHApp *)(*g_pHelperFuncs->GetAppInstance)();
  shell = app->a.m_pIShell;
  this->context = context;
  this->shell = shell;
  baseUrl = (char *)0x0;
  this->listener = listener;
  retries = 0;
  fileMgr = (IFileMgr *)0x0;
  web = (IWeb *)0x0;
  shell->CreateInstance(AEECLSID_WEB_VALUE, (void **)&web);
  state = 0;
}

/* ==== 0x0010C598  (file offset 0x0C598)  web_request_destroy ========================================= */
/* GUESS: name. A web request's destructor: cancels it (web_request_cancel), frees its buffers, cancels the
   retry timer, frees the base URL, releases the IFileMgr and the IWeb, and frees the request itself when
   `freeIt` is set. Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases,
   the same. */
WebRequest::~WebRequest()
{
  cancel(this);
  freeBuffers(this);
  shell->CancelTimer((PFNNOTIFY)WebRequest::retry, this);
  if (baseUrl != (char *)0x0)
    operator delete[](baseUrl);
  if (fileMgr != (IFileMgr *)0x0)
    fileMgr->Release();
  if (web != (IWeb *)0x0)
    web->Release();
}

