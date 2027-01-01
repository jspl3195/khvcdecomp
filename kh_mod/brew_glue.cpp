/* brew_glue.cpp - free functions */
#include "kh_mod.hpp"

/* ==== 0x00100000  (file offset 0x00000)  AEEMod_Load ================================================= */
/* The module's entry point, the first instruction of the image (BREW SDK AEEModGen.c): called by khvcemu
   (runtime.py:218-225) with the IShell, the helper table and where to put the IModule; it expects 0 back
   and *ppMod set. It makes the generic module with no create or free hook (AEEStaticMod_New with 0x14, the
   size of AEEMod). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases,
   the same. */
extern "C" int32 AEEMod_Load(IShell *pIShell, AEEHelperFuncs *ph, IModule **ppMod)
{
  return AEEStaticMod_New(0x14, pIShell, ph, ppMod, (PFNMODCREATEINST)0x0, (PFNFREEMODDATA)0x0);
}

/* ==== 0x00100028  (file offset 0x00028)  engine_memory_set_caching =================================== */
/* GUESS: name and purpose. Sets the cache attributes of the Swerve engine's memory sections: mode 1 writes
   the engine's section descriptors back into the MMU first-level table as they are, mode 2 marks them
   cacheable and bufferable (C=1, B=1); either way every domain is made manager and the data cache cleaned
   first, the data TLB entry of the table's end invalidated when the list ends before 10 entries, and the
   domain access restored. The descriptor list is found from the address of the object's first vtable
   function (ISwerve_AddRef, inside swv21brew) plus 0x1b400, i.e. a table inside the engine's image; it is
   read before the mode is checked. Any other mode, or User mode (the low four CPSR bits 0, as khvcemu runs
   the game), does nothing. Always returns 0. Caller: kh_HandleEvent, with (pMe->pSwerve, 1) on
   EVT_APP_SUSPEND and EVT_APP_RESUME. Ghidra reduced it to `return 0`: it took the CPSR mode bits to be 0
   and removed the privileged code as unreachable. The status-register and cp15 instructions are written as
   the instruction helpers of common.h (cpsr_read, cp15_*), the one exception to "no new calls": they are
   instructions, not functions. Evidence: 0x00100028 - 0x00100100 (`ldr r0, [r0]` twice / `add r0, r0,
   #0x1b400`, `mrs r1, apsr` / `tst r1, #0xf`, `mrc p15, #0, r1, c2, c0, #0` / `and r1, r1, r3, lsl #14`,
   `mrc p15, #0, apsr_nzcv, c7, c14, #3` / `bne`, `mov r3, #0xa`, `strne lr, [r1, ip, lsl #2]`, `bicne lr,
   lr, #0xf` / `orrne lr, lr, #0xe`, `mcr p15, #0, r0, c8, c6, #0`, `mcr p15, #0, r2, c3, c0, #0`).
   Verified against the binary under emulation (unicorn, callees stubbed, the status-register and cp15
   instructions trapped and scripted, privileged and User modes): 3,000 cases, the same. */
int32 engine_memory_set_caching(ISwerve *swerve, int32 mode)
{
  uint32 *descriptor;              /* walks the engine's list of section descriptors */
  uint32 *translationTable;        /* the MMU first-level table (4096 section entries) */
  uint32 savedDomainAccess;
  uint32 value;
  int32 remaining;

  /* swerve->pvt[0] is a code address in the engine; the list is 0x1b400 bytes after it */
  descriptor = (uint32 *)(**(uint32 **)swerve + 0x1b400);
  if (mode == 1) {
    if ((cpsr_read() & 0xf) == 0)                /* User mode: nothing to do */
      return 0;
    translationTable = (uint32 *)(cp15_read_translation_base() & 0xffffc000);
    savedDomainAccess = cp15_read_domain_access();
    cp15_write_domain_access(0xffffffff);        /* every domain manager (no permission checks) */
    while (cp15_dcache_test_clean_invalidate() == 0) {
      /* until the data cache is clean */
    }
    for (remaining = 10; remaining != 0; remaining--) {
      value = *descriptor;
      if (value == 0) {                          /* the end of the list */
        cp15_invalidate_data_tlb((uint32)descriptor);
        break;
      }
      translationTable[value >> 20] = value;     /* the descriptor back as it is */
      descriptor++;
    }
    cp15_write_domain_access(savedDomainAccess);
    return 0;
  }
  if (mode == 2) {
    if ((cpsr_read() & 0xf) == 0)
      return 0;
    translationTable = (uint32 *)(cp15_read_translation_base() & 0xffffc000);
    savedDomainAccess = cp15_read_domain_access();
    cp15_write_domain_access(0xffffffff);
    while (cp15_dcache_test_clean_invalidate() == 0) {
      /* until the data cache is clean */
    }
    for (remaining = 10; remaining != 0; remaining--) {
      value = *descriptor;
      if (value == 0) {
        cp15_invalidate_data_tlb((uint32)descriptor);
        break;
      }
      translationTable[value >> 20] = (value & ~0xfu) | 0xe;   /* a section, C=1 and B=1 */
      descriptor++;
    }
    cp15_write_domain_access(savedDomainAccess);
  }
  return 0;
}

