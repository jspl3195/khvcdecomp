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
#include "swv_vtables.h"
#include "zlib/zlib.h"
#include "libpng/png.h"

/* Ghidra's type names and the 64-bit word types (uint64, int64) and macros: common.h. The rest of the
   listing is still Ghidra's raw output, with its 64-bit types as C99 integers: */
typedef unsigned long long undefined8;
typedef unsigned long long ulonglong;
typedef long long longlong;

/* AEEHelperFuncs pointer stored by khvcemu (and the real BREW loader) at module base - 4. */
extern AEEHelperFuncs *g_pHelperFuncs;   /* 0x00FFFFFC */

/* ---- prototypes, address order ---------------------------------------------------- */
int32 rt_pvfn(void);   /* 0x01000128 GUESS: name, see swv21brew.c */
uint32 *swvReferencedFlagArray_Allocate(uint8 *array,int32 capacity);   /* 0x010036A0 GUESS: name, see swv21brew.c */
uint32 *swvWordArray_Allocate(uint8 *array,int32 capacity);   /* 0x010036AC GUESS: name, see swv21brew.c */
uint32 *swvIntArray_Allocate(uint8 *array,int32 capacity);   /* 0x010036B8 GUESS: name, see swv21brew.c */
uint32 *swvFixedArray_Allocate(uint8 *array,int32 capacity);   /* 0x010036C4 GUESS: name, see swv21brew.c */
uint8 *swvByteArray_Allocate(uint8 *array,int32 capacity);   /* 0x010036D0 GUESS: name, see swv21brew.c */
uint16 *swvHalfwordArray_Allocate(uint8 *array,int32 capacity);   /* 0x010036DC GUESS: name, see swv21brew.c */
uint8 *swvDoublewordArray_Allocate(uint8 *array,int32 capacity);   /* 0x010036E8 GUESS: name, see swv21brew.c */
uint32 *swvAlignmentNodeArray_Allocate(uint8 *array,int32 capacity);   /* 0x010036F4 GUESS: name, see swv21brew.c */
uint8 *swvGraphics3DLightTransformArray_Allocate(uint8 *array,int32 capacity);   /* 0x01003700 GUESS: name, see swv21brew.c */
uint32 *swvGraphics3DLightArray_Allocate(uint8 *array,int32 capacity);   /* 0x01003740 GUESS: name, see swv21brew.c */
uint32 *swvLightArray_Allocate(uint8 *array,int32 capacity);   /* 0x0100374C GUESS: name, see swv21brew.c */
uint32 *swvReferenceArray_Allocate(uint8 *array,int32 capacity);   /* 0x010037E4 GUESS: name, see swv21brew.c */
uint32 *swvAppearanceArray_Allocate(uint8 *array,int32 capacity);   /* 0x01003838 GUESS: name, see swv21brew.c */
uint32 *swvCleanupObjectArray_Allocate(uint8 *array,int32 capacity);   /* 0x01003844 GUESS: name, see swv21brew.c */
uint32 *swvIndexBufferArray_Allocate(uint8 *array,int32 capacity);   /* 0x01003850 GUESS: name, see swv21brew.c */
uint32 *swvMorphTargetArray_Allocate(uint8 *array,int32 capacity);   /* 0x010038A4 GUESS: name, see swv21brew.c */
uint32 *swvM3GObjectTable_Allocate(uint8 *array,int32 capacity);   /* 0x010038B0 GUESS: name, see swv21brew.c */
uint32 *swvAnimationTrackArray_Allocate(uint8 *array,int32 capacity);   /* 0x010038BC GUESS: name, see swv21brew.c */
uint8 *swvRaySegmentArray_Allocate(uint8 *array,int32 capacity);   /* 0x0100391C GUESS: name, see swv21brew.c */
uint8 *swvSkinBoneArray_Allocate(uint8 *array,int32 capacity);   /* 0x0100395C GUESS: name, see swv21brew.c */
uint8 *swvSkinBoneEntryArray_Allocate(uint8 *array,int32 capacity);   /* 0x0100396C GUESS: name, see swv21brew.c */
uint8 *swvUserParameterArray_Allocate(uint8 *array,int32 capacity);   /* 0x010039AC GUESS: name, see swv21brew.c */
uint8 *swvSkinBoneSetArray_Allocate(uint8 *array,int32 capacity);   /* 0x010039BC GUESS: name, see swv21brew.c */
uint8 *swvRenderList_Allocate(uint8 *array,int32 capacity);   /* 0x01003A00 GUESS: name, see swv21brew.c */
uint32 *swvAlignmentTrackerArray_Allocate(uint8 *array,int32 capacity);   /* 0x01003A10 GUESS: name, see swv21brew.c */
int32 swvObject3D_AnimateReferences(uint8 *object,int32 worldTime,int32 validity,int32 pass);   /* 0x01003A1C GUESS: name, see swv21brew.c */
int32 swvSectionStored_Get08(const uint8 *section);   /* 0x01007D60, GUESS: name */
int32 swvSectionZlib_Get0c(const uint8 *section);   /* 0x01007D68 */
void swvReferencedFlagArray_Move(uint8 *array,uint32 *source,uint32 *destination,int32 count);   /* 0x01008754 GUESS: name, see swv21brew.c */
void swvWordArray_Move(uint8 *array,uint32 *source,uint32 *destination,int32 count);   /* 0x010087AC GUESS: name, see swv21brew.c */
void swvIntArray_Move(uint8 *array,uint32 *source,uint32 *destination,int32 count);   /* 0x01008804 GUESS: name, see swv21brew.c */
void swvFixedArray_Move(uint8 *array,uint32 *source,uint32 *destination,int32 count);   /* 0x0100885C GUESS: name, see swv21brew.c */
uint8 *swvMesh_CheckedVertexBuffer(uint8 *mesh);   /* 0x010106D0 GUESS: name, see swv21brew.c */
void swvTexture2D_Nothing(uint8 *texture);   /* 0x010181E0 GUESS: name, see swv21brew.c */
void swvM3G_ReadTransform(uint8 *transform,uint8 *stream);   /* 0x0101E284 GUESS: name, see swv21brew.c */
void swvTransformable_TransformChanged(uint8 *object);   /* 0x01021E94 GUESS: name, see swv21brew.c */
void swvNode_TransformChanged(uint8 *node);   /* 0x01021EA8 GUESS: name, see swv21brew.c */
int32 swv_CloseApplet(void);   /* 0x010398A4 */
int32 swvErrorFrames_Throw(uint8 *frames,int32 error);   /* 0x01013C1C */
void swvCleanupFrame_Push(uint8 *frame,int32 object);   /* 0x01018188 */
void swvCleanupFrame_Open(uint8 *frame);   /* 0x010125BC */
void swvCleanupFrame_Pop(uint8 *frame,int32 object);   /* 0x010171B8 */
void swvByteArray_Move(uint8 *array,uint8 *source,uint8 *destination,int32 count);   /* 0x010088CC GUESS: name, see swv21brew.c */
void swvHalfwordArray_Move(uint8 *array,uint16 *source,uint16 *destination,int32 count);   /* 0x0100893C GUESS: name, see swv21brew.c */
void swvDoublewordArray_Move(uint8 *array,uint8 *source,uint8 *destination,int32 count);   /* 0x010089AC GUESS: name, see swv21brew.c */
void swvAlignmentNodeArray_Move(uint8 *array,uint32 *source,uint32 *destination,int32 count);   /* 0x01008A1C GUESS: name, see swv21brew.c */
void swvGraphics3DLightTransformArray_Move(uint8 *array,uint8 *source,uint8 *destination,int32 count);   /* 0x01008A74 GUESS: name, see swv21brew.c */
void swvGraphics3DLightArray_Move(uint8 *array,uint32 *source,uint32 *destination,int32 count);   /* 0x01008AFC GUESS: name, see swv21brew.c */
void swvLightArray_Move(uint8 *array,uint32 *source,uint32 *destination,int32 count);   /* 0x01008B54 GUESS: name, see swv21brew.c */
void swvVec3Array_Move(uint8 *array,uint8 *source,uint8 *destination,int32 count);   /* 0x01008BAC GUESS: name, see swv21brew.c */
void swvReferenceArray_Move(uint8 *array,uint32 *source,uint32 *destination,int32 count);   /* 0x01008CEC GUESS: name, see swv21brew.c */
void swvClipVertexArray_Move(uint8 *array,uint8 *source,uint8 *destination,int32 count);   /* 0x01008D44 GUESS: name, see swv21brew.c */
void swvAppearanceArray_Move(uint8 *array,uint32 *source,uint32 *destination,int32 count);   /* 0x01008E44 GUESS: name, see swv21brew.c */
void swvCleanupObjectArray_Move(uint8 *array,uint32 *source,uint32 *destination,int32 count);   /* 0x01008E9C GUESS: name, see swv21brew.c */
void swvIndexBufferArray_Move(uint8 *array,uint32 *source,uint32 *destination,int32 count);   /* 0x01008EF4 GUESS: name, see swv21brew.c */
void swvVertexStageVectorArray_Move(uint8 *array,uint8 *source,uint8 *destination,int32 count);   /* 0x01008F4C GUESS: name, see swv21brew.c */
void swvMorphTargetArray_Move(uint8 *array,uint32 *source,uint32 *destination,int32 count);   /* 0x01008FF4 GUESS: name, see swv21brew.c */
void swvM3GObjectTable_Move(uint8 *array,uint32 *source,uint32 *destination,int32 count);   /* 0x0100904C GUESS: name, see swv21brew.c */
void swvAnimationTrackArray_Move(uint8 *array,uint32 *source,uint32 *destination,int32 count);   /* 0x010090A4 GUESS: name, see swv21brew.c */
void swvRendererLightArray_Move(uint8 *array,uint8 *source,uint8 *destination,int32 count);   /* 0x010090FC GUESS: name, see swv21brew.c */
void swvCleanupFrameArray_Move(uint8 *array,uint32 *source,uint32 *destination,int32 count);   /* 0x0100924C GUESS: name, see swv21brew.c */
void swvRaySegmentArray_Move(uint8 *array,uint8 *source,uint8 *destination,int32 count);   /* 0x010092A4 GUESS: name, see swv21brew.c */
void swvSkinBoneArray_Move(uint8 *array,uint8 *source,uint8 *destination,int32 count);   /* 0x0100932C GUESS: name, see swv21brew.c */
void swvSkinBoneEntryArray_Move(uint8 *array,uint8 *source,uint8 *destination,int32 count);   /* 0x010093B0 GUESS: name, see swv21brew.c */
void swvUserParameterArray_Move(uint8 *array,uint8 *source,uint8 *destination,int32 count);   /* 0x01009438 GUESS: name, see swv21brew.c */
void swvSkinBoneSetArray_Move(uint8 *array,uint8 *source,uint8 *destination,int32 count);   /* 0x010094BC GUESS: name, see swv21brew.c */
void swvRenderList_Move(uint8 *array,uint8 *source,uint8 *destination,int32 count);   /* 0x01009548 GUESS: name, see swv21brew.c */
void swvAlignmentTrackerArray_Move(uint8 *array,uint32 *source,uint32 *destination,int32 count);   /* 0x010095E0 GUESS: name, see swv21brew.c */
int32 swvSectionStored_Feed(uint8 *section,const uint8 *data,int32 length);   /* 0x01009BA4 */
void swvReferencedFlagArray_Free(uint8 *array,uint32 *items);   /* 0x01009C80 GUESS: name, see swv21brew.c */
void swvWordArray_Free(uint8 *array,uint32 *items);   /* 0x01009C88 GUESS: name, see swv21brew.c */
void swvIntArray_Free(uint8 *array,uint32 *items);   /* 0x01009C90 GUESS: name, see swv21brew.c */
void swvFixedArray_Free(uint8 *array,uint32 *items);   /* 0x01009C98 GUESS: name, see swv21brew.c */
void swvByteArray_Free(uint8 *array,uint8 *items);   /* 0x01009CA0 GUESS: name, see swv21brew.c */
void swvHalfwordArray_Free(uint8 *array,uint16 *items);   /* 0x01009CA8 GUESS: name, see swv21brew.c */
void swvDoublewordArray_Free(uint8 *array,uint8 *items);   /* 0x01009CEC GUESS: name, see swv21brew.c */
void swvAlignmentNodeArray_Free(uint8 *array,uint32 *items);   /* 0x01009CF4 GUESS: name, see swv21brew.c */
void swvGraphics3DLightTransformArray_Free(uint8 *array,uint8 *items);   /* 0x01009CFC GUESS: name, see swv21brew.c */
void swvGraphics3DLightArray_Free(uint8 *array,uint32 *items);   /* 0x01009D18 GUESS: name, see swv21brew.c */
void swvLightArray_Free(uint8 *array,uint32 *items);   /* 0x01009D20 GUESS: name, see swv21brew.c */
void swvVec3Array_Free(uint8 *array,uint8 *items);   /* 0x01009D28 GUESS: name, see swv21brew.c */
void swvVertexStageEntryArray_Free(uint8 *array,uint8 *items);   /* 0x01009D44 GUESS: name, see swv21brew.c */
void swvReferenceArray_Free(uint8 *array,uint32 *items);   /* 0x01009D4C GUESS: name, see swv21brew.c */
void swvClipVertexArray_Free(uint8 *array,uint8 *items);   /* 0x01009D54 GUESS: name, see swv21brew.c */
void swvAppearanceArray_Free(uint8 *array,uint32 *items);   /* 0x01009D70 GUESS: name, see swv21brew.c */
void swvCleanupObjectArray_Free(uint8 *array,uint32 *items);   /* 0x01009D78 GUESS: name, see swv21brew.c */
void swvIndexBufferArray_Free(uint8 *array,uint32 *items);   /* 0x01009D80 GUESS: name, see swv21brew.c */
void swvVertexStageVectorArray_Free(uint8 *array,uint8 *items);   /* 0x01009D88 GUESS: name, see swv21brew.c */
void swvMorphTargetArray_Free(uint8 *array,uint32 *items);   /* 0x01009DA4 GUESS: name, see swv21brew.c */
void swvM3GObjectTable_Free(uint8 *array,uint32 *items);   /* 0x01009DAC GUESS: name, see swv21brew.c */
void swvAnimationTrackArray_Free(uint8 *array,uint32 *items);   /* 0x01009DB4 GUESS: name, see swv21brew.c */
void swvRendererLightArray_Free(uint8 *array,uint8 *items);   /* 0x01009DBC GUESS: name, see swv21brew.c */
void swvCleanupFrameArray_Free(uint8 *array,uint32 *items);   /* 0x01009DD8 GUESS: name, see swv21brew.c */
void swvRaySegmentArray_Free(uint8 *array,uint8 *items);   /* 0x01009DE0 GUESS: name, see swv21brew.c */
void swvSkinBoneArray_Free(uint8 *array,uint8 *items);   /* 0x01009DFC GUESS: name, see swv21brew.c */
void swvSkinBoneEntryArray_Free(uint8 *array,uint8 *items);   /* 0x01009E04 GUESS: name, see swv21brew.c */
void swvUserParameterArray_Free(uint8 *array,uint8 *items);   /* 0x01009E20 GUESS: name, see swv21brew.c */
void swvSkinBoneSetArray_Free(uint8 *array,uint8 *items);   /* 0x01009E28 GUESS: name, see swv21brew.c */
void swvRenderList_Free(uint8 *array,uint8 *items);   /* 0x01009E44 GUESS: name, see swv21brew.c */
void swvAlignmentTrackerArray_Free(uint8 *array,uint32 *items);   /* 0x01009E4C GUESS: name, see swv21brew.c */
int32 swvRenderer_Kind(const uint8 *renderer);   /* 0x0100F4D4 GUESS: name, see swv21brew.c */
int32 swvM3GReader_State(const uint8 *reader);   /* 0x01010820 GUESS: name, see swv21brew.c */
uint8 *swvImage2D_Indices(const uint8 *image);   /* 0x01011BCC GUESS: name, see swv21brew.c */
int32 swvM3GReader_Feed(uint8 *reader,int32 array,const uint8 *data,int32 offset,int32 length);   /* 0x01015348 GUESS: name, see swv21brew.c */
int32 swvM3GReader_ReadRecords(uint8 *reader,const uint8 *data,uint32 length);   /* 0x010157E8 GUESS: name, see swv21brew.c */
void swvM3GReader_Fail(uint8 *reader,int32 error);   /* 0x010159CC GUESS: name, see swv21brew.c */
void swvM3G_ReadRayIntersection(uint8 *intersection,uint8 *stream);   /* 0x0101F0B0 */
void swvNode_SetScopeValue(uint8 *node,int32 scope);   /* 0x010230F0 GUESS: name, see swv21brew.c */
void swvLight_SetScopeValue(uint8 *light,int32 scope);   /* 0x010230F8 GUESS: name, see swv21brew.c */
int32 swvImage2D_GetType(const uint8 *object);   /* 0x01026100 */
int32 swvMaterial_GetType(const uint8 *object);   /* 0x01026108 */
void swvRenderer_SetViewport(uint8 *renderer,int32 x,int32 y,int32 width,int32 height);   /* 0x01023C60 GUESS: name, see swv21brew.c */
int32 swvObject3D_GetType(const uint8 *object);   /* 0x01026110 */
int32 swvDepthImage_GetType(const uint8 *object);   /* 0x01026118 */
int32 swvTexture2D_GetType(const uint8 *object);   /* 0x01026120 */
int32 swvTransform_GetType(const uint8 *object);   /* 0x01026128 */
int32 swvAppearance_GetType(const uint8 *object);   /* 0x01026130 */
int32 swvBackground_GetType(const uint8 *object);   /* 0x01026138 */
int32 swvGraphics3D_GetType(const uint8 *object);   /* 0x01026140 */
int32 swvProceduralImage_GetType(const uint8 *object);   /* 0x01026148 */
int32 swvPolygonMode_GetType(const uint8 *object);   /* 0x01026150 */
int32 swvSkinnedMesh_GetType(const uint8 *object);   /* 0x01026158 */
int32 swvVertexArray_GetType(const uint8 *object);   /* 0x01026160 */
int32 swvMorphingMesh_GetType(const uint8 *object);   /* 0x01026168 */
int32 swvVertexBuffer_GetType(const uint8 *object);   /* 0x01026170 */
int32 swvAnimationTrack_GetType(const uint8 *object);   /* 0x01026178 */
int32 swvCompositingMode_GetType(const uint8 *object);   /* 0x01026180 */
int32 swvRayIntersection_GetType(const uint8 *object);   /* 0x01026188 */
int32 swvKeyframeSequence_GetType(const uint8 *object);   /* 0x01026190 */
int32 swvLoader_GetType(const uint8 *object);   /* 0x01026198 */
int32 swvTriangleStripArray_GetType(const uint8 *object);   /* 0x010261A0 */
int32 swvAnimationController_GetType(const uint8 *object);   /* 0x010261A8 */
int32 swvFog_GetType(const uint8 *object);   /* 0x010261B0 */
int32 swvMesh_GetType(const uint8 *object);   /* 0x010261B8 */
int32 swvExternalReference_GetType(const uint8 *object);   /* 0x010261C0 */
int32 swvGroup_GetType(const uint8 *object);   /* 0x010261C8 */
int32 swvLight_GetType(const uint8 *object);   /* 0x010261D0 */
int32 swvWorld_GetType(const uint8 *object);   /* 0x010261D8 */
int32 swvCamera_GetType(const uint8 *object);   /* 0x010261E0 */
int32 swvSprite3D_GetType(const uint8 *object);   /* 0x010261E8 */
void swvGraphics3D_SetTargetPixelsValue(uint8 *graphics,uint16 *pixels);   /* 0x0102650C, GUESS: name, see swv21brew.c */
void swvRaster_SetPixels(uint8 *raster,uint16 *pixels);   /* 0x01026540, GUESS: name, see swv21brew.c */
void swvRenderer_SetTargetPixels(uint8 *renderer,uint8 *graphics);   /* 0x010266B0, GUESS: name, see swv21brew.c */
void swvRootInterface_Destroy(uint8 *object,int32 deleting);   /* 0x01029B58 GUESS: name, see swv21brew.c */
void swvDepthImage_Destroy(uint8 *image,int32 deleting);   /* 0x01029B74 GUESS: name, see swv21brew.c */
void swvWordArray_Destroy(uint8 *array,int32 deleting);   /* 0x01029C6C GUESS: name, see swv21brew.c */
void swvIntArray_Destroy(uint8 *array,int32 deleting);   /* 0x01029CC4 GUESS: name, see swv21brew.c */
void swvHalfwordArray_Destroy(uint8 *array,int32 deleting);   /* 0x01029F10 GUESS: name, see swv21brew.c */
void swvBackground_Destroy(uint8 *background,int32 deleting);   /* 0x01029F68 GUESS: name, see swv21brew.c */
void swvClipVertex_Destroy(uint8 *vertex,int32 deleting);   /* 0x01029FBC GUESS: name, see swv21brew.c */
void swvSection_Destroy(uint8 *section,int32 freeIt);   /* 0x01029FC8 GUESS: name, see swv21brew.c */
void swvGraphics3D_Destroy(uint8 *g3d,int32 deleting);   /* 0x01029FF8 GUESS: name, see swv21brew.c */
void swvRootTable_Destroy(uint8 *object,int32 deleting);   /* 0x0102A138 GUESS: name, see swv21brew.c */
void swvIndexBuffer_Destroy(uint8 *buffer,int32 deleting);   /* 0x0102A154 GUESS: name, see swv21brew.c */
void swvProceduralImage_Destroy(uint8 *image,int32 deleting);   /* 0x0102A198 GUESS: name, see swv21brew.c */
void swvPolygonMode_Destroy(uint8 *mode,int32 deleting);   /* 0x0102A23C GUESS: name, see swv21brew.c */
void swvM3GParser_Destroy(uint8 *parser,int32 deleting);   /* 0x0102A280 GUESS: name, see swv21brew.c */
void swvSkinnedMesh_Destroy(uint8 *mesh,int32 deleting);   /* 0x0102A2F4 GUESS: name, see swv21brew.c */
void swvVertexArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102A4CC GUESS: name, see swv21brew.c */
void swvM3GHeader_Destroy(uint8 *header,int32 deleting);   /* 0x0102A534 GUESS: name, see swv21brew.c */
void swvMorphingMesh_Destroy(uint8 *mesh,int32 deleting);   /* 0x0102A5B8 GUESS: name, see swv21brew.c */
void swvRandom_Destroy(uint8 *generator,int32 deleting);   /* 0x0102A6D8 GUESS: name, see swv21brew.c */
void swvVertexBuffer_Destroy(uint8 *buffer,int32 deleting);   /* 0x0102A6F4 GUESS: name, see swv21brew.c */
void swvRayIntersectionBase_Destroy(uint8 *object,int32 deleting);   /* 0x0102A7A8 GUESS: name, see swv21brew.c */
void swvSwerveIdentifier_Destroy(uint8 *identifier,int32 deleting);   /* 0x0102A804 GUESS: name, see swv21brew.c */
void swvVertexStageVector_Destroy(int32 *vector,int32 deleting);   /* 0x0102A840 GUESS: name, see swv21brew.c */
void swvFactoryTable_Destroy(uint8 *table,int32 deleting);   /* 0x0102A84C GUESS: name, see swv21brew.c */
void swvSectionStored_Destroy(uint8 *section,int32 freeIt);   /* 0x0102A974 */
void swvSectionZlib_Destroy(uint8 *section,int32 freeIt);   /* 0x0102A9B0 */
void swvCompositingMode_Destroy(uint8 *mode,int32 deleting);   /* 0x0102AA04 GUESS: name, see swv21brew.c */
void swvRayIntersection_Destroy(uint8 *intersection,int32 deleting);   /* 0x0102AA48 */
void swvDoublewordArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102AAAC GUESS: name, see swv21brew.c */
void swvVertexStage_Destroy(uint8 *stage,int32 deleting);   /* 0x0102AB04 GUESS: name, see swv21brew.c */
void swvKeyframeSequence_Destroy(uint8 *sequence,int32 deleting);   /* 0x0102AC8C GUESS: name, see swv21brew.c */
void swvRenderer_Destroy(uint8 *renderer,int32 deleting);   /* 0x0102AD0C GUESS: name, see swv21brew.c */
void swvAlignmentNodeArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102AFAC GUESS: name, see swv21brew.c */
void swvAlignmentTrackerList_Destroy(uint8 *list,int32 deleting);   /* 0x0102B004 GUESS: name, see swv21brew.c */
void swvGraphics3DLightTransformArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102B0C0 GUESS: name, see swv21brew.c */
void swvGraphics3DLightArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102B13C GUESS: name, see swv21brew.c */
void swvRaster_Destroy(uint8 *raster,int32 deleting);   /* 0x0102B1E8 GUESS: name, see swv21brew.c */
void swvM3GReader_Destroy(uint8 *reader,int32 deleting);   /* 0x0102B204 GUESS: name, see swv21brew.c */
void swvTriangleStripArray_Destroy(uint8 *strips,int32 deleting);   /* 0x0102B324 GUESS: name, see swv21brew.c */
void swvRendererLight_Destroy(uint8 *light,int32 deleting);   /* 0x0102B380 GUESS: name, see swv21brew.c */
void swvCleanupStack_Destroy(uint8 *stack,int32 deleting);   /* 0x0102B428 */
void swvMorphTargetArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102B9E4 GUESS: name, see swv21brew.c */
void swvM3GObjectTable_Destroy(uint8 *array,int32 deleting);   /* 0x0102BA3C GUESS: name, see swv21brew.c */
void swvRaySegmentArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102BCD0 GUESS: name, see swv21brew.c */
void swvRaySegmentStack_Destroy(uint8 *stack,int32 deleting);   /* 0x0102BD4C GUESS: name, see swv21brew.c */
void swvSkinBoneArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102BDD0 GUESS: name, see swv21brew.c */
void swvSkinBoneEntryArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102BE24 GUESS: name, see swv21brew.c */
void swvUserParameterArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102BE9C GUESS: name, see swv21brew.c */
void swvAlignmentTrackerArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102C020 GUESS: name, see swv21brew.c */
void swvWorld_Destroy(uint8 *world,int32 deleting);   /* 0x0102C37C GUESS: name, see swv21brew.c */
void swvCamera_Destroy(uint8 *camera,int32 deleting);   /* 0x0102C41C GUESS: name, see swv21brew.c */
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
void helper_free_thunk_1(void *p);   /* 0x01029908 a branch to helper_free (0x010398D0) */
void helper_free_thunk_2(void *p);   /* 0x0102990C a branch to helper_free (0x010398D0) */
void helper_free_thunk_3(void *p);   /* 0x01029910 a branch to helper_free (0x010398D0) */
void * helper_malloc_thunk_1(uint32 size);   /* 0x0102CBF8 a branch to helper_malloc (0x01039598) */
void * helper_malloc_thunk_2(uint32 size);   /* 0x0102CBFC a branch to helper_malloc (0x01039598) */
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
void swv_SetGlobal00_thunk(uint32 value);   /* 0x0102ECE8 a branch to swv_SetGlobal00 (0x0103AF88) */
uint32 swv_GetGlobal00_thunk(void);   /* 0x0102F464 a branch to swv_GetGlobal00 (0x01039910) */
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
int64 ll_sdiv(uint32 aLow,int32 aHigh,uint32 bLow,int32 bHigh);   /* 0x01000030 GUESS: name (ARM's _ll_sdiv), see swv21brew.c */
int64 ll_mul(uint32 aLow,int32 aHigh,uint32 bLow,int32 bHigh);   /* 0x0100094C; ARM's _ll_mul */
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
uint32 *swvCleanupFrameArray_Allocate(uint8 *array,int32 capacity);   /* 0x01003910 GUESS: name, see swv21brew.c */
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
int32 swvRenderer_ClipPlane(uint8 *renderer,int32 first,uint32 plane);   /* 0x01006240 GUESS: name, see swv21brew.c */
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
void swvFactoryTable_Init(uint8 *table);   /* 0x010082CC GUESS: name, see swv21brew.c */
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
void swvRenderer_ClipTriangle(uint8 *renderer);   /* 0x0100A624 GUESS: name, see swv21brew.c */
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
uint32 *swvSkinnedMesh_BoneMatrix(uint8 *mesh,const SwvSkinBone *bone);   /* 0x0100F4DC GUESS: name, see swv21brew.c */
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
int32 swvExternalReference_CopyURI(const uint8 *reference,int32 size,uint8 *buffer);   /* 0x0100FDB8 GUESS: name, see swv21brew.c */
int32 *swvVertexStage_Normal(uint8 *stage,int32 index);   /* 0x0100FDEC GUESS: name, see swv21brew.c */
uint32 *swvSkinnedMesh_BoneSetMatrix(uint8 *mesh,int32 set);   /* 0x0100FE8C GUESS: name, see swv21brew.c */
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
uint8 *swvSkinnedMesh_SkinnedBuffer(uint8 *mesh);   /* 0x01010938 GUESS: name, see swv21brew.c */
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
void swv_QuaternionLog(uint32 *quaternion);   /* 0x010145C8 GUESS: name, see swv21brew.c */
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
void swvSprite3D_Pick(uint8 *picker,uint8 *state,uint8 *sprite);   /* 0x01016800 GUESS: name, see swv21brew.c */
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
void swvCamera_UpdateProjection(uint8 *camera);   /* 0x01019CC0 GUESS: name, see swv21brew.c */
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
void swvM3GRecord_Begin(uint8 *record,int32 length,uint8 *objects,uint8 *referenced);   /* 0x0101D8E8 GUESS: name, see swv21brew.c */
void swvM3GReader_SetExternalReference(uint8 *reader,uint8 *object);   /* 0x0101D8F4 GUESS: name, see swv21brew.c */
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
void swvLight_SetColorValue(uint8 *light,uint32 color);   /* 0x01020998 JSR-184 1.1, see swv21brew.c */
void swvVertexBuffer_SetColorsValue(uint8 *buffer,uint8 *colors);   /* 0x010209AC JSR-184 1.1, see swv21brew.c */
void swvRaster_SetCompositingMode(uint8 *raster,const uint8 *mode);   /* 0x01020A28 GUESS: name, see swv21brew.c */
void swvAnimationTrack_SetControllerValue(uint8 *track,uint8 *controller);   /* 0x01020B34 GUESS: name, see swv21brew.c */
void swvGraphics3D_SetClip(uint8 *graphics,int32 x,int32 y,int32 width,int32 height);   /* 0x01020B64 GUESS: name, see swv21brew.c */
void swvSprite3D_SetCropValue(uint8 *sprite,int32 x,int32 y,int32 width,int32 height);   /* 0x01020BCC JSR-184 1.1, see swv21brew.c */
void swvPolygonMode_SetCullingValue(uint8 *mode,int32 culling);   /* 0x01020C1C GUESS: name, see swv21brew.c */
void swvKeyframeSequence_SetDurationValue(SwvKeyframeSequence *sequence,int32 duration);   /* 0x01020C44 JSR-184 1.1, see swv21brew.c */
void swvVertexArray_SetComponent(uint8 *array,int32 vertex,int32 component,int32 value);   /* 0x01020C60 GUESS: name, see swv21brew.c */
void swvAppearance_SetCompositingModeValue(uint8 *appearance,uint8 *mode);   /* 0x010209F8 GUESS: name, see swv21brew.c */
void swvAppearance_SetFogValue(uint8 *appearance,uint8 *fog);   /* 0x01020C90 GUESS: name, see swv21brew.c */
void swvRaster_SetFog(uint8 *raster,const uint8 *fog);   /* 0x01020CC0 GUESS: name, see swv21brew.c */
void swvTransformable_SetMatrix(uint8 *transformable,const uint32 *matrix);   /* 0x01020D0C GUESS: name, see swv21brew.c */
void swvCamera_SetGenericValue(uint8 *camera,const uint8 *transform);   /* 0x01020DA0 JSR-184 1.1, see swv21brew.c */
void swv_RasterTriangleGradients(uint8 *raster);   /* 0x01020DEC GUESS: name, see swv21brew.c */
void swvGraphics3D_SetTargetHintsValue(uint8 *graphics,int32 depthBuffer,int32 hints);   /* 0x01021A78 GUESS: name, see swv21brew.c */
void swvRaster_SetDepthBufferEnabled(uint8 *raster,int32 enabled);   /* 0x01021AAC GUESS: name, see swv21brew.c */
void swvTransform_SetIdentityValue(uint8 *transform);   /* 0x01021AB4, GUESS: name, see swv21brew.c */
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
int32 swvTransform_TransposeValue(uint8 *transform);   /* 0x01025E20, GUESS: name, see swv21brew.c */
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
void swvVertexBuffer_ResetVertexCount(uint8 *buffer);   /* 0x01026650 GUESS: name, see swv21brew.c */
void swvKeyframeSequence_Prepare(SwvKeyframeSequence *sequence);   /* 0x010266C0 GUESS: name, see swv21brew.c */
int32 swvProceduralImageArray_EvaluateClamped(const uint8 *curve,int32 x);   /* 0x010268B4 GUESS: name, see swv21brew.c */
int32 swvProceduralImageArray_Evaluate(const uint8 *curve,int32 x);   /* 0x010268D4 GUESS: name, see swv21brew.c */
void swvM3GRecord_Append(uint8 *record,const uint8 *bytes,uint32 count);   /* 0x01026D30 GUESS: name, see swv21brew.c */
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
void swvTransform_Destroy(uint8 *transform,int32 deleting);   /* 0x01029DC8 GUESS: name, see swv21brew.c */
void swvRendererVertex_Destroy(uint8 *vertex,int32 deleting);   /* 0x01029E04 GUESS: name, see swv21brew.c */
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
void swvVertexStageEntryArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102B5A4 GUESS: name, see swv21brew.c */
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
void swvCleanupFrameArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102BC78 GUESS: name, see swv21brew.c */
void swvCleanupHolder_Destroy(uint8 **holder,int32 deleting);   /* 0x0102BEF4 GUESS: name, see swv21brew.c */
void swvSkinBoneSetArray_Destroy(uint8 *array,int32 deleting);   /* 0x0102BF50 GUESS: name, see swv21brew.c */
void swvRenderList_Destroy(uint8 *array,int32 deleting);   /* 0x0102BFC8 GUESS: name, see swv21brew.c */
void swvFog_Destroy(uint8 *fog,int32 deleting);   /* 0x0102C078 GUESS: name, see swv21brew.c */
void swvMesh_Destroy(uint8 *mesh,int32 deleting);   /* 0x0102C0BC GUESS: name, see swv21brew.c */
void swvNode_Destroy(uint8 *node,int32 deleting);   /* 0x0102C1DC GUESS: name, see swv21brew.c */
void swvExternalReference_Destroy(uint8 *reference,int32 deleting);   /* 0x0102C254 GUESS: name, see swv21brew.c */
void swvProceduralImageEntry_Destroy(uint32 *entry,int32 deleting);   /* 0x0102C2E8 GUESS: name, see swv21brew.c */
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
void swvFactoryTable_RegisterNone(uint8 *table);   /* 0x0102F7AC GUESS: name, see swv21brew.c */
void swvFactoryTable_RegisterAll(uint8 *table);   /* 0x0102F7B0 GUESS: name, see swv21brew.c */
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
int32 swvLoader_GetReaderObjectCount(ISwerveObject *po,int32 *pCount);   /* 0x01033714 GUESS: name, see swv21brew.c */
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
/* 0x01036B0C libpng */
/* 0x01036B1C libpng */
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
   Each was a Ghidra DAT_<address> label, named after its value. The comment gives the old label(s),
   the word's address and how the name was derived. Generated, not reviewed one by one: names say
   what a word IS (its value), not necessarily what the code uses it for. The PC-relative words
   (a function's, a static vtable's or a constant's address, computed as NAME + pc) are gone: the
   code names the function or VTABLE_<address> (swv_vtables.h), and the constants are defined
   below where their words were, from the module's bytes, each with its address. */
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
/* 0x010429DC: the ARM C library's signal messages, 13 of 0x17 bytes, signal 1 first (default_signal_handler;
   kh.mod's SIGNAL_MESSAGE_TABLE); was DATA_AT_010429C5_OFFSET + pc, the entry before the first */
static const char SIGNAL_MESSAGE_TABLE[13][0x17] = {
  "Abnormal termination",
  "Arithmetic exception: ",
  "Illegal instruction",
  "Interrupt received",
  "Illegal address",
  "Termination request",
  "Stack overflow",
  "Redirect: can't open: ",
  "Out of heap memory",
  "User-defined signal 1",
  "User-defined signal 2",
  "Pure virtual fn called",
  "C++ library exception"
};
#define AEECLSID_SWERVE_VALUE 0x0102BBFC   /* was DAT_010028c4 (word at 0x010028C4); BREW class identifier AEECLSID_SWERVE */
#define INTEGER_MINUS_1301 0xFFFFFAEB   /* was DAT_01002af4, DAT_01002c6c, DAT_01002df8, DAT_0100339c, DAT_01003508, DAT_0100601c, DAT_01007e2c, DAT_01007f3c, DAT_01008008, DAT_010082c4, DAT_01008358, DAT_01008440, DAT_01008538, DAT_010085e4, DAT_0100873c, DAT_01010144, DAT_01010380, DAT_010103d0, DAT_010108d0, DAT_0101195c, DAT_01011a80, DAT_01016ec4, DAT_0101a150, DAT_0101a37c, DAT_0101ef40, DAT_0101ffb8, DAT_010201d8, DAT_0102028c, DAT_0102047c, DAT_01020994, DAT_010209f4, DAT_01020c18, DAT_01020de8, DAT_01021b68, DAT_01021c78, DAT_01022134, DAT_010223ec, DAT_01023240, DAT_01023674, DAT_010239a0, DAT_01023bc4, DAT_01023c5c, DAT_01023ce0, DAT_01023e3c, DAT_01023f2c, DAT_01023fb0, DAT_010241f0, DAT_01025b2c, DAT_01025bc0, DAT_0102d15c, DAT_0102d3a8, DAT_0102de60, DAT_0102df74, DAT_0102e314, DAT_0102e444, DAT_0102e704, DAT_0102e790, DAT_0102ebf4, DAT_0102ece4, DAT_0102f9cc, DAT_010300a0, DAT_01030d0c, DAT_01030db8, DAT_01030e90, DAT_01030f44, DAT_01031028, DAT_01032c0c, DAT_01032c80, DAT_01032d18, DAT_01032d8c, DAT_010330f4, DAT_010331e8, DAT_01033290, DAT_01033334, DAT_01033aa8, DAT_01033c4c, DAT_01034c38, DAT_01034cd4, DAT_010350f8, DAT_01038144, DAT_010381ec, DAT_0103827c, DAT_0103941c, DAT_010394a8, DAT_01039590, DAT_0103b4ec, DAT_0103b578, DAT_0103b688, DAT_0103baa4, DAT_0103bba4, DAT_0103c34c, DAT_0103c44c, DAT_0103c5e4, DAT_0103cb0c, DAT_0103cba4, DAT_0103cc40 (word at 0x01002AF4); integer -1301 */
#define INTEGER_MINUS_1302 0xFFFFFAEA   /* was DAT_01002df4, DAT_01003398, DAT_010082c8, DAT_01008740, DAT_0102323c, DAT_0102d3a4, DAT_0102e230, DAT_0102f894, DAT_0102fc08, DAT_0102fcf4, DAT_0102fd78, DAT_010304bc, DAT_01030d10, DAT_01030e94, DAT_0103102c, DAT_01032d1c, DAT_010340c4, DAT_01034188, DAT_01034380, DAT_010346ac, DAT_0103482c, DAT_010348ac, DAT_01034a68, DAT_01034da4, DAT_010352f0, DAT_01038484, DAT_01038b48, DAT_01038c28, DAT_01038f34, DAT_01039068, DAT_01039420, DAT_0103a768, DAT_0103b468, DAT_0103b5fc, DAT_0103b764, DAT_0103b8c8, DAT_0103b9a4, DAT_0103bd60, DAT_0103bde4, DAT_0103be98, DAT_0103bf14, DAT_0103bfa8, DAT_0103c114, DAT_0103c940, DAT_0103c9c0, DAT_0103cba8, DAT_0103cc44, DAT_0103d394 (word at 0x01002DF4); integer -1302 */
#define INTEGER_MINUS_1101 0xFFFFFBB3   /* was DAT_010033a0, DAT_0100853c, DAT_010085e0, DAT_0100f1c4, DAT_0100f1f8, DAT_0100f61c, DAT_0100f764, DAT_010108cc, DAT_0101668c, DAT_0101963c, DAT_01019ba0, DAT_0101a82c, DAT_0101cd5c, DAT_0101f63c, DAT_0101fe58, DAT_0101ff8c, DAT_01020238, DAT_01021c74, DAT_01021d0c, DAT_010236c0, DAT_01023b38, DAT_0102d674, DAT_0102d7f4, DAT_010342ec, DAT_01038514, DAT_0103858c (word at 0x010033A0); integer -1101 */
#define AEECLSID_FILEMGR_VALUE 0x01001003   /* was DAT_01004624, DAT_01039aa4, DAT_01039c1c (word at 0x01004624); BREW class identifier AEECLSID_FILEMGR */
#define WORD_HEXADECIMAL_0001000B 0x0001000B   /* was DAT_01004628, DAT_0103986c (word at 0x01004628); value 0x0001000B (65547) */
/* 0x0103FAAC: the SWVARC archive header's 12-byte signature ("\xabSWVARC\xbb\r\n\x1a\n"), swvLoader_LoadArchive's; was DATA_AT_0103FAAC_OFFSET + pc */
static const uint8 SWVARC_SIGNATURE[12] = {
  0xAB,0x53,0x57,0x56,0x41,0x52,0x43,0xBB,0x0D,0x0A,0x1A,0x0A
};
#define INTEGER_MINUS_18052 0xFFFFB97C   /* was DAT_01004798 (word at 0x01004798); integer -18052 */
#define WORD_HEXADECIMAL_3C6EF35F 0x3C6EF35F   /* was DAT_010047a0, DAT_010181dc, DAT_0101dbf4 (word at 0x010047A0); value 0x3C6EF35F (1013904223); the quick LCG increment, Numerical Recipes in C, 2nd ed., ch. 7.1 */
#define WORD_HEXADECIMAL_0019660D 0x0019660D   /* was DAT_010047a4, DAT_010181d8, DAT_0101dbf0 (word at 0x010047A4); value 0x0019660D (1664525); the quick LCG multiplier, Numerical Recipes in C, 2nd ed., ch. 7.1 */
#define INTEGER_257 0x00000101   /* was DAT_010047ac, DAT_01032a08 (word at 0x010047AC); integer 257 */
#define INTEGER_MINUS_1000 0xFFFFFC18   /* was DAT_01004a64, DAT_0100f94c, DAT_0101031c, DAT_010167fc, DAT_010204e8 (word at 0x01004A64); integer -1000 */
#define WORD_HEXADECIMAL_00010000 0x00010000   /* was DAT_01004b4c (word at 0x01004B4C); value 0x00010000 (65536) */
#define WORD_HEXADECIMAL_47800000 0x47800000   /* was DAT_01005eac, DAT_0100a620, DAT_0100f348, DAT_0101302c, DAT_0101328c, DAT_01016d84, DAT_0101b808, DAT_0101bd3c, DAT_0101cd74, DAT_0101d174, DAT_0101d550, DAT_0101e774, DAT_01020b30, DAT_01023588, DAT_01028a38, DAT_010294d8, DAT_010146c4, DAT_01024698, DAT_010183a8 (word at 0x01005EAC); value 0x47800000 (1199570944) */
#define WORD_HEXADECIMAL_46FFFE00 0x46FFFE00   /* was DAT_01005eb0, DAT_01010cc4, DAT_01013038, DAT_010183ac (word at 0x01005EB0); value 0x46FFFE00 (1191181824) */
#define FOUR_CHARACTER_TAG_ZLIB 0x5A4C4942   /* was DAT_01008394, DAT_0103966c, DAT_010396c8, DAT_01039760 (word at 0x01008394); the four characters 'ZLIB' (read as a big-endian word) */
#define INTEGER_2788 0x00000AE4   /* was DAT_01009b7c (word at 0x01009B7C); integer 2788 */
#define INTEGER_MINUS_1300 0xFFFFFAEC   /* was DAT_0100a46c, DAT_0100eeec, DAT_0100fdb4, DAT_010106cc, DAT_01010cc0, DAT_010118f0, DAT_01016684, DAT_01016d80, DAT_0101711c, DAT_01017afc, DAT_0101a378, DAT_0101a510, DAT_0101bd44, DAT_0101cd60, DAT_0101d170, DAT_0101d218, DAT_0101d378, DAT_0101fe50, DAT_0101ff84, DAT_01023e40, DAT_010268b0 (word at 0x0100A46C); integer -1300 */
#define INTEGER_65535 0x0000FFFF   /* was DAT_0100b188, DAT_0100c798, DAT_0100cef0, DAT_0100dfe8, DAT_01017af8, DAT_0101f3e0, DAT_01021a6c (word at 0x0100B188); integer 65535 */
/* 0x01042834: by Image2D format ALPHA (0x60) .. RGBA (0x65): 1 when it has alpha; was DATA_AT_01042834_OFFSET + pc */
static const int32 TEXTURE_FORMAT_HAS_ALPHA[6] = { 0, 1, 0, 1, 0, 1 };
/* 0x0104284C: by Image2D format ALPHA (0x60) .. RGBA (0x65): 1 when it has colour; was DATA_AT_0104284C_OFFSET + pc */
static const int32 TEXTURE_FORMAT_HAS_COLOUR[6] = { 0, 0, 1, 1, 1, 1 };
#define INTEGER_8191 0x00001FFF   /* was DAT_0100c79c (word at 0x0100C79C); integer 8191 */
#define INTEGER_4095 0x00000FFF   /* was DAT_0100dfe4 (word at 0x0100DFE4); integer 4095 */
#define WORD_HEXADECIMAL_377BA882 0x377BA882   /* was DAT_0100e5ac, DAT_0100f34c, DAT_0100f948, DAT_010100ec, DAT_01010318, DAT_010126cc, DAT_01012904, DAT_01013740, DAT_01015ce4, DAT_01016ec0, DAT_0101cd6c, DAT_0101d860, DAT_0101da44, DAT_0101da8c, DAT_0101dbc8, DAT_0101fcc8, DAT_01025d2c, DAT_01025e1c, DAT_010260f8, DAT_01028340, DAT_010296e4, DAT_010297d0, DAT_0102cbdc, DAT_010146c0 (word at 0x0100E5AC); value 0x377BA882 (930850946) */
#define WORD_HEXADECIMAL_00333333 0x00333333   /* was DAT_0100e638 (word at 0x0100E638); value 0x00333333 (3355443) */
#define COLOUR_SCALE_MIN 0xFFFC0000   /* was DAT_0100f02c (word at 0x0100F02C); value 0xFFFC0000 (-262144): swv_ColourScale's lower clamp, -1024.0 in 8.8 */
#define INTEGER_MINUS_65535 0xFFFF0001   /* was DAT_0100fabc (word at 0x0100FABC); integer -65535 */
/* 0x0104013C: swvAnimationTrack_ComponentCount's count by property, ALPHA (0x100) first; was DATA_AT_0104013C_OFFSET + pc */
static const int32 ANIMATION_TRACK_COMPONENT_COUNTS[22] = {
  0,2,8,8,20,2,8,8,2,2,2,-1,2,16,2,10,2,8,2,2,8,2
};
#define WORD_HEXADECIMAL_7F7FFFFF 0x7F7FFFFF   /* was DAT_01010e80, DAT_010118f8, DAT_01016ec8, DAT_0102f3bc (word at 0x01010E80); value 0x7F7FFFFF (2139095039) */
#define FLOAT_MINUS_1 0xBF800000   /* was DAT_010118f4, DAT_01014b38, DAT_0101845c, DAT_01019eb8 (word at 0x010118F4); the float -1.0 */
#define FLOAT_3 0x40400000   /* was DAT_010118fc, DAT_0102469c, DAT_0102f460 (word at 0x010118FC); the float 3.0 */
/* 0x01042B08: swvMorphingMesh_Reference's and swvSkinnedMesh_Reference's reference indices: -2 = a list follows; was DATA_AT_01042B08_OFFSET + pc */
static const int32 MESH_REFERENCE_TEMPLATE[7] = { -2, 0, 0, -2, 0, -2, 0 };
#define WORD_HEXADECIMAL_000300C6 0x000300C6   /* was DAT_01012320 (word at 0x01012320); value 0x000300C6 (196806) */
#define WORD_HEXADECIMAL_0010A000 0x0010A000   /* was DAT_0101240c (word at 0x0101240C); value 0x0010A000 (1089536) */
#define INTEGER_4392 0x00001128   /* was DAT_01012440 (word at 0x01012440); integer 4392 */
#define WORD_HEXADECIMAL_00204002 0x00204002   /* was DAT_01012474 (word at 0x01012474); value 0x00204002 (2113538) */
#define WORD_HEXADECIMAL_000C0408 0x000C0408   /* was DAT_010124a8 (word at 0x010124A8); value 0x000C0408 (787464) */
#define ADDRESS_OF_FUNCTION_0101411c_OFFSET 0x000015E8   /* was DAT_01013020 (word at 0x01013020); PC-relative offset: + 0x1012b34 (the pc) = 0x0101411C */
#define WORD_HEXADECIMAL_42FE0000 0x42FE0000   /* was DAT_01013024 (word at 0x01013024); value 0x42FE0000, the float 127.0 */
#define ADDRESS_OF_FUNCTION_0101420c_OFFSET 0x000014FC   /* was DAT_01013030 (word at 0x01013030); PC-relative offset: + 0x1012d10 (the pc) = 0x0101420C */
#define ADDRESS_OF_FUNCTION_01013e88_OFFSET 0x00000F9C   /* was DAT_01013034 (word at 0x01013034); PC-relative offset: + 0x1012eec (the pc) = 0x01013E88 */
#define WORD_HEXADECIMAL_FFFF0000 0xFFFF0000   /* was DAT_01013e84 (word at 0x01013E84); value 0xFFFF0000 (-65536) */
#define INTEGER_MINUS_1103 0xFFFFFBB1   /* was DAT_010152d4, DAT_01015344 (word at 0x010152D4); integer -1103 */
static const char STRING_READ_ERROR[] = "Read Error";   /* 0x0103FA98: was STRING_READ_ERROR_OFFSET + pc */
#define FLOAT_255 0x437F0000   /* was DAT_01016d88, DAT_0101cd58, DAT_0101b80c, DAT_0101f994, DAT_010224f8, DAT_01022690, DAT_01022bb4 (word at 0x01016D88); the float 255.0 */
/* 0x01040134: the words swvReferencedFlagArray_Append copies: [0] 1 (referenced), [1] 0; was DATA_AT_01040134_OFFSET + pc */
static const uint32 REFERENCED_FLAG_VALUES[2] = { 1, 0 };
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
#define FLOAT_90 0x42B40000   /* was DAT_0101fb24, DAT_010228fc, DAT_0103328c (word at 0x0101FB24); the float 90.0 */
#define HIGH_WORD_OF_DOUBLE_5_POINT_629499534_TIMES_TEN_TO_THE_15 0x43340000   /* was DAT_0101fcc4 (word at 0x0101FCC4); high word of the double 5629499534213120.0, in a function that tests high words */
#define WORD_HEXADECIMAL_46FFFF00 0x46FFFF00   /* was DAT_01022138 (word at 0x01022138); value 0x46FFFF00 (1191182080) */
#define FLOAT_127_POINT_5 0x42FF0000   /* was DAT_0102213c (word at 0x0102213C); the float 127.5 */
#define WORD_HEXADECIMAL_4E800000 0x4E800000   /* was DAT_010230ec (word at 0x010230EC); value 0x4E800000 (1317011456) */
#define INTEGER_1023 0x000003FF   /* was DAT_01023c58 (word at 0x01023C58); integer 1023 */
#define WORD_HEXADECIMAL_3F7FF972 0x3F7FF972   /* was DAT_01024690 (word at 0x01024690); the float 0.9999 (swv_QuaternionSlerp's largest cosine for the sine weights) */
#define WORD_HEXADECIMAL_3F80007E 0x3F80007E   /* was DAT_010260fc (word at 0x010260FC); the float 1.0000151 (1.0 + 126 ulp), swv_RayTriangleIntersect's bound on u + v */
#define FLOAT_1024 0x44800000   /* was DAT_010275f4 (word at 0x010275F4); the float 1024.0 */
#define FLOAT_256 0x43800000   /* was DAT_010275f8 (word at 0x010275F8); the float 256.0 */
#define WORD_HEXADECIMAL_31417926 0x31417926   /* was DAT_010285ec (word at 0x010285EC); value 0x31417926 (826374438) */
#define FLOAT_0_POINT_698 0x3F32B021   /* was DAT_010285f0 (word at 0x010285F0); the float 0.6980000138282776 */
#define FLOAT_0_POINT_3 0x3E99999A   /* was DAT_010285f4 (word at 0x010285F4); the float 0.30000001192092896 */
#define FLOAT_0_POINT_8 0x3F4CCCCD   /* was DAT_010285f8 (word at 0x010285F8); the float 0.800000011920929 */
/* 0x010427A8: the M3G file identifier ("\xabJSR184\xbb\r\n\x1a\n", M3G file format section 2), swvM3GIdentifier_Construct's; was DATA_AT_010427A8_OFFSET + pc */
static const uint8 JSR184_IDENTIFIER[12] = {
  0xAB,0x4A,0x53,0x52,0x31,0x38,0x34,0xBB,0x0D,0x0A,0x1A,0x0A
};
/* 0x0104279C: the Swerve file identifier ("\xbbSWERVE\xab\r\n\x1a\n"), swvSwerveIdentifier_Construct's; was DATA_AT_0104279C_OFFSET + pc */
static const uint8 SWERVE_IDENTIFIER[12] = {
  0xBB,0x53,0x57,0x45,0x52,0x56,0x45,0xAB,0x0D,0x0A,0x1A,0x0A
};
#define WORD_HEXADECIMAL_42652EE1 0x42652EE1   /* was DAT_0102961c (word at 0x0102961C); value 0x42652EE1 (1113927393) */
#define FLOAT_BELOW_180 0x4333FFFF   /* word at 0x010229EC; the largest float below 180.0 (179.99998) */
#define FLOAT_180 0x43340000   /* was DAT_0102e448 (word at 0x0102E448); the float 180.0 */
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
/* 0x01040194: swv_ReciprocalShifted's table: [0] 0x7fffffff, [i] floor(2^30 / i); was DATA_AT_01040194_OFFSET + pc */
static const int32 RECIPROCAL_TABLE[513] = {
  2147483647,1073741824,536870912,357913941,268435456,214748364,178956970,153391689,134217728,119304647,
  107374182,97612893,89478485,82595524,76695844,71582788,67108864,63161283,59652323,56512727,53687091,
  51130563,48806446,46684427,44739242,42949672,41297762,39768215,38347922,37025580,35791394,34636833,
  33554432,32537631,31580641,30678337,29826161,29020049,28256363,27531841,26843545,26188824,25565281,
  24970740,24403223,23860929,23342213,22845570,22369621,21913098,21474836,21053761,20648881,20259279,
  19884107,19522578,19173961,18837575,18512790,18199013,17895697,17602324,17318416,17043521,16777216,
  16519104,16268815,16025997,15790320,15561475,15339168,15123124,14913080,14708792,14510024,14316557,
  14128181,13944699,13765920,13591668,13421772,13256071,13094412,12936648,12782640,12632256,12485370,
  12341860,12201611,12064514,11930464,11799360,11671106,11545611,11422785,11302545,11184810,11069503,
  10956549,10845877,10737418,10631107,10526880,10424677,10324440,10226112,10129639,10034970,9942053,
  9850842,9761289,9673349,9586980,9502140,9418787,9336885,9256395,9177280,9099506,9023040,8947848,
  8873899,8801162,8729608,8659208,8589934,8521760,8454660,8388608,8323580,8259552,8196502,8134407,
  8073246,8012998,7953643,7895160,7837531,7780737,7724761,7669584,7615190,7561562,7508684,7456540,
  7405116,7354396,7304366,7255012,7206320,7158278,7110873,7064090,7017920,6972349,6927366,6882960,
  6839119,6795834,6753093,6710886,6669203,6628035,6587373,6547206,6507526,6468324,6429591,6391320,
  6353501,6316128,6279191,6242685,6206600,6170930,6135667,6100805,6066337,6032257,5998557,5965232,
  5932275,5899680,5867441,5835553,5804009,5772805,5741934,5711392,5681173,5651272,5621684,5592405,
  5563429,5534751,5506368,5478274,5450466,5422938,5395687,5368709,5341999,5315553,5289368,5263440,
  5237764,5212338,5187158,5162220,5137520,5113056,5088823,5064819,5041041,5017485,4994148,4971026,
  4948119,4925421,4902930,4880644,4858560,4836674,4814985,4793490,4772185,4751070,4730140,4709393,
  4688828,4668442,4648233,4628197,4608334,4588640,4569114,4549753,4530556,4511520,4492643,4473924,
  4455360,4436949,4418690,4400581,4382619,4364804,4347132,4329604,4312216,4294967,4277855,4260880,
  4244038,4227330,4210752,4194304,4177983,4161790,4145721,4129776,4113953,4098251,4082668,4067203,
  4051855,4036623,4021504,4006499,3991605,3976821,3962146,3947580,3933120,3918765,3904515,3890368,
  3876324,3862380,3848537,3834792,3821145,3807595,3794140,3780781,3767515,3754342,3741260,3728270,
  3715369,3702558,3689834,3677198,3664647,3652183,3639802,3627506,3615292,3603160,3591109,3579139,
  3567248,3555436,3543702,3532045,3520464,3508960,3497530,3486174,3474892,3463683,3452546,3441480,
  3430485,3419559,3408704,3397917,3387198,3376546,3365961,3355443,3344990,3334601,3324278,3314017,
  3303820,3293686,3283614,3273603,3263652,3253763,3243933,3234162,3224449,3214795,3205199,3195660,
  3186177,3176750,3167380,3158064,3148803,3139595,3130442,3121342,3112295,3103300,3094356,3085465,
  3076624,3067833,3059093,3050402,3041761,3033168,3024624,3016128,3007680,2999278,2990924,2982616,
  2974354,2966137,2957966,2949840,2941758,2933720,2925727,2917776,2909869,2902004,2894182,2886402,
  2878664,2870967,2863311,2855696,2848121,2840586,2833091,2825636,2818220,2810842,2803503,2796202,
  2788939,2781714,2774526,2767375,2760261,2753184,2746142,2739137,2732167,2725233,2718333,2711469,
  2704639,2697843,2691082,2684354,2677660,2670999,2664371,2657776,2651214,2644684,2638186,2631720,
  2625285,2618882,2612510,2606169,2599859,2593579,2587329,2581110,2574920,2568760,2562629,2556528,
  2550455,2544411,2538396,2532409,2526451,2520520,2514617,2508742,2502894,2497074,2491280,2485513,
  2479773,2474059,2468372,2462710,2457075,2451465,2445881,2440322,2434788,2429280,2423796,2418337,
  2412902,2407492,2402106,2396745,2391407,2386092,2380802,2375535,2370291,2365070,2359872,2354696,
  2349544,2344414,2339306,2334221,2329157,2324116,2319096,2314098,2309122,2304167,2299233,2294320,
  2289428,2284557,2279706,2274876,2270067,2265278,2260509,2255760,2251031,2246321,2241632,2236962,
  2232311,2227680,2223067,2218474,2213900,2209345,2204808,2200290,2195791,2191309,2186846,2182402,
  2177975,2173566,2169175,2164802,2160446,2156108,2151787,2147483,2143197,2138927,2134675,2130440,
  2126221,2122019,2117833,2113665,2109512,2105376,2101256,2097152
};
#define INTEGER_32639 0x00007F7F   /* was DAT_01035e7c (word at 0x01035E7C); integer 32639 */
/* 0x010427E8: swv_CountLeadingZeros's bit lengths of 0 - 15; was DATA_AT_010427E8_OFFSET + pc */
static const int32 BIT_LENGTH_TABLE[16] = { 0, 1, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 4, 4 };
#define INTEGER_1036 0x0000040C   /* was DAT_01039764 (word at 0x01039764); integer 1036, sizeof (SwvInflater) */
/* 0x0103FA60: ZLIB_VERSION; was STRING_1_DOT_1_DOT_4_OFFSET_3 + pc */
static const char STRING_1_DOT_1_DOT_4[] = "1.1.4";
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
/* 0x0103FA68: was STRING_SWVARC_COLON_OFFSET + pc */
static const char STRING_SWVARC_COLON[] = "swvarc:";
/* 0x0103FA70: was STRING_EXCLAMATION_MARK_OFFSET + pc */
static const char STRING_EXCLAMATION_MARK[] = "!";
#define INTEGER_259 0x00000103   /* was DAT_01039c14 (word at 0x01039C14); integer 259 */
/* 0x0103FAA4: was STRING_1_DOT_2_DOT_0_OFFSET + pc */
static const char STRING_1_DOT_2_DOT_0[] = "1.2.0";
/* 0x0103FA74: swvLoader_DecodePng's sample scale by bit depth; was PNG_SAMPLE_SCALE_TABLE_OFFSET + pc */
static const uint32 PNG_SAMPLE_SCALE_TABLE[9] = {
  0x00000000,0x000000FF,0x00000055,0x00000024,0x00000011,0x00000008,0x00000004,0x00000002,0x00000001
};
#define WORD_HEXADECIMAL_42652EE0 0x42652EE0   /* was DAT_0103c038 (word at 0x0103C038); value 0x42652EE0 (1113927392) */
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

/* The literal words of the routines written from their disassembly (Ghidra did not find them). */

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
