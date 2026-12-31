/* brew_glue.cpp - free functions */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01000000  (file offset 0x00000)  AEEMod_Load ================================================= */
/* AEEMod_Load - swv21brew's module entry (first instruction). Called by khvcemu load_extension
   (runtime.py:267-288) when kh.mod first does ISHELL_CreateInstance(AEECLSID_SWERVE 0x0102bbfc). Calls
   AEEStaticMod_New(0x14 = sizeof(AEEMod), pIShell, ph, ppMod, NULL, NULL) and returns its result.
   Name/prototype from the BREW SDK generic module code (AEEModGen.c): the code layout matches it (same
   stub as kh.mod). Evidence: 0x01000000 - 0x01000024 (the two NULLs stored at [sp] and [sp, #4], the
   arguments moved up a register, `mov r0, #0x14`, `bl 0x0100297c`). */
extern "C" int AEEMod_Load(IShell *pIShell, AEEHelperFuncs *ph, IModule **ppMod)
{
  return AEEStaticMod_New(0x14, pIShell, ph, ppMod, NULL, NULL);
}

/* ==== 0x01000500  (file offset 0x00500)  swv_setjmp ================================================== */
#ifndef KHVC_ASM_RUNTIME   /* the build uses rt/setjmp.S: this listing no compiler can produce */
/* setjmp (GUESS: the ARM C library's): stores r8, r9, fp (r11), lr, then r4-r7, then sl (r10), sp into the
   buffer (env[0..9]), and env[10] the r0 left by a `bl` to the next instruction (an absent weak routine,
   so env + 10 itself), and returns 0; swv_longjmp (0x01000524) makes it return again with its value. Used
   with swv_TryPush / swv_TryArm / swv_TryPop as the engine's error handling (each API entry runs inside
   such a frame), and by libpng (png_error). Evidence: 0x01000500 - 0x01000520 (`stmia r0!, {r8, r9, r11,
   lr}`, `stmia r0!, {r4, r5, r6, r7}`, `stmia r0!, {r10, sp}`, `stmdb sp!, {r0, lr}` / `bl 0x01000514` /
   `ldmia sp!, {r1, lr}` / `stmia r1!, {r0}`, `mov r0, #0` / `mov pc, lr`); the result is r0 = 0 (Ghidra
   had read r0:r1 as a 64-bit value, env + 11 in the high word). */
int32 swv_setjmp(uint32 *env)
{
  int32 result = 0;

  /* env[0..9] = r8, r9, fp, lr, r4 - r7, sl, sp: the caller's registers (stmia, no C form) */
  /* the `bl` to the next instruction (the absent weak routine) leaves r0 = env + 10 */
  env[10] = (uint32)(env + 10);
  return result;
}
#endif

/* ==== 0x01000524  (file offset 0x00524)  swv_longjmp ================================================= */
#ifndef KHVC_ASM_RUNTIME   /* the build uses rt/setjmp.S: this listing no compiler can produce */
/* GUESS: name (the routine is certain: longjmp; GUESS: the ARM C library's). Jumps back to the
   swv_setjmp that filled env, which then returns val (1 when val is 0). Evidence (0x01000524 -
   0x0100054c), from the end of env: env[10] is passed to a `bl` to the next instruction (how the ARM
   linker leaves a call to a weak routine that is not linked in, as in swv_setjmp), env[8] and env[9]
   become the stack limit and stack pointer (rt_stack_postlongjmp), r0 = val or 1, r4-r7 come back from
   env[4..7] and r8, r9, fp, lr from env[0..3], and `mov pc, lr` returns a second time from the call to
   swv_setjmp (Ghidra: the call through env[3]). Used by the engine's error throw (swvErrorFrame_Throw) and
   by libpng's png_error (png_struct's jmpbuf at +0). */
void swv_longjmp(uint32 *env, int32 val)
{
  rt_stack_postlongjmp(env[8], env[9]);
  if (val == 0)
    val = 1;
  /* r4-r9 and fp restored from env; returns again from swv_setjmp's call (env[3], lr) with val */
  (*(code *)(env[3] & ~3u))(val);
}
#endif

/* ==== 0x01002894  (file offset 0x02894)  AEEClsCreateInstance ======================================== */
/* Default class factory, reached from AEEMod_CreateInstance when pfnModCrInst is NULL. Ghidra
   had merged it into AEEMod_CreateInstance's body. Literal 0x010028c4 = 0x0102bbfc (AEECLSID_SWERVE).
   Same SDK code as kh.mod's (AEEModGen.c), with the class factory swapped for swv_NewSwerve. */
int AEEClsCreateInstance(AEECLSID ClsId, IShell *pIShell, IModule *po, void **ppObj)
{
  *ppObj = NULL;
  if (ClsId == AEECLSID_SWERVE)
    return swv_NewSwerve(0x10, pIShell, po, (ISwerve **)ppObj);
  return EFAILED;
}

/* ==== 0x010028C8  (file offset 0x028C8)  AEEMod_AddRef =============================================== */
uint32 AEEMod_AddRef(IModule *po)
{
  IModuleVtbl *pIVar1;
  
                    /* AEEMod_AddRef - IModule vtbl[0]: ++m_nRefs (+4). Function created from the
                       vtable store at 0x010029f4. Name/prototype from the BREW SDK generic module
                       code (AEEModGen.c): the code layout matches it (same stub as kh.mod). */
  pIVar1 = (IModuleVtbl *)((int) & (po[1].pvt)->AddRef + 1);
  po[1].pvt = pIVar1;
  return (uint32)pIVar1;
}

/* ==== 0x010028DC  (file offset 0x028DC)  AEEMod_CreateInstance ======================================= */
/* AEEMod_CreateInstance - IModule vtbl[2]. Called by khvcemu with clsid 0x0102bbfc (runtime.py:286). When
   the module's pfnModCrInst (AEEMod +0xC) is set, a tail jump to it, else (it is NULL here) a tail jump to
   AEEClsCreateInstance (0x01002894, which Ghidra had merged into this body): if ClsId == 0x0102bbfc
   (literal 0x010028c4) -> swv_NewSwerve(0x10, pIShell, po, ppObj); else *ppObj = 0, returns 1. Both get
   (ClsId, pIShell, po, ppObj), PFNMODCREATEINST's order (Ghidra had dropped the arguments of the
   pfnModCrInst call). The trailing `bx lr` at 0x0100290c is AEEMod_FreeResources (IModule vtbl[3]).
   Name/prototype from the BREW SDK generic module code (AEEModGen.c): the code layout matches it (same
   stub as kh.mod). Evidence: 0x010028dc - 0x01002908 (`mov lr, r2` / `mov r0, lr` ClsId, `mov r2, r0` po,
   `ldr r12, [r0, #0xc]` / `cmp r12, #0`, `beq 0x01002894`, `bxne r12`). */
int AEEMod_CreateInstance(IModule *po, IShell *pIShell, AEECLSID ClsId, void **ppObj)
{
  PFNMODCREATEINST create = ((AEEMod *)po)->pfnModCrInst;
  int result;

  if (create == NULL)
    result = AEEClsCreateInstance(ClsId, pIShell, po, ppObj);
  else
    result = (*create)(ClsId,pIShell,po,ppObj);
  return result;
}

/* ==== 0x0100290C  (file offset 0x0290C)  AEEMod_FreeResources ======================================== */
/* IModule vtbl[3]. Disassembly: bx lr (Ghidra had merged it into AEEMod_CreateInstance's body). */
void AEEMod_FreeResources(IModule *po, IHeap *ph, IFileMgr *pfm)
{
}

/* ==== 0x01002910  (file offset 0x02910)  AEEMod_Release ============================================== */
uint32 AEEMod_Release(IModule *po)
{
  IModuleVtbl *pIVar1;
  
                    /* AEEMod_Release - IModule vtbl[1]: on last ref calls pfnModFreeData (+0x10),
                       releases IShell (+8), frees itself (helper free). Name/prototype from the
                       BREW SDK generic module code (AEEModGen.c): the code layout matches it (same
                       stub as kh.mod). */
  pIVar1 = (IModuleVtbl *)((int) & po[1].pvt[-1].FreeResources + 3);
  po[1].pvt = pIVar1;
  if (pIVar1 == (IModuleVtbl *)0x0) {
    if (po[4].pvt != (IModuleVtbl *)0x0) {
      /* pfnModFreeData (AEEMod +0x10; NULL in the SDK's generic module code) */
      (*((AEEMod *)po)->pfnModFreeData)(po);
    }
    if (po[2].pvt != (IModuleVtbl *)0x0) {
      /* m_pIShell (+8); Ghidra had dropped it, r0 (0x0100294c) */
      ((IShell *)po[2].pvt)->Release();
      po[2].pvt = (IModuleVtbl *)0x0;
    }
                    /* helper[27] void free(void *p)  (AEEHelperFuncs +0x6c, via *(base-4)) */
    (*g_pHelperFuncs->free)(po);
    return 0;
  }
  return (uint32)pIVar1;
}

/* ==== 0x0100297C  (file offset 0x0297C)  AEEStaticMod_New ============================================ */
/* AEEStaticMod_New - allocates AEEMod (nSize + 0x10, helper malloc; nSize below sizeof(AEEMod), 0x14, has
   0x14 added) with its IModule vtable at +nSize: AddRef 0x010028c8, Release 0x01002910, CreateInstance
   0x010028dc, FreeResources 0x0100290c; m_nRefs 1, m_pIShell, pfnModCrInst = pfnMC, pfnModFreeData =
   pfnMF, *ppMod = it. Unlike kh.mod's copy it AddRefs pIShell; ph is not read. Returns 0, 1 (EFAILED)
   without ppMod or pIShell, 14 (EBADPARM) for nSize < 0, 2 (ENOMEMORY). Name/prototype from the BREW SDK
   generic module code (AEEModGen.c): the code layout matches it (same stub as kh.mod). Evidence:
   0x0100297c - 0x01002a40 (`movs r7, r3` / `cmpne r6, #0` / `moveq r0, #1`, `cmp r5, #0` / `movlt r0,
   #0xe`, `cmp r5, #0x14` / `addcc` / `lsl #16` / `asr #16`, `ldr r1, [r0, #0x68]` / `blx r1`, the four
   PC-relative `str`, `stmib r4, {r0, r6, r8, r9}`, the AddRef `blx r1`). */
int AEEStaticMod_New(int16 nSize, IShell *pIShell, AEEHelperFuncs *ph, IModule **ppMod, PFNMODCREATEINST pfnMC, PFNFREEMODDATA pfnMF)
{
  int result;
  AEEMod *module;
  IModuleVtbl *vtbl;

  if (ppMod == NULL || pIShell == NULL)
    result = 1;
  else if (nSize < 0)
    result = 0xe;
  else {
    *ppMod = NULL;
    if (nSize < 0x14)
      nSize = (int16)(nSize + 0x14);
    module = (AEEMod *)(*g_pHelperFuncs->malloc)((uint32)(nSize + 0x10));
    if (module == NULL)
      result = 2;
    else {
      vtbl = (IModuleVtbl *)((uint8 *)module + nSize);
      vtbl->AddRef = (uint32 (*)(IModule *))AEEMod_AddRef;
      vtbl->Release = (uint32 (*)(IModule *))AEEMod_Release;
      vtbl->CreateInstance = (int (*)(IModule *,IShell *,AEECLSID,void **)) (uint32)AEEMod_CreateInstance;
      vtbl->FreeResources = (void (*)(IModule *,IHeap *,IFileMgr *))AEEMod_FreeResources;
      module->pvt = vtbl;
      module->m_nRefs = 1;
      module->m_pIShell = pIShell;
      module->pfnModCrInst = pfnMC;
      module->pfnModFreeData = pfnMF;
      pIShell->AddRef();
      result = 0;
      *ppMod = (IModule *)module;
    }
  }
  return result;
}

/* ==== 0x010098A4  (file offset 0x098A4)  swv_Graphics3D_New ========================================== */
/* GUESS: name. Creates the native Graphics3D object (0x114 bytes, swv_New_2, which cannot fail);
   swv_Create_Graphics3D wraps it (+4 is the interface sub-object). Constructed by swvGraphics3D_Construct
   and, while its renderer is made, pushed on the engine's cleanup stack (swvCleanupStack_Push on
   swv_CleanupStack, so that an error thrown meanwhile destroys it; swvCleanupStack_Pop takes it off
   again); its +0xa8 the renderer thunk_swvRenderer_New creates (GUESS). The store to +0xa8 is made whether
   or not the object was allocated, as in the binary. Evidence: 0x010098a4 - 0x010098f8 (`mov r0, #0x114` /
   `bl 0x0102cbe0`, `movs r4, r0` / `blne 0x01027eec`, `bl 0x0100f8e8` / `mov r1, r4` / `bl 0x0101807c`,
   `bl 0x0102f510` / `str r0, [r4, #0xa8]`, `bl 0x0100f8e8` / `bl 0x0101715c` (r1, the object, not read
   there), r0 the object or 0; Ghidra had given the second swv_CleanupStack an argument). */
Graphics3D *swv_Graphics3D_New()
{
  Graphics3D *graphics = new Graphics3D;

  swv::cleanupStack()->push(graphics);
  graphics->renderer = Renderer::create();
  if (graphics != NULL)
    swv::cleanupStack()->pop(graphics);
  return graphics;
}

/* ==== 0x01011F8C  (file offset 0x11F8C)  swvObj_AddRef =============================================== */
/* Shared slot 0 (AddRef) of every engine object interface: bumps the ISwerve object's refs
   (swv_GetSwerveObject, +4), the native object's refs (po->pNative's +4) and the wrapper's refs (+8);
   returns the wrapper's new count. Evidence: 0x01011f8c - 0x01011fc0 (`bl` 0x01039938, `ldr r1, [r0, #4]`
   / `add` / `str`; `ldr r0, [r4, #4]`, the same on its +4; `ldr r0, [r4, #8]` / `add` / `str`, r0 the
   result). Also called by swvObj_QueryInterface and swv_WrapObject. */
uint32 swvObj_AddRef(ISwerveObject *po)
{
  ISwerve *swerve = swv_GetSwerveObject();
  uint32 refs;

  swerve->m_nRefs++;
  (((RootInterface *)po->pNative)->refCount)++;
  refs = ++po->m_nRefs;
  return refs;
}

/* ==== 0x01011FC4  (file offset 0x11FC4)  swvObj_QueryInterface ======================================= */
/* Shared slot 2 of every engine object interface: QueryInterface(cls, ppo). EBADPARM (14) for a NULL
   ppo; else *ppo = NULL, and the native object's type (its getType, engine vtable +4, given po->pNative)
   picks the class ids accepted: the object's own class id and the ids of all its JSR-184 base classes
   (Object3D 0x13 always; Node 0x12, Transformable 0x1b, Mesh 0x10, Group 9, IndexBuffer 0xb, Image2D 0xa
   as applicable; Graphics3D, RayIntersection, Transform and Loader only their own); then *ppo = po, AddRef
   (swvObj_AddRef) and 0. Otherwise, and for the types 0, 23 and above 28, ECLASSNOTSUPPORT (3). This table
   is the evidence for the SwerveClassId numbering. Evidence: 0x01011fc4 - 0x01012290 (`movs r6, r2` /
   `moveq r0, #0xe` / `beq` the return, `str r0, [r6]`, `ldr r0, [r7, #4]` / `ldr r1, [r0]` / `ldr r2,
   [r1, #4]` / `blx`, r0 po->pNative: Ghidra had dropped it; `cmp r0, #0x1c` / `addls pc, pc, r0, lsl #2`,
   the `cmp r4` / `cmpne r4` chains, `str r7, [r6]` / `bl` 0x01011f8c, `mov r0, r5`). */
int32 swvObj_QueryInterface(ISwerveObject *po, SwerveClassId cls, void **ppo)
{
  int32 result = ECLASSNOTSUPPORT;
  int32 accepted;

  if (ppo == NULL)
    result = EBADPARM;
  else {
    *ppo = NULL;
    /* engine virtual call, slot +0x4: the native object's getType */
    switch (((RootInterface *)po->pNative)->getType()) {
    case SWVT_ANIMATIONCONTROLLER:
      accepted = cls == SWV_OBJECT3D || cls == SWV_ANIMATIONCONTROLLER;
      break;
    case SWVT_ANIMATIONTRACK:
      accepted = cls == SWV_OBJECT3D || cls == SWV_ANIMATIONTRACK;
      break;
    case SWVT_APPEARANCE:
      accepted = cls == SWV_OBJECT3D || cls == SWV_APPEARANCE;
      break;
    case SWVT_BACKGROUND:
      accepted = cls == SWV_OBJECT3D || cls == SWV_BACKGROUND;
      break;
    case SWVT_CAMERA:
      accepted = cls == SWV_OBJECT3D || cls == SWV_TRANSFORMABLE || cls == SWV_NODE || cls == SWV_CAMERA;
      break;
    case SWVT_COMPOSITINGMODE:
      accepted = cls == SWV_OBJECT3D || cls == SWV_COMPOSITINGMODE;
      break;
    case SWVT_FOG:
      accepted = cls == SWV_OBJECT3D || cls == SWV_FOG;
      break;
    case SWVT_POLYGONMODE:
      accepted = cls == SWV_OBJECT3D || cls == SWV_POLYGONMODE;
      break;
    case SWVT_GROUP:
      accepted = cls == SWV_OBJECT3D || cls == SWV_TRANSFORMABLE || cls == SWV_NODE || cls == SWV_GROUP;
      break;
    case SWVT_IMAGE2D:
      accepted = cls == SWV_OBJECT3D || cls == SWV_IMAGE2D;
      break;
    case SWVT_TRIANGLESTRIPARRAY:
      accepted = cls == SWV_OBJECT3D || cls == SWV_INDEXBUFFER || cls == SWV_TRIANGLESTRIPARRAY;
      break;
    case SWVT_LIGHT:
      accepted = cls == SWV_OBJECT3D || cls == SWV_TRANSFORMABLE || cls == SWV_NODE || cls == SWV_LIGHT;
      break;
    case SWVT_MATERIAL:
      accepted = cls == SWV_OBJECT3D || cls == SWV_MATERIAL;
      break;
    case SWVT_MESH:
      accepted = cls == SWV_OBJECT3D || cls == SWV_TRANSFORMABLE || cls == SWV_NODE || cls == SWV_MESH;
      break;
    case SWVT_MORPHINGMESH:
      accepted = cls == SWV_OBJECT3D || cls == SWV_TRANSFORMABLE || cls == SWV_NODE || cls == SWV_MESH || cls == SWV_MORPHINGMESH;
      break;
    case SWVT_SKINNEDMESH:
      accepted = cls == SWV_OBJECT3D || cls == SWV_TRANSFORMABLE || cls == SWV_NODE || cls == SWV_MESH || cls == SWV_SKINNEDMESH;
      break;
    case SWVT_TEXTURE2D:
      accepted = cls == SWV_OBJECT3D || cls == SWV_TRANSFORMABLE || cls == SWV_TEXTURE2D;
      break;
    case SWVT_SPRITE3D:
      accepted = cls == SWV_OBJECT3D || cls == SWV_TRANSFORMABLE || cls == SWV_NODE || cls == SWV_SPRITE3D;
      break;
    case SWVT_KEYFRAMESEQUENCE:
      accepted = cls == SWV_OBJECT3D || cls == SWV_KEYFRAMESEQUENCE;
      break;
    case SWVT_VERTEXARRAY:
      accepted = cls == SWV_OBJECT3D || cls == SWV_VERTEXARRAY;
      break;
    case SWVT_VERTEXBUFFER:
      accepted = cls == SWV_OBJECT3D || cls == SWV_VERTEXBUFFER;
      break;
    case SWVT_WORLD:
      accepted = cls == SWV_OBJECT3D || cls == SWV_TRANSFORMABLE || cls == SWV_NODE || cls == SWV_GROUP || cls == SWV_WORLD;
      break;
    case SWVT_DEPTHIMAGE:
      accepted = cls == SWV_OBJECT3D || cls == SWV_IMAGE2D || cls == SWV_DEPTHIMAGE;
      break;
    case SWVT_GRAPHICS3D:
      accepted = cls == SWV_GRAPHICS3D;
      break;
    case SWVT_RAYINTERSECTION:
      accepted = cls == SWV_RAYINTERSECTION;
      break;
    case SWVT_TRANSFORM:
      accepted = cls == SWV_TRANSFORM;
      break;
    case SWVT_LOADER:
      accepted = cls == SWV_LOADER;
      break;
    default:
      accepted = 0;
      break;
    }
    if (accepted) {
      result = SUCCESS;
      *ppo = (void *)po;
      swvObj_AddRef(po);
    }
  }
  return result;
}