/* ==== 0x00101744  (file offset 0x01744)  hand-written (no Ghidra function) =========================== */
/* IApplet vtbl[0]. Disassembly: mov r1,r0; ldr r0,[r0,#8]; add r0,r0,#1; str r0,[r1,#8]; bx lr Verified
   against the binary under emulation (unicorn, callees stubbed): 468 cases, the same. */
uint32 AEEApplet_AddRef(IApplet *po)
{
  AEEApplet *pMe = (AEEApplet *)po;
  return ++pMe->m_nRefs;
}

/* ==== 0x00101758  (file offset 0x01758)  hand-written (no Ghidra function) =========================== */
/* IApplet vtbl[2]; khvcemu calls this for every event (runtime.py:402-403). Disassembly: ldr
   ip,[r0,#0x18]; bx ip  - tail call into pAppHandleEvent (kh_HandleEvent). Verified against the binary
   under emulation (unicorn, callees stubbed): 368 cases, the same. */
boolean AEEApplet_HandleEvent(IApplet *po, AEEEvent evt, uint16 wParam, uint32 dwParam)
{
  AEEApplet *pMe = (AEEApplet *)po;
  return pMe->pAppHandleEvent(pMe, evt, wParam, dwParam);
}

/* ==== 0x00101760  (file offset 0x01760)  AEEApplet_New =============================================== */
/* The generic applet's constructor (BREW SDK AEEAppGen.c; the code layout matches it exactly). With a size
   nIn of 0 or more and all of ppobj, pIShell and pIModule set, it allocates the AEEApplet (nIn, at least
   0x20, plus 0x0C bytes: its 3-entry IApplet vtable sits at +nIn: AEEApplet_AddRef, AEEApplet_Release,
   AEEApplet_HandleEvent, each a PC-relative address in the binary), one reference, and creates its
   IDisplay (AEECLSID_DISPLAY). Without the IDisplay the block is freed; with it the IShell and the IModule
   get a reference, *ppobj the applet and the result is TRUE. *ppobj is cleared first whenever it is set.
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
boolean AEEApplet_New(int16 nIn, AEECLSID clsID, IShell *pIShell, IModule *pIModule, IApplet **ppobj, AEEHANDLER pAppHandleEvent, PFNFREEAPPDATA pFreeAppData)
{
  int32 size = nIn;
  AEEApplet *pMe;
  IAppletVtbl *pvt;

  if (size >= 0) {
    if (ppobj != (IApplet **)0x0)
      *ppobj = (IApplet *)0x0;
    if (ppobj != (IApplet **)0x0 && pIShell != (IShell *)0x0 && pIModule != (IModule *)0x0) {
      if (size < 0x20)
        size = size + 0x20;
      pMe = (AEEApplet *)(*g_pHelperFuncs->malloc)((uint32)(size + 0xc));
      if (pMe != (AEEApplet *)0x0) {
        pvt = (IAppletVtbl *)((uint8 *)pMe + size);
        pvt->AddRef = AEEApplet_AddRef;               /* 0x00101744 */
        pvt->Release = AEEApplet_Release;             /* 0x00101898 */
        pvt->HandleEvent = AEEApplet_HandleEvent;     /* 0x00101758 */
        pMe->pvt = pvt;
        pMe->m_nRefs = 1;
        pMe->m_pIShell = pIShell;
        pMe->m_pIModule = pIModule;
        pMe->m_pIDisplay = (IDisplay *)0x0;
        pMe->clsID = clsID;
        pMe->pAppHandleEvent = pAppHandleEvent;
        pMe->pFreeAppData = pFreeAppData;
        pIShell->CreateInstance(AEECLSID_DISPLAY, (void **)&pMe->m_pIDisplay);
        if (pMe->m_pIDisplay != (IDisplay *)0x0) {
          pIShell->AddRef();
          pIModule->AddRef();
          *ppobj = (IApplet *)pMe;
          return 1;
        }
        (*g_pHelperFuncs->free)(pMe);
      }
    }
  }
  return 0;
}

