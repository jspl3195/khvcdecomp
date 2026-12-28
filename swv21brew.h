/*
 * swv21brew.h - swv21brew.mod (Swerve 3D engine 2.1.0.364, class 0x0102bbfc): types, globals and prototypes
 *
 * Source module : dumps/mod/14957/swv21brew.mod (273188 bytes)
 * SHA-256       : 1e76412e158bc3948bf6ad173b181368e0f0d554d6b0e1488a29402d96b0cdab
 * Ghidra base   : 0x01000000 (= khvcemu load address); file offset = address - 0x1000000
 * Functions     : 1305 from Ghidra + hand-written ones Ghidra has no function for
 * Loaded by khvcemu on kh.mod's first ISHELL_CreateInstance(0x0102bbfc) (khvcemu/runtime.py:267-288).
 * Calls into it: AEEMod_Load, AEEMod_CreateInstance, then the ISwerve / engine-object vtables from kh.mod.
 * This is the original code: khvcemu's speed patches (khvcemu/swerve_patch.py) are not applied or referenced.
 * 112 vtable methods were turned into functions by ghidra_scripts/CreateFunctionsFromList.java.
 * Class names: see SwerveClassId in swv_types.h; per-class vtable slots beyond the shared 3 are not named yet.
 */

#ifndef SWV21BREW_H
#define SWV21BREW_H

#include "brew_types.h"
#include "common.h"
#include "swv_types.h"

/* Ghidra's type names and the 64-bit word types (uint64, int64) and macros: common.h. The rest of the
   listing is still Ghidra's raw output, with its 64-bit types as C99 integers: */
typedef unsigned long long undefined8;
typedef unsigned long long ulonglong;
typedef long long longlong;

/* AEEHelperFuncs pointer stored by khvcemu (and the real BREW loader) at module base - 4. */
extern AEEHelperFuncs *g_pHelperFuncs;   /* 0x00FFFFFC */

/* ---- prototypes, address order ---------------------------------------------------- */
uint32 *swvReferencedFlagArray_Allocate(uint8 *array,int32 capacity);   /* 0x010036A0 no Ghidra function; GUESS: name, see swv21brew.c */
uint32 *swvWordArray_Allocate(uint8 *array,int32 capacity);   /* 0x010036AC no Ghidra function; GUESS: name, see swv21brew.c */
uint32 *swvIntArray_Allocate(uint8 *array,int32 capacity);   /* 0x010036B8 no Ghidra function; GUESS: name, see swv21brew.c */
uint32 *swvFixedArray_Allocate(uint8 *array,int32 capacity);   /* 0x010036C4 no Ghidra function; GUESS: name, see swv21brew.c */
uint8 *swvByteArray_Allocate(uint8 *array,int32 capacity);   /* 0x010036D0 no Ghidra function; GUESS: name, see swv21brew.c */
uint16 *swvHalfwordArray_Allocate(uint8 *array,int32 capacity);   /* 0x010036DC no Ghidra function; GUESS: name, see swv21brew.c */
uint8 *swvDoublewordArray_Allocate(uint8 *array,int32 capacity);   /* 0x010036E8 no Ghidra function; GUESS: name, see swv21brew.c */
uint32 *swvAlignmentNodeArray_Allocate(uint8 *array,int32 capacity);   /* 0x010036F4 no Ghidra function; GUESS: name, see swv21brew.c */
uint8 *swvGraphics3DLightTransformArray_Allocate(uint8 *array,int32 capacity);   /* 0x01003700 no Ghidra function; GUESS: name, see swv21brew.c */
uint32 *swvGraphics3DLightArray_Allocate(uint8 *array,int32 capacity);   /* 0x01003740 no Ghidra function; GUESS: name, see swv21brew.c */
uint32 *swvLightArray_Allocate(uint8 *array,int32 capacity);   /* 0x0100374C no Ghidra function; GUESS: name, see swv21brew.c */
uint32 *swvReferenceArray_Allocate(uint8 *array,int32 capacity);   /* 0x010037E4 no Ghidra function; GUESS: name, see swv21brew.c */
uint32 *swvAppearanceArray_Allocate(uint8 *array,int32 capacity);   /* 0x01003838 no Ghidra function; GUESS: name, see swv21brew.c */
uint32 *swvCleanupObjectArray_Allocate(uint8 *array,int32 capacity);   /* 0x01003844 no Ghidra function; GUESS: name, see swv21brew.c */
uint32 *swvIndexBufferArray_Allocate(uint8 *array,int32 capacity);   /* 0x01003850 no Ghidra function; GUESS: name, see swv21brew.c */
uint32 *swvMorphTargetArray_Allocate(uint8 *array,int32 capacity);   /* 0x010038A4 no Ghidra function; GUESS: name, see swv21brew.c */
uint32 *swvM3GObjectTable_Allocate(uint8 *array,int32 capacity);   /* 0x010038B0 no Ghidra function; GUESS: name, see swv21brew.c */
uint32 *swvAnimationTrackArray_Allocate(uint8 *array,int32 capacity);   /* 0x010038BC no Ghidra function; GUESS: name, see swv21brew.c */
uint8 *swvRaySegmentArray_Allocate(uint8 *array,int32 capacity);   /* 0x0100391C no Ghidra function; GUESS: name, see swv21brew.c */
uint8 *swvSkinBoneArray_Allocate(uint8 *array,int32 capacity);   /* 0x0100395C no Ghidra function; GUESS: name, see swv21brew.c */
uint8 *swvSkinBoneEntryArray_Allocate(uint8 *array,int32 capacity);   /* 0x0100396C no Ghidra function; GUESS: name, see swv21brew.c */
uint8 *swvUserParameterArray_Allocate(uint8 *array,int32 capacity);   /* 0x010039AC no Ghidra function; GUESS: name, see swv21brew.c */
uint8 *swvSkinBoneSetArray_Allocate(uint8 *array,int32 capacity);   /* 0x010039BC no Ghidra function; GUESS: name, see swv21brew.c */
uint8 *swvRenderList_Allocate(uint8 *array,int32 capacity);   /* 0x01003A00 no Ghidra function; GUESS: name, see swv21brew.c */
uint32 *swvAlignmentTrackerArray_Allocate(uint8 *array,int32 capacity);   /* 0x01003A10 no Ghidra function; GUESS: name, see swv21brew.c */
int32 swvObject3D_AnimateReferences(uint8 *object,int32 worldTime,int32 validity,int32 pass);   /* 0x01003A1C no Ghidra function; GUESS: name, see swv21brew.c */
int32 swvSectionStored_Get08(const uint8 *section);   /* 0x01007D60, no Ghidra function; GUESS: name */
int32 swvSectionZlib_Get0c(const uint8 *section);   /* 0x01007D68, no Ghidra function */
void swvReferencedFlagArray_Move(uint8 *array,uint32 *source,uint32 *destination,int32 count);   /* 0x01008754 no Ghidra function; GUESS: name, see swv21brew.c */
void swvWordArray_Move(uint8 *array,uint32 *source,uint32 *destination,int32 count);   /* 0x010087AC no Ghidra function; GUESS: name, see swv21brew.c */
void swvIntArray_Move(uint8 *array,uint32 *source,uint32 *destination,int32 count);   /* 0x01008804 no Ghidra function; GUESS: name, see swv21brew.c */
void swvFixedArray_Move(uint8 *array,uint32 *source,uint32 *destination,int32 count);   /* 0x0100885C no Ghidra function; GUESS: name, see swv21brew.c */
int32 swv_CloseApplet(void);   /* 0x010398A4, no Ghidra function */
int32 swvErrorFrames_Throw(uint8 *frames,int32 error);   /* 0x01013C1C, no Ghidra function */
void swvCleanupFrame_Push(uint8 *frame,int32 object);   /* 0x01018188, no Ghidra function */
void swvCleanupFrame_Open(uint8 *frame);   /* 0x010125BC, no Ghidra function */
void swvCleanupFrame_Pop(uint8 *frame,int32 object);   /* 0x010171B8, no Ghidra function */
void swvByteArray_Move(uint8 *array,uint8 *source,uint8 *destination,int32 count);   /* 0x010088CC no Ghidra function; GUESS: name, see swv21brew.c */
void swvHalfwordArray_Move(uint8 *array,uint16 *source,uint16 *destination,int32 count);   /* 0x0100893C no Ghidra function; GUESS: name, see swv21brew.c */
void swvDoublewordArray_Move(uint8 *array,uint8 *source,uint8 *destination,int32 count);   /* 0x010089AC no Ghidra function; GUESS: name, see swv21brew.c */
void swvAlignmentNodeArray_Move(uint8 *array,uint32 *source,uint32 *destination,int32 count);   /* 0x01008A1C no Ghidra function; GUESS: name, see swv21brew.c */
void swvGraphics3DLightTransformArray_Move(uint8 *array,uint8 *source,uint8 *destination,int32 count);   /* 0x01008A74 no Ghidra function; GUESS: name, see swv21brew.c */
void swvGraphics3DLightArray_Move(uint8 *array,uint32 *source,uint32 *destination,int32 count);   /* 0x01008AFC no Ghidra function; GUESS: name, see swv21brew.c */
void swvLightArray_Move(uint8 *array,uint32 *source,uint32 *destination,int32 count);   /* 0x01008B54 no Ghidra function; GUESS: name, see swv21brew.c */
void swvVec3Array_Move(uint8 *array,uint8 *source,uint8 *destination,int32 count);   /* 0x01008BAC no Ghidra function; GUESS: name, see swv21brew.c */
void swvReferenceArray_Move(uint8 *array,uint32 *source,uint32 *destination,int32 count);   /* 0x01008CEC no Ghidra function; GUESS: name, see swv21brew.c */
void swvClipVertexArray_Move(uint8 *array,uint8 *source,uint8 *destination,int32 count);   /* 0x01008D44 no Ghidra function; GUESS: name, see swv21brew.c */
void swvAppearanceArray_Move(uint8 *array,uint32 *source,uint32 *destination,int32 count);   /* 0x01008E44 no Ghidra function; GUESS: name, see swv21brew.c */
void swvCleanupObjectArray_Move(uint8 *array,uint32 *source,uint32 *destination,int32 count);   /* 0x01008E9C no Ghidra function; GUESS: name, see swv21brew.c */
void swvIndexBufferArray_Move(uint8 *array,uint32 *source,uint32 *destination,int32 count);   /* 0x01008EF4 no Ghidra function; GUESS: name, see swv21brew.c */
void swvVertexStageVectorArray_Move(uint8 *array,uint8 *source,uint8 *destination,int32 count);   /* 0x01008F4C no Ghidra function; GUESS: name, see swv21brew.c */
void swvMorphTargetArray_Move(uint8 *array,uint32 *source,uint32 *destination,int32 count);   /* 0x01008FF4 no Ghidra function; GUESS: name, see swv21brew.c */
void swvM3GObjectTable_Move(uint8 *array,uint32 *source,uint32 *destination,int32 count);   /* 0x0100904C no Ghidra function; GUESS: name, see swv21brew.c */
void swvAnimationTrackArray_Move(uint8 *array,uint32 *source,uint32 *destination,int32 count);   /* 0x010090A4 no Ghidra function; GUESS: name, see swv21brew.c */
void swvRendererLightArray_Move(uint8 *array,uint8 *source,uint8 *destination,int32 count);   /* 0x010090FC no Ghidra function; GUESS: name, see swv21brew.c */
void swvCleanupFrameArray_Move(uint8 *array,uint32 *source,uint32 *destination,int32 count);   /* 0x0100924C no Ghidra function; GUESS: name, see swv21brew.c */
void swvRaySegmentArray_Move(uint8 *array,uint8 *source,uint8 *destination,int32 count);   /* 0x010092A4 no Ghidra function; GUESS: name, see swv21brew.c */
void swvSkinBoneArray_Move(uint8 *array,uint8 *source,uint8 *destination,int32 count);   /* 0x0100932C no Ghidra function; GUESS: name, see swv21brew.c */
void swvSkinBoneEntryArray_Move(uint8 *array,uint8 *source,uint8 *destination,int32 count);   /* 0x010093B0 no Ghidra function; GUESS: name, see swv21brew.c */
void swvUserParameterArray_Move(uint8 *array,uint8 *source,uint8 *destination,int32 count);   /* 0x01009438 no Ghidra function; GUESS: name, see swv21brew.c */
void swvSkinBoneSetArray_Move(uint8 *array,uint8 *source,uint8 *destination,int32 count);   /* 0x010094BC no Ghidra function; GUESS: name, see swv21brew.c */
void swvRenderList_Move(uint8 *array,uint8 *source,uint8 *destination,int32 count);   /* 0x01009548 no Ghidra function; GUESS: name, see swv21brew.c */
void swvAlignmentTrackerArray_Move(uint8 *array,uint32 *source,uint32 *destination,int32 count);   /* 0x010095E0 no Ghidra function; GUESS: name, see swv21brew.c */
int32 swvSectionStored_Feed(uint8 *section,const uint8 *data,int32 length);   /* 0x01009BA4, no Ghidra function */
void swvReferencedFlagArray_Free(uint8 *array,uint32 *items);   /* 0x01009C80 no Ghidra function; GUESS: name, see swv21brew.c */
void swvWordArray_Free(uint8 *array,uint32 *items);   /* 0x01009C88 no Ghidra function; GUESS: name, see swv21brew.c */
void swvIntArray_Free(uint8 *array,uint32 *items);   /* 0x01009C90 no Ghidra function; GUESS: name, see swv21brew.c */
void swvFixedArray_Free(uint8 *array,uint32 *items);   /* 0x01009C98 no Ghidra function; GUESS: name, see swv21brew.c */
void swvByteArray_Free(uint8 *array,uint8 *items);   /* 0x01009CA0 no Ghidra function; GUESS: name, see swv21brew.c */
void swvHalfwordArray_Free(uint8 *array,uint16 *items);   /* 0x01009CA8 no Ghidra function; GUESS: name, see swv21brew.c */
void swvDoublewordArray_Free(uint8 *array,uint8 *items);   /* 0x01009CEC no Ghidra function; GUESS: name, see swv21brew.c */
void swvAlignmentNodeArray_Free(uint8 *array,uint32 *items);   /* 0x01009CF4 no Ghidra function; GUESS: name, see swv21brew.c */
void swvGraphics3DLightTransformArray_Free(uint8 *array,uint8 *items);   /* 0x01009CFC no Ghidra function; GUESS: name, see swv21brew.c */
void swvGraphics3DLightArray_Free(uint8 *array,uint32 *items);   /* 0x01009D18 no Ghidra function; GUESS: name, see swv21brew.c */
void swvLightArray_Free(uint8 *array,uint32 *items);   /* 0x01009D20 no Ghidra function; GUESS: name, see swv21brew.c */
void swvVec3Array_Free(uint8 *array,uint8 *items);   /* 0x01009D28 no Ghidra function; GUESS: name, see swv21brew.c */
void swvVertexStageEntryArray_Free(uint8 *array,uint8 *items);   /* 0x01009D44 no Ghidra function; GUESS: name, see swv21brew.c */
void swvReferenceArray_Free(uint8 *array,uint32 *items);   /* 0x01009D4C no Ghidra function; GUESS: name, see swv21brew.c */
void swvClipVertexArray_Free(uint8 *array,uint8 *items);   /* 0x01009D54 no Ghidra function; GUESS: name, see swv21brew.c */
void swvAppearanceArray_Free(uint8 *array,uint32 *items);   /* 0x01009D70 no Ghidra function; GUESS: name, see swv21brew.c */
void swvCleanupObjectArray_Free(uint8 *array,uint32 *items);   /* 0x01009D78 no Ghidra function; GUESS: name, see swv21brew.c */
void swvIndexBufferArray_Free(uint8 *array,uint32 *items);   /* 0x01009D80 no Ghidra function; GUESS: name, see swv21brew.c */
void swvVertexStageVectorArray_Free(uint8 *array,uint8 *items);   /* 0x01009D88 no Ghidra function; GUESS: name, see swv21brew.c */
void swvMorphTargetArray_Free(uint8 *array,uint32 *items);   /* 0x01009DA4 no Ghidra function; GUESS: name, see swv21brew.c */
void swvM3GObjectTable_Free(uint8 *array,uint32 *items);   /* 0x01009DAC no Ghidra function; GUESS: name, see swv21brew.c */
void swvAnimationTrackArray_Free(uint8 *array,uint32 *items);   /* 0x01009DB4 no Ghidra function; GUESS: name, see swv21brew.c */
void swvRendererLightArray_Free(uint8 *array,uint8 *items);   /* 0x01009DBC no Ghidra function; GUESS: name, see swv21brew.c */
void swvCleanupFrameArray_Free(uint8 *array,uint32 *items);   /* 0x01009DD8 no Ghidra function; GUESS: name, see swv21brew.c */
void swvRaySegmentArray_Free(uint8 *array,uint8 *items);   /* 0x01009DE0 no Ghidra function; GUESS: name, see swv21brew.c */
void swvSkinBoneArray_Free(uint8 *array,uint8 *items);   /* 0x01009DFC no Ghidra function; GUESS: name, see swv21brew.c */
void swvSkinBoneEntryArray_Free(uint8 *array,uint8 *items);   /* 0x01009E04 no Ghidra function; GUESS: name, see swv21brew.c */
void swvUserParameterArray_Free(uint8 *array,uint8 *items);   /* 0x01009E20 no Ghidra function; GUESS: name, see swv21brew.c */
void swvSkinBoneSetArray_Free(uint8 *array,uint8 *items);   /* 0x01009E28 no Ghidra function; GUESS: name, see swv21brew.c */
void swvRenderList_Free(uint8 *array,uint8 *items);   /* 0x01009E44 no Ghidra function; GUESS: name, see swv21brew.c */
void swvAlignmentTrackerArray_Free(uint8 *array,uint32 *items);   /* 0x01009E4C no Ghidra function; GUESS: name, see swv21brew.c */
int32 swvRenderer_Kind(const uint8 *renderer);   /* 0x0100F4D4 GUESS: name, see swv21brew.c */
int32 swvM3GReader_State(const uint8 *reader);   /* 0x01010820 GUESS: name, see swv21brew.c */
uint8 *swvImage2D_Indices(const uint8 *image);   /* 0x01011BCC GUESS: name, see swv21brew.c */
int32 swvM3GReader_Feed(uint8 *reader,int32 array,const uint8 *data,int32 offset,int32 length);   /* 0x01015348 GUESS: name, see swv21brew.c */
int32 swvM3GReader_ReadRecords(uint8 *reader,const uint8 *data,uint32 length);   /* 0x010157E8 no Ghidra function; GUESS: name, see swv21brew.c */
void swvM3GReader_Fail(uint8 *reader,int32 error);   /* 0x010159CC GUESS: name, see swv21brew.c */
void swvM3G_ReadRayIntersection(uint8 *intersection,uint8 *stream);   /* 0x0101F0B0, no Ghidra function */
void swvNode_SetScopeValue(uint8 *node,int32 scope);   /* 0x010230F0 GUESS: name, see swv21brew.c */
void swvLight_SetScopeValue(uint8 *light,int32 scope);   /* 0x010230F8 GUESS: name, see swv21brew.c */
int32 swvImage2D_GetType(const uint8 *object);   /* 0x01026100, no Ghidra function */
int32 swvMaterial_GetType(const uint8 *object);   /* 0x01026108, no Ghidra function */
void swvRenderer_SetViewport(uint8 *renderer,int32 x,int32 y,int32 width,int32 height);   /* 0x01023C60 GUESS: name, see swv21brew.c */
int32 swvObject3D_GetType(const uint8 *object);   /* 0x01026110, no Ghidra function */
int32 swvDepthImage_GetType(const uint8 *object);   /* 0x01026118, no Ghidra function */
int32 swvTexture2D_GetType(const uint8 *object);   /* 0x01026120, no Ghidra function */
int32 swvTransform_GetType(const uint8 *object);   /* 0x01026128, no Ghidra function */
int32 swvAppearance_GetType(const uint8 *object);   /* 0x01026130, no Ghidra function */
int32 swvBackground_GetType(const uint8 *object);   /* 0x01026138, no Ghidra function */
int32 swvGraphics3D_GetType(const uint8 *object);   /* 0x01026140, no Ghidra function */
int32 swvProceduralImage_GetType(const uint8 *object);   /* 0x01026148, no Ghidra function */
int32 swvPolygonMode_GetType(const uint8 *object);   /* 0x01026150, no Ghidra function */
int32 swvSkinnedMesh_GetType(const uint8 *object);   /* 0x01026158, no Ghidra function */
int32 swvVertexArray_GetType(const uint8 *object);   /* 0x01026160, no Ghidra function */
int32 swvMorphingMesh_GetType(const uint8 *object);   /* 0x01026168, no Ghidra function */
int32 swvVertexBuffer_GetType(const uint8 *object);   /* 0x01026170, no Ghidra function */
int32 swvAnimationTrack_GetType(const uint8 *object);   /* 0x01026178, no Ghidra function */
int32 swvCompositingMode_GetType(const uint8 *object);   /* 0x01026180, no Ghidra function */
int32 swvRayIntersection_GetType(const uint8 *object);   /* 0x01026188, no Ghidra function */
int32 swvKeyframeSequence_GetType(const uint8 *object);   /* 0x01026190, no Ghidra function */
int32 swvLoader_GetType(const uint8 *object);   /* 0x01026198, no Ghidra function */
int32 swvTriangleStripArray_GetType(const uint8 *object);   /* 0x010261A0, no Ghidra function */
int32 swvAnimationController_GetType(const uint8 *object);   /* 0x010261A8, no Ghidra function */
int32 swvFog_GetType(const uint8 *object);   /* 0x010261B0, no Ghidra function */
int32 swvMesh_GetType(const uint8 *object);   /* 0x010261B8, no Ghidra function */
int32 swvExternalReference_GetType(const uint8 *object);   /* 0x010261C0, no Ghidra function */
int32 swvGroup_GetType(const uint8 *object);   /* 0x010261C8, no Ghidra function */
int32 swvLight_GetType(const uint8 *object);   /* 0x010261D0, no Ghidra function */
int32 swvWorld_GetType(const uint8 *object);   /* 0x010261D8, no Ghidra function */
int32 swvCamera_GetType(const uint8 *object);   /* 0x010261E0, no Ghidra function */
int32 swvSprite3D_GetType(const uint8 *object);   /* 0x010261E8, no Ghidra function */
void swvGraphics3D_SetTargetPixelsValue(uint8 *graphics,uint16 *pixels);   /* 0x0102650C, no Ghidra function; GUESS: name, see swv21brew.c */
void swvRaster_SetPixels(uint8 *raster,uint16 *pixels);   /* 0x01026540, no Ghidra function; GUESS: name, see swv21brew.c */
void swvRenderer_SetTargetPixels(uint8 *renderer,uint8 *graphics);   /* 0x010266B0, no Ghidra function; GUESS: name, see swv21brew.c */
void swvRootInterface_Destroy(uint8 *object,int32 deleting);   /* 0x01029B58 no Ghidra function; GUESS: name, see swv21brew.c */
void swvDepthImage_Destroy(uint8 *image,int32 deleting);   /* 0x01029B74 no Ghidra function; GUESS: name, see swv21brew.c */
void swvWordArray_Destroy(uint8 *array,int32 deleting);   /* 0x01029C6C no Ghidra function; GUESS: name, see swv21brew.c */
void swvIntArray_Destroy(uint8 *array,int32 deleting);   /* 0x01029CC4 GUESS: name, see swv21brew.c */
void swvHalfwordArray_Destroy(uint8 *array,int32 deleting);   /* 0x01029F10 no Ghidra function; GUESS: name, see swv21brew.c */
void swvBackground_Destroy(uint8 *background,int32 deleting);   /* 0x01029F68 no Ghidra function; GUESS: name, see swv21brew.c */
void swvClipVertex_Destroy(uint8 *vertex,int32 deleting);   /* 0x01029FBC no Ghidra function; GUESS: name, see swv21brew.c */
void swvSection_Destroy(uint8 *section,int32 freeIt);   /* 0x01029FC8 no Ghidra function; GUESS: name, see swv21brew.c */
void swvGraphics3D_Destroy(uint8 *g3d,int32 deleting);   /* 0x01029FF8 GUESS: name, see swv21brew.c */
void swvRootTable_Destroy(uint8 *object,int32 deleting);   /* 0x0102A138 no Ghidra function; GUESS: name, see swv21brew.c */
void swvIndexBuffer_Destroy(uint8 *buffer,int32 deleting);   /* 0x0102A154 no Ghidra function; GUESS: name, see swv21brew.c */
void swvProceduralImage_Destroy(uint8 *image,int32 deleting);   /* 0x0102A198 no Ghidra function; GUESS: name, see swv21brew.c */
void swvPolygonMode_Destroy(uint8 *mode,int32 deleting);   /* 0x0102A23C no Ghidra function; GUESS: name, see swv21brew.c */
void swvM3GParser_Destroy(uint8 *parser,int32 deleting);   /* 0x0102A280 no Ghidra function; GUESS: name, see swv21brew.c */
void swvSkinnedMesh_Destroy(uint8 *mesh,int32 deleting);   /* 0x0102A2F4 no Ghidra function; GUESS: name, see swv21brew.c */
void swvVertexArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102A4CC no Ghidra function; GUESS: name, see swv21brew.c */
void swvM3GHeader_Destroy(uint8 *header,int32 deleting);   /* 0x0102A534 no Ghidra function; GUESS: name, see swv21brew.c */
void swvMorphingMesh_Destroy(uint8 *mesh,int32 deleting);   /* 0x0102A5B8 no Ghidra function; GUESS: name, see swv21brew.c */
void swvRandom_Destroy(uint8 *generator,int32 deleting);   /* 0x0102A6D8 no Ghidra function; GUESS: name, see swv21brew.c */
void swvVertexBuffer_Destroy(uint8 *buffer,int32 deleting);   /* 0x0102A6F4 no Ghidra function; GUESS: name, see swv21brew.c */
void swvRayIntersectionBase_Destroy(uint8 *object,int32 deleting);   /* 0x0102A7A8 no Ghidra function; GUESS: name, see swv21brew.c */
void swvSwerveIdentifier_Destroy(uint8 *identifier,int32 deleting);   /* 0x0102A804 no Ghidra function; GUESS: name, see swv21brew.c */
void swvVertexStageVector_Destroy(int32 *vector,int32 deleting);   /* 0x0102A840 no Ghidra function; GUESS: name, see swv21brew.c */
void swvFactoryTable_Destroy(uint8 *table,int32 deleting);   /* 0x0102A84C no Ghidra function; GUESS: name, see swv21brew.c */
void swvSectionStored_Destroy(uint8 *section,int32 freeIt);   /* 0x0102A974, no Ghidra function */
void swvSectionZlib_Destroy(uint8 *section,int32 freeIt);   /* 0x0102A9B0, no Ghidra function */
void swvCompositingMode_Destroy(uint8 *mode,int32 deleting);   /* 0x0102AA04 no Ghidra function; GUESS: name, see swv21brew.c */
void swvRayIntersection_Destroy(uint8 *intersection,int32 deleting);   /* 0x0102AA48, no Ghidra function */
void swvDoublewordArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102AAAC no Ghidra function; GUESS: name, see swv21brew.c */
void swvVertexStage_Destroy(uint8 *stage,int32 deleting);   /* 0x0102AB04 no Ghidra function; GUESS: name, see swv21brew.c */
void swvKeyframeSequence_Destroy(uint8 *sequence,int32 deleting);   /* 0x0102AC8C no Ghidra function; GUESS: name, see swv21brew.c */
void swvRenderer_Destroy(uint8 *renderer,int32 deleting);   /* 0x0102AD0C no Ghidra function; GUESS: name, see swv21brew.c */
void swvAlignmentNodeArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102AFAC GUESS: name, see swv21brew.c */
void swvAlignmentTrackerList_Destroy(uint8 *list,int32 deleting);   /* 0x0102B004 GUESS: name, see swv21brew.c */
void swvGraphics3DLightTransformArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102B0C0 GUESS: name, see swv21brew.c */
void swvGraphics3DLightArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102B13C GUESS: name, see swv21brew.c */
void swvRaster_Destroy(uint8 *raster,int32 deleting);   /* 0x0102B1E8 GUESS: name, see swv21brew.c */
void swvM3GReader_Destroy(uint8 *reader,int32 deleting);   /* 0x0102B204 GUESS: name, see swv21brew.c */
void swvTriangleStripArray_Destroy(uint8 *strips,int32 deleting);   /* 0x0102B324 no Ghidra function; GUESS: name, see swv21brew.c */
void swvRendererLight_Destroy(uint8 *light,int32 deleting);   /* 0x0102B380 no Ghidra function; GUESS: name, see swv21brew.c */
void swvCleanupStack_Destroy(uint8 *stack,int32 deleting);   /* 0x0102B428, no Ghidra function */
void swvMorphTargetArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102B9E4 GUESS: name, see swv21brew.c */
void swvM3GObjectTable_Destroy(uint8 *array,int32 deleting);   /* 0x0102BA3C GUESS: name, see swv21brew.c */
void swvRaySegmentArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102BCD0 GUESS: name, see swv21brew.c */
void swvRaySegmentStack_Destroy(uint8 *stack,int32 deleting);   /* 0x0102BD4C GUESS: name, see swv21brew.c */
void swvSkinBoneArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102BDD0 no Ghidra function; GUESS: name, see swv21brew.c */
void swvSkinBoneEntryArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102BE24 no Ghidra function; GUESS: name, see swv21brew.c */
void swvUserParameterArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102BE9C GUESS: name, see swv21brew.c */
void swvAlignmentTrackerArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102C020 GUESS: name, see swv21brew.c */
void swvWorld_Destroy(uint8 *world,int32 deleting);   /* 0x0102C37C no Ghidra function; GUESS: name, see swv21brew.c */
void swvCamera_Destroy(uint8 *camera,int32 deleting);   /* 0x0102C41C no Ghidra function; GUESS: name, see swv21brew.c */
int32 swvM3GReader_HasExternalReferences(const uint8 *reader);   /* 0x0102DA68 GUESS: name, see swv21brew.c */

/* Named functions (entry points, SDK glue, helper wrappers, identified game code). */
int AEEMod_Load(IShell *pIShell,AEEHelperFuncs *ph,IModule **ppMod);   /* 0x01000000 */
void * swv_memset(void *destination,uint32 value,uint32 byteCount);   /* 0x0100010C */
void *rt_memclr_w(void *destination,uint32 byteCount);   /* 0x01000130 GUESS: name */
int32 swv_setjmp(uint32 *env);   /* 0x01000500 */
uint32 AEEMod_AddRef(IModule *po);   /* 0x010028C8 */
int AEEMod_CreateInstance(IModule *po,IShell *pIShell,AEECLSID ClsId,void **ppObj);   /* 0x010028DC */
uint32 AEEMod_Release(IModule *po);   /* 0x01002910 */
int AEEStaticMod_New(int16 nSize,IShell *pIShell,AEEHelperFuncs *ph,IModule **ppMod,PFNMODCREATEINST pfnMC,PFNFREEMODDATA pfnMF);   /* 0x0100297C */
void swv_TryArm(uint8 *frame);   /* 0x0100500C */
uint8 *swv_Graphics3D_New(void);   /* 0x010098A4 */
void swv_SpanFillGeneric(uint8 *raster);   /* 0x0100A8B4 GUESS: name, see swv21brew.c */
void swv_SpanFillGouraud(uint8 *raster);   /* 0x0100B18C GUESS: name, see swv21brew.c */
void swv_SpanFillTextured(uint8 *raster);   /* 0x0100DFEC GUESS: name, see swv21brew.c */
uint32 swvObj_AddRef(ISwerveObject *po);   /* 0x01011F8C */
int32 swvObj_QueryInterface(ISwerveObject *po,SwerveClassId cls,void **ppo);   /* 0x01011FC4 */
uint32 swvObj_Release(ISwerveObject *po);   /* 0x01012294 */
int32 swv_Matrix4Invert(uint32 *matrix);   /* 0x0101376C GUESS: name, see swv21brew.c */
void swv_NativeRelease(uint8 *object);   /* 0x01019F28 */
void swv_Graphics3D_bindTarget(uint8 *graphics,int32 width,int32 height,int32 pitch,void *pixels,int32 x, int32 y,int32 dx,int32 dy);   /* 0x010202E4 */
uint32 ISwerve_AddRef(ISwerve *po);   /* 0x01024788 */
int ISwerve_CreateObject(ISwerve *po,SwerveClassId cls,void **ppObj);   /* 0x0102479C */
uint32 ISwerve_Release(ISwerve *po);   /* 0x01024978 */
void ISwerve_GetPixelFormat(ISwerve *po,SwervePixelFormat *pFmt);   /* 0x01024A1C */
void ISwerve_GetVersion(ISwerve *po,SwerveVersion *pVer);   /* 0x01024A68 */
uint8 * swv_TryPush(uint8 *frame);   /* 0x01025E98 */
void swv_TryPop(void);   /* 0x01026298 */
void helper_free(void *p);   /* 0x01029908 */
void helper_free(void *p);   /* 0x01029910 */
void * helper_malloc(uint32 size);   /* 0x0102CBF8 */
void * helper_malloc(uint32 size);   /* 0x0102CBFC */
void * swv_New(uint32 size);   /* 0x0102CC00 */
uint32 * swv_GetFpStatusPtr(void);   /* 0x0102CC70 */
int32 swv_Create_AnimationController(void **ppObj);   /* 0x0102CDFC */
void swv_InitVtbl_AnimationController(void **pVtbl);   /* 0x0102CEE4 */
int32 swv_Create_AnimationTrack(void **ppObj);   /* 0x0102D160 */
void swv_InitVtbl_AnimationTrack(void **pVtbl);   /* 0x0102D2B0 */
int32 swv_Create_Appearance(void **ppObj);   /* 0x0102D3CC */
void swv_InitVtbl_Appearance(void **pVtbl);   /* 0x0102D678 */
int32 swv_Create_Ext100(void **ppObj);   /* 0x0102D8AC */
int32 swv_Create_Ext101(void **ppObj);   /* 0x0102D990 */
int32 swv_Create_Background(void **ppObj);   /* 0x0102DA7C */
void swv_InitVtbl_Background(void **pVtbl);   /* 0x0102DC40 */
int32 swv_Create_Camera(void **ppObj);   /* 0x0102E00C */
void swv_InitVtbl_Camera(void **pVtbl);   /* 0x0102E150 */
int32 swv_Create_CompositingMode(void **ppObj);   /* 0x0102E44C */
void swv_InitVtbl_CompositingMode(void **pVtbl);   /* 0x0102E50C */
int32 swv_Create_Fog(void **ppObj);   /* 0x0102E9E0 */
void swv_InitVtbl_Fog(void **pVtbl);   /* 0x0102EABC */
void swv_SetGlobal00(uint32 value);   /* 0x0102ECE8 */
uint32 swv_GetGlobal00(void);   /* 0x0102F464 */
int32 swv_Create_Graphics3D(void **ppObj);   /* 0x0102F904 */
void swv_InitVtbl_Graphics3D(void **pVtbl);   /* 0x0102FA30 */
int IGraphics3D_BindTarget (IGraphics3D *po,uint16 cx,uint16 cy,int nPitch,void *pBits,int x,int y,int dx,int dy);   /* 0x0102FF38 */
int32 swv_Create_Group(void **ppObj);   /* 0x0103028C */
void swv_InitVtbl_Group(void **pVtbl);   /* 0x01030380 */
int32 swv_Create_Image2D(void **ppObj);   /* 0x01030A4C */
void swv_InitVtbl_Image2D(void **pVtbl);   /* 0x01030B84 */
int32 swv_Create_KeyframeSequence(void **ppObj);   /* 0x01032A60 */
void swv_InitVtbl_KeyframeSequence(void **pVtbl);   /* 0x01032AF0 */
int32 swv_Create_Light(void **ppObj);   /* 0x01032DF8 */
void swv_InitVtbl_Light(void **pVtbl);   /* 0x01032F1C */
int32 swv_Create_Loader(void **ppObj);   /* 0x01033634 */
void swv_InitVtbl_Loader(void **pVtbl);   /* 0x01033764 */
int32 swv_Create_Material(void **ppObj);   /* 0x010339C4 */
void swv_InitVtbl_Material(void **pVtbl);   /* 0x01033AC4 */
int32 swv_Create_Mesh(void **ppObj);   /* 0x01033C6C */
void swv_InitVtbl_Mesh(void **pVtbl);   /* 0x01033E44 */
int32 swv_Create_MorphingMesh(void **ppObj);   /* 0x01034200 */
void swv_InitVtbl_MorphingMesh(void **pVtbl);   /* 0x01034384 */
int32 swv_Create_PolygonMode(void **ppObj);   /* 0x01037F40 */
void swv_InitVtbl_PolygonMode(void **pVtbl);   /* 0x01038000 */
int32 swv_Create_RayIntersection(void **ppObj);   /* 0x010382E0 */
void swv_InitVtbl_RayIntersection(void **pVtbl);   /* 0x01038590 */
int32 swv_Create_SkinnedMesh(void **ppObj);   /* 0x01038818 */
void swv_InitVtbl_SkinnedMesh(void **pVtbl);   /* 0x010388E4 */
int32 swv_Create_Sprite3D(void **ppObj);   /* 0x01038C2C */
void swv_InitVtbl_Sprite3D(void **pVtbl);   /* 0x01038DC4 */
int32 swv_Create_DepthImage(void **ppObj);   /* 0x0103927C */
void swv_InitVtbl_DepthImage(void **pVtbl);   /* 0x0103930C */
void * helper_malloc(uint32 size);   /* 0x01039598 */
uint32 swv_ErrorToResult(int32 error);   /* 0x0103976C GUESS: name, see swv21brew.c */
void helper_free(void *p);   /* 0x010398D0 */
uint32 swv_GetGlobal00(void);   /* 0x01039910 */
ISwerve * swv_GetSwerveObject(void);   /* 0x01039938 */
void * helper_GetAppInstance(void);   /* 0x01039960 */
SwerveGlobals * swv_GetGlobals(void);   /* 0x01039978 */
void ** swv_GetVtblCache(void);   /* 0x0103999C */
void * thunk_swv_memset(void *destination,uint32 value,uint32 byteCount);   /* 0x01039DF0 */
int swv_NewSwerve(int16 nSize,IShell *pIShell,IModule *pIModule,ISwerve **ppObj);   /* 0x01039DF4 */
int32 swv_WrapObject(void *pNative,ISwerveObject **ppOut);   /* 0x01039FB4 GUESS: name, see swv21brew.c */
void swv_SetGlobal00(uint32 value);   /* 0x0103AF88 */
int32 swv_Create_Texture2D(void **ppObj);   /* 0x0103B200 */
void swv_InitVtbl_Texture2D(void **pVtbl);   /* 0x0103B32C */
int32 swv_Create_Transform(void **ppObj);   /* 0x0103B68C */
void swv_InitVtbl_Transform(void **pVtbl);   /* 0x0103B768 */
int32 swv_Create_TriangleStripArray(void **ppObj);   /* 0x0103C81C */
void swv_InitVtbl_TriangleStripArray(void **pVtbl);   /* 0x0103C87C */
int32 swv_Create_VertexArray(void **ppObj);   /* 0x0103C9C4 */
void swv_InitVtbl_VertexArray(void **pVtbl);   /* 0x0103CA24 */
int32 swv_Create_VertexBuffer(void **ppObj);   /* 0x0103CC48 */
void swv_InitVtbl_VertexBuffer(void **pVtbl);   /* 0x0103CEB0 */
int32 swv_Create_World(void **ppObj);   /* 0x0103D18C */
void swv_InitVtbl_World(void **pVtbl);   /* 0x0103D2C4 */
float64 swv_f2d(uint32 a);   /* 0x0103EE80 */
uint32 swv_fadd(uint32 a,uint32 b);   /* 0x0103EEE8 */
uint32 swv_frsb(uint32 a,uint32 b);   /* 0x0103F030 */
uint32 swv_fsub(uint32 a,uint32 b);   /* 0x0103F064 */
uint32 swv_frdiv(uint32 a,uint32 b);   /* 0x0103F240 */
uint32 swv_fdiv(uint32 a,uint32 b);   /* 0x0103F250 */
uint32 swv_fcmp_a(uint32 a,uint32 b);   /* 0x0103F428 */
int32 swv_ffix(uint32 a);   /* 0x0103F490 */
uint32 swv_ffltu(uint32 value);   /* 0x0103F4F8 */
uint32 swv_fflt(int32 value);   /* 0x0103F500 */
uint32 swv_fcmp_b(uint32 a,uint32 b);   /* 0x0103F534 */
uint32 swv_fcmp_c(uint32 a,uint32 b);   /* 0x0103F59C */
uint32 swv_fmul(uint32 a,uint32 b);   /* 0x0103F604 */
uint32 swv_fp_status(uint32 mask,uint32 flags);   /* 0x0103F8E8 */

/* No Ghidra function exists for these; bodies are hand-written in the .c file. */
int AEEClsCreateInstance(AEECLSID ClsId, IShell *pIShell, IModule *po, void **ppObj);
void AEEMod_FreeResources(IModule *po, IHeap *ph, IFileMgr *pfm);
void swvObject3D_InsertAnimationTrack(uint8 *tracks,uint8 *track);   /* 0x01002B00 GUESS: name, see swv21brew.c */
SwvSkinBoneSet * swvSkin_CopyBoneSet(SwvSkinBoneSet *destination,const SwvSkinBoneSet *source);   /* 0x01027B40 GUESS: name, see swv21brew.c */
void swvPolygonMode_SetLocalCameraLightingValue(uint8 *mode,int32 enable);   /* 0x0100E4B8 GUESS: name, see swv21brew.c */
void swvPolygonMode_SetPerspectiveCorrectionValue(uint8 *mode,int32 enable);   /* 0x0100E4D0 GUESS: name, see swv21brew.c */
int32 swv_rt_div0(void);   /* 0x01000C44 GUESS: name (ARM's __rt_div0), see swv21brew.c */
void swvM3G_ReadMorphingMesh(uint8 *mesh,uint8 *stream);   /* 0x0101EAFC GUESS: name, see swv21brew.c */
void swvM3G_ReadVertexBuffer(uint8 *buffer,uint8 *stream);   /* 0x0101EBC8 GUESS: name, see swv21brew.c */
void swvM3G_ReadCompositingMode(uint8 *mode,uint8 *stream);   /* 0x0101F024 GUESS: name, see swv21brew.c */
void swvM3G_ReadAnimationController(uint8 *controller,uint8 *stream);   /* 0x0101F640 GUESS: name, see swv21brew.c */
void swvM3G_ReadFog(uint8 *fog,uint8 *stream);   /* 0x0101F6C4 GUESS: name, see swv21brew.c */
void swvM3G_ReadExternalReference(uint8 *reference,uint8 *stream);   /* 0x0101F998 GUESS: name, see swv21brew.c */

/* Not yet identified (auto-named by Ghidra). */
int64 ll_mul_int(uint32 aLow,int32 aHigh,int32 b);   /* 0x01000028 GUESS: name, see swv21brew.c */
int64 ll_sdiv(uint32 aLow,int32 aHigh,uint32 bLow,int32 bHigh);   /* 0x01000030 no Ghidra function; GUESS: name (ARM's _ll_sdiv), see swv21brew.c */
int64 ll_mul(uint32 aLow,int32 aHigh,uint32 bLow,int32 bHigh);   /* 0x0100094C, no Ghidra function; ARM's _ll_mul */
int32 swv_memcmp(const uint8 *a,const uint8 *b,uint32 n);   /* 0x01000080 GUESS: name, see swv21brew.c */
void * swv_memcpy(void *destination,void *source,uint32 byteCount);   /* 0x01000100 GUESS: name, see swv21brew.c */
uint64 swv_memcpy_word_aligned(void *destination,void *source,uint32 byteCount);   /* 0x01000188 GUESS: name, see swv21brew.c */
int64 swv_rt_sdiv(int32 divisor,int32 dividend);   /* 0x010001F4 GUESS: name (ARM's __rt_sdiv: .low the quotient, .high the remainder), see swv21brew.c */
uint64 swv_rt_udiv(uint32 divisor,uint32 dividend);   /* 0x010002C8 GUESS: name (ARM's __rt_udiv: .low the quotient, .high the remainder), see swv21brew.c */
void swv_vec_ctor(uint8 *begin,uint8 *end,int32 step,uint32 ctor);   /* 0x01000388 GUESS: name, see swv21brew.c */
void swv_vec_dtor(uint8 *begin,uint8 *end,int32 step,uint32 dtor);   /* 0x010003CC GUESS: name, see swv21brew.c */
uint8 *swv_vec_new(uint8 *memory,uint32 count,uint32 size,int32 cookie,uint32 ctor);   /* 0x01000414 GUESS: name, see swv21brew.c */
void swv_vec_delete(uint8 *items,uint32 size,uint32 dtor,uint32 dealloc);   /* 0x01000474 GUESS: name, see swv21brew.c */
void swv_longjmp(uint32 *env,int32 val);   /* 0x01000524 GUESS: name, see swv21brew.c */
float64 math_cos(float64 x);   /* 0x01000550 GUESS: name, see swv21brew.c */
uint32 double_to_float_checked(float64 x);   /* 0x0100062C GUESS: name, see swv21brew.c */
float64 math_sin(float64 x);   /* 0x01000728 GUESS: name, see swv21brew.c */
float64 math_sqrt(float64 x);   /* 0x01000810 GUESS: name, see swv21brew.c */
float64 math_tan(float64 x);   /* 0x01000880 GUESS: name, see swv21brew.c */
int32 * set_errno(int32 value);   /* 0x01000938 GUESS: name, see swv21brew.c */
uint64 ll_udiv(uint32 aLow,uint32 aHigh,uint32 bLow,uint32 bHigh);   /* 0x01000964 GUESS: name (ARM's _ll_udiv), see swv21brew.c */
void rt_stack_postlongjmp(uint32 stackLimit,uint32 stackPointer);   /* 0x01000C24 GUESS: name, see swv21brew.c */
int32 c_raise(int32 signal);   /* 0x01000C30 GUESS: name, see swv21brew.c */
void * rt_memset(void *destination,uint32 byteCount,uint32 pattern);   /* 0x01000C54 GUESS: name, see swv21brew.c */
uint64 rt_memcpy(void *destination,void *source,uint32 byteCount);   /* 0x01000C94 GUESS: name, see swv21brew.c */
float64 math_kernel_cos(float64 x,float64 y);   /* 0x01000D48 GUESS: name, see swv21brew.c */
float64 math_frexp(float64 x,int32 *exponent);   /* 0x01000F1C GUESS: name, see swv21brew.c */
int32 math_rem_pio2(float64 x,float64 *y);   /* 0x01000F94 GUESS: name, see swv21brew.c */
float64 math_kernel_sin(float64 x,float64 y,int32 tail);   /* 0x01001474 GUESS: name, see swv21brew.c */
float64 math_kernel_tan(float64 x,float64 y,int32 iy);   /* 0x010015EC GUESS: name, see swv21brew.c */
float64 float_raise_exception(uint32 aLow,uint32 aHigh,uint32 bLow,uint32 bHigh,uint32 control);   /* 0x010019E0 GUESS: name, see swv21brew.c */
int32 raise_signal_and_exit(int32 signal,int32 type);   /* 0x01001A40 GUESS: name, see swv21brew.c */
float64 math_polynomial(const float64 *table,int32 count,float64 x);   /* 0x01001A58 GUESS: name, see swv21brew.c */
int32 raise_signal(int32 signal,int32 type);   /* 0x01001BB4 GUESS: name, see swv21brew.c */
int32 semihosting_exit(void);   /* 0x01001C18 GUESS: name, see swv21brew.c */
int32 default_signal_handler(int32 signal,int32 type);   /* 0x01001C30 GUESS: name, see swv21brew.c */
int32 debug_write_char(char character);   /* 0x01001D94 GUESS: name, see swv21brew.c */
void swvObject3D_AddAnimationTrackValue(uint8 *object,uint8 *track);   /* 0x01002A58 JSR-184 1.1, see swv21brew.c */
int32 swvSkinnedMesh_FindOrAddBone(uint8 *mesh,uint8 *bone);   /* 0x01002C70 GUESS: name, see swv21brew.c */
void swvGroup_AddChildValue(uint8 *group,uint8 *child);   /* 0x01002D60 GUESS: name, see swv21brew.c */
int32 swvGraphics3D_AddLightValue(uint8 *graphics,uint8 *light,const uint8 *transform);   /* 0x01002DFC JSR-184 1.1, see swv21brew.c */
void swvMorphingMesh_AddWeighted(uint8 *mesh,const uint8 *array,int32 count,uint32 weight,int32 offset,int32 componentSize);   /* 0x01002EF8 GUESS: name, see swv21brew.c */
void swvRenderer_AddRenderItem(uint8 *renderer,uint8 *node,int32 submesh,int32 blended,int32 layer,int32 *depth);   /* 0x0100300C GUESS: name, see swv21brew.c */
void swvAlignmentTracker_AddNode(uint8 *tracker,uint8 *node);   /* 0x010031A0 GUESS: name, see swv21brew.c */
void swvSkinnedMesh_AddTransformValue(uint8 *mesh,uint8 *bone,int32 weight,int32 firstVertex,int32 numVertices);   /* 0x01003234 GUESS: name, see swv21brew.c */
int32 swvSkin_FindOrAddBoneSet(uint8 *mesh,const SwvSkinBoneSet *boneSet);   /* 0x010033A4 GUESS: name, see swv21brew.c */
int32 swvM3GReader_CollectRoots(uint8 *reader);   /* 0x01003408 GUESS: name, see swv21brew.c */
void swvNode_AlignSubtree(uint8 *node,uint8 *reference);   /* 0x01003474 GUESS: name, see swv21brew.c */
void swvNode_AlignValue(uint8 *node,uint8 *reference);   /* 0x010034CC JSR-184 1.1, see swv21brew.c */
void swvImage2D_AllocatePlanes(uint8 *image,int32 paletteSize);   /* 0x0100350C GUESS: name, see swv21brew.c */
void swvTransformable_UnshareComponents(uint8 *transformable);   /* 0x01003604 GUESS: name, see swv21brew.c */
uint8 *swvVec3Array_Allocate(uint8 *array,int32 capacity);   /* 0x01003758 GUESS: name, see swv21brew.c */
uint8 *swvVertexStageEntryArray_Allocate(uint8 *array,int32 capacity);   /* 0x010037A0 GUESS: name, see swv21brew.c */
uint8 *swvClipVertexArray_Allocate(uint8 *array,int32 capacity);   /* 0x010037F0 GUESS: name, see swv21brew.c */
uint8 *swvVertexStageVectorArray_Allocate(uint8 *array,int32 capacity);   /* 0x0100385C GUESS: name, see swv21brew.c */
uint8 *swvRendererLightArray_Allocate(uint8 *array,int32 capacity);   /* 0x010038C8 GUESS: name, see swv21brew.c */
uint32 *swvCleanupFrameArray_Allocate(uint8 *array,int32 capacity);   /* 0x01003910 no Ghidra function; GUESS: name, see swv21brew.c */
int32 swvGroup_AnimateReferences(uint8 *group,int32 worldTime,int32 validity,int32 pass);   /* 0x01003B00 GUESS: name, see swv21brew.c */
int32 swvWorld_AnimateReferences(uint8 *world,int32 worldTime,int32 validity,int32 pass);   /* 0x01003BE8 GUESS: name, see swv21brew.c */
int32 swvObject3D_AnimateValue(uint8 *object,int32 worldTime,int32 pass);   /* 0x01003C38 JSR-184 1.1, see swv21brew.c */
void swvReferencedFlagArray_Append(uint8 *array,const uint32 *value);   /* 0x0100400C GUESS: name, see swv21brew.c */
void swvIntArray_Append(uint8 *array,const uint32 *value);   /* 0x0100406C GUESS: name, see swv21brew.c */
void swvByteArray_Append(uint8 *array,const uint8 *value);   /* 0x010040CC GUESS: name, see swv21brew.c */
void swvM3GObjectTable_Append(uint8 *array,const uint32 *value);   /* 0x0100412C GUESS: name, see swv21brew.c */
SwvSkinBoneSet * swvSkin_AppendBoneSet(uint8 *list,const SwvSkinBoneSet *boneSet);   /* 0x0100418C GUESS: name, see swv21brew.c */
uint32 swvExt_AddRef(SwvExtObject *object);   /* 0x010041EC GUESS: name, see swv21brew.c */
uint32 swvExt_Release(SwvExtObject *object);   /* 0x01004200 GUESS: name, see swv21brew.c */
int32 swvArchiveEntry_Read(SwvExtObject *entry,void *buffer,uint32 count);   /* 0x01004250 GUESS: name, see swv21brew.c */
void swvArchive_EnumInit(SwvExtObject *archive);   /* 0x010042BC GUESS: name, see swv21brew.c */
int32 swvArchive_EnumNext(SwvExtObject *archive,uint32 *size,char **name);   /* 0x010042D0 GUESS: name, see swv21brew.c */
int32 swvArchive_Open(SwvExtObject *archive,const char *path);   /* 0x01004380 GUESS: name, see swv21brew.c */
int32 swvArchive_OpenEntry(SwvExtObject *archive,const char *name,uint32 *size,SwvExtObject **ppEntry);   /* 0x01004638 GUESS: name, see swv21brew.c */
int32 swvSkin_BoneSetsEqual(uint8 *mesh,const uint16 *a,const uint16 *b);   /* 0x010047B0 GUESS: name, see swv21brew.c */
uint8 *swv_AssignReference(uint8 *old,uint8 *object);   /* 0x01004848 GUESS: name, see swv21brew.c */
int32 swvM3GReader_InitObjectTable(uint8 *reader);   /* 0x0100486C GUESS: name, see swv21brew.c */
uint8 *swvNode_TransformTo(uint8 *node,uint8 *target,uint32 *matrix);   /* 0x010048E4 GUESS: name, see swv21brew.c */
void swvSprite3D_CropTexCoords(const uint8 *sprite,int32 *s0,int32 *t0,int32 *s1,int32 *t1);   /* 0x01004A68 GUESS: name, see swv21brew.c */
void swv_SetupFlatDither(uint8 *raster);   /* 0x01004B54 GUESS: name, see swv21brew.c */
int32 swvKeyframeSequence_ValidCount(const SwvKeyframeSequence *sequence);   /* 0x01004C0C GUESS: name, see swv21brew.c */
int32 swvKeyframeSequence_KeyframeWords(const SwvKeyframeSequence *sequence);   /* 0x01004C30 GUESS: name, see swv21brew.c */
void swvKeyframeSequence_BuildTangents(SwvKeyframeSequence *sequence,int32 quaternions);   /* 0x01004C4C GUESS: name, see swv21brew.c */
void swv_ColourClamp(int32 *colour);   /* 0x01004FB8 GUESS: name, see swv21brew.c */
void swvCleanupStack_Unwind(uint8 *stack);   /* 0x01005028 GUESS: name, see swv21brew.c */
void swvCleanupFrame_DestroyAll(uint8 *frame);   /* 0x010050AC GUESS: name, see swv21brew.c */
void swvRenderer_ClearBackground(uint8 *renderer,uint8 *background,uint8 *camera);   /* 0x01005104 GUESS: name, see swv21brew.c */
void swvRenderer_ResetVertexStages(uint8 *renderer);   /* 0x01005EB8 GUESS: name, see swv21brew.c */
void swvGraphics3D_ResetRenderer(uint8 *graphics);   /* 0x01005F0C GUESS: name, see swv21brew.c */
void swvRenderer_ClearDepthRect(uint8 *renderer,int32 x,int32 y,int32 width,int32 height);   /* 0x01005F28 GUESS: name, see swv21brew.c */
void swvGraphics3D_ClearValue(uint8 *graphics,uint8 *background);   /* 0x01005F88 JSR-184 1.1, see swv21brew.c */
void swvVertexStage_Reset(uint8 *stage);   /* 0x01006020 GUESS: name, see swv21brew.c */
void swv_RasterClippedSpan(uint8 *raster);   /* 0x01006078 GUESS: name, see swv21brew.c */
int swvRenderer_ClipPlane(int param_1,int param_2,uint param_3);   /* 0x01006240 GUESS: name, see swv21brew.c */
uint8 *swvImage2D_CopyFrom(uint8 *image,uint8 *source);   /* 0x01006438 GUESS: name, see swv21brew.c */
uint8 *swvProceduralImageArray_CopyFrom(uint8 *holder,const uint8 *source);   /* 0x010064C4 GUESS: name, see swv21brew.c */
uint8 *swvObject3D_CopyFrom(uint8 *object,uint8 *source);   /* 0x01006518 GUESS: name, see swv21brew.c */
uint8 *swvAppearance_CopyFrom(uint8 *appearance,uint8 *source);   /* 0x01006650 GUESS: name, see swv21brew.c */
uint8 *swvProceduralImage_CopyFrom(uint8 *image,uint8 *source);   /* 0x01006750 GUESS: name, see swv21brew.c */
uint8 *swvSkinnedMesh_CopyFrom(uint8 *mesh,uint8 *source);   /* 0x01006810 GUESS: name, see swv21brew.c */
uint8 *swvMorphingMesh_CopyFrom(uint8 *mesh,uint8 *source);   /* 0x01006918 GUESS: name, see swv21brew.c */
uint8 *swvVertexBuffer_CopyFrom(uint8 *buffer,uint8 *source);   /* 0x01006A10 GUESS: name, see swv21brew.c */
uint8 *swvTransformable_CopyFrom(uint8 *transformable,uint8 *source);   /* 0x01006B38 GUESS: name, see swv21brew.c */
uint8 *swvMesh_CopyFrom(uint8 *mesh,uint8 *source);   /* 0x01006C1C GUESS: name, see swv21brew.c */
uint8 *swvNode_CopyFrom(uint8 *node,uint8 *source);   /* 0x01006DA4 GUESS: name, see swv21brew.c */
uint8 *swvSprite3D_CopyFrom(uint8 *sprite,uint8 *source);   /* 0x01006EFC GUESS: name, see swv21brew.c */
uint8 *swvImage2D_Clone(uint8 *image);   /* 0x01006F8C GUESS: name, see swv21brew.c */
uint8 *swvMaterial_Clone(uint8 *material);   /* 0x01006FEC GUESS: name, see swv21brew.c */
uint8 *swvObject3D_Clone(uint8 *object);   /* 0x01007064 GUESS: name, see swv21brew.c */
uint8 *swvDepthImage_Clone(uint8 *image);   /* 0x010070C4 GUESS: name, see swv21brew.c */
uint8 *swvTexture2D_Clone(uint8 *texture);   /* 0x01007164 GUESS: name, see swv21brew.c */
uint8 *swvAppearance_Clone(uint8 *appearance);   /* 0x01007210 GUESS: name, see swv21brew.c */
uint8 *swvBackground_Clone(uint8 *background);   /* 0x01007270 GUESS: name, see swv21brew.c */
uint8 *swvProceduralImage_Clone(uint8 *image);   /* 0x0100732C GUESS: name, see swv21brew.c */
uint8 *swvPolygonMode_Clone(uint8 *mode);   /* 0x010073C8 GUESS: name, see swv21brew.c */
uint8 *swvSkinnedMesh_Clone(uint8 *mesh);   /* 0x01007430 GUESS: name, see swv21brew.c */
uint8 *swvVertexArray_Clone(uint8 *array);   /* 0x0100748C GUESS: name, see swv21brew.c */
uint8 *swvMorphingMesh_Clone(uint8 *mesh);   /* 0x01007554 GUESS: name, see swv21brew.c */
uint8 *swvVertexBuffer_Clone(uint8 *buffer);   /* 0x010075C4 GUESS: name, see swv21brew.c */
uint8 *swvAnimationTrack_Clone(uint8 *track);   /* 0x01007624 GUESS: name, see swv21brew.c */
uint8 *swvCompositingMode_Clone(uint8 *mode);   /* 0x010076E0 GUESS: name, see swv21brew.c */
uint8 *swvKeyframeSequence_Clone(uint8 *sequence);   /* 0x01007780 GUESS: name, see swv21brew.c */
uint8 *swvTriangleStripArray_Clone(uint8 *strips);   /* 0x01007864 GUESS: name, see swv21brew.c */
uint8 *swvAnimationController_Clone(uint8 *controller);   /* 0x010078F4 GUESS: name, see swv21brew.c */
uint8 *swvFog_Clone(uint8 *fog);   /* 0x01007984 GUESS: name, see swv21brew.c */
uint8 *swvMesh_Clone(uint8 *mesh);   /* 0x01007A0C GUESS: name, see swv21brew.c */
uint8 *swvGroup_Clone(uint8 *group);   /* 0x01007A7C GUESS: name, see swv21brew.c */
uint8 *swvLight_Clone(uint8 *light);   /* 0x01007AEC GUESS: name, see swv21brew.c */
uint8 *swvWorld_Clone(uint8 *world);   /* 0x01007B94 GUESS: name, see swv21brew.c */
uint8 *swvCamera_Clone(uint8 *camera);   /* 0x01007C50 GUESS: name, see swv21brew.c */
uint8 *swvSprite3D_Clone(uint8 *sprite);   /* 0x01007D04 GUESS: name, see swv21brew.c */
void swvImage2D_InitFromPixelsValue(uint8 *image,int32 format,int32 width,int32 height,int32 length,const uint8 *pixels);   /* 0x01007D70 GUESS: name, see swv21brew.c */
void swvImage2D_InitFromPaletteValue(uint8 *image,int32 format,int32 width,int32 height,int32 indexLength,const uint8 *indices,int32 paletteLength,const uint8 *palette);   /* 0x01007E30 GUESS: name, see swv21brew.c */
void swvImage2D_InitEmptyValue(uint8 *image,int32 format,int32 width,int32 height,int32 immutable);   /* 0x01007F40 GUESS: name, see swv21brew.c */
uint16 *swvDepthImage_InitValue(uint8 *image,int32 width,int32 height,int32 length,const uint8 *data);   /* 0x01007F8C GUESS: name, see swv21brew.c */
uint16 *swvDepthImage_InitEmptyValue(uint8 *image,int32 width,int32 height);   /* 0x0100800C GUESS: name, see swv21brew.c */
void thunk_swvTexture2D_SetImageValue(uint8 *texture,uint8 *image);   /* 0x01008064 */
int32 thunk_swvTransform_SetValue(uint8 *transform,const uint8 *source);   /* 0x01008068 */
void swvSection_SetSink(uint8 *section,void *sink);
void swvProceduralImage_SetDefaultCurves(uint8 *image);   /* 0x01008074 GUESS: name, see swv21brew.c */
void swvSkinnedMesh_InitSingleValue(uint8 *mesh,uint8 *vertexBuffer,uint8 *indexBuffer,uint8 *appearance, uint8 *skeleton);   /* 0x010080E4 GUESS: name, see swv21brew.c */
void swvSkinnedMesh_InitValue(uint8 *mesh,uint8 *vertexBuffer,int32 submeshCount,uint8 **indexBuffers, int32 appearanceCount,uint8 **appearances,uint8 *skeleton);   /* 0x01008104 GUESS: name, see swv21brew.c */
void swvVertexArray_InitValue(uint8 *array,int32 vertexCount,int32 componentCount,int32 componentSize);   /* 0x01008144 GUESS: name, see swv21brew.c */
void swvMorphingMesh_InitSingleValue(uint8 *mesh,uint8 *vertexBuffer,uint32 targetCount,uint8 **targets,uint8 *indexBuffer,uint8 *appearance);   /* 0x01008184 GUESS: name, see swv21brew.c */
void swvMorphingMesh_InitValue(uint8 *mesh,uint8 *vertexBuffer,int32 targetCount,uint8 **targets, int32 submeshCount,uint8 **indexBuffers,int32 appearanceCount,uint8 **appearances);   /* 0x010081EC GUESS: name, see swv21brew.c */
void swvFactoryTable_Init(uint8 *table);   /* 0x010082CC no Ghidra function; GUESS: name, see swv21brew.c */
void swvAnimationTrack_InitValue(uint8 *track,uint8 *sequence,int32 property);   /* 0x010082F0 GUESS: name, see swv21brew.c */
uint32 swvSectionZlib_Init(uint8 *section,void *sink);
void swvKeyframeSequence_Construct(SwvKeyframeSequence *sequence,int32 keyframeCount,int32 componentCount,int32 interpolation);   /* 0x01008398 GUESS: name, see swv21brew.c */
void swvTriangleStripArray_InitExplicitValue(uint8 *array,int32 indexCount,const int32 *indices,int32 stripCount,const int32 *stripLengths);   /* 0x0100844C JSR-184 1.1, see swv21brew.c */
void swvTriangleStripArray_InitImplicitValue(uint8 *array,int32 firstIndex,int32 stripCount,const int32 *stripLengths);   /* 0x01008540 JSR-184 1.1, see swv21brew.c */
void swvMesh_InitSingleValue(uint8 *mesh,uint8 *vertexBuffer,uint8 *indexBuffer,uint8 *appearance);   /* 0x010085E8 GUESS: name, see swv21brew.c */
void swvMesh_InitValue(uint8 *mesh,uint8 *vertexBuffer,int32 submeshCount,uint8 **indexBuffers, int32 appearanceCount,uint8 **appearances);   /* 0x01008624 GUESS: name, see swv21brew.c */
void swvAlignmentTracker_SetReference(uint8 *tracker,uint8 *reference);   /* 0x01008744 GUESS: name, see swv21brew.c */
void swvVertexStageEntryArray_Move(uint8 *array,uint8 *source,uint8 *destination,int32 count);   /* 0x01008C54 GUESS: name, see swv21brew.c */
uint8 *swvGraphics3D_BindWorld(uint8 *graphics,uint8 *world);   /* 0x01009638 GUESS: name, see swv21brew.c */
void swvRenderer_CopyDepthImage(uint8 *renderer,int32 x,int32 y,int32 width,int32 height,int32 u,int32 v,int32 du,int32 dv,int32 stride,int32 imageWidth,int32 imageHeight);   /* 0x0100973C GUESS: name, see swv21brew.c */
uint8 *swvFactory_New(int32 type);   /* 0x01009860 GUESS: name, see swv21brew.c */
void swvFactoryTable_Create(void);   /* 0x010098FC GUESS: name, see swv21brew.c */
uint8 *swvSection_CreateStored(void *sink);
uint8 *swvSection_CreateZlib(void *sink);
uint8 * swvPick_NewRecord(void);   /* 0x01009A04 GUESS: name, see swv21brew.c */
uint8 *swvRenderer_New(void);   /* 0x01009AD0 GUESS: name, see swv21brew.c */
uint8 *swvM3GReader_New(void);   /* 0x01009B80 GUESS: name, see swv21brew.c */
int32 swvSectionZlib_Feed(uint8 *section,const uint8 *data,int32 length);
void swvEngineState_FreeErrorFrames(void);   /* 0x01009C20 GUESS: name, see swv21brew.c */
void swvEngineState_DestroyCleanupStack(void);   /* 0x01009C48 GUESS: name, see swv21brew.c */
void swvEngineState_DestroyFactoryTable(void);   /* 0x01009CB0 GUESS: name, see swv21brew.c */
void swvAlignmentTracker_Clear(uint8 *tracker);   /* 0x01009E54 GUESS: name, see swv21brew.c */
int32 *swvVertexStage_ProjectedVertex(uint8 *stage,int32 index,int32 *reciprocal);   /* 0x01009EAC GUESS: name, see swv21brew.c */
void swvNode_AlignOne(uint8 *node,uint8 *reference);   /* 0x0100A02C GUESS: name, see swv21brew.c */
uint32 swvVertexStage_BuildMatrices(uint8 *stage,const uint32 *matrix,int32 wantVisible);   /* 0x0100A470 GUESS: name, see swv21brew.c */
void swvRenderer_ClipTriangle(int param_1);   /* 0x0100A624 GUESS: name, see swv21brew.c */
void swv_SpanFillFlatDithered(uint8 *raster);   /* 0x0100A820 GUESS: name, see swv21brew.c */
void swv_SpanFillTexturedModulated(uint8 *raster);   /* 0x0100AC0C GUESS: name, see swv21brew.c */
int32 swv_RasterQuadBlit(uint8 *raster,int32 scaled);   /* 0x0100B280 GUESS: name, see swv21brew.c */
void swv_RasterQuad(uint8 *raster,int32 scaled,uint8 *vertex0,uint8 *vertex1,uint8 *vertex2,uint8 *vertex3);   /* 0x0100BAE0 GUESS: name, see swv21brew.c */
void swv_SpanFillTexturedGeneric(uint8 *raster);   /* 0x0100BB68 GUESS: name, see swv21brew.c */
void swv_SpanFillGouraudAlpha(uint8 *raster);   /* 0x0100C7A0 GUESS: name, see swv21brew.c */
void swv_SpanFillTexturedBlended(uint8 *raster);   /* 0x0100C92C GUESS: name, see swv21brew.c */
void swv_RasterTriangle(uint8 *raster,uint8 *vertex0,uint8 *vertex1,uint8 *vertex2);   /* 0x0100CEF4 GUESS: name, see swv21brew.c */
void swv_RasterTriangleSetup(uint8 *raster);   /* 0x0100CF00 GUESS: name, see swv21brew.c */
int32 swvVertexArray_GetComponent(uint8 *array,int32 vertex,int32 component);   /* 0x0100E490 GUESS: name, see swv21brew.c */
void swvQuaternion_Exp(uint32 *quaternion);   /* 0x0100E4E8 GUESS: name, see swv21brew.c */
uint8 *swvImage2D_New(void);   /* 0x0100E5B0 GUESS: name, see swv21brew.c */
uint8 *swvMaterial_New(void);   /* 0x0100E5D4 GUESS: name, see swv21brew.c */
uint8 *swvDepthImage_New(void);   /* 0x0100E63C GUESS: name, see swv21brew.c */
uint8 *swvTexture2D_New(void);   /* 0x0100E6B8 GUESS: name, see swv21brew.c */
uint8 *swvTransform_New(void);   /* 0x0100E6DC GUESS: name, see swv21brew.c */
uint8 *swvAppearance_New(void);   /* 0x0100E700 GUESS: name, see swv21brew.c */
uint8 *swvBackground_New(void);   /* 0x0100E724 GUESS: name, see swv21brew.c */
uint8 *swvProceduralImage_New(void);   /* 0x0100E798 GUESS: name, see swv21brew.c */
uint8 *swvPolygonMode_New(void);   /* 0x0100E7EC GUESS: name, see swv21brew.c */
uint8 *swvSkinnedMesh_New(void);   /* 0x0100E810 GUESS: name, see swv21brew.c */
uint8 *swvVertexArray_New(void);   /* 0x0100E900 GUESS: name, see swv21brew.c */
uint8 *swvMorphingMesh_New(void);   /* 0x0100E924 GUESS: name, see swv21brew.c */
uint8 *swvVertexBuffer_New(void);   /* 0x0100E948 GUESS: name, see swv21brew.c */
uint8 *swvAnimationTrack_New(void);   /* 0x0100E96C GUESS: name, see swv21brew.c */
uint8 *swvCompositingMode_New(void);   /* 0x0100E990 GUESS: name, see swv21brew.c */
uint8 * swvRayIntersection_New(void);   /* 0x0100E9B4 GUESS: name, see swv21brew.c */
uint8 *swvKeyframeSequence_New(void);   /* 0x0100EA80 GUESS: name, see swv21brew.c */
uint8 *swvTriangleStripArray_New(void);   /* 0x0100EAA4 GUESS: name, see swv21brew.c */
uint8 *swvAnimationController_New(void);   /* 0x0100EAC8 GUESS: name, see swv21brew.c */
uint8 *swvFog_New(void);   /* 0x0100EAEC GUESS: name, see swv21brew.c */
uint8 *swvMesh_New(void);   /* 0x0100EB10 GUESS: name, see swv21brew.c */
uint8 *swvExternalReference_New(void);   /* 0x0100EB34 GUESS: name, see swv21brew.c */
uint8 *swvGroup_New(void);   /* 0x0100EB58 GUESS: name, see swv21brew.c */
uint8 *swvLight_New(void);   /* 0x0100EB7C GUESS: name, see swv21brew.c */
uint8 *swvWorld_New(void);   /* 0x0100EBF8 GUESS: name, see swv21brew.c */
uint8 *swvCamera_New(void);   /* 0x0100EC1C GUESS: name, see swv21brew.c */
uint8 *swvSprite3D_New(void);   /* 0x0100EC40 GUESS: name, see swv21brew.c */
void swv_FillRect(uint8 *raster,int32 x,int32 y,int32 width,int32 height,uint16 colour,uint8 alpha);   /* 0x0100ECA0 GUESS: name, see swv21brew.c */
uint8 *swvNode_FindCopy(const uint8 *node,const uint8 *original,uint8 *copy);   /* 0x0100ED84 GUESS: name, see swv21brew.c */
int32 swvSkin_VertexBones(const uint8 *mesh,uint32 vertex,int32 *bones);   /* 0x0100EDD4 GUESS: name, see swv21brew.c */
uint8 *swvObject3D_FindValue(uint8 *object,int32 userId);   /* 0x0100EEF0 JSR-184 1.1, see swv21brew.c */
void swv_ColourScale(int32 *colour,int32 factor);   /* 0x0100EFE4 GUESS: name, see swv21brew.c */
void swvNode_RemapAlignment(uint8 *copy,uint8 *node,const uint8 *original,uint8 *copyRoot);   /* 0x0100F030 GUESS: name, see swv21brew.c */
int32 swvImage2D_AlphaStride(const uint8 *image);   /* 0x0100F154 GUESS: name, see swv21brew.c */
int32 swvObject3D_AnimationTrackCount(const uint8 *object);   /* 0x0100F170 JSR-184 1.1, see swv21brew.c */
void *swvObject3D_AnimationTrack(const uint8 *object,int32 index);   /* 0x0100F184 JSR-184 1.1, see swv21brew.c */
uint8 *swvMesh_AppearanceValue(const uint8 *mesh,int32 index);   /* 0x0100F1C8 GUESS: name, see swv21brew.c */
void swv_QuaternionToAngleAxis(const uint32 *quaternion,uint32 *axis,uint32 *angle);   /* 0x0100F1FC GUESS: name, see swv21brew.c */
void swvNode_AlignmentVector(uint32 *out,uint8 *node,const uint32 *matrix,int32 target);   /* 0x0100F350 GUESS: name, see swv21brew.c */
void swvVertexArray_ScaledMax(uint32 *corner,uint8 *positions,uint32 scale,const uint32 *bias);   /* 0x0100F3CC GUESS: name, see swv21brew.c */
void swvVertexArray_ScaledMin(uint32 *corner,uint8 *positions,uint32 scale,const uint32 *bias);   /* 0x0100F450 GUESS: name, see swv21brew.c */
undefined4 * swvSkinnedMesh_BoneMatrix(int param_1,int param_2,undefined4 param_3,undefined4 param_4);   /* 0x0100F4DC GUESS: name, see swv21brew.c */
int32 swvGraphics3D_Property(uint32 index);   /* 0x0100F530 GUESS: name, see swv21brew.c */
int32 swvGroup_ChildCount(const uint8 *group);   /* 0x0100F594 JSR-184 1.1, see swv21brew.c */
uint8 *swvGroup_NthChild(const uint8 *group,int32 *index);   /* 0x0100F5B4 GUESS: name, see swv21brew.c */
uint8 *swvGroup_Child(const uint8 *group,int32 index);   /* 0x0100F5DC JSR-184 1.1, see swv21brew.c */
uint32 swvMaterial_Color(const uint8 *material,int32 target);   /* 0x0100F620 GUESS: name, see swv21brew.c */
void swvTransformable_ToTransform(uint8 *transformable,uint8 *transform);   /* 0x0100F654 GUESS: name, see swv21brew.c */
int32 swvPolygonMode_Culling(const uint8 *mode);   /* 0x0100F6D8 GUESS: name, see swv21brew.c */
int32 swvImage2D_StorageFormat(const uint8 *image);   /* 0x0100F6F8 GUESS: name, see swv21brew.c */
int32 swvImage2D_Height(const uint8 *image);   /* 0x0100F714 GUESS: name, see swv21brew.c */
int32 swvProceduralImage_Height(uint8 *image);   /* 0x0100F71C GUESS: name, see swv21brew.c */
uint8 *swvMesh_IndexBufferValue(const uint8 *mesh,int32 index);   /* 0x0100F734 GUESS: name, see swv21brew.c */
uint8 *swv_ErrorFramesIfAny(void);   /* 0x0100F768 GUESS: name, see swv21brew.c */
uint8 *swv_EngineMarkerIfAny(void);   /* 0x0100F780 GUESS: name, see swv21brew.c */
uint8 *swv_CleanupStackIfAny(void);   /* 0x0100F798 GUESS: name, see swv21brew.c */
uint8 *swvPickState_Get(void);   /* 0x0100F7B0 GUESS: name, see swv21brew.c */
uint8 *swv_ErrorFrames(void);   /* 0x0100F7D0 GUESS: name, see swv21brew.c */
uint8 * swvPick_Record(void);   /* 0x0100F7E0 GUESS: name, see swv21brew.c */
uint8 *swvAlignment_Trackers(void);   /* 0x0100F810 GUESS: name, see swv21brew.c */
uint8 *swv_CleanupStack(void);   /* 0x0100F8E8 GUESS: name, see swv21brew.c */
uint32 *swvTransformable_CompositeMatrix(uint8 *transformable);   /* 0x0100F8F8 GUESS: name, see swv21brew.c */
uint32 *swvCamera_ProjectionMatrix(uint8 *camera);   /* 0x0100F910 GUESS: name, see swv21brew.c */
uint32 *swvNode_WorldMatrix(uint8 *node);   /* 0x0100F950 GUESS: name, see swv21brew.c */
uint32 *swvCamera_UpdatedProjectionMatrix(uint8 *camera);   /* 0x0100F9E4 GUESS: name, see swv21brew.c */
int32 swvVertexArray_UpdateBounds(uint8 *array);   /* 0x0100F9F8 GUESS: name, see swv21brew.c */
uint32 swv_Matrix4ScaleBound(const uint32 *matrix);   /* 0x0100FAC0 GUESS: name, see swv21brew.c */
uint8 * swvMorphingMesh_BlendAttribute(uint8 *mesh,int32 attribute);   /* 0x0100FB34 GUESS: name, see swv21brew.c */
int32 swvExternalReference_CopyURI(const uint8 *reference,int32 size,uint8 *buffer);   /* 0x0100FDB8 no Ghidra function; GUESS: name, see swv21brew.c */
int32 *swvVertexStage_Normal(uint8 *stage,int32 index);   /* 0x0100FDEC GUESS: name, see swv21brew.c */
int swvSkinnedMesh_BoneSetMatrix(int param_1,int param_2);   /* 0x0100FE8C GUESS: name, see swv21brew.c */
uint16 *swvImage2D_Palette(const uint8 *image);   /* 0x0100FFE4 GUESS: name, see swv21brew.c */
int32 swvImage2D_ColourStride(const uint8 *image);   /* 0x0100FFFC GUESS: name, see swv21brew.c */
uint32 swv_ColourToRGB565(const int32 *colour);   /* 0x01010008 GUESS: name, see swv21brew.c */
void *swvImage2D_Pixels(uint8 *image);   /* 0x01010084 GUESS: name, see swv21brew.c */
uint32 swvAnimationController_Position(const uint8 *controller,int32 worldTime);   /* 0x01010094 JSR-184 1.1, see swv21brew.c */
uint8 *swvVertexBuffer_GetPositionsValue(const uint8 *buffer,int32 length,uint32 *scaleBias);   /* 0x010100F0 JSR-184 1.1, see swv21brew.c */
int32 *swvVertexStage_TexCoord(uint8 *stage,int32 index);   /* 0x01010148 GUESS: name, see swv21brew.c */
int32 swvCamera_GetProjectionTransformValue(uint8 *camera,uint8 *transform);   /* 0x010102C8 JSR-184 1.1, see swv21brew.c */
int32 swvCamera_GetProjectionParamsValue(const uint8 *camera,int32 length,uint32 *params);   /* 0x01010320 JSR-184 1.1, see swv21brew.c */
void swvRayIntersection_GetRayValue(const uint8 *ray,int32 length,uint32 *out);   /* 0x01010384 JSR-184 1.1, see swv21brew.c */
int32 swvObject3D_References(uint8 *object,int32 max,uint8 **out);   /* 0x010103D4 JSR-184 1.1, see swv21brew.c */
uint8 *swvMorphingMesh_MorphedBuffer(uint8 *mesh);   /* 0x010104F0 GUESS: name, see swv21brew.c */
int32 swvPolygonMode_Shading(const uint8 *mode);   /* 0x010106F8 GUESS: name, see swv21brew.c */
void swvVertexStage_EyeVertex(uint8 *stage,int32 index,int32 **vector,int32 *w,int32 *shift);   /* 0x0101070C GUESS: name, see swv21brew.c */
uint32 swvAnimationController_Speed(const uint8 *controller);   /* 0x01010818 JSR-184 1.1, see swv21brew.c */
uint8 *swvVertexBuffer_GetTexCoordsValue(const uint8 *buffer,uint32 index,int32 length,uint32 *scaleBias);   /* 0x01010828 JSR-184 1.1, see swv21brew.c */
int32 swvNode_GetTransformToValue(uint8 *node,uint8 *target,uint8 *transform);   /* 0x010108D4 JSR-184 1.1, see swv21brew.c */
uint32 *swvTransformable_GetMatrix(const uint8 *transformable,uint8 *transform);   /* 0x01010924 GUESS: name, see swv21brew.c */
undefined4 swvSkinnedMesh_SkinnedBuffer(int param_1);   /* 0x01010938 GUESS: name, see swv21brew.c */
int32 swvNode_Depth(const uint8 *node);   /* 0x01010CC8 GUESS: name, see swv21brew.c */
int32 swvObject3D_GetUserParameterAtValue(const uint8 *object,int32 index,int32 size,uint8 *buffer);   /* 0x01010CF4 GUESS: name, see swv21brew.c */
int32 swvObject3D_GetUserParameterValue(const uint8 *object,int32 id,int32 size,uint8 *buffer);   /* 0x01010D40 GUESS: name, see swv21brew.c */
uint32 swvAnimationTrack_ComponentCounts(const uint8 *track,int32 property);   /* 0x01010DAC GUESS: name, see swv21brew.c */
int32 swvAnimationTrack_Sample(const uint8 *track,int32 worldTime,int32 count,uint32 *value,uint32 weight);   /* 0x01010DE0 GUESS: name, see swv21brew.c */
void swvVertexStage_Vertex(uint8 *stage,int32 index,int32 **vector,int32 *w);   /* 0x01010E84 GUESS: name, see swv21brew.c */
uint8 *swvVertexBuffer_Array(const uint8 *buffer,int32 attribute);   /* 0x01010F60 GUESS: name, see swv21brew.c */
uint8 *swvMesh_VertexBuffer(const uint8 *mesh);   /* 0x01010F90 GUESS: name, see swv21brew.c */
uint32 swvKeyframeSequence_Sample(SwvKeyframeSequence *sequence,uint32 time,int32 count,uint32 *value,uint32 weight);   /* 0x01010F98 GUESS: name, see swv21brew.c */
void swvMorphingMesh_Weights(const uint8 *mesh,int32 *pCount,uint32 **pWeights);   /* 0x01011900 GUESS: name, see swv21brew.c */
void swvMorphingMesh_GetWeightsValue(uint8 *mesh,int32 count,uint32 *weights);   /* 0x0101191C GUESS: name, see swv21brew.c */
int32 swvImage2D_Width(const uint8 *image);   /* 0x01011960 GUESS: name, see swv21brew.c */
int32 swvProceduralImage_Width(uint8 *image);   /* 0x01011968 GUESS: name, see swv21brew.c */
int32 swvPolygonMode_Winding(const uint8 *mode);   /* 0x01011980 GUESS: name, see swv21brew.c */
uint32 swvNode_WorldScale(uint8 *node);   /* 0x01011994 GUESS: name, see swv21brew.c */
int32 swvM3GReader_LastExternalReferenceURI(const uint8 *reader,int32 size,uint8 *buffer);   /* 0x010119A8 GUESS: name, see swv21brew.c */
uint8 *swvNode_AlignmentReferenceY(const uint8 *node);   /* 0x010119D8 JSR-184 1.1, see swv21brew.c */
int32 swvNode_AlignmentTargetY(const uint8 *node);   /* 0x010119E8 JSR-184 1.1, see swv21brew.c */
uint8 *swvNode_AlignmentReferenceZ(const uint8 *node);   /* 0x010119FC JSR-184 1.1, see swv21brew.c */
int32 swvNode_AlignmentTargetZ(const uint8 *node);   /* 0x01011A0C JSR-184 1.1, see swv21brew.c */
void swvTransform_GetValue(uint8 *transform,int32 length,uint32 *matrix);   /* 0x01011A20 JSR-184 1.1, see swv21brew.c */
uint8 *swvWorld_Lights(uint8 *world);   /* 0x01011A84 GUESS: name, see swv21brew.c */
uint32 swvPolygonMode_TwoSidedLighting(const uint8 *mode);   /* 0x01011AA8 GUESS: name, see swv21brew.c */
int32 swvImage2D_BytesPerPixel(int32 format);   /* 0x01011AB8 GUESS: name, see swv21brew.c */
int32 swvKeyframeSequence_PreviousValid(const SwvKeyframeSequence *sequence,int32 keyframe);   /* 0x01011AE0 GUESS: name, see swv21brew.c */
int32 swvKeyframeSequence_NextValid(const SwvKeyframeSequence *sequence,int32 keyframe);   /* 0x01011B4C GUESS: name, see swv21brew.c */
uint8 *swvImage2D_AlphaPlane(const uint8 *image);   /* 0x01011BB4 GUESS: name, see swv21brew.c */
uint8 *swvProceduralImage_Indices(uint8 *image);   /* 0x01011BE4 GUESS: name, see swv21brew.c */
int32 swvObject3D_Reference(const uint8 *object,int32 index);   /* 0x01011BFC GUESS: name, see swv21brew.c */
int32 swvTexture2D_Reference(const uint8 *texture,int32 index);   /* 0x01011C20 GUESS: name, see swv21brew.c */
int32 swvAppearance_Reference(const uint8 *appearance,int32 index);   /* 0x01011C4C GUESS: name, see swv21brew.c */
int32 swvBackground_Reference(const uint8 *background,int32 index);   /* 0x01011CBC GUESS: name, see swv21brew.c */
int32 swvSkinnedMesh_Reference(const uint8 *mesh,int32 index);   /* 0x01011CE8 GUESS: name, see swv21brew.c */
int32 swvMorphingMesh_Reference(const uint8 *mesh,int32 index);   /* 0x01011D54 GUESS: name, see swv21brew.c */
int32 swvVertexBuffer_Reference(const uint8 *buffer,int32 index);   /* 0x01011DE0 GUESS: name, see swv21brew.c */
int32 swvAnimationTrack_Reference(const uint8 *object,int32 index);   /* 0x01011E44 GUESS: name, see swv21brew.c */
int32 swvMesh_Reference(const uint8 *mesh,int32 index);   /* 0x01011E84 GUESS: name, see swv21brew.c */
int32 swvGroup_Reference(const uint8 *group,int32 index);   /* 0x01011EE4 GUESS: name, see swv21brew.c */
int32 swvWorld_Reference(const uint8 *world,int32 index);   /* 0x01011F0C GUESS: name, see swv21brew.c */
int32 swvSprite3D_Reference(const uint8 *sprite,int32 index);   /* 0x01011F4C GUESS: name, see swv21brew.c */
int32 swvMaterial_IsAnimatable(const uint8 *object,int32 property);   /* 0x010122F0 GUESS: name, see swv21brew.c */
int32 swvObject3D_IsAnimatable(const uint8 *object,int32 property);   /* 0x01012324 GUESS: name, see swv21brew.c */
int32 swvTexture2D_IsAnimatable(const uint8 *object,int32 property);   /* 0x0101232C GUESS: name, see swv21brew.c */
int32 swvBackground_IsAnimatable(const uint8 *object,int32 property);   /* 0x01012358 GUESS: name, see swv21brew.c */
int32 swvMorphingMesh_IsAnimatable(const uint8 *object,int32 property);   /* 0x01012384 GUESS: name, see swv21brew.c */
int32 swvVertexBuffer_IsAnimatable(const uint8 *object,int32 property);   /* 0x010123B0 GUESS: name, see swv21brew.c */
int32 swvTransformable_IsAnimatable(const uint8 *object,int32 property);   /* 0x010123DC GUESS: name, see swv21brew.c */
int32 swvFog_IsAnimatable(const uint8 *object,int32 property);   /* 0x01012410 GUESS: name, see swv21brew.c */
int32 swvNode_IsAnimatable(const uint8 *object,int32 property);   /* 0x01012444 GUESS: name, see swv21brew.c */
int32 swvLight_IsAnimatable(const uint8 *object,int32 property);   /* 0x01012478 GUESS: name, see swv21brew.c */
int32 swvWorld_IsAnimatable(const uint8 *object,int32 property);   /* 0x010124AC (a thunk in Ghidra) GUESS: name, see swv21brew.c */
int32 swvCamera_IsAnimatable(const uint8 *object,int32 property);   /* 0x010124B0 GUESS: name, see swv21brew.c */
int32 swvSprite3D_IsAnimatable(const uint8 *object,int32 property);   /* 0x010124DC GUESS: name, see swv21brew.c */
int32 swvNode_SameSceneGraph(const uint8 *node,const uint8 *other);   /* 0x01012508 GUESS: name, see swv21brew.c */
uint8 swvByteArray_Get(const uint8 *array,int32 index);   /* 0x0101255C GUESS: name, see swv21brew.c */
void swv_Matrix4SetIdentity(uint32 *matrix);   /* 0x01012568 GUESS: name, see swv21brew.c */
void swvVertexStage_SetEyeTransform(uint8 *stage,const uint8 *positions,const uint32 *matrix,uint32 scale,const uint32 *bias);   /* 0x010125E4 GUESS: name, see swv21brew.c */
void swvPickState_Create(void);   /* 0x010126D0 GUESS: name, see swv21brew.c */
uint8 *swvErrorFrames_Create(void);   /* 0x01012758 GUESS: name, see swv21brew.c */
uint8 *swvEngineState_InitErrorHandling(void);   /* 0x010127A4 GUESS: name, see swv21brew.c */
void swvVertexStage_SetClipTransform(uint8 *stage,const uint8 *positions,const uint32 *matrix,uint32 scale,const uint32 *bias,uint32 *visible);   /* 0x010127FC GUESS: name, see swv21brew.c */
int32 swvLightEntry_Set(uint8 *entry,const uint8 *light,const uint32 *modelView);   /* 0x01012908 GUESS: name, see swv21brew.c */
uint8 *swvCleanupStack_Create(void);   /* 0x0101303C GUESS: name, see swv21brew.c */
int32 swv_EngineStartup(void);   /* 0x010130AC GUESS: name, see swv21brew.c */
void swvProceduralImage_SetPoint(uint8 *image,int32 curve,int32 index,uint32 x,uint32 y);   /* 0x01013214 GUESS: name, see swv21brew.c */
void swvDoublewordArray_Insert(uint8 *array,int32 index,const uint32 *value);   /* 0x01013290 GUESS: name, see swv21brew.c */
void swvAnimationTrackArray_Insert(uint8 *array,int32 index,const uint32 *value);   /* 0x01013368 GUESS: name, see swv21brew.c */
int32 swv_RectIntersect(SwvRect *rect,const SwvRect *clip);   /* 0x01013440 GUESS: name, see swv21brew.c */
int32 swv_Matrix4InverseTranspose(uint32 *matrix);   /* 0x010134EC GUESS: name, see swv21brew.c */
int32 swvTransform_InvertValue(uint8 *transform);   /* 0x01013744 JSR-184 1.1, see swv21brew.c */
int32 swvAnimationController_IsActive(const uint8 *controller,int32 worldTime);   /* 0x01013A80 GUESS: name, see swv21brew.c */
int32 swvNode_IsAncestorOf(const uint8 *ancestor,const uint8 *node);   /* 0x01013AB0 GUESS: name, see swv21brew.c */
int32 swvNode_HasAncestor(const uint8 *node,const uint8 *ancestor);   /* 0x01013AC8 GUESS: name, see swv21brew.c */
int32 swv_IsPowerOfTwo(int32 value);   /* 0x01013AF8 GUESS: name, see swv21brew.c */
int32 swvVertexBuffer_HasOnlyArray(const uint8 *buffer,const uint8 *array);   /* 0x01013B34 GUESS: name, see swv21brew.c */
int32 swv_CheckNotNull(int32 pointer);   /* 0x01013BB4 GUESS: name, see swv21brew.c */
void swvErrorFrame_Throw(uint8 *frame,int32 error);   /* 0x01013BCC GUESS: name, see swv21brew.c */
void swvLight_SpecularTerm(uint8 *light,int32 *vertex,const int32 *direction,int32 factor);   /* 0x01013C58 GUESS: name, see swv21brew.c */
void swvLight_OmniTerm(uint8 *light,int32 *vertex);   /* 0x01013E88 GUESS: name, see swv21brew.c */
void swvLight_DirectionalTerm(uint8 *light,int32 *vertex);   /* 0x0101411C GUESS: name, see swv21brew.c */
void swvLight_SpotTerm(uint8 *light,int32 *vertex);   /* 0x0101420C GUESS: name, see swv21brew.c */
void swvLight_Shade(uint8 *light,int32 *colour,uint32 backSide);   /* 0x010144F8 GUESS: name, see swv21brew.c */
void swvNode_InsertAfter(uint8 *node,uint8 *sibling);   /* 0x01014510 GUESS: name, see swv21brew.c */
void swvNode_InsertFirstChild(uint8 *node,uint8 *parent);   /* 0x0101456C GUESS: name, see swv21brew.c */
void swv_QuaternionLog(uint32 *quaternion);   /* 0x010145C8 no Ghidra function; GUESS: name, see swv21brew.c */
uint32 swv_Vec3Length(const uint32 *vector);   /* 0x010146C8 GUESS: name, see swv21brew.c */
void swv_Matrix4TransformVector4(const uint32 *matrix,uint32 x,uint32 y,uint32 z,uint32 w,uint32 *result);   /* 0x0101471C GUESS: name, see swv21brew.c */
void swv_QuaternionToMatrix(const uint32 *quaternion,uint32 *matrix);   /* 0x010148C8 GUESS: name, see swv21brew.c */
void swv_Matrix4MultiplyAffine(uint32 *result,const uint32 *left,const uint32 *right,int32 withoutTranslation);   /* 0x01014B3C GUESS: name, see swv21brew.c */
void swv_Matrix4MultiplyByAffine(uint32 *result,const uint32 *left,const uint32 *right);   /* 0x01014D10 GUESS: name, see swv21brew.c */
void swv_Matrix4MultiplyFull(uint32 *result,const uint32 *left,const uint32 *right);   /* 0x01014F98 GUESS: name, see swv21brew.c */
void swv_QuaternionNormalize(uint32 *quaternion);   /* 0x01015128 GUESS: name, see swv21brew.c */
void swvNode_ForgetAlignmentReference(uint8 *node,const uint8 *reference);   /* 0x010151F0 GUESS: name, see swv21brew.c */
int32 swvM3GReader_End(uint8 *reader);   /* 0x01015220 GUESS: name, see swv21brew.c */
int32 swvM3GReader_Begin(uint8 *reader,int32 allowSwerve);   /* 0x010152D8 GUESS: name, see swv21brew.c */
void swvPng_ReadFromMemory(uint8 *png_ptr,uint8 *data,uint32 length);   /* 0x010159E4 GUESS: name, see swv21brew.c */
int32 swvPicker_SegmentHitsBox(uint8 *picker,uint8 *state,const uint32 *minimum,const uint32 *maximum);   /* 0x01015A40 GUESS: name, see swv21brew.c */
void swvMesh_Pick(uint8 *picker,uint8 *state,uint8 *mesh);   /* 0x01015CE8 GUESS: name, see swv21brew.c */
void swvPicker_PickNode(uint8 *picker,uint8 *state,uint8 *node);   /* 0x010166A4 GUESS: name, see swv21brew.c */
void swvSprite3D_Pick(uint8 *picker,uint8 *state,uint8 *sprite);   /* 0x01016800 no Ghidra function; GUESS: name, see swv21brew.c */
int32 swvGroup_PickRayValue(uint8 *group,int32 scope,const uint32 *origin,const uint32 *direction,uint8 *ri);   /* 0x01016D8C JSR-184 1.1, see swv21brew.c */
int32 swvGroup_PickCameraValue(uint8 *group,int32 scope,uint32 x,uint32 y,uint8 *camera,uint8 *ri);   /* 0x01016ECC JSR-184 1.1, see swv21brew.c */
void swvPicker_PopSegment(uint8 *picker,uint8 *state);   /* 0x01017120 GUESS: name, see swv21brew.c */
void swvCleanupStack_Pop(uint8 *stack,int32 object);   /* 0x0101715C GUESS: name, see swv21brew.c */
void swvCleanupStack_Leave(uint8 *stack);   /* 0x01017174 GUESS: name, see swv21brew.c */
void swvErrorFrames_Pop(uint8 *frames);   /* 0x01017190 GUESS: name, see swv21brew.c */
void swv_CleanupPop(int32 object);   /* 0x010171A0 GUESS: name, see swv21brew.c */
uint32 *swvTransform_PostMultiplyValue(uint8 *transform,const uint8 *other);   /* 0x010171EC JSR-184 1.1, see swv21brew.c */
void swvTransform_PostRotateQuatValue(uint8 *transform,const uint32 *quaternion);   /* 0x010171F8 JSR-184 1.1, see swv21brew.c */
void swvTransformable_PostRotateQuaternion(uint8 *transformable,const uint32 *quaternion);   /* 0x01017254 GUESS: name, see swv21brew.c */
void swvTransform_PostScaleValue(uint8 *transform,const uint32 *scale);   /* 0x010172A8 JSR-184 1.1, see swv21brew.c */
void swvTransform_PostTranslateValue(uint8 *transform,const uint32 *translation);   /* 0x010172D4 JSR-184 1.1, see swv21brew.c */
void swv_QuaternionPreMultiply(uint32 *quaternion,const uint32 *other);   /* 0x010172FC GUESS: name, see swv21brew.c */
void swv_Matrix4PreMultiply(uint32 *matrix,const uint32 *other);   /* 0x0101749C GUESS: name, see swv21brew.c */
void swvTransformable_PreRotateQuaternion(uint8 *transformable,const uint32 *quaternion);   /* 0x01017840 GUESS: name, see swv21brew.c */
int32 swv_Vec3ScaleDown(int32 *vector);   /* 0x01017894 GUESS: name, see swv21brew.c */
void swvSkin_BuildBoneSets(uint8 *mesh);   /* 0x0101790C GUESS: name, see swv21brew.c */
int32 swvM3GReader_ReadHeaderObject(uint8 *reader);   /* 0x01017B00 GUESS: name, see swv21brew.c */
int32 swvM3GReader_ReadObject(uint8 *reader);   /* 0x01017BC4 GUESS: name, see swv21brew.c */
int32 swvM3GReader_ReadExternalReferenceObject(uint8 *reader);   /* 0x01017CCC GUESS: name, see swv21brew.c */
void swvRenderer_WindowVertex(const uint8 *renderer,int32 *raster,const int32 *vector);   /* 0x01017DC4 GUESS: name, see swv21brew.c */
void swvRenderer_RasterVertex(const uint8 *renderer,int32 *raster,const int32 *vector,int32 w);   /* 0x01017EB8 GUESS: name, see swv21brew.c */
uint32 *swvPicker_PushSegment(uint8 *picker,uint8 *state);   /* 0x01018018 GUESS: name, see swv21brew.c */
void swvCleanupStack_Push(uint8 *stack,int32 object);   /* 0x0101807C GUESS: name, see swv21brew.c */
void swvCleanupStack_Enter(uint8 *stack);   /* 0x01018094 GUESS: name, see swv21brew.c */
void swvErrorFrames_Push(uint8 *frames,uint8 *frame);   /* 0x01018170 GUESS: name, see swv21brew.c */
uint32 swvRandom_Next(uint8 *generator);   /* 0x010181B4 GUESS: name, see swv21brew.c */
void swvLightEntry_MatchScale(uint8 *light,const int32 *vertex);   /* 0x010181E4 GUESS: name, see swv21brew.c */
void swvTransformable_UpdateComposite(uint8 *transformable);   /* 0x010183B0 GUESS: name, see swv21brew.c */
void swvProceduralImage_Generate(uint8 *image);   /* 0x01018460 GUESS: name, see swv21brew.c */
void swv_Vec3Rescale(int32 *vector);   /* 0x0101956C GUESS: name, see swv21brew.c */
int32 swvM3G_ReadBoolean(uint8 *stream);   /* 0x01019618 GUESS: name, see swv21brew.c */
uint8 swvM3G_ReadByte(uint8 *stream);   /* 0x01019640 GUESS: name, see swv21brew.c */
void swvM3G_ReadColor(uint8 *stream,uint8 *colour,int32 withAlpha);   /* 0x01019650 GUESS: name, see swv21brew.c */
uint32 swvM3G_ReadCount(uint8 *stream,int32 elementSize);   /* 0x01019698 GUESS: name, see swv21brew.c */
uint8 swvM3G_ReadByteInRange(uint8 *stream,uint32 above,uint32 below);   /* 0x010196CC GUESS: name, see swv21brew.c */
void swvM3G_ReadUInt32ArrayAsHalfwords(uint8 *stream,uint8 *array,int32 count);   /* 0x01019704 GUESS: name, see swv21brew.c */
int16 swvM3G_ReadInt16(uint8 *stream);   /* 0x01019764 GUESS: name, see swv21brew.c */
int32 swvM3G_ReadInt32(uint8 *stream);   /* 0x01019778 GUESS: name, see swv21brew.c */
int32 swvM3G_ReadMatrix(uint8 *stream,uint32 *matrix);   /* 0x0101977C GUESS: name, see swv21brew.c */
uint8 *swvM3G_ReadImageReference(uint8 *stream,int32 allowDepth);   /* 0x010197C4 GUESS: name, see swv21brew.c */
uint8 *swvM3G_ReadNodeReference(uint8 *stream,int32 allowWorld);   /* 0x0101981C GUESS: name, see swv21brew.c */
uint8 *swvM3G_ReadObjectReference(uint8 *stream,int32 type);   /* 0x01019888 GUESS: name, see swv21brew.c */
uint8 *swvM3G_ReadObjectIndex(uint8 *stream);   /* 0x010198C8 GUESS: name, see swv21brew.c */
void swvM3G_ReadPixel(uint8 *stream,int32 format,uint16 *colour,uint8 *alpha);   /* 0x01019920 GUESS: name, see swv21brew.c */
void swvM3G_ReadFloat32Array(uint8 *stream,uint8 *array,int32 count);   /* 0x010199AC GUESS: name, see swv21brew.c */
uint32 swvM3G_ReadFloat32(uint8 *stream);   /* 0x01019A0C GUESS: name, see swv21brew.c */
uint16 swvM3G_ReadUInt16(uint8 *stream);   /* 0x01019A98 GUESS: name, see swv21brew.c */
uint32 swvM3G_ReadUInt32(uint8 *stream);   /* 0x01019ABC GUESS: name, see swv21brew.c */
void swvM3G_ReadString(uint8 *stream,uint8 *string);   /* 0x01019AFC GUESS: name, see swv21brew.c */
void swvM3G_ReadVector3D(uint8 *stream,uint32 *vector);   /* 0x01019BA4 GUESS: name, see swv21brew.c */
uint8 swvM3GRecord_ReadByte(uint8 *stream);   /* 0x01019BD4 GUESS: name, see swv21brew.c */
void swvWorld_CollectLights(uint8 *world,uint8 *node);   /* 0x01019C10 GUESS: name, see swv21brew.c */
void swvCamera_UpdateProjection(int param_1);   /* 0x01019CC0 GUESS: name, see swv21brew.c */
void swvAlignment_Register(uint8 *node);   /* 0x01019EBC GUESS: name, see swv21brew.c */
void swvFactoryTable_Register(uint8 *table,int32 type,uint32 create);   /* 0x01019F00 GUESS: name, see swv21brew.c */
void swvAlignment_Unregister(uint8 *node);   /* 0x01019F54 GUESS: name, see swv21brew.c */
void swvObject3D_RemoveAnimationTrackValue(uint8 *object,const uint8 *track);   /* 0x0101A010 JSR-184 1.1, see swv21brew.c */
void swvGroup_RemoveChildValue(uint8 *group,uint8 *child);   /* 0x0101A104 JSR-184 1.1, see swv21brew.c */
void swvAlignmentTracker_RemoveNode(uint8 *tracker,uint8 *node);   /* 0x0101A154 GUESS: name, see swv21brew.c */
void swvAlignment_ReferenceDestroyed(uint8 *node);   /* 0x0101A1B0 GUESS: name, see swv21brew.c */
void swvObject3D_ClearUserParametersValue(uint8 *object);   /* 0x0101A230 GUESS: name, see swv21brew.c */
void swvAlignment_RemoveTracker(uint8 *list,int32 index);   /* 0x0101A2A4 GUESS: name, see swv21brew.c */
void swvGraphics3D_RenderNodeValue(uint8 *graphics,uint8 *node,uint8 *transform);   /* 0x0101A2C0 JSR-184 1.1, see swv21brew.c */
void swvRenderer_RenderNode(uint8 *renderer,uint8 *node,const uint8 *transform);   /* 0x0101A380 GUESS: name, see swv21brew.c */
void swvGraphics3D_RenderSubmeshValue(uint8 *graphics,uint8 *vertices,uint8 *triangles,uint8 *appearance, uint8 *transform,int32 scope);   /* 0x0101A478 JSR-184 1.1, see swv21brew.c */
void swvRenderer_CollectNode(uint8 *renderer,uint8 *node);   /* 0x0101A514 GUESS: name, see swv21brew.c */
void swvRenderer_BuildRenderList(uint8 *renderer,uint8 *node);   /* 0x0101A830 GUESS: name, see swv21brew.c */
void swvRenderer_DrawSprite3D(uint8 *renderer,uint8 *sprite);   /* 0x0101A89C GUESS: name, see swv21brew.c */
uint8 *swvRenderer_DrawRenderList(uint8 *renderer);   /* 0x0101BB58 GUESS: name, see swv21brew.c */
void swvRenderer_DrawSubmesh(uint8 *renderer,uint8 *vertices,uint8 *triangles,uint8 *appearance,int32 scope);   /* 0x0101BD48 GUESS: name, see swv21brew.c */
void swvRenderer_RenderSubmesh(uint8 *renderer,uint8 *vertices,uint8 *triangles,uint8 *appearance,const uint8 *transform,int32 scope);   /* 0x0101D01C GUESS: name, see swv21brew.c */
void swvGraphics3D_RenderWorldValue(uint8 *graphics,uint8 *world);   /* 0x0101D17C JSR-184 1.1, see swv21brew.c */
int32 swvRenderer_RenderWorld(uint8 *renderer,uint8 *world);   /* 0x0101D21C GUESS: name, see swv21brew.c */
void swvDepthImage_ConvertDepth(uint8 *image,const uint8 *camera);   /* 0x0101D37C GUESS: name, see swv21brew.c */
void swvArray_SetCapacity(uint8 *array,int32 capacity);   /* 0x0101D554 GUESS: name, see swv21brew.c */
void swvSkinnedMesh_MarkMovedBones(uint8 *mesh);   /* 0x0101D598 GUESS: name, see swv21brew.c */
void swvGraphics3D_ResetLightsValue(uint8 *graphics);   /* 0x0101D620 JSR-184 1.1, see swv21brew.c */
int32 swv_Matrix4Classify(uint32 *matrix);   /* 0x0101D674 GUESS: name, see swv21brew.c */
void swvGraphics3D_BindTargetDefaults(uint8 *graphics);   /* 0x0101D864 GUESS: name, see swv21brew.c */
void swvM3GRecord_Reset(uint8 *record,int32 length);   /* 0x0101D8C8 GUESS: name, see swv21brew.c */
void swvM3GRecord_Begin(uint8 *record,int32 length,uint8 *objects,uint8 *referenced);   /* 0x0101D8E8 no Ghidra function; GUESS: name, see swv21brew.c */
void swvM3GReader_SetExternalReference(uint8 *reader,uint8 *object);   /* 0x0101D8F4 no Ghidra function; GUESS: name, see swv21brew.c */
void swvTransformable_ScaleValue(uint8 *transformable,const uint32 *vector);   /* 0x0101D974 JSR-184 1.1, see swv21brew.c */
void swv_Matrix4ScaleUniform(uint32 *matrix,uint32 scale);   /* 0x0101DA48 GUESS: name, see swv21brew.c */
void swv_Matrix4Scale(uint32 *matrix,uint32 sx,uint32 sy,uint32 sz);   /* 0x0101DA90 GUESS: name, see swv21brew.c */
uint32 swvRandom_Hash(uint8 *image,uint32 seed);   /* 0x0101DBCC GUESS: name, see swv21brew.c */
void swvM3G_ReadImage2D(uint8 *image,uint8 *stream);   /* 0x0101DBF8 GUESS: name, see swv21brew.c */
void swvM3G_ReadProceduralImageArray(uint8 *holder,uint8 *stream);   /* 0x0101DE2C GUESS: name, see swv21brew.c */
void swvM3G_ReadMaterial(uint8 *material,uint8 *stream);   /* 0x0101DED0 JSR-184 1.1, see swv21brew.c */
void swvM3G_ReadObject3D(uint8 *object,uint8 *stream);   /* 0x0101DF64 JSR-184 1.1, see swv21brew.c */
void swvM3G_ReadDepthImage(uint8 *image,uint8 *stream);   /* 0x0101E0B0 GUESS: name, see swv21brew.c */
void swvM3G_ReadTexture2D(uint8 *texture,uint8 *stream);   /* 0x0101E144 JSR-184 1.1, see swv21brew.c */
void swvM3G_ReadAppearance(uint8 *appearance,uint8 *stream);   /* 0x0101E288 GUESS: name, see swv21brew.c */
void swvM3G_ReadBackground(uint8 *background,uint8 *stream);   /* 0x0101E3F4 JSR-184 1.1, see swv21brew.c */
void thunk_swvM3G_ReadObject3D(uint8 *object,uint8 *stream);   /* 0x0101E530 */
void swvM3G_ReadProceduralImage(uint8 *image,uint8 *stream);   /* 0x0101E534 GUESS: name, see swv21brew.c */
void swvM3G_ReadPolygonMode(uint8 *mode,uint8 *stream);   /* 0x0101E778 JSR-184 1.1, see swv21brew.c */
void swvM3G_ReadSkinnedMesh(uint8 *mesh,uint8 *stream);   /* 0x0101E824 JSR-184 1.1, see swv21brew.c */
void swvM3G_ReadVertexArray(uint8 *array,uint8 *stream);   /* 0x0101E8EC JSR-184 1.1, see swv21brew.c */
void swvM3G_ReadHeader(uint8 *header,uint8 *stream);   /* 0x0101EA94 JSR-184 1.1, see swv21brew.c */
void swvM3G_ReadTransformable(uint8 *object,uint8 *stream);   /* 0x0101EE08 JSR-184 1.1, see swv21brew.c */
void swvM3G_ReadAnimationTrack(uint8 *track,uint8 *stream);   /* 0x0101EF44 JSR-184 1.1, see swv21brew.c */
void swvM3G_ReadKeyframeSequence(SwvKeyframeSequence *sequence,uint8 *stream);   /* 0x0101F0B4 JSR-184 1.1, see swv21brew.c */
void swvM3G_ReadTriangleStripArray(uint8 *strips,uint8 *stream);   /* 0x0101F3E4 JSR-184 1.1, see swv21brew.c */
void swvM3G_ReadMesh(uint8 *mesh,uint8 *stream);   /* 0x0101F760 JSR-184 1.1, see swv21brew.c */
void swvM3G_ReadNode(uint8 *node,uint8 *stream);   /* 0x0101F8AC JSR-184 1.1, see swv21brew.c */
void swvM3G_ReadGroup(uint8 *group,uint8 *stream);   /* 0x0101F9A8 JSR-184 1.1, see swv21brew.c */
void swvM3G_ReadLight(uint8 *light,uint8 *stream);   /* 0x0101F9F8 JSR-184 1.1, see swv21brew.c */
void swvM3G_ReadWorld(uint8 *world,uint8 *stream);   /* 0x0101FB28 JSR-184 1.1, see swv21brew.c */
void swvM3G_ReadCamera(uint8 *camera,uint8 *stream);   /* 0x0101FBA8 JSR-184 1.1, see swv21brew.c */
void swvM3G_ReadSprite3D(uint8 *sprite,uint8 *stream);   /* 0x0101FCCC GUESS: name, see swv21brew.c */
void swvVertexArray_SetShortsValue(uint8 *array,int32 firstVertex,int32 numVertices,int32 length,const int16 *values);   /* 0x0101FDC4 JSR-184 1.1, see swv21brew.c */
void swvVertexArray_SetFixed(uint8 *array,int32 firstVertex,int32 numVertices,int32 length,const int32 *values,int32 clamp);   /* 0x0101FE5C GUESS: name, see swv21brew.c */
void swvVertexArray_SetBytesValue(uint8 *array,int32 firstVertex,int32 numVertices,int32 length,const int8 *values);   /* 0x0101FEFC JSR-184 1.1, see swv21brew.c */
void swvAnimationController_SetActiveIntervalValue(uint8 *controller,int32 start,int32 end);   /* 0x0101FF90 JSR-184 1.1, see swv21brew.c */
void swvAlignment_RegisterReference(uint8 *trackers,uint8 *node,uint8 *reference);   /* 0x0101FFBC GUESS: name, see swv21brew.c */
void swvNode_SetAlignmentValue(uint8 *node,uint8 *zReference,int32 zTarget,uint8 *yReference,int32 yTarget);   /* 0x01020104 GUESS: name, see swv21brew.c */
void swvMesh_SetAppearanceValue(uint8 *mesh,int32 index,uint8 *appearance);   /* 0x010201DC JSR-184 1.1, see swv21brew.c */
void swvLight_SetAttenuationValue(uint8 *light,uint32 constant,uint32 linear,uint32 quadratic);   /* 0x0102023C JSR-184 1.1, see swv21brew.c */
void swvGraphics3D_BindBitmapValue(uint8 *graphics,int32 width,int32 height,int32 pitch,void *pixels);   /* 0x01020290 JSR-184 1.1, see swv21brew.c */
void swvGraphics3D_BindImageValue(uint8 *graphics,uint8 *image);   /* 0x0102035C JSR-184 1.1, see swv21brew.c */
void swvGraphics3D_SetCameraValue(uint8 *graphics,uint8 *camera,uint8 *transform);   /* 0x01020480 JSR-184 1.1, see swv21brew.c */
uint32 *swvRenderer_BindCamera(uint8 *renderer,uint8 *camera,const uint32 *cameraToWorld);   /* 0x010204EC GUESS: name, see swv21brew.c */
void swvRenderer_InterpolateClipVertex(uint8 *vertex,const uint8 *from,const uint8 *to,int32 t);   /* 0x0102060C GUESS: name, see swv21brew.c */
void swvMaterial_SetColorValue(uint8 *material,uint32 targets,uint32 argb);   /* 0x01020948 GUESS: name, see swv21brew.c */
void swvLight_SetColorValue(uint8 *light,uint32 color);   /* 0x01020998 no Ghidra function; JSR-184 1.1, see swv21brew.c */
void swvVertexBuffer_SetColorsValue(uint8 *buffer,uint8 *colors);   /* 0x010209AC JSR-184 1.1, see swv21brew.c */
void swvRaster_SetCompositingMode(uint8 *raster,const uint8 *mode);   /* 0x01020A28 GUESS: name, see swv21brew.c */
void swvAnimationTrack_SetControllerValue(uint8 *track,uint8 *controller);   /* 0x01020B34 no Ghidra function; GUESS: name, see swv21brew.c */
void swvGraphics3D_SetClip(uint8 *graphics,int32 x,int32 y,int32 width,int32 height);   /* 0x01020B64 GUESS: name, see swv21brew.c */
void swvSprite3D_SetCropValue(uint8 *sprite,int32 x,int32 y,int32 width,int32 height);   /* 0x01020BCC JSR-184 1.1, see swv21brew.c */
void swvPolygonMode_SetCullingValue(uint8 *mode,int32 culling);   /* 0x01020C1C GUESS: name, see swv21brew.c */
void swvKeyframeSequence_SetDurationValue(SwvKeyframeSequence *sequence,int32 duration);   /* 0x01020C44 JSR-184 1.1, see swv21brew.c */
void swvVertexArray_SetComponent(uint8 *array,int32 vertex,int32 component,int32 value);   /* 0x01020C60 GUESS: name, see swv21brew.c */
void swvAppearance_SetCompositingModeValue(uint8 *appearance,uint8 *mode);   /* 0x010209F8 no Ghidra function; GUESS: name, see swv21brew.c */
void swvAppearance_SetFogValue(uint8 *appearance,uint8 *fog);   /* 0x01020C90 GUESS: name, see swv21brew.c */
void swvRaster_SetFog(uint8 *raster,const uint8 *fog);   /* 0x01020CC0 GUESS: name, see swv21brew.c */
void swvTransformable_SetMatrix(uint8 *transformable,const uint32 *matrix);   /* 0x01020D0C GUESS: name, see swv21brew.c */
void swvCamera_SetGenericValue(uint8 *camera,const uint8 *transform);   /* 0x01020DA0 JSR-184 1.1, see swv21brew.c */
void swv_RasterTriangleGradients(uint8 *raster);   /* 0x01020DEC GUESS: name, see swv21brew.c */
void swvGraphics3D_SetTargetHintsValue(uint8 *graphics,int32 depthBuffer,int32 hints);   /* 0x01021A78 GUESS: name, see swv21brew.c */
void swvRaster_SetDepthBufferEnabled(uint8 *raster,int32 enabled);   /* 0x01021AAC GUESS: name, see swv21brew.c */
void swvTransform_SetIdentityValue(uint8 *transform);   /* 0x01021AB4, no Ghidra function; GUESS: name, see swv21brew.c */
void swvTexture2D_SetImageValue(uint8 *texture,uint8 *image);   /* 0x01021ABC JSR-184 1.1, see swv21brew.c */
void swvLight_SetIntensityValue(uint8 *light,uint32 intensity);   /* 0x01021B6C JSR-184 1.1, see swv21brew.c */
void swvRayIntersection_SetIntersected(uint8 *intersection,uint8 *node);   /* 0x01021B7C GUESS: name, see swv21brew.c */
void swvKeyframeSequence_SetKeyframeValue(SwvKeyframeSequence *sequence,int32 index,int32 time,int32 valueLength,const uint32 *value);   /* 0x01021BAC JSR-184 1.1, see swv21brew.c */
uint32 *swvGraphics3D_SetLightValue(uint8 *graphics,int32 index,uint8 *light,const uint8 *transform);   /* 0x01021C7C JSR-184 1.1, see swv21brew.c */
void swvNode_InvalidateWorld(uint8 *node);   /* 0x01021D10 GUESS: name, see swv21brew.c */
void swvRenderer_BindLights(uint8 *renderer,int32 count,uint8 **lights,const uint8 *transforms);   /* 0x01021D50 GUESS: name, see swv21brew.c */
void swvFog_SetLinearValue(uint8 *fog,uint32 nearDistance,uint32 farDistance);   /* 0x01021E58 JSR-184 1.1, see swv21brew.c */
void swvAppearance_SetMaterialValue(uint8 *appearance,uint8 *material);   /* 0x01021E64 GUESS: name, see swv21brew.c */
void swvLight_SetModeValue(uint8 *light,int32 mode);   /* 0x01021EC8 JSR-184 1.1, see swv21brew.c */
void swvPolygonMode_SetFlags(uint8 *mode,uint32 value);   /* 0x01021ED8 GUESS: name, see swv21brew.c */
void swvMorphingMesh_BlendDefaultColor(uint8 *mesh);   /* 0x01021F28 GUESS: name, see swv21brew.c */
void swvVertexBuffer_SetNormalsValue(uint8 *buffer,uint8 *normals);   /* 0x010220B0 JSR-184 1.1, see swv21brew.c */
void swvTransformable_SetOrientationQuaternion(uint8 *transformable,const uint32 *quaternion);   /* 0x01022140 GUESS: name, see swv21brew.c */
void swv_ColourFromRGB(int32 *colour,uint32 argb);   /* 0x010221A0 GUESS: name, see swv21brew.c */
void swvCamera_SetParallelValue(uint8 *camera,uint32 height,uint32 aspectRatio,uint32 nearDistance,uint32 farDistance);   /* 0x010221DC JSR-184 1.1, see swv21brew.c */
void swvCamera_SetPerspectiveValue(uint8 *camera,uint32 fovy,uint32 aspectRatio,uint32 nearDistance,uint32 farDistance);   /* 0x01022204 JSR-184 1.1, see swv21brew.c */
void swvNode_SetPickingEnableValue(uint8 *node,int32 enable);   /* 0x01022234 GUESS: name, see swv21brew.c */
void swvAppearance_SetPolygonModeValue(uint8 *appearance,uint8 *mode);   /* 0x01022278 GUESS: name, see swv21brew.c */
void swvRenderer_MakeClipVertex(uint8 *clip,const uint8 *vertex,const int32 *texCoords,int32 count);   /* 0x010222A8 GUESS: name, see swv21brew.c */
void swvAnimationController_SetPositionValue(uint8 *controller,uint32 sequenceTime,int32 worldTime);   /* 0x01022340 JSR-184 1.1, see swv21brew.c */
void swvVertexBuffer_SetPositionsValue(uint8 *buffer,uint8 *positions,uint32 scale,int32 length,const uint32 *bias);   /* 0x0102234C JSR-184 1.1, see swv21brew.c */
void swvMaterial_SetAnimatedValue(uint8 *object,int32 property,int32 components,uint32 *values);   /* 0x010223F0 GUESS: name, see swv21brew.c */
void swvObject3D_SetAnimatedValue(uint8 *object,int32 property,int32 components,const uint32 *values);   /* 0x010224FC GUESS: name, see swv21brew.c */
void swvTexture2D_SetAnimatedValue(uint8 *object,int32 property,int32 components,uint32 *values);   /* 0x01022500 GUESS: name, see swv21brew.c */
void swvBackground_SetAnimatedValue(uint8 *object,int32 property,int32 components,uint32 *values);   /* 0x0102251C GUESS: name, see swv21brew.c */
void swvMorphingMesh_SetAnimatedValue(uint8 *object,int32 property,int32 components,uint32 *values);   /* 0x010225DC GUESS: name, see swv21brew.c */
void swvVertexBuffer_SetAnimatedValue(uint8 *object,int32 property,int32 components,uint32 *values);   /* 0x01022600 GUESS: name, see swv21brew.c */
void swvTransformable_SetAnimatedValue(uint8 *object,int32 property,int32 components,uint32 *values);   /* 0x01022694 GUESS: name, see swv21brew.c */
void swvFog_SetAnimatedValue(uint8 *object,int32 property,int32 components,uint32 *values);   /* 0x010226FC GUESS: name, see swv21brew.c */
void swvNode_SetAnimatedValue(uint8 *object,int32 property,int32 components,uint32 *values);   /* 0x0102277C GUESS: name, see swv21brew.c */
void swvLight_SetAnimatedValue(uint8 *object,int32 property,int32 components,uint32 *values);   /* 0x0102282C GUESS: name, see swv21brew.c */
void swvWorld_SetAnimatedValue(uint8 *object,int32 property,int32 components,uint32 *values);   /* 0x01022900 GUESS: name, see swv21brew.c */
void swvCamera_SetAnimatedValue(uint8 *object,int32 property,int32 components,uint32 *values);   /* 0x01022904 GUESS: name, see swv21brew.c */
void swvSprite3D_SetAnimatedValue(uint8 *object,int32 property,int32 components,uint32 *values);   /* 0x010229F0 GUESS: name, see swv21brew.c */
void swv_ColourFromBytes(int32 *colour,uint32 red,uint32 green,uint32 blue);   /* 0x01022A6C GUESS: name, see swv21brew.c */
void swvRayIntersection_SetRay(uint8 *intersection,const uint32 *origin,const uint32 *direction);   /* 0x01022A94 GUESS: name, see swv21brew.c */
void swv_ColourFromFloats(uint8 *colour,uint32 red,uint32 green,uint32 blue);   /* 0x01022ACC GUESS: name, see swv21brew.c */
void swvNode_SetRenderingEnableValue(uint8 *node,int32 enable);   /* 0x01022BB8 GUESS: name, see swv21brew.c */
void swvTransformable_SetScaleValue(uint8 *transformable,const uint32 *vector);   /* 0x01022BFC JSR-184 1.1, see swv21brew.c */
int32 swvFixedMatrix_FromFloat(uint32 *fixed,const uint32 *matrix,int32 bits,int32 testVisible,int32 stopIfHidden);   /* 0x01022C5C GUESS: name, see swv21brew.c */
void swvPolygonMode_SetShadingValue(uint8 *mode,int32 shading);   /* 0x01023108 GUESS: name, see swv21brew.c */
void swvArray_GrowCount(uint8 *array,int32 count);   /* 0x01023124 GUESS: name, see swv21brew.c */
void swvImage2D_Resize(uint8 *image,int32 width,int32 height);   /* 0x01023174 GUESS: name, see swv21brew.c */
void swvArray_SetCount(uint8 *array,int32 count);   /* 0x01023184 GUESS: name, see swv21brew.c */
void swvSkinnedMesh_SetSkeleton(uint8 *mesh,uint8 *skeleton);   /* 0x010231C4 GUESS: name, see swv21brew.c */
void swvAnimationController_SetSpeedValue(uint8 *controller,uint32 speed,int32 worldTime);   /* 0x01023244 JSR-184 1.1, see swv21brew.c */
void swvLight_SetSpotAngleValue(uint8 *light,uint32 angle);   /* 0x0102327C JSR-184 1.1, see swv21brew.c */
void swvLight_SetSpotExponentValue(uint8 *light,uint32 exponent);   /* 0x0102328C JSR-184 1.1, see swv21brew.c */
void swvRaster_SetImageTexture(uint8 *raster,uint8 *image);   /* 0x0102329C GUESS: name, see swv21brew.c */
void swvArray_Reserve(uint8 *array,int32 capacity,int32 count);   /* 0x01023420 GUESS: name, see swv21brew.c */
int32 swvRendererLight_Prepare(uint8 *light,const uint8 *material,uint32 mode,uint32 scope,int32 *ambient);   /* 0x010234BC GUESS: name, see swv21brew.c */
void swvVertexBuffer_SetTexCoordsValue(uint8 *buffer,uint32 index,uint8 *texCoords,uint32 scale,int32 length,const uint32 *bias);   /* 0x0102358C JSR-184 1.1, see swv21brew.c */
void swvAppearance_SetTextureValue(uint8 *appearance,uint32 index,uint8 *texture);   /* 0x01023678 GUESS: name, see swv21brew.c */
void swvRaster_SetTexture(uint8 *raster,int32 unit,const uint8 *texture,uint32 mode);   /* 0x010236C4 GUESS: name, see swv21brew.c */
void swvTransformable_SetTransformValue(uint8 *transformable,const uint8 *transform);   /* 0x01023944 JSR-184 1.1, see swv21brew.c */
void swvTransformable_SetTranslationValue(uint8 *transformable,const uint32 *vector);   /* 0x010239A4 JSR-184 1.1, see swv21brew.c */
void swvObject3D_SetUserParameterValue(uint8 *object,int32 id,int32 length,const uint8 *data);   /* 0x010239FC GUESS: name, see swv21brew.c */
void swvKeyframeSequence_SetValidRangeValue(SwvKeyframeSequence *sequence,int32 first,int32 last);   /* 0x01023AF0 JSR-184 1.1, see swv21brew.c */
void swvVertexBuffer_SetArray(uint8 *buffer,uint8 **slot,uint8 *array);   /* 0x01023B3C GUESS: name, see swv21brew.c */
void swvGraphics3D_SetViewportValue(uint8 *graphics,int32 x,int32 y,int32 width,int32 height);   /* 0x01023BC8 GUESS: name, see swv21brew.c */
void swvAnimationController_SetWeightValue(uint8 *controller,uint32 weight);   /* 0x01023C88 JSR-184 1.1, see swv21brew.c */
void swvMorphingMesh_SetWeightsValue(uint8 *mesh,int32 count,const uint32 *weights);   /* 0x01023C90 GUESS: name, see swv21brew.c */
void swvPolygonMode_SetWindingValue(uint8 *mode,int32 winding);   /* 0x01023CE4 GUESS: name, see swv21brew.c */
void swvNode_MarkTransformChanged(uint8 *node);   /* 0x01023D00 GUESS: name, see swv21brew.c */
void swvImage2D_SetValue(uint8 *image,int32 x,int32 y,int32 width,int32 height,int32 size, const uint8 *pixels);   /* 0x01023D30 JSR-184 1.1, see swv21brew.c */
void swvDepthImage_SetValue(uint8 *image,int32 x,int32 y,int32 width,int32 height,int32 size,const uint8 *pixels);   /* 0x01023E44 GUESS: name, see swv21brew.c */
int32 swvTransform_SetValue(uint8 *transform,const uint8 *source);   /* 0x01023F30 JSR-184 1.1, see swv21brew.c */
int32 swvTransform_SetMatrixValue(uint8 *transform,int32 length,const uint32 *matrix);   /* 0x01023F50 JSR-184 1.1, see swv21brew.c */
void swvPolygonMode_SetTwoSidedLightingValue(uint8 *mode,int32 enable);   /* 0x01023FB4 GUESS: name, see swv21brew.c */
void swvWorld_SetActiveCameraValue(uint8 *world,uint8 *camera);   /* 0x01023FC4 JSR-184 1.1, see swv21brew.c */
void swvSprite3D_SetAppearanceValue(uint8 *sprite,uint8 *appearance);   /* 0x01023FF4 JSR-184 1.1, see swv21brew.c */
void swvRenderer_BindGraphics3D(uint8 *renderer,uint8 *graphics);   /* 0x01024058 GUESS: name, see swv21brew.c */
void swvWorld_SetBackgroundValue(uint8 *world,uint8 *background);   /* 0x010240FC JSR-184 1.1, see swv21brew.c */
void swvBackground_SetImageValue(uint8 *background,uint8 *image);   /* 0x0102412C GUESS: name, see swv21brew.c */
void swvSprite3D_SetImageValue(uint8 *sprite,uint8 *image);   /* 0x010241F4 JSR-184 1.1, see swv21brew.c */
void swvRaster_SetAlphaTarget(uint8 *raster,uint8 *alpha,int32 stride);   /* 0x01024274 GUESS: name, see swv21brew.c */
void swvRaster_SetTarget(uint8 *raster,uint16 *pixels,int32 width,int32 height,int32 stride,uint16 *depthBuffer,int32 depthBufferFlag);   /* 0x01024280 GUESS: name, see swv21brew.c */
void swvGraphics3D_BindCameraAndLights(uint8 *graphics);   /* 0x010242A4 GUESS: name, see swv21brew.c */
void swv_QuaternionSlerp(uint32 *result,const uint32 *from,const uint32 *to,uint32 t,int32 shortest);   /* 0x01024338 GUESS: name, see swv21brew.c */
void swv_QuaternionLogDifference(uint32 *result,const uint32 *from,const uint32 *to);   /* 0x010246A0 GUESS: name, see swv21brew.c */
void swv_QuaternionSquad(uint32 *result,const uint32 *q0,const uint32 *a,const uint32 *b,const uint32 *q1,uint32 t);   /* 0x010246F4 GUESS: name, see swv21brew.c */
void swvRaster_DrawBackgroundImage(uint8 *raster,int32 x,int32 y,int32 width,int32 height,int32 u,int32 v,int32 du,int32 dv);   /* 0x01024A8C GUESS: name, see swv21brew.c */
void swvFixedMatrix_TransformByte2(const int32 *matrix,const int8 *vertex,int32 *out,int32 *w);   /* 0x01024D84 GUESS: name, see swv21brew.c */
void swvFixedMatrix_TransformShort2(const int32 *matrix,const int16 *vertex,int32 *out,int32 *w);   /* 0x01024E18 GUESS: name, see swv21brew.c */
void swv_Matrix4TransformPointW(uint32 *result,const uint32 *matrix,const uint32 *point,uint32 *w);   /* 0x01024EAC GUESS: name, see swv21brew.c */
void swvFixedMatrix_TransformBytes3(const int32 *matrix,const int8 *vertex,int32 *out,int32 *w,int32 count);   /* 0x0102501C GUESS: name, see swv21brew.c */
void swvFixedMatrix_TransformShorts3(const int32 *matrix,const int16 *vertex,int32 *out,int32 *w,int32 count);   /* 0x01025104 GUESS: name, see swv21brew.c */
void swvFixedMatrix_TransformByte3(const int32 *matrix,const int8 *vertex,int32 *out);   /* 0x010251EC GUESS: name, see swv21brew.c */
void swvFixedMatrix_TransformShort3(const int32 *matrix,const int16 *vertex,int32 *out);   /* 0x01025270 GUESS: name, see swv21brew.c */
void swv_Matrix4TransformProject(uint32 *result,const uint32 *matrix,const uint32 *point,uint32 w);   /* 0x010252F4 GUESS: name, see swv21brew.c */
void swvVertexStage_TransformAll(uint8 *stage);   /* 0x010254F0 GUESS: name, see swv21brew.c */
void swvRenderer_PrepareVertices(uint8 *renderer,const uint32 *world,uint32 scale);   /* 0x010255DC GUESS: name, see swv21brew.c */
void swvPicker_TransformSegment(uint8 *picker,uint8 *state,const uint32 *matrix);   /* 0x010257A8 GUESS: name, see swv21brew.c */
void swvVertexArray_TransformVertex(const uint8 *array,int32 index,const int32 *matrix,int32 *out,int32 *w);   /* 0x010257FC GUESS: name, see swv21brew.c */
void swvVertexArray_TransformRange(const uint8 *array,int32 first,int32 end,const int32 *matrix,int32 *out,int32 *w);   /* 0x010258D0 GUESS: name, see swv21brew.c */
void swvTransform_TransformArrayValue(uint8 *transform,uint8 *vertexArray,int32 outLength,uint32 *out,int32 w);   /* 0x01025A50 JSR-184 1.1, see swv21brew.c */
void swvTransform_TransformVectorValue(uint8 *transform,int32 length,uint32 *vectors);   /* 0x01025B30 JSR-184 1.1, see swv21brew.c */
void swvImage2D_ConvertPixel(const uint8 *pixel,int32 format,uint16 *colour,uint8 *alpha);   /* 0x01025BC4 GUESS: name, see swv21brew.c */
void swvTransformable_TranslateValue(uint8 *transformable,const uint32 *vector);   /* 0x01025C8C JSR-184 1.1, see swv21brew.c */
void swv_Matrix4TranslateVector(uint32 *matrix,const uint32 *vector);   /* 0x01025D30 GUESS: name, see swv21brew.c */
void swv_Matrix4Translate(uint32 *matrix,uint32 tx,uint32 ty,uint32 tz);   /* 0x01025D38 GUESS: name, see swv21brew.c */
int32 swvTransform_TransposeValue(uint8 *transform);   /* 0x01025E20, no Ghidra function; GUESS: name, see swv21brew.c */
void swv_Matrix4Transpose(uint32 *matrix);   /* 0x01025E3C GUESS: name, see swv21brew.c */
int32 swv_RayTriangleIntersect(uint8 *picker,const uint32 *direction,const uint32 *corner0,const uint32 *corner1,const uint32 *corner2,uint32 mode,uint32 *distance,uint32 *weight0,uint32 *weight1);   /* 0x01025EC8 GUESS: name, see swv21brew.c */
void swvNode_Detach(uint8 *node);   /* 0x010261F0 GUESS: name, see swv21brew.c */
void swvEngineState_DestroyPickState(void);   /* 0x010262B0 GUESS: name, see swv21brew.c */
void swvEngineState_FreeErrorHandling(void);   /* 0x010262E8 GUESS: name, see swv21brew.c */
void swvEngineState_DestroyPickRecord(void);   /* 0x01026310 GUESS: name, see swv21brew.c */
void swvEngineState_DestroyAlignmentTrackers(void);   /* 0x01026348 GUESS: name, see swv21brew.c */
void swv_EngineShutdown(void);   /* 0x01026380 GUESS: name, see swv21brew.c */
void swv_Vec3NormalizeFloat(uint32 *vector);   /* 0x010263E8 GUESS: name, see swv21brew.c */
void swv_Vec3Normalize(int32 *vector);   /* 0x01026468 GUESS: name, see swv21brew.c */
void swvGraphics3D_ClipViewport(uint8 *graphics);   /* 0x01026548 GUESS: name, see swv21brew.c */
uint32 swvM3GReader_UpdateChecksum(uint8 *reader,const uint8 *data,uint32 length);   /* 0x010265FC GUESS: name, see swv21brew.c */
void swvNode_SetDepth(uint8 *node,int32 parentDepth);   /* 0x01026614 GUESS: name, see swv21brew.c */
void swvVertexBuffer_ResetVertexCount(uint8 *buffer);   /* 0x01026650 no Ghidra function; GUESS: name, see swv21brew.c */
void swvKeyframeSequence_Prepare(SwvKeyframeSequence *sequence);   /* 0x010266C0 GUESS: name, see swv21brew.c */
int32 swvProceduralImageArray_EvaluateClamped(const uint8 *curve,int32 x);   /* 0x010268B4 GUESS: name, see swv21brew.c */
int32 swvProceduralImageArray_Evaluate(const uint8 *curve,int32 x);   /* 0x010268D4 GUESS: name, see swv21brew.c */
void swvM3GRecord_Append(uint8 *record,const uint8 *bytes,uint32 count);   /* 0x01026D30 GUESS: name, see swv21brew.c */
int32 inflate(z_stream *z,int32 f);   /* 0x01026D84 zlib 1.1.4, see swv21brew.c */
uint32 *swv_Vec3SubtractFrom(uint32 *vector,const uint32 *other);   /* 0x0102727C GUESS: name, see swv21brew.c */
void swv_ColourSubtract(int32 *colour,const int32 *subtract);   /* 0x010272C0 GUESS: name, see swv21brew.c */
uint32 *swv_QuaternionMultiply(uint32 *quaternion,const uint32 *other);   /* 0x010272F4 GUESS: name, see swv21brew.c */
uint32 *swv_Vec4ScaleFloat(uint32 *vector,uint32 factor);   /* 0x0102748C GUESS: name, see swv21brew.c */
int32 *swv_Vec3Scale(int32 *vector,int32 factor);   /* 0x010274DC GUESS: name, see swv21brew.c */
void swv_ColourModulate(int32 *colour,const int32 *by);   /* 0x01027538 GUESS: name, see swv21brew.c */
int32 *swv_ColourScaleFloat(int32 *colour,uint32 factor);   /* 0x01027578 GUESS: name, see swv21brew.c */
uint32 *swv_Matrix4PostMultiply(uint32 *matrix,const uint32 *other);   /* 0x010275FC GUESS: name, see swv21brew.c */
void swv_ColourAdd(int32 *colour,const int32 *add);   /* 0x0102793C GUESS: name, see swv21brew.c */
uint32 *swv_Matrix4Add(uint32 *matrix,const uint32 *other);   /* 0x01027970 GUESS: name, see swv21brew.c */
void swv_Vec3Copy(uint32 *destination,const uint32 *source);   /* 0x010279D0 GUESS: name, see swv21brew.c */
uint8 *swvArray_Assign(uint8 *array,const uint8 *source);   /* 0x010279EC GUESS: name, see swv21brew.c */
void swv_Vec4Copy(uint32 *destination,const uint32 *source);   /* 0x01027A30 GUESS: name, see swv21brew.c */
uint8 *swvRayIntersection_Assign(uint8 *intersection,const uint8 *source);   /* 0x01027A54 GUESS: name, see swv21brew.c */
uint32 *swv_Matrix4Assign(uint32 *destination,const uint32 *source);   /* 0x01027ACC GUESS: name, see swv21brew.c */
uint32 *swv_Vec3PairCopy(uint32 *destination,const uint32 *source);   /* 0x01027AE4 GUESS: name, see swv21brew.c */
uint8 *swvSkinBoneEntry_Copy(uint8 *destination,const uint8 *source);   /* 0x01027B08 GUESS: name, see swv21brew.c */
uint8 *swvImage2D_Construct(uint8 *image);   /* 0x01027B6C GUESS: name, see swv21brew.c */
void swvProceduralImage_ConstructArray(uint8 *holder);   /* 0x01027BF4 GUESS: name, see swv21brew.c */
void swvObject3D_Construct(uint8 *object);   /* 0x01027C34 GUESS: name, see swv21brew.c */
uint8 *swvVec3_Construct(uint8 *vector);   /* 0x01027C84 GUESS: name, see swv21brew.c */
void swvArray_Construct(uint8 *array);   /* 0x01027CB4 GUESS: name, see swv21brew.c */
void swvWordArray_Construct(uint8 *array);   /* 0x01027CD8 GUESS: name, see swv21brew.c */
uint8 *swvVertexStageEntry_Construct(uint8 *entry);   /* 0x01027CFC GUESS: name, see swv21brew.c */
uint8 *swvTexture2D_Construct(uint8 *texture);   /* 0x01027D0C GUESS: name, see swv21brew.c */
uint8 *swvTransform_Construct(uint8 *transform);   /* 0x01027D68 GUESS: name, see swv21brew.c */
uint32 *swvRendererVertex_Construct(uint32 *block);   /* 0x01027DBC GUESS: name, see swv21brew.c */
uint8 *swvAppearance_Construct(uint8 *appearance);   /* 0x01027E10 GUESS: name, see swv21brew.c */
void swvHalfwordArray_Construct(uint8 *array);   /* 0x01027E6C GUESS: name, see swv21brew.c */
uint32 *swvClipVertex_Construct(uint32 *vertex);   /* 0x01027E90 GUESS: name, see swv21brew.c */
void swvSection_Construct(uint8 *section);   /* 0x01027EC0 GUESS: name, see swv21brew.c */
void swvByteString_Construct(uint8 *string,const uint8 *bytes,int32 length);   /* 0x01027ED4 GUESS: name, see swv21brew.c */
uint8 *swvGraphics3D_Construct(uint8 *graphics);   /* 0x01027EEC GUESS: name, see swv21brew.c */
uint32 *swv_QuaternionFromMatrix(uint32 *quaternion,const uint32 *matrix);   /* 0x01028030 GUESS: name, see swv21brew.c */
uint32 *swvQuaternion_SetAngleAxis(uint32 *quaternion,uint32 angle,const uint32 *axis);   /* 0x01028344 GUESS: name, see swv21brew.c */
uint8 *swvIndexBuffer_Construct(uint8 *buffer);   /* 0x01028430 GUESS: name, see swv21brew.c */
uint8 *swvProceduralImage_Construct(uint8 *image);   /* 0x01028464 GUESS: name, see swv21brew.c */
uint8 *swvPolygonMode_Construct(uint8 *mode);   /* 0x010285FC GUESS: name, see swv21brew.c */
uint8 *swvM3GParser_Construct(uint8 *parser);   /* 0x01028630 GUESS: name, see swv21brew.c */
uint8 *swvVertexArray_Construct(uint8 *array);   /* 0x010286DC GUESS: name, see swv21brew.c */
void swvM3GHeader_Construct(uint8 *header);   /* 0x01028758 GUESS: name, see swv21brew.c */
uint8 *swvMorphingMesh_Construct(uint8 *mesh);   /* 0x010287CC GUESS: name, see swv21brew.c */
uint8 *swvRandom_Construct(uint8 *generator);   /* 0x0102885C GUESS: name, see swv21brew.c */
uint8 *swvVertexBuffer_Construct(uint8 *buffer);   /* 0x01028898 GUESS: name, see swv21brew.c */
uint8 *swvM3GIdentifier_Construct(uint8 *identifier);   /* 0x01028948 GUESS: name, see swv21brew.c */
uint8 *swvSwerveIdentifier_Construct(uint8 *identifier);   /* 0x0102897C GUESS: name, see swv21brew.c */
int32 *swvFixedVector_FromFloat(int32 *vector,const uint32 *source);   /* 0x010289B0 GUESS: name, see swv21brew.c */
uint32 *swvVertexStageVector_Construct(uint32 *vector);   /* 0x01028A3C GUESS: name, see swv21brew.c */
uint8 *swvEngineMarker_Construct(uint8 *marker);   /* 0x01028A6C GUESS: name, see swv21brew.c */
uint8 *swvTransformable_Construct(uint8 *transformable);   /* 0x01028A7C GUESS: name, see swv21brew.c */
uint8 *swvAnimationTrack_Construct(uint8 *track);   /* 0x01028ABC GUESS: name, see swv21brew.c */
uint8 *swvSectionStored_Construct(uint8 *section);
uint8 *swvSectionZlib_Construct(uint8 *section);
uint8 *swvCompositingMode_Construct(uint8 *mode);   /* 0x01028B58 GUESS: name, see swv21brew.c */
uint8 *swvVertexStage_Construct(uint8 *stage);   /* 0x01028BB0 GUESS: name, see swv21brew.c */
uint8 *swvKeyframeSequence_ConstructEmpty(uint8 *object);   /* 0x01028CC8 GUESS: name, see swv21brew.c */
uint8 *swvRenderer_Construct(uint8 *renderer);   /* 0x01028D2C GUESS: name, see swv21brew.c */
uint8 *swvRaster_Construct(uint8 *raster);   /* 0x01028F54 GUESS: name, see swv21brew.c */
uint8 *swvM3GReader_Construct(uint8 *reader);   /* 0x01029010 GUESS: name, see swv21brew.c */
uint8 *swvTriangleStripArray_Construct(uint8 *strips);   /* 0x010290C4 GUESS: name, see swv21brew.c */
uint32 *swvRendererLight_Construct(uint32 *light);   /* 0x01029110 GUESS: name, see swv21brew.c */
uint8 *swvAnimationController_Construct(uint8 *controller);   /* 0x010291BC GUESS: name, see swv21brew.c */
uint8 *swvCleanupFrame_Construct(uint8 *frame);   /* 0x01029208 GUESS: name, see swv21brew.c */
void swvM3GRecord_Construct(uint8 *record);   /* 0x01029268 GUESS: name, see swv21brew.c */
uint8 *swvFog_Construct(uint8 *fog);   /* 0x010292B8 GUESS: name, see swv21brew.c */
uint8 *swvMesh_Construct(uint8 *mesh);   /* 0x01029304 GUESS: name, see swv21brew.c */
uint8 *swvNode_Construct(uint8 *node);   /* 0x01029370 GUESS: name, see swv21brew.c */
uint8 *swvEmptyObject_Construct(uint8 *object);   /* 0x010293D4 GUESS: name, see swv21brew.c */
void swvExternalReference_Construct(uint8 *reference);   /* 0x010293E4 GUESS: name, see swv21brew.c */
int32 *swvColour_FromFloat(int32 *colour,uint32 red,uint32 green,uint32 blue);   /* 0x01029450 GUESS: name, see swv21brew.c */
uint32 *swv_Vec3ConstructZero(uint32 *vector);   /* 0x010294DC GUESS: name, see swv21brew.c */
uint8 *swvGroup_Construct(uint8 *group);   /* 0x0102950C GUESS: name, see swv21brew.c */
uint8 *swvWorld_Construct(uint8 *world);   /* 0x01029540 GUESS: name, see swv21brew.c */
uint8 *swvCamera_Construct(uint8 *camera);   /* 0x010295AC GUESS: name, see swv21brew.c */
uint32 *swv_Matrix4ConstructIdentity(uint32 *matrix);   /* 0x01029620 GUESS: name, see swv21brew.c */
uint32 *swv_Matrix4ConstructTranslation(uint32 *matrix,const uint32 *translation);   /* 0x01029650 GUESS: name, see swv21brew.c */
void * swv_Matrix4Copy(void *destination,const void *source);   /* 0x010296E8 GUESS: name, see swv21brew.c */
uint32 *swv_Matrix4ConstructScale(uint32 *matrix,uint32 sx,uint32 sy,uint32 sz);   /* 0x01029724 GUESS: name, see swv21brew.c */
uint32 *swv_Matrix4ConstructElements(uint32 *matrix,uint32 e0,uint32 e1,uint32 e2,uint32 e3,uint32 e4,uint32 e5,uint32 e6,uint32 e7,uint32 e8,uint32 e9,uint32 e10,uint32 e11,uint32 e12,uint32 e13,uint32 e14,uint32 e15);   /* 0x010297D4 GUESS: name, see swv21brew.c */
uint32 *swv_Matrix4Construct(uint32 *matrix);   /* 0x01029850 GUESS: name, see swv21brew.c */
uint32 *swvRaySegment_Construct(uint32 *segment);   /* 0x01029878 GUESS: name, see swv21brew.c */
uint8 *swvSkinBoneEntry_Construct(uint8 *entry);   /* 0x010298B4 GUESS: name, see swv21brew.c */
SwvSkinBoneSet *swvSkinBoneSet_Construct(SwvSkinBoneSet *set);   /* 0x010298E0 GUESS: name, see swv21brew.c */
void swvImage2D_Destroy(uint8 *image,int32 deleting);   /* 0x01029914 GUESS: name, see swv21brew.c */
void swvEngineState_Destroy(uint8 *state,int32 deleting);   /* 0x01029994 GUESS: name, see swv21brew.c */
void swvProceduralImage_DestroyArray(uint8 *holder,int32 deleting);   /* 0x010299A0 GUESS: name, see swv21brew.c */
void swvMaterial_Destroy(uint8 *material,int32 deleting);   /* 0x01029A10 GUESS: name, see swv21brew.c */
void swvObject3D_Destroy(uint8 *object,int32 deleting);   /* 0x01029A54 GUESS: name, see swv21brew.c */
void swvPickState_Destroy(uint8 *pick,int32 deleting);   /* 0x01029AC0 GUESS: name, see swv21brew.c */
void swvVec3_Destroy(uint8 *vector,int32 deleting);   /* 0x01029BF4 GUESS: name, see swv21brew.c */
void swvArray_Destroy(uint8 *array,int32 deleting);   /* 0x01029C00 GUESS: name, see swv21brew.c */
void swvReferencedFlagArray_Destroy(uint8 *array,int32 deleting);   /* 0x01029C14 GUESS: name, see swv21brew.c */
void swvFixedArray_Destroy(uint8 *array,int32 deleting);   /* 0x01029D1C GUESS: name, see swv21brew.c */
void swvTexture2D_Destroy(uint8 *texture,int32 deleting);   /* 0x01029D74 GUESS: name, see swv21brew.c */
void swvTransform_Destroy(uint8 *transform,int32 deleting);   /* 0x01029DC8 no Ghidra function; GUESS: name, see swv21brew.c */
void swvRendererVertex_Destroy(uint8 *vertex,int32 deleting);   /* 0x01029E04 no Ghidra function; GUESS: name, see swv21brew.c */
void swvAppearance_Destroy(uint8 *appearance,int32 deleting);   /* 0x01029E10 GUESS: name, see swv21brew.c */
void swvByteArray_Destroy(uint8 *array,int32 deleting);   /* 0x01029EB8 GUESS: name, see swv21brew.c */
void swvByteString_Destroy(uint8 *string,int32 deleting);   /* 0x01029FDC GUESS: name, see swv21brew.c */
void swvM3GIdentifier_Destroy(uint8 *identifier,int32 deleting);   /* 0x0102A7C8 GUESS: name, see swv21brew.c */
void swvTransformable_Destroy(uint8 *transformable,int32 deleting);   /* 0x0102A898 GUESS: name, see swv21brew.c */
void swvAnimationTrack_Destroy(uint8 *track,int32 deleting);   /* 0x0102A910 GUESS: name, see swv21brew.c */
void swvCleanupHolder_Destroy_2(uint8 **holder,int32 deleting);   /* 0x0102B194 GUESS: name, see swv21brew.c */
void swvAnimationController_Destroy(uint8 *controller,int32 deleting);   /* 0x0102B38C GUESS: name, see swv21brew.c */
void swvLightArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102B3D0 GUESS: name, see swv21brew.c */
void swvCleanupFrame_Destroy(uint8 *frame,int32 deleting);   /* 0x0102B4C4 GUESS: name, see swv21brew.c */
void swvVec3Array_Destroy(uint8 *array,int32 deleting);   /* 0x0102B524 GUESS: name, see swv21brew.c */
void swvVertexStageEntryArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102B5A4 no Ghidra function; GUESS: name, see swv21brew.c */
void swvReferenceArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102B5FC GUESS: name, see swv21brew.c */
void swvClipVertexArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102B654 GUESS: name, see swv21brew.c */
void swvAppearanceArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102B6D4 GUESS: name, see swv21brew.c */
void swvCleanupObjectArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102B72C GUESS: name, see swv21brew.c */
void swvCleanupHolder_Destroy_6(uint8 **holder,int32 deleting);   /* 0x0102B784 GUESS: name, see swv21brew.c */
void swvCleanupHolder_Destroy_7(uint8 **holder,int32 deleting);   /* 0x0102B7E0 GUESS: name, see swv21brew.c */
void swvM3GRecord_Destroy(uint8 *record,int32 deleting);   /* 0x0102B83C GUESS: name, see swv21brew.c */
void swvCleanupFrame_Destroy_2(uint8 *frame,int32 deleting);   /* 0x0102B8AC GUESS: name, see swv21brew.c */
void swvIndexBufferArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102B90C GUESS: name, see swv21brew.c */
void swvVertexStageVectorArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102B964 GUESS: name, see swv21brew.c */
void swvCleanupHolder_Destroy_4(uint8 **holder,int32 deleting);   /* 0x0102BA94 GUESS: name, see swv21brew.c */
void swvCleanupHolder_Destroy_3(uint8 **holder,int32 deleting);   /* 0x0102BAF0 GUESS: name, see swv21brew.c */
void swvCleanupHolder_Destroy_5(uint8 **holder,int32 deleting);   /* 0x0102BB44 GUESS: name, see swv21brew.c */
void swvAnimationTrackArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102BBA0 GUESS: name, see swv21brew.c */
void swvRendererLightArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102BBF8 GUESS: name, see swv21brew.c */
void swvCleanupFrameArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102BC78 no Ghidra function; GUESS: name, see swv21brew.c */
void swvCleanupHolder_Destroy(uint8 **holder,int32 deleting);   /* 0x0102BEF4 GUESS: name, see swv21brew.c */
void swvSkinBoneSetArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102BF50 GUESS: name, see swv21brew.c */
void swvRenderList_Destroy(uint8 *array,int32 deleting);   /* 0x0102BFC8 GUESS: name, see swv21brew.c */
void swvFog_Destroy(uint8 *fog,int32 deleting);   /* 0x0102C078 no Ghidra function; GUESS: name, see swv21brew.c */
void swvMesh_Destroy(uint8 *mesh,int32 deleting);   /* 0x0102C0BC no Ghidra function; GUESS: name, see swv21brew.c */
void swvNode_Destroy(uint8 *node,int32 deleting);   /* 0x0102C1DC GUESS: name, see swv21brew.c */
void swvExternalReference_Destroy(uint8 *reference,int32 deleting);   /* 0x0102C254 GUESS: name, see swv21brew.c */
void swvProceduralImageEntry_Destroy(uint32 *entry,int32 deleting);   /* 0x0102C2E8 no Ghidra function; GUESS: name, see swv21brew.c */
void swvGroup_Destroy(uint8 *group,int32 deleting);   /* 0x0102C2F4 GUESS: name, see swv21brew.c */
void swvLight_Destroy(uint8 *light,int32 deleting);   /* 0x0102C338 GUESS: name, see swv21brew.c */
void swv_Matrix4Destroy(uint32 *matrix,int32 deleting);   /* 0x0102C460 GUESS: name, see swv21brew.c */
void swvSprite3D_Destroy(uint8 *sprite,int32 deleting);   /* 0x0102C46C GUESS: name, see swv21brew.c */
void swvAnimationTrackList_Destroy(uint8 *list,int32 deleting);   /* 0x0102C4D0 GUESS: name, see swv21brew.c */
void swvRaySegment_Destroy(uint32 *segment,int32 deleting);   /* 0x0102C584 GUESS: name, see swv21brew.c */
void swvSkinBoneEntry_Destroy(uint8 *entry,int32 deleting);   /* 0x0102C590 GUESS: name, see swv21brew.c */
void swvSkinBoneSet_Destroy(SwvSkinBoneSet *set,int32 deleting);   /* 0x0102C59C GUESS: name, see swv21brew.c */
void swvAlignmentTracker_Destroy(uint8 *tracker,int32 deleting);   /* 0x0102C5A8 GUESS: name, see swv21brew.c */
int32 swv_Vec4Equal(const uint32 *vector,const uint32 *other);   /* 0x0102C620 GUESS: name, see swv21brew.c */
int32 swv_Matrix4Equal(const uint32 *matrix,const uint32 *other);   /* 0x0102C670 GUESS: name, see swv21brew.c */
void swv_Vec3Cross(uint32 *destination,const uint32 *left,const uint32 *right);   /* 0x0102C6B4 GUESS: name, see swv21brew.c */
void swv_Vec3Subtract(uint32 *destination,const uint32 *left,const uint32 *right);   /* 0x0102C760 GUESS: name, see swv21brew.c */
void swv_Vec3Negate(uint32 *destination,const uint32 *source);   /* 0x0102C7A8 GUESS: name, see swv21brew.c */
uint32 swv_Vec3Dot(const uint32 *left,const uint32 *right);   /* 0x0102C7D4 GUESS: name, see swv21brew.c */
void swv_Vec3ScaleFloat(uint32 *destination,const uint32 *source,uint32 factor);   /* 0x0102C820 GUESS: name, see swv21brew.c */
int64 swv_Vec3DotFixed(const int32 *left,const int32 *right);   /* 0x0102C868 GUESS: name, see swv21brew.c */
void swv_Matrix4TransformPoint(uint32 *result,const uint32 *matrix,const uint32 *point);   /* 0x0102C8BC GUESS: name, see swv21brew.c */
void * swv_NewArray(uint32 size);   /* 0x0102CB54 GUESS: name, see swv21brew.c */
int32 swv_Vec3Differs(const uint32 *a,const uint32 *b);   /* 0x0102CB6C GUESS: name, see swv21brew.c */
void * swv_New_2(uint32 size);   /* 0x0102CBE0 GUESS: name, see swv21brew.c */
void swv_Vec3Add(uint32 *destination,const uint32 *left,const uint32 *right);   /* 0x0102CC18 GUESS: name, see swv21brew.c */
int32 *swv_GetErrnoPtr(void);   /* 0x0102CC60 GUESS: name, see swv21brew.c */
SwvSkinBoneSet *swvSkin_BoneSetAt(const uint8 *list,int32 index);   /* 0x0102CC80 GUESS: name, see swv21brew.c */
uint32 adler32(uint32 adler,const uint8 *buf,uint32 len);
void swvAnimationController_GetActiveIntervalEnd(ISwerveObject *po,int32 *pEnd);   /* 0x0102CE5C JSR-184 1.1, see swv21brew.c */
void swvAnimationController_GetActiveIntervalStart(ISwerveObject *po,int32 *pStart);   /* 0x0102CE74 JSR-184 1.1, see swv21brew.c */
void swvAnimationController_GetPosition(ISwerveObject *po,int32 worldTime,uint32 *pSequenceTime);   /* 0x0102CE8C JSR-184 1.1, see swv21brew.c */
void swvAnimationController_GetSpeed(ISwerveObject *po,uint32 *pSpeed);   /* 0x0102CEAC JSR-184 1.1, see swv21brew.c */
void swvAnimationController_GetWeight(ISwerveObject *po,uint32 *pWeight);   /* 0x0102CECC JSR-184 1.1, see swv21brew.c */
int32 swvAnimationController_SetActiveInterval(ISwerveObject *po,int32 start,int32 end);   /* 0x0102CF84 JSR-184 1.1, see swv21brew.c */
int32 swvAnimationController_SetPosition(ISwerveObject *po,uint32 sequenceTime,int32 worldTime);   /* 0x0102CFEC JSR-184 1.1, see swv21brew.c */
int32 swvAnimationController_SetSpeed(ISwerveObject *po,uint32 speed,int32 worldTime);   /* 0x0102D060 JSR-184 1.1, see swv21brew.c */
int32 swvAnimationController_SetWeight(ISwerveObject *po,uint32 weight);   /* 0x0102D0D4 JSR-184 1.1, see swv21brew.c */
int32 swvAnimationTrack_GetController(ISwerveObject *po,ISwerveObject **ppController);   /* 0x0102D1C0 JSR-184 1.1, see swv21brew.c */
int32 swvAnimationTrack_GetKeyframeSequence(ISwerveObject *po,ISwerveObject **ppKeyframeSequence);   /* 0x0102D22C JSR-184 1.1, see swv21brew.c */
void swvAnimationTrack_GetTargetProperty(ISwerveObject *po,int32 *pProperty);   /* 0x0102D298 JSR-184 1.1, see swv21brew.c */
int32 swvAnimationTrack_Init(ISwerveObject *po,ISwerveObject *pSequence,int32 property);   /* 0x0102D310 GUESS: name, see swv21brew.c */
void swvAnimationTrack_SetController(ISwerveObject *po,ISwerveObject *pController);   /* 0x0102D3AC JSR-184 1.1, see swv21brew.c */
int32 swvAppearance_GetCompositingMode(ISwerveObject *po,ISwerveObject **ppCompositingMode);   /* 0x0102D42C JSR-184 1.1, see swv21brew.c */
int32 swvAppearance_GetFog(ISwerveObject *po,ISwerveObject **ppFog);   /* 0x0102D498 JSR-184 1.1, see swv21brew.c */
void swvAppearance_GetLayer(ISwerveObject *po,int32 *pLayer);   /* 0x0102D504 JSR-184 1.1, see swv21brew.c */
int32 swvAppearance_GetMaterial(ISwerveObject *po,ISwerveObject **ppMaterial);   /* 0x0102D51C JSR-184 1.1, see swv21brew.c */
int32 swvAppearance_GetPolygonMode(ISwerveObject *po,ISwerveObject **ppPolygonMode);   /* 0x0102D588 JSR-184 1.1, see swv21brew.c */
int32 swvAppearance_GetTexture(ISwerveObject *po,uint32 index,ISwerveObject **ppTexture);   /* 0x0102D5F4 JSR-184 1.1, see swv21brew.c */
void swvAppearance_SetCompositingMode(ISwerveObject *po,ISwerveObject *pCompositingMode);   /* 0x0102D748 JSR-184 1.1, see swv21brew.c */
void swvAppearance_SetFog(ISwerveObject *po,ISwerveObject *pFog);   /* 0x0102D768 JSR-184 1.1, see swv21brew.c */
int32 swvAppearance_SetLayer(ISwerveObject *po,int32 layer);   /* 0x0102D788 JSR-184 1.1, see swv21brew.c */
void swvAppearance_SetMaterial(ISwerveObject *po,ISwerveObject *pMaterial);   /* 0x0102D7F8 JSR-184 1.1, see swv21brew.c */
void swvAppearance_SetPolygonMode(ISwerveObject *po,ISwerveObject *pPolygonMode);   /* 0x0102D818 JSR-184 1.1, see swv21brew.c */
int32 swvAppearance_SetTexture(ISwerveObject *po,uint32 index,ISwerveObject *pTexture);   /* 0x0102D838 JSR-184 1.1, see swv21brew.c */
int32 swvTransform_IsInvertible(const uint8 *transform);   /* 0x0102DA44 GUESS: name, see swv21brew.c */
void swvBackground_GetColor(ISwerveObject *po,uint32 *pColor);   /* 0x0102DADC JSR-184 1.1, see swv21brew.c */
void swvBackground_GetCropHeight(ISwerveObject *po,int32 *pCropHeight);   /* 0x0102DAF4 JSR-184 1.1, see swv21brew.c */
void swvBackground_GetCropWidth(ISwerveObject *po,int32 *pCropWidth);   /* 0x0102DB20 JSR-184 1.1, see swv21brew.c */
void swvBackground_GetCropX(ISwerveObject *po,int32 *pCropX);   /* 0x0102DB4C JSR-184 1.1, see swv21brew.c */
void swvBackground_GetCropY(ISwerveObject *po,int32 *pCropY);   /* 0x0102DB78 JSR-184 1.1, see swv21brew.c */
int32 swvBackground_GetImage(ISwerveObject *po,ISwerveObject **ppImage);   /* 0x0102DBA4 JSR-184 1.1, see swv21brew.c */
void swvBackground_GetImageModeX(ISwerveObject *po,int32 *pMode);   /* 0x0102DC10 JSR-184 1.1, see swv21brew.c */
void swvBackground_GetImageModeY(ISwerveObject *po,int32 *pMode);   /* 0x0102DC28 JSR-184 1.1, see swv21brew.c */
void swvBackground_IsColorClearEnabled(ISwerveObject *po,uint8 *pEnabled);   /* 0x0102DD50 JSR-184 1.1, see swv21brew.c */
void swvBackground_IsDepthClearEnabled(ISwerveObject *po,uint8 *pEnabled);   /* 0x0102DD68 JSR-184 1.1, see swv21brew.c */
void swvBackground_SetColor(ISwerveObject *po,uint32 argb);   /* 0x0102DD80 JSR-184 1.1, see swv21brew.c */
void swvBackground_SetColorClearEnable(ISwerveObject *po,int32 enable);   /* 0x0102DD94 JSR-184 1.1, see swv21brew.c */
int32 swvBackground_SetCrop(ISwerveObject *po,int32 cropX,int32 cropY,int32 width,int32 height);   /* 0x0102DDB0 JSR-184 1.1, see swv21brew.c */
void swvBackground_SetDepthClearEnable(ISwerveObject *po,int32 enable);   /* 0x0102DE64 JSR-184 1.1, see swv21brew.c */
int32 swvBackground_SetImage(ISwerveObject *po,ISwerveObject *pImage);   /* 0x0102DE80 JSR-184 1.1, see swv21brew.c */
int32 swvBackground_SetImageMode(ISwerveObject *po,int32 modeX,int32 modeY);   /* 0x0102DEEC JSR-184 1.1, see swv21brew.c */
int32 swv_GrowCapacity(int32 needed,int32 capacity);   /* 0x0102DF78 GUESS: name, see swv21brew.c */
int32 swvCamera_GetProjectionParams(ISwerveObject *po,int32 length,uint32 *params,int32 *pType);   /* 0x0102E06C JSR-184 1.1, see swv21brew.c */
int32 swvCamera_GetProjectionTransform(ISwerveObject *po,ISwerveObject *transform,int32 *pType);   /* 0x0102E0DC JSR-184 1.1, see swv21brew.c */
int32 swvCamera_SetGeneric(ISwerveObject *po,ISwerveObject *transform);   /* 0x0102E1B0 JSR-184 1.1, see swv21brew.c */
int32 swvCamera_SetParallel(ISwerveObject *po,uint32 height,uint32 aspectRatio,uint32 nearDistance,uint32 farDistance);   /* 0x0102E234 JSR-184 1.1, see swv21brew.c */
int32 swvCamera_SetPerspective(ISwerveObject *po,uint32 fovy,uint32 aspectRatio,uint32 nearDistance,uint32 farDistance);   /* 0x0102E318 JSR-184 1.1, see swv21brew.c */
void swvCompositingMode_GetAlphaThreshold(ISwerveObject *po,uint32 *pThreshold);   /* 0x0102E4AC JSR-184 1.1, see swv21brew.c */
void swvCompositingMode_GetBlending(ISwerveObject *po,int32 *pMode);   /* 0x0102E4C4 JSR-184 1.1, see swv21brew.c */
void swvCompositingMode_GetDepthOffsetFactor(ISwerveObject *po,uint32 *pFactor);   /* 0x0102E4DC JSR-184 1.1, see swv21brew.c */
void swvCompositingMode_GetDepthOffsetUnits(ISwerveObject *po,uint32 *pUnits);   /* 0x0102E4F4 JSR-184 1.1, see swv21brew.c */
void swvCompositingMode_IsAlphaWriteEnabled(ISwerveObject *po,uint8 *pEnabled);   /* 0x0102E60C JSR-184 1.1, see swv21brew.c */
void swvCompositingMode_IsColorWriteEnabled(ISwerveObject *po,uint8 *pEnabled);   /* 0x0102E624 JSR-184 1.1, see swv21brew.c */
void swvCompositingMode_IsDepthTestEnabled(ISwerveObject *po,uint8 *pEnabled);   /* 0x0102E63C JSR-184 1.1, see swv21brew.c */
void swvCompositingMode_IsDepthWriteEnabled(ISwerveObject *po,uint8 *pEnabled);   /* 0x0102E654 JSR-184 1.1, see swv21brew.c */
int32 swvCompositingMode_SetAlphaThreshold(ISwerveObject *po,uint32 threshold);   /* 0x0102E66C JSR-184 1.1, see swv21brew.c */
void swvCompositingMode_SetAlphaWriteEnable(ISwerveObject *po,int32 enable);   /* 0x0102E708 JSR-184 1.1, see swv21brew.c */
int32 swvCompositingMode_SetBlending(ISwerveObject *po,int32 blending);   /* 0x0102E724 JSR-184 1.1, see swv21brew.c */
void swvCompositingMode_SetColorWriteEnable(ISwerveObject *po,int32 enable);   /* 0x0102E794 JSR-184 1.1, see swv21brew.c */
int32 swvCompositingMode_SetDepthOffset(ISwerveObject *po,uint32 factor,uint32 units);   /* 0x0102E7B0 JSR-184 1.1, see swv21brew.c */
void swvCompositingMode_SetDepthTestEnable(ISwerveObject *po,int32 enable);   /* 0x0102E828 JSR-184 1.1, see swv21brew.c */
void swvCompositingMode_SetDepthWriteEnable(ISwerveObject *po,int32 enable);   /* 0x0102E844 JSR-184 1.1, see swv21brew.c */
uint32 crc32(uint32 crc,const uint8 *buf,uint32 len);   /* 0x0102E860 zlib 1.1.4, see swv21brew.c */
int32 swvSink_Write(uint8 *sink,uint32 count,const uint8 *buffer);   /* 0x0102E968 GUESS: name, see swv21brew.c */
void swvFog_GetColor(ISwerveObject *po,uint32 *pRGB);   /* 0x0102EA40 JSR-184 1.1, see swv21brew.c */
void swvFog_GetDensity(ISwerveObject *po,uint32 *pDensity);   /* 0x0102EA5C JSR-184 1.1, see swv21brew.c */
void swvFog_GetFarDistance(ISwerveObject *po,uint32 *pFar);   /* 0x0102EA74 JSR-184 1.1, see swv21brew.c */
void swvFog_GetMode(ISwerveObject *po,int32 *pMode);   /* 0x0102EA8C JSR-184 1.1, see swv21brew.c */
void swvFog_GetNearDistance(ISwerveObject *po,uint32 *pNear);   /* 0x0102EAA4 JSR-184 1.1, see swv21brew.c */
void swvFog_SetColor(ISwerveObject *po,uint32 RGB);   /* 0x0102EB5C JSR-184 1.1, see swv21brew.c */
int32 swvFog_SetDensity(ISwerveObject *po,uint32 density);   /* 0x0102EB74 JSR-184 1.1, see swv21brew.c */
int32 swvFog_SetLinear(ISwerveObject *po,uint32 nearDistance,uint32 farDistance);   /* 0x0102EBF8 JSR-184 1.1, see swv21brew.c */
int32 swvFog_SetMode(ISwerveObject *po,int32 mode);   /* 0x0102EC78 JSR-184 1.1, see swv21brew.c */
uint32 swv_EngineState(void);   /* 0x0102ECEC GUESS: name, see swv21brew.c */
uint32 swv_CheckFloat(uint32 value);   /* 0x0102ED04 GUESS: name, see swv21brew.c */
int32 swv_SafeDivide(int32 dividend,int32 divisor);   /* 0x0102ED3C GUESS: name, see swv21brew.c */
int64 swv_SafeDivide64(uint32 aLow,int32 aHigh,uint32 bLow,int32 bHigh);   /* 0x0102ED54 GUESS: name, see swv21brew.c */
int32 swv_abs(int32 value);   /* 0x0102EDB4 GUESS: name, see swv21brew.c */
int32 swv_FixedAtan2(int32 y,int32 x);   /* 0x0102EDC0 GUESS: name, see swv21brew.c */
int32 swv_FixedAtan(int32 x);   /* 0x0102EE88 GUESS: name, see swv21brew.c (Cody and Waite's ATAN) */
int32 swv_FixedReciprocal(int32 value);   /* 0x0102F080 GUESS: name, see swv21brew.c */
int64 swv_FixedInvSqrt(uint32 value);   /* 0x0102F088 GUESS: name, see swv21brew.c */
int64 swv_FixedSqrt(int32 value);   /* 0x0102F240 GUESS: name, see swv21brew.c */
uint32 swv_expf(uint32 x);   /* 0x0102F264 GUESS: name, see swv21brew.c */
uint32 swv_InvSqrt(uint32 x);   /* 0x0102F3E4 GUESS: name, see swv21brew.c */
int32 swv_ReciprocalShifted(int32 value,int32 shift);   /* 0x0102F468 GUESS: name, see swv21brew.c */
uint8 *thunk_swvRenderer_New(void);   /* 0x0102F510 GUESS: name, see swv21brew.c */
void swvFactoryTable_RegisterTypes(uint8 *table);   /* 0x0102F514 GUESS: name, see swv21brew.c */
void swvFactoryTable_RegisterExtraTypes(uint8 *table);   /* 0x0102F774 GUESS: name, see swv21brew.c */
void swvFactoryTable_RegisterNone(uint8 *table);   /* 0x0102F7AC no Ghidra function; GUESS: name, see swv21brew.c */
void swvFactoryTable_RegisterAll(uint8 *table);   /* 0x0102F7B0 no Ghidra function; GUESS: name, see swv21brew.c */
int32 swv_Throw(int32 error);   /* 0x0102F7E0 GUESS: name, see swv21brew.c */
int32 swvGraphics3D_AddLight(ISwerveObject *po,ISwerveObject *pLight,ISwerveObject *pTransform,int32 *pIndex);   /* 0x0102F7F8 JSR-184 1.1, see swv21brew.c */
int32 swvGraphics3D_Clear(ISwerveObject *po,ISwerveObject *pBackground);   /* 0x0102F898 JSR-184 1.1, see swv21brew.c */
int32 swvGraphics3D_GetProperty(IGraphics3D *po,uint32 index,int32 *value);   /* 0x0102F960 GUESS: name, see swv21brew.c */
void swvGraphics3D_GetTargetHeight(IGraphics3D *po,int32 *pHeight);   /* 0x0102F9D0 GUESS: name, see swv21brew.c */
void swvGraphics3D_GetTargetPitch(IGraphics3D *po,int32 *pPitch);   /* 0x0102F9E8 GUESS: name, see swv21brew.c */
void swvGraphics3D_GetTargetPixels(IGraphics3D *po,uint16 **ppPixels);   /* 0x0102FA00 GUESS: name, see swv21brew.c */
void swvGraphics3D_GetTargetWidth(IGraphics3D *po,int32 *pWidth);   /* 0x0102FA18 GUESS: name, see swv21brew.c */
int32 swvGraphics3D_RenderNode(ISwerveObject *po,ISwerveObject *pNode,ISwerveObject *pTransform);   /* 0x0102FB74 JSR-184 1.1, see swv21brew.c */
int32 swvGraphics3D_RenderSubmesh(ISwerveObject *po,ISwerveObject *pVertices,ISwerveObject *pTriangles,ISwerveObject *pAppearance,ISwerveObject *pTransform,int32 scope);   /* 0x0102FC0C JSR-184 1.1, see swv21brew.c */
int32 swvGraphics3D_RenderWorld(ISwerveObject *po,ISwerveObject *pWorld);   /* 0x0102FCF8 JSR-184 1.1, see swv21brew.c */
int32 swvGraphics3D_ResetLights(ISwerveObject *po);   /* 0x0102FD7C JSR-184 1.1, see swv21brew.c */
int32 swvGraphics3D_BindBitmap(ISwerveObject *po,int32 width,int32 height,int32 pitch,void *pixels);   /* 0x0102FDD4 JSR-184 1.1, see swv21brew.c */
int32 swvGraphics3D_BindImage(ISwerveObject *po,ISwerveObject *pImage);   /* 0x0102FE4C JSR-184 1.1, see swv21brew.c */
int32 swvGraphics3D_SetCamera(ISwerveObject *po,ISwerveObject *pCamera,ISwerveObject *pTransform);   /* 0x0102FEB8 JSR-184 1.1, see swv21brew.c */
int32 swvGraphics3D_SetDepthRange(ISwerveObject *po,uint32 depthNear,uint32 depthFar);   /* 0x0102FFB8 JSR-184 1.1, see swv21brew.c */
int32 swvGraphics3D_SetTargetHints(ISwerveObject *po,int32 depthBuffer,int32 hints);   /* 0x010300A4 JSR-184 1.1, see swv21brew.c */
int32 swvGraphics3D_SetLight(ISwerveObject *po,int32 index,ISwerveObject *pLight,ISwerveObject *pTransform);   /* 0x01030110 JSR-184 1.1, see swv21brew.c */
int32 swvGraphics3D_SetViewport(IGraphics3D *po,int32 x,int32 y,int32 width,int32 height);   /* 0x01030198 JSR-184 1.1, see swv21brew.c */
void swvGraphics3D_SetTargetPixels(IGraphics3D *po,uint16 *pixels);   /* 0x01030210 GUESS: name, see swv21brew.c */
int32 swvGroup_AddChild(ISwerveObject *po,ISwerveObject *pChild);   /* 0x01030220 JSR-184 1.1, see swv21brew.c */
int32 swvGroup_GetChild(ISwerveObject *po,int32 index,ISwerveObject **ppo);   /* 0x010302EC GUESS: name, see swv21brew.c */
void swvGroup_GetChildCount(ISwerveObject *po,int32 *pCount);   /* 0x01030360 GUESS: name, see swv21brew.c */
int32 swvGroup_PickCamera(ISwerveObject *po,int32 scope,uint32 x,uint32 y,ISwerveObject *camera,ISwerveObject *ri,uint8 *pHit);   /* 0x010303F0 JSR-184 1.1, see swv21brew.c */
int32 swvGroup_PickRay(ISwerveObject *po,int32 scope,const uint32 *origin,const uint32 *direction,ISwerveObject *ri,uint8 *pHit);   /* 0x010304C0 JSR-184 1.1, see swv21brew.c */
int32 swvGroup_RemoveChild(ISwerveObject *po,ISwerveObject *pChild);   /* 0x010305B8 JSR-184 1.1, see swv21brew.c */
int32 huft_build(uint32 *b,uint32 n,uint32 s,const uint32 *d,const uint32 *e,inflate_huft **t,uint32 *m,inflate_huft *hp,uint32 *hn,uint32 *v);   /* 0x01030624 zlib 1.1.4, see swv21brew.c */
void swvImage2D_GetAlphaPlane(ISwerveObject *po,uint8 **pAlpha);   /* 0x01030AAC GUESS: name, see swv21brew.c */
void swvImage2D_GetFormat(ISwerveObject *po,int32 *pFormat);   /* 0x01030ACC JSR-184 1.1, see swv21brew.c */
void swvImage2D_GetHeight(ISwerveObject *po,int32 *pHeight);   /* 0x01030AE4 JSR-184 1.1, see swv21brew.c */
void swvImage2D_GetPalette(ISwerveObject *po,uint16 **pPalette);   /* 0x01030B10 GUESS: name, see swv21brew.c */
void swvImage2D_GetPixels(ISwerveObject *po,void **pPixels);   /* 0x01030B38 GUESS: name, see swv21brew.c */
void swvImage2D_GetWidth(ISwerveObject *po,int32 *pWidth);   /* 0x01030B58 JSR-184 1.1, see swv21brew.c */
int32 swvImage2D_InitFromPixels(ISwerveObject *po,int32 format,int32 width,int32 height,int32 size, const uint8 *pixels);   /* 0x01030C54 GUESS: name, see swv21brew.c */
int32 swvImage2D_InitEmpty(ISwerveObject *po,int32 format,int32 width,int32 height);   /* 0x01030D14 JSR-184 1.1, see swv21brew.c */
int32 swvImage2D_InitFromPalette(ISwerveObject *po,int32 format,int32 width,int32 height,int32 indexSize, const uint8 *indices,int32 paletteSize,const uint8 *palette);   /* 0x01030DBC GUESS: name, see swv21brew.c */
int32 swvImage2D_InitEmptyEx(ISwerveObject *po,int32 format,int32 width,int32 height,int32 immutable);   /* 0x01030E98 GUESS: name, see swv21brew.c */
void swvImage2D_IsMutable(ISwerveObject *po,uint8 *pMutable);   /* 0x01030F48 JSR-184 1.1, see swv21brew.c */
int32 swvImage2D_Set(ISwerveObject *po,int32 x,int32 y,int32 width,int32 height,int32 size, const uint8 *pixels);   /* 0x01030F60 JSR-184 1.1, see swv21brew.c */
void thunk_swv_InitVtbl_Object3D(void **pVtbl);   /* 0x01031030 */
int32 inflateEnd(z_stream *z);   /* 0x01031034 zlib 1.1.4, see swv21brew.c */
int32 inflateInit2_(z_stream *z,int32 w,const char *version,int32 stream_size);   /* 0x01031080 zlib 1.1.4, see swv21brew.c */
int32 inflateInit_(z_stream *z,const char *version,int32 stream_size);   /* 0x010311C4 zlib 1.1.4, see swv21brew.c */
int32 inflateReset(z_stream *z);   /* 0x010311D4 zlib 1.1.4, see swv21brew.c */
int32 inflate_blocks(inflate_blocks_state *s,z_stream *z,int32 r);   /* 0x01031224 zlib 1.1.4, see swv21brew.c */
int32 inflate_blocks_free(inflate_blocks_state *s,z_stream *z);   /* 0x01031AE4 zlib 1.1.4, see swv21brew.c */
inflate_blocks_state *inflate_blocks_new(z_stream *z,uint32 (*c)(uint32 check,const uint8 *buf,uint32 len),uint32 w);   /* 0x01031B30 zlib 1.1.4, see swv21brew.c */
void inflate_blocks_reset(inflate_blocks_state *s,z_stream *z,uint32 *c);   /* 0x01031C04 zlib 1.1.4, see swv21brew.c */
int32 inflate_codes(inflate_blocks_state *s,z_stream *z,int32 r);   /* 0x01031C90 zlib 1.1.4, see swv21brew.c */
void inflate_codes_free(inflate_codes_state *c,z_stream *z);   /* 0x0103224C zlib 1.1.4, see swv21brew.c */
inflate_codes_state *inflate_codes_new(uint32 bl,uint32 bd,inflate_huft *tl,inflate_huft *td,z_stream *z);   /* 0x01032260 zlib 1.1.4, see swv21brew.c */
int32 inflate_fast(uint32 bl,uint32 bd,inflate_huft *tl,inflate_huft *td,inflate_blocks_state *s,z_stream *z);   /* 0x010322AC zlib 1.1.4, see swv21brew.c */
int32 inflate_flush(inflate_blocks_state *s,z_stream *z,int32 r);   /* 0x01032658 zlib 1.1.4, see swv21brew.c */
int32 inflate_trees_bits(uint32 *c,uint32 *bb,inflate_huft **tb,inflate_huft *hp,z_stream *z);   /* 0x0103278C zlib 1.1.4, see swv21brew.c */
int32 inflate_trees_dynamic(uint32 nl,uint32 nd,uint32 *c,uint32 *bl,uint32 *bd,inflate_huft **tl,inflate_huft **td,inflate_huft *hp,z_stream *z);   /* 0x01032858 zlib 1.1.4, see swv21brew.c */
int32 inflate_trees_fixed(uint32 *bl,uint32 *bd,inflate_huft **tl,inflate_huft **td,z_stream *z);   /* 0x01032A28 zlib 1.1.4, see swv21brew.c */
void swvKeyframeSequence_GetDuration(ISwerveObject *po,int32 *pDuration);   /* 0x01032AC0 JSR-184 1.1, see swv21brew.c */
void swvKeyframeSequence_GetRepeatMode(ISwerveObject *po,int32 *pMode);   /* 0x01032AD8 JSR-184 1.1, see swv21brew.c */
int32 swvKeyframeSequence_Init(ISwerveObject *po,int32 keyframeCount,int32 componentCount,int32 interpolation);   /* 0x01032B70 JSR-184 1.1, see swv21brew.c */
int32 swvKeyframeSequence_SetDuration(ISwerveObject *po,int32 duration);   /* 0x01032C10 JSR-184 1.1, see swv21brew.c */
int32 swvKeyframeSequence_SetKeyframe(ISwerveObject *po,int32 index,int32 time,int32 valueLength,const uint32 *value);   /* 0x01032C84 JSR-184 1.1, see swv21brew.c */
int32 swvKeyframeSequence_SetRepeatMode(ISwerveObject *po,int32 mode);   /* 0x01032D20 JSR-184 1.1, see swv21brew.c */
int32 swvKeyframeSequence_SetValidRange(ISwerveObject *po,int32 first,int32 last);   /* 0x01032D90 JSR-184 1.1, see swv21brew.c */
void swvLight_GetColor(ISwerveObject *po,uint32 *pColor);   /* 0x01032E58 JSR-184 1.1, see swv21brew.c */
void swvLight_GetConstantAttenuation(ISwerveObject *po,uint32 *pConstant);   /* 0x01032E74 JSR-184 1.1, see swv21brew.c */
void swvLight_GetIntensity(ISwerveObject *po,uint32 *pIntensity);   /* 0x01032E8C JSR-184 1.1, see swv21brew.c */
void swvLight_GetLinearAttenuation(ISwerveObject *po,uint32 *pLinear);   /* 0x01032EA4 JSR-184 1.1, see swv21brew.c */
void swvLight_GetMode(ISwerveObject *po,int32 *pMode);   /* 0x01032EBC JSR-184 1.1, see swv21brew.c */
void swvLight_GetQuadraticAttenuation(ISwerveObject *po,uint32 *pQuadratic);   /* 0x01032ED4 JSR-184 1.1, see swv21brew.c */
void swvLight_GetSpotAngle(ISwerveObject *po,uint32 *pAngle);   /* 0x01032EEC JSR-184 1.1, see swv21brew.c */
void swvLight_GetSpotExponent(ISwerveObject *po,uint32 *pExponent);   /* 0x01032F04 JSR-184 1.1, see swv21brew.c */
int32 swvLight_SetAttenuation(ISwerveObject *po,uint32 constant,uint32 linear,uint32 quadratic);   /* 0x0103300C JSR-184 1.1, see swv21brew.c */
void swvLight_SetColor(ISwerveObject *po,uint32 color);   /* 0x010330F8 JSR-184 1.1, see swv21brew.c */
int32 swvLight_SetIntensity(ISwerveObject *po,uint32 intensity);   /* 0x01033108 JSR-184 1.1, see swv21brew.c */
int32 swvLight_SetMode(ISwerveObject *po,int32 mode);   /* 0x01033174 JSR-184 1.1, see swv21brew.c */
int32 swvLight_SetSpotAngle(ISwerveObject *po,uint32 angle);   /* 0x010331EC JSR-184 1.1, see swv21brew.c */
int32 swvLight_SetSpotExponent(ISwerveObject *po,uint32 exponent);   /* 0x01033294 JSR-184 1.1, see swv21brew.c */
int32 swvLoader_ReadBuffer(ISwerveObject *po,uint8 allowSwerve,int32 length,const uint8 *data);   /* 0x01033338 GUESS: name, see swv21brew.c */
int32 swvLoader_LoadStream(ISwerveObject *po,uint8 allowSwerve,const char *name);   /* 0x01033474 GUESS: name, see swv21brew.c */
int32 swvLoader_GetReaderObject(ISwerveObject *po,int32 index,ISwerveObject **ppo);   /* 0x01033690 GUESS: name, see swv21brew.c */
int32 swvLoader_GetReaderObjectCount(ISwerveObject *po,int32 *pCount);   /* 0x01033714 no Ghidra function; GUESS: name, see swv21brew.c */
void swvLoader_LastExternalReferenceURI(ISwerveObject *po,int32 size,uint8 *buffer,int32 *pLength);   /* 0x0103372C GUESS: name, see swv21brew.c */
void swvLoader_IsSwerveFile(ISwerveObject *po,int32 *pSwerve);   /* 0x0103374C GUESS: name, see swv21brew.c */
int32 swvLoader_Feed(ISwerveObject *po,int32 array,const uint8 *data,int32 offset,int32 length,int32 *pResult);   /* 0x010337A8 GUESS: name, see swv21brew.c */
int32 swvLoader_End(ISwerveObject *po,int32 *pResult);   /* 0x01033834 GUESS: name, see swv21brew.c */
int32 swvLoader_Begin(ISwerveObject *po,int32 allowSwerve,int32 *pResult);   /* 0x010338A0 GUESS: name, see swv21brew.c */
int32 swvLoader_Fail(ISwerveObject *po,int32 error);   /* 0x01033918 GUESS: name, see swv21brew.c */
void swvLoader_SetExternalReference(ISwerveObject *po,ISwerveObject *object);   /* 0x01033984 GUESS: name, see swv21brew.c */
uint32 *swvTransformable_GetCompositeMatrix(uint8 *transformable);   /* 0x010339A4 GUESS: name, see swv21brew.c */
int32 swvMaterial_GetColor(ISwerveObject *po,int32 target,uint32 *pArgb);   /* 0x01033A24 GUESS: name, see swv21brew.c */
void swvMaterial_GetShininess(ISwerveObject *po,uint32 *pShininess);   /* 0x01033AAC GUESS: name, see swv21brew.c */
void swvMaterial_IsVertexColorTrackingEnabled(ISwerveObject *po,uint8 *pEnabled);   /* 0x01033B34 GUESS: name, see swv21brew.c */
int32 swvMaterial_SetColor(ISwerveObject *po,uint32 targets,uint32 argb);   /* 0x01033B4C GUESS: name, see swv21brew.c */
int32 swvMaterial_SetShininess(ISwerveObject *po,uint32 shininess);   /* 0x01033BB4 GUESS: name, see swv21brew.c */
void swvMaterial_SetVertexColorTrackingEnable(ISwerveObject *po,int32 enable);   /* 0x01033C50 GUESS: name, see swv21brew.c */
int32 swvMesh_GetAppearance(ISwerveObject *po,int32 index,ISwerveObject **ppo);   /* 0x01033CCC GUESS: name, see swv21brew.c */
int32 swvMesh_GetIndexBuffer(ISwerveObject *po,int32 index,ISwerveObject **ppo);   /* 0x01033D40 GUESS: name, see swv21brew.c */
void swvMesh_GetSubmeshCount(ISwerveObject *po,int32 *pCount);   /* 0x01033DB4 GUESS: name, see swv21brew.c */
int32 swvMesh_GetVertexBuffer(ISwerveObject *po,ISwerveObject **ppo);   /* 0x01033DCC GUESS: name, see swv21brew.c */
int32 swvMesh_Init(ISwerveObject *po,ISwerveObject *vertexBuffer,uint32 submeshCount,ISwerveObject *const *indexBuffers,uint32 appearanceCount,ISwerveObject *const *appearances);   /* 0x01033EC4 GUESS: name, see swv21brew.c */
int32 swvMesh_InitSingle(ISwerveObject *po,ISwerveObject *vertexBuffer,ISwerveObject *indexBuffer,ISwerveObject *appearance);   /* 0x010340D0 GUESS: name, see swv21brew.c */
int32 swvMesh_SetAppearance(ISwerveObject *po,int32 index,ISwerveObject *appearance);   /* 0x0103418C GUESS: name, see swv21brew.c */
int32 swvMorphingMesh_GetMorphTarget(ISwerveObject *po,int32 index,ISwerveObject **ppo);   /* 0x01034260 GUESS: name, see swv21brew.c */
void swvMorphingMesh_GetMorphTargetCount(ISwerveObject *po,int32 *pCount);   /* 0x010342F0 GUESS: name, see swv21brew.c */
int32 swvMorphingMesh_GetWeights(ISwerveObject *po,int32 count,uint32 *weights);   /* 0x01034308 GUESS: name, see swv21brew.c */
int32 swvMorphingMesh_Init(ISwerveObject *po,ISwerveObject *vertexBuffer,uint32 targetCount,ISwerveObject *const *targets,uint32 submeshCount,ISwerveObject *const *indexBuffers,uint32 appearanceCount,ISwerveObject *const *appearances);   /* 0x010343F4 GUESS: name, see swv21brew.c */
int32 swvMorphingMesh_InitSingle(ISwerveObject *po,ISwerveObject *vertexBuffer,uint32 targetCount,ISwerveObject *const *targets,ISwerveObject *indexBuffer,ISwerveObject *appearance);   /* 0x010346BC GUESS: name, see swv21brew.c */
int32 swvMorphingMesh_SetWeights(ISwerveObject *po,int32 count,const uint32 *weights);   /* 0x01034834 GUESS: name, see swv21brew.c */
int32 swvNode_Align(ISwerveObject *po,ISwerveObject *reference);   /* 0x010348B0 GUESS: name, see swv21brew.c */
void swvNode_GetAlphaFactor(ISwerveObject *po,uint32 *pAlpha);   /* 0x0103491C GUESS: name, see swv21brew.c */
int32 swvNode_GetParent(ISwerveObject *po,ISwerveObject **ppo);   /* 0x01034934 GUESS: name, see swv21brew.c */
void swvNode_GetScope(ISwerveObject *po,int32 *pScope);   /* 0x010349A0 JSR-184 1.1, see swv21brew.c */
int32 swvNode_GetTransformTo(ISwerveObject *po,ISwerveObject *target,ISwerveObject *transform, uint8 *pResult);   /* 0x010349B8 GUESS: name, see swv21brew.c */
void swv_InitVtbl_Node(void **pVtbl);   /* 0x01034A6C GUESS: name, see swv21brew.c */
void swvNode_IsPickingEnabled(ISwerveObject *po,uint8 *pEnabled);   /* 0x01034B3C GUESS: name, see swv21brew.c */
void swvNode_IsRenderingEnabled(ISwerveObject *po,uint8 *pEnabled);   /* 0x01034B5C GUESS: name, see swv21brew.c */
int32 swvNode_SetAlignment(ISwerveObject *po,ISwerveObject *zReference,int32 zTarget, ISwerveObject *yReference,int32 yTarget);   /* 0x01034B78 GUESS: name, see swv21brew.c */
int32 swvNode_SetAlphaFactor(ISwerveObject *po,uint32 alpha);   /* 0x01034C3C GUESS: name, see swv21brew.c */
void swvNode_SetPickingEnable(ISwerveObject *po,int32 enable);   /* 0x01034CD8 GUESS: name, see swv21brew.c */
void swvNode_SetRenderingEnable(ISwerveObject *po,int32 enable);   /* 0x01034CF0 GUESS: name, see swv21brew.c */
void swvNode_SetScope(ISwerveObject *po,int32 scope);   /* 0x01034D08 JSR-184 1.1, see swv21brew.c */
int32 swvObject3D_AddAnimationTrack(ISwerveObject *po,ISwerveObject *track);   /* 0x01034D24 JSR-184 1.1, see swv21brew.c */
int32 swvObject3D_Animate(ISwerveObject *po,int32 worldTime,int32 *pValidity);   /* 0x01034DA8 JSR-184 1.1, see swv21brew.c */
int32 swvObject3D_Duplicate(ISwerveObject *po,ISwerveObject **ppo);   /* 0x01034E14 JSR-184 1.1, see swv21brew.c */
int32 swvObject3D_Find(ISwerveObject *po,int32 userId,ISwerveObject **ppo);   /* 0x01034E8C JSR-184 1.1, see swv21brew.c */
int32 swvObject3D_GetAnimationTrack(ISwerveObject *po,int32 index,ISwerveObject **ppo);   /* 0x01034F00 GUESS: name, see swv21brew.c */
void swvObject3D_GetAnimationTrackCount(ISwerveObject *po,int32 *pCount);   /* 0x01034F74 GUESS: name, see swv21brew.c */
int32 swvObject3D_GetReferences(ISwerveObject *po,uint32 max,ISwerveObject **refs,uint32 *pCount);   /* 0x01034F94 GUESS: name, see swv21brew.c */
void swvObject3D_GetUserId(ISwerveObject *po,int32 *pUserId);   /* 0x010350FC JSR-184 1.1, see swv21brew.c */
int32 swvObject3D_GetUserParameter(ISwerveObject *po,int32 id,int32 size,uint8 *buffer,int32 *pLength);   /* 0x01035114 GUESS: name, see swv21brew.c */
void swvObject3D_GetUserParameterId(ISwerveObject *po,int32 index,int32 *pId);   /* 0x01035134 GUESS: name, see swv21brew.c */
int32 swvObject3D_GetUserParameterAt(ISwerveObject *po,int32 index,int32 size,uint8 *buffer,int32 *pLength);   /* 0x0103515C GUESS: name, see swv21brew.c */
void swv_InitVtbl_Object3D(void **pVtbl);   /* 0x0103517C GUESS: name, see swv21brew.c */
int32 swvObject3D_RemoveAnimationTrack(ISwerveObject *po,ISwerveObject *track);   /* 0x01035270 GUESS: name, see swv21brew.c */
void swvObject3D_ClearUserParameters(ISwerveObject *po);   /* 0x010352F4 GUESS: name, see swv21brew.c */
void swvObject3D_SetUserId(ISwerveObject *po,int32 userId);   /* 0x01035304 JSR-184 1.1, see swv21brew.c */
int32 swvObject3D_SetUserParameter(ISwerveObject *po,int32 id,int32 length,const uint8 *data);   /* 0x01035318 GUESS: name, see swv21brew.c */
uint16 * swvRenderer_DepthBuffer(const uint8 *renderer);   /* 0x01035388 GUESS: name, see swv21brew.c */
void png_check_chunk_name(uint8 *png_ptr,const uint8 *chunk_name);   /* 0x01035404 libpng 1.2.0, see swv21brew.c */
void png_chunk_error(uint8 *png_ptr,const char *message);   /* 0x01035488 libpng 1.2.0, see swv21brew.c */
void png_chunk_warning(uint8 *png_ptr,const char *message);   /* 0x010354B4 libpng 1.2.0, see swv21brew.c */
void png_combine_row(uint8 *png_ptr,uint8 *row,int32 mask);   /* 0x010354E0 libpng */
int32 png_crc_error(uint8 *png_ptr);   /* 0x01035704 libpng 1.2.0, see swv21brew.c */
int32 png_crc_finish(uint8 *png_ptr,uint32 skip);   /* 0x01035774 libpng 1.2.0, see swv21brew.c */
void png_calculate_crc(uint8 *png_ptr,const uint8 *ptr,uint32 length);   /* 0x010353B4 no Ghidra function; libpng 1.2.0, see swv21brew.c */
void png_crc_read(uint8 *png_ptr,uint8 *buf,uint32 length);   /* 0x01035814 libpng 1.2.0, see swv21brew.c */
uint8 *png_create_info_struct(uint8 *png_ptr);   /* 0x0103583C libpng 1.2.0, see swv21brew.c */
uint8 *png_create_read_struct(const char *user_png_ver,void *error_ptr,void (*error_fn)(uint8 *png_ptr,const char *message),void (*warn_fn)(uint8 *png_ptr,const char *message));   /* 0x0103586C libpng 1.2.0, see swv21brew.c */
void *png_create_struct(int32 type);   /* 0x01035A40 libpng 1.2.0, see swv21brew.c */
void png_destroy_read_struct(uint8 **png_ptr_ptr,uint8 **info_ptr_ptr,uint8 **end_info_ptr_ptr);   /* 0x01035A84 libpng 1.2.0, see swv21brew.c */
void png_destroy_struct(void *struct_ptr);   /* 0x01035B08 libpng 1.2.0, see swv21brew.c */
void png_do_chop(uint8 *row_info,uint8 *row);   /* 0x01035B14 libpng 1.2.0, see swv21brew.c */
void png_do_read_interlace(uint8 *png_ptr);   /* 0x01035B70 libpng 1.2.0, see swv21brew.c */
void png_do_read_transformations(uint8 *png_ptr);   /* 0x01035E84 libpng 1.2.0, see swv21brew.c */
void png_do_unpack(uint8 *row_info,uint8 *row);   /* 0x01035F30 libpng 1.2.0, see swv21brew.c */
void png_error(uint8 *png_ptr,const char *message);   /* 0x01036088 libpng */
void png_format_buffer(uint8 *png_ptr,char *buffer,const char *message);   /* 0x010360B0 libpng 1.2.0, see swv21brew.c */
void png_free(uint8 *png_ptr,void *ptr);   /* 0x01036188 libpng 1.2.0, see swv21brew.c */
void png_free_data(uint8 *png_ptr,uint8 *info_ptr,uint32 mask,int32 num);   /* 0x0103619C libpng 1.2.0, see swv21brew.c */
uint32 png_get_IHDR(uint8 *png_ptr,uint8 *info_ptr,uint32 *width,uint32 *height,int32 *bit_depth,int32 *color_type,int32 *interlace_type,int32 *compression_type,int32 *filter_type);   /* 0x010362A0 libpng 1.2.0, see swv21brew.c */
uint32 png_get_PLTE(uint8 *png_ptr,uint8 *info_ptr,uint8 **palette,int32 *num_palette);   /* 0x01036370 libpng 1.2.0, see swv21brew.c */
uint32 png_get_tRNS(uint8 *png_ptr,uint8 *info_ptr,uint8 **trans,int32 *num_trans,uint8 **trans_values);   /* 0x010363A8 libpng 1.2.0, see swv21brew.c */
uint16 png_get_uint_16(const uint8 *buf);   /* 0x01036424 libpng 1.2.0, see swv21brew.c */
uint32 png_get_uint_32(const uint8 *buf);   /* 0x01036438 libpng 1.2.0, see swv21brew.c */
uint32 png_get_valid(uint8 *png_ptr,uint8 *info_ptr,uint32 flag);   /* 0x0103645C libpng 1.2.0, see swv21brew.c */
void png_handle_IEND(uint8 *png_ptr,uint8 *info_ptr,uint32 length);   /* 0x01036474 libpng 1.2.0, see swv21brew.c */
void png_handle_IHDR(uint8 *png_ptr,uint8 *info_ptr,uint32 length);   /* 0x010364D4 libpng 1.2.0, see swv21brew.c */
void png_handle_PLTE(uint8 *png_ptr,uint8 *info_ptr,uint32 length);   /* 0x01036610 libpng 1.2.0, see swv21brew.c */
void png_handle_tRNS(uint8 *png_ptr,uint8 *info_ptr,uint32 length);   /* 0x01036838 libpng 1.2.0, see swv21brew.c */
void png_handle_unknown(uint8 *png_ptr,uint8 *info_ptr,uint32 length);   /* 0x010369F4 libpng 1.2.0, see swv21brew.c */
void png_info_destroy(uint8 *png_ptr,uint8 *info_ptr);   /* 0x01036A70 libpng 1.2.0, see swv21brew.c */
void png_info_init_3(uint8 **ptr_ptr,uint32 png_info_struct_size);   /* 0x01036A98 libpng 1.2.0, see swv21brew.c */
void png_init_read_transformations(uint8 *png_ptr);   /* 0x01036ACC libpng 1.2.0, see swv21brew.c */
void *png_malloc(uint8 *png_ptr,uint32 size);   /* 0x01036AD0 libpng */
/* 0x01036B0C libpng */
void *png_memcpy_check(uint8 *png_ptr,void *s1,void *s2,uint32 length);   /* 0x01036B0C libpng */
/* 0x01036B1C libpng */
void *png_memset_check(uint8 *png_ptr,void *s1,int32 value,uint32 length);   /* 0x01036B1C libpng */
void png_read_data(uint8 *png_ptr,uint8 *data,uint32 length);   /* 0x01036B2C libpng */
void png_read_destroy(uint8 *png_ptr,uint8 *info_ptr,uint8 *end_info_ptr);   /* 0x01036B48 libpng 1.2.0, see swv21brew.c */
void png_read_end(uint8 *png_ptr,uint8 *info_ptr);   /* 0x01036C24 libpng 1.2.0, see swv21brew.c */
void png_read_filter_row(uint8 *png_ptr,uint8 *row_info,uint8 *row,uint8 *prev_row,int32 filter);   /* 0x01036DB4 libpng 1.2.0, see swv21brew.c */
void png_read_finish_row(uint8 *png_ptr);   /* 0x01036F6C libpng 1.2.0, see swv21brew.c */
void png_read_image(uint8 *png_ptr,uint8 **image);   /* 0x01037248 libpng 1.2.0, see swv21brew.c */
void png_read_info(uint8 *png_ptr,uint8 *info_ptr);   /* 0x010372A8 libpng 1.2.0, see swv21brew.c */
void png_read_row(uint8 *png_ptr,uint8 *row,uint8 *dsp_row);   /* 0x010374DC libpng 1.2.0, see swv21brew.c */
void png_read_start_row(uint8 *png_ptr);   /* 0x01037904 libpng 1.2.0, see swv21brew.c */
void png_reset_crc(uint8 *png_ptr);   /* 0x01037A70 libpng 1.2.0, see swv21brew.c */
void png_set_IHDR(uint8 *png_ptr,uint8 *info_ptr,uint32 width,uint32 height,int32 bit_depth,int32 color_type,int32 interlace_type,int32 compression_type,int32 filter_type);   /* 0x01037A90 libpng 1.2.0, see swv21brew.c */
void png_set_PLTE(uint8 *png_ptr,uint8 *info_ptr,const uint8 *palette,int32 num_palette);   /* 0x01037C78 libpng 1.2.0, see swv21brew.c */
void png_set_error_fn(uint8 *png_ptr,void *error_ptr,void (*error_fn)(uint8 *png_ptr,const char *message),void (*warning_fn)(uint8 *png_ptr,const char *message));   /* 0x01037CF8 libpng 1.2.0, see swv21brew.c */
int32 png_set_interlace_handling(uint8 *png_ptr);   /* 0x01037D08 libpng 1.2.0, see swv21brew.c */
void png_set_packing(uint8 *png_ptr);   /* 0x01037D28 libpng 1.2.0, see swv21brew.c */
void png_set_read_fn(uint8 *png_ptr,void *io_ptr,void (*read_data_fn)(uint8 *png_ptr,uint8 *data,uint32 length));   /* 0x01037D48 libpng 1.2.0, see swv21brew.c */
void png_set_strip_16(uint8 *png_ptr);   /* 0x01037D98 libpng 1.2.0, see swv21brew.c */
void png_set_tRNS(uint8 *png_ptr,uint8 *info_ptr,const uint8 *trans,int32 num_trans,const uint8 *trans_values);   /* 0x01037DA8 libpng 1.2.0, see swv21brew.c */
int32 png_sig_cmp(const uint8 *sig,uint32 start,uint32 numToCheck);   /* 0x01037E48 libpng */
void png_warning(uint8 *png_ptr,const char *message);   /* 0x01037EB0 libpng */
void *png_zalloc(void *png_ptr,uint32 items,uint32 size);   /* 0x01037EEC libpng 1.2.0, see swv21brew.c */
void png_zfree(void *png_ptr,void *ptr);   /* 0x01037F3C libpng 1.2.0, see swv21brew.c */
void swvPolygonMode_GetCulling(ISwerveObject *po,int32 *pCulling);   /* 0x01037FA0 JSR-184 1.1, see swv21brew.c */
void swvPolygonMode_GetShading(ISwerveObject *po,int32 *pShading);   /* 0x01037FC0 JSR-184 1.1, see swv21brew.c */
void swvPolygonMode_GetWinding(ISwerveObject *po,int32 *pWinding);   /* 0x01037FE0 JSR-184 1.1, see swv21brew.c */
void swvPolygonMode_IsTwoSidedLightingEnabled(ISwerveObject *po,uint8 *pEnabled);   /* 0x010380B0 JSR-184 1.1, see swv21brew.c */
int32 swvPolygonMode_SetCulling(ISwerveObject *po,int32 culling);   /* 0x010380D0 JSR-184 1.1, see swv21brew.c */
void swvPolygonMode_SetLocalCameraLightingEnable(ISwerveObject *po,int32 enable);   /* 0x01038148 JSR-184 1.1, see swv21brew.c */
void swvPolygonMode_SetPerspectiveCorrectionEnable(ISwerveObject *po,int32 enable);   /* 0x01038160 JSR-184 1.1, see swv21brew.c */
int32 swvPolygonMode_SetShading(ISwerveObject *po,int32 shading);   /* 0x01038178 JSR-184 1.1, see swv21brew.c */
void swvPolygonMode_SetTwoSidedLightingEnable(ISwerveObject *po,int32 enable);   /* 0x010381F0 JSR-184 1.1, see swv21brew.c */
int32 swvPolygonMode_SetWinding(ISwerveObject *po,int32 winding);   /* 0x01038208 JSR-184 1.1, see swv21brew.c */
void swvCleanupFrame_Append(uint8 *frame,const uint32 *slot);   /* 0x01038280 GUESS: name, see swv21brew.c */
void swvRayIntersection_GetDistance(ISwerveObject *po,uint32 *pDistance);   /* 0x01038340 JSR-184 1.1, see swv21brew.c */
int32 swvRayIntersection_GetIntersected(ISwerveObject *po,ISwerveObject **ppo);   /* 0x01038358 JSR-184 1.1, see swv21brew.c */
void swvRayIntersection_GetNormalX(ISwerveObject *po,uint32 *pX);   /* 0x010383C4 JSR-184 1.1, see swv21brew.c */
void swvRayIntersection_GetNormalY(ISwerveObject *po,uint32 *pY);   /* 0x010383DC JSR-184 1.1, see swv21brew.c */
void swvRayIntersection_GetNormalZ(ISwerveObject *po,uint32 *pZ);   /* 0x010383F4 JSR-184 1.1, see swv21brew.c */
int32 swvRayIntersection_GetRay(ISwerveObject *po,int32 length,uint32 *ray);   /* 0x0103840C JSR-184 1.1, see swv21brew.c */
void swvRayIntersection_GetSubmeshIndex(ISwerveObject *po,int32 *pIndex);   /* 0x01038488 JSR-184 1.1, see swv21brew.c */
int32 swvRayIntersection_GetTextureS(ISwerveObject *po,uint32 index,uint32 *pCoord);   /* 0x010384A0 JSR-184 1.1, see swv21brew.c */
int32 swvRayIntersection_GetTextureT(ISwerveObject *po,uint32 index,uint32 *pCoord);   /* 0x01038518 JSR-184 1.1, see swv21brew.c */
uint32 swv_ReadLE32(const uint8 *bytes);   /* 0x01038624 GUESS: name, see swv21brew.c */
int32 swv_RoundToInt32Clamped(uint32 value,int32 minimum,int32 maximum);   /* 0x01038644 GUESS: name, see swv21brew.c */
uint8 *swvCleanupHolder_Release_3(uint8 **holder);   /* 0x010386CC GUESS: name, see swv21brew.c */
uint8 *swvCleanupHolder_Release_4(uint8 **holder);   /* 0x010386FC GUESS: name, see swv21brew.c */
uint8 *swvCleanupHolder_Release(uint8 **holder);   /* 0x01038730 GUESS: name, see swv21brew.c */
uint8 *swvCleanupHolder_Release_2(uint8 **holder);   /* 0x01038760 GUESS: name, see swv21brew.c */
int32 swvSkinnedMesh_AddTransform(ISwerveObject *po,ISwerveObject *bone,int32 weight,int32 firstVertex,int32 numVertices);   /* 0x01038794 GUESS: name, see swv21brew.c */
int32 swvSkinnedMesh_GetSkeleton(ISwerveObject *po,ISwerveObject **ppo);   /* 0x01038878 JSR-184 1.1, see swv21brew.c */
int32 swvSkinnedMesh_Init(ISwerveObject *po,ISwerveObject *vertexBuffer,uint32 submeshCount, ISwerveObject *const *indexBuffers,uint32 appearanceCount,ISwerveObject *const *appearances, ISwerveObject *skeleton);   /* 0x01038934 GUESS: name, see swv21brew.c */
int32 swvSkinnedMesh_InitSingle(ISwerveObject *po,ISwerveObject *vertexBuffer,ISwerveObject *indexBuffer, ISwerveObject *appearance,ISwerveObject *skeleton);   /* 0x01038B54 GUESS: name, see swv21brew.c */
int32 swvSprite3D_GetAppearance(ISwerveObject *po,ISwerveObject **ppo);   /* 0x01038C8C JSR-184 1.1, see swv21brew.c */
void swvSprite3D_GetCropHeight(ISwerveObject *po,int32 *pHeight);   /* 0x01038CF8 JSR-184 1.1, see swv21brew.c */
void swvSprite3D_GetCropWidth(ISwerveObject *po,int32 *pWidth);   /* 0x01038D10 JSR-184 1.1, see swv21brew.c */
void swvSprite3D_GetCropX(ISwerveObject *po,int32 *pX);   /* 0x01038D28 JSR-184 1.1, see swv21brew.c */
void swvSprite3D_GetCropY(ISwerveObject *po,int32 *pY);   /* 0x01038D40 JSR-184 1.1, see swv21brew.c */
int32 swvSprite3D_GetImage(ISwerveObject *po,ISwerveObject **ppo);   /* 0x01038D58 JSR-184 1.1, see swv21brew.c */
int32 swvSprite3D_Init(ISwerveObject *po,int32 scaled,ISwerveObject *pImage,ISwerveObject *pAppearance);   /* 0x01038E84 JSR-184 1.1, see swv21brew.c */
void swvSprite3D_IsScaled(ISwerveObject *po,uint8 *pScaled);   /* 0x01038F38 JSR-184 1.1, see swv21brew.c */
void swvSprite3D_SetAppearance(ISwerveObject *po,ISwerveObject *pAppearance);   /* 0x01038F50 JSR-184 1.1, see swv21brew.c */
int32 swvSprite3D_SetCrop(ISwerveObject *po,int32 x,int32 y,int32 width,int32 height);   /* 0x01038F70 JSR-184 1.1, see swv21brew.c */
int32 swvSprite3D_SetImage(ISwerveObject *po,ISwerveObject *pImage);   /* 0x01038FE8 JSR-184 1.1, see swv21brew.c */
int32 swv_CountLeadingZeros(int32 value);   /* 0x0103906C GUESS: name, see swv21brew.c */
int32 swv_FixedPower(int32 x,int32 n);   /* 0x010390AC GUESS: name, see swv21brew.c */
int32 swv_Abs(int32 value);   /* 0x01039270 GUESS: name, see swv21brew.c */
void swvDepthImage_GetDepthOffset(ISwerveObject *po,uint32 *pOffset);   /* 0x010392DC GUESS: name, see swv21brew.c */
void swvDepthImage_GetDepthScale(ISwerveObject *po,uint32 *pScale);   /* 0x010392F4 GUESS: name, see swv21brew.c */
int32 swvDepthImage_Init(ISwerveObject *po,int32 width,int32 height,int32 length,const uint8 *data);   /* 0x0103937C GUESS: name, see swv21brew.c */
int32 swvDepthImage_InitEmpty(ISwerveObject *po,int32 width,int32 height);   /* 0x01039424 GUESS: name, see swv21brew.c */
int32 swvDepthImage_SetDepthOffset(ISwerveObject *po,uint32 offset);   /* 0x010394AC GUESS: name, see swv21brew.c */
int32 swvDepthImage_SetDepthScale(ISwerveObject *po,uint32 scale);   /* 0x01039510 GUESS: name, see swv21brew.c */
uint32 thunk_adler32(uint32 adler,const uint8 *buf,uint32 len);   /* 0x01039594 zlib 1.1.4, see swv21brew.c */
uint32 thunk_swvInflater_Close(SwvInflater **pInflater);   /* 0x010395B0 see swv21brew.c */
uint32 swvInflater_Feed(const uint8 *data,uint32 length,SwvInflater **pInflater);   /* 0x010395B4 GUESS: name, see swv21brew.c */
uint32 swvInflater_Close(SwvInflater **pInflater);   /* 0x01039670 GUESS: name, see swv21brew.c */
uint32 swvInflater_Open(uint32 tag,void *sink,SwvInflater **pInflater);   /* 0x010396CC GUESS: name, see swv21brew.c */
void swv_FreeAppData(AEEApplet *applet);   /* 0x010398E8 GUESS: name, see swv21brew.c */
int32 swvLoader_GetObject(ISwerveObject *po,int32 index,ISwerveObject **ppo);   /* 0x010399C4 GUESS: name, see swv21brew.c */
int32 swvLoader_GetObjectCount(ISwerveObject *po,int32 *pCount);   /* 0x01039A10 GUESS: name, see swv21brew.c */
int32 swvLoader_LoadBuffer(ISwerveObject *po,int32 length,const uint8 *data);   /* 0x01039A28 GUESS: name, see swv21brew.c */
int32 swvLoader_Load(ISwerveObject *po,const char *name);   /* 0x01039AAC GUESS: name, see swv21brew.c */
int32 swvLoader_FetchExternalReferences(ISwerveObject *po,const char *name);   /* 0x01039C24 GUESS: name, see swv21brew.c */
void * thunk_swv_memcpy(void *destination,const void *source,uint32 byteCount);   /* 0x01039DEC */
int32 swvLoader_DecodePng(int32 length,const uint8 *data,void **ppImage);   /* 0x0103A77C GUESS: name, see swv21brew.c */
int32 swvLoader_ReadImageStream(ISwerveObject *po,const char *name,void **ppImage);   /* 0x0103AD28 GUESS: name, see swv21brew.c */
void swv_RestoreSectionCaching(void);   /* 0x0103AE48 GUESS: name, see swv21brew.c */
void swv_SetSectionWriteBack(const void *address);   /* 0x0103AED8 GUESS: name, see swv21brew.c */
int32 swv_IsRelativePath(const char *path);   /* 0x0103AFB4 GUESS: name, see swv21brew.c */
int32 swvLoader_ReadArchiveEntry(ISwerveObject *po,const char *name,int32 size,uint8 *buffer,int32 *pLength);   /* 0x0103AFF8 GUESS: name, see swv21brew.c */
int32 swvLoader_ReadFile(ISwerveObject *po,const char *name,int32 size,uint8 *buffer,int32 *pLength);   /* 0x0103B0A4 GUESS: name, see swv21brew.c */
uint32 swv_JoinPath(const char *base,const char *path,char *out);   /* 0x0103B154 GUESS: name, see swv21brew.c */
void swvTexture2D_GetBlendColor(ISwerveObject *po,uint32 *pRGB);   /* 0x0103B260 JSR-184 1.1, see swv21brew.c */
void swvTexture2D_GetBlending(ISwerveObject *po,int32 *pFunc);   /* 0x0103B278 JSR-184 1.1, see swv21brew.c */
int32 swvTexture2D_GetImage(ISwerveObject *po,ISwerveObject **ppo);   /* 0x0103B290 JSR-184 1.1, see swv21brew.c */
void swvTexture2D_GetWrappingS(ISwerveObject *po,int32 *pWrapS);   /* 0x0103B2FC JSR-184 1.1, see swv21brew.c */
void swvTexture2D_GetWrappingT(ISwerveObject *po,int32 *pWrapT);   /* 0x0103B314 JSR-184 1.1, see swv21brew.c */
int32 swvTexture2D_Init(ISwerveObject *po,ISwerveObject *pImage);   /* 0x0103B3EC JSR-184 1.1, see swv21brew.c */
void swvTexture2D_SetBlendColor(ISwerveObject *po,uint32 RGB);   /* 0x0103B46C JSR-184 1.1, see swv21brew.c */
int32 swvTexture2D_SetBlending(ISwerveObject *po,int32 func);   /* 0x0103B480 JSR-184 1.1, see swv21brew.c */
int32 swvTexture2D_SetFiltering(ISwerveObject *po,int32 levelFilter,int32 imageFilter);   /* 0x0103B4F0 JSR-184 1.1, see swv21brew.c */
int32 swvTexture2D_SetImage(ISwerveObject *po,ISwerveObject *pImage);   /* 0x0103B57C JSR-184 1.1, see swv21brew.c */
int32 swvTexture2D_SetWrapping(ISwerveObject *po,int32 wrapS,int32 wrapT);   /* 0x0103B600 JSR-184 1.1, see swv21brew.c */
int32 swvTransform_Get(ISwerveObject *po,int32 length,uint32 *matrix);   /* 0x0103B6EC JSR-184 1.1, see swv21brew.c */
int32 swvTransform_InitCopy(ISwerveObject *po,ISwerveObject *pSource);   /* 0x0103B84C JSR-184 1.1, see swv21brew.c */
int32 swvTransform_Invert(ISwerveObject *po);   /* 0x0103B8CC JSR-184 1.1, see swv21brew.c */
int32 swvTransform_PostMultiply(ISwerveObject *po,ISwerveObject *pOther);   /* 0x0103B924 JSR-184 1.1, see swv21brew.c */
int32 swvTransform_PostRotate(ISwerveObject *po,const uint32 *angleAxis);   /* 0x0103B9A8 JSR-184 1.1, see swv21brew.c */
int32 swvTransform_PostRotateQuat(ISwerveObject *po,const uint32 *quaternion);   /* 0x0103BAA8 JSR-184 1.1, see swv21brew.c */
int32 swvTransform_PostScale(ISwerveObject *po,const uint32 *scale);   /* 0x0103BBA8 JSR-184 1.1, see swv21brew.c */
int32 swvTransform_PostTranslate(ISwerveObject *po,const uint32 *translation);   /* 0x0103BC40 JSR-184 1.1, see swv21brew.c */
void swvTransform_SetIdentity(ISwerveObject *po);   /* 0x0103BCD8 JSR-184 1.1, see swv21brew.c */
int32 swvTransform_SetMatrix(ISwerveObject *po,int32 length,const uint32 *matrix);   /* 0x0103BCE8 JSR-184 1.1, see swv21brew.c */
int32 swvTransform_Set(ISwerveObject *po,ISwerveObject *pSource);   /* 0x0103BD64 JSR-184 1.1, see swv21brew.c */
int32 swvTransform_TransformArray(ISwerveObject *po,ISwerveObject *pIn,int32 outLength,uint32 *out,int32 w);   /* 0x0103BDE8 JSR-184 1.1, see swv21brew.c */
int32 swvTransform_TransformVector(ISwerveObject *po,int32 length,uint32 *vectors);   /* 0x0103BE9C JSR-184 1.1, see swv21brew.c */
int32 swvTransform_Transpose(ISwerveObject *po);   /* 0x0103BF18 JSR-184 1.1, see swv21brew.c */
int32 swvTransformable_GetCompositeTransform(ISwerveObject *po,ISwerveObject *pTransform);   /* 0x0103BF28 JSR-184 1.1, see swv21brew.c */
void swvTransformable_GetOrientation(ISwerveObject *po,uint32 *angleAxis);   /* 0x0103BFAC JSR-184 1.1, see swv21brew.c */
void swvTransformable_GetScale(ISwerveObject *po,uint32 *xyz);   /* 0x0103C03C JSR-184 1.1, see swv21brew.c */
int32 swvTransformable_GetTransform(ISwerveObject *po,ISwerveObject *pTransform);   /* 0x0103C094 JSR-184 1.1, see swv21brew.c */
void swvTransformable_GetTranslation(ISwerveObject *po,uint32 *xyz);   /* 0x0103C118 JSR-184 1.1, see swv21brew.c */
void swv_InitVtbl_Transformable(void **pVtbl);   /* 0x0103C170 GUESS: name, see swv21brew.c */
int32 swvTransformable_PostRotate(ISwerveObject *po,const uint32 *angleAxis);   /* 0x0103C250 JSR-184 1.1, see swv21brew.c */
int32 swvTransformable_PreRotate(ISwerveObject *po,const uint32 *angleAxis);   /* 0x0103C350 JSR-184 1.1, see swv21brew.c */
int32 swvTransformable_Scale(ISwerveObject *po,const uint32 *xyz);   /* 0x0103C450 JSR-184 1.1, see swv21brew.c */
int32 swvTransformable_SetOrientation(ISwerveObject *po,const uint32 *angleAxis);   /* 0x0103C4E8 JSR-184 1.1, see swv21brew.c */
int32 swvTransformable_SetScale(ISwerveObject *po,const uint32 *xyz);   /* 0x0103C5E8 JSR-184 1.1, see swv21brew.c */
int32 swvTransformable_SetTransform(ISwerveObject *po,ISwerveObject *pTransform);   /* 0x0103C680 JSR-184 1.1, see swv21brew.c */
int32 swvTransformable_SetTranslation(ISwerveObject *po,const uint32 *xyz);   /* 0x0103C6EC JSR-184 1.1, see swv21brew.c */
int32 swvTransformable_Translate(ISwerveObject *po,const uint32 *xyz);   /* 0x0103C784 JSR-184 1.1, see swv21brew.c */
int32 swvTriangleStripArray_InitExplicit(ISwerveObject *po,int32 indexCount,const int32 *indices,int32 stripCount,const int32 *stripLengths);   /* 0x0103C8AC JSR-184 1.1, see swv21brew.c */
int32 swvTriangleStripArray_InitImplicit(ISwerveObject *po,int32 firstIndex,int32 stripCount,const int32 *stripLengths);   /* 0x0103C944 JSR-184 1.1, see swv21brew.c */
int32 swvVertexArray_Init(ISwerveObject *po,int32 vertexCount,int32 componentCount,int32 componentSize);   /* 0x0103CA64 GUESS: name, see swv21brew.c */
int32 swvVertexArray_SetShorts(ISwerveObject *po,int32 firstVertex,int32 numVertices,int32 length,const int16 *values);   /* 0x0103CB10 GUESS: name, see swv21brew.c */
int32 swvVertexArray_SetBytes(ISwerveObject *po,int32 firstVertex,int32 numVertices,int32 length,const int8 *values);   /* 0x0103CBAC GUESS: name, see swv21brew.c */
int32 swvVertexBuffer_GetColors(ISwerveObject *po,ISwerveObject **ppo);   /* 0x0103CCA8 JSR-184 1.1, see swv21brew.c */
void swvVertexBuffer_GetDefaultColor(ISwerveObject *po,uint32 *pArgb);   /* 0x0103CD14 JSR-184 1.1, see swv21brew.c */
int32 swvVertexBuffer_GetNormals(ISwerveObject *po,ISwerveObject **ppo);   /* 0x0103CD2C JSR-184 1.1, see swv21brew.c */
int32 swvVertexBuffer_GetPositions(ISwerveObject *po,int32 length,uint32 *scaleBias,ISwerveObject **ppo);   /* 0x0103CD98 JSR-184 1.1, see swv21brew.c */
int32 swvVertexBuffer_GetTexCoords(ISwerveObject *po,uint32 index,int32 length,uint32 *scaleBias,ISwerveObject **ppo);   /* 0x0103CE14 JSR-184 1.1, see swv21brew.c */
void swvVertexBuffer_GetVertexCount(ISwerveObject *po,int32 *pCount);   /* 0x0103CE98 JSR-184 1.1, see swv21brew.c */
int32 swvVertexBuffer_SetColors(ISwerveObject *po,ISwerveObject *colors);   /* 0x0103CF70 JSR-184 1.1, see swv21brew.c */
void swvVertexBuffer_SetDefaultColor(ISwerveObject *po,uint32 argb);   /* 0x0103CFDC JSR-184 1.1, see swv21brew.c */
int32 swvVertexBuffer_SetNormals(ISwerveObject *po,ISwerveObject *normals);   /* 0x0103CFF0 JSR-184 1.1, see swv21brew.c */
int32 swvVertexBuffer_SetPositions(ISwerveObject *po,ISwerveObject *positions,uint32 scale,int32 length,const uint32 *bias);   /* 0x0103D05C JSR-184 1.1, see swv21brew.c */
int32 swvVertexBuffer_SetTexCoords(ISwerveObject *po,uint32 index,ISwerveObject *texCoords,uint32 scale,int32 length,const uint32 *bias);   /* 0x0103D0F0 JSR-184 1.1, see swv21brew.c */
int32 swvWorld_GetActiveCamera(ISwerveObject *po,ISwerveObject **ppo);   /* 0x0103D1EC JSR-184 1.1, see swv21brew.c */
int32 swvWorld_GetBackground(ISwerveObject *po,ISwerveObject **ppo);   /* 0x0103D258 JSR-184 1.1, see swv21brew.c */
int32 swvWorld_SetActiveCamera(ISwerveObject *po,ISwerveObject *pCamera);   /* 0x0103D314 JSR-184 1.1, see swv21brew.c */
void swvWorld_SetBackground(ISwerveObject *po,ISwerveObject *pBackground);   /* 0x0103D398 JSR-184 1.1, see swv21brew.c */
void *zcalloc(void *opaque,uint32 items,uint32 size);   /* 0x0103D3B8 zlib 1.1.4, see swv21brew.c */
void zcfree(void *opaque,void *ptr);   /* 0x0103D3C0 zlib 1.1.4, see swv21brew.c */
uint32 swv_d2f(float64 x);   /* 0x0103D3D4 */
float64 swv_dadd(float64 a,float64 b);   /* 0x0103D58C */
float64 swv_drsb(float64 a,float64 b);   /* 0x0103D778 */
float64 swv_dsub(float64 a,float64 b);   /* 0x0103D7BC */
float64 swv_drdiv(float64 a,float64 b);   /* 0x0103DB5C */
float64 swv_ddiv(float64 a,float64 b);   /* 0x0103DB7C */
uint64 swv_ddiv_mantissas(uint32 dividendLow,uint32 dividendHigh,uint32 divisorLow,uint32 divisorHigh);   /* 0x0103DE24 GUESS: name, see swv21brew.c */
uint32 swv_dcmp_a(float64 a,float64 b);   /* 0x0103E10C */
int32 swv_dfix(float64 x);   /* 0x0103E18C */
float64 swv_dflt(int32 value);   /* 0x0103E23C */
uint32 swv_dcmp_b(float64 a,float64 b);   /* 0x0103E26C */
uint32 swv_dcmp_c(float64 a,float64 b);   /* 0x0103E2EC */
float64 swv_dmul(float64 a,float64 b);   /* 0x0103E36C */
float64 swv_drem(float64 a,float64 b);   /* 0x0103E620 */
float64 swv_dsqrt(float64 x);   /* 0x0103E908 */


/* ---- Literal-pool words, named automatically from the module bytes ----------------------------
   Each was a Ghidra DAT_<address> label. PC-relative offsets (used as NAME + pc) are named after
   what they point to; other words are named after their value. The comment gives the old label(s),
   the word's address and how the name was derived. Generated, not reviewed one by one: names say
   what a word IS (its value or target), not necessarily what the code uses it for. */
#define INTEGER_0 0x00000000   /* was DAT_0100061c, DAT_01004b50, DAT_01018aec, DAT_01018af4, DAT_01019294, DAT_0101929c, DAT_010192a4, DAT_010192ac, DAT_010192b4, DAT_0102f070, DAT_0103ee5c (word at 0x0100061C); integer 0 */
#define QUARTER_PI_HIGH_WORD 0x3FE921FB   /* was DAT_01000620, DAT_01000804, DAT_0100091c, DAT_01001368 (word at 0x01000620): the high word of pi/4 (0x3FE921FB_54442D18): the largest |x| the sine, cosine and tangent take without a reduction (math_sin, math_cos, math_tan; math_rem_pio2's word at 0x01001368, the same, was DOUBLE_2_POINT_356194019_LOW_WORD); kh_mod.h's QUARTER_PI_HIGH_WORD, the same */
#define INTEGER_1 0x00000001   /* was DAT_01000624, DAT_01000808, DAT_01000878, DAT_01000920 (word at 0x01000624); integer 1 */
#define INTEGER_2056 0x00000808   /* was DAT_010006fc (word at 0x010006FC); integer 2056 */
#define WORD_HEXADECIMAL_FF800000 0xFF800000   /* was DAT_01000700, DAT_01017eb4 (word at 0x01000700); value 0xFF800000 (-8388608) */
#define WORD_HEXADECIMAL_7F800000 0x7F800000   /* was DAT_01000704, DAT_0102ed38, DAT_0102f3e0, DAT_0103ee6c (word at 0x01000704); value 0x7F800000 (2139095040) */
#define THREE_TENTHS_HIGH_WORD 0x3FD33333   /* was DAT_01000f08 (word at 0x01000F08): the high word of 0.3: math_kernel_cos's bound for the plain 1 - (z/2 - (z*r - x*y)); kh_mod.h's THREE_TENTHS_HIGH_WORD, the same */
#define HALF_PI_DOUBLE_HIGH_WORD 0x3FF921FBu   /* was DAT_01001378 (word at 0x01001374): the high word of pi/2: math_rem_pio2 takes the second 33 bits too when |x|'s high word is this; kh_mod.h's HALF_PI_DOUBLE_HIGH_WORD, the same */
#define MEDIUM_ARGUMENT_LIMIT_HIGH_WORD 0x413921FB   /* was DAT_01001394 (word at 0x01001394): the high word of 2^20 * pi/2: the largest |x| math_rem_pio2 reduces with the pieces of pi/2; kh_mod.h's MEDIUM_ARGUMENT_LIMIT_HIGH_WORD, the same */
#define LARGE_ARGUMENT_EXPONENT_LIMIT 0x469   /* was DAT_010013ac (word at 0x010013AC): 1129, a biased exponent (2^106): math_rem_pio2 scales an |x| from here up by an entry of LARGE_ARGUMENT_SCALE_TABLE first; kh_mod.h's LARGE_ARGUMENT_EXPONENT_LIMIT, the same */
#define TAN_KERNEL_REDUCE_HIGH_WORD 0x3FE59428   /* was DAT_010019ac (word at 0x010019AC): the high word of 0.6744: from this |x| up math_kernel_tan works on pi/4 - x (fdlibm's 0x3FE59428) */
#define WORD_HEXADECIMAL_00020026 0x00020026   /* was DAT_01001c2c (word at 0x01001C2C); value 0x00020026 (131110) */
#define DATA_AT_010429C5_OFFSET 0x00040D80   /* was DAT_01001d28 (word at 0x01001D28); PC-relative offset: + 0x1001c45 (the pc) = 0x010429C5 */
#define AEECLSID_SWERVE_VALUE 0x0102BBFC   /* was DAT_010028c4 (word at 0x010028C4); BREW class identifier AEECLSID_SWERVE */
#define ADDRESS_OF_AEEMod_AddRef_OFFSET 0xFFFFFED0   /* was DAT_01002a48 (word at 0x01002A48); PC-relative offset: + 0x10029f8 (the pc) = 0x010028C8 */
#define ADDRESS_OF_AEEMod_Release_OFFSET 0xFFFFFF0C   /* was DAT_01002a4c (word at 0x01002A4C); PC-relative offset: + 0x1002a04 (the pc) = 0x01002910 */
#define ADDRESS_OF_AEEMod_CreateInstance_OFFSET 0xFFFFFECC   /* was DAT_01002a50 (word at 0x01002A50); PC-relative offset: + 0x1002a10 (the pc) = 0x010028DC */
#define DATA_AT_0100290C_OFFSET 0xFFFFFEF0   /* was DAT_01002a54 (word at 0x01002A54); PC-relative offset: + 0x1002a1c (the pc) = 0x0100290C */
#define INTEGER_MINUS_1301 0xFFFFFAEB   /* was DAT_01002af4, DAT_01002c6c, DAT_01002df8, DAT_0100339c, DAT_01003508, DAT_0100601c, DAT_01007e2c, DAT_01007f3c, DAT_01008008, DAT_010082c4, DAT_01008358, DAT_01008440, DAT_01008538, DAT_010085e4, DAT_0100873c, DAT_01010144, DAT_01010380, DAT_010103d0, DAT_010108d0, DAT_0101195c, DAT_01011a80, DAT_01016ec4, DAT_0101a150, DAT_0101a37c, DAT_0101ef40, DAT_0101ffb8, DAT_010201d8, DAT_0102028c, DAT_0102047c, DAT_01020994, DAT_010209f4, DAT_01020c18, DAT_01020de8, DAT_01021b68, DAT_01021c78, DAT_01022134, DAT_010223ec, DAT_01023240, DAT_01023674, DAT_010239a0, DAT_01023bc4, DAT_01023c5c, DAT_01023ce0, DAT_01023e3c, DAT_01023f2c, DAT_01023fb0, DAT_010241f0, DAT_01025b2c, DAT_01025bc0, DAT_0102d15c, DAT_0102d3a8, DAT_0102de60, DAT_0102df74, DAT_0102e314, DAT_0102e444, DAT_0102e704, DAT_0102e790, DAT_0102ebf4, DAT_0102ece4, DAT_0102f9cc, DAT_010300a0, DAT_01030d0c, DAT_01030db8, DAT_01030e90, DAT_01030f44, DAT_01031028, DAT_01032c0c, DAT_01032c80, DAT_01032d18, DAT_01032d8c, DAT_010330f4, DAT_010331e8, DAT_01033290, DAT_01033334, DAT_01033aa8, DAT_01033c4c, DAT_01034c38, DAT_01034cd4, DAT_010350f8, DAT_01038144, DAT_010381ec, DAT_0103827c, DAT_0103941c, DAT_010394a8, DAT_01039590, DAT_0103b4ec, DAT_0103b578, DAT_0103b688, DAT_0103baa4, DAT_0103bba4, DAT_0103c34c, DAT_0103c44c, DAT_0103c5e4, DAT_0103cb0c, DAT_0103cba4, DAT_0103cc40 (word at 0x01002AF4); integer -1301 */
#define DATA_AT_010025AC_OFFSET 0xFFFFFAE4   /* was DAT_01002af8 (word at 0x01002AF8); PC-relative offset: + 0x1002ac8 (the pc) = 0x010025AC */
#define DATA_AT_01001EE8_OFFSET 0xFFFFF408   /* was DAT_01002afc (word at 0x01002AFC); PC-relative offset: + 0x1002ae0 (the pc) = 0x01001EE8 */
#define INTEGER_MINUS_1302 0xFFFFFAEA   /* was DAT_01002df4, DAT_01003398, DAT_010082c8, DAT_01008740, DAT_0102323c, DAT_0102d3a4, DAT_0102e230, DAT_0102f894, DAT_0102fc08, DAT_0102fcf4, DAT_0102fd78, DAT_010304bc, DAT_01030d10, DAT_01030e94, DAT_0103102c, DAT_01032d1c, DAT_010340c4, DAT_01034188, DAT_01034380, DAT_010346ac, DAT_0103482c, DAT_010348ac, DAT_01034a68, DAT_01034da4, DAT_010352f0, DAT_01038484, DAT_01038b48, DAT_01038c28, DAT_01038f34, DAT_01039068, DAT_01039420, DAT_0103a768, DAT_0103b468, DAT_0103b5fc, DAT_0103b764, DAT_0103b8c8, DAT_0103b9a4, DAT_0103bd60, DAT_0103bde4, DAT_0103be98, DAT_0103bf14, DAT_0103bfa8, DAT_0103c114, DAT_0103c940, DAT_0103c9c0, DAT_0103cba8, DAT_0103cc44, DAT_0103d394 (word at 0x01002DF4); integer -1302 */
#define INTEGER_MINUS_1101 0xFFFFFBB3   /* was DAT_010033a0, DAT_0100853c, DAT_010085e0, DAT_0100f1c4, DAT_0100f1f8, DAT_0100f61c, DAT_0100f764, DAT_010108cc, DAT_0101668c, DAT_0101963c, DAT_01019ba0, DAT_0101a82c, DAT_0101cd5c, DAT_0101f63c, DAT_0101fe58, DAT_0101ff8c, DAT_01020238, DAT_01021c74, DAT_01021d0c, DAT_010236c0, DAT_01023b38, DAT_0102d674, DAT_0102d7f4, DAT_010342ec, DAT_01038514, DAT_0103858c (word at 0x010033A0); integer -1101 */
#define ADDRESS_OF_swvVec3_Construct_OFFSET 0x00024500   /* was DAT_0100379c (word at 0x0100379C); PC-relative offset: + 0x1003784 (the pc) = 0x01027C84 */
#define ADDRESS_OF_swvVertexStageEntry_Construct_OFFSET 0x00024534   /* was DAT_010037e0 (word at 0x010037E0); PC-relative offset: + 0x10037c8 (the pc) = 0x01027CFC */
#define ADDRESS_OF_swvClipVertex_Construct_OFFSET 0x00024674   /* was DAT_01003834 (word at 0x01003834); PC-relative offset: + 0x100381c (the pc) = 0x01027E90 */
#define ADDRESS_OF_swvVertexStageVector_Construct_OFFSET 0x000251B4   /* was DAT_010038a0 (word at 0x010038A0); PC-relative offset: + 0x1003888 (the pc) = 0x01028A3C */
#define ADDRESS_OF_swvRendererLight_Construct_OFFSET 0x0002581C   /* was DAT_0100390c (word at 0x0100390C); PC-relative offset: + 0x10038f4 (the pc) = 0x01029110 */
#define AEECLSID_FILEMGR_VALUE 0x01001003   /* was DAT_01004624, DAT_01039aa4, DAT_01039c1c (word at 0x01004624); BREW class identifier AEECLSID_FILEMGR */
#define WORD_HEXADECIMAL_0001000B 0x0001000B   /* was DAT_01004628, DAT_0103986c (word at 0x01004628); value 0x0001000B (65547) */
#define DATA_AT_0103FAAC_OFFSET 0x0003B660   /* was DAT_01004630 (word at 0x01004630); PC-relative offset: + 0x100444c (the pc) = 0x0103FAAC */
#define INTEGER_MINUS_18052 0xFFFFB97C   /* was DAT_01004798 (word at 0x01004798); integer -18052 */
#define WORD_HEXADECIMAL_3C6EF35F 0x3C6EF35F   /* was DAT_010047a0, DAT_010181dc, DAT_0101dbf4 (word at 0x010047A0); value 0x3C6EF35F (1013904223); the quick LCG increment, Numerical Recipes in C, 2nd ed., ch. 7.1 */
#define WORD_HEXADECIMAL_0019660D 0x0019660D   /* was DAT_010047a4, DAT_010181d8, DAT_0101dbf0 (word at 0x010047A4); value 0x0019660D (1664525); the quick LCG multiplier, Numerical Recipes in C, 2nd ed., ch. 7.1 */
#define INTEGER_257 0x00000101   /* was DAT_010047ac, DAT_01032a08 (word at 0x010047AC); integer 257 */
#define DATA_AT_01040138_OFFSET 0x0003B864   /* was DAT_010048e0 (word at 0x010048E0); PC-relative offset: + 0x10048d4 (the pc) = 0x01040138 */
#define INTEGER_MINUS_1000 0xFFFFFC18   /* was DAT_01004a64, DAT_0100f94c, DAT_0101031c, DAT_010167fc, DAT_010204e8 (word at 0x01004A64); integer -1000 */
#define WORD_HEXADECIMAL_00010000 0x00010000   /* was DAT_01004b4c (word at 0x01004B4C); value 0x00010000 (65536) */
#define WORD_HEXADECIMAL_47800000 0x47800000   /* was DAT_01005eac, DAT_0100a620, DAT_0100f348, DAT_0101302c, DAT_0101328c, DAT_01016d84, DAT_0101b808, DAT_0101bd3c, DAT_0101cd74, DAT_0101d174, DAT_0101d550, DAT_0101e774, DAT_01020b30, DAT_01023588, DAT_01028a38, DAT_010294d8, DAT_010146c4, DAT_01024698, DAT_010183a8 (word at 0x01005EAC); value 0x47800000 (1199570944) */
#define WORD_HEXADECIMAL_46FFFE00 0x46FFFE00   /* was DAT_01005eb0, DAT_01010cc4, DAT_01013038, DAT_010183ac (word at 0x01005EB0); value 0x46FFFE00 (1191181824) */
#define DATA_AT_01002628_OFFSET 0xFFFFC05C   /* was DAT_0100664c (word at 0x0100664C); PC-relative offset: + 0x10065cc (the pc) = 0x01002628 */
#define FOUR_CHARACTER_TAG_ZLIB 0x5A4C4942   /* was DAT_01008394, DAT_0103966c, DAT_010396c8, DAT_01039760 (word at 0x01008394); the four characters 'ZLIB' (read as a big-endian word) */
#define DATA_AT_0100203C_OFFSET 0xFFFF8718   /* was DAT_0100993c (word at 0x0100993C); PC-relative offset: + 0x1009924 (the pc) = 0x0100203C */
#define DATA_AT_01002268_OFFSET 0xFFFF8938   /* was DAT_01009940 (word at 0x01009940); PC-relative offset: + 0x1009930 (the pc) = 0x01002268 */
#define DATA_AT_0100203C_OFFSET_2 0xFFFF8614   /* was DAT_01009ac0 (word at 0x01009AC0); PC-relative offset: + 0x1009a28 (the pc) = 0x0100203C */
#define DATA_AT_01001E5C_OFFSET 0xFFFF842C   /* was DAT_01009ac4 (word at 0x01009AC4); PC-relative offset: + 0x1009a30 (the pc) = 0x01001E5C */
#define DATA_AT_01002248_OFFSET 0xFFFF8808   /* was DAT_01009ac8 (word at 0x01009AC8); PC-relative offset: + 0x1009a40 (the pc) = 0x01002248 */
#define DATA_AT_01002324_OFFSET_2 0xFFFF88D0   /* was DAT_01009acc (word at 0x01009ACC); PC-relative offset: + 0x1009a54 (the pc) = 0x01002324 */
#define INTEGER_2788 0x00000AE4   /* was DAT_01009b7c (word at 0x01009B7C); integer 2788 */
#define INTEGER_MINUS_1300 0xFFFFFAEC   /* was DAT_0100a46c, DAT_0100eeec, DAT_0100fdb4, DAT_010106cc, DAT_01010cc0, DAT_010118f0, DAT_01016684, DAT_01016d80, DAT_0101711c, DAT_01017afc, DAT_0101a378, DAT_0101a510, DAT_0101bd44, DAT_0101cd60, DAT_0101d170, DAT_0101d218, DAT_0101d378, DAT_0101fe50, DAT_0101ff84, DAT_01023e40, DAT_010268b0 (word at 0x0100A46C); integer -1300 */
#define INTEGER_65535 0x0000FFFF   /* was DAT_0100b188, DAT_0100c798, DAT_0100cef0, DAT_0100dfe8, DAT_01017af8, DAT_0101f3e0, DAT_01021a6c (word at 0x0100B188); integer 65535 */
#define DATA_AT_01042834_OFFSET 0x00036CA8   /* was DAT_0100c790 (word at 0x0100C790); PC-relative offset: + 0x100bb8c (the pc) = 0x01042834 */
#define DATA_AT_0104284C_OFFSET 0x00036CAC   /* was DAT_0100c794 (word at 0x0100C794); PC-relative offset: + 0x100bba0 (the pc) = 0x0104284C */
#define INTEGER_8191 0x00001FFF   /* was DAT_0100c79c (word at 0x0100C79C); integer 8191 */
#define ADDRESS_OF_swv_SpanFillTexturedGeneric_OFFSET 0xFFFFE93C   /* was DAT_0100dfc4 (word at 0x0100DFC4); PC-relative offset: + 0x100d22c (the pc) = 0x0100BB68 */
#define ADDRESS_OF_swv_SpanFillTextured_OFFSET 0x00000D40   /* was DAT_0100dfc8 (word at 0x0100DFC8); PC-relative offset: + 0x100d2ac (the pc) = 0x0100DFEC */
#define ADDRESS_OF_swv_SpanFillTexturedModulated_OFFSET 0xFFFFD938   /* was DAT_0100dfcc (word at 0x0100DFCC); PC-relative offset: + 0x100d2d4 (the pc) = 0x0100AC0C */
#define ADDRESS_OF_swv_SpanFillTexturedBlended_OFFSET 0xFFFFF630   /* was DAT_0100dfd0 (word at 0x0100DFD0); PC-relative offset: + 0x100d2fc (the pc) = 0x0100C92C */
#define ADDRESS_OF_swv_SpanFillGeneric_OFFSET 0xFFFFD5A4   /* was DAT_0100dfd4 (word at 0x0100DFD4); PC-relative offset: + 0x100d310 (the pc) = 0x0100A8B4 */
#define ADDRESS_OF_swv_SpanFillFlatDithered_OFFSET 0xFFFFD4C4   /* was DAT_0100dfd8 (word at 0x0100DFD8); PC-relative offset: + 0x100d35c (the pc) = 0x0100A820 */
#define ADDRESS_OF_swv_SpanFillGouraud_OFFSET 0xFFFFDE28   /* was DAT_0100dfdc (word at 0x0100DFDC); PC-relative offset: + 0x100d364 (the pc) = 0x0100B18C */
#define ADDRESS_OF_swv_SpanFillGouraudAlpha_OFFSET 0xFFFFF420   /* was DAT_0100dfe0 (word at 0x0100DFE0); PC-relative offset: + 0x100d380 (the pc) = 0x0100C7A0 */
#define INTEGER_4095 0x00000FFF   /* was DAT_0100dfe4 (word at 0x0100DFE4); integer 4095 */
#define WORD_HEXADECIMAL_377BA882 0x377BA882   /* was DAT_0100e5ac, DAT_0100f34c, DAT_0100f948, DAT_010100ec, DAT_01010318, DAT_010126cc, DAT_01012904, DAT_01013740, DAT_01015ce4, DAT_01016ec0, DAT_0101cd6c, DAT_0101d860, DAT_0101da44, DAT_0101da8c, DAT_0101dbc8, DAT_0101fcc8, DAT_01025d2c, DAT_01025e1c, DAT_010260f8, DAT_01028340, DAT_010296e4, DAT_010297d0, DAT_0102cbdc, DAT_010146c0 (word at 0x0100E5AC); value 0x377BA882 (930850946) */
#define DATA_AT_01001DF4_OFFSET 0xFFFF37F4   /* was DAT_0100e634 (word at 0x0100E634); PC-relative offset: + 0x100e600 (the pc) = 0x01001DF4 */
#define WORD_HEXADECIMAL_00333333 0x00333333   /* was DAT_0100e638 (word at 0x0100E638); value 0x00333333 (3355443) */
#define DATA_AT_01001E64_OFFSET 0xFFFF37FC   /* was DAT_0100e6ac (word at 0x0100E6AC); PC-relative offset: + 0x100e668 (the pc) = 0x01001E64 */
#define DATA_AT_01001E6C_OFFSET 0xFFFF37F8   /* was DAT_0100e6b0 (word at 0x0100E6B0); PC-relative offset: + 0x100e674 (the pc) = 0x01001E6C */
#define DATA_AT_01001FC0_OFFSET_7 0xFFFF3934   /* was DAT_0100e6b4 (word at 0x0100E6B4); PC-relative offset: + 0x100e68c (the pc) = 0x01001FC0 */
#define DATA_AT_01001FD4_OFFSET_2 0xFFFF3884   /* was DAT_0100e794 (word at 0x0100E794); PC-relative offset: + 0x100e750 (the pc) = 0x01001FD4 */
#define DATA_AT_0100212C_OFFSET_2 0xFFFF38F0   /* was DAT_0100e8e8 (word at 0x0100E8E8); PC-relative offset: + 0x100e83c (the pc) = 0x0100212C */
#define DATA_AT_01002614_OFFSET 0xFFFF3DB0   /* was DAT_0100e8ec (word at 0x0100E8EC); PC-relative offset: + 0x100e864 (the pc) = 0x01002614 */
#define DATA_AT_01002600_OFFSET 0xFFFF3D84   /* was DAT_0100e8f0 (word at 0x0100E8F0); PC-relative offset: + 0x100e87c (the pc) = 0x01002600 */
#define DATA_AT_0100263C_OFFSET 0xFFFF3DA8   /* was DAT_0100e8f4 (word at 0x0100E8F4); PC-relative offset: + 0x100e894 (the pc) = 0x0100263C */
#define DATA_AT_01001FC0_OFFSET 0xFFFF3714   /* was DAT_0100e8f8 (word at 0x0100E8F8); PC-relative offset: + 0x100e8ac (the pc) = 0x01001FC0 */
#define DATA_AT_010024DC_OFFSET 0xFFFF3BFC   /* was DAT_0100e8fc (word at 0x0100E8FC); PC-relative offset: + 0x100e8e0 (the pc) = 0x010024DC */
#define DATA_AT_0100203C_OFFSET_3 0xFFFF3664   /* was DAT_0100ea70 (word at 0x0100EA70); PC-relative offset: + 0x100e9d8 (the pc) = 0x0100203C */
#define DATA_AT_01001E5C_OFFSET_2 0xFFFF347C   /* was DAT_0100ea74 (word at 0x0100EA74); PC-relative offset: + 0x100e9e0 (the pc) = 0x01001E5C */
#define DATA_AT_01002248_OFFSET_2 0xFFFF3858   /* was DAT_0100ea78 (word at 0x0100EA78); PC-relative offset: + 0x100e9f0 (the pc) = 0x01002248 */
#define DATA_AT_01002324_OFFSET_3 0xFFFF3920   /* was DAT_0100ea7c (word at 0x0100EA7C); PC-relative offset: + 0x100ea04 (the pc) = 0x01002324 */
#define DATA_AT_01002790_OFFSET_2 0xFFFF3BE8   /* was DAT_0100ebf4 (word at 0x0100EBF4); PC-relative offset: + 0x100eba8 (the pc) = 0x01002790 */
#define DATA_AT_01002850_OFFSET_2 0xFFFF3BE4   /* was DAT_0100ec9c (word at 0x0100EC9C); PC-relative offset: + 0x100ec6c (the pc) = 0x01002850 */
#define COLOUR_SCALE_MIN 0xFFFC0000   /* was DAT_0100f02c (word at 0x0100F02C); value 0xFFFC0000 (-262144): swv_ColourScale's lower clamp, -1024.0 in 8.8 */
#define DATA_AT_0100203C_OFFSET_4 0xFFFF27F8   /* was DAT_0100f8dc (word at 0x0100F8DC); PC-relative offset: + 0x100f844 (the pc) = 0x0100203C */
#define DATA_AT_010023E0_OFFSET 0xFFFF2B90   /* was DAT_0100f8e0 (word at 0x0100F8E0); PC-relative offset: + 0x100f850 (the pc) = 0x010023E0 */
#define DATA_AT_01002664_OFFSET 0xFFFF2DFC   /* was DAT_0100f8e4 (word at 0x0100F8E4); PC-relative offset: + 0x100f868 (the pc) = 0x01002664 */
#define INTEGER_MINUS_65535 0xFFFF0001   /* was DAT_0100fabc (word at 0x0100FABC); integer -65535 */
#define DATA_AT_0104013C_OFFSET 0x0002F374   /* was DAT_01010ddc (word at 0x01010DDC); PC-relative offset: + 0x1010dc8 (the pc) = 0x0104013C */
#define WORD_HEXADECIMAL_7F7FFFFF 0x7F7FFFFF   /* was DAT_01010e80, DAT_010118f8, DAT_01016ec8, DAT_0102f3bc (word at 0x01010E80); value 0x7F7FFFFF (2139095039) */
#define FLOAT_MINUS_1 0xBF800000   /* was DAT_010118f4, DAT_01014b38, DAT_0101845c, DAT_01019eb8 (word at 0x010118F4); the float -1.0 */
#define FLOAT_3 0x40400000   /* was DAT_010118fc, DAT_0102469c, DAT_0102f460 (word at 0x010118FC); the float 3.0 */
#define DATA_AT_01042B10_OFFSET 0x00030DFC   /* was DAT_01011d50 (word at 0x01011D50); PC-relative offset: + 0x1011d14 (the pc) = 0x01042B10 */
#define DATA_AT_01042B08_OFFSET 0x00030D9C   /* was DAT_01011dd8 (word at 0x01011DD8); PC-relative offset: + 0x1011d6c (the pc) = 0x01042B08 */
#define DATA_AT_01042B10_OFFSET_2 0x00030D74   /* was DAT_01011ddc (word at 0x01011DDC); PC-relative offset: + 0x1011d9c (the pc) = 0x01042B10 */
#define DATA_AT_01042B10_OFFSET_3 0x00030C6C   /* was DAT_01011ee0 (word at 0x01011EE0); PC-relative offset: + 0x1011ea4 (the pc) = 0x01042B10 */
#define WORD_HEXADECIMAL_000300C6 0x000300C6   /* was DAT_01012320 (word at 0x01012320); value 0x000300C6 (196806) */
#define WORD_HEXADECIMAL_0010A000 0x0010A000   /* was DAT_0101240c (word at 0x0101240C); value 0x0010A000 (1089536) */
#define INTEGER_4392 0x00001128   /* was DAT_01012440 (word at 0x01012440); integer 4392 */
#define WORD_HEXADECIMAL_00204002 0x00204002   /* was DAT_01012474 (word at 0x01012474); value 0x00204002 (2113538) */
#define WORD_HEXADECIMAL_000C0408 0x000C0408   /* was DAT_010124a8 (word at 0x010124A8); value 0x000C0408 (787464) */
#define DATA_AT_0100203C_OFFSET_5 0xFFFEF948   /* was DAT_01012744 (word at 0x01012744); PC-relative offset: + 0x10126f4 (the pc) = 0x0100203C */
#define DATA_AT_01001E58_OFFSET 0xFFFEF758   /* was DAT_01012748 (word at 0x01012748); PC-relative offset: + 0x1012700 (the pc) = 0x01001E58 */
#define DATA_AT_010025FC_OFFSET 0xFFFEFEF4   /* was DAT_0101274c (word at 0x0101274C); PC-relative offset: + 0x1012708 (the pc) = 0x010025FC */
#define DATA_AT_01001EAC_OFFSET 0xFFFEF798   /* was DAT_01012750 (word at 0x01012750); PC-relative offset: + 0x1012714 (the pc) = 0x01001EAC */
#define DATA_AT_010025E8_OFFSET 0xFFFEFEB8   /* was DAT_01012754 (word at 0x01012754); PC-relative offset: + 0x1012730 (the pc) = 0x010025E8 */
#define ADDRESS_OF_FUNCTION_0101411c_OFFSET 0x000015E8   /* was DAT_01013020 (word at 0x01013020); PC-relative offset: + 0x1012b34 (the pc) = 0x0101411C */
#define WORD_HEXADECIMAL_42FE0000 0x42FE0000   /* was DAT_01013024 (word at 0x01013024); value 0x42FE0000, the float 127.0 */
#define ADDRESS_OF_FUNCTION_0101420c_OFFSET 0x000014FC   /* was DAT_01013030 (word at 0x01013030); PC-relative offset: + 0x1012d10 (the pc) = 0x0101420C */
#define ADDRESS_OF_FUNCTION_01013e88_OFFSET 0x00000F9C   /* was DAT_01013034 (word at 0x01013034); PC-relative offset: + 0x1012eec (the pc) = 0x01013E88 */
#define DATA_AT_010024D8_OFFSET 0xFFFEF468   /* was DAT_010130a0 (word at 0x010130A0); PC-relative offset: + 0x1013070 (the pc) = 0x010024D8 */
#define DATA_AT_01001EAC_OFFSET_2 0xFFFEEE34   /* was DAT_010130a4 (word at 0x010130A4); PC-relative offset: + 0x1013078 (the pc) = 0x01001EAC */
#define WORD_HEXADECIMAL_FFFEF544 0xFFFEF544   /* was DAT_010130a8 (word at 0x010130A8); value 0xFFFEF544 (-68284) */
#define WORD_HEXADECIMAL_FFFF0000 0xFFFF0000   /* was DAT_01013e84 (word at 0x01013E84); value 0xFFFF0000 (-65536) */
#define INTEGER_MINUS_1103 0xFFFFFBB1   /* was DAT_010152d4, DAT_01015344 (word at 0x010152D4); integer -1103 */
#define STRING_READ_ERROR_OFFSET 0x0002A07C   /* was DAT_01015a3c (word at 0x01015A3C); PC-relative offset: + 0x1015a1c (the pc) = 0x0103FA98 */
#define ADDRESS_OF_swvVec3_Construct_OFFSET_2 0x00011CB0   /* was DAT_01016688 (word at 0x01016688); PC-relative offset: + 0x1015fd4 (the pc) = 0x01027C84 */
#define ADDRESS_OF_swvVec3_Construct_OFFSET_3 0x000119D8   /* was DAT_01016690 (word at 0x01016690); PC-relative offset: + 0x10162ac (the pc) = 0x01027C84 */
#define ADDRESS_OF_swvVec3_Destroy_OFFSET 0x000137B0   /* was DAT_01016694 (word at 0x01016694); PC-relative offset: + 0x1016444 (the pc) = 0x01029BF4 */
#define ADDRESS_OF_swvVec3_Construct_OFFSET_4 0x000117F8   /* was DAT_01016698 (word at 0x01016698); PC-relative offset: + 0x101648c (the pc) = 0x01027C84 */
#define ADDRESS_OF_swvVec3_Destroy_OFFSET_2 0x0001365C   /* was DAT_0101669c (word at 0x0101669C); PC-relative offset: + 0x1016598 (the pc) = 0x01029BF4 */
#define ADDRESS_OF_swvVec3_Destroy_OFFSET_3 0x000135C8   /* was DAT_010166a0 (word at 0x010166A0); PC-relative offset: + 0x101662c (the pc) = 0x01029BF4 */
#define FLOAT_255 0x437F0000   /* was DAT_01016d88, DAT_0101cd58, DAT_0101b80c, DAT_0101f994, DAT_010224f8, DAT_01022690, DAT_01022bb4 (word at 0x01016D88); the float 255.0 */
#define DATA_AT_01040134_OFFSET 0x000285AC   /* was DAT_01017bc0 (word at 0x01017BC0); PC-relative offset: + 0x1017b88 (the pc) = 0x01040134 */
#define DATA_AT_01040138_OFFSET_2 0x000284A8   /* was DAT_01017cc8 (word at 0x01017CC8); PC-relative offset: + 0x1017c90 (the pc) = 0x01040138 */
#define DATA_AT_01040138_OFFSET_3 0x000283C8   /* was DAT_01017dc0 (word at 0x01017DC0); PC-relative offset: + 0x1017d70 (the pc) = 0x01040138 */
#define DATA_AT_0100203C_OFFSET_6 0xFFFE9B74   /* was DAT_01018adc (word at 0x01018ADC); PC-relative offset: + 0x10184c8 (the pc) = 0x0100203C */
#define DATA_AT_01001EAC_OFFSET_3 0xFFFE99D8   /* was DAT_01018ae0 (word at 0x01018AE0); PC-relative offset: + 0x10184d4 (the pc) = 0x01001EAC */
#define DATA_AT_01001EFC_OFFSET_4 0xFFFE9A14   /* was DAT_01018ae4 (word at 0x01018AE4); PC-relative offset: + 0x10184e8 (the pc) = 0x01001EFC */
#define INTEGER_21845 0x00005555   /* was DAT_01018ae8 (word at 0x01018AE8); integer 21845 */
#define WORD_HEXADECIMAL_7D710000 0x7D710000   /* was DAT_01018af0 (word at 0x01018AF0); value 0x7D710000 (2104557568) */
#define INTEGER_20416 0x00004FC0   /* was DAT_0101928c (word at 0x0101928C); integer 20416 */
#define INTEGER_3449 0x00000D79   /* was DAT_01019290 (word at 0x01019290); integer 3449 */
#define INTEGER_5958 0x00001746   /* was DAT_01019298 (word at 0x01019298); integer 5958 */
#define WORD_HEXADECIMAL_0002D3F8 0x0002D3F8   /* was DAT_010192a0 (word at 0x010192A0); value 0x0002D3F8 (185336) */
#define INTEGER_46341 0x0000B505   /* was DAT_010192a8 (word at 0x010192A8); integer 46341 */
#define INTEGER_10430 0x000028BE   /* was DAT_010192b0 (word at 0x010192B0); integer 10430 */
#define INTEGER_MINUS_1200 0xFFFFFB50   /* was DAT_010196c8, DAT_01019c0c, DAT_01026d80 (word at 0x010196C8); integer -1200 */
#define INTEGER_MINUS_1202 0xFFFFFB4E   /* was DAT_01019700, DAT_01019818, DAT_01019884, DAT_010198c4, DAT_0101991c, DAT_01019a94, DAT_0101de28, DAT_0101df60, DAT_0101e280, DAT_0101e3f0, DAT_0101e52c, DAT_0101e770, DAT_0101ea90, DAT_0101eaf8, DAT_0101f020, DAT_0101f3d4, DAT_0101f638, DAT_0101f8a8, DAT_0101f990, DAT_0101fb20, DAT_0101fcc0, DAT_0101fdc0 (word at 0x01019700); integer -1202 */
#define WORD_HEXADECIMAL_3C8EFA35 0x3C8EFA35   /* was DAT_01013028, DAT_01019eb4, DAT_0101ef3c, DAT_0103baa0, DAT_0103c348, DAT_0103c448, DAT_0103c5e0 (word at 0x01019EB4); value 0x3C8EFA35 (1016003125) */
#define WORD_HEXADECIMAL_4D7FF000 0x4D7FF000   /* was DAT_0101bd40, DAT_0101d178 (word at 0x0101BD40); value 0x4D7FF000 (1300230144) */
#define FLOAT_100 0x42C80000   /* was DAT_0101cd64 (word at 0x0101CD64); the float 100.0 (swvRenderer_DrawSubmesh) */
#define FLOAT_MINUS_100 0xC2C80000   /* was DAT_0101cd68 (word at 0x0101CD68); the float -100.0 (swvRenderer_DrawSubmesh) */
static const int32 TRIANGLE_NEXT_VERTEX_TABLE[3] = { 1, 2, 0 };   /* 0x01042828: swvRenderer_DrawSubmesh's next corner of a triangle (its edges); was WORD_HEXADECIMAL_000262B0, the PC-relative offset at 0x0101CD70 (+ 0x101c578) */
#define FLOAT_4095 0x457FF000   /* was DAT_0101d54c (word at 0x0101D54C); the float 4095.0 */
#define DATA_AT_01002628_OFFSET_2 0xFFFE4634   /* was DAT_0101e0ac (word at 0x0101E0AC); PC-relative offset: + 0x101dff4 (the pc) = 0x01002628 */
#define FLOAT_90 0x42B40000   /* was DAT_0101fb24, DAT_010228fc, DAT_0103328c (word at 0x0101FB24); the float 90.0 */
#define HIGH_WORD_OF_DOUBLE_5_POINT_629499534_TIMES_TEN_TO_THE_15 0x43340000   /* was DAT_0101fcc4 (word at 0x0101FCC4); high word of the double 5629499534213120.0, in a function that tests high words */
#define DATA_AT_0100203C_OFFSET_7 0xFFFE2000   /* was DAT_010200f8 (word at 0x010200F8); PC-relative offset: + 0x102003c (the pc) = 0x0100203C */
#define DATA_AT_01002890_OFFSET 0xFFFE2848   /* was DAT_010200fc (word at 0x010200FC); PC-relative offset: + 0x1020048 (the pc) = 0x01002890 */
#define DATA_AT_010023CC_OFFSET 0xFFFE236C   /* was DAT_01020100 (word at 0x01020100); PC-relative offset: + 0x1020060 (the pc) = 0x010023CC */
#define ADDRESS_OF_swv_SpanFillFlatDithered_OFFSET_2 0xFFFE9624   /* was DAT_01021a70 (word at 0x01021A70); PC-relative offset: + 0x10211fc (the pc) = 0x0100A820 */
#define ADDRESS_OF_swv_SpanFillTextured_OFFSET_2 0xFFFECDE0   /* was DAT_01021a74 (word at 0x01021A74); PC-relative offset: + 0x102120c (the pc) = 0x0100DFEC */
#define WORD_HEXADECIMAL_46FFFF00 0x46FFFF00   /* was DAT_01022138 (word at 0x01022138); value 0x46FFFF00 (1191182080) */
#define FLOAT_127_POINT_5 0x42FF0000   /* was DAT_0102213c (word at 0x0102213C); the float 127.5 */
#define WORD_HEXADECIMAL_4E800000 0x4E800000   /* was DAT_010230ec (word at 0x010230EC); value 0x4E800000 (1317011456) */
#define DATA_AT_01002628_OFFSET_3 0xFFFDEBE0   /* was DAT_01023aec (word at 0x01023AEC); PC-relative offset: + 0x1023a48 (the pc) = 0x01002628 */
#define INTEGER_1023 0x000003FF   /* was DAT_01023c58 (word at 0x01023C58); integer 1023 */
#define WORD_HEXADECIMAL_3F7FF972 0x3F7FF972   /* was DAT_01024690 (word at 0x01024690); the float 0.9999 (swv_QuaternionSlerp's largest cosine for the sine weights) */
#define WORD_HEXADECIMAL_3F80007E 0x3F80007E   /* was DAT_010260fc (word at 0x010260FC); the float 1.0000151 (1.0 + 126 ulp), swv_RayTriangleIntersect's bound on u + v */
#define STRING_UNKNOWN_COMPRESSION_METHOD_OFFSET 0x000191F8   /* was DAT_01027268 (word at 0x01027268); PC-relative offset: + 0x1026e5c (the pc) = 0x01040054 */
#define STRING_INVALID_WINDOW_SIZE_OFFSET 0x000191F8   /* was DAT_0102726c (word at 0x0102726C); PC-relative offset: + 0x1026e78 (the pc) = 0x01040070 */
#define STRING_INCORRECT_HEADER_CHECK_OFFSET 0x000191AC   /* was DAT_01027270 (word at 0x01027270); PC-relative offset: + 0x1026ed8 (the pc) = 0x01040084 */
#define STRING_NEED_DICTIONARY_OFFSET 0x00019044   /* was DAT_01027274 (word at 0x01027274); PC-relative offset: + 0x1027058 (the pc) = 0x0104009C */
#define STRING_INCORRECT_DATA_CHECK_OFFSET 0x00018E70   /* was DAT_01027278 (word at 0x01027278); PC-relative offset: + 0x102723c (the pc) = 0x010400AC */
#define FLOAT_1024 0x44800000   /* was DAT_010275f4 (word at 0x010275F4); the float 1024.0 */
#define FLOAT_256 0x43800000   /* was DAT_010275f8 (word at 0x010275F8); the float 256.0 */
#define DATA_AT_01001DAC_OFFSET 0xFFFDA228   /* was DAT_01027be4 (word at 0x01027BE4); PC-relative offset: + 0x1027b84 (the pc) = 0x01001DAC */
#define DATA_AT_01001DB4_OFFSET 0xFFFDA224   /* was DAT_01027be8 (word at 0x01027BE8); PC-relative offset: + 0x1027b90 (the pc) = 0x01001DB4 */
#define DATA_AT_01001EAC_OFFSET_4 0xFFFDA314   /* was DAT_01027bec (word at 0x01027BEC); PC-relative offset: + 0x1027b98 (the pc) = 0x01001EAC */
#define DATA_AT_01001FAC_OFFSET_12 0xFFFDA3F8   /* was DAT_01027bf0 (word at 0x01027BF0); PC-relative offset: + 0x1027bb4 (the pc) = 0x01001FAC */
#define DATA_AT_01001DF0_OFFSET 0xFFFDA1F0   /* was DAT_01027c28 (word at 0x01027C28); PC-relative offset: + 0x1027c00 (the pc) = 0x01001DF0 */
#define DATA_AT_01001EAC_OFFSET_5 0xFFFDA2A0   /* was DAT_01027c2c (word at 0x01027C2C); PC-relative offset: + 0x1027c0c (the pc) = 0x01001EAC */
#define DATA_AT_01002348_OFFSET 0xFFFDA724   /* was DAT_01027c30 (word at 0x01027C30); PC-relative offset: + 0x1027c24 (the pc) = 0x01002348 */
#define DATA_AT_0100203C_OFFSET_8 0xFFFDA3FC   /* was DAT_01027c78 (word at 0x01027C78); PC-relative offset: + 0x1027c40 (the pc) = 0x0100203C */
#define DATA_AT_01001E5C_OFFSET_3 0xFFFDA214   /* was DAT_01027c7c (word at 0x01027C7C); PC-relative offset: + 0x1027c48 (the pc) = 0x01001E5C */
#define WORD_HEXADECIMAL_FFFDA1D4 0xFFFDA1D4   /* was DAT_01027c80 (word at 0x01027C80); value 0xFFFDA1D4 (-155180) */
#define DATA_AT_01001EAC_OFFSET_6 0xFFFDA1EC   /* was DAT_01027cd4 (word at 0x01027CD4); PC-relative offset: + 0x1027cc0 (the pc) = 0x01001EAC */
#define DATA_AT_01001ED4_OFFSET 0xFFFDA1E0   /* was DAT_01027cf8 (word at 0x01027CF8); PC-relative offset: + 0x1027cf4 (the pc) = 0x01001ED4 */
#define DATA_AT_01001F10_OFFSET_2 0xFFFDA1EC   /* was DAT_01027d64 (word at 0x01027D64); PC-relative offset: + 0x1027d24 (the pc) = 0x01001F10 */
#define DATA_AT_0100203C_OFFSET_9 0xFFFDA2C0   /* was DAT_01027db0 (word at 0x01027DB0); PC-relative offset: + 0x1027d7c (the pc) = 0x0100203C */
#define DATA_AT_01001E5C_OFFSET_4 0xFFFDA0D8   /* was DAT_01027db4 (word at 0x01027DB4); PC-relative offset: + 0x1027d84 (the pc) = 0x01001E5C */
#define DATA_AT_01001F50_OFFSET_2 0xFFFDA1BC   /* was DAT_01027db8 (word at 0x01027DB8); PC-relative offset: + 0x1027d94 (the pc) = 0x01001F50 */
#define DATA_AT_01001F74_OFFSET 0xFFFDA14C   /* was DAT_01027e68 (word at 0x01027E68); PC-relative offset: + 0x1027e28 (the pc) = 0x01001F74 */
#define DATA_AT_01001FC0_OFFSET_2 0xFFFDA138   /* was DAT_01027e8c (word at 0x01027E8C); PC-relative offset: + 0x1027e88 (the pc) = 0x01001FC0 */
#define DATA_AT_0100200C_OFFSET 0xFFFDA140   /* was DAT_01027ed0 (word at 0x01027ED0); PC-relative offset: + 0x1027ecc (the pc) = 0x0100200C */
#define DATA_AT_01002018_OFFSET 0xFFFDA138   /* was DAT_01027ee8 (word at 0x01027EE8); PC-relative offset: + 0x1027ee0 (the pc) = 0x01002018 */
#define DATA_AT_0100203C_OFFSET_10 0xFFFDA13C   /* was DAT_01028018 (word at 0x01028018); PC-relative offset: + 0x1027f00 (the pc) = 0x0100203C */
#define DATA_AT_01001E5C_OFFSET_5 0xFFFD9F50   /* was DAT_0102801c (word at 0x0102801C); PC-relative offset: + 0x1027f0c (the pc) = 0x01001E5C */
#define DATA_AT_0100201C_OFFSET 0xFFFDA100   /* was DAT_01028020 (word at 0x01028020); PC-relative offset: + 0x1027f1c (the pc) = 0x0100201C */
#define DATA_AT_01002024_OFFSET 0xFFFDA0FC   /* was DAT_01028024 (word at 0x01028024); PC-relative offset: + 0x1027f28 (the pc) = 0x01002024 */
#define DATA_AT_010023F8_OFFSET 0xFFFDA400   /* was DAT_01028028 (word at 0x01028028); PC-relative offset: + 0x1027ff8 (the pc) = 0x010023F8 */
#define DATA_AT_010023E4_OFFSET 0xFFFDA3D4   /* was DAT_0102802c (word at 0x0102802C); PC-relative offset: + 0x1028010 (the pc) = 0x010023E4 */
#define DATA_AT_01002040_OFFSET_2 0xFFFD9BF8   /* was DAT_01028460 (word at 0x01028460); PC-relative offset: + 0x1028448 (the pc) = 0x01002040 */
#define DATA_AT_0100206C_OFFSET_2 0xFFFD9BE8   /* was DAT_010285e4 (word at 0x010285E4); PC-relative offset: + 0x1028484 (the pc) = 0x0100206C */
#define ADDRESS_OF_FUNCTION_010294dc_OFFSET 0x00000FE0   /* was DAT_010285e8 (word at 0x010285E8); PC-relative offset: + 0x10284fc (the pc) = 0x010294DC */
#define WORD_HEXADECIMAL_31417926 0x31417926   /* was DAT_010285ec (word at 0x010285EC); value 0x31417926 (826374438) */
#define FLOAT_0_POINT_698 0x3F32B021   /* was DAT_010285f0 (word at 0x010285F0); the float 0.6980000138282776 */
#define FLOAT_0_POINT_3 0x3E99999A   /* was DAT_010285f4 (word at 0x010285F4); the float 0.30000001192092896 */
#define FLOAT_0_POINT_8 0x3F4CCCCD   /* was DAT_010285f8 (word at 0x010285F8); the float 0.800000011920929 */
#define DATA_AT_010020BC_OFFSET_2 0xFFFD9AA8   /* was DAT_0102862c (word at 0x0102862C); PC-relative offset: + 0x1028614 (the pc) = 0x010020BC */
#define DATA_AT_0100203C_OFFSET_11 0xFFFD99F8   /* was DAT_010286d0 (word at 0x010286D0); PC-relative offset: + 0x1028644 (the pc) = 0x0100203C */
#define DATA_AT_01001E5C_OFFSET_6 0xFFFD9810   /* was DAT_010286d4 (word at 0x010286D4); PC-relative offset: + 0x102864c (the pc) = 0x01001E5C */
#define DATA_AT_010020F4_OFFSET_2 0xFFFD9A98   /* was DAT_010286d8 (word at 0x010286D8); PC-relative offset: + 0x102865c (the pc) = 0x010020F4 */
#define DATA_AT_01002174_OFFSET 0xFFFD9A80   /* was DAT_01028748 (word at 0x01028748); PC-relative offset: + 0x10286f4 (the pc) = 0x01002174 */
#define DATA_AT_0100217C_OFFSET 0xFFFD9A7C   /* was DAT_0102874c (word at 0x0102874C); PC-relative offset: + 0x1028700 (the pc) = 0x0100217C */
#define DATA_AT_01001EAC_OFFSET_14 0xFFFD9794   /* was DAT_01028750 (word at 0x01028750); PC-relative offset: + 0x1028718 (the pc) = 0x01001EAC */
#define DATA_AT_01001FAC_OFFSET_13 0xFFFD987C   /* was DAT_01028754 (word at 0x01028754); PC-relative offset: + 0x1028730 (the pc) = 0x01001FAC */
#define DATA_AT_0100203C_OFFSET_12 0xFFFD98D8   /* was DAT_010287b8 (word at 0x010287B8); PC-relative offset: + 0x1028764 (the pc) = 0x0100203C */
#define DATA_AT_01001E5C_OFFSET_7 0xFFFD96F0   /* was DAT_010287bc (word at 0x010287BC); PC-relative offset: + 0x102876c (the pc) = 0x01001E5C */
#define DATA_AT_010021AC_OFFSET 0xFFFD9A30   /* was DAT_010287c0 (word at 0x010287C0); PC-relative offset: + 0x102877c (the pc) = 0x010021AC */
#define DATA_AT_01001EAC_OFFSET_12 0xFFFD9714   /* was DAT_010287c4 (word at 0x010287C4); PC-relative offset: + 0x1028798 (the pc) = 0x01001EAC */
#define DATA_AT_01001FAC_OFFSET 0xFFFD97F8   /* was DAT_010287c8 (word at 0x010287C8); PC-relative offset: + 0x10287b4 (the pc) = 0x01001FAC */
#define DATA_AT_010021C4_OFFSET_2 0xFFFD99E0   /* was DAT_0102884c (word at 0x0102884C); PC-relative offset: + 0x10287e4 (the pc) = 0x010021C4 */
#define DATA_AT_01001EE8_OFFSET_2 0xFFFD96D4   /* was DAT_01028850 (word at 0x01028850); PC-relative offset: + 0x1028814 (the pc) = 0x01001EE8 */
#define DATA_AT_01002584_OFFSET 0xFFFD9D58   /* was DAT_01028854 (word at 0x01028854); PC-relative offset: + 0x102882c (the pc) = 0x01002584 */
#define DATA_AT_01001ED4_OFFSET_2 0xFFFD9690   /* was DAT_01028858 (word at 0x01028858); PC-relative offset: + 0x1028844 (the pc) = 0x01001ED4 */
#define DATA_AT_0100220C_OFFSET 0xFFFD9988   /* was DAT_01028894 (word at 0x01028894); PC-relative offset: + 0x1028884 (the pc) = 0x0100220C */
#define DATA_AT_01002210_OFFSET_2 0xFFFD9960   /* was DAT_01028940 (word at 0x01028940); PC-relative offset: + 0x10288b0 (the pc) = 0x01002210 */
#define ADDRESS_OF_swvVec3_Construct_OFFSET_5 0xFFFFF3A0   /* was DAT_01028944 (word at 0x01028944); PC-relative offset: + 0x10288e4 (the pc) = 0x01027C84 */
#define DATA_AT_010427A8_OFFSET 0x00019E48   /* was DAT_01028974 (word at 0x01028974); PC-relative offset: + 0x1028960 (the pc) = 0x010427A8 */
#define DATA_AT_01002260_OFFSET 0xFFFD98F4   /* was DAT_01028978 (word at 0x01028978); PC-relative offset: + 0x102896c (the pc) = 0x01002260 */
#define DATA_AT_0104279C_OFFSET 0x00019E08   /* was DAT_010289a8 (word at 0x010289A8); PC-relative offset: + 0x1028994 (the pc) = 0x0104279C */
#define DATA_AT_01002264_OFFSET 0xFFFD98C4   /* was DAT_010289ac (word at 0x010289AC); PC-relative offset: + 0x10289a0 (the pc) = 0x01002264 */
#define DATA_AT_0100226C_OFFSET_2 0xFFFD97D8   /* was DAT_01028ab8 (word at 0x01028AB8); PC-relative offset: + 0x1028a94 (the pc) = 0x0100226C */
#define DATA_AT_0100229C_OFFSET_2 0xFFFD97C8   /* was DAT_01028af8 (word at 0x01028AF8); PC-relative offset: + 0x1028ad4 (the pc) = 0x0100229C */
#define VTABLE_SECTION_STORED_OFFSET 0xFFFD97C0   /* was DAT_01028b24 (word at 0x01028B24); PC-relative offset: + 0x1028b14 (the pc) = 0x010022D4 */
#define VTABLE_SECTION_ZLIB_OFFSET 0xFFFD97A0   /* was DAT_01028b54 (word at 0x01028B54); PC-relative offset: + 0x1028b40 (the pc) = 0x010022E0 */
#define DATA_AT_010022EC_OFFSET_2 0xFFFD977C   /* was DAT_01028bac (word at 0x01028BAC); PC-relative offset: + 0x1028b70 (the pc) = 0x010022EC */
#define DATA_AT_0100235C_OFFSET 0xFFFD9784   /* was DAT_01028cb0 (word at 0x01028CB0); PC-relative offset: + 0x1028bd8 (the pc) = 0x0100235C */
#define DATA_AT_01001EAC_OFFSET_7 0xFFFD92B4   /* was DAT_01028cb4 (word at 0x01028CB4); PC-relative offset: + 0x1028bf8 (the pc) = 0x01001EAC */
#define DATA_AT_01002570_OFFSET_3 0xFFFD9964   /* was DAT_01028cb8 (word at 0x01028CB8); PC-relative offset: + 0x1028c0c (the pc) = 0x01002570 */
#define DATA_AT_01001EFC_OFFSET_3 0xFFFD92C0   /* was DAT_01028cbc (word at 0x01028CBC); PC-relative offset: + 0x1028c3c (the pc) = 0x01001EFC */
#define DATA_AT_01001FAC_OFFSET_14 0xFFFD9340   /* was DAT_01028cc0 (word at 0x01028CC0); PC-relative offset: + 0x1028c6c (the pc) = 0x01001FAC */
#define DATA_AT_010024F0_OFFSET_3 0xFFFD9868   /* was DAT_01028cc4 (word at 0x01028CC4); PC-relative offset: + 0x1028c88 (the pc) = 0x010024F0 */
#define DATA_AT_01002360_OFFSET_2 0xFFFD9680   /* was DAT_01028d28 (word at 0x01028D28); PC-relative offset: + 0x1028ce0 (the pc) = 0x01002360 */
#define DATA_AT_01002398_OFFSET 0xFFFD9658   /* was DAT_01028f2c (word at 0x01028F2C); PC-relative offset: + 0x1028d40 (the pc) = 0x01002398 */
#define DATA_AT_01001EAC_OFFSET_8 0xFFFD915C   /* was DAT_01028f30 (word at 0x01028F30); PC-relative offset: + 0x1028d50 (the pc) = 0x01001EAC */
#define DATA_AT_01002650_OFFSET_3 0xFFFD98E8   /* was DAT_01028f34 (word at 0x01028F34); PC-relative offset: + 0x1028d68 (the pc) = 0x01002650 */
#define DATA_AT_01002518_OFFSET_3 0xFFFD9764   /* was DAT_01028f38 (word at 0x01028F38); PC-relative offset: + 0x1028db4 (the pc) = 0x01002518 */
#define ADDRESS_OF_FUNCTION_01028bb0_OFFSET 0xFFFFFD88   /* was DAT_01028f3c (word at 0x01028F3C); PC-relative offset: + 0x1028e28 (the pc) = 0x01028BB0 */
#define DATA_AT_01001FAC_OFFSET_15 0xFFFD9154   /* was DAT_01028f40 (word at 0x01028F40); PC-relative offset: + 0x1028e58 (the pc) = 0x01001FAC */
#define DATA_AT_010024DC_OFFSET_5 0xFFFD9668   /* was DAT_01028f44 (word at 0x01028F44); PC-relative offset: + 0x1028e74 (the pc) = 0x010024DC */
#define DATA_AT_010025C0_OFFSET_3 0xFFFD9730   /* was DAT_01028f48 (word at 0x01028F48); PC-relative offset: + 0x1028e90 (the pc) = 0x010025C0 */
#define DATA_AT_01001FC0_OFFSET_8 0xFFFD9100   /* was DAT_01028f4c (word at 0x01028F4C); PC-relative offset: + 0x1028ec0 (the pc) = 0x01001FC0 */
#define ADDRESS_OF_FUNCTION_01027dbc_OFFSET 0xFFFFEEE8   /* was DAT_01028f50 (word at 0x01028F50); PC-relative offset: + 0x1028ed4 (the pc) = 0x01027DBC */
#define DATA_AT_0100240C_OFFSET 0xFFFD94A4   /* was DAT_0102900c (word at 0x0102900C); PC-relative offset: + 0x1028f68 (the pc) = 0x0100240C */
#define DATA_AT_01002410_OFFSET 0xFFFD93E8   /* was DAT_010290b0 (word at 0x010290B0); PC-relative offset: + 0x1029028 (the pc) = 0x01002410 */
#define DATA_AT_01002438_OFFSET 0xFFFD9404   /* was DAT_010290b4 (word at 0x010290B4); PC-relative offset: + 0x1029034 (the pc) = 0x01002438 */
#define DATA_AT_01002598_OFFSET 0xFFFD9534   /* was DAT_010290b8 (word at 0x010290B8); PC-relative offset: + 0x1029064 (the pc) = 0x01002598 */
#define DATA_AT_01001EC0_OFFSET 0xFFFD8E44   /* was DAT_010290bc (word at 0x010290BC); PC-relative offset: + 0x102907c (the pc) = 0x01001EC0 */
#define DATA_AT_01001EE8_OFFSET_3 0xFFFD8E54   /* was DAT_010290c0 (word at 0x010290C0); PC-relative offset: + 0x1029094 (the pc) = 0x01001EE8 */
#define DATA_AT_01002454_OFFSET_2 0xFFFD9378   /* was DAT_0102910c (word at 0x0102910C); PC-relative offset: + 0x10290dc (the pc) = 0x01002454 */
#define DATA_AT_0100248C_OFFSET 0xFFFD92B8   /* was DAT_01029204 (word at 0x01029204); PC-relative offset: + 0x10291d4 (the pc) = 0x0100248C */
#define DATA_AT_01002558_OFFSET 0xFFFD9328   /* was DAT_0102925c (word at 0x0102925C); PC-relative offset: + 0x1029230 (the pc) = 0x01002558 */
#define DATA_AT_01001EAC_OFFSET_9 0xFFFD8C74   /* was DAT_01029260 (word at 0x01029260); PC-relative offset: + 0x1029238 (the pc) = 0x01001EAC */
#define WORD_HEXADECIMAL_FFFD92F0 0xFFFD92F0   /* was DAT_01029264 (word at 0x01029264); value 0xFFFD92F0 (-158992) */
#define DATA_AT_01002554_OFFSET 0xFFFD92E0   /* was DAT_010292ac (word at 0x010292AC); PC-relative offset: + 0x1029274 (the pc) = 0x01002554 */
#define DATA_AT_01001EAC_OFFSET_10 0xFFFD8C30   /* was DAT_010292b0 (word at 0x010292B0); PC-relative offset: + 0x102927c (the pc) = 0x01001EAC */
#define DATA_AT_01001FAC_OFFSET_10 0xFFFD8D18   /* was DAT_010292b4 (word at 0x010292B4); PC-relative offset: + 0x1029294 (the pc) = 0x01001FAC */
#define DATA_AT_01002678_OFFSET_2 0xFFFD93A8   /* was DAT_01029300 (word at 0x01029300); PC-relative offset: + 0x10292d0 (the pc) = 0x01002678 */
#define DATA_AT_010026B0_OFFSET_2 0xFFFD9394   /* was DAT_01029364 (word at 0x01029364); PC-relative offset: + 0x102931c (the pc) = 0x010026B0 */
#define DATA_AT_0100255C_OFFSET 0xFFFD9218   /* was DAT_01029368 (word at 0x01029368); PC-relative offset: + 0x1029344 (the pc) = 0x0100255C */
#define DATA_AT_0100252C_OFFSET 0xFFFD91D0   /* was DAT_0102936c (word at 0x0102936C); PC-relative offset: + 0x102935c (the pc) = 0x0100252C */
#define DATA_AT_010026F8_OFFSET_2 0xFFFD9370   /* was DAT_010293d0 (word at 0x010293D0); PC-relative offset: + 0x1029388 (the pc) = 0x010026F8 */
#define DATA_AT_0100203C_OFFSET_13 0xFFFD8C4C   /* was DAT_0102943c (word at 0x0102943C); PC-relative offset: + 0x10293f0 (the pc) = 0x0100203C */
#define DATA_AT_01001E5C_OFFSET_8 0xFFFD8A64   /* was DAT_01029440 (word at 0x01029440); PC-relative offset: + 0x10293f8 (the pc) = 0x01001E5C */
#define DATA_AT_0100272C_OFFSET 0xFFFD9324   /* was DAT_01029444 (word at 0x01029444); PC-relative offset: + 0x1029408 (the pc) = 0x0100272C */
#define DATA_AT_01001EAC_OFFSET_13 0xFFFD8A94   /* was DAT_01029448 (word at 0x01029448); PC-relative offset: + 0x1029418 (the pc) = 0x01001EAC */
#define DATA_AT_01001FAC_OFFSET_11 0xFFFD8B80   /* was DAT_0102944c (word at 0x0102944C); PC-relative offset: + 0x102942c (the pc) = 0x01001FAC */
#define DATA_AT_01002750_OFFSET_2 0xFFFD9224   /* was DAT_0102953c (word at 0x0102953C); PC-relative offset: + 0x102952c (the pc) = 0x01002750 */
#define DATA_AT_010027D0_OFFSET 0xFFFD9278   /* was DAT_0102959c (word at 0x0102959C); PC-relative offset: + 0x1029558 (the pc) = 0x010027D0 */
#define DATA_AT_010027D8_OFFSET 0xFFFD9274   /* was DAT_010295a0 (word at 0x010295A0); PC-relative offset: + 0x1029564 (the pc) = 0x010027D8 */
#define DATA_AT_01001EAC_OFFSET_15 0xFFFD8934   /* was DAT_010295a4 (word at 0x010295A4); PC-relative offset: + 0x1029578 (the pc) = 0x01001EAC */
#define DATA_AT_010024C4_OFFSET 0xFFFD8F30   /* was DAT_010295a8 (word at 0x010295A8); PC-relative offset: + 0x1029594 (the pc) = 0x010024C4 */
#define DATA_AT_01002810_OFFSET_2 0xFFFD924C   /* was DAT_01029618 (word at 0x01029618); PC-relative offset: + 0x10295c4 (the pc) = 0x01002810 */
#define WORD_HEXADECIMAL_42652EE1 0x42652EE1   /* was DAT_0102961c (word at 0x0102961C); value 0x42652EE1 (1113927393) */
#define DATA_AT_01001DAC_OFFSET_2 0xFFFD8480   /* was DAT_01029988 (word at 0x01029988); PC-relative offset: + 0x102992c (the pc) = 0x01001DAC */
#define DATA_AT_01001FAC_OFFSET_2 0xFFFD8668   /* was DAT_0102998c (word at 0x0102998C); PC-relative offset: + 0x1029944 (the pc) = 0x01001FAC */
#define DATA_AT_0100203C_OFFSET_14 0xFFFD86D4   /* was DAT_01029990 (word at 0x01029990); PC-relative offset: + 0x1029968 (the pc) = 0x0100203C */
#define DATA_AT_01001DF0_OFFSET_2 0xFFFD8438   /* was DAT_01029a04 (word at 0x01029A04); PC-relative offset: + 0x10299b8 (the pc) = 0x01001DF0 */
#define DATA_AT_01002348_OFFSET_2 0xFFFD8980   /* was DAT_01029a08 (word at 0x01029A08); PC-relative offset: + 0x10299c8 (the pc) = 0x01002348 */
#define DATA_AT_0100203C_OFFSET_15 0xFFFD8650   /* was DAT_01029a0c (word at 0x01029A0C); PC-relative offset: + 0x10299ec (the pc) = 0x0100203C */
#define DATA_AT_01001DF4_OFFSET_2 0xFFFD83CC   /* was DAT_01029a50 (word at 0x01029A50); PC-relative offset: + 0x1029a28 (the pc) = 0x01001DF4 */
#define WORD_HEXADECIMAL_FFFD83C0 0xFFFD83C0   /* was DAT_01029ab4 (word at 0x01029AB4); value 0xFFFD83C0 (-162880) */
#define DATA_AT_01001E5C_OFFSET_9 0xFFFD83C4   /* was DAT_01029ab8 (word at 0x01029AB8); PC-relative offset: + 0x1029a98 (the pc) = 0x01001E5C */
#define DATA_AT_0100203C_OFFSET_16 0xFFFD859C   /* was DAT_01029abc (word at 0x01029ABC); PC-relative offset: + 0x1029aa0 (the pc) = 0x0100203C */
#define DATA_AT_010025E8_OFFSET_2 0xFFFD8AFC   /* was DAT_01029b4c (word at 0x01029B4C); PC-relative offset: + 0x1029aec (the pc) = 0x010025E8 */
#define ADDRESS_OF_swvRaySegment_Destroy_OFFSET_4 0x00002A88   /* was DAT_01029b50 (word at 0x01029B50); PC-relative offset: + 0x1029afc (the pc) = 0x0102C584 */
#define DATA_AT_0100203C_OFFSET_17 0xFFFD850C   /* was DAT_01029b54 (word at 0x01029B54); PC-relative offset: + 0x1029b30 (the pc) = 0x0100203C */
#define DATA_AT_0100203C_OFFSET_18 0xFFFD8430   /* was DAT_01029c10 (word at 0x01029C10); PC-relative offset: + 0x1029c0c (the pc) = 0x0100203C */
#define DATA_AT_01001EC0_OFFSET_2 0xFFFD8294   /* was DAT_01029c64 (word at 0x01029C64); PC-relative offset: + 0x1029c2c (the pc) = 0x01001EC0 */
#define DATA_AT_0100203C_OFFSET_19 0xFFFD83EC   /* was DAT_01029c68 (word at 0x01029C68); PC-relative offset: + 0x1029c50 (the pc) = 0x0100203C */
#define DATA_AT_01001EFC_OFFSET 0xFFFD81C8   /* was DAT_01029d6c (word at 0x01029D6C); PC-relative offset: + 0x1029d34 (the pc) = 0x01001EFC */
#define DATA_AT_0100203C_OFFSET_20 0xFFFD82E4   /* was DAT_01029d70 (word at 0x01029D70); PC-relative offset: + 0x1029d58 (the pc) = 0x0100203C */
#define DATA_AT_01001F10_OFFSET 0xFFFD8184   /* was DAT_01029dc4 (word at 0x01029DC4); PC-relative offset: + 0x1029d8c (the pc) = 0x01001F10 */
#define DATA_AT_01001F50_OFFSET 0xFFFD817C   /* word at 0x01029DF8 (no Ghidra function); PC-relative offset: + 0x1029dd4 (the pc) = 0x01001F50 */
#define DATA_AT_01001E5C_OFFSET_16 0xFFFD8078   /* word at 0x01029DFC (no Ghidra function); PC-relative offset: + 0x1029de4 (the pc) = 0x01001E5C */
#define DATA_AT_0100203C_OFFSET_71 0xFFFD8250   /* word at 0x01029E00 (no Ghidra function); PC-relative offset: + 0x1029dec (the pc) = 0x0100203C */
#define DATA_AT_01001F74_OFFSET_2 0xFFFD814C   /* was DAT_01029eb4 (word at 0x01029EB4); PC-relative offset: + 0x1029e28 (the pc) = 0x01001F74 */
#define DATA_AT_01001FAC_OFFSET_3 0xFFFD80DC   /* was DAT_01029f08 (word at 0x01029F08); PC-relative offset: + 0x1029ed0 (the pc) = 0x01001FAC */
#define DATA_AT_0100203C_OFFSET_21 0xFFFD8148   /* was DAT_01029f0c (word at 0x01029F0C); PC-relative offset: + 0x1029ef4 (the pc) = 0x0100203C */
#define DATA_AT_0100203C_OFFSET_22 0xFFFD8054   /* was DAT_01029ff4 (word at 0x01029FF4); PC-relative offset: + 0x1029fe8 (the pc) = 0x0100203C */
#define DATA_AT_01002260_OFFSET_2 0xFFFD7A80   /* was DAT_0102a800 (word at 0x0102A800); PC-relative offset: + 0x102a7e0 (the pc) = 0x01002260 */
#define DATA_AT_0100226C_OFFSET 0xFFFD79BC   /* was DAT_0102a90c (word at 0x0102A90C); PC-relative offset: + 0x102a8b0 (the pc) = 0x0100226C */
#define DATA_AT_0100229C_OFFSET 0xFFFD7974   /* was DAT_0102a970 (word at 0x0102A970); PC-relative offset: + 0x102a928 (the pc) = 0x0100229C */
#define DATA_AT_0100248C_OFFSET_2 0xFFFD70E8   /* was DAT_0102b3cc (word at 0x0102B3CC); PC-relative offset: + 0x102b3a4 (the pc) = 0x0100248C */
#define DATA_AT_010024C4_OFFSET_2 0xFFFD70DC   /* was DAT_0102b420 (word at 0x0102B420); PC-relative offset: + 0x102b3e8 (the pc) = 0x010024C4 */
#define DATA_AT_0100203C_OFFSET_23 0xFFFD6C30   /* was DAT_0102b424 (word at 0x0102B424); PC-relative offset: + 0x102b40c (the pc) = 0x0100203C */
#define DATA_AT_01002540_OFFSET 0xFFFD7060   /* was DAT_0102b51c (word at 0x0102B51C); PC-relative offset: + 0x102b4e0 (the pc) = 0x01002540 */
#define DATA_AT_0100203C_OFFSET_24 0xFFFD6B38   /* was DAT_0102b520 (word at 0x0102B520); PC-relative offset: + 0x102b504 (the pc) = 0x0100203C */
#define DATA_AT_010024DC_OFFSET_2 0xFFFD6FA0   /* was DAT_0102b598 (word at 0x0102B598); PC-relative offset: + 0x102b53c (the pc) = 0x010024DC */
#define ADDRESS_OF_swvVec3_Destroy_OFFSET_8 0xFFFFE6A8   /* was DAT_0102b59c (word at 0x0102B59C); PC-relative offset: + 0x102b54c (the pc) = 0x01029BF4 */
#define DATA_AT_0100203C_OFFSET_25 0xFFFD6AB8   /* was DAT_0102b5a0 (word at 0x0102B5A0); PC-relative offset: + 0x102b584 (the pc) = 0x0100203C */
#define DATA_AT_010024F0_OFFSET_2 0xFFFD6F34   /* word at 0x0102B5F4 (no Ghidra function); PC-relative offset: + 0x102b5bc (the pc) = 0x010024F0 */
#define DATA_AT_0100203C_OFFSET_75 0xFFFD6A5C   /* word at 0x0102B5F8 (no Ghidra function); PC-relative offset: + 0x102b5e0 (the pc) = 0x0100203C */
#define DATA_AT_01002504_OFFSET 0xFFFD6EF0   /* was DAT_0102b64c (word at 0x0102B64C); PC-relative offset: + 0x102b614 (the pc) = 0x01002504 */
#define DATA_AT_0100203C_OFFSET_26 0xFFFD6A04   /* was DAT_0102b650 (word at 0x0102B650); PC-relative offset: + 0x102b638 (the pc) = 0x0100203C */
#define DATA_AT_01002518_OFFSET 0xFFFD6EAC   /* was DAT_0102b6c8 (word at 0x0102B6C8); PC-relative offset: + 0x102b66c (the pc) = 0x01002518 */
#define ADDRESS_OF_swvClipVertex_Destroy_OFFSET_3 0xFFFFE940   /* was DAT_0102b6cc (word at 0x0102B6CC); PC-relative offset: + 0x102b67c (the pc) = 0x01029FBC */
#define DATA_AT_0100203C_OFFSET_27 0xFFFD6988   /* was DAT_0102b6d0 (word at 0x0102B6D0); PC-relative offset: + 0x102b6b4 (the pc) = 0x0100203C */
#define DATA_AT_0100252C_OFFSET_2 0xFFFD6E40   /* was DAT_0102b724 (word at 0x0102B724); PC-relative offset: + 0x102b6ec (the pc) = 0x0100252C */
#define DATA_AT_0100203C_OFFSET_28 0xFFFD692C   /* was DAT_0102b728 (word at 0x0102B728); PC-relative offset: + 0x102b710 (the pc) = 0x0100203C */
#define DATA_AT_01002540_OFFSET_2 0xFFFD6DFC   /* was DAT_0102b77c (word at 0x0102B77C); PC-relative offset: + 0x102b744 (the pc) = 0x01002540 */
#define DATA_AT_0100203C_OFFSET_29 0xFFFD68D4   /* was DAT_0102b780 (word at 0x0102B780); PC-relative offset: + 0x102b768 (the pc) = 0x0100203C */
#define DATA_AT_01002554_OFFSET_2 0xFFFD6D00   /* was DAT_0102b8a0 (word at 0x0102B8A0); PC-relative offset: + 0x102b854 (the pc) = 0x01002554 */
#define DATA_AT_01001FAC_OFFSET_4 0xFFFD6748   /* was DAT_0102b8a4 (word at 0x0102B8A4); PC-relative offset: + 0x102b864 (the pc) = 0x01001FAC */
#define DATA_AT_0100203C_OFFSET_30 0xFFFD67B4   /* was DAT_0102b8a8 (word at 0x0102B8A8); PC-relative offset: + 0x102b888 (the pc) = 0x0100203C */
#define DATA_AT_01002540_OFFSET_3 0xFFFD6C78   /* was DAT_0102b904 (word at 0x0102B904); PC-relative offset: + 0x102b8c8 (the pc) = 0x01002540 */
#define DATA_AT_0100203C_OFFSET_31 0xFFFD6750   /* was DAT_0102b908 (word at 0x0102B908); PC-relative offset: + 0x102b8ec (the pc) = 0x0100203C */
#define DATA_AT_0100255C_OFFSET_2 0xFFFD6C38   /* was DAT_0102b95c (word at 0x0102B95C); PC-relative offset: + 0x102b924 (the pc) = 0x0100255C */
#define DATA_AT_0100203C_OFFSET_32 0xFFFD66F4   /* was DAT_0102b960 (word at 0x0102B960); PC-relative offset: + 0x102b948 (the pc) = 0x0100203C */
#define DATA_AT_01002570_OFFSET 0xFFFD6BF4   /* was DAT_0102b9d8 (word at 0x0102B9D8); PC-relative offset: + 0x102b97c (the pc) = 0x01002570 */
#define ADDRESS_OF_swvVertexStageVector_Destroy_OFFSET_3 0xFFFFEEB4   /* was DAT_0102b9dc (word at 0x0102B9DC); PC-relative offset: + 0x102b98c (the pc) = 0x0102A840 */
#define DATA_AT_0100203C_OFFSET_33 0xFFFD6678   /* was DAT_0102b9e0 (word at 0x0102B9E0); PC-relative offset: + 0x102b9c4 (the pc) = 0x0100203C */
#define DATA_AT_010025AC_OFFSET_2 0xFFFD69F4   /* was DAT_0102bbf0 (word at 0x0102BBF0); PC-relative offset: + 0x102bbb8 (the pc) = 0x010025AC */
#define DATA_AT_0100203C_OFFSET_34 0xFFFD6460   /* was DAT_0102bbf4 (word at 0x0102BBF4); PC-relative offset: + 0x102bbdc (the pc) = 0x0100203C */
#define DATA_AT_010025C0_OFFSET 0xFFFD69B0   /* was DAT_0102bc6c (word at 0x0102BC6C); PC-relative offset: + 0x102bc10 (the pc) = 0x010025C0 */
#define ADDRESS_OF_swvRendererLight_Destroy_OFFSET_3 0xFFFFF760   /* was DAT_0102bc70 (word at 0x0102BC70); PC-relative offset: + 0x102bc20 (the pc) = 0x0102B380 */
#define DATA_AT_0100203C_OFFSET_35 0xFFFD63E4   /* was DAT_0102bc74 (word at 0x0102BC74); PC-relative offset: + 0x102bc58 (the pc) = 0x0100203C */
#define DATA_AT_010025D4_OFFSET_2 0xFFFD6944   /* word at 0x0102BCC8 (no Ghidra function); PC-relative offset: + 0x102bc90 (the pc) = 0x010025D4 */
#define DATA_AT_0100203C_OFFSET_76 0xFFFD6388   /* word at 0x0102BCCC (no Ghidra function); PC-relative offset: + 0x102bcb4 (the pc) = 0x0100203C */
#define DATA_AT_0100263C_OFFSET_2 0xFFFD66D4   /* was DAT_0102bfc0 (word at 0x0102BFC0); PC-relative offset: + 0x102bf68 (the pc) = 0x0100263C */
#define ADDRESS_OF_swvSkinBoneSet_Destroy_OFFSET_3 0x00000624   /* was DAT_0102bfc4 (word at 0x0102BFC4); PC-relative offset: + 0x102bf78 (the pc) = 0x0102C59C */
#define DATA_AT_01002650_OFFSET 0xFFFD6670   /* was DAT_0102c018 (word at 0x0102C018); PC-relative offset: + 0x102bfe0 (the pc) = 0x01002650 */
#define DATA_AT_0100203C_OFFSET_36 0xFFFD6038   /* was DAT_0102c01c (word at 0x0102C01C); PC-relative offset: + 0x102c004 (the pc) = 0x0100203C */
#define DATA_AT_010026F8_OFFSET 0xFFFD6504   /* was DAT_0102c250 (word at 0x0102C250); PC-relative offset: + 0x102c1f4 (the pc) = 0x010026F8 */
#define DATA_AT_0100272C_OFFSET_2 0xFFFD64C0   /* was DAT_0102c2d8 (word at 0x0102C2D8); PC-relative offset: + 0x102c26c (the pc) = 0x0100272C */
#define DATA_AT_01001FAC_OFFSET_5 0xFFFD5D18   /* was DAT_0102c2dc (word at 0x0102C2DC); PC-relative offset: + 0x102c294 (the pc) = 0x01001FAC */
#define DATA_AT_0100203C_OFFSET_37 0xFFFD5D84   /* was DAT_0102c2e0 (word at 0x0102C2E0); PC-relative offset: + 0x102c2b8 (the pc) = 0x0100203C */
#define DATA_AT_01001E5C_OFFSET_10 0xFFFD5B9C   /* was DAT_0102c2e4 (word at 0x0102C2E4); PC-relative offset: + 0x102c2c0 (the pc) = 0x01001E5C */
#define DATA_AT_01002750_OFFSET 0xFFFD6444   /* was DAT_0102c334 (word at 0x0102C334); PC-relative offset: + 0x102c30c (the pc) = 0x01002750 */
#define DATA_AT_01002790_OFFSET 0xFFFD6440   /* was DAT_0102c378 (word at 0x0102C378); PC-relative offset: + 0x102c350 (the pc) = 0x01002790 */
#define DATA_AT_01002850_OFFSET 0xFFFD63CC   /* was DAT_0102c4cc (word at 0x0102C4CC); PC-relative offset: + 0x102c484 (the pc) = 0x01002850 */
#define DATA_AT_01001EE8_OFFSET_4 0xFFFD59D0   /* was DAT_0102c578 (word at 0x0102C578); PC-relative offset: + 0x102c518 (the pc) = 0x01001EE8 */
#define DATA_AT_0100203C_OFFSET_38 0xFFFD5B00   /* was DAT_0102c57c (word at 0x0102C57C); PC-relative offset: + 0x102c53c (the pc) = 0x0100203C */
#define DATA_AT_010025AC_OFFSET_3 0xFFFD6068   /* was DAT_0102c580 (word at 0x0102C580); PC-relative offset: + 0x102c544 (the pc) = 0x010025AC */
#define DATA_AT_01002890_OFFSET_2 0xFFFD62D0   /* was DAT_0102c614 (word at 0x0102C614); PC-relative offset: + 0x102c5c0 (the pc) = 0x01002890 */
#define DATA_AT_010023CC_OFFSET_2 0xFFFD5DF4   /* was DAT_0102c618 (word at 0x0102C618); PC-relative offset: + 0x102c5d8 (the pc) = 0x010023CC */
#define DATA_AT_0100203C_OFFSET_39 0xFFFD5A40   /* was DAT_0102c61c (word at 0x0102C61C); PC-relative offset: + 0x102c5fc (the pc) = 0x0100203C */
#define INTEGER_5552 0x000015B0   /* was DAT_0102cdf4 (word at 0x0102CDF4); integer 5552 */
#define INTEGER_65521 0x0000FFF1   /* was DAT_0102cdf8 (word at 0x0102CDF8); integer 65521 */
#define ADDRESS_OF_swvAnimationController_GetWeight_OFFSET 0xFFFFFFD0   /* was DAT_0102cf60 (word at 0x0102CF60); PC-relative offset: + 0x102cefc (the pc) = 0x0102CECC */
#define ADDRESS_OF_swvAnimationController_SetWeight_OFFSET 0x000001CC   /* was DAT_0102cf64 (word at 0x0102CF64); PC-relative offset: + 0x102cf08 (the pc) = 0x0102D0D4 */
#define ADDRESS_OF_swvAnimationController_GetActiveIntervalStart_OFFSET 0xFFFFFF60   /* was DAT_0102cf68 (word at 0x0102CF68); PC-relative offset: + 0x102cf14 (the pc) = 0x0102CE74 */
#define ADDRESS_OF_swvAnimationController_GetActiveIntervalEnd_OFFSET 0xFFFFFF3C   /* was DAT_0102cf6c (word at 0x0102CF6C); PC-relative offset: + 0x102cf20 (the pc) = 0x0102CE5C */
#define ADDRESS_OF_swvAnimationController_GetSpeed_OFFSET 0xFFFFFF80   /* was DAT_0102cf70 (word at 0x0102CF70); PC-relative offset: + 0x102cf2c (the pc) = 0x0102CEAC */
#define ADDRESS_OF_swvAnimationController_SetActiveInterval_OFFSET 0x0000004C   /* was DAT_0102cf74 (word at 0x0102CF74); PC-relative offset: + 0x102cf38 (the pc) = 0x0102CF84 */
#define ADDRESS_OF_swvAnimationController_GetPosition_OFFSET 0xFFFFFF48   /* was DAT_0102cf78 (word at 0x0102CF78); PC-relative offset: + 0x102cf44 (the pc) = 0x0102CE8C */
#define ADDRESS_OF_swvAnimationController_SetPosition_OFFSET 0x0000009C   /* was DAT_0102cf7c (word at 0x0102CF7C); PC-relative offset: + 0x102cf50 (the pc) = 0x0102CFEC */
#define ADDRESS_OF_swvAnimationController_SetSpeed_OFFSET 0x00000104   /* was DAT_0102cf80 (word at 0x0102CF80); PC-relative offset: + 0x102cf5c (the pc) = 0x0102D060 */
#define ADDRESS_OF_swvAnimationTrack_Init_OFFSET 0x00000048   /* was DAT_0102d2fc (word at 0x0102D2FC); PC-relative offset: + 0x102d2c8 (the pc) = 0x0102D310 */
#define ADDRESS_OF_swvAnimationTrack_GetController_OFFSET 0xFFFFFEEC   /* was DAT_0102d300 (word at 0x0102D300); PC-relative offset: + 0x102d2d4 (the pc) = 0x0102D1C0 */
#define ADDRESS_OF_swvAnimationTrack_SetController_OFFSET 0x000000CC   /* was DAT_0102d304 (word at 0x0102D304); PC-relative offset: + 0x102d2e0 (the pc) = 0x0102D3AC */
#define ADDRESS_OF_swvAnimationTrack_GetKeyframeSequence_OFFSET 0xFFFFFF40   /* was DAT_0102d308 (word at 0x0102D308); PC-relative offset: + 0x102d2ec (the pc) = 0x0102D22C */
#define ADDRESS_OF_swvAnimationTrack_GetTargetProperty_OFFSET 0xFFFFFFA0   /* was DAT_0102d30c (word at 0x0102D30C); PC-relative offset: + 0x102d2f8 (the pc) = 0x0102D298 */
#define ADDRESS_OF_swvAppearance_GetLayer_OFFSET 0xFFFFFE74   /* was DAT_0102d718 (word at 0x0102D718); PC-relative offset: + 0x102d690 (the pc) = 0x0102D504 */
#define ADDRESS_OF_swvAppearance_SetLayer_OFFSET 0x000000EC   /* was DAT_0102d71c (word at 0x0102D71C); PC-relative offset: + 0x102d69c (the pc) = 0x0102D788 */
#define ADDRESS_OF_swvAppearance_GetMaterial_OFFSET 0xFFFFFE74   /* was DAT_0102d720 (word at 0x0102D720); PC-relative offset: + 0x102d6a8 (the pc) = 0x0102D51C */
#define ADDRESS_OF_swvAppearance_SetMaterial_OFFSET 0x00000144   /* was DAT_0102d724 (word at 0x0102D724); PC-relative offset: + 0x102d6b4 (the pc) = 0x0102D7F8 */
#define ADDRESS_OF_swvAppearance_GetFog_OFFSET 0xFFFFFDD8   /* was DAT_0102d728 (word at 0x0102D728); PC-relative offset: + 0x102d6c0 (the pc) = 0x0102D498 */
#define ADDRESS_OF_swvAppearance_SetFog_OFFSET 0x0000009C   /* was DAT_0102d72c (word at 0x0102D72C); PC-relative offset: + 0x102d6cc (the pc) = 0x0102D768 */
#define ADDRESS_OF_swvAppearance_GetCompositingMode_OFFSET 0xFFFFFD54   /* was DAT_0102d730 (word at 0x0102D730); PC-relative offset: + 0x102d6d8 (the pc) = 0x0102D42C */
#define ADDRESS_OF_swvAppearance_SetCompositingMode_OFFSET 0x00000064   /* was DAT_0102d734 (word at 0x0102D734); PC-relative offset: + 0x102d6e4 (the pc) = 0x0102D748 */
#define ADDRESS_OF_swvAppearance_GetPolygonMode_OFFSET 0xFFFFFE98   /* was DAT_0102d738 (word at 0x0102D738); PC-relative offset: + 0x102d6f0 (the pc) = 0x0102D588 */
#define ADDRESS_OF_swvAppearance_SetPolygonMode_OFFSET 0x0000011C   /* was DAT_0102d73c (word at 0x0102D73C); PC-relative offset: + 0x102d6fc (the pc) = 0x0102D818 */
#define ADDRESS_OF_swvAppearance_GetTexture_OFFSET 0xFFFFFEEC   /* was DAT_0102d740 (word at 0x0102D740); PC-relative offset: + 0x102d708 (the pc) = 0x0102D5F4 */
#define ADDRESS_OF_swvAppearance_SetTexture_OFFSET 0x00000124   /* was DAT_0102d744 (word at 0x0102D744); PC-relative offset: + 0x102d714 (the pc) = 0x0102D838 */
#define ADDRESS_OF_swvExt_AddRef_OFFSET 0xFFFD6900   /* was DAT_0102d978 (word at 0x0102D978); PC-relative offset: + 0x102d8ec (the pc) = 0x010041EC */
#define ADDRESS_OF_swvExt_Release_OFFSET 0xFFFD6908   /* was DAT_0102d97c (word at 0x0102D97C); PC-relative offset: + 0x102d8f8 (the pc) = 0x01004200 */
#define ADDRESS_OF_swvArchive_EnumInit_OFFSET 0xFFFD69B8   /* was DAT_0102d980 (word at 0x0102D980); PC-relative offset: + 0x102d904 (the pc) = 0x010042BC */
#define ADDRESS_OF_swvArchive_EnumNext_OFFSET 0xFFFD69C0   /* was DAT_0102d984 (word at 0x0102D984); PC-relative offset: + 0x102d910 (the pc) = 0x010042D0 */
#define ADDRESS_OF_swvArchive_Open_OFFSET 0xFFFD6A64   /* was DAT_0102d988 (word at 0x0102D988); PC-relative offset: + 0x102d91c (the pc) = 0x01004380 */
#define ADDRESS_OF_swvArchive_OpenEntry_OFFSET 0xFFFD6D10   /* was DAT_0102d98c (word at 0x0102D98C); PC-relative offset: + 0x102d928 (the pc) = 0x01004638 */
#define ADDRESS_OF_swvExt_AddRef_OFFSET_2 0xFFFD681C   /* was DAT_0102da38 (word at 0x0102DA38); PC-relative offset: + 0x102d9d0 (the pc) = 0x010041EC */
#define ADDRESS_OF_swvExt_Release_OFFSET_2 0xFFFD6824   /* was DAT_0102da3c (word at 0x0102DA3C); PC-relative offset: + 0x102d9dc (the pc) = 0x01004200 */
#define ADDRESS_OF_swvArchiveEntry_Read_OFFSET 0xFFFD6868   /* was DAT_0102da40 (word at 0x0102DA40); PC-relative offset: + 0x102d9e8 (the pc) = 0x01004250 */
#define ADDRESS_OF_swvBackground_GetColor_OFFSET 0xFFFFFE84   /* was DAT_0102dd10 (word at 0x0102DD10); PC-relative offset: + 0x102dc58 (the pc) = 0x0102DADC */
#define ADDRESS_OF_swvBackground_SetColor_OFFSET 0x0000011C   /* was DAT_0102dd14 (word at 0x0102DD14); PC-relative offset: + 0x102dc64 (the pc) = 0x0102DD80 */
#define ADDRESS_OF_swvBackground_GetImage_OFFSET 0xFFFFFF34   /* was DAT_0102dd18 (word at 0x0102DD18); PC-relative offset: + 0x102dc70 (the pc) = 0x0102DBA4 */
#define ADDRESS_OF_swvBackground_SetImage_OFFSET 0x00000204   /* was DAT_0102dd1c (word at 0x0102DD1C); PC-relative offset: + 0x102dc7c (the pc) = 0x0102DE80 */
#define ADDRESS_OF_swvBackground_GetImageModeX_OFFSET 0xFFFFFF88   /* was DAT_0102dd20 (word at 0x0102DD20); PC-relative offset: + 0x102dc88 (the pc) = 0x0102DC10 */
#define ADDRESS_OF_swvBackground_GetImageModeY_OFFSET 0xFFFFFF94   /* was DAT_0102dd24 (word at 0x0102DD24); PC-relative offset: + 0x102dc94 (the pc) = 0x0102DC28 */
#define ADDRESS_OF_swvBackground_GetCropX_OFFSET 0xFFFFFEAC   /* was DAT_0102dd28 (word at 0x0102DD28); PC-relative offset: + 0x102dca0 (the pc) = 0x0102DB4C */
#define ADDRESS_OF_swvBackground_GetCropY_OFFSET 0xFFFFFECC   /* was DAT_0102dd2c (word at 0x0102DD2C); PC-relative offset: + 0x102dcac (the pc) = 0x0102DB78 */
#define ADDRESS_OF_swvBackground_GetCropWidth_OFFSET 0xFFFFFE68   /* was DAT_0102dd30 (word at 0x0102DD30); PC-relative offset: + 0x102dcb8 (the pc) = 0x0102DB20 */
#define ADDRESS_OF_swvBackground_GetCropHeight_OFFSET 0xFFFFFE30   /* was DAT_0102dd34 (word at 0x0102DD34); PC-relative offset: + 0x102dcc4 (the pc) = 0x0102DAF4 */
#define ADDRESS_OF_swvBackground_IsColorClearEnabled_OFFSET 0x00000080   /* was DAT_0102dd38 (word at 0x0102DD38); PC-relative offset: + 0x102dcd0 (the pc) = 0x0102DD50 */
#define ADDRESS_OF_swvBackground_SetColorClearEnable_OFFSET 0x000000B8   /* was DAT_0102dd3c (word at 0x0102DD3C); PC-relative offset: + 0x102dcdc (the pc) = 0x0102DD94 */
#define ADDRESS_OF_swvBackground_IsDepthClearEnabled_OFFSET 0x00000080   /* was DAT_0102dd40 (word at 0x0102DD40); PC-relative offset: + 0x102dce8 (the pc) = 0x0102DD68 */
#define ADDRESS_OF_swvBackground_SetDepthClearEnable_OFFSET 0x00000170   /* was DAT_0102dd44 (word at 0x0102DD44); PC-relative offset: + 0x102dcf4 (the pc) = 0x0102DE64 */
#define ADDRESS_OF_swvBackground_SetImageMode_OFFSET 0x000001EC   /* was DAT_0102dd48 (word at 0x0102DD48); PC-relative offset: + 0x102dd00 (the pc) = 0x0102DEEC */
#define ADDRESS_OF_swvBackground_SetCrop_OFFSET 0x000000A4   /* was DAT_0102dd4c (word at 0x0102DD4C); PC-relative offset: + 0x102dd0c (the pc) = 0x0102DDB0 */
#define ADDRESS_OF_swvCamera_GetProjectionParams_OFFSET 0xFFFFFF04   /* was DAT_0102e19c (word at 0x0102E19C); PC-relative offset: + 0x102e168 (the pc) = 0x0102E06C */
#define ADDRESS_OF_swvCamera_GetProjectionTransform_OFFSET 0xFFFFFF68   /* was DAT_0102e1a0 (word at 0x0102E1A0); PC-relative offset: + 0x102e174 (the pc) = 0x0102E0DC */
#define ADDRESS_OF_swvCamera_SetGeneric_OFFSET 0x00000030   /* was DAT_0102e1a4 (word at 0x0102E1A4); PC-relative offset: + 0x102e180 (the pc) = 0x0102E1B0 */
#define ADDRESS_OF_swvCamera_SetParallel_OFFSET 0x000000A8   /* was DAT_0102e1a8 (word at 0x0102E1A8); PC-relative offset: + 0x102e18c (the pc) = 0x0102E234 */
#define ADDRESS_OF_swvCamera_SetPerspective_OFFSET 0x00000180   /* was DAT_0102e1ac (word at 0x0102E1AC); PC-relative offset: + 0x102e198 (the pc) = 0x0102E318 */
#define FLOAT_BELOW_180 0x4333FFFF   /* word at 0x010229EC; the largest float below 180.0 (179.99998) */
#define FLOAT_180 0x43340000   /* was DAT_0102e448 (word at 0x0102E448); the float 180.0 */
#define ADDRESS_OF_swvCompositingMode_GetAlphaThreshold_OFFSET 0xFFFFFF88   /* was DAT_0102e5d0 (word at 0x0102E5D0); PC-relative offset: + 0x102e524 (the pc) = 0x0102E4AC */
#define ADDRESS_OF_swvCompositingMode_SetAlphaThreshold_OFFSET 0x0000013C   /* was DAT_0102e5d4 (word at 0x0102E5D4); PC-relative offset: + 0x102e530 (the pc) = 0x0102E66C */
#define ADDRESS_OF_swvCompositingMode_GetBlending_OFFSET 0xFFFFFF88   /* was DAT_0102e5d8 (word at 0x0102E5D8); PC-relative offset: + 0x102e53c (the pc) = 0x0102E4C4 */
#define ADDRESS_OF_swvCompositingMode_SetBlending_OFFSET 0x000001DC   /* was DAT_0102e5dc (word at 0x0102E5DC); PC-relative offset: + 0x102e548 (the pc) = 0x0102E724 */
#define ADDRESS_OF_swvCompositingMode_IsColorWriteEnabled_OFFSET 0x000000D0   /* was DAT_0102e5e0 (word at 0x0102E5E0); PC-relative offset: + 0x102e554 (the pc) = 0x0102E624 */
#define ADDRESS_OF_swvCompositingMode_SetColorWriteEnable_OFFSET 0x00000234   /* was DAT_0102e5e4 (word at 0x0102E5E4); PC-relative offset: + 0x102e560 (the pc) = 0x0102E794 */
#define ADDRESS_OF_swvCompositingMode_IsAlphaWriteEnabled_OFFSET 0x000000A0   /* was DAT_0102e5e8 (word at 0x0102E5E8); PC-relative offset: + 0x102e56c (the pc) = 0x0102E60C */
#define ADDRESS_OF_swvCompositingMode_SetAlphaWriteEnable_OFFSET 0x00000190   /* was DAT_0102e5ec (word at 0x0102E5EC); PC-relative offset: + 0x102e578 (the pc) = 0x0102E708 */
#define ADDRESS_OF_swvCompositingMode_IsDepthWriteEnabled_OFFSET 0x000000D0   /* was DAT_0102e5f0 (word at 0x0102E5F0); PC-relative offset: + 0x102e584 (the pc) = 0x0102E654 */
#define ADDRESS_OF_swvCompositingMode_SetDepthWriteEnable_OFFSET 0x000002B4   /* was DAT_0102e5f4 (word at 0x0102E5F4); PC-relative offset: + 0x102e590 (the pc) = 0x0102E844 */
#define ADDRESS_OF_swvCompositingMode_IsDepthTestEnabled_OFFSET 0x000000A0   /* was DAT_0102e5f8 (word at 0x0102E5F8); PC-relative offset: + 0x102e59c (the pc) = 0x0102E63C */
#define ADDRESS_OF_swvCompositingMode_SetDepthTestEnable_OFFSET 0x00000280   /* was DAT_0102e5fc (word at 0x0102E5FC); PC-relative offset: + 0x102e5a8 (the pc) = 0x0102E828 */
#define ADDRESS_OF_swvCompositingMode_GetDepthOffsetFactor_OFFSET 0xFFFFFF28   /* was DAT_0102e600 (word at 0x0102E600); PC-relative offset: + 0x102e5b4 (the pc) = 0x0102E4DC */
#define ADDRESS_OF_swvCompositingMode_GetDepthOffsetUnits_OFFSET 0xFFFFFF34   /* was DAT_0102e604 (word at 0x0102E604); PC-relative offset: + 0x102e5c0 (the pc) = 0x0102E4F4 */
#define ADDRESS_OF_swvCompositingMode_SetDepthOffset_OFFSET 0x000001E4   /* was DAT_0102e608 (word at 0x0102E608); PC-relative offset: + 0x102e5cc (the pc) = 0x0102E7B0 */
#define DATA_AT_01040A04_OFFSET 0x00012184   /* zlib's crc_table (crc32); was DAT_0102e964 (word at 0x0102E964); PC-relative offset: + 0x102e880 (the pc) = 0x01040A04 */
#define ADDRESS_OF_swvFog_GetColor_OFFSET 0xFFFFFF6C   /* was DAT_0102eb38 (word at 0x0102EB38); PC-relative offset: + 0x102ead4 (the pc) = 0x0102EA40 */
#define ADDRESS_OF_swvFog_SetColor_OFFSET 0x0000007C   /* was DAT_0102eb3c (word at 0x0102EB3C); PC-relative offset: + 0x102eae0 (the pc) = 0x0102EB5C */
#define ADDRESS_OF_swvFog_GetDensity_OFFSET 0xFFFFFF70   /* was DAT_0102eb40 (word at 0x0102EB40); PC-relative offset: + 0x102eaec (the pc) = 0x0102EA5C */
#define ADDRESS_OF_swvFog_SetDensity_OFFSET 0x0000007C   /* was DAT_0102eb44 (word at 0x0102EB44); PC-relative offset: + 0x102eaf8 (the pc) = 0x0102EB74 */
#define ADDRESS_OF_swvFog_GetMode_OFFSET 0xFFFFFF88   /* was DAT_0102eb48 (word at 0x0102EB48); PC-relative offset: + 0x102eb04 (the pc) = 0x0102EA8C */
#define ADDRESS_OF_swvFog_SetMode_OFFSET 0x00000168   /* was DAT_0102eb4c (word at 0x0102EB4C); PC-relative offset: + 0x102eb10 (the pc) = 0x0102EC78 */
#define ADDRESS_OF_swvFog_GetNearDistance_OFFSET 0xFFFFFF88   /* was DAT_0102eb50 (word at 0x0102EB50); PC-relative offset: + 0x102eb1c (the pc) = 0x0102EAA4 */
#define ADDRESS_OF_swvFog_GetFarDistance_OFFSET 0xFFFFFF4C   /* was DAT_0102eb54 (word at 0x0102EB54); PC-relative offset: + 0x102eb28 (the pc) = 0x0102EA74 */
#define ADDRESS_OF_swvFog_SetLinear_OFFSET 0x000000C4   /* was DAT_0102eb58 (word at 0x0102EB58); PC-relative offset: + 0x102eb34 (the pc) = 0x0102EBF8 */
#define INTEGER_MINUS_1 0xFFFFFFFF   /* was DAT_0102edac (word at 0x0102EDAC); integer -1 */
#define WORD_HEXADECIMAL_7FFFFFFF 0x7FFFFFFF   /* was DAT_0102edb0 (word at 0x0102EDB0); value 0x7FFFFFFF (2147483647) */
#define WORD_HEXADECIMAL_0001921F 0x0001921F   /* was DAT_0102ee80 (word at 0x0102EE80); value 0x0001921F (102943) */
#define WORD_HEXADECIMAL_FFFE6DE1 0xFFFE6DE1   /* was DAT_0102ee84 (word at 0x0102EE84); value 0xFFFE6DE1 (-102943) */
#define INTEGER_47976 0x0000BB68   /* was DAT_0102f06c (word at 0x0102F06C); integer 47976 */
#define WORD_HEXADECIMAL_00B504F3 0x00B504F3   /* was DAT_0102f23c (word at 0x0102F23C); value 0x00B504F3 (11863283) */
#define FLOAT_88 0x42B00000   /* was DAT_0102f3b4 (word at 0x0102F3B4); the float 88.0 */
#define FLOAT_MINUS_88 0xC2B00000   /* was DAT_0102f3b8 (word at 0x0102F3B8); the float -88.0 */
#define WORD_HEXADECIMAL_4272759C 0x4272759C   /* was DAT_0102f3c4 (word at 0x0102F3C4); value 0x4272759C (1114797468) */
#define WORD_HEXADECIMAL_4AB73041 0x4AB73041   /* was DAT_0102f3c8 (word at 0x0102F3C8); value 0x4AB73041 (1253519425) */
#define WORD_HEXADECIMAL_46EC9DF2 0x46EC9DF2   /* was DAT_0102f3d4 (word at 0x0102F3D4); value 0x46EC9DF2 (1189912050) */
#define WORD_HEXADECIMAL_49FDF403 0x49FDF403   /* was DAT_0102f3d8 (word at 0x0102F3D8); value 0x49FDF403 (1241379843) */
#define WORD_HEXADECIMAL_3FB504F3 0x3FB504F3   /* was DAT_0102f3dc (word at 0x0102F3DC); value 0x3FB504F3 (1068827891) */
#define WORD_HEXADECIMAL_5F374800 0x5F374800   /* was DAT_0102f45c (word at 0x0102F45C); value 0x5F374800 (1597458432) */
#define DATA_AT_01040194_OFFSET 0x00010D0C   /* the reciprocal table, [i] floor(2^30 / i) (swv_ReciprocalShifted); was DAT_0102f50c (word at 0x0102F50C); PC-relative offset: + 0x102f488 (the pc) = 0x01040194 */
#define ADDRESS_OF_FUNCTION_0100eac8_OFFSET 0xFFFDF5A0   /* was DAT_0102f710 (word at 0x0102F710); PC-relative offset: + 0x102f528 (the pc) = 0x0100EAC8 */
#define ADDRESS_OF_FUNCTION_0100e96c_OFFSET 0xFFFDF434   /* was DAT_0102f714 (word at 0x0102F714); PC-relative offset: + 0x102f538 (the pc) = 0x0100E96C */
#define ADDRESS_OF_FUNCTION_0100e700_OFFSET 0xFFFDF1B4   /* was DAT_0102f718 (word at 0x0102F718); PC-relative offset: + 0x102f54c (the pc) = 0x0100E700 */
#define ADDRESS_OF_FUNCTION_0100e724_OFFSET 0xFFFDF1C4   /* was DAT_0102f71c (word at 0x0102F71C); PC-relative offset: + 0x102f560 (the pc) = 0x0100E724 */
#define ADDRESS_OF_FUNCTION_0100ec1c_OFFSET 0xFFFDF6A8   /* was DAT_0102f720 (word at 0x0102F720); PC-relative offset: + 0x102f574 (the pc) = 0x0100EC1C */
#define ADDRESS_OF_FUNCTION_0100e990_OFFSET 0xFFFDF408   /* was DAT_0102f724 (word at 0x0102F724); PC-relative offset: + 0x102f588 (the pc) = 0x0100E990 */
#define ADDRESS_OF_FUNCTION_0100eaec_OFFSET 0xFFFDF550   /* was DAT_0102f728 (word at 0x0102F728); PC-relative offset: + 0x102f59c (the pc) = 0x0100EAEC */
#define ADDRESS_OF_FUNCTION_0100eb58_OFFSET 0xFFFDF5A8   /* was DAT_0102f72c (word at 0x0102F72C); PC-relative offset: + 0x102f5b0 (the pc) = 0x0100EB58 */
#define ADDRESS_OF_FUNCTION_0100e7ec_OFFSET 0xFFFDF228   /* was DAT_0102f730 (word at 0x0102F730); PC-relative offset: + 0x102f5c4 (the pc) = 0x0100E7EC */
#define ADDRESS_OF_FUNCTION_0100e5b0_OFFSET 0xFFFDEFD8   /* was DAT_0102f734 (word at 0x0102F734); PC-relative offset: + 0x102f5d8 (the pc) = 0x0100E5B0 */
#define ADDRESS_OF_FUNCTION_0100ea80_OFFSET 0xFFFDF494   /* was DAT_0102f738 (word at 0x0102F738); PC-relative offset: + 0x102f5ec (the pc) = 0x0100EA80 */
#define ADDRESS_OF_FUNCTION_0100eb7c_OFFSET 0xFFFDF57C   /* was DAT_0102f73c (word at 0x0102F73C); PC-relative offset: + 0x102f600 (the pc) = 0x0100EB7C */
#define ADDRESS_OF_FUNCTION_0100e5d4_OFFSET 0xFFFDEFC0   /* was DAT_0102f740 (word at 0x0102F740); PC-relative offset: + 0x102f614 (the pc) = 0x0100E5D4 */
#define ADDRESS_OF_FUNCTION_0100eb10_OFFSET 0xFFFDF4E8   /* was DAT_0102f744 (word at 0x0102F744); PC-relative offset: + 0x102f628 (the pc) = 0x0100EB10 */
#define ADDRESS_OF_FUNCTION_0100e924_OFFSET 0xFFFDF2E8   /* was DAT_0102f748 (word at 0x0102F748); PC-relative offset: + 0x102f63c (the pc) = 0x0100E924 */
#define ADDRESS_OF_swvRayIntersection_New_OFFSET 0xFFFDF364   /* was DAT_0102f74c (word at 0x0102F74C); PC-relative offset: + 0x102f650 (the pc) = 0x0100E9B4 */
#define ADDRESS_OF_FUNCTION_0100e810_OFFSET 0xFFFDF1AC   /* was DAT_0102f750 (word at 0x0102F750); PC-relative offset: + 0x102f664 (the pc) = 0x0100E810 */
#define ADDRESS_OF_FUNCTION_0100ec40_OFFSET 0xFFFDF5C8   /* was DAT_0102f754 (word at 0x0102F754); PC-relative offset: + 0x102f678 (the pc) = 0x0100EC40 */
#define ADDRESS_OF_FUNCTION_0100e6b8_OFFSET 0xFFFDF02C   /* was DAT_0102f758 (word at 0x0102F758); PC-relative offset: + 0x102f68c (the pc) = 0x0100E6B8 */
#define ADDRESS_OF_FUNCTION_0100e6dc_OFFSET 0xFFFDF03C   /* was DAT_0102f75c (word at 0x0102F75C); PC-relative offset: + 0x102f6a0 (the pc) = 0x0100E6DC */
#define ADDRESS_OF_FUNCTION_0100eaa4_OFFSET 0xFFFDF3F0   /* was DAT_0102f760 (word at 0x0102F760); PC-relative offset: + 0x102f6b4 (the pc) = 0x0100EAA4 */
#define ADDRESS_OF_FUNCTION_0100e900_OFFSET 0xFFFDF238   /* was DAT_0102f764 (word at 0x0102F764); PC-relative offset: + 0x102f6c8 (the pc) = 0x0100E900 */
#define ADDRESS_OF_FUNCTION_0100e948_OFFSET 0xFFFDF26C   /* was DAT_0102f768 (word at 0x0102F768); PC-relative offset: + 0x102f6dc (the pc) = 0x0100E948 */
#define ADDRESS_OF_FUNCTION_0100ebf8_OFFSET 0xFFFDF508   /* was DAT_0102f76c (word at 0x0102F76C); PC-relative offset: + 0x102f6f0 (the pc) = 0x0100EBF8 */
#define ADDRESS_OF_swvExternalReference_New_OFFSET 0xFFFDF430   /* was DAT_0102f770 (word at 0x0102F770); PC-relative offset: + 0x102f704 (the pc) = 0x0100EB34 */
#define ADDRESS_OF_FUNCTION_0100e798_OFFSET 0xFFFDF010   /* was DAT_0102f7a4 (word at 0x0102F7A4); PC-relative offset: + 0x102f788 (the pc) = 0x0100E798 */
#define ADDRESS_OF_FUNCTION_0100e63c_OFFSET 0xFFFDEEA4   /* was DAT_0102f7a8 (word at 0x0102F7A8); PC-relative offset: + 0x102f798 (the pc) = 0x0100E63C */
#define ADDRESS_OF_swvGraphics3D_GetTargetWidth_OFFSET 0xFFFFFFDC   /* was DAT_0102fb24 (word at 0x0102FB24); PC-relative offset: + 0x102fa3c (the pc) = 0x0102FA18 */
#define ADDRESS_OF_swvGraphics3D_GetTargetHeight_OFFSET 0xFFFFFF88   /* was DAT_0102fb28 (word at 0x0102FB28); PC-relative offset: + 0x102fa48 (the pc) = 0x0102F9D0 */
#define ADDRESS_OF_swvGraphics3D_GetTargetPitch_OFFSET 0xFFFFFF94   /* was DAT_0102fb2c (word at 0x0102FB2C); PC-relative offset: + 0x102fa54 (the pc) = 0x0102F9E8 */
#define ADDRESS_OF_swvGraphics3D_GetTargetPixels_OFFSET 0xFFFFFFA0   /* was DAT_0102fb30 (word at 0x0102FB30); PC-relative offset: + 0x102fa60 (the pc) = 0x0102FA00 */
#define ADDRESS_OF_swvGraphics3D_BindBitmap_OFFSET 0x00000368   /* was DAT_0102fb34 (word at 0x0102FB34); PC-relative offset: + 0x102fa6c (the pc) = 0x0102FDD4 */
#define ADDRESS_OF_IGraphics3D_BindTarget_OFFSET 0x000004C0   /* was DAT_0102fb38 (word at 0x0102FB38); PC-relative offset: + 0x102fa78 (the pc) = 0x0102FF38 */
#define ADDRESS_OF_swvGraphics3D_BindImage_OFFSET 0x000003C8   /* was DAT_0102fb3c (word at 0x0102FB3C); PC-relative offset: + 0x102fa84 (the pc) = 0x0102FE4C */
#define ADDRESS_OF_swvGraphics3D_SetTargetPixels_OFFSET 0x00000780   /* was DAT_0102fb40 (word at 0x0102FB40); PC-relative offset: + 0x102fa90 (the pc) = 0x01030210 */
#define ADDRESS_OF_swvGraphics3D_SetTargetHints_OFFSET 0x00000608   /* was DAT_0102fb44 (word at 0x0102FB44); PC-relative offset: + 0x102fa9c (the pc) = 0x010300A4 */
#define ADDRESS_OF_swvGraphics3D_SetViewport_OFFSET 0x000006F0   /* was DAT_0102fb48 (word at 0x0102FB48); PC-relative offset: + 0x102faa8 (the pc) = 0x01030198 */
#define ADDRESS_OF_swvGraphics3D_SetDepthRange_OFFSET 0x00000504   /* was DAT_0102fb4c (word at 0x0102FB4C); PC-relative offset: + 0x102fab4 (the pc) = 0x0102FFB8 */
#define ADDRESS_OF_swvGraphics3D_Clear_OFFSET 0xFFFFFDD8   /* was DAT_0102fb50 (word at 0x0102FB50); PC-relative offset: + 0x102fac0 (the pc) = 0x0102F898 */
#define ADDRESS_OF_swvGraphics3D_RenderSubmesh_OFFSET 0x00000140   /* was DAT_0102fb54 (word at 0x0102FB54); PC-relative offset: + 0x102facc (the pc) = 0x0102FC0C */
#define ADDRESS_OF_swvGraphics3D_RenderNode_OFFSET 0x0000009C   /* was DAT_0102fb58 (word at 0x0102FB58); PC-relative offset: + 0x102fad8 (the pc) = 0x0102FB74 */
#define ADDRESS_OF_swvGraphics3D_RenderWorld_OFFSET 0x00000214   /* was DAT_0102fb5c (word at 0x0102FB5C); PC-relative offset: + 0x102fae4 (the pc) = 0x0102FCF8 */
#define ADDRESS_OF_swvGraphics3D_SetCamera_OFFSET 0x000003C8   /* was DAT_0102fb60 (word at 0x0102FB60); PC-relative offset: + 0x102faf0 (the pc) = 0x0102FEB8 */
#define ADDRESS_OF_swvGraphics3D_SetLight_OFFSET 0x00000614   /* was DAT_0102fb64 (word at 0x0102FB64); PC-relative offset: + 0x102fafc (the pc) = 0x01030110 */
#define ADDRESS_OF_swvGraphics3D_AddLight_OFFSET 0xFFFFFCF0   /* was DAT_0102fb68 (word at 0x0102FB68); PC-relative offset: + 0x102fb08 (the pc) = 0x0102F7F8 */
#define ADDRESS_OF_swvGraphics3D_ResetLights_OFFSET 0x00000268   /* was DAT_0102fb6c (word at 0x0102FB6C); PC-relative offset: + 0x102fb14 (the pc) = 0x0102FD7C */
#define ADDRESS_OF_swvGraphics3D_GetProperty_OFFSET 0xFFFFFE40   /* was DAT_0102fb70 (word at 0x0102FB70); PC-relative offset: + 0x102fb20 (the pc) = 0x0102F960 */
#define ADDRESS_OF_swvGroup_GetChildCount_OFFSET 0xFFFFFFC8   /* was DAT_010303d8 (word at 0x010303D8); PC-relative offset: + 0x1030398 (the pc) = 0x01030360 */
#define ADDRESS_OF_swvGroup_GetChild_OFFSET 0xFFFFFF48   /* was DAT_010303dc (word at 0x010303DC); PC-relative offset: + 0x10303a4 (the pc) = 0x010302EC */
#define ADDRESS_OF_swvGroup_AddChild_OFFSET 0xFFFFFE70   /* was DAT_010303e0 (word at 0x010303E0); PC-relative offset: + 0x10303b0 (the pc) = 0x01030220 */
#define ADDRESS_OF_swvGroup_RemoveChild_OFFSET 0x000001FC   /* was DAT_010303e4 (word at 0x010303E4); PC-relative offset: + 0x10303bc (the pc) = 0x010305B8 */
#define ADDRESS_OF_swvGroup_PickRay_OFFSET 0x000000F8   /* was DAT_010303e8 (word at 0x010303E8); PC-relative offset: + 0x10303c8 (the pc) = 0x010304C0 (swvGroup_PickRay) */
#define ADDRESS_OF_swvGroup_PickCamera_OFFSET 0x0000001C   /* was DAT_010303ec (word at 0x010303EC); PC-relative offset: + 0x10303d4 (the pc) = 0x010303F0 (swvGroup_PickCamera) */
#define ADDRESS_OF_swvImage2D_InitFromPixels_OFFSET 0x000000B8   /* was DAT_01030c24 (word at 0x01030C24); PC-relative offset: + 0x1030b9c (the pc) = 0x01030C54 */
#define ADDRESS_OF_swvImage2D_InitFromPalette_OFFSET 0x00000214   /* was DAT_01030c28 (word at 0x01030C28); PC-relative offset: + 0x1030ba8 (the pc) = 0x01030DBC */
#define ADDRESS_OF_swvImage2D_InitEmpty_OFFSET 0x00000160   /* was DAT_01030c2c (word at 0x01030C2C); PC-relative offset: + 0x1030bb4 (the pc) = 0x01030D14 */
#define ADDRESS_OF_swvImage2D_InitEmptyEx_OFFSET 0x000002D8   /* was DAT_01030c30 (word at 0x01030C30); PC-relative offset: + 0x1030bc0 (the pc) = 0x01030E98 */
#define ADDRESS_OF_swvImage2D_GetFormat_OFFSET 0xFFFFFF00   /* was DAT_01030c34 (word at 0x01030C34); PC-relative offset: + 0x1030bcc (the pc) = 0x01030ACC */
#define ADDRESS_OF_swvImage2D_GetWidth_OFFSET 0xFFFFFF80   /* was DAT_01030c38 (word at 0x01030C38); PC-relative offset: + 0x1030bd8 (the pc) = 0x01030B58 */
#define ADDRESS_OF_swvImage2D_GetHeight_OFFSET 0xFFFFFF00   /* was DAT_01030c3c (word at 0x01030C3C); PC-relative offset: + 0x1030be4 (the pc) = 0x01030AE4 */
#define ADDRESS_OF_swvImage2D_GetPixels_OFFSET 0xFFFFFF48   /* was DAT_01030c40 (word at 0x01030C40); PC-relative offset: + 0x1030bf0 (the pc) = 0x01030B38 */
#define ADDRESS_OF_swvImage2D_GetPalette_OFFSET 0xFFFFFF14   /* was DAT_01030c44 (word at 0x01030C44); PC-relative offset: + 0x1030bfc (the pc) = 0x01030B10 */
#define ADDRESS_OF_swvImage2D_GetAlphaPlane_OFFSET 0xFFFFFEA4   /* was DAT_01030c48 (word at 0x01030C48); PC-relative offset: + 0x1030c08 (the pc) = 0x01030AAC */
#define ADDRESS_OF_swvImage2D_IsMutable_OFFSET 0x00000334   /* was DAT_01030c4c (word at 0x01030C4C); PC-relative offset: + 0x1030c14 (the pc) = 0x01030F48 */
#define ADDRESS_OF_swvImage2D_Set_OFFSET 0x00000340   /* was DAT_01030c50 (word at 0x01030C50); PC-relative offset: + 0x1030c20 (the pc) = 0x01030F60 */
#define STRING_1_DOT_1_DOT_4_OFFSET 0x0000EFA8   /* was DAT_010311b4 (word at 0x010311B4); PC-relative offset: + 0x10310a4 (the pc) = 0x0104004C */
#define ZCALLOC_OFFSET 0x0000C2D4   /* was DAT_010311b8 (word at 0x010311B8); PC-relative offset: + 0x10310e4 (the pc) = 0x0103D3B8, zcalloc: inflateInit2_'s default z->zalloc */
#define ZCFREE_OFFSET 0x0000C2C4   /* was DAT_010311bc (word at 0x010311BC); PC-relative offset: + 0x10310fc (the pc) = 0x0103D3C0, zcfree: inflateInit2_'s default z->zfree */
#define ADDRESS_OF_adler32_OFFSET 0xFFFFBB10   /* was DAT_010311c0 (word at 0x010311C0); PC-relative offset: + 0x1031184 (the pc) = 0x0102CC94 */
#define STRING_INVALID_BLOCK_TYPE_OFFSET 0x0000FB14   /* was DAT_01031ac8 (word at 0x01031AC8); PC-relative offset: + 0x103133c (the pc) = 0x01040E50 */
#define STRING_INVALID_STORED_BLOCK_LENGTHS_OFFSET 0x0000FA50   /* was DAT_01031acc (word at 0x01031ACC); PC-relative offset: + 0x1031414 (the pc) = 0x01040E64 */
#define STRING_TOO_MANY_LENGTH_OR_DISTANCE_SYMBOLS_OFFSET 0x0000F8A8   /* was DAT_01031ad0 (word at 0x01031AD0); PC-relative offset: + 0x10315dc (the pc) = 0x01040E84 */
#define DATA_AT_01040E04_OFFSET 0x0000F7D0   /* zlib's border[19] (infblock.c); was DAT_01031ad4 (word at 0x01031AD4); PC-relative offset: + 0x1031634 (the pc) = 0x01040E04 */
#define DATA_AT_010425CC_OFFSET 0x00010E80   /* was DAT_01031ad8 (word at 0x01031AD8); PC-relative offset: + 0x103174c (the pc) = 0x010425CC */
#define DATA_AT_010425CC_OFFSET_2 0x00010DF4   /* was DAT_01031adc (word at 0x01031ADC); PC-relative offset: + 0x10317d8 (the pc) = 0x010425CC */
#define STRING_INVALID_BIT_LENGTH_REPEAT_OFFSET 0x0000F674   /* was DAT_01031ae0 (word at 0x01031AE0); PC-relative offset: + 0x1031834 (the pc) = 0x01040EA8 */
#define DATA_AT_010425CC_OFFSET_3 0x000107DC   /* was DAT_01032234 (word at 0x01032234); PC-relative offset: + 0x1031df0 (the pc) = 0x010425CC */
#define STRING_INVALID_LITERAL_SLASH_LENGTH_CODE_OFFSET 0x00010908   /* was DAT_01032238 (word at 0x01032238); PC-relative offset: + 0x1031e60 (the pc) = 0x01042768 */
#define DATA_AT_010425CC_OFFSET_4 0x00010704   /* was DAT_0103223c (word at 0x0103223C); PC-relative offset: + 0x1031ec8 (the pc) = 0x010425CC */
#define DATA_AT_010425CC_OFFSET_5 0x0001069C   /* was DAT_01032240 (word at 0x01032240); PC-relative offset: + 0x1031f30 (the pc) = 0x010425CC */
#define STRING_INVALID_DISTANCE_CODE_OFFSET 0x000107EC   /* was DAT_01032244 (word at 0x01032244); PC-relative offset: + 0x1031f98 (the pc) = 0x01042784 */
#define DATA_AT_010425CC_OFFSET_6 0x000105F4   /* was DAT_01032248 (word at 0x01032248); PC-relative offset: + 0x1031fd8 (the pc) = 0x010425CC */
#define DATA_AT_010425CC_OFFSET_7 0x000102D8   /* zlib's inflate_mask[17] (infutil.c); was DAT_01032648 (word at 0x01032648); PC-relative offset: + 0x10322f4 (the pc) = 0x010425CC */
#define DATA_AT_010425CC_OFFSET_8 0x00010290   /* zlib's inflate_mask[17] (infutil.c); was DAT_0103264c (word at 0x0103264C); PC-relative offset: + 0x103233c (the pc) = 0x010425CC */
#define STRING_INVALID_DISTANCE_CODE_OFFSET_2 0x000102FC   /* was DAT_01032650 (word at 0x01032650); PC-relative offset: + 0x10324b8 (the pc) = 0x010427B4 */
#define STRING_INVALID_LITERAL_SLASH_LENGTH_CODE_OFFSET_2 0x000101D0   /* was DAT_01032654 (word at 0x01032654); PC-relative offset: + 0x10325fc (the pc) = 0x010427CC */
#define STRING_OVERSUBSCRIBED_DYNAMIC_BIT_LENGTHS_TREE_OFFSET 0x0000FCC8   /* was DAT_01032850 (word at 0x01032850); PC-relative offset: + 0x1032814 (the pc) = 0x010424DC */
#define STRING_INCOMPLETE_DYNAMIC_BIT_LENGTHS_TREE_OFFSET 0x0000FCD4   /* was DAT_01032854 (word at 0x01032854); PC-relative offset: + 0x1032830 (the pc) = 0x01042504 */
#define DATA_AT_01041270_OFFSET 0x0000E9B4   /* zlib's cplext (the length extra bits, 112 invalid); was DAT_01032a00 (word at 0x01032A00); PC-relative offset: + 0x10328bc (the pc) = 0x01041270 */
#define DATA_AT_010411F4_OFFSET 0x0000E930   /* zlib's cplens (inftrees.c: the length bases, 31 words); was DAT_01032a04 (word at 0x01032A04); PC-relative offset: + 0x10328c4 (the pc) = 0x010411F4 */
#define STRING_OVERSUBSCRIBED_LITERAL_SLASH_LENGTH_TREE_OFFSET 0x0000FC28   /* was DAT_01032a0c (word at 0x01032A0C); PC-relative offset: + 0x1032900 (the pc) = 0x01042528 */
#define STRING_INCOMPLETE_LITERAL_SLASH_LENGTH_TREE_OFFSET 0x0000FC34   /* was DAT_01032a10 (word at 0x01032A10); PC-relative offset: + 0x1032918 (the pc) = 0x0104254C */
#define DATA_AT_01041364_OFFSET 0x0000EA14   /* zlib's cpdext (the distance extra bits); was DAT_01032a14 (word at 0x01032A14); PC-relative offset: + 0x1032950 (the pc) = 0x01041364 */
#define DATA_AT_010412EC_OFFSET 0x0000E988   /* zlib's cpdist (the distance bases, 30 words); was DAT_01032a18 (word at 0x01032A18); PC-relative offset: + 0x1032964 (the pc) = 0x010412EC */
#define STRING_OVERSUBSCRIBED_DISTANCE_TREE_OFFSET 0x0000FBCC   /* was DAT_01032a1c (word at 0x01032A1C); PC-relative offset: + 0x10329a0 (the pc) = 0x0104256C */
#define STRING_INCOMPLETE_DISTANCE_TREE_OFFSET 0x0000FBD8   /* was DAT_01032a20 (word at 0x01032A20); PC-relative offset: + 0x10329b4 (the pc) = 0x0104258C */
#define STRING_EMPTY_DISTANCE_TREE_WITH_LENGTHS_OFFSET 0x0000FBE0   /* was DAT_01032a24 (word at 0x01032A24); PC-relative offset: + 0x10329c8 (the pc) = 0x010425A8 */
#define DATA_AT_010413DC_OFFSET 0x0000E998   /* zlib's fixed_tl (inffixed.h, 512 inflate_huft); was DAT_01032a58 (word at 0x01032A58); PC-relative offset: + 0x1032a44 (the pc) = 0x010413DC */
#define DATA_AT_010423DC_OFFSET 0x0000F98C   /* zlib's fixed_td (inffixed.h, 32 inflate_huft); was DAT_01032a5c (word at 0x01032A5C); PC-relative offset: + 0x1032a50 (the pc) = 0x010423DC */
#define ADDRESS_OF_swvKeyframeSequence_Init_OFFSET 0x00000068   /* was DAT_01032b54 (word at 0x01032B54); PC-relative offset: + 0x1032b08 (the pc) = 0x01032B70 */
#define ADDRESS_OF_swvKeyframeSequence_GetDuration_OFFSET 0xFFFFFFAC   /* was DAT_01032b58 (word at 0x01032B58); PC-relative offset: + 0x1032b14 (the pc) = 0x01032AC0 */
#define ADDRESS_OF_swvKeyframeSequence_SetDuration_OFFSET 0x000000F0   /* was DAT_01032b5c (word at 0x01032B5C); PC-relative offset: + 0x1032b20 (the pc) = 0x01032C10 */
#define ADDRESS_OF_swvKeyframeSequence_GetRepeatMode_OFFSET 0xFFFFFFAC   /* was DAT_01032b60 (word at 0x01032B60); PC-relative offset: + 0x1032b2c (the pc) = 0x01032AD8 */
#define ADDRESS_OF_swvKeyframeSequence_SetRepeatMode_OFFSET 0x000001E8   /* was DAT_01032b64 (word at 0x01032B64); PC-relative offset: + 0x1032b38 (the pc) = 0x01032D20 */
#define ADDRESS_OF_swvKeyframeSequence_SetKeyframe_OFFSET 0x00000140   /* was DAT_01032b68 (word at 0x01032B68); PC-relative offset: + 0x1032b44 (the pc) = 0x01032C84 */
#define ADDRESS_OF_swvKeyframeSequence_SetValidRange_OFFSET 0x00000240   /* was DAT_01032b6c (word at 0x01032B6C); PC-relative offset: + 0x1032b50 (the pc) = 0x01032D90 */
#define ADDRESS_OF_swvLight_GetMode_OFFSET 0xFFFFFF88   /* was DAT_01032fd4 (word at 0x01032FD4); PC-relative offset: + 0x1032f34 (the pc) = 0x01032EBC */
#define ADDRESS_OF_swvLight_SetMode_OFFSET 0x00000234   /* was DAT_01032fd8 (word at 0x01032FD8); PC-relative offset: + 0x1032f40 (the pc) = 0x01033174 */
#define ADDRESS_OF_swvLight_GetColor_OFFSET 0xFFFFFF0C   /* was DAT_01032fdc (word at 0x01032FDC); PC-relative offset: + 0x1032f4c (the pc) = 0x01032E58 */
#define ADDRESS_OF_swvLight_SetColor_OFFSET 0x000001A0   /* was DAT_01032fe0 (word at 0x01032FE0); PC-relative offset: + 0x1032f58 (the pc) = 0x010330F8 */
#define ADDRESS_OF_swvLight_GetIntensity_OFFSET 0xFFFFFF28   /* was DAT_01032fe4 (word at 0x01032FE4); PC-relative offset: + 0x1032f64 (the pc) = 0x01032E8C */
#define ADDRESS_OF_swvLight_SetIntensity_OFFSET 0x00000198   /* was DAT_01032fe8 (word at 0x01032FE8); PC-relative offset: + 0x1032f70 (the pc) = 0x01033108 */
#define ADDRESS_OF_swvLight_GetSpotAngle_OFFSET 0xFFFFFF70   /* was DAT_01032fec (word at 0x01032FEC); PC-relative offset: + 0x1032f7c (the pc) = 0x01032EEC */
#define ADDRESS_OF_swvLight_SetSpotAngle_OFFSET 0x00000264   /* was DAT_01032ff0 (word at 0x01032FF0); PC-relative offset: + 0x1032f88 (the pc) = 0x010331EC */
#define ADDRESS_OF_swvLight_GetSpotExponent_OFFSET 0xFFFFFF70   /* was DAT_01032ff4 (word at 0x01032FF4); PC-relative offset: + 0x1032f94 (the pc) = 0x01032F04 */
#define ADDRESS_OF_swvLight_SetSpotExponent_OFFSET 0x000002F4   /* was DAT_01032ff8 (word at 0x01032FF8); PC-relative offset: + 0x1032fa0 (the pc) = 0x01033294 */
#define ADDRESS_OF_swvLight_GetConstantAttenuation_OFFSET 0xFFFFFEC8   /* was DAT_01032ffc (word at 0x01032FFC); PC-relative offset: + 0x1032fac (the pc) = 0x01032E74 */
#define ADDRESS_OF_swvLight_GetLinearAttenuation_OFFSET 0xFFFFFEEC   /* was DAT_01033000 (word at 0x01033000); PC-relative offset: + 0x1032fb8 (the pc) = 0x01032EA4 */
#define ADDRESS_OF_swvLight_GetQuadraticAttenuation_OFFSET 0xFFFFFF10   /* was DAT_01033004 (word at 0x01033004); PC-relative offset: + 0x1032fc4 (the pc) = 0x01032ED4 */
#define ADDRESS_OF_swvLight_SetAttenuation_OFFSET 0x0000003C   /* was DAT_01033008 (word at 0x01033008); PC-relative offset: + 0x1032fd0 (the pc) = 0x0103300C */
#define ADDRESS_OF_swvLoader_LoadBuffer_OFFSET 0x000062B8   /* was DAT_01033798 (word at 0x01033798); PC-relative offset: + 0x1033770 (the pc) = 0x01039A28 */
#define ADDRESS_OF_swvLoader_Load_OFFSET 0x00006330   /* was DAT_0103379c (word at 0x0103379C); PC-relative offset: + 0x103377c (the pc) = 0x01039AAC */
#define ADDRESS_OF_swvLoader_GetObjectCount_OFFSET 0x00006288   /* was DAT_010337a0 (word at 0x010337A0); PC-relative offset: + 0x1033788 (the pc) = 0x01039A10 */
#define ADDRESS_OF_swvLoader_GetObject_OFFSET 0x00006230   /* was DAT_010337a4 (word at 0x010337A4); PC-relative offset: + 0x1033794 (the pc) = 0x010399C4 */
#define ADDRESS_OF_swvMaterial_GetShininess_OFFSET 0xFFFFFFD0   /* was DAT_01033b1c (word at 0x01033B1C); PC-relative offset: + 0x1033adc (the pc) = 0x01033AAC */
#define ADDRESS_OF_swvMaterial_SetShininess_OFFSET 0x000000CC   /* was DAT_01033b20 (word at 0x01033B20); PC-relative offset: + 0x1033ae8 (the pc) = 0x01033BB4 */
#define ADDRESS_OF_swvMaterial_IsVertexColorTrackingEnabled_OFFSET 0x00000040   /* was DAT_01033b24 (word at 0x01033B24); PC-relative offset: + 0x1033af4 (the pc) = 0x01033B34 */
#define ADDRESS_OF_swvMaterial_SetVertexColorTrackingEnable_OFFSET 0x00000150   /* was DAT_01033b28 (word at 0x01033B28); PC-relative offset: + 0x1033b00 (the pc) = 0x01033C50 */
#define ADDRESS_OF_swvMaterial_GetColor_OFFSET 0xFFFFFF18   /* was DAT_01033b2c (word at 0x01033B2C); PC-relative offset: + 0x1033b0c (the pc) = 0x01033A24 */
#define ADDRESS_OF_swvMaterial_SetColor_OFFSET 0x00000034   /* was DAT_01033b30 (word at 0x01033B30); PC-relative offset: + 0x1033b18 (the pc) = 0x01033B4C */
#define ADDRESS_OF_swvMesh_Init_OFFSET 0x00000068   /* was DAT_01033ea8 (word at 0x01033EA8); PC-relative offset: + 0x1033e5c (the pc) = 0x01033EC4 */
#define ADDRESS_OF_swvMesh_InitSingle_OFFSET 0x00000268   /* was DAT_01033eac (word at 0x01033EAC); PC-relative offset: + 0x1033e68 (the pc) = 0x010340D0 */
#define ADDRESS_OF_swvMesh_GetSubmeshCount_OFFSET 0xFFFFFF40   /* was DAT_01033eb0 (word at 0x01033EB0); PC-relative offset: + 0x1033e74 (the pc) = 0x01033DB4 */
#define ADDRESS_OF_swvMesh_GetVertexBuffer_OFFSET 0xFFFFFF4C   /* was DAT_01033eb4 (word at 0x01033EB4); PC-relative offset: + 0x1033e80 (the pc) = 0x01033DCC */
#define ADDRESS_OF_swvMesh_GetIndexBuffer_OFFSET 0xFFFFFEB4   /* was DAT_01033eb8 (word at 0x01033EB8); PC-relative offset: + 0x1033e8c (the pc) = 0x01033D40 */
#define ADDRESS_OF_swvMesh_GetAppearance_OFFSET 0xFFFFFE34   /* was DAT_01033ebc (word at 0x01033EBC); PC-relative offset: + 0x1033e98 (the pc) = 0x01033CCC */
#define ADDRESS_OF_swvMesh_SetAppearance_OFFSET 0x000002E8   /* was DAT_01033ec0 (word at 0x01033EC0); PC-relative offset: + 0x1033ea4 (the pc) = 0x0103418C */
#define DATA_AT_0100255C_OFFSET_3 0xFFFCE618   /* was DAT_010340c8 (word at 0x010340C8); PC-relative offset: + 0x1033f44 (the pc) = 0x0100255C */
#define DATA_AT_0100252C_OFFSET_3 0xFFFCE55C   /* was DAT_010340cc (word at 0x010340CC); PC-relative offset: + 0x1033fd0 (the pc) = 0x0100252C */
#define ADDRESS_OF_swvMorphingMesh_Init_OFFSET 0x00000058   /* was DAT_010343dc (word at 0x010343DC); PC-relative offset: + 0x103439c (the pc) = 0x010343F4 */
#define ADDRESS_OF_swvMorphingMesh_InitSingle_OFFSET 0x00000314   /* was DAT_010343e0 (word at 0x010343E0); PC-relative offset: + 0x10343a8 (the pc) = 0x010346BC */
#define ADDRESS_OF_swvMorphingMesh_GetMorphTargetCount_OFFSET 0xFFFFFF3C   /* was DAT_010343e4 (word at 0x010343E4); PC-relative offset: + 0x10343b4 (the pc) = 0x010342F0 */
#define ADDRESS_OF_swvMorphingMesh_GetMorphTarget_OFFSET 0xFFFFFEA0   /* was DAT_010343e8 (word at 0x010343E8); PC-relative offset: + 0x10343c0 (the pc) = 0x01034260 */
#define ADDRESS_OF_swvMorphingMesh_GetWeights_OFFSET 0xFFFFFF3C   /* was DAT_010343ec (word at 0x010343EC); PC-relative offset: + 0x10343cc (the pc) = 0x01034308 */
#define ADDRESS_OF_swvMorphingMesh_SetWeights_OFFSET 0x0000045C   /* was DAT_010343f0 (word at 0x010343F0); PC-relative offset: + 0x10343d8 (the pc) = 0x01034834 */
#define DATA_AT_01002584_OFFSET_2 0xFFFCE108   /* was DAT_010346b0 (word at 0x010346B0); PC-relative offset: + 0x103447c (the pc) = 0x01002584 */
#define DATA_AT_0100255C_OFFSET_4 0xFFFCE048   /* was DAT_010346b4 (word at 0x010346B4); PC-relative offset: + 0x1034514 (the pc) = 0x0100255C */
#define DATA_AT_0100252C_OFFSET_4 0xFFFCDF8C   /* was DAT_010346b8 (word at 0x010346B8); PC-relative offset: + 0x10345a0 (the pc) = 0x0100252C */
#define DATA_AT_01002584_OFFSET_3 0xFFFCDE44   /* was DAT_01034830 (word at 0x01034830); PC-relative offset: + 0x1034740 (the pc) = 0x01002584 */
#define ADDRESS_OF_swvNode_GetParent_OFFSET 0xFFFFFEB0   /* was DAT_01034b0c (word at 0x01034B0C); PC-relative offset: + 0x1034a84 (the pc) = 0x01034934 */
#define ADDRESS_OF_swvNode_GetAlphaFactor_OFFSET 0xFFFFFE8C   /* was DAT_01034b10 (word at 0x01034B10); PC-relative offset: + 0x1034a90 (the pc) = 0x0103491C */
#define ADDRESS_OF_swvNode_SetAlphaFactor_OFFSET 0x000001A0   /* was DAT_01034b14 (word at 0x01034B14); PC-relative offset: + 0x1034a9c (the pc) = 0x01034C3C */
#define ADDRESS_OF_swvNode_IsRenderingEnabled_OFFSET 0x000000B4   /* was DAT_01034b18 (word at 0x01034B18); PC-relative offset: + 0x1034aa8 (the pc) = 0x01034B5C */
#define ADDRESS_OF_swvNode_SetRenderingEnable_OFFSET 0x0000023C   /* was DAT_01034b1c (word at 0x01034B1C); PC-relative offset: + 0x1034ab4 (the pc) = 0x01034CF0 */
#define ADDRESS_OF_swvNode_IsPickingEnabled_OFFSET 0x0000007C   /* was DAT_01034b20 (word at 0x01034B20); PC-relative offset: + 0x1034ac0 (the pc) = 0x01034B3C */
#define ADDRESS_OF_swvNode_SetPickingEnable_OFFSET 0x0000020C   /* was DAT_01034b24 (word at 0x01034B24); PC-relative offset: + 0x1034acc (the pc) = 0x01034CD8 */
#define ADDRESS_OF_swvNode_GetScope_OFFSET 0xFFFFFEC8   /* was DAT_01034b28 (word at 0x01034B28); PC-relative offset: + 0x1034ad8 (the pc) = 0x010349A0 */
#define ADDRESS_OF_swvNode_SetScope_OFFSET 0x00000224   /* was DAT_01034b2c (word at 0x01034B2C); PC-relative offset: + 0x1034ae4 (the pc) = 0x01034D08 */
#define ADDRESS_OF_swvNode_GetTransformTo_OFFSET 0xFFFFFEC8   /* was DAT_01034b30 (word at 0x01034B30); PC-relative offset: + 0x1034af0 (the pc) = 0x010349B8 */
#define ADDRESS_OF_swvNode_SetAlignment_OFFSET 0x0000007C   /* was DAT_01034b34 (word at 0x01034B34); PC-relative offset: + 0x1034afc (the pc) = 0x01034B78 */
#define ADDRESS_OF_swvNode_Align_OFFSET 0xFFFFFDA8   /* was DAT_01034b38 (word at 0x01034B38); PC-relative offset: + 0x1034b08 (the pc) = 0x010348B0 */
#define DATA_AT_0100203C_OFFSET_40 0xFFFCD040   /* was DAT_010350ec (word at 0x010350EC); PC-relative offset: + 0x1034ffc (the pc) = 0x0100203C */
#define DATA_AT_01001EAC_OFFSET_11 0xFFFCCEA4   /* was DAT_010350f0 (word at 0x010350F0); PC-relative offset: + 0x1035008 (the pc) = 0x01001EAC */
#define WORD_HEXADECIMAL_FFFCD4EC 0xFFFCD4EC   /* was DAT_010350f4 (word at 0x010350F4); value 0xFFFCD4EC (-207636) */
#define ADDRESS_OF_swvObject3D_GetUserId_OFFSET 0xFFFFFF74   /* was DAT_01035234 (word at 0x01035234); PC-relative offset: + 0x1035188 (the pc) = 0x010350FC */
#define ADDRESS_OF_swvObject3D_SetUserId_OFFSET 0x00000170   /* was DAT_01035238 (word at 0x01035238); PC-relative offset: + 0x1035194 (the pc) = 0x01035304 */
#define ADDRESS_OF_swvObject3D_GetAnimationTrackCount_OFFSET 0xFFFFFDD4   /* was DAT_0103523c (word at 0x0103523C); PC-relative offset: + 0x10351a0 (the pc) = 0x01034F74 */
#define ADDRESS_OF_swvObject3D_GetAnimationTrack_OFFSET 0xFFFFFD54   /* was DAT_01035240 (word at 0x01035240); PC-relative offset: + 0x10351ac (the pc) = 0x01034F00 */
#define ADDRESS_OF_swvObject3D_AddAnimationTrack_OFFSET 0xFFFFFB6C   /* was DAT_01035244 (word at 0x01035244); PC-relative offset: + 0x10351b8 (the pc) = 0x01034D24 */
#define ADDRESS_OF_swvObject3D_RemoveAnimationTrack_OFFSET 0x000000AC   /* was DAT_01035248 (word at 0x01035248); PC-relative offset: + 0x10351c4 (the pc) = 0x01035270 */
#define ADDRESS_OF_swvObject3D_Animate_OFFSET 0xFFFFFBD8   /* was DAT_0103524c (word at 0x0103524C); PC-relative offset: + 0x10351d0 (the pc) = 0x01034DA8 */
#define ADDRESS_OF_swvObject3D_Find_OFFSET 0xFFFFFCB0   /* was DAT_01035250 (word at 0x01035250); PC-relative offset: + 0x10351dc (the pc) = 0x01034E8C */
#define ADDRESS_OF_swvObject3D_GetReferences_OFFSET 0xFFFFFDAC   /* was DAT_01035254 (word at 0x01035254); PC-relative offset: + 0x10351e8 (the pc) = 0x01034F94 */
#define ADDRESS_OF_swvObject3D_GetUserParameter_OFFSET 0xFFFFFF20   /* was DAT_01035258 (word at 0x01035258); PC-relative offset: + 0x10351f4 (the pc) = 0x01035114 */
#define ADDRESS_OF_swvObject3D_SetUserParameter_OFFSET 0x00000118   /* was DAT_0103525c (word at 0x0103525C); PC-relative offset: + 0x1035200 (the pc) = 0x01035318 */
#define ADDRESS_OF_swvObject3D_ClearUserParameters_OFFSET 0x000000E8   /* was DAT_01035260 (word at 0x01035260); PC-relative offset: + 0x103520c (the pc) = 0x010352F4 */
#define ADDRESS_OF_swvObject3D_GetUserParameterId_OFFSET 0xFFFFFF1C   /* was DAT_01035264 (word at 0x01035264); PC-relative offset: + 0x1035218 (the pc) = 0x01035134 */
#define ADDRESS_OF_swvObject3D_GetUserParameterAt_OFFSET 0xFFFFFF38   /* was DAT_01035268 (word at 0x01035268); PC-relative offset: + 0x1035224 (the pc) = 0x0103515C */
#define ADDRESS_OF_swvObject3D_Duplicate_OFFSET 0xFFFFFBE4   /* was DAT_0103526c (word at 0x0103526C); PC-relative offset: + 0x1035230 (the pc) = 0x01034E14 */
#define STRING_INVALID_CHUNK_TYPE_OFFSET 0x0000BC4C   /* was DAT_01035484 (word at 0x01035484); PC-relative offset: + 0x1035484 (the pc) = 0x010410D0 */
#define INTEGER_3855 0x00000F0F   /* was DAT_010356fc, DAT_01035e78 (word at 0x010356FC); integer 3855 */
#define INTEGER_16191 0x00003F3F   /* was DAT_01035700, DAT_01035e80 (word at 0x01035700); integer 16191 */
#define STRING_CRC_ERROR_OFFSET 0x0000B6E8   /* was DAT_01035810 (word at 0x01035810); PC-relative offset: + 0x10357dc (the pc) = 0x01040EC4 */
#define STRING_1_DOT_2_DOT_0_OFFSET_2 0x0000A5E4   /* png_libpng_ver; was DAT_01035a20 (word at 0x01035A20); PC-relative offset: + 0x10358ec (the pc) = 0x0103FED0 */
#define STRING_INCOMPATIBLE_LIBPNG_VERSION_IN_APPLICATION_AND_OFFSET 0x0000A144   /* was DAT_01035a24 (word at 0x01035A24); PC-relative offset: + 0x1035974 (the pc) = 0x0103FAB8 */
#define PNG_ZALLOC_OFFSET 0x00002554   /* png_zalloc; was DAT_01035a28 (word at 0x01035A28); PC-relative offset: + 0x1035998 (the pc) = 0x01037EEC */
#define PNG_ZFREE_OFFSET 0x00002598   /* png_zfree; was DAT_01035a2c (word at 0x01035A2C); PC-relative offset: + 0x10359a4 (the pc) = 0x01037F3C */
#define STRING_1_DOT_1_DOT_4_OFFSET_2 0x0000A138   /* ZLIB_VERSION; was DAT_01035a30 (word at 0x01035A30); PC-relative offset: + 0x10359b8 (the pc) = 0x0103FAF0 */
#define STRING_ZLIB_VERSION_ERROR_OFFSET 0x0000A140   /* was DAT_01035a34 (word at 0x01035A34); PC-relative offset: + 0x10359cc (the pc) = 0x0103FB0C */
#define STRING_ZLIB_MEMORY_ERROR_OFFSET 0x0000A118   /* was DAT_01035a38 (word at 0x01035A38); PC-relative offset: + 0x10359e0 (the pc) = 0x0103FAF8 */
#define STRING_UNKNOWN_ZLIB_ERROR_OFFSET 0x0000A12C   /* was DAT_01035a3c (word at 0x01035A3C); PC-relative offset: + 0x10359f4 (the pc) = 0x0103FB20 */
#define PNG_PASS_INC_OFFSET 0x0000A380   /* libpng 1.2.0 png_pass_inc {8, 8, 4, 4, 2, 2, 1}; was DAT_01035e74 (word at 0x01035E74); PC-relative offset: + 0x1035b98 (the pc) = 0x0103FF18 */
#define INTEGER_32639 0x00007F7F   /* was DAT_01035e7c (word at 0x01035E7C); integer 32639 */
#define STRING_NULL_ROW_BUFFER_OFFSET 0x0000A250   /* was DAT_01035f2c (word at 0x01035F2C); PC-relative offset: + 0x1035ea0 (the pc) = 0x010400F0 */
#define STRING_0123456789ABCDEF_OFFSET 0x00009F68   /* was DAT_01036184 (word at 0x01036184); PC-relative offset: + 0x10360d0 (the pc) = 0x01040038 */
#define STRING_WIDTH_TOO_LARGE_FOR_LIBPNG_TO_OFFSET 0x00009DA0   /* was DAT_0103636c (word at 0x0103636C); PC-relative offset: + 0x1036360 (the pc) = 0x01040100 */
#define STRING_NO_IMAGE_IN_FILE_OFFSET 0x0000AB40   /* was DAT_010364cc (word at 0x010364CC); PC-relative offset: + 0x1036498 (the pc) = 0x01040FD8 */
#define STRING_INCORRECT_IEND_CHUNK_LENGTH_OFFSET 0x0000AB34   /* was DAT_010364d0 (word at 0x010364D0); PC-relative offset: + 0x10364b8 (the pc) = 0x01040FEC */
#define STRING_OUT_OF_PLACE_IHDR_OFFSET 0x0000A9D4   /* was DAT_01036608 (word at 0x01036608); PC-relative offset: + 0x10364fc (the pc) = 0x01040ED0 */
#define STRING_INVALID_IHDR_CHUNK_OFFSET 0x0000A9D4   /* was DAT_0103660c (word at 0x0103660C); PC-relative offset: + 0x1036510 (the pc) = 0x01040EE4 */
#define STRING_MISSING_IHDR_BEFORE_PLTE_OFFSET 0x0000A8C0   /* was DAT_01036818 (word at 0x01036818); PC-relative offset: + 0x1036638 (the pc) = 0x01040EF8 */
#define STRING_INVALID_PLTE_AFTER_IDAT_OFFSET 0x0000A8CC   /* was DAT_0103681c (word at 0x0103681C); PC-relative offset: + 0x1036648 (the pc) = 0x01040F14 */
#define STRING_DUPLICATE_PLTE_CHUNK_OFFSET 0x0000A8D0   /* was DAT_01036820 (word at 0x01036820); PC-relative offset: + 0x103665c (the pc) = 0x01040F2C */
#define STRING_IGNORING_PLTE_CHUNK_IN_GRAYSCALE_PNG_OFFSET 0x0000A8C0   /* was DAT_01036824 (word at 0x01036824); PC-relative offset: + 0x1036684 (the pc) = 0x01040F44 */
#define STRING_INVALID_PALETTE_CHUNK_OFFSET 0x0000A89C   /* was DAT_01036828 (word at 0x01036828); PC-relative offset: + 0x10366d0 (the pc) = 0x01040F6C */
#define STRING_CRC_ERROR_OFFSET_2 0x0000A75C   /* was DAT_0103682c (word at 0x0103682C); PC-relative offset: + 0x1036768 (the pc) = 0x01040EC4 */
#define STRING_TRUNCATING_INCORRECT_TRNS_CHUNK_LENGTH_OFFSET 0x0000A798   /* was DAT_01036830 (word at 0x01036830); PC-relative offset: + 0x10367ec (the pc) = 0x01040F84 */
#define STRING_TRUNCATING_INCORRECT_INFO_TRNS_CHUNK_LENGTH_OFFSET 0x0000A7A0   /* was DAT_01036834 (word at 0x01036834); PC-relative offset: + 0x103680c (the pc) = 0x01040FAC */
#define STRING_MISSING_IHDR_BEFORE_TRNS_OFFSET 0x0000A7A4   /* was DAT_010369d8 (word at 0x010369D8); PC-relative offset: + 0x1036864 (the pc) = 0x01041008 */
#define STRING_INVALID_TRNS_AFTER_IDAT_OFFSET 0x0000A7A8   /* was DAT_010369dc (word at 0x010369DC); PC-relative offset: + 0x103687c (the pc) = 0x01041024 */
#define STRING_DUPLICATE_TRNS_CHUNK_OFFSET 0x0000A7A8   /* was DAT_010369e0 (word at 0x010369E0); PC-relative offset: + 0x1036894 (the pc) = 0x0104103C */
#define STRING_INCORRECT_TRNS_CHUNK_LENGTH_OFFSET 0x0000A7CC   /* was DAT_010369e4 (word at 0x010369E4); PC-relative offset: + 0x10368a4 (the pc) = 0x01041070 */
#define STRING_MISSING_PLTE_BEFORE_TRNS_OFFSET 0x0000A790   /* was DAT_010369e8 (word at 0x010369E8); PC-relative offset: + 0x10368c4 (the pc) = 0x01041054 */
#define STRING_ZERO_LENGTH_TRNS_CHUNK_OFFSET 0x0000A7A4   /* was DAT_010369ec (word at 0x010369EC); PC-relative offset: + 0x10368e8 (the pc) = 0x0104108C */
#define STRING_TRNS_CHUNK_NOT_ALLOWED_WITH_ALPHA_OFFSET 0x0000A744   /* was DAT_010369f0 (word at 0x010369F0); PC-relative offset: + 0x1036960 (the pc) = 0x010410A4 */
#define STRING_IDAT_OFFSET 0x000094C7   /* was DAT_01036a68 (word at 0x01036A68); PC-relative offset: + 0x1036a20 (the pc) = 0x0103FEE7 */
#define STRING_UNKNOWN_CRITICAL_CHUNK_OFFSET 0x0000A690   /* was DAT_01036a6c (word at 0x01036A6C); PC-relative offset: + 0x1036a54 (the pc) = 0x010410E4 */
#define STRING_CALL_TO_NULL_READ_FUNCTION_OFFSET 0x00009464   /* DAT_01036b44: + 0x1036b40 = 0x0103FFA4 */
#define STRING_OUT_OF_MEMORY_OFFSET 0x0000A6A8   /* was DAT_01036b08 (word at 0x01036B08); PC-relative offset: + 0x1036afc (the pc) = 0x010411A4 */
#define STRING_IDAT_OFFSET_2 0x000092A3   /* was DAT_01036d9c (word at 0x01036D9C); PC-relative offset: + 0x1036c44 (the pc) = 0x0103FEE7 */
#define STRING_TOO_MANY_IDAT_S_FOUND_OFFSET 0x0000910C   /* was DAT_01036da0 (word at 0x01036DA0); PC-relative offset: + 0x1036c4c (the pc) = 0x0103FD58 */
#define STRING_PLTE_OFFSET 0x0000929D   /* was DAT_01036da4 (word at 0x01036DA4); PC-relative offset: + 0x1036c54 (the pc) = 0x0103FEF1 */
#define STRING_TRNS_OFFSET 0x0000929A   /* was DAT_01036da8 (word at 0x01036DA8); PC-relative offset: + 0x1036c5c (the pc) = 0x0103FEF6 */
#define STRING_IHDR_OFFSET 0x00009242   /* was DAT_01036dac (word at 0x01036DAC); PC-relative offset: + 0x1036ca0 (the pc) = 0x0103FEE2 */
#define STRING_IEND_OFFSET 0x0000921C   /* was DAT_01036db0 (word at 0x01036DB0); PC-relative offset: + 0x1036cd0 (the pc) = 0x0103FEEC */
#define STRING_IGNORING_BAD_ADAPTIVE_FILTER_TYPE_OFFSET 0x0000A1A0   /* was DAT_01036f68 (word at 0x01036F68); PC-relative offset: + 0x1036f5c (the pc) = 0x010410FC */
#define PNG_PASS_START_OFFSET 0x00008F34   /* libpng 1.2.0 png_pass_start {0, 4, 0, 2, 0, 1, 0}; was DAT_01037224 (word at 0x01037224); PC-relative offset: + 0x1036fc8 (the pc) = 0x0103FEFC */
#define PNG_PASS_INC_OFFSET_2 0x00008F48   /* was DAT_01037228 (word at 0x01037228); PC-relative offset: + 0x1036fd0 (the pc) = 0x0103FF18 */
#define PNG_PASS_YSTART_OFFSET 0x00008F5C   /* libpng 1.2.0 png_pass_ystart {0, 0, 4, 0, 2, 0, 1}; was DAT_0103722c (word at 0x0103722C); PC-relative offset: + 0x1036fd8 (the pc) = 0x0103FF34 */
#define PNG_PASS_YINC_OFFSET 0x00008F70   /* libpng 1.2.0 png_pass_yinc {8, 8, 8, 4, 4, 2, 2}; was DAT_01037230 (word at 0x01037230); PC-relative offset: + 0x1036fe0 (the pc) = 0x0103FF50 */
#define STRING_IDAT_OFFSET_3 0x00008E5B   /* was DAT_01037234 (word at 0x01037234); PC-relative offset: + 0x103708c (the pc) = 0x0103FEE7 */
#define STRING_NOT_ENOUGH_IMAGE_DATA_OFFSET 0x0000A08C   /* was DAT_01037238 (word at 0x01037238); PC-relative offset: + 0x1037094 (the pc) = 0x01041120 */
#define STRING_DECOMPRESSION_ERROR_OFFSET 0x0000A0B4   /* was DAT_0103723c (word at 0x0103723C); PC-relative offset: + 0x103709c (the pc) = 0x01041150 */
#define STRING_EXTRA_COMPRESSED_DATA_OFFSET 0x0000A094   /* was DAT_01037240 (word at 0x01037240); PC-relative offset: + 0x10370a4 (the pc) = 0x01041138 */
#define STRING_EXTRA_COMPRESSION_DATA_OFFSET 0x00009F90   /* was DAT_01037244 (word at 0x01037244); PC-relative offset: + 0x10371d4 (the pc) = 0x01041164 */
#define STRING_NOT_A_PNG_FILE_OFFSET 0x00008914   /* was DAT_010374b8 (word at 0x010374B8); PC-relative offset: + 0x1037324 (the pc) = 0x0103FC38 */
#define STRING_PNG_FILE_CORRUPTED_BY_ASCII_CONVERSION_OFFSET 0x00008918   /* was DAT_010374bc (word at 0x010374BC); PC-relative offset: + 0x1037330 (the pc) = 0x0103FC48 */
#define STRING_IEND_OFFSET_2 0x00008B9C   /* was DAT_010374c0 (word at 0x010374C0); PC-relative offset: + 0x1037350 (the pc) = 0x0103FEEC */
#define STRING_PLTE_OFFSET_2 0x00008B99   /* was DAT_010374c4 (word at 0x010374C4); PC-relative offset: + 0x1037358 (the pc) = 0x0103FEF1 */
#define STRING_IDAT_OFFSET_4 0x00008B87   /* was DAT_010374c8 (word at 0x010374C8); PC-relative offset: + 0x1037360 (the pc) = 0x0103FEE7 */
#define STRING_TRNS_OFFSET_2 0x00008B8E   /* was DAT_010374cc (word at 0x010374CC); PC-relative offset: + 0x1037368 (the pc) = 0x0103FEF6 */
#define STRING_IHDR_OFFSET_2 0x00008B36   /* was DAT_010374d0 (word at 0x010374D0); PC-relative offset: + 0x10373ac (the pc) = 0x0103FEE2 */
#define STRING_MISSING_IHDR_BEFORE_IDAT_OFFSET 0x00008820   /* was DAT_010374d4 (word at 0x010374D4); PC-relative offset: + 0x1037450 (the pc) = 0x0103FC70 */
#define STRING_MISSING_PLTE_BEFORE_IDAT_OFFSET 0x00008820   /* was DAT_010374d8 (word at 0x010374D8); PC-relative offset: + 0x103746c (the pc) = 0x0103FC8C */
#define STRING_INVALID_ATTEMPT_TO_READ_ROW_DATA_OFFSET 0x000086B0   /* was DAT_010378ec (word at 0x010378EC); PC-relative offset: + 0x1037640 (the pc) = 0x0103FCF0 */
#define PNG_PASS_DSP_MASK_OFFSET 0x00008A78   /* libpng 1.2.0 png_pass_dsp_mask {0xff, 0x0f, 0xff, 0x33, 0xff, 0x55, 0xff}; the word at 0x010378E8; PC-relative offset: + 0x1037510 (the pc) = 0x0103FF88 */
#define STRING_IDAT_OFFSET_5 0x0000888B   /* was DAT_010378f0 (word at 0x010378F0); PC-relative offset: + 0x103765c (the pc) = 0x0103FEE7 */
#define PNG_PASS_MASK_OFFSET 0x000086EC   /* libpng 1.2.0 png_pass_mask {0x80, 0x08, 0x88, 0x22, 0xaa, 0x55, 0xff}; the word at 0x01037900; PC-relative offset: + 0x1037880 (the pc) = 0x0103FF6C */
#define STRING_NOT_ENOUGH_IMAGE_DATA_OFFSET_2 0x000086B0   /* was DAT_010378f4 (word at 0x010378F4); PC-relative offset: + 0x1037664 (the pc) = 0x0103FD14 */
#define STRING_EXTRA_COMPRESSED_DATA_OFFSET_2 0x000085D4   /* was DAT_010378f8 (word at 0x010378F8); PC-relative offset: + 0x1037758 (the pc) = 0x0103FD2C */
#define STRING_DECOMPRESSION_ERROR_OFFSET_2 0x000085B0   /* was DAT_010378fc (word at 0x010378FC); PC-relative offset: + 0x1037794 (the pc) = 0x0103FD44 */
#define PNG_PASS_YINC_OFFSET_2 0x000085F4   /* was DAT_01037a60 (word at 0x01037A60); PC-relative offset: + 0x103795c (the pc) = 0x0103FF50 */
#define PNG_PASS_YSTART_OFFSET_2 0x000085C0   /* was DAT_01037a64 (word at 0x01037A64); PC-relative offset: + 0x1037974 (the pc) = 0x0103FF34 */
#define PNG_PASS_INC_OFFSET_3 0x00008580   /* was DAT_01037a68 (word at 0x01037A68); PC-relative offset: + 0x1037998 (the pc) = 0x0103FF18 */
#define PNG_PASS_START_OFFSET_2 0x00008550   /* was DAT_01037a6c (word at 0x01037A6C); PC-relative offset: + 0x10379ac (the pc) = 0x0103FEFC */
#define STRING_IMAGE_WIDTH_OR_HEIGHT_IS_ZERO_OFFSET 0x0000AB40   /* was DAT_01037c54 (word at 0x01037C54); PC-relative offset: + 0x1037ad0 (the pc) = 0x01042610 */
#define STRING_INVALID_IMAGE_SIZE_IN_IHDR_OFFSET 0x0000AB50   /* was DAT_01037c58 (word at 0x01037C58); PC-relative offset: + 0x1037ae8 (the pc) = 0x01042638 */
#define STRING_INVALID_BIT_DEPTH_IN_IHDR_OFFSET 0x0000AB48   /* was DAT_01037c5c (word at 0x01037C5C); PC-relative offset: + 0x1037b0c (the pc) = 0x01042654 */
#define STRING_INVALID_COLOR_TYPE_IN_IHDR_OFFSET 0x0000AB38   /* was DAT_01037c60 (word at 0x01037C60); PC-relative offset: + 0x1037b38 (the pc) = 0x01042670 */
#define STRING_INVALID_COLOR_TYPE_SLASH_BIT_DEPTH_OFFSET 0x0000AB18   /* was DAT_01037c64 (word at 0x01037C64); PC-relative offset: + 0x1037b74 (the pc) = 0x0104268C */
#define STRING_UNKNOWN_INTERLACE_METHOD_IN_IHDR_OFFSET 0x0000AB34   /* was DAT_01037c68 (word at 0x01037C68); PC-relative offset: + 0x1037b8c (the pc) = 0x010426C0 */
#define STRING_UNKNOWN_COMPRESSION_METHOD_IN_IHDR_OFFSET 0x0000AB44   /* was DAT_01037c6c (word at 0x01037C6C); PC-relative offset: + 0x1037ba0 (the pc) = 0x010426E4 */
#define STRING_UNKNOWN_FILTER_METHOD_IN_IHDR_OFFSET 0x0000AB54   /* was DAT_01037c70 (word at 0x01037C70); PC-relative offset: + 0x1037bb4 (the pc) = 0x01042708 */
#define STRING_WIDTH_TOO_LARGE_TO_PROCESS_IMAGE_OFFSET 0x0000AAE4   /* was DAT_01037c74 (word at 0x01037C74); PC-relative offset: + 0x1037c44 (the pc) = 0x01042728 */
#define STRING_IT_S_AN_ERROR_TO_SET_OFFSET 0x00008280   /* was DAT_01037d90 (word at 0x01037D90); PC-relative offset: + 0x1037d74 (the pc) = 0x0103FFF4 */
#define STRING_SAME_STRUCTURE_DOT_RESETTING_WRITE_DATA_OFFSET 0x00008238   /* was DAT_01037d94 (word at 0x01037D94); PC-relative offset: + 0x1037d88 (the pc) = 0x0103FFC0 */
#define PNG_SIGNATURE_OFFSET 0x00007F18   /* was DAT_01037eac (word at 0x01037EAC); PC-relative offset: + 0x1037e58 (the pc) = 0x0103FD70, libpng's png_signature (89 50 4E 47 0D 0A 1A 0A) */
#define ADDRESS_OF_swvPolygonMode_GetCulling_OFFSET 0xFFFFFF88   /* was DAT_01038088 (word at 0x01038088); PC-relative offset: + 0x1038018 (the pc) = 0x01037FA0 */
#define ADDRESS_OF_swvPolygonMode_SetCulling_OFFSET 0x000000AC   /* was DAT_0103808c (word at 0x0103808C); PC-relative offset: + 0x1038024 (the pc) = 0x010380D0 */
#define ADDRESS_OF_swvPolygonMode_GetShading_OFFSET 0xFFFFFF90   /* was DAT_01038090 (word at 0x01038090); PC-relative offset: + 0x1038030 (the pc) = 0x01037FC0 */
#define ADDRESS_OF_swvPolygonMode_SetShading_OFFSET 0x0000013C   /* was DAT_01038094 (word at 0x01038094); PC-relative offset: + 0x103803c (the pc) = 0x01038178 */
#define ADDRESS_OF_swvPolygonMode_GetWinding_OFFSET 0xFFFFFF98   /* was DAT_01038098 (word at 0x01038098); PC-relative offset: + 0x1038048 (the pc) = 0x01037FE0 */
#define ADDRESS_OF_swvPolygonMode_SetWinding_OFFSET 0x000001B4   /* was DAT_0103809c (word at 0x0103809C); PC-relative offset: + 0x1038054 (the pc) = 0x01038208 */
#define ADDRESS_OF_swvPolygonMode_SetLocalCameraLightingEnable_OFFSET 0x000000E8   /* was DAT_010380a0 (word at 0x010380A0); PC-relative offset: + 0x1038060 (the pc) = 0x01038148 */
#define ADDRESS_OF_swvPolygonMode_SetPerspectiveCorrectionEnable_OFFSET 0x000000F4   /* was DAT_010380a4 (word at 0x010380A4); PC-relative offset: + 0x103806c (the pc) = 0x01038160 */
#define ADDRESS_OF_swvPolygonMode_IsTwoSidedLightingEnabled_OFFSET 0x00000038   /* was DAT_010380a8 (word at 0x010380A8); PC-relative offset: + 0x1038078 (the pc) = 0x010380B0 */
#define ADDRESS_OF_swvPolygonMode_SetTwoSidedLightingEnable_OFFSET 0x0000016C   /* was DAT_010380ac (word at 0x010380AC); PC-relative offset: + 0x1038084 (the pc) = 0x010381F0 */
#define ADDRESS_OF_swvRayIntersection_GetDistance_OFFSET 0xFFFFFDA4   /* was DAT_01038600 (word at 0x01038600); PC-relative offset: + 0x103859c (the pc) = 0x01038340 (swvRayIntersection_GetDistance) */
#define ADDRESS_OF_swvRayIntersection_GetIntersected_OFFSET 0xFFFFFDB0   /* was DAT_01038604 (word at 0x01038604); PC-relative offset: + 0x10385a8 (the pc) = 0x01038358 */
#define ADDRESS_OF_swvRayIntersection_GetSubmeshIndex_OFFSET 0xFFFFFED4   /* was DAT_01038608 (word at 0x01038608); PC-relative offset: + 0x10385b4 (the pc) = 0x01038488 */
#define ADDRESS_OF_swvRayIntersection_GetNormalX_OFFSET 0xFFFFFE04   /* was DAT_0103860c (word at 0x0103860C); PC-relative offset: + 0x10385c0 (the pc) = 0x010383C4 */
#define ADDRESS_OF_swvRayIntersection_GetNormalY_OFFSET 0xFFFFFE10   /* was DAT_01038610 (word at 0x01038610); PC-relative offset: + 0x10385cc (the pc) = 0x010383DC */
#define ADDRESS_OF_swvRayIntersection_GetNormalZ_OFFSET 0xFFFFFE1C   /* was DAT_01038614 (word at 0x01038614); PC-relative offset: + 0x10385d8 (the pc) = 0x010383F4 */
#define ADDRESS_OF_swvRayIntersection_GetTextureS_OFFSET 0xFFFFFEBC   /* was DAT_01038618 (word at 0x01038618); PC-relative offset: + 0x10385e4 (the pc) = 0x010384A0 */
#define ADDRESS_OF_swvRayIntersection_GetTextureT_OFFSET 0xFFFFFF28   /* was DAT_0103861c (word at 0x0103861C); PC-relative offset: + 0x10385f0 (the pc) = 0x01038518 */
#define ADDRESS_OF_swvRayIntersection_GetRay_OFFSET 0xFFFFFE10   /* was DAT_01038620 (word at 0x01038620); PC-relative offset: + 0x10385fc (the pc) = 0x0103840C */
#define ADDRESS_OF_swvSkinnedMesh_Init_OFFSET 0x00000038   /* was DAT_01038924 (word at 0x01038924); PC-relative offset: + 0x10388fc (the pc) = 0x01038934 */
#define ADDRESS_OF_swvSkinnedMesh_InitSingle_OFFSET 0x0000024C   /* was DAT_01038928 (word at 0x01038928); PC-relative offset: + 0x1038908 (the pc) = 0x01038B54 */
#define ADDRESS_OF_swvSkinnedMesh_GetSkeleton_OFFSET 0xFFFFFF64   /* was DAT_0103892c (word at 0x0103892C); PC-relative offset: + 0x1038914 (the pc) = 0x01038878 */
#define ADDRESS_OF_swvSkinnedMesh_AddTransformOFFSET 0xFFFFFE74   /* was DAT_01038930 (word at 0x01038930); PC-relative offset: + 0x1038920 (the pc) = 0x01038794 */
#define DATA_AT_0100255C_OFFSET_5 0xFFFC9BA8   /* was DAT_01038b4c (word at 0x01038B4C); PC-relative offset: + 0x10389b4 (the pc) = 0x0100255C */
#define DATA_AT_0100252C_OFFSET_5 0xFFFC9AEC   /* was DAT_01038b50 (word at 0x01038B50); PC-relative offset: + 0x1038a40 (the pc) = 0x0100252C */
#define ADDRESS_OF_swvSprite3D_Init_OFFSET 0x000000A8   /* was DAT_01038e58 (word at 0x01038E58); PC-relative offset: + 0x1038ddc (the pc) = 0x01038E84 */
#define ADDRESS_OF_swvSprite3D_GetAppearance_OFFSET 0xFFFFFEA4   /* was DAT_01038e5c (word at 0x01038E5C); PC-relative offset: + 0x1038de8 (the pc) = 0x01038C8C */
#define ADDRESS_OF_swvSprite3D_SetAppearance_OFFSET 0x0000015C   /* was DAT_01038e60 (word at 0x01038E60); PC-relative offset: + 0x1038df4 (the pc) = 0x01038F50 */
#define ADDRESS_OF_swvSprite3D_GetImage_OFFSET 0xFFFFFF58   /* was DAT_01038e64 (word at 0x01038E64); PC-relative offset: + 0x1038e00 (the pc) = 0x01038D58 */
#define ADDRESS_OF_swvSprite3D_SetImage_OFFSET 0x000001DC   /* was DAT_01038e68 (word at 0x01038E68); PC-relative offset: + 0x1038e0c (the pc) = 0x01038FE8 */
#define ADDRESS_OF_swvSprite3D_GetCropHeight_OFFSET 0xFFFFFEE0   /* was DAT_01038e6c (word at 0x01038E6C); PC-relative offset: + 0x1038e18 (the pc) = 0x01038CF8 */
#define ADDRESS_OF_swvSprite3D_GetCropWidth_OFFSET 0xFFFFFEEC   /* was DAT_01038e70 (word at 0x01038E70); PC-relative offset: + 0x1038e24 (the pc) = 0x01038D10 */
#define ADDRESS_OF_swvSprite3D_GetCropX_OFFSET 0xFFFFFEF8   /* was DAT_01038e74 (word at 0x01038E74); PC-relative offset: + 0x1038e30 (the pc) = 0x01038D28 */
#define ADDRESS_OF_swvSprite3D_GetCropY_OFFSET 0xFFFFFF04   /* was DAT_01038e78 (word at 0x01038E78); PC-relative offset: + 0x1038e3c (the pc) = 0x01038D40 */
#define ADDRESS_OF_swvSprite3D_IsScaled_OFFSET 0x000000F0   /* was DAT_01038e7c (word at 0x01038E7C); PC-relative offset: + 0x1038e48 (the pc) = 0x01038F38 */
#define ADDRESS_OF_swvSprite3D_SetCrop_OFFSET 0x0000011C   /* was DAT_01038e80 (word at 0x01038E80); PC-relative offset: + 0x1038e54 (the pc) = 0x01038F70 */
#define DATA_AT_010427E8_OFFSET 0x00009748   /* the bit lengths of 0 - 15, [i] 0, 1, 2, 2, 3 ... 4 (swv_CountLeadingZeros); was DAT_010390a8 (word at 0x010390A8); PC-relative offset: + 0x10390a0 (the pc) = 0x010427E8 */
#define ADDRESS_OF_swvDepthImage_Init_OFFSET 0x00000058   /* was DAT_01039364 (word at 0x01039364); PC-relative offset: + 0x1039324 (the pc) = 0x0103937C */
#define ADDRESS_OF_swvDepthImage_InitEmpty_OFFSET 0x000000F4   /* was DAT_01039368 (word at 0x01039368); PC-relative offset: + 0x1039330 (the pc) = 0x01039424 */
#define ADDRESS_OF_swvDepthImage_GetDepthScale_OFFSET 0xFFFFFFB8   /* was DAT_0103936c (word at 0x0103936C); PC-relative offset: + 0x103933c (the pc) = 0x010392F4 */
#define ADDRESS_OF_swvDepthImage_SetDepthScale_OFFSET 0x000001C8   /* was DAT_01039370 (word at 0x01039370); PC-relative offset: + 0x1039348 (the pc) = 0x01039510 */
#define ADDRESS_OF_swvDepthImage_GetDepthOffset_OFFSET 0xFFFFFF88   /* was DAT_01039374 (word at 0x01039374); PC-relative offset: + 0x1039354 (the pc) = 0x010392DC */
#define ADDRESS_OF_swvDepthImage_SetDepthOffset_OFFSET 0x0000014C   /* was DAT_01039378 (word at 0x01039378); PC-relative offset: + 0x1039360 (the pc) = 0x010394AC */
#define INTEGER_1036 0x0000040C   /* was DAT_01039764 (word at 0x01039764); integer 1036, sizeof (SwvInflater) */
#define STRING_1_DOT_1_DOT_4_OFFSET_3 0x00006314   /* ZLIB_VERSION; was DAT_01039768 (word at 0x01039768); PC-relative offset: + 0x103974c (the pc) = 0x0103FA60 */
#define WORD_HEXADECIMAL_0001000F 0x0001000F   /* was DAT_01039870 (word at 0x01039870); value 0x0001000F (65551) */
#define WORD_HEXADECIMAL_0001000E 0x0001000E   /* was DAT_01039874, DAT_01039de8 (word at 0x01039874); value 0x0001000E (65550) */
#define WORD_HEXADECIMAL_0001000D 0x0001000D   /* was DAT_01039878, DAT_0103a76c (word at 0x01039878); value 0x0001000D (65549) */
#define WORD_HEXADECIMAL_0001000C 0x0001000C   /* was DAT_0103987c (word at 0x0103987C); value 0x0001000C (65548) */
#define WORD_HEXADECIMAL_0001000A 0x0001000A   /* was DAT_01039880 (word at 0x01039880); value 0x0001000A (65546) */
#define WORD_HEXADECIMAL_00010009 0x00010009   /* was DAT_01039884 (word at 0x01039884); value 0x00010009 (65545) */
#define WORD_HEXADECIMAL_00010008 0x00010008   /* was DAT_01039888 (word at 0x01039888); value 0x00010008 (65544) */
#define WORD_HEXADECIMAL_00010002 0x00010002   /* was DAT_0103988c (word at 0x0103988C); value 0x00010002 (65538) */
#define WORD_HEXADECIMAL_00010006 0x00010006   /* was DAT_01039890 (word at 0x01039890); value 0x00010006 (65542) */
#define WORD_HEXADECIMAL_00010005 0x00010005   /* was DAT_01039894 (word at 0x01039894); value 0x00010005 (65541) */
#define WORD_HEXADECIMAL_00010004 0x00010004   /* was DAT_01039898 (word at 0x01039898); value 0x00010004 (65540) */
#define WORD_HEXADECIMAL_00010003 0x00010003   /* was DAT_0103989c (word at 0x0103989C); value 0x00010003 (65539) */
#define WORD_HEXADECIMAL_00010001 0x00010001   /* was DAT_010398a0, DAT_0103ae44 (word at 0x010398A0); value 0x00010001 (65537) */
#define ADDRESS_OF_swvLoader_ReadFile_OFFSET 0x00001630   /* was DAT_01039aa8 (word at 0x01039AA8); PC-relative offset: + 0x1039a74 (the pc) = 0x0103B0A4 */
#define STRING_SWVARC_COLON_OFFSET 0x00005F8C   /* was DAT_01039c0c (word at 0x01039C0C); PC-relative offset: + 0x1039adc (the pc) = 0x0103FA68 */
#define STRING_EXCLAMATION_MARK_OFFSET 0x00005F5C   /* was DAT_01039c10 (word at 0x01039C10); PC-relative offset: + 0x1039b14 (the pc) = 0x0103FA70, the string "!" */
#define INTEGER_259 0x00000103   /* was DAT_01039c14 (word at 0x01039C14); integer 259 */
#define ADDRESS_OF_swvLoader_ReadArchiveEntry_OFFSET 0x0000148C   /* was DAT_01039c18 (word at 0x01039C18); PC-relative offset: + 0x1039b6c (the pc) = 0x0103AFF8 */
#define ADDRESS_OF_swvLoader_ReadFile_OFFSET_2 0x000014C8   /* was DAT_01039c20 (word at 0x01039C20); PC-relative offset: + 0x1039bdc (the pc) = 0x0103B0A4 */
#define ADDRESS_OF_ISwerve_AddRef_OFFSET 0xFFFEA910   /* was DAT_01039f9c (word at 0x01039F9C); PC-relative offset: + 0x1039e78 (the pc) = 0x01024788 */
#define ADDRESS_OF_ISwerve_Release_OFFSET 0xFFFEAAF4   /* was DAT_01039fa0 (word at 0x01039FA0); PC-relative offset: + 0x1039e84 (the pc) = 0x01024978 */
#define ADDRESS_OF_ISwerve_GetVersion_OFFSET 0xFFFEABD8   /* was DAT_01039fa4 (word at 0x01039FA4); PC-relative offset: + 0x1039e90 (the pc) = 0x01024A68 */
#define ADDRESS_OF_ISwerve_GetPixelFormat_OFFSET 0xFFFEAB80   /* was DAT_01039fa8 (word at 0x01039FA8); PC-relative offset: + 0x1039e9c (the pc) = 0x01024A1C */
#define ADDRESS_OF_ISwerve_CreateObject_OFFSET 0xFFFEA8F4   /* was DAT_01039fac (word at 0x01039FAC); PC-relative offset: + 0x1039ea8 (the pc) = 0x0102479C */
#define ADDRESS_OF_swv_FreeAppData_OFFSET 0xFFFFF974   /* was DAT_01039fb0 (word at 0x01039FB0); PC-relative offset: + 0x1039f74 (the pc) = 0x010398E8 */
#define ADDRESS_OF_swvObj_AddRef_OFFSET 0xFFFD78F8   /* was DAT_0103a770 (word at 0x0103A770); PC-relative offset: + 0x103a694 (the pc) = 0x01011F8C */
#define ADDRESS_OF_swvObj_Release_OFFSET 0xFFFD7BF4   /* was DAT_0103a774 (word at 0x0103A774); PC-relative offset: + 0x103a6a0 (the pc) = 0x01012294 */
#define ADDRESS_OF_swvObj_QueryInterface_OFFSET 0xFFFD7918   /* was DAT_0103a778 (word at 0x0103A778); PC-relative offset: + 0x103a6ac (the pc) = 0x01011FC4 */
#define STRING_1_DOT_2_DOT_0_OFFSET 0x000052D0   /* was DAT_0103ad1c (word at 0x0103AD1C); PC-relative offset: + 0x103a7d4 (the pc) = 0x0103FAA4 */
#define PNG_SAMPLE_SCALE_TABLE_OFFSET 0x00005264   /* swvLoader_DecodePng's uint32[9] sample scale by bit depth {0, 0xff, 0x55, 0x24, 0x11, 8, 4, 2, 1}; was DAT_0103ad20 (word at 0x0103AD20); PC-relative offset: + 0x103a810 (the pc) = 0x0103FA74 */
#define ADDRESS_OF_swvPng_ReadFromMemory_OFFSET 0xFFFDB188   /* was DAT_0103ad24 (word at 0x0103AD24); PC-relative offset: + 0x103a85c (the pc) = 0x010159E4 */
#define ADDRESS_OF_swvTexture2D_Init_OFFSET 0x000000A8   /* was DAT_0103b3c0 (word at 0x0103B3C0); PC-relative offset: + 0x103b344 (the pc) = 0x0103B3EC */
#define ADDRESS_OF_swvTexture2D_GetImage_OFFSET 0xFFFFFF40   /* was DAT_0103b3c4 (word at 0x0103B3C4); PC-relative offset: + 0x103b350 (the pc) = 0x0103B290 */
#define ADDRESS_OF_swvTexture2D_SetImage_OFFSET 0x00000220   /* was DAT_0103b3c8 (word at 0x0103B3C8); PC-relative offset: + 0x103b35c (the pc) = 0x0103B57C */
#define ADDRESS_OF_swvTexture2D_GetBlending_OFFSET 0xFFFFFF10   /* was DAT_0103b3cc (word at 0x0103B3CC); PC-relative offset: + 0x103b368 (the pc) = 0x0103B278 */
#define ADDRESS_OF_swvTexture2D_SetBlending_OFFSET 0x0000010C   /* was DAT_0103b3d0 (word at 0x0103B3D0); PC-relative offset: + 0x103b374 (the pc) = 0x0103B480 */
#define ADDRESS_OF_swvTexture2D_GetBlendColor_OFFSET 0xFFFFFEE0   /* was DAT_0103b3d4 (word at 0x0103B3D4); PC-relative offset: + 0x103b380 (the pc) = 0x0103B260 */
#define ADDRESS_OF_swvTexture2D_SetBlendColor_OFFSET 0x000000E0   /* was DAT_0103b3d8 (word at 0x0103B3D8); PC-relative offset: + 0x103b38c (the pc) = 0x0103B46C */
#define ADDRESS_OF_swvTexture2D_GetWrappingS_OFFSET 0xFFFFFF64   /* was DAT_0103b3dc (word at 0x0103B3DC); PC-relative offset: + 0x103b398 (the pc) = 0x0103B2FC */
#define ADDRESS_OF_swvTexture2D_GetWrappingT_OFFSET 0xFFFFFF70   /* was DAT_0103b3e0 (word at 0x0103B3E0); PC-relative offset: + 0x103b3a4 (the pc) = 0x0103B314 */
#define ADDRESS_OF_swvTexture2D_SetWrapping_OFFSET 0x00000250   /* was DAT_0103b3e4 (word at 0x0103B3E4); PC-relative offset: + 0x103b3b0 (the pc) = 0x0103B600 */
#define ADDRESS_OF_swvTexture2D_SetFiltering_OFFSET 0x00000134   /* was DAT_0103b3e8 (word at 0x0103B3E8); PC-relative offset: + 0x103b3bc (the pc) = 0x0103B4F0 */
#define ADDRESS_OF_swvTransform_InitCopy_OFFSET 0x000000D8   /* was DAT_0103b814 (word at 0x0103B814); PC-relative offset: + 0x103b774 (the pc) = 0x0103B84C */
#define ADDRESS_OF_swvTransform_Get_OFFSET 0xFFFFFF6C   /* was DAT_0103b818 (word at 0x0103B818); PC-relative offset: + 0x103b780 (the pc) = 0x0103B6EC */
#define ADDRESS_OF_swvTransform_SetMatrix_OFFSET 0x0000055C   /* was DAT_0103b81c (word at 0x0103B81C); PC-relative offset: + 0x103b78c (the pc) = 0x0103BCE8 */
#define ADDRESS_OF_swvTransform_Set_OFFSET 0x000005CC   /* was DAT_0103b820 (word at 0x0103B820); PC-relative offset: + 0x103b798 (the pc) = 0x0103BD64 */
#define ADDRESS_OF_swvTransform_SetIdentity_OFFSET 0x00000534   /* was DAT_0103b824 (word at 0x0103B824); PC-relative offset: + 0x103b7a4 (the pc) = 0x0103BCD8 */
#define ADDRESS_OF_swvTransform_Invert_OFFSET 0x0000011C   /* was DAT_0103b828 (word at 0x0103B828); PC-relative offset: + 0x103b7b0 (the pc) = 0x0103B8CC */
#define ADDRESS_OF_swvTransform_PostMultiply_OFFSET 0x00000168   /* was DAT_0103b82c (word at 0x0103B82C); PC-relative offset: + 0x103b7bc (the pc) = 0x0103B924 */
#define ADDRESS_OF_swvTransform_PostRotate_OFFSET 0x000001E0   /* was DAT_0103b830 (word at 0x0103B830); PC-relative offset: + 0x103b7c8 (the pc) = 0x0103B9A8 */
#define ADDRESS_OF_swvTransform_PostRotateQuat_OFFSET 0x000002D4   /* was DAT_0103b834 (word at 0x0103B834); PC-relative offset: + 0x103b7d4 (the pc) = 0x0103BAA8 */
#define ADDRESS_OF_swvTransform_PostScale_OFFSET 0x000003C8   /* was DAT_0103b838 (word at 0x0103B838); PC-relative offset: + 0x103b7e0 (the pc) = 0x0103BBA8 */
#define ADDRESS_OF_swvTransform_PostTranslate_OFFSET 0x00000454   /* was DAT_0103b83c (word at 0x0103B83C); PC-relative offset: + 0x103b7ec (the pc) = 0x0103BC40 */
#define ADDRESS_OF_swvTransform_TransformArray_OFFSET 0x000005F0   /* was DAT_0103b840 (word at 0x0103B840); PC-relative offset: + 0x103b7f8 (the pc) = 0x0103BDE8 */
#define ADDRESS_OF_swvTransform_TransformVector_OFFSET 0x00000698   /* was DAT_0103b844 (word at 0x0103B844); PC-relative offset: + 0x103b804 (the pc) = 0x0103BE9C */
#define ADDRESS_OF_swvTransform_Transpose_OFFSET 0x00000708   /* was DAT_0103b848 (word at 0x0103B848); PC-relative offset: + 0x103b810 (the pc) = 0x0103BF18 */
#define WORD_HEXADECIMAL_42652EE0 0x42652EE0   /* was DAT_0103c038 (word at 0x0103C038); value 0x42652EE0 (1113927392) */
#define ADDRESS_OF_swvTransformable_GetTranslation_OFFSET 0xFFFFFF90   /* was DAT_0103c21c (word at 0x0103C21C); PC-relative offset: + 0x103c188 (the pc) = 0x0103C118 */
#define ADDRESS_OF_swvTransformable_SetTranslation_OFFSET 0x00000558   /* was DAT_0103c220 (word at 0x0103C220); PC-relative offset: + 0x103c194 (the pc) = 0x0103C6EC */
#define ADDRESS_OF_swvTransformable_GetScale_OFFSET 0xFFFFFE9C   /* was DAT_0103c224 (word at 0x0103C224); PC-relative offset: + 0x103c1a0 (the pc) = 0x0103C03C */
#define ADDRESS_OF_swvTransformable_SetScale_OFFSET 0x0000043C   /* was DAT_0103c228 (word at 0x0103C228); PC-relative offset: + 0x103c1ac (the pc) = 0x0103C5E8 */
#define ADDRESS_OF_swvTransformable_GetOrientation_OFFSET 0xFFFFFDF4   /* was DAT_0103c22c (word at 0x0103C22C); PC-relative offset: + 0x103c1b8 (the pc) = 0x0103BFAC */
#define ADDRESS_OF_swvTransformable_SetOrientation_OFFSET 0x00000324   /* was DAT_0103c230 (word at 0x0103C230); PC-relative offset: + 0x103c1c4 (the pc) = 0x0103C4E8 */
#define ADDRESS_OF_swvTransformable_Translate_OFFSET 0x000005B4   /* was DAT_0103c234 (word at 0x0103C234); PC-relative offset: + 0x103c1d0 (the pc) = 0x0103C784 */
#define ADDRESS_OF_swvTransformable_Scale_OFFSET 0x00000274   /* was DAT_0103c238 (word at 0x0103C238); PC-relative offset: + 0x103c1dc (the pc) = 0x0103C450 */
#define ADDRESS_OF_swvTransformable_PreRotate_OFFSET 0x00000168   /* was DAT_0103c23c (word at 0x0103C23C); PC-relative offset: + 0x103c1e8 (the pc) = 0x0103C350 */
#define ADDRESS_OF_swvTransformable_PostRotate_OFFSET 0x0000005C   /* was DAT_0103c240 (word at 0x0103C240); PC-relative offset: + 0x103c1f4 (the pc) = 0x0103C250 */
#define ADDRESS_OF_swvTransformable_GetTransform_OFFSET 0xFFFFFE94   /* was DAT_0103c244 (word at 0x0103C244); PC-relative offset: + 0x103c200 (the pc) = 0x0103C094 */
#define ADDRESS_OF_swvTransformable_GetCompositeTransform_OFFSET 0xFFFFFD1C   /* was DAT_0103c248 (word at 0x0103C248); PC-relative offset: + 0x103c20c (the pc) = 0x0103BF28 */
#define ADDRESS_OF_swvTransformable_SetTransform_OFFSET 0x00000468   /* was DAT_0103c24c (word at 0x0103C24C); PC-relative offset: + 0x103c218 (the pc) = 0x0103C680 */
#define ADDRESS_OF_swvTriangleStripArray_InitImplicit_OFFSET 0x000000B0   /* was DAT_0103c8a4 (word at 0x0103C8A4); PC-relative offset: + 0x103c894 (the pc) = 0x0103C944 */
#define ADDRESS_OF_swvTriangleStripArray_InitExplicit_OFFSET 0x0000000C   /* was DAT_0103c8a8 (word at 0x0103C8A8); PC-relative offset: + 0x103c8a0 (the pc) = 0x0103C8AC */
#define ADDRESS_OF_swvVertexArray_Init_OFFSET 0x00000028   /* was DAT_0103ca58 (word at 0x0103CA58); PC-relative offset: + 0x103ca3c (the pc) = 0x0103CA64 */
#define ADDRESS_OF_swvVertexArray_SetShortsOFFSET 0x000000C8   /* was DAT_0103ca5c (word at 0x0103CA5C); PC-relative offset: + 0x103ca48 (the pc) = 0x0103CB10 */
#define ADDRESS_OF_swvVertexArray_SetBytesOFFSET 0x00000158   /* was DAT_0103ca60 (word at 0x0103CA60); PC-relative offset: + 0x103ca54 (the pc) = 0x0103CBAC */
#define ADDRESS_OF_swvVertexBuffer_GetNormals_OFFSET 0xFFFFFE64   /* was DAT_0103cf44 (word at 0x0103CF44); PC-relative offset: + 0x103cec8 (the pc) = 0x0103CD2C */
#define ADDRESS_OF_swvVertexBuffer_SetNormals_OFFSET 0x0000011C   /* was DAT_0103cf48 (word at 0x0103CF48); PC-relative offset: + 0x103ced4 (the pc) = 0x0103CFF0 */
#define ADDRESS_OF_swvVertexBuffer_GetColors_OFFSET 0xFFFFFDC8   /* was DAT_0103cf4c (word at 0x0103CF4C); PC-relative offset: + 0x103cee0 (the pc) = 0x0103CCA8 */
#define ADDRESS_OF_swvVertexBuffer_SetColors_OFFSET 0x00000084   /* was DAT_0103cf50 (word at 0x0103CF50); PC-relative offset: + 0x103ceec (the pc) = 0x0103CF70 */
#define ADDRESS_OF_swvVertexBuffer_GetDefaultColor_OFFSET 0xFFFFFE1C   /* was DAT_0103cf54 (word at 0x0103CF54); PC-relative offset: + 0x103cef8 (the pc) = 0x0103CD14 */
#define ADDRESS_OF_swvVertexBuffer_SetDefaultColor_OFFSET 0x000000D8   /* was DAT_0103cf58 (word at 0x0103CF58); PC-relative offset: + 0x103cf04 (the pc) = 0x0103CFDC */
#define ADDRESS_OF_swvVertexBuffer_GetVertexCount_OFFSET 0xFFFFFF88   /* was DAT_0103cf5c (word at 0x0103CF5C); PC-relative offset: + 0x103cf10 (the pc) = 0x0103CE98 */
#define ADDRESS_OF_swvVertexBuffer_GetPositions_OFFSET 0xFFFFFE7C   /* was DAT_0103cf60 (word at 0x0103CF60); PC-relative offset: + 0x103cf1c (the pc) = 0x0103CD98 */
#define ADDRESS_OF_swvVertexBuffer_SetPositions_OFFSET 0x00000134   /* was DAT_0103cf64 (word at 0x0103CF64); PC-relative offset: + 0x103cf28 (the pc) = 0x0103D05C */
#define ADDRESS_OF_swvVertexBuffer_GetTexCoords_OFFSET 0xFFFFFEE0   /* was DAT_0103cf68 (word at 0x0103CF68); PC-relative offset: + 0x103cf34 (the pc) = 0x0103CE14 */
#define ADDRESS_OF_swvVertexBuffer_SetTexCoords_OFFSET 0x000001B0   /* was DAT_0103cf6c (word at 0x0103CF6C); PC-relative offset: + 0x103cf40 (the pc) = 0x0103D0F0 */
#define ADDRESS_OF_swvWorld_GetActiveCamera_OFFSET 0xFFFFFF10   /* was DAT_0103d304 (word at 0x0103D304); PC-relative offset: + 0x103d2dc (the pc) = 0x0103D1EC */
#define ADDRESS_OF_swvWorld_SetActiveCamera_OFFSET 0x0000002C   /* was DAT_0103d308 (word at 0x0103D308); PC-relative offset: + 0x103d2e8 (the pc) = 0x0103D314 */
#define ADDRESS_OF_swvWorld_GetBackground_OFFSET 0xFFFFFF64   /* was DAT_0103d30c (word at 0x0103D30C); PC-relative offset: + 0x103d2f4 (the pc) = 0x0103D258 */
#define ADDRESS_OF_swvWorld_SetBackground_OFFSET 0x00000098   /* was DAT_0103d310 (word at 0x0103D310); PC-relative offset: + 0x103d300 (the pc) = 0x0103D398 */
#define WORD_HEXADECIMAL_04000088 0x04000088   /* was DAT_0103d588 (word at 0x0103D588); value 0x04000088 (67109000) */
#define DOUBLE_EXPONENT_MASK_SHIFTED 0xFFE00000u  /* was DAT_0103da40 (word at 0x0103DA40), in the soft-float library's literal pool: a double's exponent mask 0x7FF00000 shifted left by 1, to match a high word shifted left by 1; (MASK & ~(hi << 1)) == 0: the operand is Inf or NaN (kh_mod.h's, the same) */
#define DOUBLE_ADD_FINITE_OPERANDS_CODE 0x10000011u  /* was DAT_0103da44 (word at 0x0103DA44): the double add's control word for finite operands (0x11 add, double precision; 0x10000000 overflow), kh_mod.h's, the same */
#define DOUBLE_ADD_NONFINITE_OPERAND_CODE 0x04000011u  /* was DAT_0103da48 (word at 0x0103DA48): the double add's control word for an Inf or NaN operand (0x04000000 invalid), kh_mod.h's, the same */
#define WORD_HEXADECIMAL_04000012 0x04000012   /* was DAT_0103da4c (word at 0x0103DA4C); value 0x04000012 (67108882) */
#define WORD_HEXADECIMAL_7FF00000 0x7FF00000   /* was DAT_0103e100, DAT_0103e618 (word at 0x0103E100); value 0x7FF00000 (2146435072) */
#define WORD_HEXADECIMAL_08000014 0x08000014   /* was DAT_0103e104 (word at 0x0103E104); value 0x08000014 (134217748) */
#define WORD_HEXADECIMAL_04000014 0x04000014   /* was DAT_0103e108 (word at 0x0103E108); value 0x04000014 (67108884) */
#define WORD_HEXADECIMAL_04120019 0x04120019   /* was DAT_0103e188 (word at 0x0103E188); value 0x04120019 (68288537) */
#define WORD_HEXADECIMAL_040200C8 0x040200C8   /* was DAT_0103e22c (word at 0x0103E22C); value 0x040200C8 (67240136) */
#define WORD_HEXADECIMAL_04130019 0x04130019   /* was DAT_0103e2e8 (word at 0x0103E2E8); value 0x04130019 (68354073) */
#define WORD_HEXADECIMAL_04160019 0x04160019   /* was DAT_0103e368 (word at 0x0103E368); value 0x04160019 (68550681) */
#define WORD_HEXADECIMAL_07FF0000 0x07FF0000   /* was DAT_0103e614, DAT_0103e900 (word at 0x0103E614); value 0x07FF0000 (134152192) */
#define WORD_HEXADECIMAL_04000013 0x04000013   /* was DAT_0103e61c (word at 0x0103E61C); value 0x04000013 (67108883) */
#define WORD_HEXADECIMAL_04000015 0x04000015   /* was DAT_0103e904 (word at 0x0103E904); value 0x04000015 (67108885) */
#define WORD_HEXADECIMAL_04000017 0x04000017   /* was DAT_0103eae8 (word at 0x0103EAE8); value 0x04000017 (67108887) */
#define WORD_HEXADECIMAL_7FC00000 0x7FC00000   /* was DAT_0103ee7c (word at 0x0103EE7C); value 0x7FC00000 (2143289344) */
#define WORD_HEXADECIMAL_04000018 0x04000018   /* was DAT_0103eee4 (word at 0x0103EEE4); value 0x04000018 (67108888) */
#define WORD_HEXADECIMAL_04000004 0x04000004   /* was DAT_0103f420 (word at 0x0103F420); value 0x04000004 (67108868) */
#define WORD_HEXADECIMAL_08000004 0x08000004   /* was DAT_0103f424 (word at 0x0103F424); value 0x08000004 (134217732) */
#define WORD_HEXADECIMAL_04120009 0x04120009   /* was DAT_0103f48c (word at 0x0103F48C); value 0x04120009 (68288521) */
#define WORD_HEXADECIMAL_04020048 0x04020048   /* was DAT_0103f4f4 (word at 0x0103F4F4); value 0x04020048 (67240008) */
#define WORD_HEXADECIMAL_04130009 0x04130009   /* was DAT_0103f598 (word at 0x0103F598); value 0x04130009 (68354057) */
#define WORD_HEXADECIMAL_04160009 0x04160009   /* was DAT_0103f600 (word at 0x0103F600); value 0x04160009 (68550665) */
#define WORD_HEXADECIMAL_FE3FE0E0 0xFE3FE0E0   /* was DAT_0103f920 (word at 0x0103F920); value 0xFE3FE0E0 (-29368096) */

#define BAD_PARAMETER_ERROR_AS_POINTER ((void *)14)   /* was &DAT_0000000e: not an object, Ghidra's view of
                                                        the constant 14 (EBADPARM) loaded into a register
                                                        that is also used as a pointer; returned when the
                                                        output pointer argument is NULL */
#define SIX_AS_BYTE_POINTER ((byte *)6)               /* was &DAT_00000006: not an object, the constant 6
                                                        (the starting bit shift of a 2-bit pixel unpacking
                                                        loop) in a register Ghidra typed as byte * */

/* The literal words of the routines written from their disassembly (no Ghidra function). */
#define ADDRESS_OF_swv_Matrix4Construct_OFFSET 0x00026128   /* was DAT_0100373c (word at 0x0100373C); PC-relative offset: + 0x1003728 (the pc) = 0x01029850 */
#define ADDRESS_OF_swvRaySegment_Construct_OFFSET 0x00025F34   /* was DAT_01003958 (word at 0x01003958); PC-relative offset: + 0x1003944 (the pc) = 0x01029878 */
#define ADDRESS_OF_swvSkinBoneEntry_Construct_OFFSET 0x00025F20   /* was DAT_010039a8 (word at 0x010039A8); PC-relative offset: + 0x1003994 (the pc) = 0x010298B4 */
#define ADDRESS_OF_swvSkinBoneSet_Construct_OFFSET 0x00025EF8   /* was DAT_010039fc (word at 0x010039FC); PC-relative offset: + 0x10039e8 (the pc) = 0x010298E0 */
#define ADDRESS_OF_swv_Matrix4Destroy_OFFSET 0x00022750   /* was DAT_01009d14 (word at 0x01009D14); PC-relative offset: + 0x1009d10 (the pc) = 0x0102C460 */
#define ADDRESS_OF_swvVec3_Destroy_OFFSET_4 0x0001FEB8   /* was DAT_01009d40 (word at 0x01009D40); PC-relative offset: + 0x1009d3c (the pc) = 0x01029BF4 */
#define ADDRESS_OF_swvClipVertex_Destroy_OFFSET 0x00020254   /* was DAT_01009d6c (word at 0x01009D6C); PC-relative offset: + 0x1009d68 (the pc) = 0x01029FBC */
#define ADDRESS_OF_swvVertexStageVector_Destroy_OFFSET 0x00020AA4   /* was DAT_01009da0 (word at 0x01009DA0); PC-relative offset: + 0x1009d9c (the pc) = 0x0102A840 */
#define ADDRESS_OF_swvRendererLight_Destroy_OFFSET 0x000215B0   /* was DAT_01009dd4 (word at 0x01009DD4); PC-relative offset: + 0x1009dd0 (the pc) = 0x0102B380 */
#define ADDRESS_OF_swvRaySegment_Destroy_OFFSET 0x00022790   /* was DAT_01009df8 (word at 0x01009DF8); PC-relative offset: + 0x1009df4 (the pc) = 0x0102C584 */
#define ADDRESS_OF_swvSkinBoneEntry_Destroy_OFFSET_2 0x00022778   /* was DAT_01009e1c (word at 0x01009E1C); PC-relative offset: + 0x1009e18 (the pc) = 0x0102C590 */
#define ADDRESS_OF_swvSkinBoneSet_Destroy_OFFSET_2 0x00022760   /* was DAT_01009e40 (word at 0x01009E40); PC-relative offset: + 0x1009e3c (the pc) = 0x0102C59C */
#define DATA_AT_01001E5C_OFFSET_11 0xFFFD82F8   /* was DAT_01029b70 (word at 0x01029B70); PC-relative offset: + 0x1029b64 (the pc) = 0x01001E5C */
#define DATA_AT_01001E64_OFFSET_2 0xFFFD82D8   /* was DAT_01029be8 (word at 0x01029BE8); PC-relative offset: + 0x1029b8c (the pc) = 0x01001E64 */
#define DATA_AT_01001FC0_OFFSET_3 0xFFFD841C   /* was DAT_01029bec (word at 0x01029BEC); PC-relative offset: + 0x1029ba4 (the pc) = 0x01001FC0 */
#define DATA_AT_0100203C_OFFSET_41 0xFFFD8474   /* was DAT_01029bf0 (word at 0x01029BF0); PC-relative offset: + 0x1029bc8 (the pc) = 0x0100203C */
#define DATA_AT_01001ED4_OFFSET_3 0xFFFD8250   /* was DAT_01029cbc (word at 0x01029CBC); PC-relative offset: + 0x1029c84 (the pc) = 0x01001ED4 */
#define DATA_AT_0100203C_OFFSET_42 0xFFFD8394   /* was DAT_01029cc0 (word at 0x01029CC0); PC-relative offset: + 0x1029ca8 (the pc) = 0x0100203C */
#define DATA_AT_01001EE8_OFFSET_5 0xFFFD820C   /* was DAT_01029d14 (word at 0x01029D14); PC-relative offset: + 0x1029cdc (the pc) = 0x01001EE8 */
#define DATA_AT_0100203C_OFFSET_43 0xFFFD833C   /* was DAT_01029d18 (word at 0x01029D18); PC-relative offset: + 0x1029d00 (the pc) = 0x0100203C */
#define DATA_AT_01001FC0_OFFSET_4 0xFFFD8098   /* was DAT_01029f60 (word at 0x01029F60); PC-relative offset: + 0x1029f28 (the pc) = 0x01001FC0 */
#define DATA_AT_0100203C_OFFSET_44 0xFFFD80F0   /* was DAT_01029f64 (word at 0x01029F64); PC-relative offset: + 0x1029f4c (the pc) = 0x0100203C */
#define DATA_AT_01001FD4_OFFSET 0xFFFD8054   /* word at 0x01029FB8 (no Ghidra function); PC-relative offset: + 0x1029f80 (the pc) = 0x01001FD4 */
#define DATA_AT_0100203C_OFFSET_45 0xFFFD8068   /* was DAT_01029fd8 (word at 0x01029FD8); PC-relative offset: + 0x1029fd4 (the pc) = 0x0100203C */
#define DATA_AT_0100201C_OFFSET_2 0xFFFD800C   /* was DAT_0102a120 (word at 0x0102A120); PC-relative offset: + 0x102a010 (the pc) = 0x0100201C */
#define DATA_AT_010023E4_OFFSET_2 0xFFFD8358   /* was DAT_0102a124 (word at 0x0102A124); PC-relative offset: + 0x102a08c (the pc) = 0x010023E4 */
#define ADDRESS_OF_swv_Matrix4Destroy_OFFSET_2 0x000023C4   /* was DAT_0102a128 (word at 0x0102A128); PC-relative offset: + 0x102a09c (the pc) = 0x0102C460 */
#define DATA_AT_0100203C_OFFSET_46 0xFFFD7F6C   /* was DAT_0102a12c (word at 0x0102A12C); PC-relative offset: + 0x102a0d0 (the pc) = 0x0100203C */
#define DATA_AT_010023F8_OFFSET_2 0xFFFD8318   /* was DAT_0102a130 (word at 0x0102A130); PC-relative offset: + 0x102a0e0 (the pc) = 0x010023F8 */
#define DATA_AT_01001E5C_OFFSET_12 0xFFFD7D58   /* was DAT_0102a134 (word at 0x0102A134); PC-relative offset: + 0x102a104 (the pc) = 0x01001E5C */
#define DATA_AT_0100203C_OFFSET_47 0xFFFD7EF8   /* was DAT_0102a150 (word at 0x0102A150); PC-relative offset: + 0x102a144 (the pc) = 0x0100203C */
#define DATA_AT_01002040_OFFSET 0xFFFD7ED4   /* word at 0x0102A194 (no Ghidra function); PC-relative offset: + 0x102a16c (the pc) = 0x01002040 */
#define DATA_AT_0100206C_OFFSET 0xFFFD7EBC   /* word at 0x0102A234 (no Ghidra function); PC-relative offset: + 0x102a1b0 (the pc) = 0x0100206C */
#define ADDRESS_OF_swvProceduralImageEntry_Destroy_OFFSET 0x00002124   /* word at 0x0102A238 (no Ghidra function); PC-relative offset: + 0x102a1c4 (the pc) = 0x0102C2E8 */
#define DATA_AT_010020BC_OFFSET 0xFFFD7E68   /* word at 0x0102A27C (no Ghidra function); PC-relative offset: + 0x102a254 (the pc) = 0x010020BC */
#define DATA_AT_010020F4_OFFSET 0xFFFD7E60   /* word at 0x0102A2E8 (no Ghidra function); PC-relative offset: + 0x102a294 (the pc) = 0x010020F4 */
#define DATA_AT_01001E5C_OFFSET_15 0xFFFD7B80   /* word at 0x0102A2EC (no Ghidra function); PC-relative offset: + 0x102a2dc (the pc) = 0x01001E5C */
#define DATA_AT_0100203C_OFFSET_69 0xFFFD7D58   /* word at 0x0102A2F0 (no Ghidra function); PC-relative offset: + 0x102a2e4 (the pc) = 0x0100203C */
#define DATA_AT_0100212C_OFFSET 0xFFFD7E20   /* word at 0x0102A4A8 (no Ghidra function); PC-relative offset: + 0x102a30c (the pc) = 0x0100212C */
#define DATA_AT_010024DC_OFFSET_4 0xFFFD81A8   /* word at 0x0102A4AC (no Ghidra function); PC-relative offset: + 0x102a334 (the pc) = 0x010024DC */
#define ADDRESS_OF_swvVec3_Destroy_OFFSET_6 0xFFFFF8B0   /* word at 0x0102A4B0 (no Ghidra function); PC-relative offset: + 0x102a344 (the pc) = 0x01029BF4 */
#define DATA_AT_01001FC0_OFFSET_6 0xFFFD7C38   /* word at 0x0102A4B4 (no Ghidra function); PC-relative offset: + 0x102a388 (the pc) = 0x01001FC0 */
#define DATA_AT_0100263C_OFFSET_3 0xFFFD8280   /* word at 0x0102A4B8 (no Ghidra function); PC-relative offset: + 0x102a3bc (the pc) = 0x0100263C */
#define ADDRESS_OF_swvSkinBoneSet_Destroy_OFFSET 0x000021D0   /* word at 0x0102A4BC (no Ghidra function); PC-relative offset: + 0x102a3cc (the pc) = 0x0102C59C */
#define DATA_AT_01002600_OFFSET_3 0xFFFD81F0   /* word at 0x0102A4C0 (no Ghidra function); PC-relative offset: + 0x102a410 (the pc) = 0x01002600 */
#define DATA_AT_01002614_OFFSET_3 0xFFFD81D0   /* word at 0x0102A4C4 (no Ghidra function); PC-relative offset: + 0x102a444 (the pc) = 0x01002614 */
#define ADDRESS_OF_swvSkinBoneEntry_Destroy_OFFSET 0x0000213C   /* word at 0x0102A4C8 (no Ghidra function); PC-relative offset: + 0x102a454 (the pc) = 0x0102C590 */
#define DATA_AT_01001FAC_OFFSET_6 0xFFFD7AC4   /* was DAT_0102a52c (word at 0x0102A52C); PC-relative offset: + 0x102a4e8 (the pc) = 0x01001FAC */
#define DATA_AT_0100203C_OFFSET_48 0xFFFD7B30   /* was DAT_0102a530 (word at 0x0102A530); PC-relative offset: + 0x102a50c (the pc) = 0x0100203C */
#define DATA_AT_010021AC_OFFSET_2 0xFFFD7C60   /* word at 0x0102A5A8 (no Ghidra function); PC-relative offset: + 0x102a54c (the pc) = 0x010021AC */
#define DATA_AT_01001FAC_OFFSET_9 0xFFFD7A48   /* word at 0x0102A5AC (no Ghidra function); PC-relative offset: + 0x102a564 (the pc) = 0x01001FAC */
#define DATA_AT_0100203C_OFFSET_68 0xFFFD7AB4   /* word at 0x0102A5B0 (no Ghidra function); PC-relative offset: + 0x102a588 (the pc) = 0x0100203C */
#define DATA_AT_01001E5C_OFFSET_14 0xFFFD78CC   /* word at 0x0102A5B4 (no Ghidra function); PC-relative offset: + 0x102a590 (the pc) = 0x01001E5C */
#define DATA_AT_010021C4_OFFSET 0xFFFD7BF4   /* word at 0x0102A6C4 (no Ghidra function); PC-relative offset: + 0x102a5d0 (the pc) = 0x010021C4 */
#define DATA_AT_01001ED4_OFFSET_4 0xFFFD78AC   /* word at 0x0102A6C8 (no Ghidra function); PC-relative offset: + 0x102a628 (the pc) = 0x01001ED4 */
#define DATA_AT_0100203C_OFFSET_72 0xFFFD79F0   /* word at 0x0102A6CC (no Ghidra function); PC-relative offset: + 0x102a64c (the pc) = 0x0100203C */
#define DATA_AT_01002584_OFFSET_5 0xFFFD7F28   /* word at 0x0102A6D0 (no Ghidra function); PC-relative offset: + 0x102a65c (the pc) = 0x01002584 */
#define DATA_AT_01001EE8_OFFSET_6 0xFFFD7860   /* word at 0x0102A6D4 (no Ghidra function); PC-relative offset: + 0x102a688 (the pc) = 0x01001EE8 */
#define DATA_AT_0100220C_OFFSET_2 0xFFFD7B28   /* was DAT_0102a6f0 (word at 0x0102A6F0); PC-relative offset: + 0x102a6e4 (the pc) = 0x0100220C */
#define DATA_AT_01002210_OFFSET 0xFFFD7B04   /* word at 0x0102A7A0 (no Ghidra function); PC-relative offset: + 0x102a70c (the pc) = 0x01002210 */
#define ADDRESS_OF_swvVec3_Destroy_OFFSET_7 0xFFFFF480   /* word at 0x0102A7A4 (no Ghidra function); PC-relative offset: + 0x102a774 (the pc) = 0x01029BF4 */
#define DATA_AT_01001E5C_OFFSET_17 0xFFFD76A8   /* word at 0x0102A7C0 (no Ghidra function); PC-relative offset: + 0x102a7b4 (the pc) = 0x01001E5C */
#define DATA_AT_0100203C_OFFSET_73 0xFFFD7880   /* word at 0x0102A7C4 (no Ghidra function); PC-relative offset: + 0x102a7bc (the pc) = 0x0100203C */
#define DATA_AT_01002264_OFFSET_2 0xFFFD7A48   /* was DAT_0102a83c (word at 0x0102A83C); PC-relative offset: + 0x102a81c (the pc) = 0x01002264 */
#define DATA_AT_01002268_OFFSET_2 0xFFFD7A10   /* was DAT_0102a890 (word at 0x0102A890); PC-relative offset: + 0x102a858 (the pc) = 0x01002268 */
#define DATA_AT_0100203C_OFFSET_49 0xFFFD77BC   /* was DAT_0102a894 (word at 0x0102A894); PC-relative offset: + 0x102a880 (the pc) = 0x0100203C */
#define VTABLE_SECTION_STORED_OFFSET_2 0xFFFD7948   /* was DAT_0102a9ac (word at 0x0102A9AC); PC-relative offset: + 0x102a98c (the pc) = 0x010022D4 */
#define VTABLE_SECTION_ZLIB_OFFSET_2 0xFFFD7918   /* was DAT_0102aa00 (word at 0x0102AA00); PC-relative offset: + 0x102a9c8 (the pc) = 0x010022E0 */
#define DATA_AT_010022EC_OFFSET 0xFFFD78D0   /* was DAT_0102aa44 (word at 0x0102AA44); PC-relative offset: + 0x102aa1c (the pc) = 0x010022EC */
#define DATA_AT_01002348_OFFSET_3 0xFFFD7884   /* was DAT_0102aafc (word at 0x0102AAFC); PC-relative offset: + 0x102aac4 (the pc) = 0x01002348 */
#define DATA_AT_0100203C_OFFSET_50 0xFFFD7554   /* was DAT_0102ab00 (word at 0x0102AB00); PC-relative offset: + 0x102aae8 (the pc) = 0x0100203C */
#define DATA_AT_0100235C_OFFSET_2 0xFFFD7840   /* was DAT_0102ac70 (word at 0x0102AC70); PC-relative offset: + 0x102ab1c (the pc) = 0x0100235C */
#define DATA_AT_010024F0_OFFSET 0xFFFD79C4   /* was DAT_0102ac74 (word at 0x0102AC74); PC-relative offset: + 0x102ab2c (the pc) = 0x010024F0 */
#define DATA_AT_0100203C_OFFSET_51 0xFFFD74EC   /* was DAT_0102ac78 (word at 0x0102AC78); PC-relative offset: + 0x102ab50 (the pc) = 0x0100203C */
#define DATA_AT_01001FAC_OFFSET_7 0xFFFD744C   /* was DAT_0102ac7c (word at 0x0102AC7C); PC-relative offset: + 0x102ab60 (the pc) = 0x01001FAC */
#define DATA_AT_01001EFC_OFFSET_2 0xFFFD7370   /* was DAT_0102ac80 (word at 0x0102AC80); PC-relative offset: + 0x102ab8c (the pc) = 0x01001EFC */
#define DATA_AT_01002570_OFFSET_2 0xFFFD7994   /* was DAT_0102ac84 (word at 0x0102AC84); PC-relative offset: + 0x102abdc (the pc) = 0x01002570 */
#define ADDRESS_OF_swvVertexStageVector_Destroy_OFFSET_2 0xFFFFFC54   /* was DAT_0102ac88 (word at 0x0102AC88); PC-relative offset: + 0x102abec (the pc) = 0x0102A840 */
#define DATA_AT_01002360_OFFSET 0xFFFD76BC   /* word at 0x0102AD00 (no Ghidra function); PC-relative offset: + 0x102aca4 (the pc) = 0x01002360 */
#define DATA_AT_01001ED4_OFFSET_5 0xFFFD7218   /* word at 0x0102AD04 (no Ghidra function); PC-relative offset: + 0x102acbc (the pc) = 0x01001ED4 */
#define DATA_AT_0100203C_OFFSET_74 0xFFFD735C   /* word at 0x0102AD08 (no Ghidra function); PC-relative offset: + 0x102ace0 (the pc) = 0x0100203C */
#define DATA_AT_01002398_OFFSET_2 0xFFFD7674   /* was DAT_0102af74 (word at 0x0102AF74); PC-relative offset: + 0x102ad24 (the pc) = 0x01002398 */
#define ADDRESS_OF_swvRendererVertex_Destroy_OFFSET 0xFFFFF094   /* was DAT_0102af78 (word at 0x0102AF78); PC-relative offset: + 0x102ad70 (the pc) = 0x01029E04 */
#define DATA_AT_01001FC0_OFFSET_5 0xFFFD7228   /* was DAT_0102af7c (word at 0x0102AF7C); PC-relative offset: + 0x102ad98 (the pc) = 0x01001FC0 */
#define DATA_AT_0100203C_OFFSET_52 0xFFFD7280   /* was DAT_0102af80 (word at 0x0102AF80); PC-relative offset: + 0x102adbc (the pc) = 0x0100203C */
#define DATA_AT_010025C0_OFFSET_2 0xFFFD77F0   /* was DAT_0102af84 (word at 0x0102AF84); PC-relative offset: + 0x102add0 (the pc) = 0x010025C0 */
#define ADDRESS_OF_swvRendererLight_Destroy_OFFSET_2 0x000005A0   /* was DAT_0102af88 (word at 0x0102AF88); PC-relative offset: + 0x102ade0 (the pc) = 0x0102B380 */
#define DATA_AT_010024DC_OFFSET_3 0xFFFD76B8   /* was DAT_0102af8c (word at 0x0102AF8C); PC-relative offset: + 0x102ae24 (the pc) = 0x010024DC */
#define ADDRESS_OF_swvVec3_Destroy_OFFSET_5 0xFFFFEDC0   /* was DAT_0102af90 (word at 0x0102AF90); PC-relative offset: + 0x102ae34 (the pc) = 0x01029BF4 */
#define DATA_AT_01001FAC_OFFSET_8 0xFFFD7134   /* was DAT_0102af94 (word at 0x0102AF94); PC-relative offset: + 0x102ae78 (the pc) = 0x01001FAC */
#define ADDRESS_OF_swvVertexStage_Destroy_OFFSET 0xFFFFFC68   /* was DAT_0102af98 (word at 0x0102AF98); PC-relative offset: + 0x102ae9c (the pc) = 0x0102AB04 */
#define DATA_AT_01002518_OFFSET_2 0xFFFD7628   /* was DAT_0102afa0 (word at 0x0102AFA0); PC-relative offset: + 0x102aef0 (the pc) = 0x01002518 */
#define ADDRESS_OF_swvClipVertex_Destroy_OFFSET_2 0xFFFFF0BC   /* was DAT_0102afa4 (word at 0x0102AFA4); PC-relative offset: + 0x102af00 (the pc) = 0x01029FBC */
#define DATA_AT_01002650_OFFSET_2 0xFFFD7710   /* was DAT_0102afa8 (word at 0x0102AFA8); PC-relative offset: + 0x102af40 (the pc) = 0x01002650 */
#define DATA_AT_010023CC_OFFSET_3 0xFFFD7408   /* was DAT_0102affc (word at 0x0102AFFC); PC-relative offset: + 0x102afc4 (the pc) = 0x010023CC */
#define DATA_AT_0100203C_OFFSET_53 0xFFFD7054   /* was DAT_0102b000 (word at 0x0102B000); PC-relative offset: + 0x102afe8 (the pc) = 0x0100203C */
#define DATA_AT_010023E0_OFFSET_2 0xFFFD73C4   /* was DAT_0102b0b4 (word at 0x0102B0B4); PC-relative offset: + 0x102b01c (the pc) = 0x010023E0 */
#define DATA_AT_01002664_OFFSET_2 0xFFFD75EC   /* was DAT_0102b0b8 (word at 0x0102B0B8); PC-relative offset: + 0x102b078 (the pc) = 0x01002664 */
#define DATA_AT_0100203C_OFFSET_54 0xFFFD6FA0   /* was DAT_0102b0bc (word at 0x0102B0BC); PC-relative offset: + 0x102b09c (the pc) = 0x0100203C */
#define DATA_AT_010023E4_OFFSET_3 0xFFFD730C   /* was DAT_0102b130 (word at 0x0102B130); PC-relative offset: + 0x102b0d8 (the pc) = 0x010023E4 */
#define ADDRESS_OF_swv_Matrix4Destroy_OFFSET_3 0x00001378   /* was DAT_0102b134 (word at 0x0102B134); PC-relative offset: + 0x102b0e8 (the pc) = 0x0102C460 */
#define DATA_AT_0100203C_OFFSET_55 0xFFFD6F20   /* was DAT_0102b138 (word at 0x0102B138); PC-relative offset: + 0x102b11c (the pc) = 0x0100203C */
#define DATA_AT_010023F8_OFFSET_3 0xFFFD72A4   /* was DAT_0102b18c (word at 0x0102B18C); PC-relative offset: + 0x102b154 (the pc) = 0x010023F8 */
#define DATA_AT_0100203C_OFFSET_56 0xFFFD6EC4   /* was DAT_0102b190 (word at 0x0102B190); PC-relative offset: + 0x102b178 (the pc) = 0x0100203C */
#define DATA_AT_0100203C_OFFSET_57 0xFFFD6E48   /* was DAT_0102b200 (word at 0x0102B200); PC-relative offset: + 0x102b1f4 (the pc) = 0x0100203C */
#define DATA_AT_01002410_OFFSET_2 0xFFFD71F4   /* was DAT_0102b314 (word at 0x0102B314); PC-relative offset: + 0x102b21c (the pc) = 0x01002410 */
#define DATA_AT_01001EC0_OFFSET_3 0xFFFD6C28   /* was DAT_0102b318 (word at 0x0102B318); PC-relative offset: + 0x102b298 (the pc) = 0x01001EC0 */
#define DATA_AT_0100203C_OFFSET_58 0xFFFD6D80   /* was DAT_0102b31c (word at 0x0102B31C); PC-relative offset: + 0x102b2bc (the pc) = 0x0100203C */
#define DATA_AT_01002598_OFFSET_2 0xFFFD72CC   /* was DAT_0102b320 (word at 0x0102B320); PC-relative offset: + 0x102b2cc (the pc) = 0x01002598 */
#define DATA_AT_01002454_OFFSET 0xFFFD7118   /* word at 0x0102B37C (no Ghidra function); PC-relative offset: + 0x102b33c (the pc) = 0x01002454 */
#define DATA_AT_010024D8_OFFSET_2 0xFFFD7098   /* was DAT_0102b4b8 (word at 0x0102B4B8); PC-relative offset: + 0x102b440 (the pc) = 0x010024D8 */
#define DATA_AT_010025D4_OFFSET 0xFFFD7154   /* was DAT_0102b4bc (word at 0x0102B4BC); PC-relative offset: + 0x102b480 (the pc) = 0x010025D4 */
#define DATA_AT_0100203C_OFFSET_59 0xFFFD6B98   /* was DAT_0102b4c0 (word at 0x0102B4C0); PC-relative offset: + 0x102b4a4 (the pc) = 0x0100203C */
#define DATA_AT_01002584_OFFSET_4 0xFFFD6B88   /* was DAT_0102ba34 (word at 0x0102BA34); PC-relative offset: + 0x102b9fc (the pc) = 0x01002584 */
#define DATA_AT_0100203C_OFFSET_60 0xFFFD661C   /* was DAT_0102ba38 (word at 0x0102BA38); PC-relative offset: + 0x102ba20 (the pc) = 0x0100203C */
#define DATA_AT_01002598_OFFSET_3 0xFFFD6B44   /* was DAT_0102ba8c (word at 0x0102BA8C); PC-relative offset: + 0x102ba54 (the pc) = 0x01002598 */
#define DATA_AT_0100203C_OFFSET_61 0xFFFD65C4   /* was DAT_0102ba90 (word at 0x0102BA90); PC-relative offset: + 0x102ba78 (the pc) = 0x0100203C */
#define DATA_AT_010025E8_OFFSET_3 0xFFFD6900   /* was DAT_0102bd40 (word at 0x0102BD40); PC-relative offset: + 0x102bce8 (the pc) = 0x010025E8 */
#define ADDRESS_OF_swvRaySegment_Destroy_OFFSET_2 0x0000088C   /* was DAT_0102bd44 (word at 0x0102BD44); PC-relative offset: + 0x102bcf8 (the pc) = 0x0102C584 */
#define DATA_AT_0100203C_OFFSET_62 0xFFFD6310   /* was DAT_0102bd48 (word at 0x0102BD48); PC-relative offset: + 0x102bd2c (the pc) = 0x0100203C */
#define DATA_AT_010025E8_OFFSET_4 0xFFFD6880   /* was DAT_0102bdc4 (word at 0x0102BDC4); PC-relative offset: + 0x102bd68 (the pc) = 0x010025E8 */
#define ADDRESS_OF_swvRaySegment_Destroy_OFFSET_3 0x0000080C   /* was DAT_0102bdc8 (word at 0x0102BDC8); PC-relative offset: + 0x102bd78 (the pc) = 0x0102C584 */
#define DATA_AT_0100203C_OFFSET_63 0xFFFD6290   /* was DAT_0102bdcc (word at 0x0102BDCC); PC-relative offset: + 0x102bdac (the pc) = 0x0100203C */
#define DATA_AT_01002600_OFFSET_2 0xFFFD6818   /* was DAT_0102be20 (word at 0x0102BE20); PC-relative offset: + 0x102bde8 (the pc) = 0x01002600 */
#define DATA_AT_01002614_OFFSET_2 0xFFFD67D8   /* was DAT_0102be94 (word at 0x0102BE94); PC-relative offset: + 0x102be3c (the pc) = 0x01002614 */
#define ADDRESS_OF_swvSkinBoneEntry_Destroy_OFFSET_3 0x00000744   /* was DAT_0102be98 (word at 0x0102BE98); PC-relative offset: + 0x102be4c (the pc) = 0x0102C590 */
#define DATA_AT_01002628_OFFSET_4 0xFFFD6774   /* was DAT_0102beec (word at 0x0102BEEC); PC-relative offset: + 0x102beb4 (the pc) = 0x01002628 */
#define DATA_AT_0100203C_OFFSET_64 0xFFFD6164   /* was DAT_0102bef0 (word at 0x0102BEF0); PC-relative offset: + 0x102bed8 (the pc) = 0x0100203C */
#define DATA_AT_01002664_OFFSET_3 0xFFFD662C   /* was DAT_0102c070 (word at 0x0102C070); PC-relative offset: + 0x102c038 (the pc) = 0x01002664 */
#define DATA_AT_0100203C_OFFSET_65 0xFFFD5FE0   /* was DAT_0102c074 (word at 0x0102C074); PC-relative offset: + 0x102c05c (the pc) = 0x0100203C */
#define DATA_AT_01002678_OFFSET 0xFFFD65E8   /* word at 0x0102C0B8 (no Ghidra function); PC-relative offset: + 0x102c090 (the pc) = 0x01002678 */
#define DATA_AT_010026B0_OFFSET 0xFFFD65DC   /* word at 0x0102C1CC (no Ghidra function); PC-relative offset: + 0x102c0d4 (the pc) = 0x010026B0 */
#define DATA_AT_0100252C_OFFSET_6 0xFFFD63D0   /* word at 0x0102C1D0 (no Ghidra function); PC-relative offset: + 0x102c15c (the pc) = 0x0100252C */
#define DATA_AT_0100203C_OFFSET_70 0xFFFD5EBC   /* word at 0x0102C1D4 (no Ghidra function); PC-relative offset: + 0x102c180 (the pc) = 0x0100203C */
#define DATA_AT_0100255C_OFFSET_6 0xFFFD63CC   /* word at 0x0102C1D8 (no Ghidra function); PC-relative offset: + 0x102c190 (the pc) = 0x0100255C */
#define DATA_AT_010027D0_OFFSET_2 0xFFFD643C   /* was DAT_0102c410 (word at 0x0102C410); PC-relative offset: + 0x102c394 (the pc) = 0x010027D0 */
#define DATA_AT_010024C4_OFFSET_3 0xFFFD60F8   /* was DAT_0102c414 (word at 0x0102C414); PC-relative offset: + 0x102c3cc (the pc) = 0x010024C4 */
#define DATA_AT_0100203C_OFFSET_66 0xFFFD5C4C   /* was DAT_0102c418 (word at 0x0102C418); PC-relative offset: + 0x102c3f0 (the pc) = 0x0100203C */
#define DATA_AT_01002810_OFFSET 0xFFFD63DC   /* word at 0x0102C45C (no Ghidra function); PC-relative offset: + 0x102c434 (the pc) = 0x01002810 */

/* ---- Double-precision literal pairs (low word, high word), named by value ----------------
   The first naming pass missed these pairs and named each word on its own. */
#define ZERO_DOUBLE_LOW_WORD 0x00000000   /* was DAT_010006f4, DAT_010007fc, DAT_01000870, DAT_01000914, DAT_01001360, DAT_010019c0, DAT_01008444, DAT_0101f3d8, DAT_0102eda4 (word at 0x010006F4); with the word at 0x010006F8: the double 0.0 = 0x0000000000000000 */
#define ZERO_DOUBLE_HIGH_WORD 0x00000000   /* was DAT_010006f8, DAT_01000800, DAT_01000874, DAT_01000918, DAT_01001364, DAT_010019c4, DAT_01008448, DAT_0101f3dc, DAT_0102eda8 (word at 0x010006F8); with the word at 0x010006F4: the double 0.0 = 0x0000000000000000 */
#define ONE_DOUBLE_LOW_WORD 0x00000000   /* was DAT_01000efc, DAT_0100199c (word at 0x01000EFC); with the word at 0x01000F00: the double 1.0 = 0x3FF0000000000000 */
#define ONE_DOUBLE_HIGH_WORD 0x3FF00000   /* was DAT_01000f00, DAT_010019a0 (word at 0x01000F00); with the word at 0x01000EFC: the double 1.0 = 0x3FF0000000000000 */
#define HALF_DOUBLE_LOW_WORD 0x00000000   /* was DAT_01000f0c, DAT_010013a0, DAT_010015e4 (word at 0x01000F0C); with the word at 0x01000F10: the double 0.5 = 0x3FE0000000000000 */
#define HALF_DOUBLE_HIGH_WORD 0x3FE00000   /* was DAT_01000f10, DAT_010013a4, DAT_010015e8 (word at 0x01000F10); with the word at 0x01000F0C: the double 0.5 = 0x3FE0000000000000 */
#define COS_KERNEL_QX_LOW_WORD 0x00000000u   /* was DAT_01000f14 (word at 0x01000F14): with the word at 0x01000F18: the double 0.28125, math_kernel_cos's qx above |x| = 0.78125; kh_mod.h's COS_KERNEL_QX_LOW_WORD, the same */
#define COS_KERNEL_QX_HIGH_WORD 0x3FD20000   /* was DAT_01000f18 (word at 0x01000F18): with the word at 0x01000F14: the double 0.28125, math_kernel_cos's qx above |x| = 0.78125; kh_mod.h's COS_KERNEL_QX_HIGH_WORD, the same */
#define TWO_TO_THE_54_LOW_WORD 0x00000000u   /* was DAT_01000f8c (word at 0x01000F8C): with the word at 0x01000F90: the double 2^54 (fdlibm's two54), math_frexp's scale for a subnormal x */
#define TWO_TO_THE_54_HIGH_WORD 0x43500000u   /* was DAT_01000f90 (word at 0x01000F90): with the word at 0x01000F8C: the double 2^54 (fdlibm's two54), math_frexp's scale for a subnormal x */
#define THREE_QUARTER_PI_HIGH_WORD 0x4002D97C   /* was DAT_0100136c (word at 0x0100136C): the high word of 3pi/4: math_rem_pio2's bound for the one-step reduction (Ghidra had paired it with the word before, QUARTER_PI_HIGH_WORD, as one double); kh_mod.h's THREE_QUARTER_PI_HIGH_WORD, the same */
#define HALF_PI_FIRST_33_BITS_LOW_WORD 0x54400000u   /* was DAT_01001370 (word at 0x01001370): with the word at 0x01001374: fdlibm's pio2_1, the first 33 bits of pi/2 (math_rem_pio2); kh_mod.h's HALF_PI_FIRST_33_BITS_LOW_WORD, the same */
#define HALF_PI_FIRST_33_BITS_HIGH_WORD 0x3FF921FBu   /* was DAT_01001374 (word at 0x01001374): with the word at 0x01001370: fdlibm's pio2_1, the first 33 bits of pi/2 (math_rem_pio2); kh_mod.h's HALF_PI_FIRST_33_BITS_HIGH_WORD, the same */
#define HALF_PI_FIRST_33_BITS_TAIL_LOW_WORD 0x1A626331u   /* was DAT_01001384 (word at 0x01001384): with the word at 0x01001388: fdlibm's pio2_1t, pi/2 - pio2_1 (math_rem_pio2); kh_mod.h's HALF_PI_FIRST_33_BITS_TAIL_LOW_WORD, the same */
#define HALF_PI_FIRST_33_BITS_TAIL_HIGH_WORD 0x3DD0B461u   /* was DAT_01001388 (word at 0x01001388): with the word at 0x01001384: fdlibm's pio2_1t, pi/2 - pio2_1 (math_rem_pio2); kh_mod.h's HALF_PI_FIRST_33_BITS_TAIL_HIGH_WORD, the same */
#define HALF_PI_SECOND_33_BITS_LOW_WORD 0x1A600000u   /* was DAT_0100138c (word at 0x0100138C): with the word at 0x01001390: fdlibm's pio2_2, the second 33 bits of pi/2 (math_rem_pio2); kh_mod.h's HALF_PI_SECOND_33_BITS_LOW_WORD, the same */
#define HALF_PI_SECOND_33_BITS_HIGH_WORD 0x3DD0B461u   /* was DAT_01001390 (word at 0x01001390): with the word at 0x0100138C: fdlibm's pio2_2, the second 33 bits of pi/2 (math_rem_pio2); kh_mod.h's HALF_PI_SECOND_33_BITS_HIGH_WORD, the same */
#define TWO_OVER_PI_LOW_WORD 0x6DC9C883u   /* was DAT_01001398 (word at 0x01001398): with the word at 0x0100139C: the double 2/pi = 0x3FE45F306DC9C883 (math_rem_pio2's invpio2); kh_mod.h's TWO_OVER_PI_LOW_WORD, the same */
#define TWO_OVER_PI_HIGH_WORD 0x3FE45F30u   /* was DAT_0100139c (word at 0x0100139C): with the word at 0x01001398: the double 2/pi = 0x3FE45F306DC9C883 (math_rem_pio2's invpio2); kh_mod.h's TWO_OVER_PI_HIGH_WORD, the same */
#define REDUCTION_CONSTANT_HIGH_PART_LOW_WORD 0x40000000u   /* was DAT_010013b4 (word at 0x010013B4): with the word at 0x010013B8: the high part of REDUCTION_CONSTANT (math_rem_pio2's large arguments); kh_mod.h's REDUCTION_CONSTANT_HIGH_PART_LOW_WORD, the same */
#define REDUCTION_CONSTANT_HIGH_PART_HIGH_WORD 0x3FDB4445u   /* was DAT_010013b8 (word at 0x010013B8): with the word at 0x010013B4: the high part of REDUCTION_CONSTANT (math_rem_pio2's large arguments); kh_mod.h's REDUCTION_CONSTANT_HIGH_PART_HIGH_WORD, the same */
#define REDUCTION_CONSTANT_LOW_PART_LOW_WORD 0x90000000u   /* was DAT_010013bc (word at 0x010013BC): with the word at 0x010013C0: the low part of REDUCTION_CONSTANT (math_rem_pio2's large arguments); kh_mod.h's REDUCTION_CONSTANT_LOW_PART_LOW_WORD, the same */
#define REDUCTION_CONSTANT_LOW_PART_HIGH_WORD 0xBE1DBFB1u   /* was DAT_010013c0 (word at 0x010013C0): with the word at 0x010013BC: the low part of REDUCTION_CONSTANT (math_rem_pio2's large arguments); kh_mod.h's REDUCTION_CONSTANT_LOW_PART_HIGH_WORD, the same */
#define REDUCTION_PERIOD_LOW_WORD 0xA740A5A7u   /* was DAT_010013c4 (word at 0x010013C4): with the word at 0x010013C8: K, math_rem_pio2's period for its large arguments (GUESS: what it stands for); kh_mod.h's REDUCTION_PERIOD_LOW_WORD, the same */
#define REDUCTION_PERIOD_HIGH_WORD 0x40056A4Au   /* was DAT_010013c8 (word at 0x010013C8): with the word at 0x010013C4: K, math_rem_pio2's period for its large arguments (GUESS: what it stands for); kh_mod.h's REDUCTION_PERIOD_HIGH_WORD, the same */
#define EIGHT_DOUBLE_LOW_WORD 0x00000000   /* was DAT_01001454 (word at 0x01001454); with the word at 0x01001458: the double 8.0 = 0x4020000000000000 */
#define EIGHT_DOUBLE_HIGH_WORD 0x40200000   /* was DAT_01001458 (word at 0x01001458); with the word at 0x01001454: the double 8.0 = 0x4020000000000000 */
#define NINE_DOUBLE_LOW_WORD 0x00000000   /* was DAT_0100145c (word at 0x0100145C); with the word at 0x01001460: the double 9.0 = 0x4022000000000000 */
#define NINE_DOUBLE_HIGH_WORD 0x40220000   /* was DAT_01001460 (word at 0x01001460); with the word at 0x0100145C: the double 9.0 = 0x4022000000000000 */
#define REDUCTION_QUARTER_PERIOD_LOW_WORD 0xA740A5A7u   /* was DAT_01001464 (word at 0x01001464): with the word at 0x01001468: K/4 (math_rem_pio2's large arguments); kh_mod.h's REDUCTION_QUARTER_PERIOD_LOW_WORD, the same */
#define REDUCTION_QUARTER_PERIOD_HIGH_WORD 0x3FE56A4Au   /* was DAT_01001468 (word at 0x01001468): with the word at 0x01001464: K/4 (math_rem_pio2's large arguments); kh_mod.h's REDUCTION_QUARTER_PERIOD_HIGH_WORD, the same */
#define REDUCTION_CONSTANT_LOW_WORD 0x3E2404E7u   /* was DAT_0100146c (word at 0x0100146C): with the word at 0x01001470: C = K / 2pi, math_rem_pio2's large arguments' scale (GUESS: what it stands for); kh_mod.h's REDUCTION_CONSTANT_LOW_WORD, the same */
#define REDUCTION_CONSTANT_HIGH_WORD 0x3FDB4445u   /* was DAT_01001470 (word at 0x01001470): with the word at 0x0100146C: C = K / 2pi, math_rem_pio2's large arguments' scale (GUESS: what it stands for); kh_mod.h's REDUCTION_CONSTANT_HIGH_WORD, the same */
#define SIN_KERNEL_S1_LOW_WORD 0x55555549u   /* was DAT_010015dc (word at 0x010015DC): with the word at 0x010015E0: fdlibm's S1 = -1/6, the sine kernel's first coefficient (math_kernel_sin); kh_mod.h's SIN_KERNEL_S1_LOW_WORD, the same */
#define SIN_KERNEL_S1_HIGH_WORD 0xBFC55555u   /* was DAT_010015e0 (word at 0x010015E0): with the word at 0x010015DC: fdlibm's S1 = -1/6, the sine kernel's first coefficient (math_kernel_sin); kh_mod.h's SIN_KERNEL_S1_HIGH_WORD, the same */
#define DOUBLE_MINUS_ONE_LOW_WORD 0x00000000   /* was DAT_010019a4 (word at 0x010019A4); with the word at 0x010019A8: the double -1.0 = 0xBFF0000000000000 */
#define DOUBLE_MINUS_ONE_HIGH_WORD 0xBFF00000   /* was DAT_010019a8 (word at 0x010019A8); with the word at 0x010019A4: the double -1.0 = 0xBFF0000000000000 */
#define QUARTER_PI_DOUBLE_LOW_WORD 0x54442D18   /* was DAT_010019b0 (word at 0x010019B0); with the word at 0x010019B4: the double 0.7853981633974483 = 0x3FE921FB54442D18 */
#define QUARTER_PI_DOUBLE_HIGH_WORD 0x3FE921FB   /* was DAT_010019b4 (word at 0x010019B4); with the word at 0x010019B0: the double 0.7853981633974483 = 0x3FE921FB54442D18 */
#define QUARTER_PI_TAIL_LOW_WORD 0x33145C07u   /* was DAT_010019b8 (word at 0x010019B8): with the word at 0x010019BC: fdlibm's pio4lo, pi/4 - QUARTER_PI_DOUBLE (math_kernel_tan) */
#define QUARTER_PI_TAIL_HIGH_WORD 0x3C81A626u   /* was DAT_010019bc (word at 0x010019BC): with the word at 0x010019B8: fdlibm's pio4lo, pi/4 - QUARTER_PI_DOUBLE (math_kernel_tan) */
#define TAN_KERNEL_T0_LOW_WORD 0x55555563u   /* was DAT_010019d0 (word at 0x010019D0): with the word at 0x010019D4: fdlibm's T[0], about 1/3, the tangent kernel's first coefficient (math_kernel_tan) */
#define TAN_KERNEL_T0_HIGH_WORD 0x3FD55555u   /* was DAT_010019d4 (word at 0x010019D4): with the word at 0x010019D0: fdlibm's T[0], about 1/3, the tangent kernel's first coefficient (math_kernel_tan) */
#define TWO_DOUBLE_LOW_WORD 0x00000000   /* was DAT_010019d8 (word at 0x010019D8); with the word at 0x010019DC: the double 2.0 = 0x4000000000000000 */
#define TWO_DOUBLE_HIGH_WORD 0x40000000   /* was DAT_010019dc (word at 0x010019DC); with the word at 0x010019D8: the double 2.0 = 0x4000000000000000 */
#define WORD_HEXADECIMAL_C6FFFE00 0xC6FFFE00   /* was DAT_01005eb4 (word at 0x01005EB4); value 0xC6FFFE00, the float -32767.0 */
#define WORD_HEXADECIMAL_37FBA882 0x37FBA882   /* was DAT_01024694 (word at 0x01024694); the float 3.0e-5 (swv_QuaternionSlerp's smallest sin(omega)) */
#define DATA_AT_01002324_OFFSET 0xFFFD78C4   /* was DAT_0102aaa0 (word at 0x0102AAA0); PC-relative offset: + 0x102aa60 (the pc) = 0x01002324 */
#define DATA_AT_01001E5C_OFFSET_13 0xFFFD73D8   /* was DAT_0102aaa4 (word at 0x0102AAA4); PC-relative offset: + 0x102aa84 (the pc) = 0x01001E5C */
#define DATA_AT_0100203C_OFFSET_67 0xFFFD75B0   /* was DAT_0102aaa8 (word at 0x0102AAA8); PC-relative offset: + 0x102aa8c (the pc) = 0x0100203C */
#define WORD_HEXADECIMAL_3FB8AA3B 0x3FB8AA3B   /* was DAT_0102f3c0 (word at 0x0102F3C0); value 0x3FB8AA3B (1069066811) */
#define WORD_HEXADECIMAL_48A005A5 0x48A005A5   /* was DAT_0102f3cc (word at 0x0102F3CC); value 0x48A005A5 (1218446757) */
#define WORD_HEXADECIMAL_44DAA935 0x44DAA935   /* was DAT_0102f3d0 (word at 0x0102F3D0); value 0x44DAA935 (1155180853) */
#define DOUBLE_NOT_A_NUMBER_LOW_WORD 0x00000000   /* was DAT_0103ee74 (word at 0x0103EE74); with the word at 0x0103EE78: the double nan = 0x7FF8000000000000 */
#define DOUBLE_NOT_A_NUMBER_HIGH_WORD 0x7FF80000   /* was DAT_0103ee78 (word at 0x0103EE78); with the word at 0x0103EE74: the double nan = 0x7FF8000000000000 */

/* The C library's math (fdlibm; math_cos, math_sin, math_tan, math_sqrt and their kernels, swv21brew.c):
   the words Ghidra had not named, the errno values, the coefficient tables and the doubles the code
   passes to the soft-float routines, as float64. The same values as kh.mod's (kh_mod.h's names). */
#define HALF_PI_SECOND_33_BITS_TAIL_LOW_WORD  0x2E037073u  /* word at 0x0100137C, with the word at 0x01001380: fdlibm's pio2_2t, pi/2 - pio2_1 - pio2_2 (math_rem_pio2); kh_mod.h's, the same */
#define HALF_PI_SECOND_33_BITS_TAIL_HIGH_WORD 0x3BA3198Au  /* word at 0x01001380 */
#define NAN_DOUBLE_LOW_WORD  0x00000001u   /* words at 0x01000624, 0x01000808, 0x01000878 and 0x01000920 (the first was INTEGER_1), with the high words after them: the quiet NaN 0x7FF80000_00000001 math_cos, math_sin, math_sqrt and math_tan return for an argument outside their domain, after errno = EDOM; kh_mod.h's NAN_DOUBLE_LOW_WORD, the same */
#define NAN_DOUBLE_HIGH_WORD 0x7FF80000u   /* words at 0x01000628, 0x0100080C, 0x0100087C and 0x01000924 */
#define ERRNO_EDOM   1   /* errno: an argument outside the function's domain (the ARM C library's EDOM); kh_mod.h's, the same */
#define ERRNO_ERANGE 2   /* errno: a result out of range (the ARM C library's ERANGE; double_to_float_checked) */
static const int32 ATAN_P_TABLE[4] = {   /* 0x010409D0: swv_FixedAtan's p0 - p3 (Cody and Waite's ATAN, 16.16: -13.6888, -20.5059, -8.4946, -0.8376); was WORD_HEXADECIMAL_00011A18, the PC-relative offset at 0x0102F078 (+ 0x102efb8) */
  (int32)0xFFF24FAE,(int32)0xFFEB7E81,(int32)0xFFF78161,(int32)0xFFFF2995
};
static const int32 ATAN_Q_TABLE[5] = {   /* 0x010409E0: swv_FixedAtan's q0 - q3 and the leading 1.0 (Cody and Waite's ATAN, 16.16: 41.0663, 86.1573, 59.5784, 15.0240, 1.0); was WORD_HEXADECIMAL_00011A9C, the PC-relative offset at 0x0102F074 (+ 0x102ef44) */
  0x002910FA,0x00562848,0x003B9415,0x000F0625,0x00010000
};
static const int32 ATAN_OFFSET_TABLE[4] = {   /* 0x010409F4: swv_FixedAtan's a[N] (0, pi/6, pi/2, pi/3 in 16.16); was DATA_AT_010409F4_OFFSET, the PC-relative offset at 0x0102F07C (+ 0x102f05c) */
  0x00000000,0x0000860B,0x00019220,0x00010C15
};
static const uint32 COS_KERNEL_TABLE[12] = {   /* 0x01042864: math_kernel_cos's six coefficients C1 - C6 (fdlibm's), kh_mod.h's, the same */
  0x5555554C,0x3FA55555,0x16C15177,0xBF56C16C,0x19CB1590,0x3EFA01A0,0x809C52AD,0xBE927E4F,
  0xBDB4B1C4,0x3E21EE9E,0xBE8838D4,0xBDA8FAE9
};
static const uint32 LARGE_ARGUMENT_SCALE_TABLE[36] = {   /* 0x01042894: math_rem_pio2's scales for |x| >= 2^106, kh_mod.h's, the same */
  0x66C0E65C,0x3CA03923,0x486F5BA8,0x3954C2B1,0xCAF7C76B,0xB6254068,0x84BD9AC5,0x32E39207,
  0x1EFD4BE4,0x2FA6702F,0x7AC65E97,0xAC491D0B,0xAA3BC92E,0x2903BD1A,0xC9A22250,0xA5DEF596,
  0x9555FDD5,0x22A2B780,0x046A611E,0x9F638C87,0x916FA3B6,0x1BFEC8DD,0xDC0E352B,0x18D6C252,
  0xB54C4D89,0x958977F8,0x4C55AC6B,0x91CAAFB6,0x593C7F16,0x8EF7690B,0x41E9C6C7,0x0BE571A3,
  0x8851AAAD,0x88A3BDD9,0x94F3DE7D,0x0562D533
};
static const uint32 HALF_PI_PIECES_TABLE[12] = {   /* 0x01042924: pi/2 in 33-bit pieces, each with its tail (pio2_1, pio2_1t, pio2_2, pio2_2t, pio2_3, pio2_3t), math_rem_pio2's, kh_mod.h's, the same */
  0x54400000,0x3FF921FB,0x1A626331,0x3DD0B461,0x1A600000,0x3DD0B461,0x2E037073,0x3BA3198A,
  0x2E000000,0x3BA3198A,0x252049C1,0x397B839A
};
static const uint32 SIN_KERNEL_TABLE[10] = {   /* 0x01042954: math_kernel_sin's five coefficients S2 - S6 (fdlibm's), kh_mod.h's, the same */
  0x1110F8A6,0x3F811111,0x19C161D5,0xBF2A01A0,0x57B1FE7D,0x3EC71DE3,0x8A2B9CEB,0xBE5AE5E6,
  0x5ACFD57C,0x3DE5D93A
};
static const uint32 TAN_KERNEL_ODD_TABLE[12] = {   /* 0x0104297C: math_kernel_tan's T[1], T[3], ... T[11] (fdlibm's), the polynomial in x^4 for r */
  0x1110FE7A,0x3FC11111,0x8406D637,0x3F9664F4,0xC9560328,0x3F6D6D22,0xF2F26501,0x3F4344D8,
  0xA03792A6,0x3F147E88,0xDB605373,0xBEF375CB
};
static const uint32 TAN_KERNEL_EVEN_TABLE[12] = {   /* 0x010429AC: math_kernel_tan's T[2], T[4], ... T[12] (fdlibm's), the polynomial in x^4 for v */
  0x1BB341FE,0x3FABA1BA,0xE96E8493,0x3F8226E3,0xFEE08315,0x3F57DBC8,0x1A8D1068,0x3F3026F7,
  0x32F0A7E9,0x3F12B80F,0x74BF7AD4,0x3EFB2A70
};
static const float64 ZERO_DOUBLE = { ZERO_DOUBLE_LOW_WORD, ZERO_DOUBLE_HIGH_WORD };
static const float64 ONE_DOUBLE = { ONE_DOUBLE_LOW_WORD, ONE_DOUBLE_HIGH_WORD };
static const float64 DOUBLE_MINUS_ONE = { DOUBLE_MINUS_ONE_LOW_WORD, DOUBLE_MINUS_ONE_HIGH_WORD };
static const float64 HALF_DOUBLE = { HALF_DOUBLE_LOW_WORD, HALF_DOUBLE_HIGH_WORD };
static const float64 TWO_DOUBLE = { TWO_DOUBLE_LOW_WORD, TWO_DOUBLE_HIGH_WORD };
static const float64 EIGHT_DOUBLE = { EIGHT_DOUBLE_LOW_WORD, EIGHT_DOUBLE_HIGH_WORD };
static const float64 NINE_DOUBLE = { NINE_DOUBLE_LOW_WORD, NINE_DOUBLE_HIGH_WORD };
static const float64 TWO_TO_THE_54 = { TWO_TO_THE_54_LOW_WORD, TWO_TO_THE_54_HIGH_WORD };
static const float64 TWO_OVER_PI = { TWO_OVER_PI_LOW_WORD, TWO_OVER_PI_HIGH_WORD };
static const float64 QUARTER_PI_DOUBLE = { QUARTER_PI_DOUBLE_LOW_WORD, QUARTER_PI_DOUBLE_HIGH_WORD };
static const float64 QUARTER_PI_TAIL = { QUARTER_PI_TAIL_LOW_WORD, QUARTER_PI_TAIL_HIGH_WORD };
static const float64 HALF_PI_FIRST_33_BITS =
  { HALF_PI_FIRST_33_BITS_LOW_WORD, HALF_PI_FIRST_33_BITS_HIGH_WORD };
static const float64 HALF_PI_FIRST_33_BITS_TAIL =
  { HALF_PI_FIRST_33_BITS_TAIL_LOW_WORD, HALF_PI_FIRST_33_BITS_TAIL_HIGH_WORD };
static const float64 HALF_PI_SECOND_33_BITS =
  { HALF_PI_SECOND_33_BITS_LOW_WORD, HALF_PI_SECOND_33_BITS_HIGH_WORD };
static const float64 HALF_PI_SECOND_33_BITS_TAIL =
  { HALF_PI_SECOND_33_BITS_TAIL_LOW_WORD, HALF_PI_SECOND_33_BITS_TAIL_HIGH_WORD };
static const float64 REDUCTION_CONSTANT = { REDUCTION_CONSTANT_LOW_WORD, REDUCTION_CONSTANT_HIGH_WORD };
static const float64 REDUCTION_CONSTANT_HIGH_PART =
  { REDUCTION_CONSTANT_HIGH_PART_LOW_WORD, REDUCTION_CONSTANT_HIGH_PART_HIGH_WORD };
static const float64 REDUCTION_CONSTANT_LOW_PART =
  { REDUCTION_CONSTANT_LOW_PART_LOW_WORD, REDUCTION_CONSTANT_LOW_PART_HIGH_WORD };
static const float64 REDUCTION_PERIOD = { REDUCTION_PERIOD_LOW_WORD, REDUCTION_PERIOD_HIGH_WORD };
static const float64 REDUCTION_QUARTER_PERIOD =
  { REDUCTION_QUARTER_PERIOD_LOW_WORD, REDUCTION_QUARTER_PERIOD_HIGH_WORD };
static const float64 SIN_KERNEL_S1 = { SIN_KERNEL_S1_LOW_WORD, SIN_KERNEL_S1_HIGH_WORD };
static const float64 TAN_KERNEL_T0 = { TAN_KERNEL_T0_LOW_WORD, TAN_KERNEL_T0_HIGH_WORD };

#endif /* SWV21BREW_H */