/* ==== 0x01012294  (file offset 0x12294)  swvObj_Release ============================================== */
/* Shared slot 1 (Release) of every engine object interface: a Loader (the native object's getType,
   its engine vtable +4, gives 28, SWVT_LOADER) first releases the interface its wrapper keeps at +0x0c,
   when there is one; then the native object is released (swv_NativeRelease), the wrapper's refs (+8)
   dropped (the wrapper freed at 0, helper_free) and the ISwerve object released (ISwerve_Release); returns
   the wrapper's new count. Evidence: 0x01012294 - 0x010122ec (`ldr r0, [r0, #4]` / `ldr r1, [r0]` / `ldr
   r2, [r1, #4]` / `blx`, the call given po->pNative in r0, which Ghidra had dropped; `cmp r0, #0x1c`, `ldr
   r0, [r4, #0xc]` / `blne` 0x01012294, `subs r5, r0, #1` / `bleq` 0x010398d0, `mov r0, r5`). */
uint32 swvObj_Release(ISwerveObject *po)
{
  ISwerveObject *inner;
  uint32 refs;

  /* engine virtual call, slot +0x4: the native object's getType */
  if (((RootInterface *)po->pNative)->getType() == SWVT_LOADER) {
    inner = *(ISwerveObject **)((uint8 *)po + 0xc);
    if (inner != NULL)
      swvObj_Release(inner);
  }
  swv_NativeRelease((RootInterface *)po->pNative);
  refs = --po->m_nRefs;
  if (refs == 0)
    operator delete(po);
  ISwerve_Release(swv_GetSwerveObject());
  return refs;
}

/* ==== 0x010130AC  (file offset 0x130AC)  swv_EngineStartup =========================================== */
/* GUESS: name. Starts the engine: AEEClsCreateInstance's step for the ISwerve (1 success, 0 failure). The
   engine state (swv_types.h, the engine state): 0x3c bytes (helper_malloc), all zero but +0x14, -1; when
   it is given, stored as the global (swv_SetGlobal00) and its error handling made
   (swvEngineState_InitErrorHandling). Then, inside an error frame (swv_TryPush / swv_setjmp / swv_TryArm
   ... swv_TryPop): the shared identity matrix at the engine state's +0x20 (swv_New(0x44),
   swv_Matrix4ConstructIdentity with 0x3f in r1, which it does not read); the shared default transform
   components at +0x1c (swv_New(0x70): the translation 0, the scale 1, 1, 1 at +0xc, the orientation
   quaternion (0, 0, 0, 1) at +0x18, at +0x28 the identity matrix, at +0x2c its composite matrix set to the
   identity with the classification word +0x6c 0x20; an object starts pointing to them and copies them on
   its first change, swvTransformable_Construct / swvTransformable_SetTransformValue); then the type
   factory table (swvFactoryTable_Create). The scale and the matrix pointer are stored whether or not
   swv_New gave the object (the binary does not test it there; swv_New throws instead of returning NULL).
   When the frame catches an error, its code goes to the engine state's +0x24 and the engine is torn down
   (swv_EngineShutdown), 0; it is torn down too, 0, without memory or error handling. Ghidra had made it
   undefined4. Evidence: 0x010130ac - 0x01013210 (`sub sp, sp, #0x88`, `mov r0, #0x3c` / `bl 0x0102cbfc`,
   the zero stores and `mvn r2, #0` / `str r2, [r0, #0x14]`, `bl 0x0102ece8` / `bl 0x010127a4` / `cmp r0,
   #0` / `bne`, `bl 0x01026380` / `mov r0, #0`, `mov r0, sp` / `bl 0x01025e98` / `bl 0x01000500` / `movs
   r4, r0` / `bne`, `bl 0x0100500c`, `mov r0, #0x44` / `bl 0x0102cc00` / `movne r1, #0x3f` / `blne
   0x01029620`, `str r4, [r0, #0x20]`, `mov r0, #0x70` / `bl 0x0102cc00` / `beq 0x010131c4`, the stores,
   `add r0, r4, #0x2c` / `bl 0x01012568`, `str r4, [r0, #0x1c]`, `bl 0x010098fc`, `bl 0x01026298`, the
   catch `str r4, [r0, #0x24]` / `bl 0x01026380` / `mov r5, #0`). Verified against the binary under
   emulation (unicorn, callees stubbed): 1,500 cases, the same. */
int32 swv_EngineStartup()
{
  uint8 frame[0x88];
  uint32 *engine = (uint32 *)operator new(0x3c);
  Matrix4 *matrix;
  uint32 *transform;
  int32 ready = 0;
  int32 result = 1;
  int32 error;

  if (engine != NULL) {
    engine[0] = 0;
    engine[1] = 0;
    engine[2] = 0;
    engine[3] = 0;
    engine[4] = 0;
    engine[10] = 0;
    engine[11] = 0;
    engine[5] = 0xffffffff;
    engine[12] = 0;
    engine[6] = 0;
    engine[7] = 0;
    engine[8] = 0;
    engine[9] = 0;
    engine[14] = 0;
    engine[13] = 0;
    swv_SetGlobal00((uint32)engine);
    ready = EngineState::initErrorHandling() != NULL;
  }
  if (!ready) {
    swv_EngineShutdown();
    return 0;
  }
  error = swv_setjmp((uint32 *)swv::tryPush((ErrorFrame *)frame));
  if (error == 0) {
    swv::tryArm((ErrorFrame *)frame);
    matrix = (Matrix4 *)(operator new(0x44));
    if (matrix != NULL)
      swv::matrix4ConstructIdentity(matrix);
    swv::engineState()->identityMatrix = matrix;
    transform = (uint32 *)operator new(0x70);
    if (transform != NULL) {
      transform[0] = 0;
      transform[1] = 0;
      transform[2] = 0;
      transform[3] = 0;
      transform[4] = 0;
      transform[5] = 0;
      transform[6] = 0;
      transform[7] = 0;
      transform[9] = 0x3f800000;
      transform[8] = 0;
      transform[0x1b] = 0x20;
    }
    transform[3] = 0x3f800000;
    transform[4] = 0x3f800000;
    transform[5] = 0x3f800000;
    transform[10] = (uint32)(swv::engineState()->identityMatrix);
    swv::matrix4SetIdentity((Matrix4 *)(transform + 0xb));
    swv::engineState()->sharedDefaultTransform = (TransformComponents *)transform;
    FactoryTable::create();
    swv::tryPop();
  }
  else {
    swv::engineState()->inflateError = error;
    swv_EngineShutdown();
    result = 0;
  }
  return result;
}

/* ==== 0x01019F28  (file offset 0x19F28)  swv_NativeRelease =========================================== */
/* GUESS: name. Drops a native engine object's reference count (+4) and, at zero, a tail jump to its
   virtual destructor (vtbl slot +0, the object and 1) unless the object is NULL (tested after the count is
   written). Evidence: 0x01019f28 - 0x01019f50 (`subs r1, r1, #1` / `str r1, [r0, #4]` / `bxne lr`, `cmp
   r0, #0`, `ldrne r1, [r0]` / `ldrne r2, [r1]` / `addne r2, r2, r1`, `movne r1, #1` / `bxne r2`). */
void swv_NativeRelease(RootInterface *object)
{
  int32 refs = object->refCount - 1;

  object->refCount = refs;
  if (refs == 0 && object != NULL) {
    /* engine virtual call, slot +0x0: one of the 65 functions the static engine vtables put there (by
       the object's class); slot 0 is the destructor */
    delete object;
  }
}

/* ==== 0x010202E4  (file offset 0x202E4)  swv_Graphics3D_bindTarget =================================== */
/* Native Graphics3D bindTarget, called by IGraphics3D_BindTarget (0x0102ff38) with the target's cx, cy,
   pitch, pixels and viewport, and by swvGraphics3D_BindBitmapValue (the viewport the whole target). GUESS:
   name from JSR-184 and the arguments. Sets the target's rectangle (+0x0c / +0x10 = 0, +0x14 / +0x18 the
   width and height), +0x1c the pitch, +0x20 the pixels, and +0x84, +0x88, +0x8c, +0x90 = 0 (no alpha
   plane; swvGraphics3D_BindImageValue sets them for an Image2D); then swvGraphics3D_SetClip(x, y, dx, dy)
   and swvGraphics3D_BindTargetDefaults (a tail jump; Ghidra had pasted its code in: the viewport's width
   and height clamped to 1 .. 1024, then swvGraphics3D_SetTargetHintsValue and
   swvGraphics3D_SetViewportValue). Differs from 1.1 (Graphics3D.bindTarget): the target is a raw RGB565
   bitmap, not a Graphics; the clip (swvGraphics3D_SetClip) and the viewport are the x, y, dx, dy given
   (the spec: the target's clipping rectangle), the viewport's width and height clamped to 1 .. 1024 where
   the spec throws -1301 (IllegalArgumentException) above maxViewportWidth / maxViewportHeight; no -1300
   (IllegalStateException) when a target is already bound. Evidence: 0x010202e4 - 0x01020358 (`stmib sp,
   {r0, r1, r2}` / `ldmia sp, {r1, r2, r3, r12}` / `stmia r9, ...` the rectangle, the `str`s of +0x84 ..
   +0x90, `str r7, [sp]` / `bl 0x01020b64` with r1 x, r2 y, r3 dx and dy on the stack, `mov r0, r4` / `b
   0x0101d864`). */
void swv_Graphics3D_bindTarget(Graphics3D *graphics, int32 width, int32 height, int32 pitch, void *pixels, int32 x, int32 y, int32 dx, int32 dy)
{
  int32 *target = (int32 * ) & graphics->field_0c;

  target[0] = 0;
  target[1] = 0;
  target[2] = width;
  target[3] = height;
  graphics->field_84 = 0;
  graphics->field_20 = (uint16 *)pixels;
  graphics->targetPitch = pitch;
  graphics->field_88 = 0;
  graphics->field_8c = 0;
  graphics->field_90 = 0;
  graphics->setClip(x, y, dx, dy);
  graphics->bindTargetDefaults();   /* the binary: a tail jump */
}

/* ==== 0x01024788  (file offset 0x24788)  ISwerve_AddRef ============================================== */
/* ISwerve vtbl[0]: ++m_nRefs (+4), the new count returned. Vtable built by swv_NewSwerve. Evidence:
   0x01024788 - 0x01024798 (`ldr r0, [r0, #4]` / `add r0, r0, #1` / `str r0, [r1, #4]`). */
uint32 ISwerve_AddRef(ISwerve *po)
{
  return ++po->m_nRefs;
}

/* ==== 0x0102479C  (file offset 0x2479C)  ISwerve_CreateObject ======================================== */
/* ISwerve vtbl[4]: creates a new engine object of class cls (SwerveClassId) into *ppObj, by its
   swv_Create_<Class> constructor (each called with ppObj, its result returned). NULL ppObj -> 14
   (EBADPARM). Unknown or abstract class (0, 11 IndexBuffer, 18 Node, 19 Object3D, 27 Transformable,
   anything else) -> *ppObj = 0, returns 1. Classes 1-31 are JSR-184 classes (alphabetical numbering,
   proven by swvObj_QueryInterface); 100/101 are Swerve extensions. kh.mod uses 8 (Graphics3D), 21
   (RayIntersection), 26 (Transform). Called GetObject in earlier notes. po is not read. The binary's
   switch: equality tests and two jump tables (classes 0 - 15 and 17 - 25), each case a `bl` to the
   constructor. Evidence: 0x0102479c - 0x01024974 (`movs r0, r2` / `moveq r0, #0xe`, `mov r2, #1`, `cmp r1,
   #0xf` / `addls pc, pc, r1, lsl #2`, `sub r1, r1, #0x11` / `cmp r1, #8` / `addls pc`, the `bl` to
   0x0102cdfc .. 0x0103d18c, `mov r1, #0` / `str r1, [r0]`, `mov r0, r2`). */
int ISwerve_CreateObject(ISwerve *po, SwerveClassId cls, void **ppObj)
{
  int result = 0xe;

  if (ppObj != NULL) {
    switch (cls) {
    case SWV_ANIMATIONCONTROLLER:
      result = swv_Create_AnimationController(ppObj);
      break;
    case SWV_ANIMATIONTRACK:
      result = swv_Create_AnimationTrack(ppObj);
      break;
    case SWV_APPEARANCE:
      result = swv_Create_Appearance(ppObj);
      break;
    case SWV_BACKGROUND:
      result = swv_Create_Background(ppObj);
      break;
    case SWV_CAMERA:
      result = swv_Create_Camera(ppObj);
      break;
    case SWV_COMPOSITINGMODE:
      result = swv_Create_CompositingMode(ppObj);
      break;
    case SWV_FOG:
      result = swv_Create_Fog(ppObj);
      break;
    case SWV_GRAPHICS3D:
      result = swv_Create_Graphics3D(ppObj);
      break;
    case SWV_GROUP:
      result = swv_Create_Group(ppObj);
      break;
    case SWV_IMAGE2D:
      result = swv_Create_Image2D(ppObj);
      break;
    case SWV_KEYFRAMESEQUENCE:
      result = swv_Create_KeyframeSequence(ppObj);
      break;
    case SWV_LIGHT:
      result = swv_Create_Light(ppObj);
      break;
    case SWV_LOADER:
      result = swv_Create_Loader(ppObj);
      break;
    case SWV_MATERIAL:
      result = swv_Create_Material(ppObj);
      break;
    case SWV_MESH:
      result = swv_Create_Mesh(ppObj);
      break;
    case SWV_MORPHINGMESH:
      result = swv_Create_MorphingMesh(ppObj);
      break;
    case SWV_POLYGONMODE:
      result = swv_Create_PolygonMode(ppObj);
      break;
    case SWV_RAYINTERSECTION:
      result = swv_Create_RayIntersection(ppObj);
      break;
    case SWV_SKINNEDMESH:
      result = swv_Create_SkinnedMesh(ppObj);
      break;
    case SWV_SPRITE3D:
      result = swv_Create_Sprite3D(ppObj);
      break;
    case SWV_DEPTHIMAGE:
      result = swv_Create_DepthImage(ppObj);
      break;
    case SWV_TEXTURE2D:
      result = swv_Create_Texture2D(ppObj);
      break;
    case SWV_TRANSFORM:
      result = swv_Create_Transform(ppObj);
      break;
    case SWV_TRIANGLESTRIPARRAY:
      result = swv_Create_TriangleStripArray(ppObj);
      break;
    case SWV_VERTEXARRAY:
      result = swv_Create_VertexArray(ppObj);
      break;
    case SWV_VERTEXBUFFER:
      result = swv_Create_VertexBuffer(ppObj);
      break;
    case SWV_WORLD:
      result = swv_Create_World(ppObj);
      break;
    case SWV_EXT100:
      result = swv_Create_Ext100(ppObj);
      break;
    case SWV_EXT101:
      result = swv_Create_Ext101(ppObj);
      break;
    default:
      *ppObj = NULL;
      result = 1;
      break;
    }
  }
  return result;
}

/* ==== 0x01024978  (file offset 0x24978)  ISwerve_Release ============================================= */
/* ISwerve vtbl[1]: on the last reference tears the engine down (swv_EngineShutdown,
   swv_RestoreSectionCaching), restores the applet's pFreeAppData (+0x1c) from
   SwerveGlobals->pfnSavedFreeAppData (+0xc), frees the 29 cached vtables, the cache and the globals
   (helper_free, the one at 0x010398d0), releases IShell and IModule, frees itself; returns the new count
   (0 then). Evidence: 0x01024978 - 0x01024a14 (`subs r0, r0, #1` / `str r0, [r5, #4]` / `ldmiane`, the
   GetAppInstance `blx r0` through the helper table, `ldr r1, [r0, #0x20]` / `ldr r1, [r1, #0xc]` / `str
   r1, [r0, #0x1c]`, `add r6, r0, #0x74` and the `bcc` loop, the Release slot +4 `blx` on +8 and +0xc, `mov
   r0, #0`). */
uint32 ISwerve_Release(ISwerve *po)
{
  uint32 refs = --po->m_nRefs;

  if (refs == 0) {
    uint8 *applet;
    void **vtbl;
    void **end;

    swv_EngineShutdown();
    swv_RestoreSectionCaching();
    applet = (uint8 *)(*g_pHelperFuncs->GetAppInstance)();
    *(void **)(applet + 0x1c) = (*(SwerveGlobals **)(applet + 0x20))->pfnSavedFreeAppData;
    vtbl = swv_GetVtblCache();
    end = vtbl + 0x1d;
    do {
      operator delete(*vtbl);
      vtbl++;
    } while (vtbl < end);
    operator delete(swv_GetVtblCache());
    operator delete(swv_GetGlobals());
    po->m_pIShell->Release();
    po->m_pIModule->Release();
    operator delete(po);
  }
  return refs;
}

/* ==== 0x01024A1C  (file offset 0x24A1C)  ISwerve_GetPixelFormat ====================================== */
void ISwerve_GetPixelFormat(ISwerve *po, SwervePixelFormat *pFmt)
{
                    /* ISwerve vtbl[3]: writes an RGB565 descriptor {16 bpp; masks
                       0xF800/0x07E0/0x001F; shifts 11/5/0; widths 5/6/5} (SwervePixelFormat). */
  pFmt->nBitsPerPixel = 0x10;
  pFmt->maskR = 0xf800;
  pFmt->maskG = 0x7e0;
  pFmt->maskB = 0x1f;
  pFmt->shiftR = 0xb;
  pFmt->shiftG = 5;
  pFmt->shiftB = 0;
  pFmt->bitsR = 5;
  pFmt->bitsG = 6;
  pFmt->bitsB = 5;
  return;
}

/* ==== 0x01024A68  (file offset 0x24A68)  ISwerve_GetVersion ========================================== */
void ISwerve_GetVersion(ISwerve *po, SwerveVersion *pVer)
{
                    /* ISwerve vtbl[2]: writes {2, 1, 0, 0x16c, 1} = version 2.1.0.364, the version
                       in swv21brew's MIF. GUESS: meaning of the 5th word (1). */
  pVer->major = 2;
  pVer->minor = 1;
  pVer->micro = 0;
  pVer->build = 0x16c;
  pVer->field_10 = 1;
  return;
}

/* ==== 0x01026380  (file offset 0x26380)  swv_EngineShutdown ========================================== */
/* GUESS: name. Tears the engine down: the ISwerve's last Release, and swv_EngineStartup when its start-up
   fails. Destroys the engine state's pick record, pick state, alignment trackers and type factory table
   (swvEngineState_DestroyPickRecord, _DestroyPickState, _DestroyAlignmentTrackers, _DestroyFactoryTable);
   frees its +0x20 (the 0x44-byte matrix the start-up makes) and +0x1c (the 0x70-byte object the start-up
   makes) when set (helper_free's third entry, 0x01029910) and clears both; undoes the error handling
   (swvEngineState_FreeErrorHandling); and, with an engine state, destroys it (swvEngineState_Destroy,
   deleting 1) and clears the global (swv_SetGlobal00(0)). The engine state is read once, before the error
   handling goes. Evidence: 0x01026380 - 0x010263e4 (`bl 0x01026310`, `bl 0x010262b0`, `bl 0x01026348`, `bl
   0x01009cb0`, `bl 0x0102f464` / `movs r4, r0` / `beq`, `ldr r0, [r4, #0x20]` / `cmp r0, #0` / `blne
   0x01029910` / `str r5, [r4, #0x20]`, the same for +0x1c, `bl 0x010262e8`, `cmp r4, #0` / `beq`, `mov r1,
   #1` / `bl 0x01029994`, `mov r0, #0` / `bl 0x0102ece8`). Verified against the binary under emulation
   (unicorn, callees stubbed): 7,500 cases with the others of its round, the same. */
void swv_EngineShutdown()
{
  EngineState *engine;

  EngineState::destroyPickRecord();
  EngineState::destroyPickState();
  EngineState::destroyAlignmentTrackers();
  EngineState::destroyFactoryTable();
  engine = swv_GetGlobal00();
  if (engine != NULL) {
    if (engine->identityMatrix != NULL)
      operator delete(engine->identityMatrix);
    engine->identityMatrix = NULL;
    if (engine->sharedDefaultTransform != NULL)
      operator delete(engine->sharedDefaultTransform);
    engine->sharedDefaultTransform = NULL;
  }
  EngineState::freeErrorHandling();
  if (engine != NULL) {
    delete engine;
    swv_SetGlobal00(0);
  }
}