/* ==== 0x00101898  (file offset 0x01898)  AEEApplet_Release =========================================== */
/* Verified against the binary under emulation (unicorn, callees stubbed): 398 cases, the same. */
uint32 AEEApplet_Release(IApplet *po)
{
                    /* AEEApplet_Release - IApplet vtbl[1]. On last ref: pFreeAppData (+0x1C),
                       release IDisplay (+0x14) and IModule (+0x10), free self, release IShell (+0x0C).
                       Name/prototype from the BREW SDK generic module code (AEEModGen.c /
                       AEEAppGen.c): the code layout matches it exactly. */
                    /* Rewritten with the AEEApplet fields (brew_types.h), from the instructions at
                       0x00101898-0x00101914. Ghidra typed the fields as IAppletVtbl * and so wrote
                       "call slot 1 (Release, +4) of this object's vtable" as arithmetic on a
                       function pointer, e.g. (**(code **)(pIVar1->AddRef + 4))(pIVar1) - not
                       valid C, and without the object passed. Order as in the code: the IModule
                       is released before the applet is freed, the IShell after. */
  AEEApplet *pMe = (AEEApplet *)po;
  IShell *pIShell;

  pMe->m_nRefs = pMe->m_nRefs - 1;                    /* ldr r1,[r0,#8]; subs; str */
  if (pMe->m_nRefs != 0) {
    return pMe->m_nRefs;
  }
  if (pMe->pFreeAppData != 0) {                       /* +0x1c */
    pMe->pFreeAppData(po);
  }
  if (pMe->m_pIDisplay != 0) {                        /* +0x14 */
    pMe->m_pIDisplay->Release();
  }
  pMe->m_pIModule->Release();     /* +0x10 */
  pIShell = pMe->m_pIShell;                           /* +0x0c, kept before the free */
                    /* helper[27] void free(void *p)  (AEEHelperFuncs +0x6c, via *(base-4)) */
  (*g_pHelperFuncs->free)(po);
  pIShell->Release();
  return 0;
}

/* ==== 0x0010191C  (file offset 0x0191C)  hand-written (no Ghidra function) =========================== */
/* Default class factory, reached from AEEMod_CreateInstance when pfnModCrInst is NULL. Ghidra merged it
   into AEEMod_CreateInstance's body (0x101998 branches back to it). Literals: 0x10197c = 0x01026191
   (AEECLSID_KH_APPLET); 0x101980 + pc = kh_HandleEvent (0x10e060). Verified against the binary under
   emulation (unicorn, callees stubbed): 772 cases, the same. */
int32 AEEClsCreateInstance(AEECLSID ClsId, IShell *pIShell, IModule *po, void **ppObj)
{
  *ppObj = NULL;
  if (ClsId == AEECLSID_KH_APPLET) {
    if (AEEApplet_New(0xE0, ClsId, pIShell, po, (IApplet **)ppObj, (AEEHANDLER)kh_HandleEvent, (PFNFREEAPPDATA)NULL))
      return SUCCESS;
  }
  return EFAILED;
}

/* ==== 0x00101984  (file offset 0x01984)  hand-written (no Ghidra function) =========================== */
/* IModule vtbl[0]. Disassembly: mov r1,r0; ldr r0,[r0,#4]; add r0,r0,#1; str r0,[r1,#4]; bx lr Verified
   against the binary under emulation (unicorn, callees stubbed): 720 cases, the same. */
uint32 AEEMod_AddRef(IModule *po)
{
  AEEMod *pMe = (AEEMod *)po;
  return ++pMe->m_nRefs;
}

/* ==== 0x00101998  (file offset 0x01998)  AEEMod_CreateInstance ======================================= */
/* IModule vtbl[2] (BREW SDK AEEModGen.c): called by khvcemu (runtime.py:227-242). The module's own create
   hook (pfnModCrInst, +0x0C) makes the object when set; it is NULL in kh.mod, so the default class factory
   AEEClsCreateInstance (0x0010191C) does. Both are tail jumps with the arguments reordered to ClsId,
   pIShell, po, ppObj. The `bx lr` after it (0x001019C8) is AEEMod_FreeResources, IModule vtbl[3]. Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
int32 AEEMod_CreateInstance(IModule *po, IShell *pIShell, AEECLSID ClsId, void **ppObj)
{
  if (((AEEMod *)po)->pfnModCrInst != (PFNMODCREATEINST)0x0)
    return (*((AEEMod *)po)->pfnModCrInst)(ClsId,pIShell,po,ppObj);   /* tail jump */
  return AEEClsCreateInstance(ClsId, pIShell, po, ppObj);                  /* tail jump */
}

/* ==== 0x001019C8  (file offset 0x019C8)  hand-written (no Ghidra function) =========================== */
/* IModule vtbl[3]. Disassembly: bx lr  (the last instruction of Ghidra's AEEMod_CreateInstance body).
   Verified against the binary under emulation (unicorn, callees stubbed): 716 cases, the same. */
void AEEMod_FreeResources(IModule *po, IHeap *ph, IFileMgr *pfm)
{
}

/* ==== 0x001019CC  (file offset 0x019CC)  AEEMod_Release ============================================== */
/* Verified against the binary under emulation (unicorn, callees stubbed): 792 cases, the same. */
uint32 AEEMod_Release(IModule *po)
{
  IModuleVtbl *pIVar1;
  
                    /* AEEMod_Release - IModule vtbl[1]. Frees the module via helper free when refs
                       reach 0. Name/prototype from the BREW SDK generic module code (AEEModGen.c /
                       AEEAppGen.c): the code layout matches it exactly. */
  pIVar1 = (IModuleVtbl *)((int32)&po[1].pvt[-1].FreeResources + 3);
  po[1].pvt = pIVar1;
  if (pIVar1 == (IModuleVtbl *)0x0) {
    if (po[4].pvt != (IModuleVtbl *)0x0) {
      /* po is still in r0 (0x001019f0) */
      (*((AEEMod *)po)->pfnModFreeData)(po);
    }
                    /* helper[27] void free(void *p)  (AEEHelperFuncs +0x6c, via *(base-4)) */
    (*g_pHelperFuncs->free)(po);
    return 0;
  }
  return (uint32)pIVar1;
}

/* ==== 0x00101A18  (file offset 0x01A18)  AEEStaticMod_New ============================================ */
/* The generic module's constructor (BREW SDK AEEModGen.c; the code layout matches it exactly). With ppMod
   and pIShell set it clears *ppMod and allocates the AEEMod (nSize, at least 0x14 as an unsigned compare,
   plus 0x10 bytes: its 4-entry IModule vtable sits at +nSize: AEEMod_AddRef, AEEMod_Release,
   AEEMod_CreateInstance, AEEMod_FreeResources, each a PC-relative address in the binary) with one
   reference, the IShell and the two hooks, and returns 0 (SUCCESS) with *ppMod set; 1 (EFAILED) without
   ppMod or pIShell, 2 (ENOMEMORY) when the allocation fails. The helper table ph is not read. Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
int32 AEEStaticMod_New(int16 nSize, IShell *pIShell, AEEHelperFuncs *ph, IModule **ppMod, PFNMODCREATEINST pfnMC, PFNFREEMODDATA pfnMF)
{
  AEEMod *pMe;
  IModuleVtbl *pvt;

  if (ppMod == (IModule **)0x0 || pIShell == (IShell *)0x0)
    return 1;
  *ppMod = (IModule *)0x0;
  if ((uint32)(int32)nSize < 0x14)
    nSize = (int16)(nSize + 0x14);
  pMe = (AEEMod *)(*g_pHelperFuncs->malloc)((uint32)(nSize + 0x10));
  if (pMe == (AEEMod *)0x0)
    return 2;
  pvt = (IModuleVtbl *)((uint8 *)pMe + nSize);
  pvt->AddRef = AEEMod_AddRef;                    /* 0x00101984 */
  pvt->Release = AEEMod_Release;                  /* 0x001019CC */
  pvt->CreateInstance = AEEMod_CreateInstance;    /* 0x00101998 */
  pvt->FreeResources = AEEMod_FreeResources;      /* 0x001019C8 */
  pMe->pvt = pvt;
  pMe->m_nRefs = 1;
  pMe->m_pIShell = pIShell;
  pMe->pfnModCrInst = pfnMC;
  pMe->pfnModFreeData = pfnMF;
  *ppMod = (IModule *)pMe;
  return 0;
}

/* ==== 0x0010D3A4  (file offset 0x0D3A4)  kh_show_error =============================================== */
/* GUESS: names. The fatal error screen: the display filled white (IDisplay DrawRect with no rectangle) and
   three lines centred around the middle of the screen, 10 pixels apart: "The application has failed", "and
   will close (Error %x)" with `error` in hex, "Press any key to continue"; then IDisplay Update.
   kh_OnAppStart shows it when the start fails, and the app's timer tick (app_tick) on every tick while
   KHApp.nErr is set. Each line's wide copy is in a stack buffer.
   FIXED (GAME_BUGS.md, "The error screen frees stack memory"): the binary passed each stack buffer to the
   helper table's free after drawing it (0x0010d4a0), three per draw. The free is dropped. Differs from the
   binary since. */
void kh_show_error(KHApp *app, int32 error)
{
  char lines[3][40];          /* sp+0x14, +0x3c, +0x64 */
  AECHAR wide[3][80];         /* sp+0x8c, 0xa0 bytes each */
  int32 top;
  int32 i;

  (*g_pHelperFuncs->sprintf)(lines[0], STRING_THE_APPLICATION_HAS_FAILED);
  (*g_pHelperFuncs->sprintf)(lines[1], STRING_AND_WILL_CLOSE_ERROR_PERCENT_X, error);
  (*g_pHelperFuncs->sprintf)(lines[2], STRING_PRESS_ANY_KEY_TO_CONTINUE);
  top = (app->devInfo.cyScreen >> 1) - 15;
  app->a.m_pIDisplay->DrawRect((const AEERect *)0x0, 0xffffffff, 0xffffffff, 2);
  for (i = 0; i < 3; i++) {
    (*g_pHelperFuncs->strtowstr)(lines[i], wide[i], 0x50);
    app->a.m_pIDisplay->DrawText(0x8000, wide[i], -1, 0, top + i * 10, (const AEERect *)0x0, 0x20);
  }
  app->a.m_pIDisplay->Update(1);
  return;
}