/* ==== 0x0102CDFC  (file offset 0x2CDFC)  swv_Create_AnimationController ============================== */
/* Constructor for class 1 (AnimationController): ISwerve_CreateObject(po, 1, ppObj) lands here with ppObj
   in r0. Creates the native object inside an error frame and wraps it with swv_WrapObject. Class id from
   ISwerve_CreateObject's switch (0x0102479c); class name from the JSR-184 alphabetical numbering proven by
   swvObj_QueryInterface's hierarchy table (see swv_types.h SwerveClassId). swvFactory_New(1) makes the
   native object of internal object type 1 (SwerveObjectType). Evidence: 0x0102cdfc - 0x0102ce58 (the
   0x88-byte frame, `sub sp, sp, #0x88`, passed in r0 to swv_TryPush and its result to swv_setjmp, `cmp r0,
   #0` / `bne`; on 0 swv_TryArm(frame), `mov r0, #0x1` / `bl` swvFactory_New, `addne r0, r0, #4` (the
   object's +4 part, the one swv_WrapObject takes), `mov r1, r4` ppObj, the result kept over swv_TryPop;
   else swv_ErrorToResult(r0, the swv_setjmp result). Ghidra had dropped the swv_TryPush and
   swv_ErrorToResult arguments.) */
int32 swv_Create_AnimationController(void **ppObj)
{
  int32 result;
  Object3D *native;
  ErrorFrame frame;

  result = swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    native = swv::factoryNew(1);
    result = swv_WrapObject(native, (ISwerveObject **)ppObj);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x0102CEE4  (file offset 0x2CEE4)  swv_InitVtbl_AnimationController ============================ */
void swv_InitVtbl_AnimationController(void **pVtbl)
{
                    /* Fills the per-class slots (from +0xC, slot 3 on) of the AnimationController
                       BREW vtable (0x6c bytes = 27 slots incl. the 3 shared ones). Called once by
                       swv_WrapObject for internal object type 1 (SwerveObjectType); class from
                       swvObj_QueryInterface's table. Slot names: kh_types.h
                       SwerveAnimationControllerVtbl. */
  swv_InitVtbl_Object3D(pVtbl);   /* Ghidra had dropped pVtbl */
  pVtbl[0x12] = (void *)(uint32)api::AnimationController_GetWeight;
  pVtbl[0x13] = (void *)(uint32)api::AnimationController_SetWeight;
  pVtbl[0x14] = (void *)(uint32)api::AnimationController_GetActiveIntervalStart;
  pVtbl[0x15] = (void *)(uint32)api::AnimationController_GetActiveIntervalEnd;
  pVtbl[0x16] = (void *)(uint32)api::AnimationController_GetSpeed;
  pVtbl[0x17] = (void *)(uint32)api::AnimationController_SetActiveInterval;
  pVtbl[0x18] = (void *)(uint32)api::AnimationController_GetPosition;
  pVtbl[0x19] = (void *)(uint32)api::AnimationController_SetPosition;
  pVtbl[0x1a] = (void *)(uint32)api::AnimationController_SetSpeed;
  return;
}

/* ==== 0x0102D160  (file offset 0x2D160)  swv_Create_AnimationTrack =================================== */
/* Constructor for class 2 (AnimationTrack): ISwerve_CreateObject(po, 2, ppObj) lands here with ppObj in
   r0. Creates the native object inside an error frame and wraps it with swv_WrapObject. Class id from
   ISwerve_CreateObject's switch (0x0102479c); class name from the JSR-184 alphabetical numbering proven by
   swvObj_QueryInterface's hierarchy table (see swv_types.h SwerveClassId). swvFactory_New(2) makes the
   native object of internal object type 2 (SwerveObjectType). Evidence: 0x0102d160 - 0x0102d1bc (the
   0x88-byte frame, `sub sp, sp, #0x88`, passed in r0 to swv_TryPush and its result to swv_setjmp, `cmp r0,
   #0` / `bne`; on 0 swv_TryArm(frame), `mov r0, #0x2` / `bl` swvFactory_New, `addne r0, r0, #4` (the
   object's +4 part, the one swv_WrapObject takes), `mov r1, r4` ppObj, the result kept over swv_TryPop;
   else swv_ErrorToResult(r0, the swv_setjmp result). Ghidra had dropped the swv_TryPush and
   swv_ErrorToResult arguments.) */
int32 swv_Create_AnimationTrack(void **ppObj)
{
  int32 result;
  Object3D *native;
  ErrorFrame frame;

  result = swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    native = swv::factoryNew(2);
    result = swv_WrapObject(native, (ISwerveObject **)ppObj);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x0102D2B0  (file offset 0x2D2B0)  swv_InitVtbl_AnimationTrack ================================= */
void swv_InitVtbl_AnimationTrack(void **pVtbl)
{
                    /* Fills the per-class slots (from +0xC, slot 3 on) of the AnimationTrack BREW
                       vtable (0x5c bytes = 23 slots incl. the 3 shared ones). Called once by
                       swv_WrapObject for internal object type 2 (SwerveObjectType); class from
                       swvObj_QueryInterface's table. Slots 18 - 22: swvAnimationTrack_Init,
                       GetController, SetController, GetKeyframeSequence, GetTargetProperty
                       (JSR-184 1.1, AnimationTrack). */
  /* Ghidra had dropped the argument (r0 = pVtbl at 0x0102d2b8) */
  swv_InitVtbl_Object3D(pVtbl);
  pVtbl[0x12] = (void *)(uint32)api::AnimationTrack_Init;
  pVtbl[0x13] = (void *)(uint32)api::AnimationTrack_GetController;
  pVtbl[0x14] = (void *)(uint32)api::AnimationTrack_SetController;
  pVtbl[0x15] = (void *)(uint32)api::AnimationTrack_GetKeyframeSequence;
  pVtbl[0x16] = (void *)(uint32)api::AnimationTrack_GetTargetProperty;
  return;
}

/* ==== 0x0102D3CC  (file offset 0x2D3CC)  swv_Create_Appearance ======================================= */
/* Constructor for class 3 (Appearance): ISwerve_CreateObject(po, 3, ppObj) lands here with ppObj in r0.
   Creates the native object inside an error frame and wraps it with swv_WrapObject. Class id from
   ISwerve_CreateObject's switch (0x0102479c); class name from the JSR-184 alphabetical numbering proven by
   swvObj_QueryInterface's hierarchy table (see swv_types.h SwerveClassId). swvFactory_New(3) makes the
   native object of internal object type 3 (SwerveObjectType). Evidence: 0x0102d3cc - 0x0102d428 (the
   0x88-byte frame, `sub sp, sp, #0x88`, passed in r0 to swv_TryPush and its result to swv_setjmp, `cmp r0,
   #0` / `bne`; on 0 swv_TryArm(frame), `mov r0, #0x3` / `bl` swvFactory_New, `addne r0, r0, #4` (the
   object's +4 part, the one swv_WrapObject takes), `mov r1, r4` ppObj, the result kept over swv_TryPop;
   else swv_ErrorToResult(r0, the swv_setjmp result). Ghidra had dropped the swv_TryPush and
   swv_ErrorToResult arguments.) */
int32 swv_Create_Appearance(void **ppObj)
{
  int32 result;
  Object3D *native;
  ErrorFrame frame;

  result = swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    native = swv::factoryNew(3);
    result = swv_WrapObject(native, (ISwerveObject **)ppObj);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x0102D678  (file offset 0x2D678)  swv_InitVtbl_Appearance ===================================== */
void swv_InitVtbl_Appearance(void **pVtbl)
{
                    /* Fills the per-class slots (from +0xC, slot 3 on) of the Appearance BREW
                       vtable (0x78 bytes = 30 slots incl. the 3 shared ones). Called once by
                       swv_WrapObject for internal object type 3 (SwerveObjectType); class from
                       swvObj_QueryInterface's table. Slots 18 - 29, each getter then its setter
                       (JSR-184 1.1, Appearance): layer, material, fog, compositing mode, polygon
                       mode, texture (swvAppearance_GetLayer .. swvAppearance_SetTexture). */
  /* Ghidra had dropped the argument (r0 = pVtbl at 0x0102d680) */
  swv_InitVtbl_Object3D(pVtbl);
  pVtbl[0x12] = (void *)(uint32)api::Appearance_GetLayer;
  pVtbl[0x13] = (void *)(uint32)api::Appearance_SetLayer;
  pVtbl[0x14] = (void *)(uint32)api::Appearance_GetMaterial;
  pVtbl[0x15] = (void *)(uint32)api::Appearance_SetMaterial;
  pVtbl[0x16] = (void *)(uint32)api::Appearance_GetFog;
  pVtbl[0x17] = (void *)(uint32)api::Appearance_SetFog;
  pVtbl[0x18] = (void *)(uint32)api::Appearance_GetCompositingMode;
  pVtbl[0x19] = (void *)(uint32)api::Appearance_SetCompositingMode;
  pVtbl[0x1a] = (void *)(uint32)api::Appearance_GetPolygonMode;
  pVtbl[0x1b] = (void *)(uint32)api::Appearance_SetPolygonMode;
  pVtbl[0x1c] = (void *)(uint32)api::Appearance_GetTexture;
  pVtbl[0x1d] = (void *)(uint32)api::Appearance_SetTexture;
  return;
}

/* ==== 0x0102D8AC  (file offset 0x2D8AC)  swv_Create_Ext100 =========================================== */
/* Constructor for class 100 (Ext100): ISwerve_CreateObject(po, 100, ppObj) lands here with ppObj in r0.
   Not a JSR-184 class (JSR-184 1.1's 30 classes are ids 1 - 31, swv_types.h SwerveClassId): a Swerve
   extension, the SWVARC archive (swvArchive_Open; swv_types.h SWV_EXT100). Unlike the JSR-184 classes it
   uses no error frame and no native object: *ppObj = NULL; the class's vtable is built once (helper_malloc
   0x18, through its thunk 0x0102cbf8) and kept in the vtable cache's [0x1b]: Ext100Vtbl (GUESS: name), 0
   swvExt_AddRef, 1 swvExt_Release, 2 swvArchive_EnumInit, 3 swvArchive_EnumNext, 4 swvArchive_Open, 5
   swvArchive_OpenEntry; then the 0x18-byte SwvExtObject is allocated, the ISwerve object AddRef'd (the
   reference swvExt_Release drops), the object zeroed, its vtable set and its count made 1, and *ppObj =
   it. Returns 0, or 2 (ENOMEMORY) when an allocation fails. Evidence: 0x0102d8ac - 0x0102d974 (`str r0,
   [r6]` with 0, `ldr r4, [r0, #0x6c]` / `cmp r4, #0`, the six PC-relative `str`, `str r4, [r5, #0x6c]`,
   `mov r0, #2`, `bl 0x01039938` / `bl 0x01024788`, `bl 0x01039df0` with 0 and 0x18, `ldr` / `add #1` /
   `str` +4, `str r5, [r6]`). */
int32 swv_Create_Ext100(void **ppObj)
{
  int32 result = 2;
  void **cache;
  void **vtbl;
  ExtObject *object;

  *ppObj = NULL;
  cache = swv_GetVtblCache();
  vtbl = (void **)cache[0x1b];
  if (vtbl == NULL) {
    vtbl = (void **)operator new(0x18);
    if (vtbl != NULL) {
      vtbl[0] = (void *)(uint32) & ExtObject::addRef;
      vtbl[1] = (void *)(uint32) & ExtObject::release;
      vtbl[2] = (void *)(uint32) & ExtObject::enumInit;
      vtbl[3] = (void *)(uint32) & ExtObject::enumNext;
      vtbl[4] = (void *)(uint32) & ExtObject::open;
      vtbl[5] = (void *)(uint32) & ExtObject::openEntry;
      cache[0x1b] = (void *)vtbl;
    }
  }
  if (vtbl != NULL) {
    object = (ExtObject *)((ExtObject *)operator new(0x18));
    if (object != NULL) {
      ISwerve_AddRef(swv_GetSwerveObject());
      memset(object, 0, 0x18);
      object->pvt = (const void *)vtbl;
      object->m_nRefs++;
      *ppObj = (void *)object;
      result = 0;
    }
  }
  return result;
}

/* ==== 0x0102D990  (file offset 0x2D990)  swv_Create_Ext101 =========================================== */
/* Constructor for class 101 (Ext101): ISwerve_CreateObject(po, 101, ppObj) lands here with ppObj in r0;
   swvArchive_OpenEntry calls it too. Not a JSR-184 class (JSR-184 1.1's 30 classes are ids 1 - 31,
   swv_types.h SwerveClassId): a Swerve extension, one SWVARC archive entry's stream (swvArchiveEntry_Read;
   swv_types.h SWV_EXT101). As swv_Create_Ext100: no error frame; *ppObj = NULL; the vtable built once (0xc
   bytes) in the vtable cache's [0x1c]: Ext101Vtbl (GUESS: name), 0 swvExt_AddRef, 1 swvExt_Release, 2
   swvArchiveEntry_Read; the 0x1c-byte SwvExtObject allocated, the ISwerve object AddRef'd, the object
   zeroed, its vtable set, its count made 1, *ppObj = it. Returns 0, or 2 (ENOMEMORY). Evidence: 0x0102d990
   - 0x0102da34 (`ldr r4, [r0, #0x70]`, `mov r0, #0xc` / `bl 0x0102cbf8`, the three PC-relative `str`, `str
   r4, [r5, #0x70]`, `mov r0, #0x1c`, `bl 0x01039938` / `bl 0x01024788`, `bl 0x01039df0`, `ldr` / `add #1`
   / `str` +4, `str r5, [r6]`). */
int32 swv_Create_Ext101(void **ppObj)
{
  int32 result = 2;
  void **cache;
  void **vtbl;
  ExtObject *object;

  *ppObj = NULL;
  cache = swv_GetVtblCache();
  vtbl = (void **)cache[0x1c];
  if (vtbl == NULL) {
    vtbl = (void **)operator new(0xc);
    if (vtbl != NULL) {
      vtbl[0] = (void *)(uint32) & ExtObject::addRef;
      vtbl[1] = (void *)(uint32) & ExtObject::release;
      vtbl[2] = (void *)(uint32) & ExtObject::read;
      cache[0x1c] = (void *)vtbl;
    }
  }
  if (vtbl != NULL) {
    object = (ExtObject *)((ExtObject *)operator new(0x1c));
    if (object != NULL) {
      ISwerve_AddRef(swv_GetSwerveObject());
      memset(object, 0, 0x1c);
      object->pvt = (const void *)vtbl;
      object->m_nRefs++;
      *ppObj = (void *)object;
      result = 0;
    }
  }
  return result;
}

/* ==== 0x0102DA7C  (file offset 0x2DA7C)  swv_Create_Background ======================================= */
/* Constructor for class 4 (Background): ISwerve_CreateObject(po, 4, ppObj) lands here with ppObj in r0.
   Creates the native object inside an error frame and wraps it with swv_WrapObject. Class id from
   ISwerve_CreateObject's switch (0x0102479c); class name from the JSR-184 alphabetical numbering proven by
   swvObj_QueryInterface's hierarchy table (see swv_types.h SwerveClassId). swvFactory_New(4) makes the
   native object of internal object type 4 (SwerveObjectType). Evidence: 0x0102da7c - 0x0102dad8 (the
   0x88-byte frame, `sub sp, sp, #0x88`, passed in r0 to swv_TryPush and its result to swv_setjmp, `cmp r0,
   #0` / `bne`; on 0 swv_TryArm(frame), `mov r0, #0x4` / `bl` swvFactory_New, `addne r0, r0, #4` (the
   object's +4 part, the one swv_WrapObject takes), `mov r1, r4` ppObj, the result kept over swv_TryPop;
   else swv_ErrorToResult(r0, the swv_setjmp result). Ghidra had dropped the swv_TryPush and
   swv_ErrorToResult arguments.) */
int32 swv_Create_Background(void **ppObj)
{
  int32 result;
  Object3D *native;
  ErrorFrame frame;

  result = swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    native = swv::factoryNew(4);
    result = swv_WrapObject(native, (ISwerveObject **)ppObj);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x0102DC40  (file offset 0x2DC40)  swv_InitVtbl_Background ===================================== */
void swv_InitVtbl_Background(void **pVtbl)
{
                    /* Fills the per-class slots (from +0xC, slot 3 on) of the Background BREW
                       vtable (0x88 bytes = 34 slots incl. the 3 shared ones). Called once by
                       swv_WrapObject for internal object type 4 (SwerveObjectType); class from
                       swvObj_QueryInterface's table. Slots 18 - 33 (JSR-184 1.1, Background):
                       colour, image, image modes, crop, the clear enables, setImageMode, setCrop
                       (swvBackground_GetColor .. swvBackground_SetCrop). */
  /* Ghidra had dropped the argument (r0 = pVtbl at 0x0102dc48) */
  swv_InitVtbl_Object3D(pVtbl);
  pVtbl[0x12] = (void *)(uint32)api::Background_GetColor;
  pVtbl[0x13] = (void *)(uint32)api::Background_SetColor;
  pVtbl[0x14] = (void *)(uint32)api::Background_GetImage;
  pVtbl[0x15] = (void *)(uint32)api::Background_SetImage;
  pVtbl[0x16] = (void *)(uint32)api::Background_GetImageModeX;
  pVtbl[0x17] = (void *)(uint32)api::Background_GetImageModeY;
  pVtbl[0x18] = (void *)(uint32)api::Background_GetCropX;
  pVtbl[0x19] = (void *)(uint32)api::Background_GetCropY;
  pVtbl[0x1a] = (void *)(uint32)api::Background_GetCropWidth;
  pVtbl[0x1b] = (void *)(uint32)api::Background_GetCropHeight;
  pVtbl[0x1c] = (void *)(uint32)api::Background_IsColorClearEnabled;
  pVtbl[0x1d] = (void *)(uint32)api::Background_SetColorClearEnable;
  pVtbl[0x1e] = (void *)(uint32)api::Background_IsDepthClearEnabled;
  pVtbl[0x1f] = (void *)(uint32)api::Background_SetDepthClearEnable;
  pVtbl[0x20] = (void *)(uint32)api::Background_SetImageMode;
  pVtbl[0x21] = (void *)(uint32)api::Background_SetCrop;
  return;
}

/* ==== 0x0102E00C  (file offset 0x2E00C)  swv_Create_Camera =========================================== */
/* Constructor for class 5 (Camera): ISwerve_CreateObject(po, 5, ppObj) lands here with ppObj in r0.
   Creates the native object inside an error frame and wraps it with swv_WrapObject. Class id from
   ISwerve_CreateObject's switch (0x0102479c); class name from the JSR-184 alphabetical numbering proven by
   swvObj_QueryInterface's hierarchy table (see swv_types.h SwerveClassId). swvFactory_New(5) makes the
   native object of internal object type 5 (SwerveObjectType). Evidence: 0x0102e00c - 0x0102e068 (the
   0x88-byte frame, `sub sp, sp, #0x88`, passed in r0 to swv_TryPush and its result to swv_setjmp, `cmp r0,
   #0` / `bne`; on 0 swv_TryArm(frame), `mov r0, #0x5` / `bl` swvFactory_New, `addne r0, r0, #4` (the
   object's +4 part, the one swv_WrapObject takes), `mov r1, r4` ppObj, the result kept over swv_TryPop;
   else swv_ErrorToResult(r0, the swv_setjmp result). Ghidra had dropped the swv_TryPush and
   swv_ErrorToResult arguments.) */
int32 swv_Create_Camera(void **ppObj)
{
  int32 result;
  Object3D *native;
  ErrorFrame frame;

  result = swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    native = swv::factoryNew(5);
    result = swv_WrapObject(native, (ISwerveObject **)ppObj);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x0102E150  (file offset 0x2E150)  swv_InitVtbl_Camera ========================================= */
void swv_InitVtbl_Camera(void **pVtbl)
{
                    /* Fills the per-class slots (from +0xC, slot 3 on) of the Camera BREW vtable
                       (0xc0 bytes = 48 slots incl. the 3 shared ones). Called once by
                       swv_WrapObject for internal object type 5 (SwerveObjectType); class from
                       swvObj_QueryInterface's table. Slots 43 - 47 (pVtbl[0x2b] - [0x2f]): the
                       JSR-184 1.1 Camera projection methods, getProjection(float[]),
                       getProjection(Transform), setGeneric, setParallel, setPerspective
                       (swvCamera_GetProjectionParams .. swvCamera_SetPerspective; the setters check
                       as the spec, setGeneric also refuses a singular matrix). */
  swv_InitVtbl_Node(pVtbl);   /* Ghidra had dropped pVtbl */
  pVtbl[0x2b] = (void *)(uint32)api::Camera_GetProjectionParams;
  pVtbl[0x2c] = (void *)(uint32)api::Camera_GetProjectionTransform;
  pVtbl[0x2d] = (void *)(uint32)api::Camera_SetGeneric;
  pVtbl[0x2e] = (void *)(uint32)api::Camera_SetParallel;
  pVtbl[0x2f] = (void *)(uint32)api::Camera_SetPerspective;
  return;
}

/* ==== 0x0102E44C  (file offset 0x2E44C)  swv_Create_CompositingMode ================================== */
/* Constructor for class 6 (CompositingMode): ISwerve_CreateObject(po, 6, ppObj) lands here with ppObj in
   r0. Creates the native object inside an error frame and wraps it with swv_WrapObject. Class id from
   ISwerve_CreateObject's switch (0x0102479c); class name from the JSR-184 alphabetical numbering proven by
   swvObj_QueryInterface's hierarchy table (see swv_types.h SwerveClassId). swvFactory_New(6) makes the
   native object of internal object type 6 (SwerveObjectType). Evidence: 0x0102e44c - 0x0102e4a8 (the
   0x88-byte frame, `sub sp, sp, #0x88`, passed in r0 to swv_TryPush and its result to swv_setjmp, `cmp r0,
   #0` / `bne`; on 0 swv_TryArm(frame), `mov r0, #0x6` / `bl` swvFactory_New, `addne r0, r0, #4` (the
   object's +4 part, the one swv_WrapObject takes), `mov r1, r4` ppObj, the result kept over swv_TryPop;
   else swv_ErrorToResult(r0, the swv_setjmp result). Ghidra had dropped the swv_TryPush and
   swv_ErrorToResult arguments.) */
int32 swv_Create_CompositingMode(void **ppObj)
{
  int32 result;
  Object3D *native;
  ErrorFrame frame;

  result = swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    native = swv::factoryNew(6);
    result = swv_WrapObject(native, (ISwerveObject **)ppObj);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x0102E50C  (file offset 0x2E50C)  swv_InitVtbl_CompositingMode ================================ */
void swv_InitVtbl_CompositingMode(void **pVtbl)
{
                    /* Fills the per-class slots (from +0xC, slot 3 on) of the CompositingMode BREW
                       vtable (0x84 bytes = 33 slots incl. the 3 shared ones). Called once by
                       swv_WrapObject for internal object type 6 (SwerveObjectType); class from
                       swvObj_QueryInterface's table. Slots 18 - 32 (JSR-184 1.1, CompositingMode):
                       alpha threshold, blending, the colour / alpha / depth write and depth test
                       enables, the depth offset (swvCompositingMode_GetAlphaThreshold ..
                       swvCompositingMode_SetDepthOffset). */
  /* Ghidra had dropped the argument (r0 = pVtbl at 0x0102e514) */
  swv_InitVtbl_Object3D(pVtbl);
  pVtbl[0x12] = (void *)(uint32)api::CompositingMode_GetAlphaThreshold;
  pVtbl[0x13] = (void *)(uint32)api::CompositingMode_SetAlphaThreshold;
  pVtbl[0x14] = (void *)(uint32)api::CompositingMode_GetBlending;
  pVtbl[0x15] = (void *)(uint32)api::CompositingMode_SetBlending;
  pVtbl[0x16] = (void *)(uint32)api::CompositingMode_IsColorWriteEnabled;
  pVtbl[0x17] = (void *)(uint32)api::CompositingMode_SetColorWriteEnable;
  pVtbl[0x18] = (void *)(uint32)api::CompositingMode_IsAlphaWriteEnabled;
  pVtbl[0x19] = (void *)(uint32)api::CompositingMode_SetAlphaWriteEnable;
  pVtbl[0x1a] = (void *)(uint32)api::CompositingMode_IsDepthWriteEnabled;
  pVtbl[0x1b] = (void *)(uint32)api::CompositingMode_SetDepthWriteEnable;
  pVtbl[0x1c] = (void *)(uint32)api::CompositingMode_IsDepthTestEnabled;
  pVtbl[0x1d] = (void *)(uint32)api::CompositingMode_SetDepthTestEnable;
  pVtbl[0x1e] = (void *)(uint32)api::CompositingMode_GetDepthOffsetFactor;
  pVtbl[0x1f] = (void *)(uint32)api::CompositingMode_GetDepthOffsetUnits;
  pVtbl[0x20] = (void *)(uint32)api::CompositingMode_SetDepthOffset;
  return;
}

/* ==== 0x0102E9E0  (file offset 0x2E9E0)  swv_Create_Fog ============================================== */
/* Constructor for class 7 (Fog): ISwerve_CreateObject(po, 7, ppObj) lands here with ppObj in r0. Creates
   the native object inside an error frame and wraps it with swv_WrapObject. Class id from
   ISwerve_CreateObject's switch (0x0102479c); class name from the JSR-184 alphabetical numbering proven by
   swvObj_QueryInterface's hierarchy table (see swv_types.h SwerveClassId). swvFactory_New(7) makes the
   native object of internal object type 7 (SwerveObjectType). Evidence: 0x0102e9e0 - 0x0102ea3c (the
   0x88-byte frame, `sub sp, sp, #0x88`, passed in r0 to swv_TryPush and its result to swv_setjmp, `cmp r0,
   #0` / `bne`; on 0 swv_TryArm(frame), `mov r0, #0x7` / `bl` swvFactory_New, `addne r0, r0, #4` (the
   object's +4 part, the one swv_WrapObject takes), `mov r1, r4` ppObj, the result kept over swv_TryPop;
   else swv_ErrorToResult(r0, the swv_setjmp result). Ghidra had dropped the swv_TryPush and
   swv_ErrorToResult arguments.) */
int32 swv_Create_Fog(void **ppObj)
{
  int32 result;
  Object3D *native;
  ErrorFrame frame;

  result = swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    native = swv::factoryNew(7);
    result = swv_WrapObject(native, (ISwerveObject **)ppObj);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x0102EABC  (file offset 0x2EABC)  swv_InitVtbl_Fog ============================================ */
void swv_InitVtbl_Fog(void **pVtbl)
{
                    /* Fills the per-class slots (from +0xC, slot 3 on) of the Fog BREW vtable (0x6c
                       bytes = 27 slots incl. the 3 shared ones). Called once by swv_WrapObject for
                       internal object type 7 (SwerveObjectType); class from swvObj_QueryInterface's
                       table. Slots 18 - 26 (pVtbl[0x12] - [0x1a]): the JSR-184 1.1 Fog accessors, get /
                       set of the colour, density and mode, get of the near and far distances, setLinear
                       (swvFog_GetColor .. swvFog_SetLinear; the setters check as the spec). */
  swv_InitVtbl_Object3D(pVtbl);   /* Ghidra had dropped pVtbl */
  pVtbl[0x12] = (void *)(uint32)api::Fog_GetColor;
  pVtbl[0x13] = (void *)(uint32)api::Fog_SetColor;
  pVtbl[0x14] = (void *)(uint32)api::Fog_GetDensity;
  pVtbl[0x15] = (void *)(uint32)api::Fog_SetDensity;
  pVtbl[0x16] = (void *)(uint32)api::Fog_GetMode;
  pVtbl[0x17] = (void *)(uint32)api::Fog_SetMode;
  pVtbl[0x18] = (void *)(uint32)api::Fog_GetNearDistance;
  pVtbl[0x19] = (void *)(uint32)api::Fog_GetFarDistance;
  pVtbl[0x1a] = (void *)(uint32)api::Fog_SetLinear;
  return;
}

/* ==== 0x0102F904  (file offset 0x2F904)  swv_Create_Graphics3D ======================================= */
/* Constructor for class 8 (Graphics3D): ISwerve_CreateObject(po, 8, ppObj) lands here with ppObj in r0.
   Creates the native object inside an error frame and wraps it with swv_WrapObject. Class id from
   ISwerve_CreateObject's switch (0x0102479c); class name from the JSR-184 alphabetical numbering proven by
   swvObj_QueryInterface's hierarchy table (see swv_types.h SwerveClassId). Evidence: 0x0102f904 -
   0x0102f95c (the 0x88-byte frame, `sub sp, sp, #0x88`, passed in r0 to swv_TryPush and its result to
   swv_setjmp, `cmp r0, #0` / `bne`; on 0 swv_TryArm(frame), `bl` swv_Graphics3D_New, `addne r0, r0, #4`
   (the object's +4 part, the one swv_WrapObject takes), `mov r1, r4` ppObj, the result kept over
   swv_TryPop; else swv_ErrorToResult(r0, the swv_setjmp result). Ghidra had dropped the swv_TryPush and
   swv_ErrorToResult arguments.) */
int32 swv_Create_Graphics3D(void **ppObj)
{
  int32 result;
  Graphics3D *native;
  ErrorFrame frame;

  result = swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    native = swv_Graphics3D_New();
    result = swv_WrapObject(native, (ISwerveObject **)ppObj);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x0102FA30  (file offset 0x2FA30)  swv_InitVtbl_Graphics3D ===================================== */
void swv_InitVtbl_Graphics3D(void **pVtbl)
{
                    /* Fills the per-class slots (from +0xC, slot 3 on) of the Graphics3D BREW
                       vtable (0x5c bytes = 23 slots incl. the 3 shared ones). Called once by
                       swv_WrapObject for internal object type 25 (SwerveObjectType); class from
                       swvObj_QueryInterface's table. Slot names in IGraphics3DVtbl (swv_types.h). */
  pVtbl[3] = (void *)(uint32)api::Graphics3D_GetTargetWidth;
  pVtbl[4] = (void *)(uint32)api::Graphics3D_GetTargetHeight;
  pVtbl[5] = (void *)(uint32)api::Graphics3D_GetTargetPitch;
  pVtbl[6] = (void *)(uint32)api::Graphics3D_GetTargetPixels;
  pVtbl[7] = (void *)(uint32)api::Graphics3D_BindBitmap;
  pVtbl[8] = (void *)(uint32)IGraphics3D_BindTarget;
  pVtbl[9] = (void *)(uint32)api::Graphics3D_BindImage;
  pVtbl[10] = (void *)(uint32)api::Graphics3D_SetTargetPixels;
  pVtbl[0xb] = (void *)(uint32)api::Graphics3D_SetTargetHints;
  pVtbl[0xc] = (void *)(uint32)api::Graphics3D_SetViewport;
  pVtbl[0xd] = (void *)(uint32)api::Graphics3D_SetDepthRange;
  pVtbl[0xe] = (void *)(uint32)api::Graphics3D_Clear;
  pVtbl[0xf] = (void *)(uint32)api::Graphics3D_RenderSubmesh;
  pVtbl[0x10] = (void *)(uint32)api::Graphics3D_RenderNode;
  pVtbl[0x11] = (void *)(uint32)api::Graphics3D_RenderWorld;
  pVtbl[0x12] = (void *)(uint32)api::Graphics3D_SetCamera;
  pVtbl[0x13] = (void *)(uint32)api::Graphics3D_SetLight;
  pVtbl[0x14] = (void *)(uint32)api::Graphics3D_AddLight;
  pVtbl[0x15] = (void *)(uint32)api::Graphics3D_ResetLights;
  pVtbl[0x16] = (void *)(uint32)api::Graphics3D_GetProperty;
  return;
}

/* ==== 0x0102FF38  (file offset 0x2FF38)  IGraphics3D_BindTarget ====================================== */
/* Graphics3D interface slot 8 (+0x20): BindTarget(po, cx, cy, nPitch, pBits, x, y, dx, dy) inside an
   error frame, forwarding to swv_Graphics3D_bindTarget on the native object (po->pNative, +4, less 4);
   returns 0, or on an error its result code (swv_ErrorToResult). kh_OnAppStart calls it with the screen
   IDIB. GUESS: name (JSR-184 1.1, Graphics3D.bindTarget, for a raw bitmap; how it differs from 1.1 is
   at swv_Graphics3D_bindTarget). Evidence: 0x0102ff38 - 0x0102ffb4 (r0 - r3 pushed, `ldmia r9, {r5 -
   r9}` the five stack arguments, `stmia sp, {r5 - r9}` / `bl 0x010202e4` with r1 cx, r2 cy, r3
   nPitch, r4 the result). */
int IGraphics3D_BindTarget(IGraphics3D *po, uint16 cx, uint16 cy, int nPitch, void *pBits, int x, int y, int dx, int dy)
{
  int result = 0;
  int32 error;
  ErrorFrame frame;
  Graphics3D *graphics;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    graphics = static_cast<Graphics3D *>((RootInterface *)po->pNative);
    swv_Graphics3D_bindTarget(graphics, cx, cy, nPitch, pBits, x, y, dx, dy);
    swv::tryPop();
  }
  else
    result = (int)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103028C  (file offset 0x3028C)  swv_Create_Group ============================================ */
/* Constructor for class 9 (Group): ISwerve_CreateObject(po, 9, ppObj) lands here with ppObj in r0. Creates
   the native object inside an error frame and wraps it with swv_WrapObject. Class id from
   ISwerve_CreateObject's switch (0x0102479c); class name from the JSR-184 alphabetical numbering proven by
   swvObj_QueryInterface's hierarchy table (see swv_types.h SwerveClassId). swvFactory_New(9) makes the
   native object of internal object type 9 (SwerveObjectType). Evidence: 0x0103028c - 0x010302e8 (the
   0x88-byte frame, `sub sp, sp, #0x88`, passed in r0 to swv_TryPush and its result to swv_setjmp, `cmp r0,
   #0` / `bne`; on 0 swv_TryArm(frame), `mov r0, #0x9` / `bl` swvFactory_New, `addne r0, r0, #4` (the
   object's +4 part, the one swv_WrapObject takes), `mov r1, r4` ppObj, the result kept over swv_TryPop;
   else swv_ErrorToResult(r0, the swv_setjmp result). Ghidra had dropped the swv_TryPush and
   swv_ErrorToResult arguments.) */
int32 swv_Create_Group(void **ppObj)
{
  int32 result;
  Object3D *native;
  ErrorFrame frame;

  result = swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    native = swv::factoryNew(9);
    result = swv_WrapObject(native, (ISwerveObject **)ppObj);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x01030380  (file offset 0x30380)  swv_InitVtbl_Group ========================================== */
void swv_InitVtbl_Group(void **pVtbl)
{
                    /* Fills the per-class slots (from +0xC, slot 3 on) of the Group BREW vtable
                       (0xc4 bytes = 49 slots incl. the 3 shared ones). Called once by
                       swv_WrapObject for internal object type 9 (SwerveObjectType); class from
                       swvObj_QueryInterface's table. Slot names: kh_types.h SwerveGroupVtbl. */
  swv_InitVtbl_Node(pVtbl);   /* Ghidra had dropped pVtbl */
  pVtbl[0x2b] = (void *)(uint32)api::Group_GetChildCount;
  pVtbl[0x2c] = (void *)(uint32)api::Group_GetChild;
  pVtbl[0x2d] = (void *)(uint32)api::Group_AddChild;
  pVtbl[0x2e] = (void *)(uint32)api::Group_RemoveChild;
  pVtbl[0x2f] = (void *)(uint32)api::Group_PickRay;
  pVtbl[0x30] = (void *)(uint32)api::Group_PickCamera;
  return;
}

/* ==== 0x01030A4C  (file offset 0x30A4C)  swv_Create_Image2D ========================================== */
/* Constructor for class 10 (Image2D): ISwerve_CreateObject(po, 10, ppObj) lands here with ppObj in r0.
   Creates the native object inside an error frame and wraps it with swv_WrapObject. Class id from
   ISwerve_CreateObject's switch (0x0102479c); class name from the JSR-184 alphabetical numbering proven by
   swvObj_QueryInterface's hierarchy table (see swv_types.h SwerveClassId). swvFactory_New(10) makes the
   native object of internal object type 10 (SwerveObjectType). Evidence: 0x01030a4c - 0x01030aa8 (the
   0x88-byte frame, `sub sp, sp, #0x88`, passed in r0 to swv_TryPush and its result to swv_setjmp, `cmp r0,
   #0` / `bne`; on 0 swv_TryArm(frame), `mov r0, #0xa` / `bl` swvFactory_New, `addne r0, r0, #4` (the
   object's +4 part, the one swv_WrapObject takes), `mov r1, r4` ppObj, the result kept over swv_TryPop;
   else swv_ErrorToResult(r0, the swv_setjmp result). Ghidra had dropped the swv_TryPush and
   swv_ErrorToResult arguments.) */
int32 swv_Create_Image2D(void **ppObj)
{
  int32 result;
  Object3D *native;
  ErrorFrame frame;

  result = swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    native = swv::factoryNew(10);
    result = swv_WrapObject(native, (ISwerveObject **)ppObj);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x01030B84  (file offset 0x30B84)  swv_InitVtbl_Image2D ======================================== */
void swv_InitVtbl_Image2D(void **pVtbl)
{
                    /* Fills the per-class slots (from +0xC, slot 3 on) of the Image2D BREW vtable
                       (0x78 bytes = 30 slots incl. the 3 shared ones). Called once by
                       swv_WrapObject for internal object type 10 (SwerveObjectType); class from
                       swvObj_QueryInterface's table. Slots 20 - 28: swvImage2D_InitEmpty,
                       swvImage2D_InitEmptyEx, swvImage2D_GetFormat,
                       swvImage2D_GetWidth, swvImage2D_GetHeight, swvImage2D_GetPixels,
                       swvImage2D_GetPalette, swvImage2D_GetAlphaPlane, swvImage2D_IsMutable. */
  swv_InitVtbl_Object3D(pVtbl);   /* Ghidra had dropped pVtbl */
  pVtbl[0x12] = (void *)(uint32)api::Image2D_InitFromPixels;
  pVtbl[0x13] = (void *)(uint32)api::Image2D_InitFromPalette;
  pVtbl[0x14] = (void *)(uint32)api::Image2D_InitEmpty;
  pVtbl[0x15] = (void *)(uint32)api::Image2D_InitEmptyEx;
  pVtbl[0x16] = (void *)(uint32)api::Image2D_GetFormat;
  pVtbl[0x17] = (void *)(uint32)api::Image2D_GetWidth;
  pVtbl[0x18] = (void *)(uint32)api::Image2D_GetHeight;
  pVtbl[0x19] = (void *)(uint32)api::Image2D_GetPixels;
  pVtbl[0x1a] = (void *)(uint32)api::Image2D_GetPalette;
  pVtbl[0x1b] = (void *)(uint32)api::Image2D_GetAlphaPlane;
  pVtbl[0x1c] = (void *)(uint32)api::Image2D_IsMutable;
  pVtbl[0x1d] = (void *)(uint32)api::Image2D_Set;
  return;
}

/* ==== 0x01032A60  (file offset 0x32A60)  swv_Create_KeyframeSequence ================================= */
/* Constructor for class 12 (KeyframeSequence): ISwerve_CreateObject(po, 12, ppObj) lands here with ppObj
   in r0. Creates the native object inside an error frame and wraps it with swv_WrapObject. Class id from
   ISwerve_CreateObject's switch (0x0102479c); class name from the JSR-184 alphabetical numbering proven by
   swvObj_QueryInterface's hierarchy table (see swv_types.h SwerveClassId). swvFactory_New(19) makes the
   native object of internal object type 19 (SwerveObjectType). Evidence: 0x01032a60 - 0x01032abc (the
   0x88-byte frame, `sub sp, sp, #0x88`, passed in r0 to swv_TryPush and its result to swv_setjmp, `cmp r0,
   #0` / `bne`; on 0 swv_TryArm(frame), `mov r0, #0x13` / `bl` swvFactory_New, `addne r0, r0, #4` (the
   object's +4 part, the one swv_WrapObject takes), `mov r1, r4` ppObj, the result kept over swv_TryPop;
   else swv_ErrorToResult(r0, the swv_setjmp result). Ghidra had dropped the swv_TryPush and
   swv_ErrorToResult arguments.) */
int32 swv_Create_KeyframeSequence(void **ppObj)
{
  int32 result;
  Object3D *native;
  ErrorFrame frame;

  result = swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    native = swv::factoryNew(19);
    result = swv_WrapObject(native, (ISwerveObject **)ppObj);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x01032AF0  (file offset 0x32AF0)  swv_InitVtbl_KeyframeSequence =============================== */
void swv_InitVtbl_KeyframeSequence(void **pVtbl)
{
                    /* Fills the per-class slots (from +0xC, slot 3 on) of the KeyframeSequence BREW
                       vtable (0x64 bytes = 25 slots incl. the 3 shared ones). Called once by
                       swv_WrapObject for internal object type 19 (SwerveObjectType); class from
                       swvObj_QueryInterface's table. Slot 19 is JSR-184 1.1, KeyframeSequence.getDuration
                       (swvKeyframeSequence_GetDuration), slot 21 getRepeatMode
                       (swvKeyframeSequence_GetRepeatMode), the others the constructor and the
                       setters (kh_types.h SwerveKeyframeSequenceVtbl). */
  swv_InitVtbl_Object3D(pVtbl);   /* Ghidra had dropped pVtbl */
  pVtbl[0x12] = (void *)(uint32)api::KeyframeSequence_Init;
  pVtbl[0x13] = (void *)(uint32)api::KeyframeSequence_GetDuration;
  pVtbl[0x14] = (void *)(uint32)api::KeyframeSequence_SetDuration;
  pVtbl[0x15] = (void *)(uint32)api::KeyframeSequence_GetRepeatMode;
  pVtbl[0x16] = (void *)(uint32)api::KeyframeSequence_SetRepeatMode;
  pVtbl[0x17] = (void *)(uint32)api::KeyframeSequence_SetKeyframe;
  pVtbl[0x18] = (void *)(uint32)api::KeyframeSequence_SetValidRange;
  return;
}

/* ==== 0x01032DF8  (file offset 0x32DF8)  swv_Create_Light ============================================ */
/* Constructor for class 13 (Light): ISwerve_CreateObject(po, 13, ppObj) lands here with ppObj in r0.
   Creates the native object inside an error frame and wraps it with swv_WrapObject. Class id from
   ISwerve_CreateObject's switch (0x0102479c); class name from the JSR-184 alphabetical numbering proven by
   swvObj_QueryInterface's hierarchy table (see swv_types.h SwerveClassId). swvFactory_New(12) makes the
   native object of internal object type 12 (SwerveObjectType). Evidence: 0x01032df8 - 0x01032e54 (the
   0x88-byte frame, `sub sp, sp, #0x88`, passed in r0 to swv_TryPush and its result to swv_setjmp, `cmp r0,
   #0` / `bne`; on 0 swv_TryArm(frame), `mov r0, #0xc` / `bl` swvFactory_New, `addne r0, r0, #4` (the
   object's +4 part, the one swv_WrapObject takes), `mov r1, r4` ppObj, the result kept over swv_TryPop;
   else swv_ErrorToResult(r0, the swv_setjmp result). Ghidra had dropped the swv_TryPush and
   swv_ErrorToResult arguments.) */
int32 swv_Create_Light(void **ppObj)
{
  int32 result;
  Object3D *native;
  ErrorFrame frame;

  result = swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    native = swv::factoryNew(12);
    result = swv_WrapObject(native, (ISwerveObject **)ppObj);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x01032F1C  (file offset 0x32F1C)  swv_InitVtbl_Light ========================================== */
void swv_InitVtbl_Light(void **pVtbl)
{
                    /* Fills the per-class slots (from +0xC, slot 3 on) of the Light BREW vtable
                       (0xe4 bytes = 57 slots incl. the 3 shared ones). Called once by
                       swv_WrapObject for internal object type 12 (SwerveObjectType); class from
                       swvObj_QueryInterface's table. Slots 43 - 52 (pVtbl[0x2b] - [0x34]): the
                       JSR-184 1.1 Light accessors, get / set of the mode, colour, intensity, spot angle
                       and spot exponent (swvLight_GetMode .. swvLight_SetSpotExponent; the setters
                       check as the spec); slots 53 - 56 (pVtbl[0x35] - [0x38]): the attenuation,
                       get constant / linear / quadratic and set (swvLight_GetConstantAttenuation ..
                       swvLight_SetAttenuation). */
  swv_InitVtbl_Node(pVtbl);   /* Ghidra had dropped pVtbl */
  pVtbl[0x2b] = (void *)(uint32)api::Light_GetMode;
  pVtbl[0x2c] = (void *)(uint32)api::Light_SetMode;
  pVtbl[0x2d] = (void *)(uint32)api::Light_GetColor;
  pVtbl[0x2e] = (void *)(uint32)api::Light_SetColor;
  pVtbl[0x2f] = (void *)(uint32)api::Light_GetIntensity;
  pVtbl[0x30] = (void *)(uint32)api::Light_SetIntensity;
  pVtbl[0x31] = (void *)(uint32)api::Light_GetSpotAngle;
  pVtbl[0x32] = (void *)(uint32)api::Light_SetSpotAngle;
  pVtbl[0x33] = (void *)(uint32)api::Light_GetSpotExponent;
  pVtbl[0x34] = (void *)(uint32)api::Light_SetSpotExponent;
  pVtbl[0x35] = (void *)(uint32)api::Light_GetConstantAttenuation;
  pVtbl[0x36] = (void *)(uint32)api::Light_GetLinearAttenuation;
  pVtbl[0x37] = (void *)(uint32)api::Light_GetQuadraticAttenuation;
  pVtbl[0x38] = (void *)(uint32)api::Light_SetAttenuation;
  return;
}

/* ==== 0x01033634  (file offset 0x33634)  swv_Create_Loader =========================================== */
/* Constructor for class 14 (Loader): ISwerve_CreateObject(po, 14, ppObj) lands here with ppObj in r0.
   Creates the native object inside an error frame and wraps it with swv_WrapObject. Class id from
   ISwerve_CreateObject's switch (0x0102479c); class name from the JSR-184 alphabetical numbering proven by
   swvObj_QueryInterface's hierarchy table (see swv_types.h SwerveClassId). Evidence: 0x01033634 -
   0x0103368c (the 0x88-byte frame, `sub sp, sp, #0x88`, passed in r0 to swv_TryPush and its result to
   swv_setjmp, `cmp r0, #0` / `bne`; on 0 swv_TryArm(frame), `bl` swvM3GReader_New, `addne r0, r0, #4` (the
   object's +4 part, the one swv_WrapObject takes), `mov r1, r4` ppObj, the result kept over swv_TryPop;
   else swv_ErrorToResult(r0, the swv_setjmp result). Ghidra had dropped the swv_TryPush and
   swv_ErrorToResult arguments.) */
int32 swv_Create_Loader(void **ppObj)
{
  int32 result;
  Loader *native;
  ErrorFrame frame;

  result = swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    native = Loader::create();
    result = swv_WrapObject(native, (ISwerveObject **)ppObj);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x01033764  (file offset 0x33764)  swv_InitVtbl_Loader ========================================= */
void swv_InitVtbl_Loader(void **pVtbl)
{
                    /* Fills the per-class slots (from +0xC, slot 3 on) of the Loader BREW vtable
                       (0x1c bytes = 7 slots incl. the 3 shared ones). Called once by swv_WrapObject
                       for internal object type 28 (SwerveObjectType); class from
                       swvObj_QueryInterface's table. Slot names: kh_types.h SwerveLoaderVtbl. */
  pVtbl[3] = (void *)(uint32)api::Loader_LoadBuffer;
  pVtbl[4] = (void *)(uint32)api::Loader_Load;
  pVtbl[5] = (void *)(uint32)api::Loader_GetObjectCount;
  pVtbl[6] = (void *)(uint32)api::Loader_GetObject;
  return;
}

/* ==== 0x010339C4  (file offset 0x339C4)  swv_Create_Material ========================================= */
/* Constructor for class 15 (Material): ISwerve_CreateObject(po, 15, ppObj) lands here with ppObj in r0.
   Creates the native object inside an error frame and wraps it with swv_WrapObject. Class id from
   ISwerve_CreateObject's switch (0x0102479c); class name from the JSR-184 alphabetical numbering proven by
   swvObj_QueryInterface's hierarchy table (see swv_types.h SwerveClassId). swvFactory_New(13) makes the
   native object of internal object type 13 (SwerveObjectType). Evidence: 0x010339c4 - 0x01033a20 (the
   0x88-byte frame, `sub sp, sp, #0x88`, passed in r0 to swv_TryPush and its result to swv_setjmp, `cmp r0,
   #0` / `bne`; on 0 swv_TryArm(frame), `mov r0, #0xd` / `bl` swvFactory_New, `addne r0, r0, #4` (the
   object's +4 part, the one swv_WrapObject takes), `mov r1, r4` ppObj, the result kept over swv_TryPop;
   else swv_ErrorToResult(r0, the swv_setjmp result). Ghidra had dropped the swv_TryPush and
   swv_ErrorToResult arguments.) */
int32 swv_Create_Material(void **ppObj)
{
  int32 result;
  Object3D *native;
  ErrorFrame frame;

  result = swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    native = swv::factoryNew(13);
    result = swv_WrapObject(native, (ISwerveObject **)ppObj);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x01033AC4  (file offset 0x33AC4)  swv_InitVtbl_Material ======================================= */
void swv_InitVtbl_Material(void **pVtbl)
{
                    /* Fills the per-class slots (from +0xC, slot 3 on) of the Material BREW vtable
                       (0x60 bytes = 24 slots incl. the 3 shared ones). Called once by
                       swv_WrapObject for internal object type 13 (SwerveObjectType); class from
                       swvObj_QueryInterface's table. Slot names: kh_types.h SwerveMaterialVtbl. */
  swv_InitVtbl_Object3D(pVtbl);   /* Ghidra had dropped pVtbl */
  pVtbl[0x12] = (void *)(uint32)api::Material_GetShininess;
  pVtbl[0x13] = (void *)(uint32)api::Material_SetShininess;
  pVtbl[0x14] = (void *)(uint32)api::Material_IsVertexColorTrackingEnabled;
  pVtbl[0x15] = (void *)(uint32)api::Material_SetVertexColorTrackingEnable;
  pVtbl[0x16] = (void *)(uint32)api::Material_GetColor;
  pVtbl[0x17] = (void *)(uint32)api::Material_SetColor;
  return;
}

/* ==== 0x01033C6C  (file offset 0x33C6C)  swv_Create_Mesh ============================================= */
/* Constructor for class 16 (Mesh): ISwerve_CreateObject(po, 16, ppObj) lands here with ppObj in r0.
   Creates the native object inside an error frame and wraps it with swv_WrapObject. Class id from
   ISwerve_CreateObject's switch (0x0102479c); class name from the JSR-184 alphabetical numbering proven by
   swvObj_QueryInterface's hierarchy table (see swv_types.h SwerveClassId). swvFactory_New(14) makes the
   native object of internal object type 14 (SwerveObjectType). Evidence: 0x01033c6c - 0x01033cc8 (the
   0x88-byte frame, `sub sp, sp, #0x88`, passed in r0 to swv_TryPush and its result to swv_setjmp, `cmp r0,
   #0` / `bne`; on 0 swv_TryArm(frame), `mov r0, #0xe` / `bl` swvFactory_New, `addne r0, r0, #4` (the
   object's +4 part, the one swv_WrapObject takes), `mov r1, r4` ppObj, the result kept over swv_TryPop;
   else swv_ErrorToResult(r0, the swv_setjmp result). Ghidra had dropped the swv_TryPush and
   swv_ErrorToResult arguments.) */
int32 swv_Create_Mesh(void **ppObj)
{
  int32 result;
  Object3D *native;
  ErrorFrame frame;

  result = swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    native = swv::factoryNew(14);
    result = swv_WrapObject(native, (ISwerveObject **)ppObj);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x01033E44  (file offset 0x33E44)  swv_InitVtbl_Mesh =========================================== */
void swv_InitVtbl_Mesh(void **pVtbl)
{
                    /* Fills the per-class slots (from +0xC, slot 3 on) of the Mesh BREW vtable
                       (0xc8 bytes = 50 slots incl. the 3 shared ones). Called once by
                       swv_WrapObject for internal object type 14 (SwerveObjectType); class from
                       swvObj_QueryInterface's table. Slot names: kh_types.h SwerveMeshVtbl. */
  swv_InitVtbl_Node(pVtbl);   /* Ghidra had dropped pVtbl */
  pVtbl[0x2b] = (void *)(uint32)api::Mesh_Init;
  pVtbl[0x2c] = (void *)(uint32)api::Mesh_InitSingle;
  pVtbl[0x2d] = (void *)(uint32)api::Mesh_GetSubmeshCount;
  pVtbl[0x2e] = (void *)(uint32)api::Mesh_GetVertexBuffer;
  pVtbl[0x2f] = (void *)(uint32)api::Mesh_GetIndexBuffer;
  pVtbl[0x30] = (void *)(uint32)api::Mesh_GetAppearance;
  pVtbl[0x31] = (void *)(uint32)api::Mesh_SetAppearance;
  return;
}

/* ==== 0x01034200  (file offset 0x34200)  swv_Create_MorphingMesh ===================================== */
/* Constructor for class 17 (MorphingMesh): ISwerve_CreateObject(po, 17, ppObj) lands here with ppObj in
   r0. Creates the native object inside an error frame and wraps it with swv_WrapObject. Class id from
   ISwerve_CreateObject's switch (0x0102479c); class name from the JSR-184 alphabetical numbering proven by
   swvObj_QueryInterface's hierarchy table (see swv_types.h SwerveClassId). swvFactory_New(15) makes the
   native object of internal object type 15 (SwerveObjectType). Evidence: 0x01034200 - 0x0103425c (the
   0x88-byte frame, `sub sp, sp, #0x88`, passed in r0 to swv_TryPush and its result to swv_setjmp, `cmp r0,
   #0` / `bne`; on 0 swv_TryArm(frame), `mov r0, #0xf` / `bl` swvFactory_New, `addne r0, r0, #4` (the
   object's +4 part, the one swv_WrapObject takes), `mov r1, r4` ppObj, the result kept over swv_TryPop;
   else swv_ErrorToResult(r0, the swv_setjmp result). Ghidra had dropped the swv_TryPush and
   swv_ErrorToResult arguments.) */
int32 swv_Create_MorphingMesh(void **ppObj)
{
  int32 result;
  Object3D *native;
  ErrorFrame frame;

  result = swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    native = swv::factoryNew(15);
    result = swv_WrapObject(native, (ISwerveObject **)ppObj);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x01034384  (file offset 0x34384)  swv_InitVtbl_MorphingMesh =================================== */
void swv_InitVtbl_MorphingMesh(void **pVtbl)
{
                    /* Fills the per-class slots (from +0xC, slot 3 on) of the MorphingMesh BREW
                       vtable (0xe0 bytes = 56 slots incl. the 3 shared ones). Called once by
                       swv_WrapObject for internal object type 15 (SwerveObjectType); class from
                       swvObj_QueryInterface's table. Slot names: kh_types.h SwerveMorphingMeshVtbl. */
  swv_InitVtbl_Mesh(pVtbl);
  pVtbl[0x32] = (void *)(uint32)api::MorphingMesh_Init;
  pVtbl[0x33] = (void *)(uint32)api::MorphingMesh_InitSingle;
  pVtbl[0x34] = (void *)(uint32)api::MorphingMesh_GetMorphTargetCount;
  pVtbl[0x35] = (void *)(uint32)api::MorphingMesh_GetMorphTarget;
  pVtbl[0x36] = (void *)(uint32)api::MorphingMesh_GetWeights;
  pVtbl[0x37] = (void *)(uint32)api::MorphingMesh_SetWeights;
  return;
}

/* ==== 0x01034A6C  (file offset 0x34A6C)  swv_InitVtbl_Node =========================================== */
/* Fills the Node slots (from +0x7c, slot 31 on) of a BREW Node vtable after the Transformable ones
   (swv_InitVtbl_Transformable with pVtbl: Ghidra had dropped it, r0 passed through); called by the
   InitVtbl functions of Group, Camera, Light, Mesh and Sprite3D with their pVtbl (r0 passed through as
   well). Slots 31 - 42 (pVtbl[0x1f] - [0x2a]): kh_types.h SwerveNodeVtbl. Evidence: 0x01034a6c -
   0x01034b08 (`mov r4, r0`, `bl 0x0103c170`, the twelve `ldr r0, [pc, #N]` / `add r0, pc, r0` / `str r0,
   [r4, #0x7c..0xa8]`). */
void swv_InitVtbl_Node(void **pVtbl)
{
  swv_InitVtbl_Transformable(pVtbl);
  pVtbl[0x1f] = (void *)(uint32)api::Node_GetParent;
  pVtbl[0x20] = (void *)(uint32)api::Node_GetAlphaFactor;
  pVtbl[0x21] = (void *)(uint32)api::Node_SetAlphaFactor;
  pVtbl[0x22] = (void *)(uint32)api::Node_IsRenderingEnabled;
  pVtbl[0x23] = (void *)(uint32)api::Node_SetRenderingEnable;
  pVtbl[0x24] = (void *)(uint32)api::Node_IsPickingEnabled;
  pVtbl[0x25] = (void *)(uint32)api::Node_SetPickingEnable;
  pVtbl[0x26] = (void *)(uint32)api::Node_GetScope;
  pVtbl[0x27] = (void *)(uint32)api::Node_SetScope;
  pVtbl[0x28] = (void *)(uint32)api::Node_GetTransformTo;
  pVtbl[0x29] = (void *)(uint32)api::Node_SetAlignment;
  pVtbl[0x2a] = (void *)(uint32)api::Node_Align;
}

/* ==== 0x0103517C  (file offset 0x3517C)  swv_InitVtbl_Object3D ======================================= */
/* GUESS: name. Fills the ISwerveObject slots every class shares, 3 - 17 (+0x0c .. +0x44: the JSR-184
   Object3D methods, kh_types.h SwerveObject3DVtbl), in the vtable pVtbl; every swv_InitVtbl_* calls it
   before its own slots (Ghidra dropped the argument at most calls). Evidence: 0x0103517c - 0x01035230 (15
   `ldr r1, [pc, ...]` / `add r1, pc, r1` / `str r1, [r0, #...]`). */
void swv_InitVtbl_Object3D(void **pVtbl)
{
  pVtbl[3] = (void *)(uint32)api::Object3D_GetUserId;
  pVtbl[4] = (void *)(uint32)api::Object3D_SetUserId;
  pVtbl[5] = (void *)(uint32)api::Object3D_GetAnimationTrackCount;
  pVtbl[6] = (void *)(uint32)api::Object3D_GetAnimationTrack;
  pVtbl[7] = (void *)(uint32)api::Object3D_AddAnimationTrack;
  pVtbl[8] = (void *)(uint32)api::Object3D_RemoveAnimationTrack;
  pVtbl[9] = (void *)(uint32)api::Object3D_Animate;
  pVtbl[10] = (void *)(uint32)api::Object3D_Find;
  pVtbl[11] = (void *)(uint32)api::Object3D_GetReferences;
  pVtbl[12] = (void *)(uint32)api::Object3D_GetUserParameter;
  pVtbl[13] = (void *)(uint32)api::Object3D_SetUserParameter;
  pVtbl[14] = (void *)(uint32)api::Object3D_ClearUserParameters;
  pVtbl[15] = (void *)(uint32)api::Object3D_GetUserParameterId;
  pVtbl[16] = (void *)(uint32)api::Object3D_GetUserParameterAt;
  pVtbl[17] = (void *)(uint32)api::Object3D_Duplicate;
}

/* ==== 0x01037F40  (file offset 0x37F40)  swv_Create_PolygonMode ====================================== */
/* Constructor for class 20 (PolygonMode): ISwerve_CreateObject(po, 20, ppObj) lands here with ppObj in r0.
   Creates the native object inside an error frame and wraps it with swv_WrapObject. Class id from
   ISwerve_CreateObject's switch (0x0102479c); class name from the JSR-184 alphabetical numbering proven by
   swvObj_QueryInterface's hierarchy table (see swv_types.h SwerveClassId). swvFactory_New(8) makes the
   native object of internal object type 8 (SwerveObjectType). Evidence: 0x01037f40 - 0x01037f9c (the
   0x88-byte frame, `sub sp, sp, #0x88`, passed in r0 to swv_TryPush and its result to swv_setjmp, `cmp r0,
   #0` / `bne`; on 0 swv_TryArm(frame), `mov r0, #0x8` / `bl` swvFactory_New, `addne r0, r0, #4` (the
   object's +4 part, the one swv_WrapObject takes), `mov r1, r4` ppObj, the result kept over swv_TryPop;
   else swv_ErrorToResult(r0, the swv_setjmp result). Ghidra had dropped the swv_TryPush and
   swv_ErrorToResult arguments.) */
int32 swv_Create_PolygonMode(void **ppObj)
{
  int32 result;
  Object3D *native;
  ErrorFrame frame;

  result = swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    native = swv::factoryNew(8);
    result = swv_WrapObject(native, (ISwerveObject **)ppObj);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x01038000  (file offset 0x38000)  swv_InitVtbl_PolygonMode ==================================== */
void swv_InitVtbl_PolygonMode(void **pVtbl)
{
                    /* Fills the per-class slots (from +0xC, slot 3 on) of the PolygonMode BREW
                       vtable (0x70 bytes = 28 slots incl. the 3 shared ones). Called once by
                       swv_WrapObject for internal object type 8 (SwerveObjectType); class from
                       swvObj_QueryInterface's table. Slot names: kh_types.h SwervePolygonModeVtbl. */
  swv_InitVtbl_Object3D(pVtbl);   /* Ghidra had dropped pVtbl */
  pVtbl[0x12] = (void *)(uint32)api::PolygonMode_GetCulling;
  pVtbl[0x13] = (void *)(uint32)api::PolygonMode_SetCulling;
  pVtbl[0x14] = (void *)(uint32)api::PolygonMode_GetShading;
  pVtbl[0x15] = (void *)(uint32)api::PolygonMode_SetShading;
  pVtbl[0x16] = (void *)(uint32)api::PolygonMode_GetWinding;
  pVtbl[0x17] = (void *)(uint32)api::PolygonMode_SetWinding;
  pVtbl[0x18] = (void *)(uint32)api::PolygonMode_SetLocalCameraLightingEnable;
  pVtbl[0x19] = (void *)(uint32)api::PolygonMode_SetPerspectiveCorrectionEnable;
  pVtbl[0x1a] = (void *)(uint32)api::PolygonMode_IsTwoSidedLightingEnabled;
  pVtbl[0x1b] = (void *)(uint32)api::PolygonMode_SetTwoSidedLightingEnable;
  return;
}

/* ==== 0x010382E0  (file offset 0x382E0)  swv_Create_RayIntersection ================================== */
/* Constructor for class 21 (RayIntersection): ISwerve_CreateObject(po, 21, ppObj) lands here with ppObj in
   r0. Creates the native object inside an error frame and wraps it with swv_WrapObject. Class id from
   ISwerve_CreateObject's switch (0x0102479c); class name from the JSR-184 alphabetical numbering proven by
   swvObj_QueryInterface's hierarchy table (see swv_types.h SwerveClassId). swvFactory_New(26) makes the
   native object of internal object type 26 (SwerveObjectType). Evidence: 0x010382e0 - 0x0103833c (the
   0x88-byte frame, `sub sp, sp, #0x88`, passed in r0 to swv_TryPush and its result to swv_setjmp, `cmp r0,
   #0` / `bne`; on 0 swv_TryArm(frame), `mov r0, #0x1a` / `bl` swvFactory_New, `addne r0, r0, #4` (the
   object's +4 part, the one swv_WrapObject takes), `mov r1, r4` ppObj, the result kept over swv_TryPop;
   else swv_ErrorToResult(r0, the swv_setjmp result). Ghidra had dropped the swv_TryPush and
   swv_ErrorToResult arguments.) */
int32 swv_Create_RayIntersection(void **ppObj)
{
  int32 result;
  Object3D *native;
  ErrorFrame frame;

  result = swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    native = swv::factoryNew(26);
    result = swv_WrapObject(native, (ISwerveObject **)ppObj);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x01038590  (file offset 0x38590)  swv_InitVtbl_RayIntersection ================================ */
void swv_InitVtbl_RayIntersection(void **pVtbl)
{
                    /* Fills the per-class slots (from +0xC, slot 3 on) of the RayIntersection BREW
                       vtable (0x30 bytes = 12 slots incl. the 3 shared ones): kh_types.h
                       SwerveRayIntersectionVtbl, JSR-184 1.1 RayIntersection's getters (getDistance,
                       getIntersected, getSubmeshIndex, getNormalX/Y/Z, getTextureS/T, getRay). Called
                       once by swv_WrapObject for internal object type 26 (SwerveObjectType); class
                       from swvObj_QueryInterface's table. */
  pVtbl[3] = (void *)(uint32)api::RayIntersection_GetDistance;
  pVtbl[4] = (void *)(uint32)api::RayIntersection_GetIntersected;
  pVtbl[5] = (void *)(uint32)api::RayIntersection_GetSubmeshIndex;
  pVtbl[6] = (void *)(uint32)api::RayIntersection_GetNormalX;
  pVtbl[7] = (void *)(uint32)api::RayIntersection_GetNormalY;
  pVtbl[8] = (void *)(uint32)api::RayIntersection_GetNormalZ;
  pVtbl[9] = (void *)(uint32)api::RayIntersection_GetTextureS;
  pVtbl[10] = (void *)(uint32)api::RayIntersection_GetTextureT;
  pVtbl[0xb] = (void *)(uint32)api::RayIntersection_GetRay;
  return;
}

/* ==== 0x01038818  (file offset 0x38818)  swv_Create_SkinnedMesh ====================================== */
/* Constructor for class 22 (SkinnedMesh): ISwerve_CreateObject(po, 22, ppObj) lands here with ppObj in r0.
   Creates the native object inside an error frame and wraps it with swv_WrapObject. Class id from
   ISwerve_CreateObject's switch (0x0102479c); class name from the JSR-184 alphabetical numbering proven by
   swvObj_QueryInterface's hierarchy table (see swv_types.h SwerveClassId). swvFactory_New(16) makes the
   native object of internal object type 16 (SwerveObjectType). Evidence: 0x01038818 - 0x01038874 (the
   0x88-byte frame, `sub sp, sp, #0x88`, passed in r0 to swv_TryPush and its result to swv_setjmp, `cmp r0,
   #0` / `bne`; on 0 swv_TryArm(frame), `mov r0, #0x10` / `bl` swvFactory_New, `addne r0, r0, #4` (the
   object's +4 part, the one swv_WrapObject takes), `mov r1, r4` ppObj, the result kept over swv_TryPop;
   else swv_ErrorToResult(r0, the swv_setjmp result). Ghidra had dropped the swv_TryPush and
   swv_ErrorToResult arguments.) */
int32 swv_Create_SkinnedMesh(void **ppObj)
{
  int32 result;
  Object3D *native;
  ErrorFrame frame;

  result = swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    native = swv::factoryNew(16);
    result = swv_WrapObject(native, (ISwerveObject **)ppObj);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x010388E4  (file offset 0x388E4)  swv_InitVtbl_SkinnedMesh ==================================== */
void swv_InitVtbl_SkinnedMesh(void **pVtbl)
{
                    /* Fills the per-class slots (from +0xC, slot 3 on) of the SkinnedMesh BREW
                       vtable (0xd8 bytes = 54 slots incl. the 3 shared ones). Called once by
                       swv_WrapObject for internal object type 16 (SwerveObjectType); class from
                       swvObj_QueryInterface's table. Slot names: kh_types.h SwerveSkinnedMeshVtbl. */
  swv_InitVtbl_Mesh(pVtbl);
  pVtbl[0x32] = (void *)(uint32)api::SkinnedMesh_Init;
  pVtbl[0x33] = (void *)(uint32)api::SkinnedMesh_InitSingle;
  pVtbl[0x34] = (void *)(uint32)api::SkinnedMesh_GetSkeleton;
  pVtbl[0x35] = (void *)(uint32)api::SkinnedMesh_AddTransform;
  return;
}

/* ==== 0x01038C2C  (file offset 0x38C2C)  swv_Create_Sprite3D ========================================= */
/* Constructor for class 23 (Sprite3D): ISwerve_CreateObject(po, 23, ppObj) lands here with ppObj in r0.
   Creates the native object inside an error frame and wraps it with swv_WrapObject. Class id from
   ISwerve_CreateObject's switch (0x0102479c); class name from the JSR-184 alphabetical numbering proven by
   swvObj_QueryInterface's hierarchy table (see swv_types.h SwerveClassId). swvFactory_New(18) makes the
   native object of internal object type 18 (SwerveObjectType). Evidence: 0x01038c2c - 0x01038c88 (the
   0x88-byte frame, `sub sp, sp, #0x88`, passed in r0 to swv_TryPush and its result to swv_setjmp, `cmp r0,
   #0` / `bne`; on 0 swv_TryArm(frame), `mov r0, #0x12` / `bl` swvFactory_New, `addne r0, r0, #4` (the
   object's +4 part, the one swv_WrapObject takes), `mov r1, r4` ppObj, the result kept over swv_TryPop;
   else swv_ErrorToResult(r0, the swv_setjmp result). Ghidra had dropped the swv_TryPush and
   swv_ErrorToResult arguments.) */
int32 swv_Create_Sprite3D(void **ppObj)
{
  int32 result;
  Object3D *native;
  ErrorFrame frame;

  result = swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    native = swv::factoryNew(18);
    result = swv_WrapObject(native, (ISwerveObject **)ppObj);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x01038DC4  (file offset 0x38DC4)  swv_InitVtbl_Sprite3D ======================================= */
void swv_InitVtbl_Sprite3D(void **pVtbl)
{
                    /* Fills the per-class slots (from +0xC, slot 3 on) of the Sprite3D BREW vtable
                       (0xd8 bytes = 54 slots incl. the 3 shared ones): the Node slots
                       (swv_InitVtbl_Node), then 43 - 53, kh_types.h SwerveSprite3DVtbl: the
                       constructor's Init, get / set of the appearance and the image, the crop
                       rectangle's getters, isScaled and setCrop (JSR-184 1.1, Sprite3D). Called once
                       by swv_WrapObject for internal object type 18 (SwerveObjectType); class from
                       swvObj_QueryInterface's table. */
  swv_InitVtbl_Node(pVtbl);   /* Ghidra had dropped pVtbl */
  pVtbl[0x2b] = (void *)(uint32)api::Sprite3D_Init;
  pVtbl[0x2c] = (void *)(uint32)api::Sprite3D_GetAppearance;
  pVtbl[0x2d] = (void *)(uint32)api::Sprite3D_SetAppearance;
  pVtbl[0x2e] = (void *)(uint32)api::Sprite3D_GetImage;
  pVtbl[0x2f] = (void *)(uint32)api::Sprite3D_SetImage;
  pVtbl[0x30] = (void *)(uint32)api::Sprite3D_GetCropHeight;
  pVtbl[0x31] = (void *)(uint32)api::Sprite3D_GetCropWidth;
  pVtbl[0x32] = (void *)(uint32)api::Sprite3D_GetCropX;
  pVtbl[0x33] = (void *)(uint32)api::Sprite3D_GetCropY;
  pVtbl[0x34] = (void *)(uint32)api::Sprite3D_IsScaled;
  pVtbl[0x35] = (void *)(uint32)api::Sprite3D_SetCrop;
  return;
}

/* ==== 0x0103927C  (file offset 0x3927C)  swv_Create_DepthImage ======================================= */
/* Constructor for class 24 (DepthImage): ISwerve_CreateObject(po, 24, ppObj) lands here with ppObj in r0.
   Creates the native object inside an error frame and wraps it with swv_WrapObject. Class id from
   ISwerve_CreateObject's switch (0x0102479c); the other ids follow JSR-184's alphabetical class order,
   proven by swvObj_QueryInterface's hierarchy table (see swv_types.h SwerveClassId). Class 24 is an
   Image2D subclass with no JSR-184 name (JSR-184 1.1 has no class between Sprite3D and Texture2D): an RGB
   image with a 16-bit depth plane (swv_types.h DepthImage; GUESS: the name). swvFactory_New(24) makes the
   native object of internal object type 24 (SwerveObjectType). Evidence: 0x0103927c - 0x010392d8 (the
   0x88-byte frame, `sub sp, sp, #0x88`, passed in r0 to swv_TryPush and its result to swv_setjmp, `cmp r0,
   #0` / `bne`; on 0 swv_TryArm(frame), `mov r0, #0x18` / `bl` swvFactory_New, `addne r0, r0, #4` (the
   object's +4 part, the one swv_WrapObject takes), `mov r1, r4` ppObj, the result kept over swv_TryPop;
   else swv_ErrorToResult(r0, the swv_setjmp result). Ghidra had dropped the swv_TryPush and
   swv_ErrorToResult arguments.) */
int32 swv_Create_DepthImage(void **ppObj)
{
  int32 result;
  Object3D *native;
  ErrorFrame frame;

  result = swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    native = swv::factoryNew(24);
    result = swv_WrapObject(native, (ISwerveObject **)ppObj);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x0103930C  (file offset 0x3930C)  swv_InitVtbl_DepthImage ===================================== */
void swv_InitVtbl_DepthImage(void **pVtbl)
{
                    /* Fills the per-class slots (from +0xC, slot 3 on) of the DepthImage BREW vtable
                       (0x90 bytes = 36 slots incl. the 3 shared ones): the Image2D slots
                       (swv_InitVtbl_Image2D), then 30 - 35, Swerve's own (GUESS: the names):
                       swvDepthImage_Init, InitEmpty, Get / SetDepthScale, Get / SetDepthOffset.
                       Called once by swv_WrapObject for internal object type 24
                       (SwerveObjectType); class from swvObj_QueryInterface's table. */
  swv_InitVtbl_Image2D(pVtbl);
  pVtbl[0x1e] = (void *)(uint32)api::DepthImage_Init;
  pVtbl[0x1f] = (void *)(uint32)api::DepthImage_InitEmpty;
  pVtbl[0x20] = (void *)(uint32)api::DepthImage_GetDepthScale;
  pVtbl[0x21] = (void *)(uint32)api::DepthImage_SetDepthScale;
  pVtbl[0x22] = (void *)(uint32)api::DepthImage_GetDepthOffset;
  pVtbl[0x23] = (void *)(uint32)api::DepthImage_SetDepthOffset;
  return;
}

/* ==== 0x010398A4  (file offset 0x398A4)  swv_CloseApplet ============================================= */
/* A routine Ghidra has no function for (swvErrorFrames_Throw reaches it by a tail jump, and Ghidra took
   it into that function's callers), written from its disassembly (0x010398a4 - 0x010398cc). GUESS: name.
   Closes the host applet: ISHELL_CloseApplet(shell, FALSE) on its shell (KHApp's AEEApplet m_pIShell,
   +0xc, of helper_GetAppInstance, read twice: once for the argument, once for the vtable; a tail jump
   through IShellVtbl +0x18), its result returned. The engine's last resort for an error thrown with no
   error frame active (swvErrorFrames_Throw). Evidence: `bl 0x01039960` / `ldr r4, [r0, #0xc]`, `bl
   0x01039960` / `ldr r0, [r0, #0xc]` / `ldr r0, [r0]` / `ldr r2, [r0, #0x18]`, `mov r1, #0`, `mov r0,
   r4` / `bx r2`. */
int32 swv_CloseApplet()
{
  IShell *shell = *(IShell **)((uint8 *)helper_GetAppInstance() + 0xc);
  IShell *again = *(IShell **)((uint8 *)helper_GetAppInstance() + 0xc);

  return again->CloseApplet(0);
}

/* ==== 0x010398E8  (file offset 0x398E8)  swv_FreeAppData ============================================= */
/* GUESS: name. The engine's replacement for the host applet's pFreeAppData (AEEApplet +0x1c, set by
   swv_NewSwerve): restores the MMU sections' caching (swv_RestoreSectionCaching), then calls the
   applet's own pFreeAppData (SwerveGlobals->pfnSavedFreeAppData) with the applet when it had one.
   Evidence: 0x010398e8 - 0x0103990c (`bl 0x0103ae48`, `ldr r0, [r4, #0x20]` / `ldr r1, [r0, #0xc]` /
   `cmp r1, #0`, `movne r0, r4` / `popne {r4, lr}` / `bxne r1`). */
void swv_FreeAppData(AEEApplet *applet)
{
  SwerveGlobals *globals;

  swv_RestoreSectionCaching();
  globals = *(SwerveGlobals **)((uint8 *)applet + 0x20);
  if (globals->pfnSavedFreeAppData != NULL)
    /* the binary: a tail jump */
    (**(void (**)(AEEApplet *))&globals->pfnSavedFreeAppData)(applet);
}

/* ==== 0x01039910  (file offset 0x39910)  swv_GetGlobal00 ============================================= */
/* Returns SwerveGlobals->field_00 (GetAppInstance()+0x20, then +0): swv_EngineState checks it is not NULL
   and uses it as the engine's state (its +0xc and +0x10 the error frame lists, +0x34 the soft-float
   status). SwerveGlobals: the host applet's GetAppInstance()+0x20, stored there by swv_NewSwerve;
   GetAppInstance is called through the helper table (`ldr r0, [r0, #0xc0]` / `blx r0`), not through
   helper_GetAppInstance. Evidence: 0x01039910 - 0x01039930 (`blx r0`, `ldr r0, [r0, #0x20]`, `ldr r0,
   [r0]`). */
EngineState *swv_GetGlobal00()
{
  uint8 *applet = (uint8 *)(*g_pHelperFuncs->GetAppInstance)();

  return (EngineState *)((*(SwerveGlobals **)(applet + 0x20))->field_00);
}

/* ==== 0x01039938  (file offset 0x39938)  swv_GetSwerveObject ========================================= */
/* Returns SwerveGlobals->pSwerve (+4): the ISwerve object. SwerveGlobals: the host applet's
   GetAppInstance()+0x20, stored there by swv_NewSwerve; GetAppInstance is called through the helper table
   (`ldr r0, [r0, #0xc0]` / `blx r0`), not through helper_GetAppInstance. Evidence: 0x01039938 - 0x01039958
   (`blx r0`, `ldr r0, [r0, #0x20]`, `ldr r0, [r0, #4]`). */
ISwerve *swv_GetSwerveObject()
{
  uint8 *applet = (uint8 *)(*g_pHelperFuncs->GetAppInstance)();

  return (*(SwerveGlobals **)(applet + 0x20))->pSwerve;
}

/* ==== 0x01039960  (file offset 0x39960)  helper_GetAppInstance ======================================= */
/* Wrapper: a tail jump to AEEHelperFuncs[48] GetAppInstance (+0xc0), its result returned. Returns the HOST
   applet (kh.mod's KHApp). Evidence: 0x01039960 - 0x01039970 (`ldr r0, [r0, #-4]` the table, `ldr r0, [r0,
   #0xc0]` / `bx r0`). */
void *helper_GetAppInstance()
{
  return (*g_pHelperFuncs->GetAppInstance)();
}

/* ==== 0x01039978  (file offset 0x39978)  swv_GetGlobals ============================================== */
/* Returns GetAppInstance()->+0x20: the engine's SwerveGlobals, stored in the host applet by swv_NewSwerve.
   GetAppInstance is called through the helper table (`ldr r0, [r0, #0xc0]` / `blx r0`). Evidence:
   0x01039978 - 0x01039994 (`blx r0`, `ldr r0, [r0, #0x20]`). */
SwerveGlobals *swv_GetGlobals()
{
  uint8 *applet = (uint8 *)(*g_pHelperFuncs->GetAppInstance)();

  return *(SwerveGlobals **)(applet + 0x20);
}

/* ==== 0x0103999C  (file offset 0x3999C)  swv_GetVtblCache ============================================ */
/* Returns SwerveGlobals->pVtblCache (+8): the per-type BREW vtables built by swv_WrapObject (29 entries,
   0x74 bytes; [0x1b] and [0x1c] the two extension classes' from swv_Create_Ext100 / swv_Create_Ext101).
   SwerveGlobals: the host applet's GetAppInstance()+0x20, stored there by swv_NewSwerve; GetAppInstance is
   called through the helper table (`ldr r0, [r0, #0xc0]` / `blx r0`), not through helper_GetAppInstance.
   Evidence: 0x0103999c - 0x010399bc (`blx r0`, `ldr r0, [r0, #0x20]`, `ldr r0, [r0, #8]`). */
void **swv_GetVtblCache()
{
  uint8 *applet = (uint8 *)(*g_pHelperFuncs->GetAppInstance)();

  return (*(SwerveGlobals **)(applet + 0x20))->pVtblCache;
}

/* ==== 0x01039DF4  (file offset 0x39DF4)  swv_NewSwerve =============================================== */
/* swv_NewSwerve - creates the ISwerve object (the class factory body for AEECLSID_SWERVE, called by
   AEEClsCreateInstance). Same shape as AEEApplet_New: GetAppInstance first (the HOST applet), 1 (EFAILED)
   without ppObj, pIShell or pIModule; allocates nSize (raised to 0x10 when below it, an unsigned compare)
   + 0x14, 5-entry vtable at +nSize (AddRef 0x01024788, Release 0x01024978, GetVersion 0x01024a68,
   GetPixelFormat 0x01024a1c, CreateObject 0x0102479c), +4 refs 1, +8 IShell*, +0xC IModule*. Allocates the
   engine globals (SwerveGlobals, 0x24 bytes, zeroed) and stores them in the HOST APPLET at
   GetAppInstance()+0x20 with pSwerve, then a zeroed 0x74-byte vtable cache at globals+8, and runs the
   engine's start-up swv_EngineStartup (1: success). On success AddRefs IShell and IModule, *ppObj = it,
   passes the globals, the object and the address of the stack word holding ppObj to
   swv_SetSectionWriteBack (the heap and stack sections made write-back cacheable; nothing in User mode),
   and replaces the applet's pFreeAppData (+0x1C) with its own clean-up (swv_FreeAppData), saving the old
   one at globals+0xC; returns 0. Otherwise frees the object, the globals and the cache (helper_free of
   NULL included; the applet keeps the freed globals) and returns 1 (no globals) or 2 (ENOMEMORY: no
   object, no cache, or the start-up failed). GUESS: name (swv_ = engine code). Evidence: 0x01039df4 -
   0x01039f94 (the `blx r0` first, `cmp r11, #0` / `cmpne r9` / `cmpne r10` / `moveq r0, #1`, `mov r8, #1`,
   `cmp r6, #0x10` / `addcc`, the five PC-relative `str`, `stmib r4, {r0, r9, r10}`, `bl 0x0100010c` twice,
   `cmp r0, #1` / `movne r8, #2` / `moveq r8, #0`, the three `bl 0x0103aed8` with r6, r4, sp, the `bl
   0x010398d0` frees of r4, r6, r7). */
int swv_NewSwerve(int16 nSize, IShell *pIShell, IModule *pIModule, ISwerve **ppObj)
{
  uint8 *applet = (uint8 *)(*g_pHelperFuncs->GetAppInstance)();
  ISwerve **savedPpObj = ppObj;
  int result = 1;
  ISwerve *po;
  ISwerveVtbl *vtbl;
  SwerveGlobals *globals;
  void **cache = NULL;

  if (ppObj != NULL && pIShell != NULL && pIModule != NULL) {
    *ppObj = NULL;
    if ((uint32)nSize < 0x10)
      nSize = (int16)(nSize + 0x10);
    po = (ISwerve *)operator new((uint32)(nSize + 0x14));
    if (po == NULL)
      result = 2;
    else {
      vtbl = (ISwerveVtbl *)((uint8 *)po + nSize);
      vtbl->AddRef = (uint32 (*)(ISwerve *))ISwerve_AddRef;
      vtbl->Release = (uint32 (*)(ISwerve *))ISwerve_Release;
      vtbl->GetVersion = (void (*)(ISwerve *,SwerveVersion *)) (uint32)ISwerve_GetVersion;
      vtbl->GetPixelFormat = (void (*)(ISwerve *,SwervePixelFormat *)) (uint32)ISwerve_GetPixelFormat;
      vtbl->CreateObject = (int (*)(ISwerve *,SwerveClassId,void **)) (uint32)ISwerve_CreateObject;
      po->pvt = vtbl;
      po->m_nRefs = 1;
      po->m_pIShell = pIShell;
      po->m_pIModule = pIModule;
      globals = (SwerveGlobals *)operator new(0x24);
      if (globals != NULL) {
        memset(globals, 0, 0x24);
        *(SwerveGlobals **)(applet + 0x20) = globals;
        globals->pSwerve = po;
        cache = (void **)operator new(0x74);
        if (cache == NULL)
          result = 2;
        else {
          memset(cache, 0, 0x74);
          (*(SwerveGlobals **)(applet + 0x20))->pVtblCache = cache;
          result = swv_EngineStartup() == 1 ? 0 : 2;
        }
      }
      if (result == 0) {
        pIShell->AddRef();
        pIModule->AddRef();
        *ppObj = po;
        swv_SetSectionWriteBack((const void *)globals);
        swv_SetSectionWriteBack((const void *)po);
        swv_SetSectionWriteBack((const void *)(&savedPpObj));
        (*(SwerveGlobals **)(applet + 0x20))->pfnSavedFreeAppData = *(void **)(applet + 0x1c);
        *(uint32 *)(applet + 0x1c) = (uint32)swv_FreeAppData;
      }
      else {
        operator delete(po);
        operator delete(globals);
        operator delete(cache);
      }
    }
  }
  return result;
}

/* ==== 0x01039FB4  (file offset 0x39FB4)  swv_WrapObject ============================================== */
/* swv_WrapObject(pNative, ppOut) - wraps an engine object as a BREW interface {vtbl, native, refs}: asks
   the native object for its type (virtual at vtbl+4, SwerveObjectType), builds that type's vtable once
   (0x1c..0xe4 bytes, swv_InitVtbl_<Class>) and caches it in SwerveGlobals->pVtblCache, then sets the 3
   shared slots (AddRef 0x01011f8c, Release 0x01012294, QueryInterface 0x01011fc4). GUESS: name. In detail:
   error -1302 (NullPointerException; swv_Throw, which does not return) for a NULL ppOut; *ppOut = NULL; a
   NULL pNative returns 0. Then, in an error frame: the type (the engine virtual call, slot +4) picks the
   cache entry (the table of swv_GetVtblCache) and the vtable's size; a missing vtable is allocated
   (swv_New), cleared (rt_memclr_w) and filled by the class's swv_InitVtbl_*. Type 0, 23 and those above 28
   return 0x1000d (GUESS: unsupported class) at once, the error frame left pushed as in the binary (no
   swv_TryPop). The type is asked again for the interface: a Loader (28) gets 0x20 bytes (cleared twice:
   rt_memclr_w, swv_memset), any other 0xc (zeroed when not NULL); {vtable, pNative, 0}, swvObj_AddRef,
   swv_SetSectionWriteBack on the wrapper (nothing in User mode), *ppOut, swv_TryPop; returns 0. On an
   error the native object's count (+4) goes up and swv_NativeRelease drops it, helper_free is given r4 as
   setjmp saved it (0: no vtable is freed) and 2 is returned. The binary has one block per type (a jump
   table); written here as one switch for the entry and size and one for the swv_InitVtbl_* call, the same
   calls in the same order. Evidence: 0x01039fb4 - 0x0103a764 (`movs r8, r1` / `bleq 0x0102f7e0`, `str sb,
   [r8]`, `mov r4, #0` / `bl 0x01025e98` / `bl 0x01000500`, `bl 0x0100500c`, `bl 0x0103999c`, `ldr r2, [r1,
   #4]` / `blx r1`, `cmp r1, #0x1c` / `addls pc, pc, r1, lsl #2` with r0 = 0x1000d, the 26 blocks (`ldr r4,
   [r5, #n]`, `bl 0x0102cc00`, `blne 0x01000130`, `bl` the init, `str r4, [r5, #n]`), the three `str` at
   0x0103a690 - 0x0103a6a8, the second `blx r1` / `cmp r0, #0x1c`, `bl 0x0100010c`, `stmne r0!, {r1, r2}`,
   `stm r5, {r4, r6, sb}`, `bl 0x01011f8c`, `bl 0x0103aed8`, `str r5, [r8]`, `bl 0x01026298`, and at
   0x0103a73c the error path, `mov r0, r4` / `bl 0x01029910`, `mov r7, #2`). */
int32 swv_WrapObject(RootInterface *pNative, ISwerveObject **ppOut)
{
  int32 result = 0;
  int32 type;
  int32 slot = 0;
  uint32 size = 0;
  void **cache;
  ISwerveObjectVtbl *pVtbl;
  ISwerveObject *po;
  ErrorFrame frame;

  if (ppOut == NULL)
    swv::throwError(SWVE_NULL_POINTER);
  *ppOut = NULL;
  if (pNative != NULL) {
    if (swv_setjmp(swv::tryPush(&frame)->env) != 0) {
      pNative->refCount += 1;
      swv_NativeRelease(pNative);
      operator delete(NULL);   /* r4 (the vtable), as swv_setjmp saved it: 0 */
      result = 2;
    }
    else {
      swv::tryArm(&frame);
      cache = swv_GetVtblCache();
      /* engine virtual call, slot +0x4: one of the 18 functions the static engine vtables put there (by
         the object's class) */
      type = pNative->getType();
      switch (type) {
      case SWVT_ANIMATIONCONTROLLER: slot = 0x00; size = 0x6c; break;
      case SWVT_ANIMATIONTRACK:      slot = 0x01; size = 0x5c; break;
      case SWVT_APPEARANCE:          slot = 0x02; size = 0x78; break;
      case SWVT_BACKGROUND:          slot = 0x03; size = 0x88; break;
      case SWVT_CAMERA:              slot = 0x04; size = 0xc0; break;
      case SWVT_COMPOSITINGMODE:     slot = 0x05; size = 0x84; break;
      case SWVT_FOG:                 slot = 0x06; size = 0x6c; break;
      case SWVT_POLYGONMODE:         slot = 0x10; size = 0x70; break;
      case SWVT_GROUP:               slot = 0x08; size = 0xc4; break;
      case SWVT_IMAGE2D:             slot = 0x09; size = 0x78; break;
      case SWVT_TRIANGLESTRIPARRAY:  slot = 0x17; size = 0x50; break;
      case SWVT_LIGHT:               slot = 0x0b; size = 0xe4; break;
      case SWVT_MATERIAL:            slot = 0x0d; size = 0x60; break;
      case SWVT_MESH:                slot = 0x0e; size = 0xc8; break;
      case SWVT_MORPHINGMESH:        slot = 0x0f; size = 0xe0; break;
      case SWVT_SKINNEDMESH:         slot = 0x12; size = 0xd8; break;
      case SWVT_TEXTURE2D:           slot = 0x15; size = 0xa8; break;
      case SWVT_SPRITE3D:            slot = 0x13; size = 0xd8; break;
      case SWVT_KEYFRAMESEQUENCE:    slot = 0x0a; size = 0x64; break;
      case SWVT_VERTEXARRAY:         slot = 0x18; size = 0x54; break;
      case SWVT_VERTEXBUFFER:        slot = 0x19; size = 0x74; break;
      case SWVT_WORLD:               slot = 0x1a; size = 0xd4; break;
      case SWVT_DEPTHIMAGE:             slot = 0x14; size = 0x90; break;
      case SWVT_GRAPHICS3D:          slot = 0x07; size = 0x5c; break;
      case SWVT_RAYINTERSECTION:     slot = 0x11; size = 0x30; break;
      case SWVT_TRANSFORM:           slot = 0x16; size = 0x44; break;
      case SWVT_LOADER:              slot = 0x0c; size = 0x1c; break;
      default:                       result = 0x0001000d; break;
      }
      if (result == 0) {
        pVtbl = (ISwerveObjectVtbl *)cache[slot];
        if (pVtbl == NULL) {
          pVtbl = (ISwerveObjectVtbl *)operator new(size);
          if (pVtbl != NULL)
            memset(pVtbl, 0, size);
          switch (type) {
          case SWVT_ANIMATIONCONTROLLER: swv_InitVtbl_AnimationController((void **)pVtbl); break;
          case SWVT_ANIMATIONTRACK:      swv_InitVtbl_AnimationTrack((void **)pVtbl); break;
          case SWVT_APPEARANCE:          swv_InitVtbl_Appearance((void **)pVtbl); break;
          case SWVT_BACKGROUND:          swv_InitVtbl_Background((void **)pVtbl); break;
          case SWVT_CAMERA:              swv_InitVtbl_Camera((void **)pVtbl); break;
          case SWVT_COMPOSITINGMODE:     swv_InitVtbl_CompositingMode((void **)pVtbl); break;
          case SWVT_FOG:                 swv_InitVtbl_Fog((void **)pVtbl); break;
          case SWVT_POLYGONMODE:         swv_InitVtbl_PolygonMode((void **)pVtbl); break;
          case SWVT_GROUP:               swv_InitVtbl_Group((void **)pVtbl); break;
          case SWVT_IMAGE2D:             swv_InitVtbl_Image2D((void **)pVtbl); break;
          case SWVT_TRIANGLESTRIPARRAY:  swv_InitVtbl_TriangleStripArray((void **)pVtbl); break;
          case SWVT_LIGHT:               swv_InitVtbl_Light((void **)pVtbl); break;
          case SWVT_MATERIAL:            swv_InitVtbl_Material((void **)pVtbl); break;
          case SWVT_MESH:                swv_InitVtbl_Mesh((void **)pVtbl); break;
          case SWVT_MORPHINGMESH:        swv_InitVtbl_MorphingMesh((void **)pVtbl); break;
          case SWVT_SKINNEDMESH:         swv_InitVtbl_SkinnedMesh((void **)pVtbl); break;
          case SWVT_TEXTURE2D:           swv_InitVtbl_Texture2D((void **)pVtbl); break;
          case SWVT_SPRITE3D:            swv_InitVtbl_Sprite3D((void **)pVtbl); break;
          case SWVT_KEYFRAMESEQUENCE:    swv_InitVtbl_KeyframeSequence((void **)pVtbl); break;
          case SWVT_VERTEXARRAY:         swv_InitVtbl_VertexArray((void **)pVtbl); break;
          case SWVT_VERTEXBUFFER:        swv_InitVtbl_VertexBuffer((void **)pVtbl); break;
          case SWVT_WORLD:               swv_InitVtbl_World((void **)pVtbl); break;
          case SWVT_DEPTHIMAGE:          swv_InitVtbl_DepthImage((void **)pVtbl); break;
          case SWVT_GRAPHICS3D:          swv_InitVtbl_Graphics3D((void **)pVtbl); break;
          case SWVT_RAYINTERSECTION:     swv_InitVtbl_RayIntersection((void **)pVtbl); break;
          case SWVT_TRANSFORM:           swv_InitVtbl_Transform((void **)pVtbl); break;
          default:                       swv_InitVtbl_Loader((void **)pVtbl); break;
          }
          cache[slot] = (void *)pVtbl;
        }
        pVtbl->AddRef = (uint32 (*)(ISwerveObject *))swvObj_AddRef;
        pVtbl->Release = (uint32 (*)(ISwerveObject *))swvObj_Release;
        pVtbl->QueryInterface = (int (*)(ISwerveObject *,SwerveClassId,void **)) (uint32)swvObj_QueryInterface;
        /* the engine virtual call again, slot +0x4 */
        if (pNative->getType() == SWVT_LOADER) {
          po = (ISwerveObject *)operator new(0x20);
          if (po != NULL)
            memset(po, 0, 0x20);
          memset(po, 0, 0x20);
        }
        else {
          po = (ISwerveObject *)operator new(0xc);
          if (po != NULL) {
            po->pvt = NULL;
            po->pNative = NULL;
            po->m_nRefs = 0;
          }
        }
        po->pvt = pVtbl;
        po->pNative = pNative;
        po->m_nRefs = 0;
        swvObj_AddRef(po);
        swv_SetSectionWriteBack((const void *)po);
        *ppOut = po;
        swv::tryPop();
      }
    }
  }
  return result;
}

/* ==== 0x0103AE48  (file offset 0x3AE48)  swv_RestoreSectionCaching =================================== */
/* GUESS: name. Undoes swv_SetSectionWriteBack: in a privileged mode, in System mode with every domain
   manager and the data cache cleaned, writes each descriptor saved in
   SwerveGlobals->savedSectionDescriptors (up to the first empty of the 5 slots) back into the MMU
   first-level table at its own section (descriptor >> 20: an identity mapping), invalidates the data TLB
   and clears the slot. Called on the engine's teardown, by ISwerve_Release and swv_FreeAppData. In User
   mode, as khvcemu runs, it does nothing. Evidence: 0x0103ae48 - 0x0103aed4 (`mrs r4, apsr` / `tst r4,
   #0xf`, `ldr r0, [r0, #0xc0]` / `blx r0` / `ldr r0, [r0, #0x20]` / `add r0, r0, #0x10`, `mrc p15, #0, r1,
   c2, c0, #0`, `orr r2, r4, #0xc` / `msr cpsr_c, r2`, `mvn r3, #0` / `mcr p15, #0, r3, c3, c0, #0`, `mrc
   p15, #0, apsr_nzcv, c7, c14, #3`, `mov r3, #5`, `lsr ip, lr, #0x14` / `str lr, [r1, ip, lsl #2]`, `mcr
   p15, #0, r0, c8, c6, #0`, `str r5, [r0], #4`). Verified against the binary under emulation (unicorn,
   callees stubbed, the status-register and cp15 instructions trapped and scripted, privileged and User
   modes): 3,000 cases, the same. */
/* Ghidra reduced it to nothing: it took the CPSR mode bits to be 0 and removed the privileged code as
   unreachable. The status-register and cp15 instructions are written as the instruction helpers of
   common.h (cpsr_read, cpsr_write_control, cp15_*), the one exception to "no new calls": they are
   instructions, not functions. GetAppInstance is the helper table's (+0xc0), as in swv_SetGlobal00. */
void swv_RestoreSectionCaching()
{
  uint32 mode;
  uint8 *applet;
  uint32 *slot;                    /* SwerveGlobals->savedSectionDescriptors */
  uint32 *translationTable;        /* the MMU first-level table */
  uint32 savedDomainAccess;
  uint32 descriptor;
  int32 remaining;

  mode = cpsr_read();
  if ((mode & 0xf) == 0)                         /* User mode: nothing to do */
    return;
  applet = (uint8 *)(*g_pHelperFuncs->GetAppInstance)();
  slot = (*(SwerveGlobals **)(applet + 0x20))->savedSectionDescriptors;
  translationTable = (uint32 *)(cp15_read_translation_base() & 0xffffc000);
  cpsr_write_control(mode | 0xc);                /* System mode */
  savedDomainAccess = cp15_read_domain_access();
  cp15_write_domain_access(0xffffffff);          /* every domain manager */
  while (cp15_dcache_test_clean_invalidate() == 0) {
    /* until the data cache is clean */
  }
  for (remaining = 5; remaining != 0; remaining--) {
    descriptor = *slot;
    if (descriptor == 0)                         /* the first free slot ends the list */
      break;
    translationTable[descriptor >> 20] = descriptor;   /* the saved one back (identity mapping) */
    cp15_invalidate_data_tlb((uint32)slot);      /* the slot's address, not the section's (as written) */
    *slot++ = 0;
  }
  cp15_write_domain_access(savedDomainAccess);
  cpsr_write_control(mode);
}

/* ==== 0x0103AED8  (file offset 0x3AED8)  swv_SetSectionWriteBack ===================================== */
/* GUESS: name. Makes the 1 MB MMU section holding address write-back cacheable, keeping its old descriptor
   for swv_RestoreSectionCaching: only in a privileged mode, only when the section's first-level descriptor
   is a write-through section (C=1, B=0), and only while one of the 5 slots at
   SwerveGlobals->savedSectionDescriptors is free; the descriptor is saved there and rewritten with C=1,
   B=1, in System mode with every domain manager and the data cache cleaned. swv_NewSwerve calls it for the
   globals, the ISwerve object and its own stack, and swv_WrapObject for every BREW wrapper: the engine's
   heap and stack sections. Nothing is returned (r0 is left as the code used it). In User mode, as khvcemu
   runs, it does nothing. Evidence: 0x0103aed8 - 0x0103af84 (`mrs r4, apsr` / `tst r4, #0xf`, `mrc p15, #0,
   r1, c2, c0, #0` / `lsr r6, r0, #0x14` / `ldr r5, [r7, r6, lsl #2]`, `and r0, r5, #0xf` / `cmp r0, #0xa`,
   `ldr r0, [r0, #0xc0]` / `blx r0` / `ldr r0, [r0, #0x20]` / `add r0, r0, #0x10` with 5, `orr r0, r4,
   #0xc` / `msr cpsr_c, r0`, `mvn r1, #0` / `mcr p15, #0, r1, c3, c0, #0`, `mrc p15, #0, apsr_nzcv, c7,
   c14, #3`, `bic r1, r5, #0xf` / `orr r1, r1, #0xe` / `str`, `mcr p15, #0, r2, c8, c6, #0`). Verified
   against the binary under emulation (unicorn, callees stubbed, the status-register and cp15 instructions
   trapped and scripted, privileged and User modes): 3,000 cases, the same. */
/* Ghidra reduced it to nothing: it took the CPSR mode bits to be 0 and removed the privileged code as
   unreachable. The status-register and cp15 instructions are written as the instruction helpers of
   common.h (cpsr_read, cpsr_write_control, cp15_*), the one exception to "no new calls": they are
   instructions, not functions. GetAppInstance is the helper table's (+0xc0), as in swv_SetGlobal00. */
void swv_SetSectionWriteBack(const void *address)
{
  uint32 mode;
  uint32 *translationTable;        /* the MMU first-level table */
  uint32 descriptor;
  uint8 *applet;
  uint32 *slot;                    /* SwerveGlobals->savedSectionDescriptors */
  int32 remaining;
  uint32 savedDomainAccess;

  mode = cpsr_read();
  if ((mode & 0xf) == 0)                         /* User mode: nothing to do */
    return;
  translationTable = (uint32 *)(cp15_read_translation_base() & 0xffffc000);
  descriptor = translationTable[(uint32)address >> 20];
  if ((descriptor & 0xf) != 0xa)                 /* only a write-through section (C=1, B=0) */
    return;
  applet = (uint8 *)(*g_pHelperFuncs->GetAppInstance)();
  slot = (*(SwerveGlobals **)(applet + 0x20))->savedSectionDescriptors;
  for (remaining = 5; *slot != 0; slot++)        /* the first free one of the 5 slots */
    if (--remaining == 0)
      return;                                    /* all 5 in use: nothing changed */
  *slot = descriptor;
  cpsr_write_control(mode | 0xc);                /* System mode (from SVC, IRQ, ...) */
  savedDomainAccess = cp15_read_domain_access();
  cp15_write_domain_access(0xffffffff);          /* every domain manager (no permission checks) */
  while (cp15_dcache_test_clean_invalidate() == 0) {
    /* until the data cache is clean */
  }
  translationTable[(uint32)address >> 20] = (descriptor & ~0xfu) | 0xe;   /* write-back (C=1, B=1) */
  cp15_invalidate_data_tlb(0);                   /* r2, 0 here: not the section's address (as written) */
  cp15_write_domain_access(savedDomainAccess);
  cpsr_write_control(mode);
}

/* ==== 0x0103AF88  (file offset 0x3AF88)  swv_SetGlobal00 ============================================= */
/* Sets SwerveGlobals->field_00 = value (pairs with swv_GetGlobal00). SwerveGlobals: the host applet's
   GetAppInstance()+0x20, stored there by swv_NewSwerve; GetAppInstance is called through the helper table
   (`ldr r0, [r0, #0xc0]` / `blx r0`), not through helper_GetAppInstance. Evidence: 0x0103af88 - 0x0103afac
   (`blx r0`, `ldr r0, [r0, #0x20]`, `str r4, [r0]`). */
void swv_SetGlobal00(uint32 value)
{
  uint8 *applet = (uint8 *)(*g_pHelperFuncs->GetAppInstance)();

  (*(SwerveGlobals **)(applet + 0x20))->field_00 = value;
}

/* ==== 0x0103B200  (file offset 0x3B200)  swv_Create_Texture2D ======================================== */
/* Constructor for class 25 (Texture2D): ISwerve_CreateObject(po, 25, ppObj) lands here with ppObj in r0.
   Creates the native object inside an error frame and wraps it with swv_WrapObject. Class id from
   ISwerve_CreateObject's switch (0x0102479c); class name from the JSR-184 alphabetical numbering proven by
   swvObj_QueryInterface's hierarchy table (see swv_types.h SwerveClassId). swvFactory_New(17) makes the
   native object of internal object type 17 (SwerveObjectType). Evidence: 0x0103b200 - 0x0103b25c (the
   0x88-byte frame, `sub sp, sp, #0x88`, passed in r0 to swv_TryPush and its result to swv_setjmp, `cmp r0,
   #0` / `bne`; on 0 swv_TryArm(frame), `mov r0, #0x11` / `bl` swvFactory_New, `addne r0, r0, #4` (the
   object's +4 part, the one swv_WrapObject takes), `mov r1, r4` ppObj, the result kept over swv_TryPop;
   else swv_ErrorToResult(r0, the swv_setjmp result). Ghidra had dropped the swv_TryPush and
   swv_ErrorToResult arguments.) */
int32 swv_Create_Texture2D(void **ppObj)
{
  int32 result;
  Object3D *native;
  ErrorFrame frame;

  result = swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    native = swv::factoryNew(17);
    result = swv_WrapObject(native, (ISwerveObject **)ppObj);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x0103B32C  (file offset 0x3B32C)  swv_InitVtbl_Texture2D ====================================== */
void swv_InitVtbl_Texture2D(void **pVtbl)
{
                    /* Fills the per-class slots (from +0xC, slot 3 on) of the Texture2D BREW vtable
                       (0xa8 bytes = 42 slots incl. the 3 shared ones): the Transformable slots
                       (swv_InitVtbl_Transformable, with pVtbl: Ghidra had dropped it), then 31 -
                       41, kh_types.h SwerveTexture2DVtbl: the constructor's Init and JSR-184 1.1
                       Texture2D's methods but its M3G 1.1 getLevelFilter / getImageFilter. Called
                       once by swv_WrapObject for internal object type 17 (SwerveObjectType); class
                       from swvObj_QueryInterface's table. */
  swv_InitVtbl_Transformable(pVtbl);
  pVtbl[0x1f] = (void *)(uint32)api::Texture2D_Init;
  pVtbl[0x20] = (void *)(uint32)api::Texture2D_GetImage;
  pVtbl[0x21] = (void *)(uint32)api::Texture2D_SetImage;
  pVtbl[0x22] = (void *)(uint32)api::Texture2D_GetBlending;
  pVtbl[0x23] = (void *)(uint32)api::Texture2D_SetBlending;
  pVtbl[0x24] = (void *)(uint32)api::Texture2D_GetBlendColor;
  pVtbl[0x25] = (void *)(uint32)api::Texture2D_SetBlendColor;
  pVtbl[0x26] = (void *)(uint32)api::Texture2D_GetWrappingS;
  pVtbl[0x27] = (void *)(uint32)api::Texture2D_GetWrappingT;
  pVtbl[0x28] = (void *)(uint32)api::Texture2D_SetWrapping;
  pVtbl[0x29] = (void *)(uint32)api::Texture2D_SetFiltering;
  return;
}

/* ==== 0x0103B68C  (file offset 0x3B68C)  swv_Create_Transform ======================================== */
/* Constructor for class 26 (Transform): ISwerve_CreateObject(po, 26, ppObj) lands here with ppObj in r0.
   Creates the native object inside an error frame and wraps it with swv_WrapObject. Class id from
   ISwerve_CreateObject's switch (0x0102479c); class name from the JSR-184 alphabetical numbering proven by
   swvObj_QueryInterface's hierarchy table (see swv_types.h SwerveClassId). swvFactory_New(27) makes the
   native object of internal object type 27 (SwerveObjectType). Evidence: 0x0103b68c - 0x0103b6e8 (the
   0x88-byte frame, `sub sp, sp, #0x88`, passed in r0 to swv_TryPush and its result to swv_setjmp, `cmp r0,
   #0` / `bne`; on 0 swv_TryArm(frame), `mov r0, #0x1b` / `bl` swvFactory_New, `addne r0, r0, #4` (the
   object's +4 part, the one swv_WrapObject takes), `mov r1, r4` ppObj, the result kept over swv_TryPop;
   else swv_ErrorToResult(r0, the swv_setjmp result). Ghidra had dropped the swv_TryPush and
   swv_ErrorToResult arguments.) */
int32 swv_Create_Transform(void **ppObj)
{
  int32 result;
  Object3D *native;
  ErrorFrame frame;

  result = swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    native = swv::factoryNew(27);
    result = swv_WrapObject(native, (ISwerveObject **)ppObj);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x0103B768  (file offset 0x3B768)  swv_InitVtbl_Transform ====================================== */
void swv_InitVtbl_Transform(void **pVtbl)
{
                    /* Fills the per-class slots (from +0xC, slot 3 on) of the Transform BREW vtable
                       (0x44 bytes = 17 slots incl. the 3 shared ones). Called once by
                       swv_WrapObject for internal object type 27 (SwerveObjectType); class from
                       swvObj_QueryInterface's table. Every slot is a JSR-184 1.1 Transform method
                       (kh_types.h SwerveTransformVtbl). */
  pVtbl[3] = (void *)(uint32)api::Transform_InitCopy;
  pVtbl[4] = (void *)(uint32)api::Transform_Get;
  pVtbl[5] = (void *)(uint32)api::Transform_SetMatrix;
  pVtbl[6] = (void *)(uint32)api::Transform_Set;
  pVtbl[7] = (void *)(uint32)api::Transform_SetIdentity;
  pVtbl[8] = (void *)(uint32)api::Transform_Invert;
  pVtbl[9] = (void *)(uint32)api::Transform_PostMultiply;
  pVtbl[10] = (void *)(uint32)api::Transform_PostRotate;
  pVtbl[0xb] = (void *)(uint32)api::Transform_PostRotateQuat;
  pVtbl[0xc] = (void *)(uint32)api::Transform_PostScale;
  pVtbl[0xd] = (void *)(uint32)api::Transform_PostTranslate;
  pVtbl[0xe] = (void *)(uint32)api::Transform_TransformArray;
  pVtbl[0xf] = (void *)(uint32)api::Transform_TransformVector;
  pVtbl[0x10] = (void *)(uint32)api::Transform_Transpose;
  return;
}

/* ==== 0x0103C170  (file offset 0x3C170)  swv_InitVtbl_Transformable ================================== */
/* Fills the Transformable slots (from +0x48, slot 18 on) of a BREW vtable after the Object3D ones
   (swv_InitVtbl_Object3D with pVtbl: Ghidra had dropped it, r0 passed through); called by
   swv_InitVtbl_Node and swv_InitVtbl_Texture2D with their pVtbl (r0 passed through as well). Slots 18 -
   30 (pVtbl[0x12] - [0x1e]): kh_types.h SwerveTransformableVtbl, JSR-184 1.1 Transformable's thirteen
   methods. Evidence: 0x0103c170 - 0x0103c21c (`mov r4, r0`, `bl 0x0103517c`, the thirteen `ldr r0, [pc,
   #N]` / `add r0, pc, r0` / `str r0, [r4, #0x48..0x78]`). */
void swv_InitVtbl_Transformable(void **pVtbl)
{
  swv_InitVtbl_Object3D(pVtbl);
  pVtbl[0x12] = (void *)(uint32)api::Transformable_GetTranslation;
  pVtbl[0x13] = (void *)(uint32)api::Transformable_SetTranslation;
  pVtbl[0x14] = (void *)(uint32)api::Transformable_GetScale;
  pVtbl[0x15] = (void *)(uint32)api::Transformable_SetScale;
  pVtbl[0x16] = (void *)(uint32)api::Transformable_GetOrientation;
  pVtbl[0x17] = (void *)(uint32)api::Transformable_SetOrientation;
  pVtbl[0x18] = (void *)(uint32)api::Transformable_Translate;
  pVtbl[0x19] = (void *)(uint32)api::Transformable_Scale;
  pVtbl[0x1a] = (void *)(uint32)api::Transformable_PreRotate;
  pVtbl[0x1b] = (void *)(uint32)api::Transformable_PostRotate;
  pVtbl[0x1c] = (void *)(uint32)api::Transformable_GetTransform;
  pVtbl[0x1d] = (void *)(uint32)api::Transformable_GetCompositeTransform;
  pVtbl[0x1e] = (void *)(uint32)api::Transformable_SetTransform;
}

/* ==== 0x0103C81C  (file offset 0x3C81C)  swv_Create_TriangleStripArray =============================== */
/* Constructor for class 28 (TriangleStripArray): ISwerve_CreateObject(po, 28, ppObj) lands here with ppObj
   in r0. Creates the native object inside an error frame and wraps it with swv_WrapObject. Class id from
   ISwerve_CreateObject's switch (0x0102479c); class name from the JSR-184 alphabetical numbering proven by
   swvObj_QueryInterface's hierarchy table (see swv_types.h SwerveClassId). swvFactory_New(11) makes the
   native object of internal object type 11 (SwerveObjectType). Evidence: 0x0103c81c - 0x0103c878 (the
   0x88-byte frame, `sub sp, sp, #0x88`, passed in r0 to swv_TryPush and its result to swv_setjmp, `cmp r0,
   #0` / `bne`; on 0 swv_TryArm(frame), `mov r0, #0xb` / `bl` swvFactory_New, `addne r0, r0, #4` (the
   object's +4 part, the one swv_WrapObject takes), `mov r1, r4` ppObj, the result kept over swv_TryPop;
   else swv_ErrorToResult(r0, the swv_setjmp result). Ghidra had dropped the swv_TryPush and
   swv_ErrorToResult arguments.) */
int32 swv_Create_TriangleStripArray(void **ppObj)
{
  int32 result;
  Object3D *native;
  ErrorFrame frame;

  result = swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    native = swv::factoryNew(11);
    result = swv_WrapObject(native, (ISwerveObject **)ppObj);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x0103C87C  (file offset 0x3C87C)  swv_InitVtbl_TriangleStripArray ============================= */
void swv_InitVtbl_TriangleStripArray(void **pVtbl)
{
                    /* Fills the per-class slots (from +0xC, slot 3 on) of the TriangleStripArray
                       BREW vtable (0x50 bytes = 20 slots incl. the 3 shared ones). Called once by
                       swv_WrapObject for internal object type 11 (SwerveObjectType); class from
                       swvObj_QueryInterface's table. Slots 18 and 19 are the two constructors
                       (kh_types.h SwerveTriangleStripArrayVtbl). */
  swv_InitVtbl_Object3D(pVtbl);   /* Ghidra had dropped pVtbl */
  pVtbl[0x12] = (void *)(uint32)api::TriangleStripArray_InitImplicit;
  pVtbl[0x13] = (void *)(uint32)api::TriangleStripArray_InitExplicit;
  return;
}

/* ==== 0x0103C9C4  (file offset 0x3C9C4)  swv_Create_VertexArray ====================================== */
/* Constructor for class 29 (VertexArray): ISwerve_CreateObject(po, 29, ppObj) lands here with ppObj in r0.
   Creates the native object inside an error frame and wraps it with swv_WrapObject. Class id from
   ISwerve_CreateObject's switch (0x0102479c); class name from the JSR-184 alphabetical numbering proven by
   swvObj_QueryInterface's hierarchy table (see swv_types.h SwerveClassId). swvFactory_New(20) makes the
   native object of internal object type 20 (SwerveObjectType). Evidence: 0x0103c9c4 - 0x0103ca20 (the
   0x88-byte frame, `sub sp, sp, #0x88`, passed in r0 to swv_TryPush and its result to swv_setjmp, `cmp r0,
   #0` / `bne`; on 0 swv_TryArm(frame), `mov r0, #0x14` / `bl` swvFactory_New, `addne r0, r0, #4` (the
   object's +4 part, the one swv_WrapObject takes), `mov r1, r4` ppObj, the result kept over swv_TryPop;
   else swv_ErrorToResult(r0, the swv_setjmp result). Ghidra had dropped the swv_TryPush and
   swv_ErrorToResult arguments.) */
int32 swv_Create_VertexArray(void **ppObj)
{
  int32 result;
  Object3D *native;
  ErrorFrame frame;

  result = swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    native = swv::factoryNew(20);
    result = swv_WrapObject(native, (ISwerveObject **)ppObj);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x0103CA24  (file offset 0x3CA24)  swv_InitVtbl_VertexArray ==================================== */
void swv_InitVtbl_VertexArray(void **pVtbl)
{
                    /* Fills the per-class slots (from +0xC, slot 3 on) of the VertexArray BREW
                       vtable (0x54 bytes = 21 slots incl. the 3 shared ones). Called once by
                       swv_WrapObject for internal object type 20 (SwerveObjectType); class from
                       swvObj_QueryInterface's table. Slot names: kh_types.h SwerveVertexArrayVtbl. */
  swv_InitVtbl_Object3D(pVtbl);   /* Ghidra had dropped pVtbl */
  pVtbl[0x12] = (void *)(uint32)api::VertexArray_Init;
  pVtbl[0x13] = (void *)(uint32)api::VertexArray_SetShorts;
  pVtbl[0x14] = (void *)(uint32)api::VertexArray_SetBytes;
  return;
}

/* ==== 0x0103CC48  (file offset 0x3CC48)  swv_Create_VertexBuffer ===================================== */
/* Constructor for class 30 (VertexBuffer): ISwerve_CreateObject(po, 30, ppObj) lands here with ppObj in
   r0. Creates the native object inside an error frame and wraps it with swv_WrapObject. Class id from
   ISwerve_CreateObject's switch (0x0102479c); class name from the JSR-184 alphabetical numbering proven by
   swvObj_QueryInterface's hierarchy table (see swv_types.h SwerveClassId). swvFactory_New(21) makes the
   native object of internal object type 21 (SwerveObjectType). Evidence: 0x0103cc48 - 0x0103cca4 (the
   0x88-byte frame, `sub sp, sp, #0x88`, passed in r0 to swv_TryPush and its result to swv_setjmp, `cmp r0,
   #0` / `bne`; on 0 swv_TryArm(frame), `mov r0, #0x15` / `bl` swvFactory_New, `addne r0, r0, #4` (the
   object's +4 part, the one swv_WrapObject takes), `mov r1, r4` ppObj, the result kept over swv_TryPop;
   else swv_ErrorToResult(r0, the swv_setjmp result). Ghidra had dropped the swv_TryPush and
   swv_ErrorToResult arguments.) */
int32 swv_Create_VertexBuffer(void **ppObj)
{
  int32 result;
  Object3D *native;
  ErrorFrame frame;

  result = swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    native = swv::factoryNew(21);
    result = swv_WrapObject(native, (ISwerveObject **)ppObj);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x0103CEB0  (file offset 0x3CEB0)  swv_InitVtbl_VertexBuffer =================================== */
void swv_InitVtbl_VertexBuffer(void **pVtbl)
{
                    /* Fills the per-class slots (from +0xC, slot 3 on) of the VertexBuffer BREW
                       vtable (0x74 bytes = 29 slots incl. the 3 shared ones). Called once by
                       swv_WrapObject for internal object type 21 (SwerveObjectType); class from
                       swvObj_QueryInterface's table. Slot names: kh_types.h SwerveVertexBufferVtbl. */
  swv_InitVtbl_Object3D(pVtbl);   /* Ghidra had dropped pVtbl */
  pVtbl[0x12] = (void *)(uint32)api::VertexBuffer_GetNormals;
  pVtbl[0x13] = (void *)(uint32)api::VertexBuffer_SetNormals;
  pVtbl[0x14] = (void *)(uint32)api::VertexBuffer_GetColors;
  pVtbl[0x15] = (void *)(uint32)api::VertexBuffer_SetColors;
  pVtbl[0x16] = (void *)(uint32)api::VertexBuffer_GetDefaultColor;
  pVtbl[0x17] = (void *)(uint32)api::VertexBuffer_SetDefaultColor;
  pVtbl[0x18] = (void *)(uint32)api::VertexBuffer_GetVertexCount;
  pVtbl[0x19] = (void *)(uint32)api::VertexBuffer_GetPositions;
  pVtbl[0x1a] = (void *)(uint32)api::VertexBuffer_SetPositions;
  pVtbl[0x1b] = (void *)(uint32)api::VertexBuffer_GetTexCoords;
  pVtbl[0x1c] = (void *)(uint32)api::VertexBuffer_SetTexCoords;
  return;
}

/* ==== 0x0103D18C  (file offset 0x3D18C)  swv_Create_World ============================================ */
/* Constructor for class 31 (World): ISwerve_CreateObject(po, 31, ppObj) lands here with ppObj in r0.
   Creates the native object inside an error frame and wraps it with swv_WrapObject. Class id from
   ISwerve_CreateObject's switch (0x0102479c); class name from the JSR-184 alphabetical numbering proven by
   swvObj_QueryInterface's hierarchy table (see swv_types.h SwerveClassId). swvFactory_New(22) makes the
   native object of internal object type 22 (SwerveObjectType). Evidence: 0x0103d18c - 0x0103d1e8 (the
   0x88-byte frame, `sub sp, sp, #0x88`, passed in r0 to swv_TryPush and its result to swv_setjmp, `cmp r0,
   #0` / `bne`; on 0 swv_TryArm(frame), `mov r0, #0x16` / `bl` swvFactory_New, `addne r0, r0, #4` (the
   object's +4 part, the one swv_WrapObject takes), `mov r1, r4` ppObj, the result kept over swv_TryPop;
   else swv_ErrorToResult(r0, the swv_setjmp result). Ghidra had dropped the swv_TryPush and
   swv_ErrorToResult arguments.) */
int32 swv_Create_World(void **ppObj)
{
  int32 result;
  Object3D *native;
  ErrorFrame frame;

  result = swv_setjmp(swv::tryPush(&frame)->env);
  if (result == 0) {
    swv::tryArm(&frame);
    native = swv::factoryNew(22);
    result = swv_WrapObject(native, (ISwerveObject **)ppObj);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(result);
  return result;
}

/* ==== 0x0103D2C4  (file offset 0x3D2C4)  swv_InitVtbl_World ========================================== */
void swv_InitVtbl_World(void **pVtbl)
{
                    /* Fills the per-class slots (from +0xC, slot 3 on) of the World BREW vtable
                       (0xd4 bytes = 53 slots incl. the 3 shared ones). Called once by
                       swv_WrapObject for internal object type 22 (SwerveObjectType); class from
                       swvObj_QueryInterface's table. Slot names: kh_types.h SwerveWorldVtbl. */
  swv_InitVtbl_Group(pVtbl);
  pVtbl[0x31] = (void *)(uint32)api::World_GetActiveCamera;
  pVtbl[0x32] = (void *)(uint32)api::World_SetActiveCamera;
  pVtbl[0x33] = (void *)(uint32)api::World_GetBackground;
  pVtbl[0x34] = (void *)(uint32)api::World_SetBackground;
  return;
}

}   /* namespace swv */