/* ==== 0x0010E060  (file offset 0x0E060)  kh_HandleEvent ============================================== */
/* GUESS: name (kh_ prefix = game code). The game's AEEHANDLER (pAppHandleEvent passed to AEEApplet_New by
   AEEClsCreateInstance; khvcemu reaches it through IApplet vtbl[2], the thunk at 0x101758). EVT_APP_START
   stamps dwStartTimeMS (aee_GetTimeMS), sets bStarted and runs kh_OnAppStart; EVT_APP_STOP runs
   kh_OnAppStop; EVT_APP_SUSPEND stops the music but keeps its number for the resume, turns the Swerve
   memory caching on (engine_memory_set_caching 1), sets bSuspended and pauses with the timer cancelled
   (app_pause 1); EVT_APP_RESUME resumes (app_resume), restarts that music and sets the caching again;
   EVT_APP_MESSAGE is handled only with a progress; EVT_KEY goes to kh_OnKey, EVT_KEY_RELEASE to
   kh_OnKeyRelease (with a game and no start-up error); EVT_FLIP is only handled; EVT_NOTIFY with wParam 0
   closes the applet (CloseApplet), back to the idle screen when the BREW version (GetAEEVersion's top
   byte) is below 3. Anything else (EVT_KEY_PRESS too) is not handled (0). Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
boolean kh_HandleEvent(KHApp *pMe, AEEEvent eCode, uint16 wParam, uint32 dwParam)
{
  int32 music;
  boolean handled = 1;

  if (eCode == EVT_APP_MESSAGE) {
    if (pMe->progress == (Progress *)0x0)
      handled = 0;
  }
  else if (eCode < EVT_APP_MESSAGE) {
    if (eCode == EVT_APP_START) {
      pMe->dwStartTimeMS = (*g_pHelperFuncs->aee_GetTimeMS)();
      pMe->bStarted = 1;
      kh_OnAppStart(pMe);
    }
    else if (eCode == EVT_APP_STOP)
      kh_OnAppStop(pMe);
    else if (eCode == EVT_APP_SUSPEND) {
      music = pMe->context->music;   /* kept for EVT_APP_RESUME */
      pMe->context->stopMusic();
      pMe->context->music = music;
      engine_memory_set_caching(pMe->pSwerve, 1);
      pMe->bSuspended = 1;
      pMe->pause(1);
    }
    else if (eCode == EVT_APP_RESUME) {
      pMe->resume();
      pMe->context->setMusic(pMe->context->music);
      engine_memory_set_caching(pMe->pSwerve, 1);
    }
    else
      handled = 0;
  }
  else if (eCode == EVT_KEY)
    kh_OnKey(pMe, EVT_KEY, wParam, dwParam);
  else if (eCode == EVT_KEY_RELEASE) {
    if (pMe->nErr == 0 && pMe->pGame != (void *)0x0)
      kh_OnKeyRelease(pMe->pGame, wParam);
  }
  else if (eCode == EVT_FLIP) {
    /* handled, nothing to do */
  }
  else if (eCode == EVT_NOTIFY) {
    if (wParam == 0)
      pMe->a.m_pIShell->CloseApplet((*g_pHelperFuncs->GetAEEVersion)((char *)0x0, 0, 1) >> 0x18 < 3 ? 1 : 0);
  }
  else
    handled = 0;
  return handled;
}

/* ==== 0x001127E0  (file offset 0x127E0)  kh_OnAppStop ================================================ */
/* GUESS: name (kh_ prefix = game code). The app's EVT_APP_STOP (kh_HandleEvent): destroys, each only when
   made, the screens (screen_stack_destroy) - after them the app is paused with its timer cancelled
   (app_pause 1) - the animations, the opening sequence, the two heap strings pBufc4 and pBufc8 (BREW
   free), the game, the texts and the app context; the progress adds its play time
   (progress_add_play_time), saves the settings to "settings.dat" (settings_save) and is destroyed; then
   the World (pObj6c), the Graphics3D target, the screen bitmap and last ISwerve are released (Release,
   slot 1; the binary's tail jump to ISwerve's at 0x0011294c). Each field is cleared after its destroy.
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void kh_OnAppStop(KHApp *pMe)
{
  if (pMe->screens != (ScreenStack *)0x0) {
    delete pMe->screens;
    pMe->screens = (ScreenStack *)0x0;
  }
  pMe->pause(1);
  if (pMe->animations != (Animations *)0x0) {
    delete pMe->animations;
    pMe->animations = (Animations *)0x0;
  }
  if (pMe->intro != (Intro *)0x0) {
    delete pMe->intro;
    pMe->intro = (Intro *)0x0;
  }
  if (pMe->pBufc4 != (char *)0x0) {
    (*g_pHelperFuncs->free)(pMe->pBufc4);
    pMe->pBufc4 = (char *)0x0;
  }
  if (pMe->pBufc8 != (char *)0x0) {
    (*g_pHelperFuncs->free)(pMe->pBufc8);
    pMe->pBufc8 = (char *)0x0;
  }
  if (pMe->pGame != (void *)0x0) {
    delete ((Game *)pMe->pGame);
    pMe->pGame = 0;
  }
  if (pMe->texts != (TextTable *)0x0) {
    delete pMe->texts;
    pMe->texts = (TextTable *)0x0;
  }
  if (pMe->context != (AppContext *)0x0) {
    delete pMe->context;
    pMe->context = (AppContext *)0x0;
  }
  if (pMe->progress != (Progress *)0x0) {
    pMe->progress->addPlayTime();
    pMe->progress->settingsSave(STRING_SETTINGS_DOT_DAT_00127A58);
    if (pMe->progress != (Progress *)0x0)
      delete pMe->progress;
    pMe->progress = (Progress *)0x0;
  }
  if (pMe->pObj6c != (ISwerveObject *)0x0)
    pMe->pObj6c->Release();
  if (pMe->pSwerveTarget != (ISwerveTarget *)0x0)
    pMe->pSwerveTarget->Release();
  if (pMe->pScreenDIB != (IDIB *)0x0)
    pMe->pScreenDIB->Release();
  if (pMe->pSwerve != (ISwerve *)0x0)
    pMe->pSwerve->Release();
}

/* ==== 0x00119678  (file offset 0x19678)  kh_OnAppStart =============================================== */
/* GUESS: name (kh_ prefix = game code). The app's EVT_APP_START (kh_HandleEvent, after it stamps
   dwStartTimeMS and bStarted): clears its objects, sets the display font made from class 0x0100A004
   (CreateInstance, SetFont 0x8000), then builds the app step by step, each step only while nErr is 0 and
   each failed creation setting its error: the animations (261), the device info (GetDeviceInfo) and
   ISwerve (CreateInstance AEECLSID_SWERVE, its result the error), the app context (262), the Graphics3D
   target (ISwerve CreateObject SWV_GRAPHICS3D), the opening sequence (263); with a World (pObj6c, cleared
   above, so only if a creation set it) the screen bitmap (GetDeviceBitmap, QueryInterface AEECLSID_DIB) is
   bound as the target with rcView the whole screen (BindTarget); then the texts (264), the progress (260)
   and the screens (265); the animations get the scene (animations_set_scene) and the opening starts
   (intro_start). Done, field_8c is the text TEXT_30 as a number (string_to_float, float_to_int; 30 without
   it) and the app resumes (app_resume); else the error is shown (kh_show_error), twice when it is still
   set, or with 257 (a World) / 258 and nErr -1 when it was cleared meanwhile. A screen stack without its
   rectangle or its list of screens also counts as failed (265), which the binary does not test (GAME_BUGS.md, "The screen stack's
   constructor checks only its own allocation"). */
void kh_OnAppStart(KHApp *pMe)
{
  void *font;
  IBitmap *bitmap;
  char *text;

  pMe->nErr = 0;
  pMe->pSwerve = (ISwerve *)0x0;
  pMe->pSwerveTarget = (ISwerveTarget *)0x0;
  pMe->pObj6c = (ISwerveObject *)0x0;
  pMe->pScreenDIB = (IDIB *)0x0;
  pMe->context = (AppContext *)0x0;
  pMe->texts = (TextTable *)0x0;
  pMe->animations = (Animations *)0x0;
  pMe->intro = (Intro *)0x0;
  pMe->pGame = 0;
  pMe->progress = (Progress *)0x0;
  pMe->pBufc4 = (char *)0x0;
  pMe->bSuspended = 0;
  if (pMe->a.m_pIShell->CreateInstance(CLASS_IDENTIFIER_HEXADECIMAL_0100A004, (void **)&font) == 0)
    pMe->a.m_pIDisplay->SetFont(0x8000, font);
  if (pMe->nErr == 0) {
    pMe->animations = new Animations();
    if (pMe->animations == (Animations *)0x0)
      pMe->nErr = INTEGER_261;
  }
  if (pMe->nErr == 0) {
    pMe->a.m_pIShell->GetDeviceInfo(&pMe->devInfo);
    /* swv21brew: ISHELL_CreateInstance(AEECLSID_SWERVE 0x0102bbfc, &pMe->pSwerve) - khvcemu loads
       swv21brew.mod at 0x01000000 on this call (runtime.py:267-288, shell.py:95) and returns the object
       built by the Swerve factory (swv21brew +0x39df4). */
    pMe->nErr = pMe->a.m_pIShell->CreateInstance(AEECLSID_SWERVE_VALUE, (void **)&pMe->pSwerve);
  }
  if (pMe->nErr == 0) {
    pMe->context = new AppContext(&pMe->nErr);
    if (pMe->context == (AppContext *)0x0)
      pMe->nErr = INTEGER_262;
  }
  if (pMe->nErr == 0)
    /* swv21brew: ISwerve_CreateObject (0x0102479c, ISwerve vtbl[4] +0x10): creates the Graphics3D
       (class 8, swv_Create_Graphics3D 0x0102f904) that is bound to the screen below with
       IGraphics3D_BindTarget. */
    pMe->nErr = pMe->pSwerve->CreateObject(SWV_GRAPHICS3D, (void **)&pMe->pSwerveTarget);
  if (pMe->nErr == 0) {
    pMe->intro = new Intro(0, &pMe->nErr);
    if (pMe->intro == (Intro *)0x0)
      pMe->nErr = INTEGER_263;
  }
  if (pMe->nErr == 0 && pMe->pObj6c != (ISwerveObject *)0x0) {
    bitmap = (IBitmap *)0x0;
    pMe->rcView.x = 0;
    pMe->rcView.y = 0;
    pMe->rcView.dx = pMe->devInfo.cxScreen;
    pMe->rcView.dy = pMe->devInfo.cyScreen;
    pMe->nErr = pMe->a.m_pIDisplay->GetDeviceBitmap(&bitmap);
    if (pMe->nErr == 0)
      pMe->nErr = bitmap->QueryInterface(AEECLSID_DIB_VALUE, (void **)&pMe->pScreenDIB);
    if (bitmap != (IBitmap *)0x0)
      bitmap->Release();
    if (pMe->nErr == 0)
      /* swv21brew: IGraphics3D_BindTarget (0x0102ff38, Graphics3D vtbl[8] +0x20) -> native
         swv_Graphics3D_bindTarget (0x010202e4): BindTarget(cx, cy, nPitch, pBmp, x, y, dx, dy) with
         the screen IDIB fields and pMe->rcView. GUESS: name (JSR-184 1.1, Graphics3D.bindTarget, for a
         raw bitmap; how it differs from 1.1 is at swv_Graphics3D_bindTarget); the 8 arguments are
         confirmed from the Swerve side. */
      pMe->nErr = pMe->pSwerveTarget->BindTarget(pMe->pScreenDIB->cx, pMe->pScreenDIB->cy, (int)pMe->pScreenDIB->nPitch, pMe->pScreenDIB->pBmp, (int)pMe->rcView.x, (int)pMe->rcView.y, (int)pMe->rcView.dx, (int)pMe->rcView.dy);
  }
  if (pMe->nErr == 0) {
    pMe->texts = new TextTable();
    if (pMe->texts == (TextTable *)0x0)
      pMe->nErr = 264;
  }
  if (pMe->nErr == 0) {
    pMe->progress = new Progress(0);
    if (pMe->progress == (Progress *)0x0)
      pMe->nErr = 260;
  }
  if (pMe->nErr == 0) {
    pMe->screens = new ScreenStack(pMe);
    if (pMe->screens == (ScreenStack *)0x0 ||
        pMe->screens->rect == (AEERect *)0x0 ||   /* not in the binary: see screen_stack_create */
        pMe->screens->screens == (UIList *)0x0)
      pMe->nErr = INTEGER_265;
  }
  if (pMe->nErr == 0)
    pMe->animations->setScene(pMe->pObj6c);
  if (pMe->nErr == 0)
    pMe->intro->start();
  if (pMe->nErr == 0) {
    text = (char *)0x0;
    pMe->texts->getText(TEXT_30, &text);
    if (text == (char *)0x0)
      pMe->field_8c = 0x1e;
    else {
      pMe->field_8c = (int32)(pMe->context->stringToFloat(text));
      (*g_pHelperFuncs->free)(text);
    }
    pMe->resume();
  }
  else {
    kh_show_error(pMe, pMe->nErr);
    if (pMe->nErr != 0)
      kh_show_error(pMe, pMe->nErr);
    else {
      kh_show_error(pMe, pMe->pObj6c != (ISwerveObject *)0x0 ? INTEGER_257 : INTEGER_258);
      pMe->nErr = -1;
    }
  }
}

/* ==== 0x0011A804  (file offset 0x1A804)  kh_OnKey ==================================================== */
/* GUESS: names. The EVT_KEY handler (kh_HandleEvent passes its own four arguments; wParam the AVK code).
   With an error pending (nErr) any key closes the applet. CLR is the back key: with no screen open or the
   title menu on top it asks the tick to quit (field_cc 0xd); on the HUD with the player alive (health > 0)
   it sends the menus event 8, or 7 while paused (field_cc 5); a screen without a second soft key gets
   event 7. Otherwise the second soft key's caption is looked up among Menu, Back, Cancel, End and Replay
   (DATA_AT_001279E0): Replay sends event 7; another one, on a screen without child 600, turns the key into
   the player's right soft key (Progress.softKeys[1]). The key then goes to the screens; when none handles
   it and the game is not paused, to the intro and the game. Last, the Action key (controls[4]) or SELECT
   in the game with no script text in slots 0 and 1 clears the game's field_20c when set, else, paused with
   the HUD on top, resumes (app_resume). Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases, the same. */
void kh_OnKey(KHApp *pMe, AEEEvent eCode, uint16 wParam, uint32 dwParam)
{
  uint16 key = wParam;
  Screen *top;
  uint32 ids[5];
  AECHAR *label;
  AECHAR *text;
  int32 i;
  Game *game;

  if (pMe->nErr != 0) {
    pMe->a.m_pIShell->CloseApplet(0);   /* tail jump */
    return;
  }
  if (key == AVK_CLR) {
    top = (Screen *)pMe->screens->topScreen();
    if (top == (Screen *)0x0 || top->kind == SCREEN_TITLE) {
      pMe->field_cc = 0xd;
      return;
    }
    if (top == (Screen *)pMe->hud &&
        ((pMe->progress->health > 0))) {
      pMe->screens->handleEvent(pMe->field_cc != 5 ? 8 : 7);
      return;
    }
    if (top->softKeys[1] == (UIElement *)0x0) {
      pMe->screens->handleEvent(7);
      return;
    }
    memcpy(ids, (void *)DATA_AT_001279E0, 0x14);
    for (i = 0; i < 5; i++) {
      label = ((MenuItem *)top->softKeys[1])->label->text;
      text = pMe->screens->getText((int32)ids[i]);
      if ((*g_pHelperFuncs->wstrcmp)(text, label) == 0) {
        (*g_pHelperFuncs->free)(text);
        if (ids[i] == TEXT_REPLAY) {
          pMe->screens->handleEvent(7);
          return;
        }
        if (top->findChild(600) == 0)
          key = (uint16)pMe->progress->softKeys[1];
        break;
      }
      (*g_pHelperFuncs->free)(text);
    }
  }
  if (pMe->screens->handleKey((int32)eCode, (int32)key, (int32)dwParam) == 0 &&
      pMe->field_cc != 5) {
    if (pMe->intro != (Intro *)0x0)
      pMe->intro->onKey((int32)key);
    if (pMe->pGame != (void *)0x0)
      ((Game *)pMe->pGame)->onKey((int32)key, dwParam);
  }
  if ((pMe->progress->controls[4] == (int32)key || key == AVK_SELECT) && pMe->pGame != (void *)0x0 &&
      pMe->hud->texts[0] == (TextBox *)0x0 && pMe->hud->texts[1] == (TextBox *)0x0) {
    game = (Game *)pMe->pGame;
    if (game->field_20c != 0)
      game->field_20c = 0;
    else if (pMe->field_cc == 5 && (Hud *)pMe->screens->topScreen() == pMe->hud)
      pMe->resume();   /* tail jump */
  }
}

/* ==== 0x0011AA6C  (file offset 0x1AA6C)  kh_OnKeyRelease ============================================= */
/* Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void kh_OnKeyRelease(void *pGame, uint16 wParam)
{
  uint32 key = (uint32)wParam;
  Progress *settings;
  
                    /* kh_OnKeyRelease - GUESS name: called only from kh_HandleEvent case
                       EVT_KEY_RELEASE (0x102), only when +0x90 == 0 and +0xa4 != 0, as
                       kh_OnKeyRelease(pMe->+0xa4, wParam). GUESS: first argument is a game-state
                       object (called pGame here). Compares wParam with two stored key codes
                       (+0x5cc/+0x5d0 of a nested object), a literal-pool key code and AVK_DOWN
                       (0xE032), and on a match clears a key-state word at (+0x1f0)->+0x200. */
  ((Game *)pGame)->character->onKeyRelease(key);
  settings = ((Game *)pGame)->camera->app->progress;
  if ((uint32)settings->controls[0] == key || key == INTEGER_57393 || (uint32)settings->controls[1] == key ||
      key == 0xe032)
    ((Game *)pGame)->camera->recenterHeld = 0;
}

