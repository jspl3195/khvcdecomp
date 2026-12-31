/*
 * swv21brew.hpp - swv21brew.mod (the Swerve engine, class 0x0102bbfc) as C++: the native object classes, the
 * BREW-facing wrapper functions (namespace api) and the free routines (namespace swv).
 *
 * Generated from the C listing (swv21brew.c, swv21brew.h, swv_types.h, swv_vtables.h) by tools/cpp_convert_swv.py,
 * see README.md. Every class keeps the layout of the object in the binary (layout_check.cpp holds the sizes and
 * offsets): a native object has the class's own vtable pointer at +0 (RootObject) and, for the classes other code
 * holds through ISwerveObject.pNative, a second one at +4 (RootInterface); gcc lays `class X : public RootObject,
 * public RootInterface` out the same way. The methods' comments are the listing's and name the functions by their
 * C names (NAMES.md maps them).
 */
#ifndef SWV21BREW_HPP
#define SWV21BREW_HPP

#include "../rt/rt.hpp"
#include "swv_types.hpp"
#include "swv_data.hpp"
extern "C" {
#include "../../zlib/zlib.h"
#include "../../libpng/png.h"
}

namespace swv {

class RootObject;
class RootInterface;
class Object3D;
class Array;
class ByteArray;
class Image2D;
class DoublewordArray;
class ProceduralImageArray;
class Material;
struct Vec3;
struct RaySegment;
class RaySegmentArray;
class RaySegmentStack;
class PickState;
class HalfwordArray;
class DepthImage;
class ReferencedFlagArray;
class WordArray;
class IntArray;
class FixedArray;
class Transformable;
class Texture2D;
struct Matrix4;
class Transform;
class Appearance;
class Background;
class Section;
class ByteString;
class Graphics3DLightArray;
class Graphics3DLightTransformArray;
class Graphics3D;
class IndexBuffer;
class Random;
class ProceduralImage;
class PolygonMode;
class M3GIdentifier;
class SwerveIdentifier;
class M3GParser;
class Node;
class IndexBufferArray;
class AppearanceArray;
class Mesh;
class SkinBoneEntryArray;
class SkinBoneArray;
class SkinBoneSetArray;
class Vec3Array;
class SkinnedMesh;
class VertexArray;
class M3GHeader;
class MorphTargetArray;
class MorphingMesh;
class VertexBuffer;
class RayIntersectionBase;
class FactoryTable;
class AnimationTrack;
class SectionStored;
class SectionZlib;
class CompositingMode;
class RayIntersection;
class VertexStageVectorArray;
class VertexStageEntryArray;
class VertexStage;
class KeyframeSequence;
struct RendererVertex;
class RenderList;
class ClipVertexArray;
class RendererLightArray;
class Renderer;
class AlignmentNodeArray;
class AlignmentTrackerArray;
class AlignmentTrackerList;
class Raster;
class TriangleStripArray;
class AnimationController;
class LightArray;
class CleanupFrameArray;
class CleanupStack;
class ReferenceArray;
class CleanupObjectArray;
class M3GRecord;
class CleanupFrame;
class M3GObjectTable;
class AnimationTrackArray;
class UserParameterArray;
class Fog;
class ExternalReference;
class Group;
class Light;
class World;
class Camera;
class Sprite3D;
class AlignmentTracker;
struct ClipVertex;
struct SkinBoneEntry;
struct VertexStageVector;
struct RendererLight;
struct SkinBoneSet;
struct VertexStageEntry;
struct EngineMarker;
struct EmptyObject;
struct ProceduralImageEntry;
struct Picker;
struct ErrorFrames;
struct ErrorFrame;
struct Inflater;
struct EngineState;
class AnimationTrackList;
struct TransformComponents;
struct NodeAlignment;
class Loader;
struct ExtObject;

/* ---- RootObject: swvRootObject_* in the listing; engine vtable 0x0100203C ---- */
class RootObject {
public:
    virtual ~RootObject();   /* swvRootTable_Destroy, 0x0102A138 */

};

/* ---- RootInterface: swvRootInterface_* in the listing; engine vtable 0x01001E5C ---- */
class RootInterface {
public:
    virtual ~RootInterface();   /* swvRootInterface_Destroy, 0x01029B58 */

    virtual int32 getType() const;   /* swvObject3D_GetType, 0x01026110 */

    int32 refCount;                    /* +0x04 the reference count (swv_AssignReference, swv_NativeRelease; the BREW wrapper shares it) */
};

/* ---- Object3D: swvObject3D_* in the listing; engine vtable 0x01001E2C and 0x01001E2C_SEC at +4 ---- */
class Object3D : public RootObject, public RootInterface {
public:
    Object3D();   /* swvObject3D_Construct, 0x01027C34 */
    virtual ~Object3D();   /* swvObject3D_Destroy, 0x01029A54 */

    virtual void read(M3GRecord *stream);   /* swvM3G_ReadObject3D, 0x0101DF64 */
    virtual Object3D *clone();   /* swvObject3D_Clone, 0x01007064 */
    virtual int32 animateReferences(int32 worldTime, int32 validity, int32 pass);   /* swvObject3D_AnimateReferences, 0x01003A1C */
    virtual int32 reference(int32 index) const;   /* swvObject3D_Reference, 0x01011BFC */
    virtual void setAnimated(int32 property, int32 components, const float *values);   /* swvObject3D_SetAnimatedValue, 0x010224FC */
    virtual int32 isAnimatable(int32 property) const;   /* swvObject3D_IsAnimatable, 0x01012324 */

    void addAnimationTrack(AnimationTrack *track);   /* swvObject3D_AddAnimationTrackValue, 0x01002A58 */
    int32 animate(int32 worldTime, int32 pass);   /* swvObject3D_AnimateValue, 0x01003C38 */
    Object3D *copyFrom(Object3D *source);   /* swvObject3D_CopyFrom, 0x01006518 */
    Object3D *find(int32 userId);   /* swvObject3D_FindValue, 0x0100EEF0 */
    int32 animationTrackCount() const;   /* swvObject3D_AnimationTrackCount, 0x0100F170 */
    AnimationTrack *animationTrack(int32 index) const;   /* swvObject3D_AnimationTrack, 0x0100F184 */
    int32 references(int32 max, uint8 **out);   /* swvObject3D_References, 0x010103D4 */
    int32 getUserParameterAt(int32 index, int32 size, uint8 *buffer) const;   /* swvObject3D_GetUserParameterAtValue, 0x01010CF4 */
    int32 getUserParameter(int32 id, int32 size, uint8 *buffer) const;   /* swvObject3D_GetUserParameterValue, 0x01010D40 */
    void removeAnimationTrack(const AnimationTrack *track);   /* swvObject3D_RemoveAnimationTrackValue, 0x0101A010 */
    void clearUserParameters();   /* swvObject3D_ClearUserParametersValue, 0x0101A230 */
    void setUserParameter(int32 id, int32 length, const uint8 *data);   /* swvObject3D_SetUserParameterValue, 0x010239FC */

    uint32 userId;                     /* +0x0c the user id (JSR-184 1.1, Object3D.getUserID / setUserID: swvObject3D_GetUserId and swv... */
    AnimationTrackList *animationTracks; /* +0x10 the animation track list, or NULL: a growable array, +4 the items (a word each), +8 the... */
    UserParameterArray *userParameters; /* +0x14 the user parameters (M3G file format section 11.19), or NULL: an engine array (vtable 0... */
    int32 field_18;                    /* +0x18 -1 from the constructor (GUESS: unknown) */
};

/* ---- Array: swvArray_* in the listing; engine vtable 0x01001EAC ---- */
class Array : public RootObject {
public:
    Array();   /* swvArray_Construct, 0x01027CB4 */
    virtual ~Array();   /* swvArray_Destroy, 0x01029C00 */

    virtual void reserve(int32 capacity, int32 count);   /* swvArray_Reserve, 0x01023420 */
    virtual void move(uint8 *source, uint8 *destination, int32 count) = 0;   /* pure (rt_pvfn) */
    virtual uint8 *allocate(int32 capacity) = 0;   /* pure (rt_pvfn) */
    virtual void free(uint8 *items) = 0;   /* pure (rt_pvfn) */

    void setCapacity(int32 capacity);   /* swvArray_SetCapacity, 0x0101D554 */
    void growCount(int32 count);   /* swvArray_GrowCount, 0x01023124 */
    void setCount(int32 count);   /* swvArray_SetCount, 0x01023184 */
    Array *assign(const uint8 *source);   /* swvArray_Assign, 0x010279EC */

    uint8 *items;                      /* +0x04 the items */
    int32 count;                       /* +0x08 the count; -1 while swvArray_Reserve moves the items */
    int32 capacity;                    /* +0x0c the capacity; the new buffer while swvArray_Reserve moves the items (every array destru... */
};

/* ---- ByteArray: swvByteArray_* in the listing; engine vtable 0x01001FAC ---- */
class ByteArray : public Array {
public:
    virtual ~ByteArray();   /* swvByteArray_Destroy, 0x01029EB8 */

    virtual void move(uint8 *source, uint8 *destination, int32 count);   /* swvByteArray_Move, 0x010088CC */
    virtual uint8 *allocate(int32 capacity);   /* swvByteArray_Allocate, 0x010036D0 */
    virtual void free(uint8 *items);   /* swvByteArray_Free, 0x01009CA0 */

    void append(const uint8 *value);   /* swvByteArray_Append, 0x010040CC */
    uint8 get(int32 index) const;   /* swvByteArray_Get, 0x0101255C */

};

/* ---- Image2D: swvImage2D_* in the listing; engine vtable 0x01001DAC and 0x01001DB4 at +4 ---- */
class Image2D : public Object3D {
public:
    Image2D();   /* swvImage2D_Construct, 0x01027B6C */
    virtual ~Image2D();   /* swvImage2D_Destroy, 0x01029914 */

    virtual void read(M3GRecord *stream);   /* swvM3G_ReadImage2D, 0x0101DBF8 */
    virtual int32 getType() const { return imageType(); }   /* the table holds swvImage2D_GetType again (imageType) */
    virtual Object3D *clone();   /* swvImage2D_Clone, 0x01006F8C */
    virtual int32 getWidth() const;   /* swvImage2D_Width, 0x01011960 */
    virtual int32 getHeight() const;   /* swvImage2D_Height, 0x0100F714 */
    virtual int32 imageType() const;   /* swvImage2D_GetType, 0x01026100 */
    virtual uint8 *indices() const;   /* swvImage2D_Indices, 0x01011BCC */

    void allocatePlanes(int32 paletteSize);   /* swvImage2D_AllocatePlanes, 0x0100350C */
    Image2D *copyFrom(Image2D *source);   /* swvImage2D_CopyFrom, 0x01006438 */
    void initFromPixels(int32 format, int32 width, int32 height, int32 length, const uint8 *pixels);   /* swvImage2D_InitFromPixelsValue, 0x01007D70 */
    void initFromPalette(int32 format, int32 width, int32 height, int32 indexLength, const IndexBuffer *indices, int32 paletteLength, const uint8 *palette);   /* swvImage2D_InitFromPaletteValue, 0x01007E30 */
    void initEmpty(int32 format, int32 width, int32 height, int32 immutable);   /* swvImage2D_InitEmptyValue, 0x01007F40 */
    int32 alphaStride() const;   /* swvImage2D_AlphaStride, 0x0100F154 */
    int32 storageFormat() const;   /* swvImage2D_StorageFormat, 0x0100F6F8 */
    uint16 *palette() const;   /* swvImage2D_Palette, 0x0100FFE4 */
    int32 colourStride() const;   /* swvImage2D_ColourStride, 0x0100FFFC */
    void *pixels();   /* swvImage2D_Pixels, 0x01010084 */
    uint8 *alphaPlane() const;   /* swvImage2D_AlphaPlane, 0x01011BB4 */
    void resize(int32 width, int32 height);   /* swvImage2D_Resize, 0x01023174 */
    void set(int32 x, int32 y, int32 width, int32 height, int32 size, const uint8 *pixels);   /* swvImage2D_SetValue, 0x01023D30 */
    static Image2D *create();   /* swvImage2D_New, 0x0100E5B0 */
    static int32 bytesPerPixel(int32 format);   /* swvImage2D_BytesPerPixel, 0x01011AB8 */
    static void convertPixel(const uint8 *pixel, int32 format, uint16 *colour, uint8 *alpha);   /* swvImage2D_ConvertPixel, 0x01025BC4 */

    ByteArray data;                    /* +0x1c */
    int32 paletteOffset;               /* +0x2c the palette's offset in the data (RGB565, at most 256 entries), -1 when none; its alpha... */
    int32 indexOffset;                 /* +0x30 the index plane's offset in the data (a byte a pixel), -1 when none */
    int32 width;                       /* +0x34 the width (swvImage2D_Width), also the row pitch in pixels (the colour rows are twice i... */
    int32 height;                      /* +0x38 the height (swvImage2D_Height) */
    int32 alphaOffset;                 /* +0x3c the alpha plane's offset in the data, -1 when there is none */
    int32 format;                      /* +0x40 the JSR-184 format (SwerveImageFormat: ALPHA 0x60, LUMINANCE 0x61, LUMINANCE_ALPHA 0x62... */
    int32 isMutable;                   /* +0x44 mutable (swvImage2D_InitEmptyValue sets it; swvImage2D_IsMutable; swvGraphics3D_BindIma... */
};

/* ---- DoublewordArray: swvDoublewordArray_* in the listing; engine vtable 0x01002348 ---- */
class DoublewordArray : public Array {
public:
    virtual ~DoublewordArray();   /* swvDoublewordArray_Destroy, 0x0102AAAC */

    virtual void move(uint8 *source, uint8 *destination, int32 count);   /* swvDoublewordArray_Move, 0x010089AC */
    virtual uint8 *allocate(int32 capacity);   /* swvDoublewordArray_Allocate, 0x010036E8 */
    virtual void free(uint8 *items);   /* swvDoublewordArray_Free, 0x01009CEC */

    void insert(int32 index, const uint32 *value);   /* swvDoublewordArray_Insert, 0x01013290 */

};

/* ---- ProceduralImageArray: swvProceduralImageArray_* in the listing; engine vtable 0x01001DF0 ---- */
class ProceduralImageArray : public RootObject {
public:
    ProceduralImageArray();   /* swvProceduralImage_ConstructArray, 0x01027BF4 */
    virtual ~ProceduralImageArray();   /* swvProceduralImage_DestroyArray, 0x010299A0 */

    virtual void read(M3GRecord *stream);   /* swvM3G_ReadProceduralImageArray, 0x0101DE2C (no table slot) */

    ProceduralImageArray *copyFrom(const ProceduralImageArray *source);   /* swvProceduralImageArray_CopyFrom, 0x010064C4 */
    int32 evaluateClamped(int32 x) const;   /* swvProceduralImageArray_EvaluateClamped, 0x010268B4 */
    int32 evaluate(int32 x) const;   /* swvProceduralImageArray_Evaluate, 0x010268D4 */

    uint32 field_04;                   /* +0x04 */
    DoublewordArray field_08;          /* +0x08 */
};

/* ---- Material: swvMaterial_* in the listing; engine vtable 0x01001DF4 and 0x01001DF4_SEC at +4 ---- */
class Material : public Object3D {
public:
    Material();   /* swvMaterial_Construct, 0x0100E5D4 */
    virtual ~Material();   /* swvMaterial_Destroy, 0x01029A10 */

    virtual void read(M3GRecord *stream);   /* swvM3G_ReadMaterial, 0x0101DED0 */
    virtual int32 getType() const;   /* swvMaterial_GetType, 0x01026108 */
    virtual Object3D *clone();   /* swvMaterial_Clone, 0x01006FEC */
    virtual void setAnimated(int32 property, int32 components, const float *valuesFloats);   /* swvMaterial_SetAnimatedValue, 0x010223F0 */
    virtual int32 isAnimatable(int32 property) const;   /* swvMaterial_IsAnimatable, 0x010122F0 */

    uint32 color(int32 target) const;   /* swvMaterial_Color, 0x0100F620 */
    void setColor(uint32 targets, uint32 argb);   /* swvMaterial_SetColorValue, 0x01020948 */
    static Material *create();   /* swvMaterial_New, 0x0100E5D4 */

    uint32 ambientColor;               /* +0x1c the ambient colour (stored without its alpha) */
    uint32 diffuseColor;               /* +0x20 the diffuse colour (the only one with its alpha) */
    uint32 emissiveColor;              /* +0x24 the emissive colour (without its alpha) */
    uint32 specularColor;              /* +0x28 the specular colour (without its alpha) */
    int32 vertexColorTracking;         /* +0x2c */
    float shininess;                   /* +0x30 */
};

/* ---- Vec3: swvVec3_* in the listing ---- */
struct Vec3 {
    Vec3();   /* swvVec3_Construct, 0x01027C84 */
    ~Vec3();   /* swvVec3_Destroy, 0x01029BF4 */

    float x;                           /* +0x00 */
    float y;                           /* +0x04 */
    float z;                           /* +0x08 */
};

/* ---- RaySegment: swvRaySegment_* in the listing ---- */
struct RaySegment {
    RaySegment();   /* swvRaySegment_Construct, 0x01029878 */
    ~RaySegment();   /* swvRaySegment_Destroy, 0x0102C584 */

    Vec3 origin;                       /* +0x00 */
    Vec3 end;                          /* +0x0c */
};

/* ---- RaySegmentArray: swvRaySegmentArray_* in the listing; engine vtable 0x010025E8 ---- */
class RaySegmentArray : public Array {
public:
    virtual ~RaySegmentArray();   /* swvRaySegmentArray_Destroy, 0x0102BCD0 */

    virtual void move(uint8 *source, uint8 *destination, int32 count);   /* swvRaySegmentArray_Move, 0x010092A4 */
    virtual uint8 *allocate(int32 capacity);   /* swvRaySegmentArray_Allocate, 0x0100391C */
    virtual void free(uint8 *items);   /* swvRaySegmentArray_Free, 0x01009DE0 */

};

/* ---- RaySegmentStack: swvRaySegmentStack_* in the listing; engine vtable 0x010025FC ---- */
class RaySegmentStack : public RootObject {
public:
    virtual ~RaySegmentStack();   /* swvRaySegmentStack_Destroy, 0x0102BD4C */

    RaySegmentArray segments;          /* +0x04 */
};

/* ---- PickState: swvPickState_* in the listing; engine vtable 0x01001E58 ---- */
class PickState : public RootObject {
public:
    PickState();   /* swvPickState_Construct, 0x010126D0 */
    virtual ~PickState();   /* swvPickState_Destroy, 0x01029AC0 */

    static PickState *get();   /* swvPickState_Get, 0x0100F7B0 */
    static void create();   /* swvPickState_Create, 0x010126D0 */

    RaySegmentStack segments;          /* +0x04 */
    RaySegment segment;                /* +0x18 */
    Camera *camera;                    /* +0x30 */
    RayIntersection *intersection;     /* +0x34 */
    int32 scope;                       /* +0x38 */
};

/* ---- HalfwordArray: swvHalfwordArray_* in the listing; engine vtable 0x01001FC0 ---- */
class HalfwordArray : public Array {
public:
    HalfwordArray();   /* swvHalfwordArray_Construct, 0x01027E6C */
    virtual ~HalfwordArray();   /* swvHalfwordArray_Destroy, 0x01029F10 */

    virtual void move(uint8 *sourceBytes, uint8 *destinationBytes, int32 count);   /* swvHalfwordArray_Move, 0x0100893C */
    virtual uint8 *allocate(int32 capacity);   /* swvHalfwordArray_Allocate, 0x010036DC */
    virtual void free(uint8 *itemsBytes);   /* swvHalfwordArray_Free, 0x01009CA8 */

};

/* ---- DepthImage: swvDepthImage_* in the listing; engine vtable 0x01001E64 and 0x01001E6C at +4 ---- */
class DepthImage : public Image2D {
public:
    DepthImage();   /* swvDepthImage_Construct, 0x0100E63C */
    virtual ~DepthImage();   /* swvDepthImage_Destroy, 0x01029B74 */

    virtual void read(M3GRecord *stream);   /* swvM3G_ReadDepthImage, 0x0101E0B0 */
    virtual int32 getType() const { return imageType(); }   /* the table holds swvDepthImage_GetType again (imageType) */
    virtual Object3D *clone();   /* swvDepthImage_Clone, 0x010070C4 */
    virtual int32 imageType() const;   /* swvDepthImage_GetType, 0x01026118 */
    virtual void set(int32 x, int32 y, int32 width, int32 height, int32 size, const uint8 *pixels);   /* swvDepthImage_SetValue, 0x01023E44 */

    uint16 *init(int32 width, int32 height, int32 length, const uint8 *data);   /* swvDepthImage_InitValue, 0x01007F8C */
    uint16 *initEmpty(int32 width, int32 height);   /* swvDepthImage_InitEmptyValue, 0x0100800C */
    void convertDepth(const Camera *camera);   /* swvDepthImage_ConvertDepth, 0x0101D37C */
    static DepthImage *create();   /* swvDepthImage_New, 0x0100E63C */

    HalfwordArray field_48;            /* +0x48 */
    float depthScale;                  /* +0x58 */
    float depthOffset;                 /* +0x5c */
    int32 field_60;                    /* +0x60 */
};

/* ---- ReferencedFlagArray: swvReferencedFlagArray_* in the listing; engine vtable 0x01001EC0 ---- */
class ReferencedFlagArray : public Array {
public:
    virtual ~ReferencedFlagArray();   /* swvReferencedFlagArray_Destroy, 0x01029C14 */

    virtual void move(uint8 *sourceBytes, uint8 *destinationBytes, int32 count);   /* swvReferencedFlagArray_Move, 0x01008754 */
    virtual uint8 *allocate(int32 capacity);   /* swvReferencedFlagArray_Allocate, 0x010036A0 */
    virtual void free(uint8 *itemsBytes);   /* swvReferencedFlagArray_Free, 0x01009C80 */

    void append(const uint32 *value);   /* swvReferencedFlagArray_Append, 0x0100400C */

};

/* ---- WordArray: swvWordArray_* in the listing; engine vtable 0x01001ED4 ---- */
class WordArray : public Array {
public:
    WordArray();   /* swvWordArray_Construct, 0x01027CD8 */
    virtual ~WordArray();   /* swvWordArray_Destroy, 0x01029C6C */

    virtual void move(uint8 *sourceBytes, uint8 *destinationBytes, int32 count);   /* swvWordArray_Move, 0x010087AC */
    virtual uint8 *allocate(int32 capacity);   /* swvWordArray_Allocate, 0x010036AC */
    virtual void free(uint8 *itemsBytes);   /* swvWordArray_Free, 0x01009C88 */

};

/* ---- IntArray: swvIntArray_* in the listing; engine vtable 0x01001EE8 ---- */
class IntArray : public Array {
public:
    virtual ~IntArray();   /* swvIntArray_Destroy, 0x01029CC4 */

    virtual void move(uint8 *sourceBytes, uint8 *destinationBytes, int32 count);   /* swvIntArray_Move, 0x01008804 */
    virtual uint8 *allocate(int32 capacity);   /* swvIntArray_Allocate, 0x010036B8 */
    virtual void free(uint8 *itemsBytes);   /* swvIntArray_Free, 0x01009C90 */

    void append(const uint32 *value);   /* swvIntArray_Append, 0x0100406C */

};

/* ---- FixedArray: swvFixedArray_* in the listing; engine vtable 0x01001EFC ---- */
class FixedArray : public Array {
public:
    FixedArray();   /* swvFixedArray_Construct, 0x01018460 */
    virtual ~FixedArray();   /* swvFixedArray_Destroy, 0x01029D1C */

    virtual void move(uint8 *sourceBytes, uint8 *destinationBytes, int32 count);   /* swvFixedArray_Move, 0x0100885C */
    virtual uint8 *allocate(int32 capacity);   /* swvFixedArray_Allocate, 0x010036C4 */
    virtual void free(uint8 *itemsBytes);   /* swvFixedArray_Free, 0x01009C98 */

};

/* ---- Transformable: swvTransformable_* in the listing; engine vtable 0x0100226C and 0x0100226C_SEC at +4 ---- */
class Transformable : public Object3D {
public:
    Transformable();   /* swvTransformable_Construct, 0x01028A7C */
    virtual ~Transformable();   /* swvTransformable_Destroy, 0x0102A898 */

    virtual void read(M3GRecord *stream);   /* swvM3G_ReadTransformable, 0x0101EE08 */
    virtual void setAnimated(int32 property, int32 components, const float *valuesFloats);   /* swvTransformable_SetAnimatedValue, 0x01022694 */
    virtual int32 isAnimatable(int32 property) const;   /* swvTransformable_IsAnimatable, 0x010123DC */
    virtual void transformChanged();   /* swvTransformable_TransformChanged, 0x01021E94 */

    void unshareComponents();   /* swvTransformable_UnshareComponents, 0x01003604 */
    Transformable *copyFrom(Transformable *source);   /* swvTransformable_CopyFrom, 0x01006B38 */
    void toTransform(uint8 *transform);   /* swvTransformable_ToTransform, 0x0100F654 */
    Matrix4 *compositeMatrix();   /* swvTransformable_CompositeMatrix, 0x0100F8F8 */
    Matrix4 *getMatrix(uint8 *transform) const;   /* swvTransformable_GetMatrix, 0x01010924 */
    void postRotateQuaternion(const float *quaternion);   /* swvTransformable_PostRotateQuaternion, 0x01017254 */
    void preRotateQuaternion(const float *quaternion);   /* swvTransformable_PreRotateQuaternion, 0x01017840 */
    void updateComposite();   /* swvTransformable_UpdateComposite, 0x010183B0 */
    void scale(const float *vector);   /* swvTransformable_ScaleValue, 0x0101D974 */
    void setMatrix(const Matrix4 *matrix);   /* swvTransformable_SetMatrix, 0x01020D0C */
    void setOrientationQuaternion(const float *quaternion);   /* swvTransformable_SetOrientationQuaternion, 0x01022140 */
    void setScale(const Vec3 *vector);   /* swvTransformable_SetScaleValue, 0x01022BFC */
    void setTransform(const uint8 *transform);   /* swvTransformable_SetTransformValue, 0x01023944 */
    void setTranslation(const Vec3 *vector);   /* swvTransformable_SetTranslationValue, 0x010239A4 */
    void translate(const float *vector);   /* swvTransformable_TranslateValue, 0x01025C8C */
    Matrix4 *getCompositeMatrix();   /* swvTransformable_GetCompositeMatrix, 0x010339A4 */

    uint8 flags;                       /* +0x1c */
    uint8 pad_1d[0x3];
    TransformComponents *components;   /* +0x20 */
};

/* ---- Texture2D: swvTexture2D_* in the listing; engine vtable 0x01001F10 and 0x01001F10_SEC at +4 ---- */
class Texture2D : public Transformable {
public:
    Texture2D();   /* swvTexture2D_Construct, 0x01027D0C */
    virtual ~Texture2D();   /* swvTexture2D_Destroy, 0x01029D74 */

    virtual void read(M3GRecord *stream);   /* swvM3G_ReadTexture2D, 0x0101E144 */
    virtual int32 getType() const;   /* swvTexture2D_GetType, 0x01026120 */
    virtual Object3D *clone();   /* swvTexture2D_Clone, 0x01007164 */
    virtual int32 reference(int32 index) const;   /* swvTexture2D_Reference, 0x01011C20 */
    virtual void setAnimated(int32 property, int32 components, const float *valuesFloats);   /* swvTexture2D_SetAnimatedValue, 0x01022500 */
    virtual int32 isAnimatable(int32 property) const;   /* swvTexture2D_IsAnimatable, 0x0101232C */
    virtual void nothing();   /* swvTexture2D_Nothing, 0x010181E0 */

    void setImage(Image2D *image);   /* swvTexture2D_SetImageValue, 0x01021ABC */
    static Texture2D *create();   /* swvTexture2D_New, 0x0100E6B8 */

    uint32 blendColor;                 /* +0x24 the blend colour (0x00RRGGBB; swvTexture2D_SetBlendColor keeps the high byte) */
    int32 blending;                    /* +0x28 the blending (FUNC_ADD 0xe0, BLEND, DECAL, MODULATE, REPLACE 0xe4) */
    Image2D *image;                    /* +0x2c the image (an Image2D or a DepthImage; swvTexture2D_SetImageValue) */
    int32 wrappingS;                   /* +0x30 the S and T wrapping (WRAP_CLAMP 0xf0, WRAP_REPEAT 0xf1) */
    int32 wrappingT;                   /* +0x34 the S and T wrapping (WRAP_CLAMP 0xf0, WRAP_REPEAT 0xf1) */
    int32 levelFilter;                 /* +0x38 the level filter (FILTER_BASE_LEVEL 0xd0, LINEAR, NEAREST 0xd2) and the image filter (F... */
    int32 field_3c;                    /* +0x3c the level filter (FILTER_BASE_LEVEL 0xd0, LINEAR, NEAREST 0xd2) and the image filter (F... */
};

/* ---- Matrix4: swvMatrix4_* in the listing ---- */
struct Matrix4 {
    Matrix4();   /* swv_Matrix4Construct, 0x01029850 */
    ~Matrix4();   /* swv_Matrix4Destroy, 0x0102C460 */

    float m[16];                       /* +0x00 the 16 elements, column major (floats) */
    uint32 flags;                      /* +0x40 the classification (0x20 generic; 0x3f identity; swv_Matrix4Classify) */
};

/* ---- Transform: swvTransform_* in the listing; engine vtable 0x01001F50 and 0x01001F50_SEC at +4 ---- */
class Transform : public RootObject, public RootInterface {
public:
    Transform();   /* swvTransform_Construct, 0x01027D68 */
    virtual ~Transform();   /* swvTransform_Destroy, 0x01029DC8 */

    virtual void read(uint8 *stream);   /* swvM3G_ReadTransform, 0x0101E284 */
    virtual int32 getType() const;   /* swvTransform_GetType, 0x01026128 */

    void get(int32 length, uint32 *matrix);   /* swvTransform_GetValue, 0x01011A20 */
    int32 invert();   /* swvTransform_InvertValue, 0x01013744 */
    uint32 *postMultiply(const uint8 *other);   /* swvTransform_PostMultiplyValue, 0x010171EC */
    void postRotateQuat(const float *quaternion);   /* swvTransform_PostRotateQuatValue, 0x010171F8 */
    void postScale(const float *scale);   /* swvTransform_PostScaleValue, 0x010172A8 */
    void postTranslate(const Vec3 *translation);   /* swvTransform_PostTranslateValue, 0x010172D4 */
    void setIdentity();   /* swvTransform_SetIdentityValue, 0x01021AB4 */
    int32 set(const uint8 *source);   /* swvTransform_SetValue, 0x01023F30 */
    int32 setMatrix(int32 length, const float *matrix);   /* swvTransform_SetMatrixValue, 0x01023F50 */
    void transformArray(VertexArray *vertexArray, int32 outLength, Matrix4 *out, int32 w);   /* swvTransform_TransformArrayValue, 0x01025A50 */
    void transformVector(int32 length, Matrix4 *vectors);   /* swvTransform_TransformVectorValue, 0x01025B30 */
    int32 transpose();   /* swvTransform_TransposeValue, 0x01025E20 */
    int32 isInvertible() const;   /* swvTransform_IsInvertible, 0x0102DA44 */
    static Transform *create();   /* swvTransform_New, 0x0100E6DC */

    Matrix4 matrix;                    /* +0x0c */
};

/* ---- Appearance: swvAppearance_* in the listing; engine vtable 0x01001F74 and 0x01001F74_SEC at +4 ---- */
class Appearance : public Object3D {
public:
    Appearance();   /* swvAppearance_Construct, 0x01027E10 */
    virtual ~Appearance();   /* swvAppearance_Destroy, 0x01029E10 */

    virtual void read(M3GRecord *stream);   /* swvM3G_ReadAppearance, 0x0101E288 */
    virtual int32 getType() const;   /* swvAppearance_GetType, 0x01026130 */
    virtual Object3D *clone();   /* swvAppearance_Clone, 0x01007210 */
    virtual int32 reference(int32 index) const;   /* swvAppearance_Reference, 0x01011C4C */

    Appearance *copyFrom(Appearance *source);   /* swvAppearance_CopyFrom, 0x01006650 */
    void setCompositingMode(CompositingMode *mode);   /* swvAppearance_SetCompositingModeValue, 0x010209F8 */
    void setFog(Fog *fog);   /* swvAppearance_SetFogValue, 0x01020C90 */
    void setMaterial(Material *material);   /* swvAppearance_SetMaterialValue, 0x01021E64 */
    void setPolygonMode(RootInterface *mode);   /* swvAppearance_SetPolygonModeValue, 0x01022278 */
    void setTexture(uint32 index, Texture2D *texture);   /* swvAppearance_SetTextureValue, 0x01023678 */
    static Appearance *create();   /* swvAppearance_New, 0x0100E700 */

    int32 layer;                       /* +0x1c the rendering layer, -63 .. 63 */
    CompositingMode *compositingMode;  /* +0x20 the CompositingMode */
    Fog *fog;                          /* +0x24 the Fog */
    PolygonMode *polygonMode;          /* +0x28 the PolygonMode */
    Material *material;                /* +0x2c the Material */
    Texture2D *texture[2];             /* +0x30 the Texture2D of texture units 0 and 1 (the engine has two) */
};

/* ---- Background: swvBackground_* in the listing; engine vtable 0x01001FD4 and 0x01001FD4_SEC at +4 ---- */
class Background : public Object3D {
public:
    Background();   /* swvBackground_Construct, 0x0100E724 */
    virtual ~Background();   /* swvBackground_Destroy, 0x01029F68 */

    virtual void read(M3GRecord *stream);   /* swvM3G_ReadBackground, 0x0101E3F4 */
    virtual int32 getType() const;   /* swvBackground_GetType, 0x01026138 */
    virtual Object3D *clone();   /* swvBackground_Clone, 0x01007270 */
    virtual int32 reference(int32 index) const;   /* swvBackground_Reference, 0x01011CBC */
    virtual void setAnimated(int32 property, int32 components, const float *valuesFloats);   /* swvBackground_SetAnimatedValue, 0x0102251C */
    virtual int32 isAnimatable(int32 property) const;   /* swvBackground_IsAnimatable, 0x01012358 */

    void setImage(Image2D *image);   /* swvBackground_SetImageValue, 0x0102412C */
    static Background *create();   /* swvBackground_New, 0x0100E724 */

    uint32 color;                      /* +0x1c the colour, ARGB (alpha >> 24 into the alpha buffer, the rest as RGB565) */
    Image2D *image;                    /* +0x20 the image (an Image2D, RGB or RGBA, or NULL; swvBackground_SetImageValue) */
    int32 imageModeX;                  /* +0x24 the x and y image modes: BORDER 0x20, REPEAT 0x21 */
    int32 imageModeY;                  /* +0x28 the x and y image modes: BORDER 0x20, REPEAT 0x21 */
    float cropRectangle;               /* +0x2c the crop rectangle: x, y, width, height (floats: setCrop converts the ints, the getters... */
    float field_30;                    /* +0x30 */
    float field_34;                    /* +0x34 */
    float field_38;                    /* +0x38 */
    int32 colourClear;                 /* +0x3c the colour clear and the depth clear enables, as the clear uses them (+0x3c gates the c... */
    int32 depthClearEnables;           /* +0x40 the colour clear and the depth clear enables, as the clear uses them (+0x3c gates the c... */
};

/* ---- Section: swvSection_* in the listing; engine vtable 0x0100200C ---- */
class Section : public RootObject {
public:
    Section();   /* swvSection_Construct, 0x01027EC0 */
    virtual ~Section();   /* swvSection_Destroy, 0x01029FC8 */

    virtual int32 feed(const uint8 *data, int32 length) = 0;   /* pure (rt_pvfn) */
    virtual int32 dataWord() const = 0;   /* pure (rt_pvfn) */

    void setSink(Loader *sink);   /* swvSection_SetSink, 0x0100806C */
    static Section *createStored(Loader *sink);   /* swvSection_CreateStored, 0x01009944 */
    static Section *createZlib(Loader *sink);   /* swvSection_CreateZlib, 0x010099A4 */

    Loader *sink;                      /* +0x04 */
};

/* ---- ByteString: swvByteString_* in the listing; engine vtable 0x01002018 ---- */
class ByteString : public RootObject {
public:
    ByteString(const uint8 *bytes, int32 length);   /* swvByteString_Construct, 0x01027ED4 */
    virtual ~ByteString();   /* swvByteString_Destroy, 0x01029FDC */

    uint8 *field_04;                   /* +0x04 */
    int32 field_08;                    /* +0x08 */
};

/* ---- Graphics3DLightArray: swvGraphics3DLightArray_* in the listing; engine vtable 0x010023F8 ---- */
class Graphics3DLightArray : public Array {
public:
    virtual ~Graphics3DLightArray();   /* swvGraphics3DLightArray_Destroy, 0x0102B13C */

    virtual void move(uint8 *sourceBytes, uint8 *destinationBytes, int32 count);   /* swvGraphics3DLightArray_Move, 0x01008AFC */
    virtual uint8 *allocate(int32 capacity);   /* swvGraphics3DLightArray_Allocate, 0x01003740 */
    virtual void free(uint8 *itemsBytes);   /* swvGraphics3DLightArray_Free, 0x01009D18 */

};

/* ---- Graphics3DLightTransformArray: swvGraphics3DLightTransformArray_* in the listing; engine vtable 0x010023E4 ---- */
class Graphics3DLightTransformArray : public Array {
public:
    virtual ~Graphics3DLightTransformArray();   /* swvGraphics3DLightTransformArray_Destroy, 0x0102B0C0 */

    virtual void move(uint8 *source, uint8 *destination, int32 count);   /* swvGraphics3DLightTransformArray_Move, 0x01008A74 */
    virtual uint8 *allocate(int32 capacity);   /* swvGraphics3DLightTransformArray_Allocate, 0x01003700 */
    virtual void free(uint8 *items);   /* swvGraphics3DLightTransformArray_Free, 0x01009CFC */

};

/* ---- Graphics3D: swvGraphics3D_* in the listing; engine vtable 0x0100201C and 0x01002024 at +4 ---- */
class Graphics3D : public RootObject, public RootInterface {
public:
    Graphics3D();   /* swvGraphics3D_Construct, 0x01027EEC */
    virtual ~Graphics3D();   /* swvGraphics3D_Destroy, 0x01029FF8 */

    virtual int32 getType() const;   /* swvGraphics3D_GetType, 0x01026140 */

    int32 addLight(Light *light, const uint8 *transform);   /* swvGraphics3D_AddLightValue, 0x01002DFC */
    void resetRenderer();   /* swvGraphics3D_ResetRenderer, 0x01005F0C */
    void clear(Background *background);   /* swvGraphics3D_ClearValue, 0x01005F88 */
    Graphics3D *bindWorld(World *world);   /* swvGraphics3D_BindWorld, 0x01009638 */
    void renderNode(Node *node, uint8 *transform);   /* swvGraphics3D_RenderNodeValue, 0x0101A2C0 */
    void renderSubmesh(VertexBuffer *vertices, IndexBuffer *triangles, Appearance *appearance, uint8 *transform, int32 scope);   /* swvGraphics3D_RenderSubmeshValue, 0x0101A478 */
    void renderWorld(World *world);   /* swvGraphics3D_RenderWorldValue, 0x0101D17C */
    void resetLights();   /* swvGraphics3D_ResetLightsValue, 0x0101D620 */
    void bindTargetDefaults();   /* swvGraphics3D_BindTargetDefaults, 0x0101D864 */
    void bindBitmap(int32 width, int32 height, int32 pitch, void *pixels);   /* swvGraphics3D_BindBitmapValue, 0x01020290 */
    void bindImage(Image2D *image);   /* swvGraphics3D_BindImageValue, 0x0102035C */
    void setCamera(Camera *camera, Transform *transform);   /* swvGraphics3D_SetCameraValue, 0x01020480 */
    void setClip(int32 x, int32 y, int32 width, int32 height);   /* swvGraphics3D_SetClip, 0x01020B64 */
    void setTargetHints(int32 depthBuffer, int32 hints);   /* swvGraphics3D_SetTargetHintsValue, 0x01021A78 */
    Matrix4 *setLight(int32 index, Light *light, const uint8 *transform);   /* swvGraphics3D_SetLightValue, 0x01021C7C */
    void setViewport(int32 x, int32 y, int32 width, int32 height);   /* swvGraphics3D_SetViewportValue, 0x01023BC8 */
    void bindCameraAndLights();   /* swvGraphics3D_BindCameraAndLights, 0x010242A4 */
    void setTargetPixels(uint16 *pixels);   /* swvGraphics3D_SetTargetPixelsValue, 0x0102650C */
    void clipViewport();   /* swvGraphics3D_ClipViewport, 0x01026548 */
    static int32 property(uint32 index);   /* swvGraphics3D_Property, 0x0100F530 */

    SwvRect field_0c;                  /* +0x0c */
    int32 targetPitch;                 /* +0x1c */
    uint16 *field_20;                  /* +0x20 */
    int32 field_24;                    /* +0x24 */
    int32 field_28;                    /* +0x28 */
    int32 field_2c;                    /* +0x2c */
    int32 field_30;                    /* +0x30 */
    int32 field_34;                    /* +0x34 */
    int32 field_38;                    /* +0x38 */
    int32 targetWidth;                 /* +0x3c */
    int32 targetHeight;                /* +0x40 */
    uint16 *targetPixels;              /* +0x44 */
    int32 field_48;                    /* +0x48 */
    int32 field_4c;                    /* +0x4c */
    int32 field_50;                    /* +0x50 */
    int32 field_54;                    /* +0x54 */
    int32 field_58;                    /* +0x58 */
    int32 field_5c;                    /* +0x5c */
    int32 field_60;                    /* +0x60 */
    int32 field_64;                    /* +0x64 */
    int32 field_68;                    /* +0x68 */
    int32 field_6c;                    /* +0x6c */
    int32 field_70;                    /* +0x70 */
    int32 field_74;                    /* +0x74 */
    int32 field_78;                    /* +0x78 */
    int32 field_7c;                    /* +0x7c */
    int32 field_80;                    /* +0x80 */
    int32 field_84;                    /* +0x84 */
    int32 field_88;                    /* +0x88 */
    uint8 *field_8c;                   /* +0x8c */
    int32 field_90;                    /* +0x90 */
    float field_94;                    /* +0x94 */
    float field_98;                    /* +0x98 */
    int32 field_9c;                    /* +0x9c */
    int32 field_a0;                    /* +0xa0 */
    int32 field_a4;                    /* +0xa4 */
    Renderer *renderer;                /* +0xa8 */
    Camera *camera;                    /* +0xac */
    Matrix4 field_b0;                  /* +0xb0 */
    Graphics3DLightArray lights;       /* +0xf4 */
    Graphics3DLightTransformArray lightTransforms; /* +0x104 */
};

/* ---- IndexBuffer: swvIndexBuffer_* in the listing; engine vtable 0x01002040 and 0x01002040_SEC at +4 ---- */
class IndexBuffer : public Object3D {
public:
    IndexBuffer();   /* swvIndexBuffer_Construct, 0x01028430 */
    virtual ~IndexBuffer();   /* swvIndexBuffer_Destroy, 0x0102A154 */

};

/* ---- Random: swvRandom_* in the listing; engine vtable 0x0100220C ---- */
class Random : public RootObject {
public:
    Random();   /* swvRandom_Construct, 0x0102885C */
    virtual ~Random();   /* swvRandom_Destroy, 0x0102A6D8 */

    uint32 next();   /* swvRandom_Next, 0x010181B4 */

    uint32 field_04;                   /* +0x04 */
    uint32 field_08;                   /* +0x08 */
};

/* ---- ProceduralImage: swvProceduralImage_* in the listing; engine vtable 0x0100206C and 0x0100206C_SEC at +4 ---- */
class ProceduralImage : public Image2D {
public:
    ProceduralImage();   /* swvProceduralImage_Construct, 0x01028464 */
    virtual ~ProceduralImage();   /* swvProceduralImage_Destroy, 0x0102A198 */

    virtual void read(M3GRecord *stream);   /* swvM3G_ReadProceduralImage, 0x0101E534 */
    virtual int32 getType() const { return imageType(); }   /* the table holds swvProceduralImage_GetType again (imageType) */
    virtual Object3D *clone();   /* swvProceduralImage_Clone, 0x0100732C */
    virtual int32 getWidth() const;   /* swvProceduralImage_Width, 0x01011968 */
    virtual int32 getHeight() const;   /* swvProceduralImage_Height, 0x0100F71C */
    virtual int32 imageType() const;   /* swvProceduralImage_GetType, 0x01026148 */
    virtual uint8 *indices() const;   /* swvProceduralImage_Indices, 0x01011BE4 */

    ProceduralImage *copyFrom(ProceduralImage *source);   /* swvProceduralImage_CopyFrom, 0x01006750 */
    void setDefaultCurves();   /* swvProceduralImage_SetDefaultCurves, 0x01008074 */
    void setPoint(int32 curve, int32 index, float x, float y);   /* swvProceduralImage_SetPoint, 0x01013214 */
    void generate();   /* swvProceduralImage_Generate, 0x01018460 */
    static ProceduralImage *create();   /* swvProceduralImage_New, 0x0100E798 */
    static uint32 hash(ProceduralImage *image, uint32 seed);   /* swvRandom_Hash, 0x0101DBCC */

    Random field_48;                   /* +0x48 */
    int32 field_54;                    /* +0x54 */
    int32 field_58;                    /* +0x58 */
    uint32 field_5c;                   /* +0x5c */
    int32 field_60;                    /* +0x60 */
    uint32 field_64;                   /* +0x64 */
    int32 field_68;                    /* +0x68 */
    int32 field_6c;                    /* +0x6c */
    ProceduralImageArray field_70[4];  /* +0x70 */
    uint32 field_d0;                   /* +0xd0 */
    uint32 field_d4;                   /* +0xd4 */
    uint32 field_d8;                   /* +0xd8 */
    uint32 field_dc;                   /* +0xdc */
    uint8 pad_e0[0x30];
    uint32 field_110;                  /* +0x110 */
    uint8 pad_114[0x20];
    uint32 field_134;                  /* +0x134 */
    uint8 pad_138[0x28];
    uint32 field_160;                  /* +0x160 */
    uint32 field_164;                  /* +0x164 */
    uint32 field_168;                  /* +0x168 */
    uint32 field_16c;                  /* +0x16c */
    uint32 field_170;                  /* +0x170 */
    uint32 field_174;                  /* +0x174 */
    uint32 field_178;                  /* +0x178 */
    uint32 field_17c;                  /* +0x17c */
    uint32 field_180;                  /* +0x180 */
    uint32 field_184;                  /* +0x184 */
    uint32 field_188;                  /* +0x188 */
    uint32 field_18c;                  /* +0x18c */
    int32 field_190;                   /* +0x190 */
    int32 field_194;                   /* +0x194 */
};

/* ---- PolygonMode: swvPolygonMode_* in the listing; engine vtable 0x010020BC and 0x010020BC_SEC at +4 ---- */
class PolygonMode : public Object3D {
public:
    PolygonMode();   /* swvPolygonMode_Construct, 0x010285FC */
    virtual ~PolygonMode();   /* swvPolygonMode_Destroy, 0x0102A23C */

    virtual void read(M3GRecord *stream);   /* swvM3G_ReadPolygonMode, 0x0101E778 */
    virtual int32 getType() const;   /* swvPolygonMode_GetType, 0x01026150 */
    virtual Object3D *clone();   /* swvPolygonMode_Clone, 0x010073C8 */

    void setLocalCameraLighting(int32 enable);   /* swvPolygonMode_SetLocalCameraLightingValue, 0x0100E4B8 */
    void setPerspectiveCorrection(int32 enable);   /* swvPolygonMode_SetPerspectiveCorrectionValue, 0x0100E4D0 */
    int32 culling() const;   /* swvPolygonMode_Culling, 0x0100F6D8 */
    int32 shading() const;   /* swvPolygonMode_Shading, 0x010106F8 */
    int32 winding() const;   /* swvPolygonMode_Winding, 0x01011980 */
    uint32 twoSidedLighting() const;   /* swvPolygonMode_TwoSidedLighting, 0x01011AA8 */
    void setCulling(int32 culling);   /* swvPolygonMode_SetCullingValue, 0x01020C1C */
    void setFlags(uint32 value);   /* swvPolygonMode_SetFlags, 0x01021ED8 */
    void setShading(int32 shading);   /* swvPolygonMode_SetShadingValue, 0x01023108 */
    void setWinding(int32 winding);   /* swvPolygonMode_SetWindingValue, 0x01023CE4 */
    void setTwoSidedLighting(int32 enable);   /* swvPolygonMode_SetTwoSidedLightingValue, 0x01023FB4 */
    static PolygonMode *create();   /* swvPolygonMode_New, 0x0100E7EC */

    uint32 field_1c;                   /* +0x1c */
};

/* ---- M3GIdentifier: swvM3GIdentifier_* in the listing; engine vtable 0x01002260 ---- */
class M3GIdentifier : public ByteString {
public:
    M3GIdentifier();   /* swvM3GIdentifier_Construct, 0x01028948 */
    virtual ~M3GIdentifier();   /* swvM3GIdentifier_Destroy, 0x0102A7C8 */

};

/* ---- SwerveIdentifier: swvSwerveIdentifier_* in the listing; engine vtable 0x01002264 ---- */
class SwerveIdentifier : public ByteString {
public:
    SwerveIdentifier();   /* swvSwerveIdentifier_Construct, 0x0102897C */
    virtual ~SwerveIdentifier();   /* swvSwerveIdentifier_Destroy, 0x0102A804 */

};

/* ---- M3GParser: swvM3GParser_* in the listing; engine vtable 0x010020F4 and 0x010020F4_SEC at +4 ---- */
class M3GParser : public RootObject, public RootInterface {
public:
    M3GParser();   /* swvM3GParser_Construct, 0x01028630 */
    virtual ~M3GParser();   /* swvM3GParser_Destroy, 0x0102A280 */

    virtual int32 begin(int32 allowSwerve) = 0;   /* pure (rt_pvfn) */
    virtual int32 feed(int32 array, const uint8 *data, int32 offset, int32 length) = 0;   /* pure (rt_pvfn) */
    virtual int32 end() = 0;   /* pure (rt_pvfn) */
    virtual void fail(int32 error) = 0;   /* pure (rt_pvfn) */
    virtual int32 state() const = 0;   /* pure (rt_pvfn) */
    virtual int32 readRecords(const uint8 *data, uint32 length) = 0;   /* pure (rt_pvfn) */
    virtual int32 initObjectTable() = 0;   /* pure (rt_pvfn) */
    virtual int32 collectRoots() = 0;   /* pure (rt_pvfn) */
    virtual int32 hasExternalReferences() const = 0;   /* pure (rt_pvfn) */

    int32 field_0c;                    /* +0x0c */
    uint8 *field_10;                   /* +0x10 */
    int32 field_14;                    /* +0x14 */
    int32 field_18;                    /* +0x18 */
    int32 field_1c;                    /* +0x1c */
    int32 field_20;                    /* +0x20 */
    int32 field_24;                    /* +0x24 */
    int32 field_28;                    /* +0x28 */
    int32 field_2c;                    /* +0x2c */
    uint32 field_30;                   /* +0x30 */
    uint32 field_34;                   /* +0x34 */
    uint32 field_38;                   /* +0x38 */
    uint32 field_3c;                   /* +0x3c */
    uint32 field_40;                   /* +0x40 */
    int32 field_44;                    /* +0x44 */
    M3GIdentifier m3gIdentifier;       /* +0x48 */
    SwerveIdentifier swerveIdentifier; /* +0x54 */
    uint8 *field_60;                   /* +0x60 */
    int32 field_64;                    /* +0x64 */
    uint8 pad_68[0x8];
};

/* ---- Node: swvNode_* in the listing; engine vtable 0x010026F8 and 0x010026F8_SEC at +4 ---- */
class Node : public Transformable {
public:
    Node();   /* swvNode_Construct, 0x01029370 */
    virtual ~Node();   /* swvNode_Destroy, 0x0102C1DC */

    virtual void read(M3GRecord *stream);   /* swvM3G_ReadNode, 0x0101F8AC */
    virtual void setAnimated(int32 property, int32 components, const float *valuesFloats);   /* swvNode_SetAnimatedValue, 0x0102277C */
    virtual int32 isAnimatable(int32 property) const;   /* swvNode_IsAnimatable, 0x01012444 */
    virtual void transformChanged();   /* swvNode_TransformChanged, 0x01021EA8 */
    virtual void setScope(int32 scope);   /* swvNode_SetScopeValue, 0x010230F0 */

    void alignSubtree(Node *reference);   /* swvNode_AlignSubtree, 0x01003474 */
    void align(Node *reference);   /* swvNode_AlignValue, 0x010034CC */
    Node *transformTo(Node *target, Matrix4 *matrix);   /* swvNode_TransformTo, 0x010048E4 */
    Node *copyFrom(Node *source);   /* swvNode_CopyFrom, 0x01006DA4 */
    void alignOne(Node *reference);   /* swvNode_AlignOne, 0x0100A02C */
    World *findCopy(const Node *original, Node *copy) const;   /* swvNode_FindCopy, 0x0100ED84 */
    void remapAlignment(Node *copy, const Node *original, Node *copyRoot);   /* swvNode_RemapAlignment, 0x0100F030 */
    Matrix4 *worldMatrix();   /* swvNode_WorldMatrix, 0x0100F950 */
    int32 getTransformTo(Node *target, uint8 *transform);   /* swvNode_GetTransformToValue, 0x010108D4 */
    int32 getDepth() const;   /* swvNode_Depth, 0x01010CC8 */
    float worldScale();   /* swvNode_WorldScale, 0x01011994 */
    Node *alignmentReferenceY() const;   /* swvNode_AlignmentReferenceY, 0x010119D8 */
    int32 alignmentTargetY() const;   /* swvNode_AlignmentTargetY, 0x010119E8 */
    Node *alignmentReferenceZ() const;   /* swvNode_AlignmentReferenceZ, 0x010119FC */
    int32 alignmentTargetZ() const;   /* swvNode_AlignmentTargetZ, 0x01011A0C */
    int32 isAncestorOf(const Node *ancestor) const;   /* swvNode_IsAncestorOf, 0x01013AB0 */
    int32 hasAncestor(const Node *ancestor) const;   /* swvNode_HasAncestor, 0x01013AC8 */
    void insertAfter(Node *sibling);   /* swvNode_InsertAfter, 0x01014510 */
    void insertFirstChild(Node *parent);   /* swvNode_InsertFirstChild, 0x0101456C */
    void forgetAlignmentReference(const Node *reference);   /* swvNode_ForgetAlignmentReference, 0x010151F0 */
    void register_();   /* swvAlignment_Register, 0x01019EBC */
    void unregister();   /* swvAlignment_Unregister, 0x01019F54 */
    void setAlignment(Node *zReference, int32 zTarget, Node *yReference, int32 yTarget);   /* swvNode_SetAlignmentValue, 0x01020104 */
    void setPickingEnable(int32 enable);   /* swvNode_SetPickingEnableValue, 0x01022234 */
    void setRenderingEnable(int32 enable);   /* swvNode_SetRenderingEnableValue, 0x01022BB8 */
    void markTransformChanged();   /* swvNode_MarkTransformChanged, 0x01023D00 */
    void detach();   /* swvNode_Detach, 0x010261F0 */
    void setDepth(int32 parentDepth);   /* swvNode_SetDepth, 0x01026614 */
    static void alignmentVector(float *out, Node *node, const Matrix4 *matrix, int32 target);   /* swvNode_AlignmentVector, 0x0100F350 */
    static int32 sameSceneGraph(const Node *node, const Node *other);   /* swvNode_SameSceneGraph, 0x01012508 */
    static void referenceDestroyed(Node *node);   /* swvAlignment_ReferenceDestroyed, 0x0101A1B0 */
    static void invalidateWorld(Node *node);   /* swvNode_InvalidateWorld, 0x01021D10 */

    NodeAlignment *alignment;          /* +0x24 the alignment block, or NULL (no alignment): */
    float alphaFactor;                 /* +0x28 */
    int32 scope;                       /* +0x2c the scope (JSR-184 1.1, Node.setScope; -1 from the constructor swvNode_Construct, as th... */
    Node *parent;                      /* +0x30 the parent (NULL for a root; swvNode_Depth walks it, swvNode_TransformTo too, swvNode_S... */
    Node *nextSibling;                 /* +0x34 the next sibling in its parent's child list (NULL: the last) */
    Node *firstChild;                  /* +0x38 a Group's first child (swvGroup_ChildCount, swvGroup_NthChild, swvNode_AlignSubtree) */
    uint8 depth;                       /* +0x3c the depth, a byte (0 for a root; 0xff: not cached or deeper than 254; swvNode_Depth, sw... */
    uint8 nodeFlags;                   /* +0x3d flags, a byte; bit 3 (0x8): the transform changed (swvNode_MarkTransformChanged sets it... */
    uint8 pad_3e[0x2];
    Matrix4 cachedNodeToWorldMatrix;   /* +0x40 the cached node-to-world matrix (a float transform matrix; its classification word */
    float scaleBound;                  /* +0x84 its scale bound (swv_Matrix4ScaleBound; swvNode_WorldScale) */
};

/* ---- IndexBufferArray: swvIndexBufferArray_* in the listing; engine vtable 0x0100255C ---- */
class IndexBufferArray : public Array {
public:
    IndexBufferArray();   /* swvIndexBufferArray_Construct, 0x01033EC4 */
    virtual ~IndexBufferArray();   /* swvIndexBufferArray_Destroy, 0x0102B90C */

    virtual void move(uint8 *sourceBytes, uint8 *destinationBytes, int32 count);   /* swvIndexBufferArray_Move, 0x01008EF4 */
    virtual uint8 *allocate(int32 capacity);   /* swvIndexBufferArray_Allocate, 0x01003850 */
    virtual void free(uint8 *itemsBytes);   /* swvIndexBufferArray_Free, 0x01009D80 */

};

/* ---- AppearanceArray: swvAppearanceArray_* in the listing; engine vtable 0x0100252C ---- */
class AppearanceArray : public Array {
public:
    AppearanceArray();   /* swvAppearanceArray_Construct, 0x01033EC4 */
    virtual ~AppearanceArray();   /* swvAppearanceArray_Destroy, 0x0102B6D4 */

    virtual void move(uint8 *sourceBytes, uint8 *destinationBytes, int32 count);   /* swvAppearanceArray_Move, 0x01008E44 */
    virtual uint8 *allocate(int32 capacity);   /* swvAppearanceArray_Allocate, 0x01003838 */
    virtual void free(uint8 *itemsBytes);   /* swvAppearanceArray_Free, 0x01009D70 */

};

/* ---- Mesh: swvMesh_* in the listing; engine vtable 0x010026B0 and 0x010026B0_SEC at +4 ---- */
class Mesh : public Node {
public:
    Mesh();   /* swvMesh_Construct, 0x01029304 */
    virtual ~Mesh();   /* swvMesh_Destroy, 0x0102C0BC */

    virtual void read(M3GRecord *stream);   /* swvM3G_ReadMesh, 0x0101F760 */
    virtual int32 getType() const;   /* swvMesh_GetType, 0x010261B8 */
    virtual Object3D *clone();   /* swvMesh_Clone, 0x01007A0C */
    virtual int32 reference(int32 index) const;   /* swvMesh_Reference, 0x01011E84 */
    virtual VertexBuffer *getVertexBuffer() const;   /* swvMesh_VertexBuffer, 0x01010F90 */
    virtual uint8 *checkedVertexBuffer();   /* swvMesh_CheckedVertexBuffer, 0x010106D0 */

    Mesh *copyFrom(Mesh *source);   /* swvMesh_CopyFrom, 0x01006C1C */
    void initSingle(VertexBuffer *vertexBuffer, IndexBuffer *indexBuffer, Appearance *appearance);   /* swvMesh_InitSingleValue, 0x010085E8 */
    void init(VertexBuffer *vertexBuffer, int32 submeshCount, uint8 **indexBuffers, int32 appearanceCount, uint8 **appearances);   /* swvMesh_InitValue, 0x01008624 */
    Appearance *appearance(int32 index) const;   /* swvMesh_AppearanceValue, 0x0100F1C8 */
    IndexBuffer *indexBuffer(int32 index) const;   /* swvMesh_IndexBufferValue, 0x0100F734 */
    void pick(PickState *state);   /* swvMesh_Pick, 0x01015CE8 */
    void setAppearance(int32 index, Appearance *appearance);   /* swvMesh_SetAppearanceValue, 0x010201DC */
    static Mesh *create();   /* swvMesh_New, 0x0100EB10 */

    VertexBuffer *vertexBuffer;        /* +0x88 its own VertexBuffer (swvMesh_VertexBuffer) */
    IndexBufferArray indexBuffers;     /* +0x8c */
    AppearanceArray appearances;       /* +0x9c */
};

/* ---- SkinBoneEntryArray: swvSkinBoneEntryArray_* in the listing; engine vtable 0x01002614 ---- */
class SkinBoneEntryArray : public Array {
public:
    virtual ~SkinBoneEntryArray();   /* swvSkinBoneEntryArray_Destroy, 0x0102BE24 */

    virtual void move(uint8 *source, uint8 *destination, int32 count);   /* swvSkinBoneEntryArray_Move, 0x010093B0 */
    virtual uint8 *allocate(int32 capacity);   /* swvSkinBoneEntryArray_Allocate, 0x0100396C */
    virtual void free(uint8 *items);   /* swvSkinBoneEntryArray_Free, 0x01009E04 */

};

/* ---- SkinBoneArray: swvSkinBoneArray_* in the listing; engine vtable 0x01002600 ---- */
class SkinBoneArray : public Array {
public:
    virtual ~SkinBoneArray();   /* swvSkinBoneArray_Destroy, 0x0102BDD0 */

    virtual void move(uint8 *source, uint8 *destination, int32 count);   /* swvSkinBoneArray_Move, 0x0100932C */
    virtual uint8 *allocate(int32 capacity);   /* swvSkinBoneArray_Allocate, 0x0100395C */
    virtual void free(uint8 *items);   /* swvSkinBoneArray_Free, 0x01009DFC */

};

/* ---- SkinBoneSetArray: swvSkinBoneSetArray_* in the listing; engine vtable 0x0100263C ---- */
class SkinBoneSetArray : public Array {
public:
    virtual ~SkinBoneSetArray();   /* swvSkinBoneSetArray_Destroy, 0x0102BF50 */

    virtual void move(uint8 *source, uint8 *destination, int32 count);   /* swvSkinBoneSetArray_Move, 0x010094BC */
    virtual uint8 *allocate(int32 capacity);   /* swvSkinBoneSetArray_Allocate, 0x010039BC */
    virtual void free(uint8 *items);   /* swvSkinBoneSetArray_Free, 0x01009E28 */

    SkinBoneSet *appendBoneSet(const SkinBoneSet *boneSet);   /* swvSkin_AppendBoneSet, 0x0100418C */
    SkinBoneSet *boneSetAt(int32 index) const;   /* swvSkin_BoneSetAt, 0x0102CC80 */

};

/* ---- Vec3Array: swvVec3Array_* in the listing; engine vtable 0x010024DC ---- */
class Vec3Array : public Array {
public:
    virtual ~Vec3Array();   /* swvVec3Array_Destroy, 0x0102B524 */

    virtual void move(uint8 *source, uint8 *destination, int32 count);   /* swvVec3Array_Move, 0x01008BAC */
    virtual uint8 *allocate(int32 capacity);   /* swvVec3Array_Allocate, 0x01003758 */
    virtual void free(uint8 *items);   /* swvVec3Array_Free, 0x01009D28 */

};

/* ---- SkinnedMesh: swvSkinnedMesh_* in the listing; engine vtable 0x0100212C and 0x0100212C_SEC at +4 ---- */
class SkinnedMesh : public Mesh {
public:
    SkinnedMesh();   /* swvSkinnedMesh_Construct, 0x0100E810 */
    virtual ~SkinnedMesh();   /* swvSkinnedMesh_Destroy, 0x0102A2F4 */

    virtual void read(M3GRecord *stream);   /* swvM3G_ReadSkinnedMesh, 0x0101E824 */
    virtual int32 getType() const;   /* swvSkinnedMesh_GetType, 0x01026158 */
    virtual Object3D *clone();   /* swvSkinnedMesh_Clone, 0x01007430 */
    virtual int32 reference(int32 index) const;   /* swvSkinnedMesh_Reference, 0x01011CE8 */

    int32 findOrAddBone(Node *bone);   /* swvSkinnedMesh_FindOrAddBone, 0x01002C70 */
    void addTransform(Node *bone, int32 weight, int32 firstVertex, int32 numVertices);   /* swvSkinnedMesh_AddTransformValue, 0x01003234 */
    int32 findOrAddBoneSet(const SkinBoneSet *boneSet);   /* swvSkin_FindOrAddBoneSet, 0x010033A4 */
    int32 boneSetsEqual(const uint16 *a, const uint16 *b);   /* swvSkin_BoneSetsEqual, 0x010047B0 */
    SkinnedMesh *copyFrom(SkinnedMesh *source);   /* swvSkinnedMesh_CopyFrom, 0x01006810 */
    void initSingle(VertexBuffer *vertexBuffer, IndexBuffer *indexBuffer, Appearance *appearance, Group *skeleton);   /* swvSkinnedMesh_InitSingleValue, 0x010080E4 */
    void init(VertexBuffer *vertexBuffer, int32 submeshCount, uint8 **indexBuffers, int32 appearanceCount, uint8 **appearances, Group *skeleton);   /* swvSkinnedMesh_InitValue, 0x01008104 */
    int32 vertexBones(uint32 vertex, int32 *bones) const;   /* swvSkin_VertexBones, 0x0100EDD4 */
    Matrix4 *boneMatrix(const SwvSkinBone *bone);   /* swvSkinnedMesh_BoneMatrix, 0x0100F4DC */
    Matrix4 *boneSetMatrix(int32 set);   /* swvSkinnedMesh_BoneSetMatrix, 0x0100FE8C */
    uint8 *skinnedBuffer();   /* swvSkinnedMesh_SkinnedBuffer, 0x01010938 */
    void buildBoneSets();   /* swvSkin_BuildBoneSets, 0x0101790C */
    void markMovedBones();   /* swvSkinnedMesh_MarkMovedBones, 0x0101D598 */
    void setSkeleton(Group *skeleton);   /* swvSkinnedMesh_SetSkeleton, 0x010231C4 */
    static SkinnedMesh *create();   /* swvSkinnedMesh_New, 0x0100E810 */

    uint32 field_ac;                   /* +0xac */
    SkinBoneEntryArray field_b0;       /* +0xb0 */
    SkinBoneArray field_c0;            /* +0xc0 */
    SkinBoneSetArray field_d0;         /* +0xd0 */
    HalfwordArray field_e0;            /* +0xe0 */
    int32 field_f0;                    /* +0xf0 */
    int32 field_f4;                    /* +0xf4 */
    int32 field_f8;                    /* +0xf8 */
    uint8 pad_fc[0x4];
    VertexBuffer *field_100;           /* +0x100 */
    Vec3Array field_104;               /* +0x104 */
};

/* ---- VertexArray: swvVertexArray_* in the listing; engine vtable 0x01002174 and 0x0100217C at +4 ---- */
class VertexArray : public Object3D {
public:
    VertexArray();   /* swvVertexArray_Construct, 0x010286DC */
    virtual ~VertexArray();   /* swvVertexArray_Destroy, 0x0102A4CC */

    virtual void read(M3GRecord *stream);   /* swvM3G_ReadVertexArray, 0x0101E8EC */
    virtual int32 getType() const;   /* swvVertexArray_GetType, 0x01026160 */
    virtual Object3D *clone();   /* swvVertexArray_Clone, 0x0100748C */

    void init(int32 vertexCount, int32 componentCount, int32 componentSize);   /* swvVertexArray_InitValue, 0x01008144 */
    int32 getComponent(int32 vertex, int32 component);   /* swvVertexArray_GetComponent, 0x0100E490 */
    void scaledMax(Vec3 *corner, float scale, const float *bias);   /* swvVertexArray_ScaledMax, 0x0100F3CC */
    void scaledMin(Vec3 *corner, float scale, const float *bias);   /* swvVertexArray_ScaledMin, 0x0100F450 */
    int32 updateBounds();   /* swvVertexArray_UpdateBounds, 0x0100F9F8 */
    void setShorts(int32 firstVertex, int32 numVertices, int32 length, const int16 *values);   /* swvVertexArray_SetShortsValue, 0x0101FDC4 */
    void setFixed(int32 firstVertex, int32 numVertices, int32 length, const int32 *values, int32 clamp);   /* swvVertexArray_SetFixed, 0x0101FE5C */
    void setBytes(int32 firstVertex, int32 numVertices, int32 length, const int8 *values);   /* swvVertexArray_SetBytesValue, 0x0101FEFC */
    void setComponent(int32 vertex, int32 component, int32 value);   /* swvVertexArray_SetComponent, 0x01020C60 */
    void transformVertex(int32 index, const int32 *matrix, int32 *out, int32 *w) const;   /* swvVertexArray_TransformVertex, 0x010257FC */
    void transformRange(int32 first, int32 end, const int32 *matrix, int32 *out, int32 *w) const;   /* swvVertexArray_TransformRange, 0x010258D0 */
    static VertexArray *create();   /* swvVertexArray_New, 0x0100E900 */

    int32 vertexCount;                 /* +0x1c the vertex count */
    int32 componentsPerVertex;         /* +0x20 the components per vertex (the transforms take 2 or 3) */
    int32 bytesPerComponent;           /* +0x24 the bytes per component: 1 (signed bytes) or 2 (signed 16-bit words) */
    ByteArray field_28;                /* +0x28 */
    int32 field_38;                    /* +0x38 set by the setters (swvVertexArray_SetShortsValue, swvVertexArray_SetBytesValue, swvVer... */
    int32 largestMagnitude;            /* +0x3c the largest magnitude of the values (swvVertexArray_UpdateBounds) */
    int32 componentMaximum[3];         /* +0x40 each component's maximum, +0x4c .. +0x54 its minimum (3 components only; swvVertexArray... */
    int32 componentMinimum[3];         /* +0x4c */
};

/* ---- M3GHeader: swvM3GHeader_* in the listing; engine vtable 0x010021AC and 0x010021B4 at +4 ---- */
class M3GHeader : public RootObject, public RootInterface {
public:
    M3GHeader();   /* swvM3GHeader_Construct, 0x01028758 */
    virtual ~M3GHeader();   /* swvM3GHeader_Destroy, 0x0102A534 */

    virtual void read(M3GRecord *stream);   /* swvM3G_ReadHeader, 0x0101EA94 */

    int32 hasExternalReferences;       /* +0x0c */
    uint32 totalFileSize;              /* +0x10 */
    uint32 approximateContentSize;     /* +0x14 */
    ByteArray authoringField;          /* +0x18 */
};

/* ---- MorphTargetArray: swvMorphTargetArray_* in the listing; engine vtable 0x01002584 ---- */
class MorphTargetArray : public Array {
public:
    MorphTargetArray();   /* swvMorphTargetArray_Construct, 0x010343F4 */
    virtual ~MorphTargetArray();   /* swvMorphTargetArray_Destroy, 0x0102B9E4 */

    virtual void move(uint8 *sourceBytes, uint8 *destinationBytes, int32 count);   /* swvMorphTargetArray_Move, 0x01008FF4 */
    virtual uint8 *allocate(int32 capacity);   /* swvMorphTargetArray_Allocate, 0x010038A4 */
    virtual void free(uint8 *itemsBytes);   /* swvMorphTargetArray_Free, 0x01009DA4 */

};

/* ---- MorphingMesh: swvMorphingMesh_* in the listing; engine vtable 0x010021C4 and 0x010021C4_SEC at +4 ---- */
class MorphingMesh : public Mesh {
public:
    MorphingMesh();   /* swvMorphingMesh_Construct, 0x010287CC */
    virtual ~MorphingMesh();   /* swvMorphingMesh_Destroy, 0x0102A5B8 */

    virtual void read(M3GRecord *stream);   /* swvM3G_ReadMorphingMesh, 0x0101EAFC */
    virtual int32 getType() const;   /* swvMorphingMesh_GetType, 0x01026168 */
    virtual Object3D *clone();   /* swvMorphingMesh_Clone, 0x01007554 */
    virtual int32 reference(int32 index) const;   /* swvMorphingMesh_Reference, 0x01011D54 */
    virtual void setAnimated(int32 property, int32 components, const float *valuesFloats);   /* swvMorphingMesh_SetAnimatedValue, 0x010225DC */
    virtual int32 isAnimatable(int32 property) const;   /* swvMorphingMesh_IsAnimatable, 0x01012384 */
    virtual uint8 *checkedVertexBuffer();   /* swvMorphingMesh_MorphedBuffer, 0x010104F0 */

    void addWeighted(const VertexArray *array, int32 count, float weight, int32 offset, int32 componentSize);   /* swvMorphingMesh_AddWeighted, 0x01002EF8 */
    MorphingMesh *copyFrom(MorphingMesh *source);   /* swvMorphingMesh_CopyFrom, 0x01006918 */
    void initSingle(VertexBuffer *vertexBuffer, uint32 targetCount, uint8 **targets, IndexBuffer *indexBuffer, Appearance *appearance);   /* swvMorphingMesh_InitSingleValue, 0x01008184 */
    void init(VertexBuffer *vertexBuffer, int32 targetCount, uint8 **targets, int32 submeshCount, uint8 **indexBuffers, int32 appearanceCount, uint8 **appearances);   /* swvMorphingMesh_InitValue, 0x010081EC */
    VertexArray *blendAttribute(int32 attribute);   /* swvMorphingMesh_BlendAttribute, 0x0100FB34 */
    void weights(int32 *pCount, uint32 **pWeights) const;   /* swvMorphingMesh_Weights, 0x01011900 */
    void getWeights(int32 count, uint32 *weights);   /* swvMorphingMesh_GetWeightsValue, 0x0101191C */
    void blendDefaultColor();   /* swvMorphingMesh_BlendDefaultColor, 0x01021F28 */
    void setWeights(int32 count, const float *weights);   /* swvMorphingMesh_SetWeightsValue, 0x01023C90 */
    static MorphingMesh *create();   /* swvMorphingMesh_New, 0x0100E924 */

    int32 field_ac;                    /* +0xac */
    VertexBuffer *field_b0;            /* +0xb0 */
    IntArray field_b4;                 /* +0xb4 */
    MorphTargetArray field_c4;         /* +0xc4 */
    WordArray field_d4;                /* +0xd4 */
};

/* ---- VertexBuffer: swvVertexBuffer_* in the listing; engine vtable 0x01002210 and 0x01002210_SEC at +4 ---- */
class VertexBuffer : public Object3D {
public:
    VertexBuffer();   /* swvVertexBuffer_Construct, 0x01028898 */
    virtual ~VertexBuffer();   /* swvVertexBuffer_Destroy, 0x0102A6F4 */

    virtual void read(M3GRecord *stream);   /* swvM3G_ReadVertexBuffer, 0x0101EBC8 */
    virtual int32 getType() const;   /* swvVertexBuffer_GetType, 0x01026170 */
    virtual Object3D *clone();   /* swvVertexBuffer_Clone, 0x010075C4 */
    virtual int32 reference(int32 index) const;   /* swvVertexBuffer_Reference, 0x01011DE0 */
    virtual void setAnimated(int32 property, int32 components, const float *valuesFloats);   /* swvVertexBuffer_SetAnimatedValue, 0x01022600 */
    virtual int32 isAnimatable(int32 property) const;   /* swvVertexBuffer_IsAnimatable, 0x010123B0 */

    VertexBuffer *copyFrom(VertexBuffer *source);   /* swvVertexBuffer_CopyFrom, 0x01006A10 */
    VertexArray *getPositions(int32 length, float *scaleBias) const;   /* swvVertexBuffer_GetPositionsValue, 0x010100F0 */
    VertexArray *array(int32 attribute) const;   /* swvVertexBuffer_Array, 0x01010F60 */
    int32 hasOnlyArray(const VertexArray *array) const;   /* swvVertexBuffer_HasOnlyArray, 0x01013B34 */
    void setColors(VertexArray *colors);   /* swvVertexBuffer_SetColorsValue, 0x010209AC */
    void setNormals(VertexArray *normals);   /* swvVertexBuffer_SetNormalsValue, 0x010220B0 */
    void setPositions(VertexArray *positions, float scale, int32 length, const float *bias);   /* swvVertexBuffer_SetPositionsValue, 0x0102234C */
    void setTexCoords(uint32 index, VertexArray *texCoords, float scale, int32 length, const float *bias);   /* swvVertexBuffer_SetTexCoordsValue, 0x0102358C */
    void setArray(VertexArray **slot, VertexArray *array);   /* swvVertexBuffer_SetArray, 0x01023B3C */
    void resetVertexCount();   /* swvVertexBuffer_ResetVertexCount, 0x01026650 */
    static VertexBuffer *create();   /* swvVertexBuffer_New, 0x0100E948 */
    static uint8 *getTexCoords(const VertexBuffer *buffer, uint32 index, int32 length, uint32 *scaleBias);   /* swvVertexBuffer_GetTexCoordsValue, 0x01010828 */

    int32 vertexCount;                 /* +0x1c the vertex count: that of its arrays, which must all agree (swvVertexBuffer_SetArray, s... */
    uint32 defaultColor;               /* +0x20 the default colour (ARGB) */
    VertexArray *positions;            /* +0x24 the positions (a VertexArray; attribute 0) */
    VertexArray *normals;              /* +0x28 the normals (attribute 2; corrected, was "the colours": swvVertexBuffer_SetNormalsValue... */
    VertexArray *colours;              /* +0x2c the colours (attribute 1; corrected, was "the normals": swvVertexBuffer_SetColorsValue... */
    VertexArray *texCoords[2];         /* +0x30 the texture coordinates of units 0 / 1 (attributes 3, 4) */
    float positionsBias;               /* +0x38 the positions' bias (3 floats) and scale (swvVertexBuffer_SetPositionsValue) */
    float field_3c;                    /* +0x3c */
    float field_40;                    /* +0x40 */
    float field_44;                    /* +0x44 */
    Vec3 normalsBiasAnd;               /* +0x48 the normals' bias and scale (swvVertexBuffer_SetNormalsValue: to -1 .. 1) */
    float field_54;                    /* +0x54 */
    Vec3 textureCoordinatesBias[2];    /* +0x58 the texture coordinates' bias, 3 floats a unit; +0x70 / +0x74 their scales */
    uint8 pad_70[0x8];
};

/* ---- RayIntersectionBase: swvRayIntersectionBase_* in the listing; engine vtable 0x01002248 and 0x01002248_SEC at +4 ---- */
class RayIntersectionBase : public RootObject, public RootInterface {
public:
    virtual ~RayIntersectionBase();   /* swvRayIntersectionBase_Destroy, 0x0102A7A8 */

    virtual void read(uint8 *stream) = 0;   /* pure (rt_pvfn) */

};

/* ---- FactoryTable: swvFactoryTable_* in the listing; engine vtable 0x01002268 ---- */
class FactoryTable : public RootObject {
public:
    FactoryTable();   /* swvFactoryTable_Construct, 0x010098FC */
    virtual ~FactoryTable();   /* swvFactoryTable_Destroy, 0x0102A84C */

    void init();   /* swvFactoryTable_Init, 0x010082CC */
    void registerTypes();   /* swvFactoryTable_RegisterTypes, 0x0102F514 */
    void registerExtraTypes();   /* swvFactoryTable_RegisterExtraTypes, 0x0102F774 */
    void registerAll();   /* swvFactoryTable_RegisterAll, 0x0102F7B0 */
    static void create();   /* swvFactoryTable_Create, 0x010098FC */
    static void register_(FactoryTable *table, int32 type, uint32 create);   /* swvFactoryTable_Register, 0x01019F00 */
    static void registerNone(FactoryTable *table);   /* swvFactoryTable_RegisterNone, 0x0102F7AC */

    Object3D *(*creators[30])();       /* +0x04 */
};

/* ---- AnimationTrack: swvAnimationTrack_* in the listing; engine vtable 0x0100229C and 0x0100229C_SEC at +4 ---- */
class AnimationTrack : public Object3D {
public:
    AnimationTrack();   /* swvAnimationTrack_Construct, 0x01028ABC */
    virtual ~AnimationTrack();   /* swvAnimationTrack_Destroy, 0x0102A910 */

    virtual void read(M3GRecord *stream);   /* swvM3G_ReadAnimationTrack, 0x0101EF44 */
    virtual int32 getType() const;   /* swvAnimationTrack_GetType, 0x01026178 */
    virtual Object3D *clone();   /* swvAnimationTrack_Clone, 0x01007624 */
    virtual int32 reference(int32 index) const;   /* swvAnimationTrack_Reference, 0x01011E44 */

    void init(KeyframeSequence *sequence, int32 property);   /* swvAnimationTrack_InitValue, 0x010082F0 */
    int32 sample(int32 worldTime, int32 count, float *value, float weight) const;   /* swvAnimationTrack_Sample, 0x01010DE0 */
    void setController(AnimationController *controller);   /* swvAnimationTrack_SetControllerValue, 0x01020B34 */
    static AnimationTrack *create();   /* swvAnimationTrack_New, 0x0100E96C */
    static uint32 componentCounts(const AnimationTrack *track, int32 property);   /* swvAnimationTrack_ComponentCounts, 0x01010DAC */

    KeyframeSequence *keyframeSequence; /* +0x1c the keyframe sequence (its reference count taken; getKeyframeSequence, swvAnimationTrac... */
    AnimationController *controller;   /* +0x20 the animation controller, or NULL (getController / setController, swvAnimationTrack_Set... */
    int32 targetProperty;              /* +0x24 the target property (SwerveAnimTarget; swvAnimationTrack_GetTargetProperty) */
};

/* ---- SectionStored: swvSectionStored_* in the listing; engine vtable 0x010022D4 ---- */
class SectionStored : public Section {
public:
    SectionStored();   /* swvSectionStored_Construct, 0x01028AFC */
    virtual ~SectionStored();   /* swvSectionStored_Destroy, 0x0102A974 */

    virtual int32 feed(const uint8 *data, int32 length);   /* swvSectionStored_Feed, 0x01009BA4 */
    virtual int32 dataWord() const;   /* swvSectionStored_Get08, 0x01007D60 */

    int32 field_08;                    /* +0x08 */
};

/* ---- SectionZlib: swvSectionZlib_* in the listing; engine vtable 0x010022E0 ---- */
class SectionZlib : public Section {
public:
    SectionZlib();   /* swvSectionZlib_Construct, 0x01028B28 */
    virtual ~SectionZlib();   /* swvSectionZlib_Destroy, 0x0102A9B0 */

    virtual int32 feed(const uint8 *dataBytes, int32 length);   /* swvSectionZlib_Feed, 0x01009BB8 */
    virtual int32 dataWord() const;   /* swvSectionZlib_Get0c, 0x01007D68 */

    uint32 init(Loader *sink);   /* swvSectionZlib_Init, 0x0100835C */

    int32 field_08;                    /* +0x08 */
    int32 field_0c;                    /* +0x0c */
};

/* ---- CompositingMode: swvCompositingMode_* in the listing; engine vtable 0x010022EC and 0x010022EC_SEC at +4 ---- */
class CompositingMode : public Object3D {
public:
    CompositingMode();   /* swvCompositingMode_Construct, 0x01028B58 */
    virtual ~CompositingMode();   /* swvCompositingMode_Destroy, 0x0102AA04 */

    virtual void read(M3GRecord *stream);   /* swvM3G_ReadCompositingMode, 0x0101F024 */
    virtual int32 getType() const;   /* swvCompositingMode_GetType, 0x01026180 */
    virtual Object3D *clone();   /* swvCompositingMode_Clone, 0x010076E0 */

    static CompositingMode *create();   /* swvCompositingMode_New, 0x0100E990 */

    int32 colorWrite;                  /* +0x1c the colour write and the alpha write enables (0 or 1) */
    int32 alphaWrite;                  /* +0x20 the colour write and the alpha write enables (0 or 1) */
    int32 depthTest;                   /* +0x24 the depth test and the depth write enables (0 or 1) */
    int32 depthWrite;                  /* +0x28 the depth test and the depth write enables (0 or 1) */
    int32 blending;                    /* +0x2c the blending: ALPHA 0x40, ALPHA_ADD 0x41, MODULATE 0x42, MODULATE_X2 0x43, REPLACE 0x44 */
    float alphaThreshold;              /* +0x30 the alpha threshold, a float 0.0 .. 1.0 (the file's byte / 255) */
    float depthOffsetFactor;           /* +0x34 the depth offset factor and units (floats) */
    float depthOffsetUnits;            /* +0x38 the depth offset factor and units (floats) */
};

/* ---- RayIntersection: swvRayIntersection_* in the listing; engine vtable 0x01002324 and 0x01002324_SEC at +4 ---- */
class RayIntersection : public RayIntersectionBase {
public:
    RayIntersection();   /* swvRayIntersection_Construct, 0x01009A04 */
    virtual ~RayIntersection();   /* swvRayIntersection_Destroy, 0x0102AA48 */

    virtual void read(uint8 *stream);   /* swvM3G_ReadRayIntersection, 0x0101F0B0 */
    virtual int32 getType() const;   /* swvRayIntersection_GetType, 0x01026188 */

    void getRay(int32 length, float *out) const;   /* swvRayIntersection_GetRayValue, 0x01010384 */
    void setIntersected(Node *node);   /* swvRayIntersection_SetIntersected, 0x01021B7C */
    void setRay(const Vec3 *origin, const float *direction);   /* swvRayIntersection_SetRay, 0x01022A94 */
    RayIntersection *assign(const uint8 *source);   /* swvRayIntersection_Assign, 0x01027A54 */
    static RayIntersection *create();   /* swvRayIntersection_New, 0x0100E9B4 */

    Node *intersected;                 /* +0x0c */
    int32 submeshIndex;                /* +0x10 */
    float distance;                    /* +0x14 */
    float textureS[2];                 /* +0x18 */
    float textureT[2];                 /* +0x20 */
    Vec3 normal;                       /* +0x28 */
    Vec3 rayOrigin;                    /* +0x34 */
    Vec3 rayDirection;                 /* +0x40 */
};

/* ---- VertexStageVectorArray: swvVertexStageVectorArray_* in the listing; engine vtable 0x01002570 ---- */
class VertexStageVectorArray : public Array {
public:
    virtual ~VertexStageVectorArray();   /* swvVertexStageVectorArray_Destroy, 0x0102B964 */

    virtual void move(uint8 *source, uint8 *destination, int32 count);   /* swvVertexStageVectorArray_Move, 0x01008F4C */
    virtual uint8 *allocate(int32 capacity);   /* swvVertexStageVectorArray_Allocate, 0x0100385C */
    virtual void free(uint8 *items);   /* swvVertexStageVectorArray_Free, 0x01009D88 */

};

/* ---- VertexStageEntryArray: swvVertexStageEntryArray_* in the listing; engine vtable 0x010024F0 ---- */
class VertexStageEntryArray : public Array {
public:
    virtual ~VertexStageEntryArray();   /* swvVertexStageEntryArray_Destroy, 0x0102B5A4 */

    virtual void move(uint8 *source, uint8 *destination, int32 count);   /* swvVertexStageEntryArray_Move, 0x01008C54 */
    virtual uint8 *allocate(int32 capacity);   /* swvVertexStageEntryArray_Allocate, 0x010037A0 */
    virtual void free(uint8 *items);   /* swvVertexStageEntryArray_Free, 0x01009D44 */

};

/* ---- VertexStage: swvVertexStage_* in the listing; engine vtable 0x0100235C ---- */
class VertexStage : public RootObject {
public:
    VertexStage();   /* swvVertexStage_Construct, 0x01028BB0 */
    virtual ~VertexStage();   /* swvVertexStage_Destroy, 0x0102AB04 */

    void reset();   /* swvVertexStage_Reset, 0x01006020 */
    int32 *projectedVertex(int32 index, int32 *reciprocal);   /* swvVertexStage_ProjectedVertex, 0x01009EAC */
    uint32 buildMatrices(const Matrix4 *matrix, int32 wantVisible);   /* swvVertexStage_BuildMatrices, 0x0100A470 */
    int32 *normal(int32 index);   /* swvVertexStage_Normal, 0x0100FDEC */
    int32 *texCoord(int32 index);   /* swvVertexStage_TexCoord, 0x01010148 */
    void eyeVertex(int32 index, int32 **vector, int32 *w, int32 *shift);   /* swvVertexStage_EyeVertex, 0x0101070C */
    void vertex(int32 index, int32 **vector, int32 *w);   /* swvVertexStage_Vertex, 0x01010E84 */
    void setEyeTransform(const VertexArray *positions, const Matrix4 *matrix, float scale, const float *bias);   /* swvVertexStage_SetEyeTransform, 0x010125E4 */
    void setClipTransform(const VertexArray *positions, const Matrix4 *matrix, float scale, const float *bias, uint32 *visible);   /* swvVertexStage_SetClipTransform, 0x010127FC */
    void transformAll();   /* swvVertexStage_TransformAll, 0x010254F0 */

    VertexArray *field_04;             /* +0x04 */
    Matrix4 field_08;                  /* +0x08 */
    uint8 pad_4c[0x40];
    uint32 field_8c;                   /* +0x8c */
    VertexStageVectorArray field_90[2]; /* +0x90 */
    FixedArray field_b0[2];            /* +0xb0 */
    ByteArray field_d0;                /* +0xd0 */
    VertexStageEntryArray field_e0;    /* +0xe0 */
    SkinnedMesh *field_f0;             /* +0xf0 */
    float field_f4;                    /* +0xf4 */
    float field_f8;                    /* +0xf8 */
    float field_fc;                    /* +0xfc */
    float field_100;                   /* +0x100 */
    int32 field_104;                   /* +0x104 */
    int32 field_108;                   /* +0x108 */
    int32 field_10c;                   /* +0x10c */
    int32 field_110;                   /* +0x110 */
};

/* ---- KeyframeSequence: swvKeyframeSequence_* in the listing; engine vtable 0x01002360 and 0x01002360_SEC at +4; the listing's struct SwvKeyframeSequence ---- */
class KeyframeSequence : public Object3D {
public:
    KeyframeSequence(int32 keyframeCount, int32 componentCount, int32 interpolation);   /* swvKeyframeSequence_Construct, 0x01008398 */
    KeyframeSequence();   /* swvKeyframeSequence_ConstructEmpty, 0x01028CC8 */
    virtual ~KeyframeSequence();   /* swvKeyframeSequence_Destroy, 0x0102AC8C */

    virtual void read(M3GRecord *stream);   /* swvM3G_ReadKeyframeSequence, 0x0101F0B4 */
    virtual int32 getType() const;   /* swvKeyframeSequence_GetType, 0x01026190 */
    virtual Object3D *clone();   /* swvKeyframeSequence_Clone, 0x01007780 */

    void buildTangents(int32 quaternions);   /* swvKeyframeSequence_BuildTangents, 0x01004C4C */
    float sample(float time, int32 count, float *value, float weight);   /* swvKeyframeSequence_Sample, 0x01010F98 */
    void setKeyframe(int32 index, int32 time, int32 valueLength, const float *value);   /* swvKeyframeSequence_SetKeyframeValue, 0x01021BAC */
    void prepare();   /* swvKeyframeSequence_Prepare, 0x010266C0 */
    static int32 validCount(const KeyframeSequence *sequence);   /* swvKeyframeSequence_ValidCount, 0x01004C0C */
    static int32 keyframeWords(const KeyframeSequence *sequence);   /* swvKeyframeSequence_KeyframeWords, 0x01004C30 */
    static KeyframeSequence *create();   /* swvKeyframeSequence_New, 0x0100EA80 */
    static int32 previousValid(const KeyframeSequence *sequence, int32 keyframe);   /* swvKeyframeSequence_PreviousValid, 0x01011AE0 */
    static int32 nextValid(const KeyframeSequence *sequence, int32 keyframe);   /* swvKeyframeSequence_NextValid, 0x01011B4C */
    static void setDuration(KeyframeSequence *sequence, int32 duration);   /* swvKeyframeSequence_SetDurationValue, 0x01020C44 */
    static void setValidRange(KeyframeSequence *sequence, int32 first, int32 last);   /* swvKeyframeSequence_SetValidRangeValue, 0x01023AF0 */

    int32 interpolation;               /* +0x1c +0x1c 0xb0 .. 0xb4 */
    int32 repeatMode;                  /* +0x20 +0x20 0xc0 CONSTANT, 0xc1 LOOP (JSR-184 1.1, KeyframeSequence.getRepeatMode, slot 21, 0... */
    float duration;                    /* +0x24 +0x24 the duration as float bits (swv_fflt of +0x28); must be above 0 */
    int32 durationInt;                 /* +0x28 +0x28 the duration, an int: the M3G file's UInt32 (swvM3G_ReadKeyframeSequence) and wha... */
    int32 validFirst;                  /* +0x2c +0x2c the valid range (setValidRange); first > last: it wraps, and the wrapped keyframe... */
    int32 validLast;                   /* +0x30 +0x30 */
    int32 componentCount;              /* +0x34 +0x34 */
    int32 keyframeCount;               /* +0x38 +0x38 */
    WordArray keyframeArray;           /* +0x3c +0x3c the keyframes' engine word array: its vtable (0x01001ED4), +0x40 its items, +0x44... */
    int32 prepared;                    /* +0x4c +0x4c set by swvKeyframeSequence_Prepare */
};

/* ---- RendererVertex: swvRendererVertex_* in the listing ---- */
struct RendererVertex {
    RendererVertex();   /* swvRendererVertex_Construct, 0x01027DBC */
    ~RendererVertex();   /* swvRendererVertex_Destroy, 0x01029E04 */

    uint8 pad_00[0x4];
};

/* ---- RenderList: swvRenderList_* in the listing; engine vtable 0x01002650 ---- */
class RenderList : public Array {
public:
    virtual ~RenderList();   /* swvRenderList_Destroy, 0x0102BFC8 */

    virtual void move(uint8 *source, uint8 *destination, int32 count);   /* swvRenderList_Move, 0x01009548 */
    virtual uint8 *allocate(int32 capacity);   /* swvRenderList_Allocate, 0x01003A00 */
    virtual void free(uint8 *items);   /* swvRenderList_Free, 0x01009E44 */

};

/* ---- ClipVertexArray: swvClipVertexArray_* in the listing; engine vtable 0x01002518 ---- */
class ClipVertexArray : public Array {
public:
    virtual ~ClipVertexArray();   /* swvClipVertexArray_Destroy, 0x0102B654 */

    virtual void move(uint8 *source, uint8 *destination, int32 count);   /* swvClipVertexArray_Move, 0x01008D44 */
    virtual uint8 *allocate(int32 capacity);   /* swvClipVertexArray_Allocate, 0x010037F0 */
    virtual void free(uint8 *items);   /* swvClipVertexArray_Free, 0x01009D54 */

};

/* ---- RendererLightArray: swvRendererLightArray_* in the listing; engine vtable 0x010025C0 ---- */
class RendererLightArray : public Array {
public:
    virtual ~RendererLightArray();   /* swvRendererLightArray_Destroy, 0x0102BBF8 */

    virtual void move(uint8 *source, uint8 *destination, int32 count);   /* swvRendererLightArray_Move, 0x010090FC */
    virtual uint8 *allocate(int32 capacity);   /* swvRendererLightArray_Allocate, 0x010038C8 */
    virtual void free(uint8 *items);   /* swvRendererLightArray_Free, 0x01009DBC */

};

/* ---- Renderer: swvRenderer_* in the listing; engine vtable 0x01002398 ---- */
class Renderer : public RootObject {
public:
    Renderer();   /* swvRenderer_Construct, 0x01028D2C */
    virtual ~Renderer();   /* swvRenderer_Destroy, 0x0102AD0C */

    virtual void resetVertexStages();   /* swvRenderer_ResetVertexStages, 0x01005EB8 */
    virtual void bindGraphics3D(Graphics3D *graphics);   /* swvRenderer_BindGraphics3D, 0x01024058 */
    virtual void setTargetPixels(uint8 *graphics);   /* swvRenderer_SetTargetPixels, 0x010266B0 */
    virtual void setViewport(int32 x, int32 y, int32 width, int32 height);   /* swvRenderer_SetViewport, 0x01023C60 */
    virtual void clearBackground(Background *background, Camera *camera);   /* swvRenderer_ClearBackground, 0x01005104 */
    virtual Renderer *bindCamera(Camera *camera, const Matrix4 *cameraToWorld);   /* swvRenderer_BindCamera, 0x010204EC */
    virtual void bindLights(int32 count, Light **lights, const uint8 *transforms);   /* swvRenderer_BindLights, 0x01021D50 */
    virtual void renderSubmesh(VertexBuffer *vertices, IndexBuffer *triangles, Appearance *appearance, const uint8 *transform, int32 scope);   /* swvRenderer_RenderSubmesh, 0x0101D01C */
    virtual void renderNode(Node *node, const uint8 *transform);   /* swvRenderer_RenderNode, 0x0101A380 */
    virtual int32 renderWorld(World *world);   /* swvRenderer_RenderWorld, 0x0101D21C */
    virtual int32 kind() const;   /* swvRenderer_Kind, 0x0100F4D4 */
    virtual void drawSprite3D(Sprite3D *sprite);   /* swvRenderer_DrawSprite3D, 0x0101A89C */

    void addRenderItem(Node *node, int32 submesh, int32 blended, int32 layer, int32 *depth);   /* swvRenderer_AddRenderItem, 0x0100300C */
    void clearDepthRect(int32 x, int32 y, int32 width, int32 height);   /* swvRenderer_ClearDepthRect, 0x01005F28 */
    int32 clipPlane(int32 first, uint32 plane);   /* swvRenderer_ClipPlane, 0x01006240 */
    void copyDepthImage(int32 x, int32 y, int32 width, int32 height, int32 u, int32 v, int32 du, int32 dv, int32 stride, int32 imageWidth, int32 imageHeight);   /* swvRenderer_CopyDepthImage, 0x0100973C */
    void clipTriangle();   /* swvRenderer_ClipTriangle, 0x0100A624 */
    void windowVertex(int32 *raster, const int32 *vector) const;   /* swvRenderer_WindowVertex, 0x01017DC4 */
    void rasterVertex(int32 *raster, const int32 *vector, int32 w) const;   /* swvRenderer_RasterVertex, 0x01017EB8 */
    void collectNode(Node *node);   /* swvRenderer_CollectNode, 0x0101A514 */
    void buildRenderList(Node *node);   /* swvRenderer_BuildRenderList, 0x0101A830 */
    uint8 *drawRenderList();   /* swvRenderer_DrawRenderList, 0x0101BB58 */
    void drawSubmesh(VertexBuffer *vertices, IndexBuffer *triangles, Appearance *appearance, int32 scope);   /* swvRenderer_DrawSubmesh, 0x0101BD48 */
    void prepareVertices(const Matrix4 *world, float scale);   /* swvRenderer_PrepareVertices, 0x010255DC */
    uint16 *depthBuffer() const;   /* swvRenderer_DepthBuffer, 0x01035388 */
    static Renderer *create();   /* swvRenderer_New, 0x01009AD0 */
    static void makeClipVertex(ClipVertex *clip, const uint8 *vertex, const int32 *texCoords, int32 count);   /* swvRenderer_MakeClipVertex, 0x010222A8 */

    Graphics3D *graphics3D;            /* +0x04 */
    Raster *raster;                    /* +0x08 */
    float field_0c;                    /* +0x0c */
    RenderList field_10;               /* +0x10 */
    int32 field_20;                    /* +0x20 */
    Matrix4 field_24[3];               /* +0x24 */
    int32 field_f0;                    /* +0xf0 */
    int32 field_f4;                    /* +0xf4 */
    uint8 pad_f8[0x4];
    int32 field_fc;                    /* +0xfc */
    int32 field_100;                   /* +0x100 */
    int32 field_104;                   /* +0x104 */
    uint32 field_108;                  /* +0x108 */
    ClipVertexArray field_10c;         /* +0x10c */
    uint8 pad_11c[0x21c];
    uint32 field_338;                  /* +0x338 */
    uint32 field_33c;                  /* +0x33c */
    uint32 field_340;                  /* +0x340 */
    int32 field_344;                   /* +0x344 */
    uint32 field_348;                  /* +0x348 */
    uint32 field_34c;                  /* +0x34c */
    int32 field_350;                   /* +0x350 */
    uint32 field_354;                  /* +0x354 */
    int32 field_358;                   /* +0x358 */
    uint8 pad_35c[0x10];
    uint8 *field_36c;                  /* +0x36c */
    uint32 field_370;                  /* +0x370 */
    uint8 *field_374;                  /* +0x374 */
    int32 field_378;                   /* +0x378 */
    Matrix4 field_37c[2];              /* +0x37c */
    int32 field_404;                   /* +0x404 */
    VertexStage field_408[5];          /* +0x408 */
    ByteArray field_96c;               /* +0x96c */
    Vec3Array field_97c;               /* +0x97c */
    RendererLightArray field_98c;      /* +0x98c */
    uint8 pad_99c[0xc];
    CompositingMode *field_9a8;        /* +0x9a8 */
    HalfwordArray field_9ac;           /* +0x9ac */
    uint8 *field_9bc;                  /* +0x9bc */
    World *field_9c0;                  /* +0x9c0 */
    RendererVertex field_9c4[3];       /* +0x9c4 */
    uint8 pad_9d0[0x34];
    int32 field_a04;                   /* +0xa04 */
    uint8 pad_a08[0x6];
    uint8 field_a0e;                   /* +0xa0e */
    uint8 pad_a0f[0x51];
    int32 field_a60;                   /* +0xa60 */
    uint8 pad_a64[0x6];
    uint8 field_a6a;                   /* +0xa6a */
    uint8 pad_a6b[0x51];
    int32 field_abc;                   /* +0xabc */
    uint8 pad_ac0[0x6];
    uint8 field_ac6;                   /* +0xac6 */
    uint8 pad_ac7[0x11];
    float field_ad8;                   /* +0xad8 */
    float field_adc;                   /* +0xadc */
    float field_ae0;                   /* +0xae0 */
};

/* ---- AlignmentNodeArray: swvAlignmentNodeArray_* in the listing; engine vtable 0x010023CC ---- */
class AlignmentNodeArray : public Array {
public:
    virtual ~AlignmentNodeArray();   /* swvAlignmentNodeArray_Destroy, 0x0102AFAC */

    virtual void move(uint8 *sourceBytes, uint8 *destinationBytes, int32 count);   /* swvAlignmentNodeArray_Move, 0x01008A1C */
    virtual uint8 *allocate(int32 capacity);   /* swvAlignmentNodeArray_Allocate, 0x010036F4 */
    virtual void free(uint8 *itemsBytes);   /* swvAlignmentNodeArray_Free, 0x01009CF4 */

};

/* ---- AlignmentTrackerArray: swvAlignmentTrackerArray_* in the listing; engine vtable 0x01002664 ---- */
class AlignmentTrackerArray : public Array {
public:
    virtual ~AlignmentTrackerArray();   /* swvAlignmentTrackerArray_Destroy, 0x0102C020 */

    virtual void move(uint8 *sourceBytes, uint8 *destinationBytes, int32 count);   /* swvAlignmentTrackerArray_Move, 0x010095E0 */
    virtual uint8 *allocate(int32 capacity);   /* swvAlignmentTrackerArray_Allocate, 0x01003A10 */
    virtual void free(uint8 *itemsBytes);   /* swvAlignmentTrackerArray_Free, 0x01009E4C */

    void removeTracker(int32 index);   /* swvAlignment_RemoveTracker, 0x0101A2A4 */

};

/* ---- AlignmentTrackerList: swvAlignmentTrackerList_* in the listing; engine vtable 0x010023E0 ---- */
class AlignmentTrackerList : public RootObject {
public:
    AlignmentTrackerList();   /* swvAlignmentTrackerList_Construct, 0x0100F810 */
    virtual ~AlignmentTrackerList();   /* swvAlignmentTrackerList_Destroy, 0x0102B004 */

    void registerReference(Node *node, Node *reference);   /* swvAlignment_RegisterReference, 0x0101FFBC */
    static AlignmentTrackerList *trackers();   /* swvAlignment_Trackers, 0x0100F810 */

    AlignmentTrackerArray field_04;    /* +0x04 */
};

/* ---- Raster: swvRaster_* in the listing; engine vtable 0x0100240C ---- */
class Raster : public RootObject {
public:
    Raster();   /* swvRaster_Construct, 0x01028F54 */
    virtual ~Raster();   /* swvRaster_Destroy, 0x0102B1E8 */

    void setupFlatDither();   /* swv_SetupFlatDither, 0x01004B54 */
    void clippedSpan();   /* swv_RasterClippedSpan, 0x01006078 */
    int32 quadBlit(int32 scaled);   /* swv_RasterQuadBlit, 0x0100B280 */
    void quad(int32 scaled, uint8 *vertex0, uint8 *vertex1, uint8 *vertex2, uint8 *vertex3);   /* swv_RasterQuad, 0x0100BAE0 */
    void triangle(uint8 *vertex0, uint8 *vertex1, uint8 *vertex2);   /* swv_RasterTriangle, 0x0100CEF4 */
    void triangleSetup();   /* swv_RasterTriangleSetup, 0x0100CF00 */
    void fillRect(int32 x, int32 y, int32 width, int32 height, uint16 colour, uint8 alpha);   /* swv_FillRect, 0x0100ECA0 */
    void setCompositingMode(const uint8 *mode);   /* swvRaster_SetCompositingMode, 0x01020A28 */
    void setFog(const Fog *fog);   /* swvRaster_SetFog, 0x01020CC0 */
    void triangleGradients();   /* swv_RasterTriangleGradients, 0x01020DEC */
    void setDepthBufferEnabled(int32 enabled);   /* swvRaster_SetDepthBufferEnabled, 0x01021AAC */
    void setImageTexture(Image2D *image);   /* swvRaster_SetImageTexture, 0x0102329C */
    void setTexture(int32 unit, const Texture2D *texture, uint32 mode);   /* swvRaster_SetTexture, 0x010236C4 */
    void setAlphaTarget(uint8 *alpha, int32 stride);   /* swvRaster_SetAlphaTarget, 0x01024274 */
    void setTarget(uint16 *pixels, int32 width, int32 height, int32 stride, uint16 *depthBuffer, int32 depthBufferFlag);   /* swvRaster_SetTarget, 0x01024280 */
    void drawBackgroundImage(int32 x, int32 y, int32 width, int32 height, int32 u, int32 v, int32 du, int32 dv);   /* swvRaster_DrawBackgroundImage, 0x01024A8C */
    void setPixels(uint16 *pixels);   /* swvRaster_SetPixels, 0x01026540 */

    uint32 field_04;                   /* +0x04 */
    uint16 *field_08;                  /* +0x08 */
    uint16 *field_0c;                  /* +0x0c */
    int32 field_10;                    /* +0x10 */
    uint32 field_14;                   /* +0x14 */
    int32 field_18;                    /* +0x18 */
    int32 field_1c;                    /* +0x1c */
    int32 field_20;                    /* +0x20 */
    uint8 pad_24[0x4];
    int32 field_28;                    /* +0x28 */
    uint8 pad_2c[0x4];
    int32 field_30;                    /* +0x30 */
    uint8 pad_34[0x4];
    int32 field_38;                    /* +0x38 */
    int32 field_3c;                    /* +0x3c */
    int32 field_40;                    /* +0x40 */
    int32 field_44;                    /* +0x44 */
    int32 field_48;                    /* +0x48 */
    int32 field_4c;                    /* +0x4c */
    uint8 pad_50[0x18];
    int32 field_68;                    /* +0x68 */
    int32 field_6c;                    /* +0x6c */
    int32 field_70;                    /* +0x70 */
    int32 field_74;                    /* +0x74 */
    int32 field_78;                    /* +0x78 */
    int32 field_7c;                    /* +0x7c */
    uint8 pad_80[0x24];
    int32 field_a4;                    /* +0xa4 */
    int32 field_a8;                    /* +0xa8 */
    int32 field_ac;                    /* +0xac */
    uint8 pad_b0[0x24];
    int32 field_d4;                    /* +0xd4 */
    int32 field_d8;                    /* +0xd8 */
    int32 field_dc;                    /* +0xdc */
    uint32 field_e0;                   /* +0xe0 */
    int32 field_e4;                    /* +0xe4 */
    int32 field_e8;                    /* +0xe8 */
    uint8 pad_ec[0x4];
    int32 field_f0;                    /* +0xf0 */
    uint8 pad_f4[0x4];
    int32 field_f8;                    /* +0xf8 */
    uint8 pad_fc[0x5c];
    int32 field_158;                   /* +0x158 */
    int32 field_15c;                   /* +0x15c */
    uint8 pad_160[0xc];
    int32 field_16c;                   /* +0x16c */
    int32 field_170;                   /* +0x170 */
    uint8 pad_174[0x8];
    uint32 field_17c;                  /* +0x17c */
    uint8 pad_180[0xc];
    int32 field_18c;                   /* +0x18c */
    uint8 pad_190[0x24];
    int32 field_1b4;                   /* +0x1b4 */
    int32 field_1b8;                   /* +0x1b8 */
    int32 field_1bc;                   /* +0x1bc */
    int32 field_1c0;                   /* +0x1c0 */
    int32 field_1c4;                   /* +0x1c4 */
    int32 field_1c8;                   /* +0x1c8 */
    uint8 pad_1cc[0x4];
    int32 field_1d0;                   /* +0x1d0 */
    uint8 pad_1d4[0x4];
    int32 field_1d8;                   /* +0x1d8 */
    uint8 pad_1dc[0x4];
    int32 field_1e0;                   /* +0x1e0 */
    int32 field_1e4;                   /* +0x1e4 */
    int32 field_1e8;                   /* +0x1e8 */
    int32 field_1ec;                   /* +0x1ec */
    int32 field_1f0;                   /* +0x1f0 */
    uint8 pad_1f4[0xc];
    int32 field_200;                   /* +0x200 */
    uint8 pad_204[0x4];
    int32 field_208;                   /* +0x208 */
    int32 field_20c;                   /* +0x20c */
    uint8 pad_210[0x4];
    int32 field_214;                   /* +0x214 */
    int32 field_218;                   /* +0x218 */
    uint8 pad_21c[0x4];
    int32 field_220;                   /* +0x220 */
    uint8 pad_224[0x34];
    uint32 field_258;                  /* +0x258 */
    int32 field_25c;                   /* +0x25c */
    uint8 *field_260;                  /* +0x260 */
    int32 field_264;                   /* +0x264 */
    int32 field_268;                   /* +0x268 */
    int32 field_26c;                   /* +0x26c */
    uint32 field_270;                  /* +0x270 */
    uint32 field_274;                  /* +0x274 */
    uint32 field_278;                  /* +0x278 */
    uint8 *pixels;                     /* +0x27c */
    int32 field_280;                   /* +0x280 */
    int32 field_284;                   /* +0x284 */
    int32 field_288;                   /* +0x288 */
    uint32 field_28c;                  /* +0x28c */
    int32 *field_290;                  /* +0x290 */
    int32 *field_294;                  /* +0x294 */
    int32 *field_298;                  /* +0x298 */
    uint32 field_29c;                  /* +0x29c */
    uint16 *field_2a0;                 /* +0x2a0 */
    uint32 field_2a4;                  /* +0x2a4 */
    int32 depthBufferEnabled;          /* +0x2a8 */
    int32 field_2ac;                   /* +0x2ac */
    int32 field_2b0;                   /* +0x2b0 */
    int32 field_2b4;                   /* +0x2b4 */
    void (*spanRoutine)(Raster *);     /* +0x2b8 */
};

/* ---- TriangleStripArray: swvTriangleStripArray_* in the listing; engine vtable 0x01002454 and 0x01002454_SEC at +4 ---- */
class TriangleStripArray : public IndexBuffer {
public:
    TriangleStripArray();   /* swvTriangleStripArray_Construct, 0x010290C4 */
    virtual ~TriangleStripArray();   /* swvTriangleStripArray_Destroy, 0x0102B324 */

    virtual void read(M3GRecord *stream);   /* swvM3G_ReadTriangleStripArray, 0x0101F3E4 */
    virtual int32 getType() const;   /* swvTriangleStripArray_GetType, 0x010261A0 */
    virtual Object3D *clone();   /* swvTriangleStripArray_Clone, 0x01007864 */

    void initExplicit(int32 indexCount, const int32 *indices, int32 stripCount, const int32 *stripLengths);   /* swvTriangleStripArray_InitExplicitValue, 0x0100844C */
    void initImplicit(int32 firstIndex, int32 stripCount, const int32 *stripLengths);   /* swvTriangleStripArray_InitImplicitValue, 0x01008540 */
    static TriangleStripArray *create();   /* swvTriangleStripArray_New, 0x0100EAA4 */

    uint32 field_1c;                   /* +0x1c */
    int32 implicit;                    /* +0x20 */
    uint16 firstIndex;                 /* +0x24 */
    uint8 pad_26[0x2];
    HalfwordArray indices;             /* +0x28 */
    HalfwordArray stripLengths;        /* +0x38 */
};

/* ---- AnimationController: swvAnimationController_* in the listing; engine vtable 0x0100248C and 0x0100248C_SEC at +4 ---- */
class AnimationController : public Object3D {
public:
    AnimationController();   /* swvAnimationController_Construct, 0x010291BC */
    virtual ~AnimationController();   /* swvAnimationController_Destroy, 0x0102B38C */

    virtual void read(M3GRecord *stream);   /* swvM3G_ReadAnimationController, 0x0101F640 */
    virtual int32 getType() const;   /* swvAnimationController_GetType, 0x010261A8 */
    virtual Object3D *clone();   /* swvAnimationController_Clone, 0x010078F4 */

    float position(int32 worldTime) const;   /* swvAnimationController_Position, 0x01010094 */
    float getSpeed() const;   /* swvAnimationController_Speed, 0x01010818 */
    int32 isActive(int32 worldTime) const;   /* swvAnimationController_IsActive, 0x01013A80 */
    void setActiveInterval(int32 start, int32 end);   /* swvAnimationController_SetActiveIntervalValue, 0x0101FF90 */
    void setPosition(float sequenceTime, int32 worldTime);   /* swvAnimationController_SetPositionValue, 0x01022340 */
    void setSpeed(float speed, int32 worldTime);   /* swvAnimationController_SetSpeedValue, 0x01023244 */
    void setWeight(float weight);   /* swvAnimationController_SetWeightValue, 0x01023C88 */
    static AnimationController *create();   /* swvAnimationController_New, 0x0100EAC8 */

    int32 activeIntervalStart;         /* +0x1c the active interval's start and end (world times): active when they are equal, else for... */
    int32 activeIntervalEnd;           /* +0x20 the active interval's start and end (world times): active when they are equal, else for... */
    float referenceSequenceTime;       /* +0x24 the reference sequence time (a float) */
    int32 referenceWorldTime;          /* +0x28 the reference world time */
    float speed;                       /* +0x2c the speed (a float; swvAnimationController_Speed) */
    float weight;                      /* +0x30 the weight (a float) */
};

/* ---- LightArray: swvLightArray_* in the listing; engine vtable 0x010024C4 ---- */
class LightArray : public Array {
public:
    virtual ~LightArray();   /* swvLightArray_Destroy, 0x0102B3D0 */

    virtual void move(uint8 *sourceBytes, uint8 *destinationBytes, int32 count);   /* swvLightArray_Move, 0x01008B54 */
    virtual uint8 *allocate(int32 capacity);   /* swvLightArray_Allocate, 0x0100374C */
    virtual void free(uint8 *itemsBytes);   /* swvLightArray_Free, 0x01009D20 */

};

/* ---- CleanupFrameArray: swvCleanupFrameArray_* in the listing; engine vtable 0x010025D4 ---- */
class CleanupFrameArray : public Array {
public:
    virtual ~CleanupFrameArray();   /* swvCleanupFrameArray_Destroy, 0x0102BC78 */

    virtual void move(uint8 *sourceBytes, uint8 *destinationBytes, int32 count);   /* swvCleanupFrameArray_Move, 0x0100924C */
    virtual uint8 *allocate(int32 capacity);   /* swvCleanupFrameArray_Allocate, 0x01003910 */
    virtual void free(uint8 *itemsBytes);   /* swvCleanupFrameArray_Free, 0x01009DD8 */

};

/* ---- CleanupStack: swvCleanupStack_* in the listing; engine vtable 0x010024D8 ---- */
class CleanupStack : public RootObject {
public:
    CleanupStack();   /* swvCleanupStack_Construct, 0x0101303C */
    virtual ~CleanupStack();   /* swvCleanupStack_Destroy, 0x0102B428 */

    void unwind();   /* swvCleanupStack_Unwind, 0x01005028 */
    void pop(RootObject *object);   /* swvCleanupStack_Pop, 0x0101715C */
    void leave();   /* swvCleanupStack_Leave, 0x01017174 */
    void push(RootObject *object);   /* swvCleanupStack_Push, 0x0101807C */
    void enter();   /* swvCleanupStack_Enter, 0x01018094 */
    static CleanupStack *create();   /* swvCleanupStack_Create, 0x0101303C */

    CleanupFrameArray field_04;        /* +0x04 */
    int32 field_14;                    /* +0x14 */
    uint32 field_18;                   /* +0x18 */
};

/* ---- ReferenceArray: swvReferenceArray_* in the listing; engine vtable 0x01002504 ---- */
class ReferenceArray : public Array {
public:
    ReferenceArray();   /* swvReferenceArray_Construct, 0x01034F94 */
    virtual ~ReferenceArray();   /* swvReferenceArray_Destroy, 0x0102B5FC */

    virtual void move(uint8 *sourceBytes, uint8 *destinationBytes, int32 count);   /* swvReferenceArray_Move, 0x01008CEC */
    virtual uint8 *allocate(int32 capacity);   /* swvReferenceArray_Allocate, 0x010037E4 */
    virtual void free(uint8 *itemsBytes);   /* swvReferenceArray_Free, 0x01009D4C */

};

/* ---- CleanupObjectArray: swvCleanupObjectArray_* in the listing; engine vtable 0x01002540 ---- */
class CleanupObjectArray : public Array {
public:
    virtual ~CleanupObjectArray();   /* swvCleanupObjectArray_Destroy, 0x0102B72C */

    virtual void move(uint8 *sourceBytes, uint8 *destinationBytes, int32 count);   /* swvCleanupObjectArray_Move, 0x01008E9C */
    virtual uint8 *allocate(int32 capacity);   /* swvCleanupObjectArray_Allocate, 0x01003844 */
    virtual void free(uint8 *itemsBytes);   /* swvCleanupObjectArray_Free, 0x01009D78 */

};

/* ---- M3GRecord: swvM3GRecord_* in the listing; engine vtable 0x01002554 ---- */
class M3GRecord : public RootObject {
public:
    M3GRecord();   /* swvM3GRecord_Construct, 0x01029268 */
    virtual ~M3GRecord();   /* swvM3GRecord_Destroy, 0x0102B83C */

    int32 readBoolean();   /* swvM3G_ReadBoolean, 0x01019618 */
    uint8 readByte();   /* swvM3G_ReadByte, 0x01019640 */
    void readColor(uint8 *colour, int32 withAlpha);   /* swvM3G_ReadColor, 0x01019650 */
    uint32 readCount(int32 elementSize);   /* swvM3G_ReadCount, 0x01019698 */
    uint8 readByteInRange(uint32 above, uint32 below);   /* swvM3G_ReadByteInRange, 0x010196CC */
    void readUInt32ArrayAsHalfwords(Array *array, int32 count);   /* swvM3G_ReadUInt32ArrayAsHalfwords, 0x01019704 */
    int16 readInt16();   /* swvM3G_ReadInt16, 0x01019764 */
    int32 readInt32();   /* swvM3G_ReadInt32, 0x01019778 */
    int32 readMatrix(Matrix4 *matrix);   /* swvM3G_ReadMatrix, 0x0101977C */
    Object3D *readImageReference(int32 allowDepth);   /* swvM3G_ReadImageReference, 0x010197C4 */
    Node *readNodeReference(int32 allowWorld);   /* swvM3G_ReadNodeReference, 0x0101981C */
    Object3D *readObjectReference(int32 type);   /* swvM3G_ReadObjectReference, 0x01019888 */
    Object3D *readObjectIndex();   /* swvM3G_ReadObjectIndex, 0x010198C8 */
    void readPixel(int32 format, uint16 *colour, uint8 *alpha);   /* swvM3G_ReadPixel, 0x01019920 */
    void readFloat32Array(WordArray *array, int32 count);   /* swvM3G_ReadFloat32Array, 0x010199AC */
    float readFloat32();   /* swvM3G_ReadFloat32, 0x01019A0C */
    uint16 readUInt16();   /* swvM3G_ReadUInt16, 0x01019A98 */
    uint32 readUInt32();   /* swvM3G_ReadUInt32, 0x01019ABC */
    void readString(ByteArray *string);   /* swvM3G_ReadString, 0x01019AFC */
    void readVector3D(float *vector);   /* swvM3G_ReadVector3D, 0x01019BA4 */
    uint8 nextByte();   /* swvM3GRecord_ReadByte, 0x01019BD4 */
    void reset(int32 length);   /* swvM3GRecord_Reset, 0x0101D8C8 */
    void begin(int32 length, uint8 *objects, uint8 *referenced);   /* swvM3GRecord_Begin, 0x0101D8E8 */
    void append(const uint8 *bytes, uint32 count);   /* swvM3GRecord_Append, 0x01026D30 */

    ByteArray field_04;                /* +0x04 */
    uint32 field_14;                   /* +0x14 */
    uint32 field_18;                   /* +0x18 */
    uint8 *field_1c;                   /* +0x1c */
    uint8 *field_20;                   /* +0x20 */
};

/* ---- CleanupFrame: swvCleanupFrame_* in the listing; engine vtable 0x01002558 ---- */
class CleanupFrame : public RootObject {
public:
    CleanupFrame();   /* swvCleanupFrame_Construct, 0x01029208 */
    virtual ~CleanupFrame();   /* swvCleanupFrame_Destroy, 0x0102B4C4 */

    void destroyAll();   /* swvCleanupFrame_DestroyAll, 0x010050AC */
    void open();   /* swvCleanupFrame_Open, 0x010125BC */
    void pop(RootObject *object);   /* swvCleanupFrame_Pop, 0x010171B8 */
    void push(RootObject *object);   /* swvCleanupFrame_Push, 0x01018188 */
    void append(const uint32 *slot);   /* swvCleanupFrame_Append, 0x01038280 */

    CleanupObjectArray field_04;       /* +0x04 */
    uint32 field_14;                   /* +0x14 */
};

/* ---- M3GObjectTable: swvM3GObjectTable_* in the listing; engine vtable 0x01002598 ---- */
class M3GObjectTable : public Array {
public:
    virtual ~M3GObjectTable();   /* swvM3GObjectTable_Destroy, 0x0102BA3C */

    virtual void move(uint8 *sourceBytes, uint8 *destinationBytes, int32 count);   /* swvM3GObjectTable_Move, 0x0100904C */
    virtual uint8 *allocate(int32 capacity);   /* swvM3GObjectTable_Allocate, 0x010038B0 */
    virtual void free(uint8 *itemsBytes);   /* swvM3GObjectTable_Free, 0x01009DAC */

    void append(const uint32 *value);   /* swvM3GObjectTable_Append, 0x0100412C */

};

/* ---- AnimationTrackArray: swvAnimationTrackArray_* in the listing; engine vtable 0x010025AC ---- */
class AnimationTrackArray : public Array {
public:
    AnimationTrackArray();   /* swvAnimationTrackArray_Construct, 0x01002A58 */
    virtual ~AnimationTrackArray();   /* swvAnimationTrackArray_Destroy, 0x0102BBA0 */

    virtual void move(uint8 *sourceBytes, uint8 *destinationBytes, int32 count);   /* swvAnimationTrackArray_Move, 0x010090A4 */
    virtual uint8 *allocate(int32 capacity);   /* swvAnimationTrackArray_Allocate, 0x010038BC */
    virtual void free(uint8 *itemsBytes);   /* swvAnimationTrackArray_Free, 0x01009DB4 */

    void insert(int32 index, const uint32 *value);   /* swvAnimationTrackArray_Insert, 0x01013368 */

    IntArray groupCounts;              /* +0x10 */
};

/* ---- UserParameterArray: swvUserParameterArray_* in the listing; engine vtable 0x01002628 ---- */
class UserParameterArray : public Array {
public:
    UserParameterArray();   /* swvUserParameterArray_Construct, 0x01006518 */
    virtual ~UserParameterArray();   /* swvUserParameterArray_Destroy, 0x0102BE9C */

    virtual void move(uint8 *source, uint8 *destination, int32 count);   /* swvUserParameterArray_Move, 0x01009438 */
    virtual uint8 *allocate(int32 capacity);   /* swvUserParameterArray_Allocate, 0x010039AC */
    virtual void free(uint8 *items);   /* swvUserParameterArray_Free, 0x01009E20 */

};

/* ---- Fog: swvFog_* in the listing; engine vtable 0x01002678 and 0x01002678_SEC at +4 ---- */
class Fog : public Object3D {
public:
    Fog();   /* swvFog_Construct, 0x010292B8 */
    virtual ~Fog();   /* swvFog_Destroy, 0x0102C078 */

    virtual void read(M3GRecord *stream);   /* swvM3G_ReadFog, 0x0101F6C4 */
    virtual int32 getType() const;   /* swvFog_GetType, 0x010261B0 */
    virtual Object3D *clone();   /* swvFog_Clone, 0x01007984 */
    virtual void setAnimated(int32 property, int32 components, const float *valuesFloats);   /* swvFog_SetAnimatedValue, 0x010226FC */
    virtual int32 isAnimatable(int32 property) const;   /* swvFog_IsAnimatable, 0x01012410 */

    void setLinear(float nearDistance, float farDistance);   /* swvFog_SetLinearValue, 0x01021E58 */
    static Fog *create();   /* swvFog_New, 0x0100EAEC */

    uint32 colour;                     /* +0x1c the colour (0x00RRGGBB; JSR-184 1.1, Fog.setColor ignores the high 8 bits) */
    float density;                     /* +0x20 the density (a float, EXPONENTIAL) */
    float nearDistance;                /* +0x24 near and far (floats, LINEAR) */
    float farDistance;                 /* +0x28 near and far (floats, LINEAR) */
    int32 mode;                        /* +0x2c the mode: EXPONENTIAL 0x50, LINEAR 0x51; 0x4f GUESS no fog (the renderer and swvRaster_... */
};

/* ---- ExternalReference: swvExternalReference_* in the listing; engine vtable 0x0100272C and 0x01002734 at +4 ---- */
class ExternalReference : public RootObject, public RootInterface {
public:
    ExternalReference();   /* swvExternalReference_Construct, 0x010293E4 */
    virtual ~ExternalReference();   /* swvExternalReference_Destroy, 0x0102C254 */

    virtual void read(M3GRecord *stream);   /* swvM3G_ReadExternalReference, 0x0101F998 */
    virtual int32 getType() const;   /* swvExternalReference_GetType, 0x010261C0 */

    int32 copyURI(int32 size, VertexBuffer *buffer) const;   /* swvExternalReference_CopyURI, 0x0100FDB8 */
    static ExternalReference *create();   /* swvExternalReference_New, 0x0100EB34 */

    ByteArray field_0c;                /* +0x0c */
    uint32 field_1c;                   /* +0x1c */
    uint8 *field_20;                   /* +0x20 */
};

/* ---- Group: swvGroup_* in the listing; engine vtable 0x01002750 and 0x01002750_SEC at +4 ---- */
class Group : public Node {
public:
    Group();   /* swvGroup_Construct, 0x0102950C */
    virtual ~Group();   /* swvGroup_Destroy, 0x0102C2F4 */

    virtual void read(M3GRecord *stream);   /* swvM3G_ReadGroup, 0x0101F9A8 */
    virtual int32 getType() const;   /* swvGroup_GetType, 0x010261C8 */
    virtual Object3D *clone();   /* swvGroup_Clone, 0x01007A7C */
    virtual int32 animateReferences(int32 worldTime, int32 validity, int32 pass);   /* swvGroup_AnimateReferences, 0x01003B00 */
    virtual int32 reference(int32 index) const;   /* swvGroup_Reference, 0x01011EE4 */

    void addChild(Node *child);   /* swvGroup_AddChildValue, 0x01002D60 */
    int32 childCount() const;   /* swvGroup_ChildCount, 0x0100F594 */
    Node *nthChild(int32 *index) const;   /* swvGroup_NthChild, 0x0100F5B4 */
    Node *child(int32 index) const;   /* swvGroup_Child, 0x0100F5DC */
    int32 pickRay(int32 scope, const Vec3 *origin, const float *direction, RayIntersection *ri);   /* swvGroup_PickRayValue, 0x01016D8C */
    int32 pickCamera(int32 scope, float x, float y, Camera *camera, RayIntersection *ri);   /* swvGroup_PickCameraValue, 0x01016ECC */
    void removeChild(Node *child);   /* swvGroup_RemoveChildValue, 0x0101A104 */
    static Group *create();   /* swvGroup_New, 0x0100EB58 */

};

/* ---- Light: swvLight_* in the listing; engine vtable 0x01002790 and 0x01002790_SEC at +4 ---- */
class Light : public Node {
public:
    Light();   /* swvLight_Construct, 0x0100EB7C */
    virtual ~Light();   /* swvLight_Destroy, 0x0102C338 */

    virtual void read(M3GRecord *stream);   /* swvM3G_ReadLight, 0x0101F9F8 */
    virtual int32 getType() const;   /* swvLight_GetType, 0x010261D0 */
    virtual Object3D *clone();   /* swvLight_Clone, 0x01007AEC */
    virtual void setAnimated(int32 property, int32 components, const float *valuesFloats);   /* swvLight_SetAnimatedValue, 0x0102282C */
    virtual int32 isAnimatable(int32 property) const;   /* swvLight_IsAnimatable, 0x01012478 */
    virtual void setScope(int32 scope);   /* swvLight_SetScopeValue, 0x010230F8 */

    void specularTerm(int32 *vertex, const int32 *direction, int32 factor);   /* swvLight_SpecularTerm, 0x01013C58 */
    void setAttenuation(float constant, float linear, float quadratic);   /* swvLight_SetAttenuationValue, 0x0102023C */
    void setColor(uint32 color);   /* swvLight_SetColorValue, 0x01020998 */
    void setIntensity(float intensity);   /* swvLight_SetIntensityValue, 0x01021B6C */
    void setMode(int32 mode);   /* swvLight_SetModeValue, 0x01021EC8 */
    void setSpotAngle(float angle);   /* swvLight_SetSpotAngleValue, 0x0102327C */
    void setSpotExponent(float exponent);   /* swvLight_SetSpotExponentValue, 0x0102328C */
    static Light *create();   /* swvLight_New, 0x0100EB7C */

    float constantAttenuation;         /* +0x88 the attenuation: constant, linear, quadratic (floats) */
    float linearAttenuation;           /* +0x8c */
    float quadraticAttenuation;        /* +0x90 */
    uint32 colour;                     /* +0x94 the colour (0x00RRGGBB) */
    float intensity;                   /* +0x98 the intensity (a float) */
    float spotAngle;                   /* +0x9c the spot angle (degrees, 0 .. 90) and the spot exponent (0 .. 128), floats */
    float spotExponent;                /* +0xa0 the spot angle (degrees, 0 .. 90) and the spot exponent (0 .. 128), floats */
    int32 mode;                        /* +0xa4 the mode: AMBIENT 0x80, DIRECTIONAL 0x81, OMNI 0x82, SPOT 0x83 */
    int32 field_a8;                    /* +0xa8 set by every setter (swvLight_Set*Value, swvLight_SetColor, swvLight_SetScopeValue; GUE... */
};

/* ---- World: swvWorld_* in the listing; engine vtable 0x010027D0 and 0x010027D8 at +4 ---- */
class World : public Group {
public:
    World();   /* swvWorld_Construct, 0x01029540 */
    virtual ~World();   /* swvWorld_Destroy, 0x0102C37C */

    virtual void read(M3GRecord *stream);   /* swvM3G_ReadWorld, 0x0101FB28 */
    virtual int32 getType() const;   /* swvWorld_GetType, 0x010261D8 */
    virtual Object3D *clone();   /* swvWorld_Clone, 0x01007B94 */
    virtual int32 animateReferences(int32 worldTime, int32 validity, int32 pass);   /* swvWorld_AnimateReferences, 0x01003BE8 */
    virtual int32 reference(int32 index) const;   /* swvWorld_Reference, 0x01011F0C */
    virtual void setAnimated(int32 property, int32 components, const float *valuesFloats);   /* swvWorld_SetAnimatedValue, 0x01022900 */
    virtual int32 isAnimatable(int32 property) const;   /* swvWorld_IsAnimatable, 0x010124AC */

    LightArray *lights();   /* swvWorld_Lights, 0x01011A84 */
    void collectLights(Node *node);   /* swvWorld_CollectLights, 0x01019C10 */
    void setActiveCamera(Camera *camera);   /* swvWorld_SetActiveCameraValue, 0x01023FC4 */
    void setBackground(Background *background);   /* swvWorld_SetBackgroundValue, 0x010240FC */
    static World *create();   /* swvWorld_New, 0x0100EBF8 */

    Node *field_88;                    /* +0x88 */
    Background *field_8c;              /* +0x8c */
    LightArray field_90;               /* +0x90 */
};

/* ---- Camera: swvCamera_* in the listing; engine vtable 0x01002810 and 0x01002810_SEC at +4 ---- */
class Camera : public Node {
public:
    Camera();   /* swvCamera_Construct, 0x010295AC */
    virtual ~Camera();   /* swvCamera_Destroy, 0x0102C41C */

    virtual void read(M3GRecord *stream);   /* swvM3G_ReadCamera, 0x0101FBA8 */
    virtual int32 getType() const;   /* swvCamera_GetType, 0x010261E0 */
    virtual Object3D *clone();   /* swvCamera_Clone, 0x01007C50 */
    virtual void setAnimated(int32 property, int32 components, const float *valuesFloats);   /* swvCamera_SetAnimatedValue, 0x01022904 */
    virtual int32 isAnimatable(int32 property) const;   /* swvCamera_IsAnimatable, 0x010124B0 */

    Matrix4 *getProjectionMatrix();   /* swvCamera_ProjectionMatrix, 0x0100F910 */
    Matrix4 *updatedProjectionMatrix();   /* swvCamera_UpdatedProjectionMatrix, 0x0100F9E4 */
    int32 getProjectionTransform(Transform *transform);   /* swvCamera_GetProjectionTransformValue, 0x010102C8 */
    int32 getProjectionParams(int32 length, float *params) const;   /* swvCamera_GetProjectionParamsValue, 0x01010320 */
    void updateProjection();   /* swvCamera_UpdateProjection, 0x01019CC0 */
    void setGeneric(const Transform *transform);   /* swvCamera_SetGenericValue, 0x01020DA0 */
    void setParallel(float height, float aspectRatio, float nearDistance, float farDistance);   /* swvCamera_SetParallelValue, 0x010221DC */
    void setPerspective(float fovy, float aspectRatio, float nearDistance, float farDistance);   /* swvCamera_SetPerspectiveValue, 0x01022204 */
    static Camera *create();   /* swvCamera_New, 0x0100EC1C */

    int32 projectionType;              /* +0x88 the projection type: GENERIC 0x30, PARALLEL 0x31 (orthographic), PERSPECTIVE 0x32 */
    int32 matrixStale;                 /* +0x8c the matrix stale: set by setParallel / setPerspective, cleared by swvCamera_UpdateProje... */
    int32 field_90;                    /* +0x90 set by every projection setter (GUESS: a projection set; swvGraphics3D_BindCameraAndLig... */
    Matrix4 projectionMatrix;          /* +0x94 the projection matrix (16 floats) and its classification word (+0xd4) */
    float fovy;                        /* +0xd8 fovy (PERSPECTIVE, degrees) */
    float height;                      /* +0xdc the height (PARALLEL) */
    float aspectRatio;                 /* +0xe0 the aspect ratio */
    float near;                        /* +0xe4 near and far */
    float far;                         /* +0xe8 near and far */
};

/* ---- Sprite3D: swvSprite3D_* in the listing; engine vtable 0x01002850 and 0x01002850_SEC at +4 ---- */
class Sprite3D : public Node {
public:
    Sprite3D();   /* swvSprite3D_Construct, 0x0100EC40 */
    virtual ~Sprite3D();   /* swvSprite3D_Destroy, 0x0102C46C */

    virtual void read(M3GRecord *stream);   /* swvM3G_ReadSprite3D, 0x0101FCCC */
    virtual int32 getType() const;   /* swvSprite3D_GetType, 0x010261E8 */
    virtual Object3D *clone();   /* swvSprite3D_Clone, 0x01007D04 */
    virtual int32 reference(int32 index) const;   /* swvSprite3D_Reference, 0x01011F4C */
    virtual void setAnimated(int32 property, int32 components, const float *valuesFloats);   /* swvSprite3D_SetAnimatedValue, 0x010229F0 */
    virtual int32 isAnimatable(int32 property) const;   /* swvSprite3D_IsAnimatable, 0x010124DC */

    void cropTexCoords(int32 *s0, int32 *t0, int32 *s1, int32 *t1) const;   /* swvSprite3D_CropTexCoords, 0x01004A68 */
    Sprite3D *copyFrom(Sprite3D *source);   /* swvSprite3D_CopyFrom, 0x01006EFC */
    void pick(PickState *state);   /* swvSprite3D_Pick, 0x01016800 */
    void setCrop(int32 x, int32 y, int32 width, int32 height);   /* swvSprite3D_SetCropValue, 0x01020BCC */
    void setAppearance(Appearance *appearance);   /* swvSprite3D_SetAppearanceValue, 0x01023FF4 */
    void setImage(Image2D *image);   /* swvSprite3D_SetImageValue, 0x010241F4 */
    static Sprite3D *create();   /* swvSprite3D_New, 0x0100EC40 */

    int32 cropHeight;                  /* +0x88 the crop rectangle's height and width (int32s; magnitude at most 1024, swvSprite3D_SetC... */
    int32 cropWidth;                   /* +0x8c the crop rectangle's height and width (int32s; magnitude at most 1024, swvSprite3D_SetC... */
    int32 cropX;                       /* +0x90 the crop rectangle's x and y (int32s) */
    int32 cropY;                       /* +0x94 the crop rectangle's x and y (int32s) */
    Image2D *image;                    /* +0x98 the image (an Image2D; swvSprite3D_SetImageValue also resets the crop to it) */
    Appearance *appearance;            /* +0x9c the appearance (or NULL; swvSprite3D_SetAppearanceValue) */
    int32 scaled;                      /* +0xa0 scaled (a word, 0 or 1; isScaled) */
};

/* ---- AlignmentTracker: swvAlignmentTracker_* in the listing; engine vtable 0x01002890 ---- */
class AlignmentTracker : public RootObject {
public:
    AlignmentTracker();   /* swvAlignmentTracker_Construct, 0x0101FFBC */
    virtual ~AlignmentTracker();   /* swvAlignmentTracker_Destroy, 0x0102C5A8 */

    void addNode(Node *node);   /* swvAlignmentTracker_AddNode, 0x010031A0 */
    void setReference(Node *reference);   /* swvAlignmentTracker_SetReference, 0x01008744 */
    void clear();   /* swvAlignmentTracker_Clear, 0x01009E54 */
    void removeNode(Node *node);   /* swvAlignmentTracker_RemoveNode, 0x0101A154 */

    Node *reference;                   /* +0x04 */
    AlignmentNodeArray field_08;       /* +0x08 */
};

/* ---- ClipVertex: swvClipVertex_* in the listing ---- */
struct ClipVertex {
    ClipVertex();   /* swvClipVertex_Construct, 0x01027E90 */
    ~ClipVertex();   /* swvClipVertex_Destroy, 0x01029FBC */

    void interpolateClipVertex(const uint8 *from, const uint8 *to, int32 t);   /* swvRenderer_InterpolateClipVertex, 0x0102060C */

    int32 x;                           /* +0x00 x, y, z, w */
    int32 field_04;                    /* +0x04 */
    int32 field_08;                    /* +0x08 */
    int32 field_0c;                    /* +0x0c */
    uint8 pad_10[0x4];
    int32 red;                         /* +0x14 red, green, blue (16.16) */
    int32 field_18;                    /* +0x18 */
    int32 field_1c;                    /* +0x1c */
    uint8 alpha;                       /* +0x20 the alpha and fog bytes */
    uint8 fogBytes;                    /* +0x21 the alpha and fog bytes */
    uint8 textureCoordinateSets;       /* +0x22 the texture coordinate sets (a byte) */
    uint8 pad_23[0x21];
};

/* ---- SkinBoneEntry: swvSkinBoneEntry_* in the listing ---- */
struct SkinBoneEntry {
    SkinBoneEntry();   /* swvSkinBoneEntry_Construct, 0x010298B4 */
    ~SkinBoneEntry();   /* swvSkinBoneEntry_Destroy, 0x0102C590 */

    SkinBoneEntry *copy(const uint8 *source);   /* swvSkinBoneEntry_Copy, 0x01027B08 */

    Node *bone;                        /* +0x00 */
    Matrix4 field_04[2];               /* +0x04 */
    uint32 field_8c;                   /* +0x8c */
};

/* ---- VertexStageVector: swvVertexStageVector_* in the listing ---- */
struct VertexStageVector {
    VertexStageVector();   /* swvVertexStageVector_Construct, 0x01028A3C */
    ~VertexStageVector();   /* swvVertexStageVector_Destroy, 0x0102A840 */

    uint32 field_00;                   /* +0x00 */
    uint32 field_04;                   /* +0x04 */
    uint32 field_08;                   /* +0x08 */
};

/* ---- RendererLight: swvRendererLight_* in the listing ---- */
struct RendererLight {
    RendererLight();   /* swvRendererLight_Construct, 0x01029110 */
    ~RendererLight();   /* swvRendererLight_Destroy, 0x0102B380 */

    int32 set(const Light *light, const Matrix4 *modelView);   /* swvLightEntry_Set, 0x01012908 */
    void shade(int32 *colour, uint32 backSide);   /* swvLight_Shade, 0x010144F8 */
    void matchScale(const int32 *vertex);   /* swvLightEntry_MatchScale, 0x010181E4 */
    int32 prepare(const Material *material, uint32 mode, uint32 scope, int32 *ambient);   /* swvRendererLight_Prepare, 0x010234BC */
    static void omniTerm(RendererLight *light, int32 *vertex);   /* swvLight_OmniTerm, 0x01013E88 */
    static void directionalTerm(RendererLight *light, int32 *vertex);   /* swvLight_DirectionalTerm, 0x0101411C */
    static void spotTerm(RendererLight *light, int32 *vertex);   /* swvLight_SpotTerm, 0x0101420C */

    void (*shadeRoutine)(RendererLight *, int32 *); /* +0x00 */
    int32 field_04;                    /* +0x04 */
    int32 field_08;                    /* +0x08 */
    int32 field_0c;                    /* +0x0c */
    int32 enabled;                     /* +0x10 */
    int32 field_14;                    /* +0x14 */
    uint32 field_18;                   /* +0x18 */
    Vec3 field_1c;                     /* +0x1c */
    float field_28;                    /* +0x28 */
    float field_2c;                    /* +0x2c */
    float field_30;                    /* +0x30 */
    uint8 pad_34[0xc];
    int32 field_40;                    /* +0x40 */
    float field_44;                    /* +0x44 */
    uint8 pad_48[0xc];
    int32 field_54;                    /* +0x54 */
    int32 field_58;                    /* +0x58 */
    int32 field_5c;                    /* +0x5c */
    int32 field_60;                    /* +0x60 */
    int32 field_64;                    /* +0x64 */
    float field_68;                    /* +0x68 */
    float field_6c;                    /* +0x6c */
    float field_70;                    /* +0x70 */
    int32 field_74;                    /* +0x74 */
    int32 field_78;                    /* +0x78 */
    uint32 field_7c;                   /* +0x7c */
    int32 backSide;                    /* +0x80 */
    int32 field_84;                    /* +0x84 */
    int32 field_88;                    /* +0x88 */
    int32 field_8c;                    /* +0x8c */
};

/* ---- SkinBoneSet: swvSkinBoneSet_* in the listing; the listing's struct SwvSkinBoneSet ---- */
struct SkinBoneSet {
    SkinBoneSet();   /* swvSkinBoneSet_Construct, 0x010298E0 */
    ~SkinBoneSet();   /* swvSkinBoneSet_Destroy, 0x0102C59C */

    SkinBoneSet *copyBoneSet(const SkinBoneSet *source);   /* swvSkin_CopyBoneSet, 0x01027B40 */

    uint16 bones[2];                   /* +0x00 +0x00 indices into the bone table; 0xffff: none */
    Matrix4 transform;                 /* +0x04 +0x04 16 float bits and a flags word (swv_Matrix4SetIdentity) */
    float weightScale;                 /* +0x48 +0x48 float bits: 1 / the sum of the bones' weights */
};

/* ---- VertexStageEntry: swvVertexStageEntry_* in the listing ---- */
struct VertexStageEntry {
    VertexStageEntry();   /* swvVertexStageEntry_Construct, 0x01027CFC */

    int32 m[16];                       /* +0x00 */
    int32 sumShift;                    /* +0x40 */
    int32 wShift;                      /* +0x44 */
    int32 scaleExponent;               /* +0x48 */
    int32 affine;                      /* +0x4c */
};

/* ---- EngineMarker: swvEngineMarker_* in the listing ---- */
struct EngineMarker {
    EngineMarker();   /* swvEngineMarker_Construct, 0x01028A6C */

    uint8 pad_00[0x1];
};

/* ---- EmptyObject: swvEmptyObject_* in the listing ---- */
struct EmptyObject {
    uint8 pad_00[0x1];
};

/* ---- ProceduralImageEntry: swvProceduralImageEntry_* in the listing ---- */
struct ProceduralImageEntry {
    ~ProceduralImageEntry();   /* swvProceduralImageEntry_Destroy, 0x0102C2E8 */

    uint8 pad_00[0x4];
};

/* ---- Picker: swvPicker_* in the listing ---- */
struct Picker {
    static RayIntersection *newRecord();   /* swvPick_NewRecord, 0x01009A04 */
    static RayIntersection *record();   /* swvPick_Record, 0x0100F7E0 */
    static int32 segmentHitsBox(PickState *state, const float *minimum, const float *maximum);   /* swvPicker_SegmentHitsBox, 0x01015A40 */
    static void pickNode(PickState *state, Node *node);   /* swvPicker_PickNode, 0x010166A4 */
    static void popSegment(PickState *state);   /* swvPicker_PopSegment, 0x01017120 */
    static uint32 *pushSegment(PickState *state);   /* swvPicker_PushSegment, 0x01018018 */
    static void transformSegment(PickState *state, const Matrix4 *matrix);   /* swvPicker_TransformSegment, 0x010257A8 */

    uint8 pad_00[0x4];
};

/* ---- ErrorFrames: swvErrorFrames_* in the listing ---- */
struct ErrorFrames {
    int32 throw_(int32 error);   /* swvErrorFrames_Throw, 0x01013C1C */
    void pop();   /* swvErrorFrames_Pop, 0x01017190 */
    void push(ErrorFrame *frame);   /* swvErrorFrames_Push, 0x01018170 */
    static ErrorFrames *create();   /* swvErrorFrames_Create, 0x01012758 */

    ErrorFrame *frames[5];             /* +0x00 engine vtable 0x010024D8 (slot +0 swvCleanupStack_Destroy) */
    int32 count;                       /* +0x14 open (swvCleanupFrame_Open) */
};

/* ---- ErrorFrame: swvErrorFrame_* in the listing ---- */
struct ErrorFrame {
    void throw_(int32 error);   /* swvErrorFrame_Throw, 0x01013BCC */

    uint32 env[32];                    /* +0x00 */
    uint32 active;                     /* +0x80 */
    uint32 armed;                      /* +0x84 */
};

/* ---- Inflater: swvInflater_* in the listing; the listing's struct SwvInflater ---- */
struct Inflater {
    uint32 feed(uint32 length, Inflater **pInflater) const;   /* swvInflater_Feed, 0x010395B4 */
    static uint32 close(Inflater **pInflater);   /* swvInflater_Close, 0x01039670 */
    static uint32 open(uint32 tag, Loader *sink, Inflater **pInflater);   /* swvInflater_Open, 0x010396CC */

    uint32 tag;                        /* +0x00 +0x000 */
    void *sink;                        /* +0x04 +0x004 */
    z_stream *stream;                  /* +0x08 +0x008 */
    uint8 output[1024];                /* +0x0c +0x00c */
};

/* ---- EngineState: swvEngineState_* in the listing ---- */
struct EngineState {
    ~EngineState();   /* swvEngineState_Destroy, 0x01029994 */

    static void freeErrorFrames();   /* swvEngineState_FreeErrorFrames, 0x01009C20 */
    static void destroyCleanupStack();   /* swvEngineState_DestroyCleanupStack, 0x01009C48 */
    static void destroyFactoryTable();   /* swvEngineState_DestroyFactoryTable, 0x01009CB0 */
    static EngineMarker *initErrorHandling();   /* swvEngineState_InitErrorHandling, 0x010127A4 */
    static void destroyPickState();   /* swvEngineState_DestroyPickState, 0x010262B0 */
    static void freeErrorHandling();   /* swvEngineState_FreeErrorHandling, 0x010262E8 */
    static void destroyPickRecord();   /* swvEngineState_DestroyPickRecord, 0x01026310 */
    static void destroyAlignmentTrackers();   /* swvEngineState_DestroyAlignmentTrackers, 0x01026348 */

    FactoryTable *factoryTable;        /* +0x00 the type factory table (swvFactoryTable_Create; swvFactory_New reads it) */
    uint8 pad_04[0x4];
    EngineMarker *byteMarker;          /* +0x08 a 1-byte marker (swvEngineMarker_Construct; swvEngineState_InitErrorHandling) */
    ErrorFrames *errorFrameList;       /* +0x0c the error frame list and the cleanup stack (below) */
    CleanupStack *cleanupStack;        /* +0x10 the error frame list and the cleanup stack (below) */
    uint8 pad_14[0x4];
    int32 animationPass;               /* +0x18 */
    TransformComponents *sharedDefaultTransform; /* +0x1c the shared default transform components and identity matrix (swv_EngineStartup) */
    Matrix4 *identityMatrix;           /* +0x20 the shared default transform components and identity matrix (swv_EngineStartup) */
    int32 inflateError;                /* +0x24 the start-up's error code (the swv_setjmp result when it fails) */
    AlignmentTrackerList *alignmentReferenceTracker; /* +0x28 the alignment reference tracker list (swvAlignment_Trackers) */
    PickState *pickState;              /* +0x2c the pick state (swvPickState_Get) and the pick result record (swvPick_Record) */
    RayIntersection *pickRecord;       /* +0x30 the pick state (swvPickState_Get) and the pick result record (swvPick_Record) */
    float fpStatus;                    /* +0x34 the soft-float status word (swv_GetFpStatusPtr) and errno (swv_GetErrnoPtr) */
    int32 errnoValue;                  /* +0x38 the soft-float status word (swv_GetFpStatusPtr) and errno (swv_GetErrnoPtr) */
};

/* ---- AnimationTrackList: swvAnimationTrackList_* in the listing ---- */
class AnimationTrackList : public AnimationTrackArray {
public:
    ~AnimationTrackList();   /* swvAnimationTrackList_Destroy, 0x0102C4D0 */

    void insertAnimationTrack(AnimationTrack *track);   /* swvObject3D_InsertAnimationTrack, 0x01002B00 */

};

/* ---- TransformComponents: swvTransformComponents_* in the listing ---- */
struct TransformComponents {
    Vec3 translation;                  /* +0x00 T (JSR-184 1.1, Transformable) */
    Vec3 scale;                        /* +0x0c S */
    float orientation[4];              /* +0x18 R, a quaternion x, y, z, w */
    Matrix4 *generic;                  /* +0x28 M, or NULL while not set (allocated apart) */
    Matrix4 composite;                 /* +0x2c T R S M, made again by swvTransformable_UpdateComposite */
};

/* ---- NodeAlignment: swvNodeAlignment_* in the listing ---- */
struct NodeAlignment {
    int32 zTarget;                     /* +0x00 the z target (swvNode_AlignmentTargetZ; NONE without a block) */
    int32 yTarget;                     /* +0x04 the y target (swvNode_AlignmentTargetY) */
    Node *zReference;                  /* +0x08 the z reference (NULL: the reference given to Node.align; -1: destroyed) */
    Node *yReference;                  /* +0x0c the y reference (as for z) */
};

/* ---- Loader: swvM3GReader_* in the listing; engine vtable 0x01002410 and 0x01002438 at +4 ---- */
class Loader : public M3GParser {
public:
    Loader();   /* swvM3GReader_Construct, 0x01029010 */
    virtual ~Loader();   /* swvM3GReader_Destroy, 0x0102B204 */

    virtual int32 begin(int32 allowSwerve);   /* swvM3GReader_Begin, 0x010152D8 */
    virtual int32 feed(int32 array, const uint8 *data, int32 offset, int32 length);   /* swvM3GReader_Feed, 0x01015348 */
    virtual int32 end();   /* swvM3GReader_End, 0x01015220 */
    virtual void fail(int32 error);   /* swvM3GReader_Fail, 0x010159CC */
    virtual int32 state() const;   /* swvM3GReader_State, 0x01010820 */
    virtual int32 readRecords(const uint8 *data, uint32 length);   /* swvM3GReader_ReadRecords, 0x010157E8 */
    virtual int32 initObjectTable();   /* swvM3GReader_InitObjectTable, 0x0100486C */
    virtual int32 collectRoots();   /* swvM3GReader_CollectRoots, 0x01003408 */
    virtual int32 hasExternalReferences() const;   /* swvM3GReader_HasExternalReferences, 0x0102DA68 */
    virtual int32 getType() const;   /* swvLoader_GetType, 0x01026198 */

    int32 lastExternalReferenceURI(int32 size, VertexBuffer *buffer) const;   /* swvM3GReader_LastExternalReferenceURI, 0x010119A8 */
    int32 readHeaderObject();   /* swvM3GReader_ReadHeaderObject, 0x01017B00 */
    int32 readObject();   /* swvM3GReader_ReadObject, 0x01017BC4 */
    int32 readExternalReferenceObject();   /* swvM3GReader_ReadExternalReferenceObject, 0x01017CCC */
    void setExternalReference(Object3D *object);   /* swvM3GReader_SetExternalReference, 0x0101D8F4 */
    uint32 updateChecksum(const uint8 *data, uint32 length);   /* swvM3GReader_UpdateChecksum, 0x010265FC */
    static Loader *create();   /* swvM3GReader_New, 0x01009B80 */
    static int32 decodePng(int32 length, const uint8 *data, void **ppImage);   /* swvLoader_DecodePng, 0x0103A77C */

    int32 recordReaderState;           /* +0x70 the record reader's state, ObjectType byte and Length (section 7) */
    uint32 field_74;                   /* +0x74 */
    int32 field_78;                    /* +0x78 */
    M3GRecord recordStream;            /* +0x7c the record stream (0x24 bytes), below */
    M3GObjectTable objectTable;        /* +0xa0 the object table (an engine word array, vtable 0x01002598, slot +0 swvM3GObjectTable_De... */
    ReferencedFlagArray referencedFlagsBeside; /* +0xb0 the referenced flags beside it (an engine word array: 1 for the Header, 0 for an object... */
    IntArray rootLevelObjectsIndices[2]; /* +0xc0 the root-level objects' indices (an engine word array, swvM3GReader_CollectRoots) */
    M3GHeader *nativeHeaderObject;     /* +0xe0 the native Header object (swvM3GReader_ReadHeaderObject), below */
    int32 field_e4;                    /* +0xe4 */
};

/* ---- ExtObject: swvExtObject_* in the listing; the listing's struct SwvExtObject ---- */
struct ExtObject {
    static uint32 addRef(ExtObject *object);   /* swvExt_AddRef, 0x010041EC */
    static uint32 release(ExtObject *object);   /* swvExt_Release, 0x01004200 */
    static int32 read(ExtObject *entry, void *buffer, uint32 count);   /* swvArchiveEntry_Read, 0x01004250 */
    static void enumInit(ExtObject *archive);   /* swvArchive_EnumInit, 0x010042BC */
    static int32 enumNext(ExtObject *archive, uint32 *size, char **name);   /* swvArchive_EnumNext, 0x010042D0 */
    static int32 open(ExtObject *archive, const char *path);   /* swvArchive_Open, 0x01004380 */
    static int32 openEntry(ExtObject *archive, const char *name, uint32 *size, ExtObject **ppEntry);   /* swvArchive_OpenEntry, 0x01004638 */

    const void *pvt;                   /* +0x00 +0x00 Ext100Vtbl / Ext101Vtbl (arrays of function addresses) */
    uint32 m_nRefs;                    /* +0x04 +0x04 1 after the constructor */
    IFile *pFile;                      /* +0x08 +0x08 the archive file (an entry shares it); released by swvExt_Release */
    void *pBuffer;                     /* +0x0c +0x0c archive: its directory; freed by swvExt_Release */
    uint32 field_10;                   /* +0x10 +0x10 archive: the data's start; entry: the region's start */
    uint32 field_14;                   /* +0x14 +0x14 archive: the listing's index; entry: the region's size */
    uint32 field_18;                   /* +0x18 +0x18 entry only (the archive ends at +0x18): the read position */
};

/* ---- the free routines of the engine (swv_* in the listing) ---- */
RootInterface *assignReference(RootInterface *old, RootInterface *object);   /* swv_AssignReference, 0x01004848 */
void colourClamp(int32 *colour);   /* swv_ColourClamp, 0x01004FB8 */
void tryArm(ErrorFrame *frame);   /* swv_TryArm, 0x0100500C */
Object3D *factoryNew(int32 type);   /* swvFactory_New, 0x01009860 */
void spanFillFlatDithered(Raster *raster);   /* swv_SpanFillFlatDithered, 0x0100A820 */
void spanFillGeneric(Raster *raster);   /* swv_SpanFillGeneric, 0x0100A8B4 */
void spanFillTexturedModulated(Raster *raster);   /* swv_SpanFillTexturedModulated, 0x0100AC0C */
void spanFillGouraud(Raster *raster);   /* swv_SpanFillGouraud, 0x0100B18C */
void spanFillTexturedGeneric(Raster *raster);   /* swv_SpanFillTexturedGeneric, 0x0100BB68 */
void spanFillGouraudAlpha(Raster *raster);   /* swv_SpanFillGouraudAlpha, 0x0100C7A0 */
void spanFillTexturedBlended(Raster *raster);   /* swv_SpanFillTexturedBlended, 0x0100C92C */
void spanFillTextured(Raster *raster);   /* swv_SpanFillTextured, 0x0100DFEC */
void quaternionExp(float *quaternion);   /* swvQuaternion_Exp, 0x0100E4E8 */
void colourScale(int32 *colour, int32 factor);   /* swv_ColourScale, 0x0100EFE4 */
void quaternionToAngleAxis(const float *quaternion, float *axis, float *angle);   /* swv_QuaternionToAngleAxis, 0x0100F1FC */
ErrorFrames *errorFramesIfAny();   /* swv_ErrorFramesIfAny, 0x0100F768 */
uint8 *engineMarkerIfAny();   /* swv_EngineMarkerIfAny, 0x0100F780 */
CleanupStack *cleanupStackIfAny();   /* swv_CleanupStackIfAny, 0x0100F798 */
ErrorFrames *errorFrames();   /* swv_ErrorFrames, 0x0100F7D0 */
CleanupStack *cleanupStack();   /* swv_CleanupStack, 0x0100F8E8 */
float matrix4ScaleBound(const Matrix4 *matrix);   /* swv_Matrix4ScaleBound, 0x0100FAC0 */
uint32 colourToRGB565(const int32 *colour);   /* swv_ColourToRGB565, 0x01010008 */
void matrix4SetIdentity(Matrix4 *matrix);   /* swv_Matrix4SetIdentity, 0x01012568 */
int32 rectIntersect(SwvRect *rect, const SwvRect *clip);   /* swv_RectIntersect, 0x01013440 */
int32 matrix4InverseTranspose(Matrix4 *matrix);   /* swv_Matrix4InverseTranspose, 0x010134EC */
int32 matrix4Invert(Matrix4 *matrix);   /* swv_Matrix4Invert, 0x0101376C */
int32 isPowerOfTwo(int32 value);   /* swv_IsPowerOfTwo, 0x01013AF8 */
int32 checkNotNull(int32 pointer);   /* swv_CheckNotNull, 0x01013BB4 */
void quaternionLog(float *quaternion);   /* swv_QuaternionLog, 0x010145C8 */
float vec3Length(const Vec3 *vector);   /* swv_Vec3Length, 0x010146C8 */
void matrix4TransformVector4(const Matrix4 *matrix, float x, float y, float z, float w, Matrix4 *result);   /* swv_Matrix4TransformVector4, 0x0101471C */
void quaternionToMatrix(const float *quaternion, Matrix4 *matrix);   /* swv_QuaternionToMatrix, 0x010148C8 */
void matrix4MultiplyAffine(Matrix4 *result, const Matrix4 *left, const Matrix4 *right, int32 withoutTranslation);   /* swv_Matrix4MultiplyAffine, 0x01014B3C */
void matrix4MultiplyByAffine(Matrix4 *result, const Matrix4 *left, const Matrix4 *right);   /* swv_Matrix4MultiplyByAffine, 0x01014D10 */
void matrix4MultiplyFull(Matrix4 *result, const Matrix4 *left, const Matrix4 *right);   /* swv_Matrix4MultiplyFull, 0x01014F98 */
void quaternionNormalize(float *quaternion);   /* swv_QuaternionNormalize, 0x01015128 */
void pngReadFromMemory(uint8 *png_ptr, uint8 *data, uint32 length);   /* swvPng_ReadFromMemory, 0x010159E4 */
void cleanupPop(RootObject *object);   /* swv_CleanupPop, 0x010171A0 */
void quaternionPreMultiply(float *quaternion, const float *other);   /* swv_QuaternionPreMultiply, 0x010172FC */
void matrix4PreMultiply(Matrix4 *matrix, const Matrix4 *other);   /* swv_Matrix4PreMultiply, 0x0101749C */
int32 vec3ScaleDown(Vec3 *vector);   /* swv_Vec3ScaleDown, 0x01017894 */
void vec3Rescale(Vec3 *vector);   /* swv_Vec3Rescale, 0x0101956C */
int32 matrix4Classify(Matrix4 *matrix);   /* swv_Matrix4Classify, 0x0101D674 */
void matrix4ScaleUniform(Matrix4 *matrix, float scale);   /* swv_Matrix4ScaleUniform, 0x0101DA48 */
void matrix4Scale(Matrix4 *matrix, float sx, float sy, float sz);   /* swv_Matrix4Scale, 0x0101DA90 */
void colourFromRGB(int32 *colour, uint32 argb);   /* swv_ColourFromRGB, 0x010221A0 */
void colourFromBytes(int32 *colour, uint32 red, uint32 green, uint32 blue);   /* swv_ColourFromBytes, 0x01022A6C */
void colourFromFloats(uint8 *colour, float red, float green, float blue);   /* swv_ColourFromFloats, 0x01022ACC */
int32 fixedMatrixFromFloat(uint32 *fixed, const Matrix4 *matrix, int32 bits, int32 testVisible, int32 stopIfHidden);   /* swvFixedMatrix_FromFloat, 0x01022C5C */
void quaternionSlerp(float *result, const float *from, const float *to, float t, int32 shortest);   /* swv_QuaternionSlerp, 0x01024338 */
void quaternionLogDifference(float *result, const float *from, const float *to);   /* swv_QuaternionLogDifference, 0x010246A0 */
void quaternionSquad(float *result, const float *q0, const float *a, const float *b, const float *q1, float t);   /* swv_QuaternionSquad, 0x010246F4 */
void fixedMatrixTransformByte2(const int32 *matrix, const int8 *vertex, int32 *out, int32 *w);   /* swvFixedMatrix_TransformByte2, 0x01024D84 */
void fixedMatrixTransformShort2(const int32 *matrix, const int16 *vertex, int32 *out, int32 *w);   /* swvFixedMatrix_TransformShort2, 0x01024E18 */
void matrix4TransformPointW(Vec3 *result, const Matrix4 *matrix, const Vec3 *point, float *w);   /* swv_Matrix4TransformPointW, 0x01024EAC */
void fixedMatrixTransformBytes3(const int32 *matrix, const int8 *vertex, int32 *out, int32 *w, int32 count);   /* swvFixedMatrix_TransformBytes3, 0x0102501C */
void fixedMatrixTransformShorts3(const int32 *matrix, const int16 *vertex, int32 *out, int32 *w, int32 count);   /* swvFixedMatrix_TransformShorts3, 0x01025104 */
void fixedMatrixTransformByte3(const int32 *matrix, const int8 *vertex, int32 *out);   /* swvFixedMatrix_TransformByte3, 0x010251EC */
void fixedMatrixTransformShort3(const int32 *matrix, const int16 *vertex, int32 *out);   /* swvFixedMatrix_TransformShort3, 0x01025270 */
void matrix4TransformProject(Vec3 *result, const Matrix4 *matrix, const Vec3 *point, float w);   /* swv_Matrix4TransformProject, 0x010252F4 */
void matrix4TranslateVector(Matrix4 *matrix, const Vec3 *vector);   /* swv_Matrix4TranslateVector, 0x01025D30 */
void matrix4Translate(Matrix4 *matrix, float tx, float ty, float tz);   /* swv_Matrix4Translate, 0x01025D38 */
void matrix4Transpose(Matrix4 *matrix);   /* swv_Matrix4Transpose, 0x01025E3C */
ErrorFrame *tryPush(ErrorFrame *frame);   /* swv_TryPush, 0x01025E98 */
int32 rayTriangleIntersect(const Vec3 *direction, const Vec3 *corner0, const Vec3 *corner1, const Vec3 *corner2, uint32 mode, float *distance, float *weight0, float *weight1);   /* swv_RayTriangleIntersect, 0x01025EC8 */
void tryPop();   /* swv_TryPop, 0x01026298 */
void vec3NormalizeFloat(Vec3 *vector);   /* swv_Vec3NormalizeFloat, 0x010263E8 */
void vec3Normalize(Vec3 *vector);   /* swv_Vec3Normalize, 0x01026468 */
Vec3 *vec3SubtractFrom(Vec3 *vector, const Vec3 *other);   /* swv_Vec3SubtractFrom, 0x0102727C */
void colourSubtract(int32 *colour, const int32 *subtract);   /* swv_ColourSubtract, 0x010272C0 */
float *quaternionMultiply(float *quaternion, const float *other);   /* swv_QuaternionMultiply, 0x010272F4 */
float *vec4ScaleFloat(float *vector, float factor);   /* swv_Vec4ScaleFloat, 0x0102748C */
Vec3 *vec3Scale(Vec3 *vector, int32 factor);   /* swv_Vec3Scale, 0x010274DC */
void colourModulate(int32 *colour, const int32 *by);   /* swv_ColourModulate, 0x01027538 */
int32 *colourScaleFloat(int32 *colour, float factor);   /* swv_ColourScaleFloat, 0x01027578 */
Matrix4 *matrix4PostMultiply(Matrix4 *matrix, const Matrix4 *other);   /* swv_Matrix4PostMultiply, 0x010275FC */
void colourAdd(int32 *colour, const int32 *add);   /* swv_ColourAdd, 0x0102793C */
Matrix4 *matrix4Add(Matrix4 *matrix, const Matrix4 *other);   /* swv_Matrix4Add, 0x01027970 */
void vec3Copy(Vec3 *destination, const Vec3 *source);   /* swv_Vec3Copy, 0x010279D0 */
void vec4Copy(float *destination, const float *source);   /* swv_Vec4Copy, 0x01027A30 */
Matrix4 *matrix4Assign(Matrix4 *destination, const Matrix4 *source);   /* swv_Matrix4Assign, 0x01027ACC */
Vec3 *vec3PairCopy(Vec3 *destination, const Vec3 *source);   /* swv_Vec3PairCopy, 0x01027AE4 */
float *quaternionFromMatrix(float *quaternion, const Matrix4 *matrix);   /* swv_QuaternionFromMatrix, 0x01028030 */
float *quaternionSetAngleAxis(float *quaternion, float angle, const float *axis);   /* swvQuaternion_SetAngleAxis, 0x01028344 */
int32 *fixedVectorFromFloat(int32 *vector, const float *source);   /* swvFixedVector_FromFloat, 0x010289B0 */
int32 *colourFromFloat(int32 *colour, float red, float green, float blue);   /* swvColour_FromFloat, 0x01029450 */
Vec3 *vec3ConstructZero(Vec3 *vector);   /* swv_Vec3ConstructZero, 0x010294DC */
Matrix4 *matrix4ConstructIdentity(Matrix4 *matrix);   /* swv_Matrix4ConstructIdentity, 0x01029620 */
Matrix4 *matrix4ConstructTranslation(Matrix4 *matrix, const Vec3 *translation);   /* swv_Matrix4ConstructTranslation, 0x01029650 */
void *matrix4Copy(Matrix4 *destination, const Matrix4 *source);   /* swv_Matrix4Copy, 0x010296E8 */
Matrix4 *matrix4ConstructScale(Matrix4 *matrix, float sx, float sy, float sz);   /* swv_Matrix4ConstructScale, 0x01029724 */
Matrix4 *matrix4ConstructElements(Matrix4 *matrix, float e0, float e1, float e2, float e3, float e4, float e5, float e6, float e7, float e8, float e9, float e10, float e11, float e12, float e13, float e14, float e15);   /* swv_Matrix4ConstructElements, 0x010297D4 */
int32 vec4Equal(const float *vector, const float *other);   /* swv_Vec4Equal, 0x0102C620 */
int32 matrix4Equal(const uint32 *matrix, const uint32 *other);   /* swv_Matrix4Equal, 0x0102C670 */
void vec3Cross(Vec3 *destination, const Vec3 *left, const Vec3 *right);   /* swv_Vec3Cross, 0x0102C6B4 */
void vec3Subtract(Vec3 *destination, const Vec3 *left, const Vec3 *right);   /* swv_Vec3Subtract, 0x0102C760 */
void vec3Negate(Vec3 *destination, const Vec3 *source);   /* swv_Vec3Negate, 0x0102C7A8 */
float vec3Dot(const Vec3 *left, const Vec3 *right);   /* swv_Vec3Dot, 0x0102C7D4 */
void vec3ScaleFloat(Vec3 *destination, const Vec3 *source, float factor);   /* swv_Vec3ScaleFloat, 0x0102C820 */
int64 vec3DotFixed(const Vec3 *left, const Vec3 *right);   /* swv_Vec3DotFixed, 0x0102C868 */
void matrix4TransformPoint(Vec3 *result, const Matrix4 *matrix, const Vec3 *point);   /* swv_Matrix4TransformPoint, 0x0102C8BC */
int32 vec3Differs(const Vec3 *a, const Vec3 *b);   /* swv_Vec3Differs, 0x0102CB6C */
void vec3Add(Vec3 *destination, const Vec3 *left, const Vec3 *right);   /* swv_Vec3Add, 0x0102CC18 */
int32 growCapacity(int32 needed, int32 capacity);   /* swv_GrowCapacity, 0x0102DF78 */
int32 sinkWrite(Loader *sink, uint32 count, const VertexBuffer *buffer);   /* swvSink_Write, 0x0102E968 */
EngineState *engineState();   /* swv_EngineState, 0x0102ECEC */
float checkFloat(float value);   /* swv_CheckFloat, 0x0102ED04 */
int32 safeDivide(int32 dividend, int32 divisor);   /* swv_SafeDivide, 0x0102ED3C */
int64 safeDivide64(uint32 aLow, int32 aHigh, uint32 bLow, int32 bHigh);   /* swv_SafeDivide64, 0x0102ED54 */
int32 fixedAtan2(int32 y, int32 x);   /* swv_FixedAtan2, 0x0102EDC0 */
int32 fixedAtan(int32 x);   /* swv_FixedAtan, 0x0102EE88 */
int32 fixedReciprocal(int32 value);   /* swv_FixedReciprocal, 0x0102F080 */
int64 fixedInvSqrt(uint32 value);   /* swv_FixedInvSqrt, 0x0102F088 */
int64 fixedSqrt(int32 value);   /* swv_FixedSqrt, 0x0102F240 */
float invSqrt(float x);   /* swv_InvSqrt, 0x0102F3E4 */
int32 reciprocalShifted(int32 value, int32 shift);   /* swv_ReciprocalShifted, 0x0102F468 */
int32 throwError(int32 error);   /* swv_Throw, 0x0102F7E0 */
uint32 readLE32(const uint8 *bytes);   /* swv_ReadLE32, 0x01038624 */
int32 roundToInt32Clamped(float value, int32 minimum, int32 maximum);   /* swv_RoundToInt32Clamped, 0x01038644 */
int32 countLeadingZeros(int32 value);   /* swv_CountLeadingZeros, 0x0103906C */
int32 fixedPower(int32 x, int32 n);   /* swv_FixedPower, 0x010390AC */
int32 abs(int32 value);   /* swv_Abs, 0x01039270 */
uint32 errorToResult(int32 error);   /* swv_ErrorToResult, 0x0103976C */
int32 isRelativePath(const char *path);   /* swv_IsRelativePath, 0x0103AFB4 */
uint32 joinPath(const char *base, const char *path, char *out);   /* swv_JoinPath, 0x0103B154 */

/* ---- the fdlibm routines of the module (the C library's sin, cos, tan, sqrt, ...), see math.cpp ---- */
namespace Math {
    using namespace ::Math;   /* the run-time's fromWords / highWord / lowWord / fabsf (rt.hpp) */
    double cos(double x);   /* math_cos, 0x01000550 */
    double sin(double x);   /* math_sin, 0x01000728 */
    double sqrt(double x);   /* math_sqrt, 0x01000810 */
    double tan(double x);   /* math_tan, 0x01000880 */
    double kernelCos(double x, double y);   /* math_kernel_cos, 0x01000D48 */
    double frexp(double x, int32 *exponent);   /* math_frexp, 0x01000F1C */
    int32 remPio2(double x, double *y);   /* math_rem_pio2, 0x01000F94 */
    double kernelSin(double x, double y, int32 tail);   /* math_kernel_sin, 0x01001474 */
    double kernelTan(double x, double y, int32 iy);   /* math_kernel_tan, 0x010015EC */
    double polynomial(const double *table, int32 count, double x);   /* math_polynomial, 0x01001A58 */
    float expf(float x);   /* swv_expf, 0x0102F264 */
}

/* ---- the BREW-facing wrappers: the ISwerveObject / IGraphics3D / ISwerve slots (the listing's swvX_Y(po, ...)) ---- */
namespace api {
    void AnimationController_GetActiveIntervalEnd(ISwerveObject *po, int32 *pEnd);   /* swvAnimationController_GetActiveIntervalEnd, 0x0102CE5C */
    void AnimationController_GetActiveIntervalStart(ISwerveObject *po, int32 *pStart);   /* swvAnimationController_GetActiveIntervalStart, 0x0102CE74 */
    void AnimationController_GetPosition(ISwerveObject *po, int32 worldTime, uint32 *pSequenceTime);   /* swvAnimationController_GetPosition, 0x0102CE8C */
    void AnimationController_GetSpeed(ISwerveObject *po, uint32 *pSpeed);   /* swvAnimationController_GetSpeed, 0x0102CEAC */
    void AnimationController_GetWeight(ISwerveObject *po, uint32 *pWeight);   /* swvAnimationController_GetWeight, 0x0102CECC */
    int32 AnimationController_SetActiveInterval(ISwerveObject *po, int32 start, int32 end);   /* swvAnimationController_SetActiveInterval, 0x0102CF84 */
    int32 AnimationController_SetPosition(ISwerveObject *po, float sequenceTime, int32 worldTime);   /* swvAnimationController_SetPosition, 0x0102CFEC */
    int32 AnimationController_SetSpeed(ISwerveObject *po, float speed, int32 worldTime);   /* swvAnimationController_SetSpeed, 0x0102D060 */
    int32 AnimationController_SetWeight(ISwerveObject *po, float weight);   /* swvAnimationController_SetWeight, 0x0102D0D4 */
    int32 AnimationTrack_GetController(ISwerveObject *po, ISwerveObject **ppController);   /* swvAnimationTrack_GetController, 0x0102D1C0 */
    int32 AnimationTrack_GetKeyframeSequence(ISwerveObject *po, ISwerveObject **ppKeyframeSequence);   /* swvAnimationTrack_GetKeyframeSequence, 0x0102D22C */
    void AnimationTrack_GetTargetProperty(ISwerveObject *po, int32 *pProperty);   /* swvAnimationTrack_GetTargetProperty, 0x0102D298 */
    int32 AnimationTrack_Init(ISwerveObject *po, ISwerveObject *pSequence, int32 property);   /* swvAnimationTrack_Init, 0x0102D310 */
    void AnimationTrack_SetController(ISwerveObject *po, ISwerveObject *pController);   /* swvAnimationTrack_SetController, 0x0102D3AC */
    int32 Appearance_GetCompositingMode(ISwerveObject *po, ISwerveObject **ppCompositingMode);   /* swvAppearance_GetCompositingMode, 0x0102D42C */
    int32 Appearance_GetFog(ISwerveObject *po, ISwerveObject **ppFog);   /* swvAppearance_GetFog, 0x0102D498 */
    void Appearance_GetLayer(ISwerveObject *po, int32 *pLayer);   /* swvAppearance_GetLayer, 0x0102D504 */
    int32 Appearance_GetMaterial(ISwerveObject *po, ISwerveObject **ppMaterial);   /* swvAppearance_GetMaterial, 0x0102D51C */
    int32 Appearance_GetPolygonMode(ISwerveObject *po, ISwerveObject **ppPolygonMode);   /* swvAppearance_GetPolygonMode, 0x0102D588 */
    int32 Appearance_GetTexture(ISwerveObject *po, uint32 index, ISwerveObject **ppTexture);   /* swvAppearance_GetTexture, 0x0102D5F4 */
    void Appearance_SetCompositingMode(ISwerveObject *po, ISwerveObject *pCompositingMode);   /* swvAppearance_SetCompositingMode, 0x0102D748 */
    void Appearance_SetFog(ISwerveObject *po, ISwerveObject *pFog);   /* swvAppearance_SetFog, 0x0102D768 */
    int32 Appearance_SetLayer(ISwerveObject *po, int32 layer);   /* swvAppearance_SetLayer, 0x0102D788 */
    void Appearance_SetMaterial(ISwerveObject *po, ISwerveObject *pMaterial);   /* swvAppearance_SetMaterial, 0x0102D7F8 */
    void Appearance_SetPolygonMode(ISwerveObject *po, ISwerveObject *pPolygonMode);   /* swvAppearance_SetPolygonMode, 0x0102D818 */
    int32 Appearance_SetTexture(ISwerveObject *po, uint32 index, ISwerveObject *pTexture);   /* swvAppearance_SetTexture, 0x0102D838 */
    void Background_GetColor(ISwerveObject *po, uint32 *pColor);   /* swvBackground_GetColor, 0x0102DADC */
    void Background_GetCropHeight(ISwerveObject *po, int32 *pCropHeight);   /* swvBackground_GetCropHeight, 0x0102DAF4 */
    void Background_GetCropWidth(ISwerveObject *po, int32 *pCropWidth);   /* swvBackground_GetCropWidth, 0x0102DB20 */
    void Background_GetCropX(ISwerveObject *po, int32 *pCropX);   /* swvBackground_GetCropX, 0x0102DB4C */
    void Background_GetCropY(ISwerveObject *po, int32 *pCropY);   /* swvBackground_GetCropY, 0x0102DB78 */
    int32 Background_GetImage(ISwerveObject *po, ISwerveObject **ppImage);   /* swvBackground_GetImage, 0x0102DBA4 */
    void Background_GetImageModeX(ISwerveObject *po, int32 *pMode);   /* swvBackground_GetImageModeX, 0x0102DC10 */
    void Background_GetImageModeY(ISwerveObject *po, int32 *pMode);   /* swvBackground_GetImageModeY, 0x0102DC28 */
    void Background_IsColorClearEnabled(ISwerveObject *po, uint8 *pEnabled);   /* swvBackground_IsColorClearEnabled, 0x0102DD50 */
    void Background_IsDepthClearEnabled(ISwerveObject *po, uint8 *pEnabled);   /* swvBackground_IsDepthClearEnabled, 0x0102DD68 */
    void Background_SetColor(ISwerveObject *po, uint32 argb);   /* swvBackground_SetColor, 0x0102DD80 */
    void Background_SetColorClearEnable(ISwerveObject *po, int32 enable);   /* swvBackground_SetColorClearEnable, 0x0102DD94 */
    int32 Background_SetCrop(ISwerveObject *po, int32 cropX, int32 cropY, int32 width, int32 height);   /* swvBackground_SetCrop, 0x0102DDB0 */
    void Background_SetDepthClearEnable(ISwerveObject *po, int32 enable);   /* swvBackground_SetDepthClearEnable, 0x0102DE64 */
    int32 Background_SetImage(ISwerveObject *po, ISwerveObject *pImage);   /* swvBackground_SetImage, 0x0102DE80 */
    int32 Background_SetImageMode(ISwerveObject *po, int32 modeX, int32 modeY);   /* swvBackground_SetImageMode, 0x0102DEEC */
    int32 Camera_GetProjectionParams(ISwerveObject *po, int32 length, float *params, int32 *pType);   /* swvCamera_GetProjectionParams, 0x0102E06C */
    int32 Camera_GetProjectionTransform(ISwerveObject *po, ISwerveObject *transform, int32 *pType);   /* swvCamera_GetProjectionTransform, 0x0102E0DC */
    int32 Camera_SetGeneric(ISwerveObject *po, ISwerveObject *transform);   /* swvCamera_SetGeneric, 0x0102E1B0 */
    int32 Camera_SetParallel(ISwerveObject *po, float height, float aspectRatio, float nearDistance, float farDistance);   /* swvCamera_SetParallel, 0x0102E234 */
    int32 Camera_SetPerspective(ISwerveObject *po, float fovy, float aspectRatio, float nearDistance, float farDistance);   /* swvCamera_SetPerspective, 0x0102E318 */
    void CompositingMode_GetAlphaThreshold(ISwerveObject *po, uint32 *pThreshold);   /* swvCompositingMode_GetAlphaThreshold, 0x0102E4AC */
    void CompositingMode_GetBlending(ISwerveObject *po, int32 *pMode);   /* swvCompositingMode_GetBlending, 0x0102E4C4 */
    void CompositingMode_GetDepthOffsetFactor(ISwerveObject *po, uint32 *pFactor);   /* swvCompositingMode_GetDepthOffsetFactor, 0x0102E4DC */
    void CompositingMode_GetDepthOffsetUnits(ISwerveObject *po, uint32 *pUnits);   /* swvCompositingMode_GetDepthOffsetUnits, 0x0102E4F4 */
    void CompositingMode_IsAlphaWriteEnabled(ISwerveObject *po, uint8 *pEnabled);   /* swvCompositingMode_IsAlphaWriteEnabled, 0x0102E60C */
    void CompositingMode_IsColorWriteEnabled(ISwerveObject *po, uint8 *pEnabled);   /* swvCompositingMode_IsColorWriteEnabled, 0x0102E624 */
    void CompositingMode_IsDepthTestEnabled(ISwerveObject *po, uint8 *pEnabled);   /* swvCompositingMode_IsDepthTestEnabled, 0x0102E63C */
    void CompositingMode_IsDepthWriteEnabled(ISwerveObject *po, uint8 *pEnabled);   /* swvCompositingMode_IsDepthWriteEnabled, 0x0102E654 */
    int32 CompositingMode_SetAlphaThreshold(ISwerveObject *po, float threshold);   /* swvCompositingMode_SetAlphaThreshold, 0x0102E66C */
    void CompositingMode_SetAlphaWriteEnable(ISwerveObject *po, int32 enable);   /* swvCompositingMode_SetAlphaWriteEnable, 0x0102E708 */
    int32 CompositingMode_SetBlending(ISwerveObject *po, int32 blending);   /* swvCompositingMode_SetBlending, 0x0102E724 */
    void CompositingMode_SetColorWriteEnable(ISwerveObject *po, int32 enable);   /* swvCompositingMode_SetColorWriteEnable, 0x0102E794 */
    int32 CompositingMode_SetDepthOffset(ISwerveObject *po, float factor, float units);   /* swvCompositingMode_SetDepthOffset, 0x0102E7B0 */
    void CompositingMode_SetDepthTestEnable(ISwerveObject *po, int32 enable);   /* swvCompositingMode_SetDepthTestEnable, 0x0102E828 */
    void CompositingMode_SetDepthWriteEnable(ISwerveObject *po, int32 enable);   /* swvCompositingMode_SetDepthWriteEnable, 0x0102E844 */
    void Fog_GetColor(ISwerveObject *po, uint32 *pRGB);   /* swvFog_GetColor, 0x0102EA40 */
    void Fog_GetDensity(ISwerveObject *po, uint32 *pDensity);   /* swvFog_GetDensity, 0x0102EA5C */
    void Fog_GetFarDistance(ISwerveObject *po, uint32 *pFar);   /* swvFog_GetFarDistance, 0x0102EA74 */
    void Fog_GetMode(ISwerveObject *po, int32 *pMode);   /* swvFog_GetMode, 0x0102EA8C */
    void Fog_GetNearDistance(ISwerveObject *po, uint32 *pNear);   /* swvFog_GetNearDistance, 0x0102EAA4 */
    void Fog_SetColor(ISwerveObject *po, uint32 RGB);   /* swvFog_SetColor, 0x0102EB5C */
    int32 Fog_SetDensity(ISwerveObject *po, float density);   /* swvFog_SetDensity, 0x0102EB74 */
    int32 Fog_SetLinear(ISwerveObject *po, float nearDistance, float farDistance);   /* swvFog_SetLinear, 0x0102EBF8 */
    int32 Fog_SetMode(ISwerveObject *po, int32 mode);   /* swvFog_SetMode, 0x0102EC78 */
    int32 Graphics3D_AddLight(ISwerveObject *po, ISwerveObject *pLight, ISwerveObject *pTransform, int32 *pIndex);   /* swvGraphics3D_AddLight, 0x0102F7F8 */
    int32 Graphics3D_Clear(ISwerveObject *po, ISwerveObject *pBackground);   /* swvGraphics3D_Clear, 0x0102F898 */
    int32 Graphics3D_GetProperty(IGraphics3D *po, uint32 index, int32 *value);   /* swvGraphics3D_GetProperty, 0x0102F960 */
    void Graphics3D_GetTargetHeight(IGraphics3D *po, int32 *pHeight);   /* swvGraphics3D_GetTargetHeight, 0x0102F9D0 */
    void Graphics3D_GetTargetPitch(IGraphics3D *po, int32 *pPitch);   /* swvGraphics3D_GetTargetPitch, 0x0102F9E8 */
    void Graphics3D_GetTargetPixels(IGraphics3D *po, uint16 **ppPixels);   /* swvGraphics3D_GetTargetPixels, 0x0102FA00 */
    void Graphics3D_GetTargetWidth(IGraphics3D *po, int32 *pWidth);   /* swvGraphics3D_GetTargetWidth, 0x0102FA18 */
    int32 Graphics3D_RenderNode(ISwerveObject *po, ISwerveObject *pNode, ISwerveObject *pTransform);   /* swvGraphics3D_RenderNode, 0x0102FB74 */
    int32 Graphics3D_RenderSubmesh(ISwerveObject *po, ISwerveObject *pVertices, ISwerveObject *pTriangles, ISwerveObject *pAppearance, ISwerveObject *pTransform, int32 scope);   /* swvGraphics3D_RenderSubmesh, 0x0102FC0C */
    int32 Graphics3D_RenderWorld(ISwerveObject *po, ISwerveObject *pWorld);   /* swvGraphics3D_RenderWorld, 0x0102FCF8 */
    int32 Graphics3D_ResetLights(ISwerveObject *po);   /* swvGraphics3D_ResetLights, 0x0102FD7C */
    int32 Graphics3D_BindBitmap(ISwerveObject *po, int32 width, int32 height, int32 pitch, void *pixels);   /* swvGraphics3D_BindBitmap, 0x0102FDD4 */
    int32 Graphics3D_BindImage(ISwerveObject *po, ISwerveObject *pImage);   /* swvGraphics3D_BindImage, 0x0102FE4C */
    int32 Graphics3D_SetCamera(ISwerveObject *po, ISwerveObject *pCamera, ISwerveObject *pTransform);   /* swvGraphics3D_SetCamera, 0x0102FEB8 */
    int32 Graphics3D_SetDepthRange(ISwerveObject *po, float depthNear, float depthFar);   /* swvGraphics3D_SetDepthRange, 0x0102FFB8 */
    int32 Graphics3D_SetTargetHints(ISwerveObject *po, int32 depthBuffer, int32 hints);   /* swvGraphics3D_SetTargetHints, 0x010300A4 */
    int32 Graphics3D_SetLight(ISwerveObject *po, int32 index, ISwerveObject *pLight, ISwerveObject *pTransform);   /* swvGraphics3D_SetLight, 0x01030110 */
    int32 Graphics3D_SetViewport(IGraphics3D *po, int32 x, int32 y, int32 width, int32 height);   /* swvGraphics3D_SetViewport, 0x01030198 */
    void Graphics3D_SetTargetPixels(IGraphics3D *po, uint16 *pixels);   /* swvGraphics3D_SetTargetPixels, 0x01030210 */
    int32 Group_AddChild(ISwerveObject *po, ISwerveObject *pChild);   /* swvGroup_AddChild, 0x01030220 */
    int32 Group_GetChild(ISwerveObject *po, int32 index, ISwerveObject **ppo);   /* swvGroup_GetChild, 0x010302EC */
    void Group_GetChildCount(ISwerveObject *po, int32 *pCount);   /* swvGroup_GetChildCount, 0x01030360 */
    int32 Group_PickCamera(ISwerveObject *po, int32 scope, float x, float y, ISwerveObject *camera, ISwerveObject *ri, uint8 *pHit);   /* swvGroup_PickCamera, 0x010303F0 */
    int32 Group_PickRay(ISwerveObject *po, int32 scope, const float *origin, const float *direction, ISwerveObject *ri, uint8 *pHit);   /* swvGroup_PickRay, 0x010304C0 */
    int32 Group_RemoveChild(ISwerveObject *po, ISwerveObject *pChild);   /* swvGroup_RemoveChild, 0x010305B8 */
    void Image2D_GetAlphaPlane(ISwerveObject *po, uint8 **pAlpha);   /* swvImage2D_GetAlphaPlane, 0x01030AAC */
    void Image2D_GetFormat(ISwerveObject *po, int32 *pFormat);   /* swvImage2D_GetFormat, 0x01030ACC */
    void Image2D_GetHeight(ISwerveObject *po, int32 *pHeight);   /* swvImage2D_GetHeight, 0x01030AE4 */
    void Image2D_GetPalette(ISwerveObject *po, uint16 **pPalette);   /* swvImage2D_GetPalette, 0x01030B10 */
    void Image2D_GetPixels(ISwerveObject *po, void **pPixels);   /* swvImage2D_GetPixels, 0x01030B38 */
    void Image2D_GetWidth(ISwerveObject *po, int32 *pWidth);   /* swvImage2D_GetWidth, 0x01030B58 */
    int32 Image2D_InitFromPixels(ISwerveObject *po, int32 format, int32 width, int32 height, int32 size, const uint8 *pixels);   /* swvImage2D_InitFromPixels, 0x01030C54 */
    int32 Image2D_InitEmpty(ISwerveObject *po, int32 format, int32 width, int32 height);   /* swvImage2D_InitEmpty, 0x01030D14 */
    int32 Image2D_InitFromPalette(ISwerveObject *po, int32 format, int32 width, int32 height, int32 indexSize, const IndexBuffer *indices, int32 paletteSize, const uint8 *palette);   /* swvImage2D_InitFromPalette, 0x01030DBC */
    int32 Image2D_InitEmptyEx(ISwerveObject *po, int32 format, int32 width, int32 height, int32 immutable);   /* swvImage2D_InitEmptyEx, 0x01030E98 */
    void Image2D_IsMutable(ISwerveObject *po, uint8 *pMutable);   /* swvImage2D_IsMutable, 0x01030F48 */
    int32 Image2D_Set(ISwerveObject *po, int32 x, int32 y, int32 width, int32 height, int32 size, const uint8 *pixels);   /* swvImage2D_Set, 0x01030F60 */
    void KeyframeSequence_GetDuration(ISwerveObject *po, int32 *pDuration);   /* swvKeyframeSequence_GetDuration, 0x01032AC0 */
    void KeyframeSequence_GetRepeatMode(ISwerveObject *po, int32 *pMode);   /* swvKeyframeSequence_GetRepeatMode, 0x01032AD8 */
    int32 KeyframeSequence_Init(ISwerveObject *po, int32 keyframeCount, int32 componentCount, int32 interpolation);   /* swvKeyframeSequence_Init, 0x01032B70 */
    int32 KeyframeSequence_SetDuration(ISwerveObject *po, int32 duration);   /* swvKeyframeSequence_SetDuration, 0x01032C10 */
    int32 KeyframeSequence_SetKeyframe(ISwerveObject *po, int32 index, int32 time, int32 valueLength, const float *value);   /* swvKeyframeSequence_SetKeyframe, 0x01032C84 */
    int32 KeyframeSequence_SetRepeatMode(ISwerveObject *po, int32 mode);   /* swvKeyframeSequence_SetRepeatMode, 0x01032D20 */
    int32 KeyframeSequence_SetValidRange(ISwerveObject *po, int32 first, int32 last);   /* swvKeyframeSequence_SetValidRange, 0x01032D90 */
    void Light_GetColor(ISwerveObject *po, uint32 *pColor);   /* swvLight_GetColor, 0x01032E58 */
    void Light_GetConstantAttenuation(ISwerveObject *po, uint32 *pConstant);   /* swvLight_GetConstantAttenuation, 0x01032E74 */
    void Light_GetIntensity(ISwerveObject *po, uint32 *pIntensity);   /* swvLight_GetIntensity, 0x01032E8C */
    void Light_GetLinearAttenuation(ISwerveObject *po, uint32 *pLinear);   /* swvLight_GetLinearAttenuation, 0x01032EA4 */
    void Light_GetMode(ISwerveObject *po, int32 *pMode);   /* swvLight_GetMode, 0x01032EBC */
    void Light_GetQuadraticAttenuation(ISwerveObject *po, uint32 *pQuadratic);   /* swvLight_GetQuadraticAttenuation, 0x01032ED4 */
    void Light_GetSpotAngle(ISwerveObject *po, uint32 *pAngle);   /* swvLight_GetSpotAngle, 0x01032EEC */
    void Light_GetSpotExponent(ISwerveObject *po, uint32 *pExponent);   /* swvLight_GetSpotExponent, 0x01032F04 */
    int32 Light_SetAttenuation(ISwerveObject *po, float constant, float linear, float quadratic);   /* swvLight_SetAttenuation, 0x0103300C */
    void Light_SetColor(ISwerveObject *po, uint32 color);   /* swvLight_SetColor, 0x010330F8 */
    int32 Light_SetIntensity(ISwerveObject *po, float intensity);   /* swvLight_SetIntensity, 0x01033108 */
    int32 Light_SetMode(ISwerveObject *po, int32 mode);   /* swvLight_SetMode, 0x01033174 */
    int32 Light_SetSpotAngle(ISwerveObject *po, float angle);   /* swvLight_SetSpotAngle, 0x010331EC */
    int32 Light_SetSpotExponent(ISwerveObject *po, float exponent);   /* swvLight_SetSpotExponent, 0x01033294 */
    int32 Loader_ReadBuffer(ISwerveObject *po, uint8 allowSwerve, int32 length, const uint8 *data);   /* swvLoader_ReadBuffer, 0x01033338 */
    int32 Loader_LoadStream(ISwerveObject *po, uint8 allowSwerve, const char *name);   /* swvLoader_LoadStream, 0x01033474 */
    int32 Loader_GetReaderObject(ISwerveObject *po, int32 index, ISwerveObject **ppo);   /* swvLoader_GetReaderObject, 0x01033690 */
    int32 Loader_GetReaderObjectCount(ISwerveObject *po, int32 *pCount);   /* swvLoader_GetReaderObjectCount, 0x01033714 */
    void Loader_LastExternalReferenceURI(ISwerveObject *po, int32 size, VertexBuffer *buffer, int32 *pLength);   /* swvLoader_LastExternalReferenceURI, 0x0103372C */
    void Loader_IsSwerveFile(ISwerveObject *po, int32 *pSwerve);   /* swvLoader_IsSwerveFile, 0x0103374C */
    int32 Loader_Feed(ISwerveObject *po, int32 array, const uint8 *data, int32 offset, int32 length, int32 *pResult);   /* swvLoader_Feed, 0x010337A8 */
    int32 Loader_End(ISwerveObject *po, int32 *pResult);   /* swvLoader_End, 0x01033834 */
    int32 Loader_Begin(ISwerveObject *po, int32 allowSwerve, int32 *pResult);   /* swvLoader_Begin, 0x010338A0 */
    int32 Loader_Fail(ISwerveObject *po, int32 error);   /* swvLoader_Fail, 0x01033918 */
    void Loader_SetExternalReference(ISwerveObject *po, ISwerveObject *object);   /* swvLoader_SetExternalReference, 0x01033984 */
    int32 Material_GetColor(ISwerveObject *po, int32 target, uint32 *pArgb);   /* swvMaterial_GetColor, 0x01033A24 */
    void Material_GetShininess(ISwerveObject *po, uint32 *pShininess);   /* swvMaterial_GetShininess, 0x01033AAC */
    void Material_IsVertexColorTrackingEnabled(ISwerveObject *po, uint8 *pEnabled);   /* swvMaterial_IsVertexColorTrackingEnabled, 0x01033B34 */
    int32 Material_SetColor(ISwerveObject *po, uint32 targets, uint32 argb);   /* swvMaterial_SetColor, 0x01033B4C */
    int32 Material_SetShininess(ISwerveObject *po, float shininess);   /* swvMaterial_SetShininess, 0x01033BB4 */
    void Material_SetVertexColorTrackingEnable(ISwerveObject *po, int32 enable);   /* swvMaterial_SetVertexColorTrackingEnable, 0x01033C50 */
    int32 Mesh_GetAppearance(ISwerveObject *po, int32 index, ISwerveObject **ppo);   /* swvMesh_GetAppearance, 0x01033CCC */
    int32 Mesh_GetIndexBuffer(ISwerveObject *po, int32 index, ISwerveObject **ppo);   /* swvMesh_GetIndexBuffer, 0x01033D40 */
    void Mesh_GetSubmeshCount(ISwerveObject *po, int32 *pCount);   /* swvMesh_GetSubmeshCount, 0x01033DB4 */
    int32 Mesh_GetVertexBuffer(ISwerveObject *po, ISwerveObject **ppo);   /* swvMesh_GetVertexBuffer, 0x01033DCC */
    int32 Mesh_Init(ISwerveObject *po, ISwerveObject *vertexBuffer, uint32 submeshCount, ISwerveObject *const *indexBuffers, uint32 appearanceCount, ISwerveObject *const *appearances);   /* swvMesh_Init, 0x01033EC4 */
    int32 Mesh_InitSingle(ISwerveObject *po, ISwerveObject *vertexBuffer, ISwerveObject *indexBuffer, ISwerveObject *appearance);   /* swvMesh_InitSingle, 0x010340D0 */
    int32 Mesh_SetAppearance(ISwerveObject *po, int32 index, ISwerveObject *appearance);   /* swvMesh_SetAppearance, 0x0103418C */
    int32 MorphingMesh_GetMorphTarget(ISwerveObject *po, int32 index, ISwerveObject **ppo);   /* swvMorphingMesh_GetMorphTarget, 0x01034260 */
    void MorphingMesh_GetMorphTargetCount(ISwerveObject *po, int32 *pCount);   /* swvMorphingMesh_GetMorphTargetCount, 0x010342F0 */
    int32 MorphingMesh_GetWeights(ISwerveObject *po, int32 count, uint32 *weights);   /* swvMorphingMesh_GetWeights, 0x01034308 */
    int32 MorphingMesh_Init(ISwerveObject *po, ISwerveObject *vertexBuffer, uint32 targetCount, ISwerveObject *const *targets, uint32 submeshCount, ISwerveObject *const *indexBuffers, uint32 appearanceCount, ISwerveObject *const *appearances);   /* swvMorphingMesh_Init, 0x010343F4 */
    int32 MorphingMesh_InitSingle(ISwerveObject *po, ISwerveObject *vertexBuffer, uint32 targetCount, ISwerveObject *const *targets, ISwerveObject *indexBuffer, ISwerveObject *appearance);   /* swvMorphingMesh_InitSingle, 0x010346BC */
    int32 MorphingMesh_SetWeights(ISwerveObject *po, int32 count, const float *weights);   /* swvMorphingMesh_SetWeights, 0x01034834 */
    int32 Node_Align(ISwerveObject *po, ISwerveObject *reference);   /* swvNode_Align, 0x010348B0 */
    void Node_GetAlphaFactor(ISwerveObject *po, uint32 *pAlpha);   /* swvNode_GetAlphaFactor, 0x0103491C */
    int32 Node_GetParent(ISwerveObject *po, ISwerveObject **ppo);   /* swvNode_GetParent, 0x01034934 */
    void Node_GetScope(ISwerveObject *po, int32 *pScope);   /* swvNode_GetScope, 0x010349A0 */
    int32 Node_GetTransformTo(ISwerveObject *po, ISwerveObject *target, ISwerveObject *transform, uint8 *pResult);   /* swvNode_GetTransformTo, 0x010349B8 */
    void Node_IsPickingEnabled(ISwerveObject *po, uint8 *pEnabled);   /* swvNode_IsPickingEnabled, 0x01034B3C */
    void Node_IsRenderingEnabled(ISwerveObject *po, uint8 *pEnabled);   /* swvNode_IsRenderingEnabled, 0x01034B5C */
    int32 Node_SetAlignment(ISwerveObject *po, ISwerveObject *zReference, int32 zTarget, ISwerveObject *yReference, int32 yTarget);   /* swvNode_SetAlignment, 0x01034B78 */
    int32 Node_SetAlphaFactor(ISwerveObject *po, float alpha);   /* swvNode_SetAlphaFactor, 0x01034C3C */
    void Node_SetPickingEnable(ISwerveObject *po, int32 enable);   /* swvNode_SetPickingEnable, 0x01034CD8 */
    void Node_SetRenderingEnable(ISwerveObject *po, int32 enable);   /* swvNode_SetRenderingEnable, 0x01034CF0 */
    void Node_SetScope(ISwerveObject *po, int32 scope);   /* swvNode_SetScope, 0x01034D08 */
    int32 Object3D_AddAnimationTrack(ISwerveObject *po, ISwerveObject *track);   /* swvObject3D_AddAnimationTrack, 0x01034D24 */
    int32 Object3D_Animate(ISwerveObject *po, int32 worldTime, int32 *pValidity);   /* swvObject3D_Animate, 0x01034DA8 */
    int32 Object3D_Duplicate(ISwerveObject *po, ISwerveObject **ppo);   /* swvObject3D_Duplicate, 0x01034E14 */
    int32 Object3D_Find(ISwerveObject *po, int32 userId, ISwerveObject **ppo);   /* swvObject3D_Find, 0x01034E8C */
    int32 Object3D_GetAnimationTrack(ISwerveObject *po, int32 index, ISwerveObject **ppo);   /* swvObject3D_GetAnimationTrack, 0x01034F00 */
    void Object3D_GetAnimationTrackCount(ISwerveObject *po, int32 *pCount);   /* swvObject3D_GetAnimationTrackCount, 0x01034F74 */
    int32 Object3D_GetReferences(ISwerveObject *po, uint32 max, ISwerveObject **refs, uint32 *pCount);   /* swvObject3D_GetReferences, 0x01034F94 */
    void Object3D_GetUserId(ISwerveObject *po, int32 *pUserId);   /* swvObject3D_GetUserId, 0x010350FC */
    int32 Object3D_GetUserParameter(ISwerveObject *po, int32 id, int32 size, uint8 *buffer, int32 *pLength);   /* swvObject3D_GetUserParameter, 0x01035114 */
    void Object3D_GetUserParameterId(ISwerveObject *po, int32 index, int32 *pId);   /* swvObject3D_GetUserParameterId, 0x01035134 */
    int32 Object3D_GetUserParameterAt(ISwerveObject *po, int32 index, int32 size, uint8 *buffer, int32 *pLength);   /* swvObject3D_GetUserParameterAt, 0x0103515C */
    int32 Object3D_RemoveAnimationTrack(ISwerveObject *po, ISwerveObject *track);   /* swvObject3D_RemoveAnimationTrack, 0x01035270 */
    void Object3D_ClearUserParameters(ISwerveObject *po);   /* swvObject3D_ClearUserParameters, 0x010352F4 */
    void Object3D_SetUserId(ISwerveObject *po, int32 userId);   /* swvObject3D_SetUserId, 0x01035304 */
    int32 Object3D_SetUserParameter(ISwerveObject *po, int32 id, int32 length, const uint8 *data);   /* swvObject3D_SetUserParameter, 0x01035318 */
    void PolygonMode_GetCulling(ISwerveObject *po, int32 *pCulling);   /* swvPolygonMode_GetCulling, 0x01037FA0 */
    void PolygonMode_GetShading(ISwerveObject *po, int32 *pShading);   /* swvPolygonMode_GetShading, 0x01037FC0 */
    void PolygonMode_GetWinding(ISwerveObject *po, int32 *pWinding);   /* swvPolygonMode_GetWinding, 0x01037FE0 */
    void PolygonMode_IsTwoSidedLightingEnabled(ISwerveObject *po, uint8 *pEnabled);   /* swvPolygonMode_IsTwoSidedLightingEnabled, 0x010380B0 */
    int32 PolygonMode_SetCulling(ISwerveObject *po, int32 culling);   /* swvPolygonMode_SetCulling, 0x010380D0 */
    void PolygonMode_SetLocalCameraLightingEnable(ISwerveObject *po, int32 enable);   /* swvPolygonMode_SetLocalCameraLightingEnable, 0x01038148 */
    void PolygonMode_SetPerspectiveCorrectionEnable(ISwerveObject *po, int32 enable);   /* swvPolygonMode_SetPerspectiveCorrectionEnable, 0x01038160 */
    int32 PolygonMode_SetShading(ISwerveObject *po, int32 shading);   /* swvPolygonMode_SetShading, 0x01038178 */
    void PolygonMode_SetTwoSidedLightingEnable(ISwerveObject *po, int32 enable);   /* swvPolygonMode_SetTwoSidedLightingEnable, 0x010381F0 */
    int32 PolygonMode_SetWinding(ISwerveObject *po, int32 winding);   /* swvPolygonMode_SetWinding, 0x01038208 */
    void RayIntersection_GetDistance(ISwerveObject *po, uint32 *pDistance);   /* swvRayIntersection_GetDistance, 0x01038340 */
    int32 RayIntersection_GetIntersected(ISwerveObject *po, ISwerveObject **ppo);   /* swvRayIntersection_GetIntersected, 0x01038358 */
    void RayIntersection_GetNormalX(ISwerveObject *po, uint32 *pX);   /* swvRayIntersection_GetNormalX, 0x010383C4 */
    void RayIntersection_GetNormalY(ISwerveObject *po, uint32 *pY);   /* swvRayIntersection_GetNormalY, 0x010383DC */
    void RayIntersection_GetNormalZ(ISwerveObject *po, uint32 *pZ);   /* swvRayIntersection_GetNormalZ, 0x010383F4 */
    int32 RayIntersection_GetRay(ISwerveObject *po, int32 length, float *ray);   /* swvRayIntersection_GetRay, 0x0103840C */
    void RayIntersection_GetSubmeshIndex(ISwerveObject *po, int32 *pIndex);   /* swvRayIntersection_GetSubmeshIndex, 0x01038488 */
    int32 RayIntersection_GetTextureS(ISwerveObject *po, uint32 index, uint32 *pCoord);   /* swvRayIntersection_GetTextureS, 0x010384A0 */
    int32 RayIntersection_GetTextureT(ISwerveObject *po, uint32 index, uint32 *pCoord);   /* swvRayIntersection_GetTextureT, 0x01038518 */
    int32 SkinnedMesh_AddTransform(ISwerveObject *po, ISwerveObject *bone, int32 weight, int32 firstVertex, int32 numVertices);   /* swvSkinnedMesh_AddTransform, 0x01038794 */
    int32 SkinnedMesh_GetSkeleton(ISwerveObject *po, ISwerveObject **ppo);   /* swvSkinnedMesh_GetSkeleton, 0x01038878 */
    int32 SkinnedMesh_Init(ISwerveObject *po, ISwerveObject *vertexBuffer, uint32 submeshCount, ISwerveObject *const *indexBuffers, uint32 appearanceCount, ISwerveObject *const *appearances, ISwerveObject *skeleton);   /* swvSkinnedMesh_Init, 0x01038934 */
    int32 SkinnedMesh_InitSingle(ISwerveObject *po, ISwerveObject *vertexBuffer, ISwerveObject *indexBuffer, ISwerveObject *appearance, ISwerveObject *skeleton);   /* swvSkinnedMesh_InitSingle, 0x01038B54 */
    int32 Sprite3D_GetAppearance(ISwerveObject *po, ISwerveObject **ppo);   /* swvSprite3D_GetAppearance, 0x01038C8C */
    void Sprite3D_GetCropHeight(ISwerveObject *po, int32 *pHeight);   /* swvSprite3D_GetCropHeight, 0x01038CF8 */
    void Sprite3D_GetCropWidth(ISwerveObject *po, int32 *pWidth);   /* swvSprite3D_GetCropWidth, 0x01038D10 */
    void Sprite3D_GetCropX(ISwerveObject *po, int32 *pX);   /* swvSprite3D_GetCropX, 0x01038D28 */
    void Sprite3D_GetCropY(ISwerveObject *po, int32 *pY);   /* swvSprite3D_GetCropY, 0x01038D40 */
    int32 Sprite3D_GetImage(ISwerveObject *po, ISwerveObject **ppo);   /* swvSprite3D_GetImage, 0x01038D58 */
    int32 Sprite3D_Init(ISwerveObject *po, int32 scaled, ISwerveObject *pImage, ISwerveObject *pAppearance);   /* swvSprite3D_Init, 0x01038E84 */
    void Sprite3D_IsScaled(ISwerveObject *po, uint8 *pScaled);   /* swvSprite3D_IsScaled, 0x01038F38 */
    void Sprite3D_SetAppearance(ISwerveObject *po, ISwerveObject *pAppearance);   /* swvSprite3D_SetAppearance, 0x01038F50 */
    int32 Sprite3D_SetCrop(ISwerveObject *po, int32 x, int32 y, int32 width, int32 height);   /* swvSprite3D_SetCrop, 0x01038F70 */
    int32 Sprite3D_SetImage(ISwerveObject *po, ISwerveObject *pImage);   /* swvSprite3D_SetImage, 0x01038FE8 */
    void DepthImage_GetDepthOffset(ISwerveObject *po, uint32 *pOffset);   /* swvDepthImage_GetDepthOffset, 0x010392DC */
    void DepthImage_GetDepthScale(ISwerveObject *po, uint32 *pScale);   /* swvDepthImage_GetDepthScale, 0x010392F4 */
    int32 DepthImage_Init(ISwerveObject *po, int32 width, int32 height, int32 length, const uint8 *data);   /* swvDepthImage_Init, 0x0103937C */
    int32 DepthImage_InitEmpty(ISwerveObject *po, int32 width, int32 height);   /* swvDepthImage_InitEmpty, 0x01039424 */
    int32 DepthImage_SetDepthOffset(ISwerveObject *po, float offset);   /* swvDepthImage_SetDepthOffset, 0x010394AC */
    int32 DepthImage_SetDepthScale(ISwerveObject *po, float scale);   /* swvDepthImage_SetDepthScale, 0x01039510 */
    int32 Loader_GetObject(ISwerveObject *po, int32 index, ISwerveObject **ppo);   /* swvLoader_GetObject, 0x010399C4 */
    int32 Loader_GetObjectCount(ISwerveObject *po, int32 *pCount);   /* swvLoader_GetObjectCount, 0x01039A10 */
    int32 Loader_LoadBuffer(ISwerveObject *po, int32 length, const uint8 *data);   /* swvLoader_LoadBuffer, 0x01039A28 */
    int32 Loader_Load(ISwerveObject *po, const char *name);   /* swvLoader_Load, 0x01039AAC */
    int32 Loader_FetchExternalReferences(ISwerveObject *po, const char *name);   /* swvLoader_FetchExternalReferences, 0x01039C24 */
    int32 Loader_ReadImageStream(ISwerveObject *po, const char *name, void **ppImage);   /* swvLoader_ReadImageStream, 0x0103AD28 */
    int32 Loader_ReadArchiveEntry(ISwerveObject *po, const char *name, int32 size, uint8 *buffer, int32 *pLength);   /* swvLoader_ReadArchiveEntry, 0x0103AFF8 */
    int32 Loader_ReadFile(ISwerveObject *po, const char *name, int32 size, uint8 *buffer, int32 *pLength);   /* swvLoader_ReadFile, 0x0103B0A4 */
    void Texture2D_GetBlendColor(ISwerveObject *po, uint32 *pRGB);   /* swvTexture2D_GetBlendColor, 0x0103B260 */
    void Texture2D_GetBlending(ISwerveObject *po, int32 *pFunc);   /* swvTexture2D_GetBlending, 0x0103B278 */
    int32 Texture2D_GetImage(ISwerveObject *po, ISwerveObject **ppo);   /* swvTexture2D_GetImage, 0x0103B290 */
    void Texture2D_GetWrappingS(ISwerveObject *po, int32 *pWrapS);   /* swvTexture2D_GetWrappingS, 0x0103B2FC */
    void Texture2D_GetWrappingT(ISwerveObject *po, int32 *pWrapT);   /* swvTexture2D_GetWrappingT, 0x0103B314 */
    int32 Texture2D_Init(ISwerveObject *po, ISwerveObject *pImage);   /* swvTexture2D_Init, 0x0103B3EC */
    void Texture2D_SetBlendColor(ISwerveObject *po, uint32 RGB);   /* swvTexture2D_SetBlendColor, 0x0103B46C */
    int32 Texture2D_SetBlending(ISwerveObject *po, int32 func);   /* swvTexture2D_SetBlending, 0x0103B480 */
    int32 Texture2D_SetFiltering(ISwerveObject *po, int32 levelFilter, int32 imageFilter);   /* swvTexture2D_SetFiltering, 0x0103B4F0 */
    int32 Texture2D_SetImage(ISwerveObject *po, ISwerveObject *pImage);   /* swvTexture2D_SetImage, 0x0103B57C */
    int32 Texture2D_SetWrapping(ISwerveObject *po, int32 wrapS, int32 wrapT);   /* swvTexture2D_SetWrapping, 0x0103B600 */
    int32 Transform_Get(ISwerveObject *po, int32 length, Matrix4 *matrix);   /* swvTransform_Get, 0x0103B6EC */
    int32 Transform_InitCopy(ISwerveObject *po, ISwerveObject *pSource);   /* swvTransform_InitCopy, 0x0103B84C */
    int32 Transform_Invert(ISwerveObject *po);   /* swvTransform_Invert, 0x0103B8CC */
    int32 Transform_PostMultiply(ISwerveObject *po, ISwerveObject *pOther);   /* swvTransform_PostMultiply, 0x0103B924 */
    int32 Transform_PostRotate(ISwerveObject *po, const float *angleAxis);   /* swvTransform_PostRotate, 0x0103B9A8 */
    int32 Transform_PostRotateQuat(ISwerveObject *po, const float *quaternion);   /* swvTransform_PostRotateQuat, 0x0103BAA8 */
    int32 Transform_PostScale(ISwerveObject *po, const float *scale);   /* swvTransform_PostScale, 0x0103BBA8 */
    int32 Transform_PostTranslate(ISwerveObject *po, const float *translation);   /* swvTransform_PostTranslate, 0x0103BC40 */
    void Transform_SetIdentity(ISwerveObject *po);   /* swvTransform_SetIdentity, 0x0103BCD8 */
    int32 Transform_SetMatrix(ISwerveObject *po, int32 length, const Matrix4 *matrix);   /* swvTransform_SetMatrix, 0x0103BCE8 */
    int32 Transform_Set(ISwerveObject *po, ISwerveObject *pSource);   /* swvTransform_Set, 0x0103BD64 */
    int32 Transform_TransformArray(ISwerveObject *po, ISwerveObject *pIn, int32 outLength, Matrix4 *out, int32 w);   /* swvTransform_TransformArray, 0x0103BDE8 */
    int32 Transform_TransformVector(ISwerveObject *po, int32 length, Matrix4 *vectors);   /* swvTransform_TransformVector, 0x0103BE9C */
    int32 Transform_Transpose(ISwerveObject *po);   /* swvTransform_Transpose, 0x0103BF18 */
    int32 Transformable_GetCompositeTransform(ISwerveObject *po, ISwerveObject *pTransform);   /* swvTransformable_GetCompositeTransform, 0x0103BF28 */
    void Transformable_GetOrientation(ISwerveObject *po, float *angleAxis);   /* swvTransformable_GetOrientation, 0x0103BFAC */
    void Transformable_GetScale(ISwerveObject *po, uint32 *xyz);   /* swvTransformable_GetScale, 0x0103C03C */
    int32 Transformable_GetTransform(ISwerveObject *po, ISwerveObject *pTransform);   /* swvTransformable_GetTransform, 0x0103C094 */
    void Transformable_GetTranslation(ISwerveObject *po, uint32 *xyz);   /* swvTransformable_GetTranslation, 0x0103C118 */
    int32 Transformable_PostRotate(ISwerveObject *po, const float *angleAxis);   /* swvTransformable_PostRotate, 0x0103C250 */
    int32 Transformable_PreRotate(ISwerveObject *po, const float *angleAxis);   /* swvTransformable_PreRotate, 0x0103C350 */
    int32 Transformable_Scale(ISwerveObject *po, const float *xyz);   /* swvTransformable_Scale, 0x0103C450 */
    int32 Transformable_SetOrientation(ISwerveObject *po, const float *angleAxis);   /* swvTransformable_SetOrientation, 0x0103C4E8 */
    int32 Transformable_SetScale(ISwerveObject *po, const float *xyz);   /* swvTransformable_SetScale, 0x0103C5E8 */
    int32 Transformable_SetTransform(ISwerveObject *po, ISwerveObject *pTransform);   /* swvTransformable_SetTransform, 0x0103C680 */
    int32 Transformable_SetTranslation(ISwerveObject *po, const float *xyz);   /* swvTransformable_SetTranslation, 0x0103C6EC */
    int32 Transformable_Translate(ISwerveObject *po, const float *xyz);   /* swvTransformable_Translate, 0x0103C784 */
    int32 TriangleStripArray_InitExplicit(ISwerveObject *po, int32 indexCount, const IndexBuffer *indices, int32 stripCount, const int32 *stripLengths);   /* swvTriangleStripArray_InitExplicit, 0x0103C8AC */
    int32 TriangleStripArray_InitImplicit(ISwerveObject *po, int32 firstIndex, int32 stripCount, const int32 *stripLengths);   /* swvTriangleStripArray_InitImplicit, 0x0103C944 */
    int32 VertexArray_Init(ISwerveObject *po, int32 vertexCount, int32 componentCount, int32 componentSize);   /* swvVertexArray_Init, 0x0103CA64 */
    int32 VertexArray_SetShorts(ISwerveObject *po, int32 firstVertex, int32 numVertices, int32 length, const int16 *values);   /* swvVertexArray_SetShorts, 0x0103CB10 */
    int32 VertexArray_SetBytes(ISwerveObject *po, int32 firstVertex, int32 numVertices, int32 length, const int8 *values);   /* swvVertexArray_SetBytes, 0x0103CBAC */
    int32 VertexBuffer_GetColors(ISwerveObject *po, ISwerveObject **ppo);   /* swvVertexBuffer_GetColors, 0x0103CCA8 */
    void VertexBuffer_GetDefaultColor(ISwerveObject *po, uint32 *pArgb);   /* swvVertexBuffer_GetDefaultColor, 0x0103CD14 */
    int32 VertexBuffer_GetNormals(ISwerveObject *po, ISwerveObject **ppo);   /* swvVertexBuffer_GetNormals, 0x0103CD2C */
    int32 VertexBuffer_GetPositions(ISwerveObject *po, int32 length, float *scaleBias, ISwerveObject **ppo);   /* swvVertexBuffer_GetPositions, 0x0103CD98 */
    int32 VertexBuffer_GetTexCoords(ISwerveObject *po, uint32 index, int32 length, uint32 *scaleBias, ISwerveObject **ppo);   /* swvVertexBuffer_GetTexCoords, 0x0103CE14 */
    void VertexBuffer_GetVertexCount(ISwerveObject *po, int32 *pCount);   /* swvVertexBuffer_GetVertexCount, 0x0103CE98 */
    int32 VertexBuffer_SetColors(ISwerveObject *po, ISwerveObject *colors);   /* swvVertexBuffer_SetColors, 0x0103CF70 */
    void VertexBuffer_SetDefaultColor(ISwerveObject *po, uint32 argb);   /* swvVertexBuffer_SetDefaultColor, 0x0103CFDC */
    int32 VertexBuffer_SetNormals(ISwerveObject *po, ISwerveObject *normals);   /* swvVertexBuffer_SetNormals, 0x0103CFF0 */
    int32 VertexBuffer_SetPositions(ISwerveObject *po, ISwerveObject *positions, float scale, int32 length, const float *bias);   /* swvVertexBuffer_SetPositions, 0x0103D05C */
    int32 VertexBuffer_SetTexCoords(ISwerveObject *po, uint32 index, ISwerveObject *texCoords, float scale, int32 length, const float *bias);   /* swvVertexBuffer_SetTexCoords, 0x0103D0F0 */
    int32 World_GetActiveCamera(ISwerveObject *po, ISwerveObject **ppo);   /* swvWorld_GetActiveCamera, 0x0103D1EC */
    int32 World_GetBackground(ISwerveObject *po, ISwerveObject **ppo);   /* swvWorld_GetBackground, 0x0103D258 */
    int32 World_SetActiveCamera(ISwerveObject *po, ISwerveObject *pCamera);   /* swvWorld_SetActiveCamera, 0x0103D314 */
    void World_SetBackground(ISwerveObject *po, ISwerveObject *pBackground);   /* swvWorld_SetBackground, 0x0103D398 */
}

/* ---- the BREW glue: AEEModGen / the ISwerve factory, the wrapper vtables, the error frames ---- */
extern "C" int AEEMod_Load(IShell *pIShell, AEEHelperFuncs *ph, IModule **ppMod);   /* 0x01000000 */
extern "C" int32 swv_setjmp(uint32 *env);   /* 0x01000500 (rt/setjmp.S) */
extern "C" void swv_longjmp(uint32 *env, int32 val);   /* 0x01000524 (rt/setjmp.S) */
int AEEClsCreateInstance(AEECLSID ClsId, IShell *pIShell, IModule *po, void **ppObj);   /* 0x01002894 */
uint32 AEEMod_AddRef(IModule *po);   /* 0x010028C8 */
int AEEMod_CreateInstance(IModule *po, IShell *pIShell, AEECLSID ClsId, void **ppObj);   /* 0x010028DC */
void AEEMod_FreeResources(IModule *po, IHeap *ph, IFileMgr *pfm);   /* 0x0100290C */
uint32 AEEMod_Release(IModule *po);   /* 0x01002910 */
int AEEStaticMod_New(int16 nSize, IShell *pIShell, AEEHelperFuncs *ph, IModule **ppMod, PFNMODCREATEINST pfnMC, PFNFREEMODDATA pfnMF);   /* 0x0100297C */
Graphics3D *swv_Graphics3D_New();   /* 0x010098A4 */
uint32 swvObj_AddRef(ISwerveObject *po);   /* 0x01011F8C */
int32 swvObj_QueryInterface(ISwerveObject *po, SwerveClassId cls, void **ppo);   /* 0x01011FC4 */
uint32 swvObj_Release(ISwerveObject *po);   /* 0x01012294 */
int32 swv_EngineStartup();   /* 0x010130AC */
void swv_NativeRelease(RootInterface *object);   /* 0x01019F28 */
void swv_Graphics3D_bindTarget(Graphics3D *graphics, int32 width, int32 height, int32 pitch, void *pixels, int32 x, int32 y, int32 dx, int32 dy);   /* 0x010202E4 */
uint32 ISwerve_AddRef(ISwerve *po);   /* 0x01024788 */
int ISwerve_CreateObject(ISwerve *po, SwerveClassId cls, void **ppObj);   /* 0x0102479C */
uint32 ISwerve_Release(ISwerve *po);   /* 0x01024978 */
void ISwerve_GetPixelFormat(ISwerve *po, SwervePixelFormat *pFmt);   /* 0x01024A1C */
void ISwerve_GetVersion(ISwerve *po, SwerveVersion *pVer);   /* 0x01024A68 */
void swv_EngineShutdown();   /* 0x01026380 */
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
int32 swv_Create_Graphics3D(void **ppObj);   /* 0x0102F904 */
void swv_InitVtbl_Graphics3D(void **pVtbl);   /* 0x0102FA30 */
int IGraphics3D_BindTarget(IGraphics3D *po, uint16 cx, uint16 cy, int nPitch, void *pBits, int x, int y, int dx, int dy);   /* 0x0102FF38 */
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
void swv_InitVtbl_Node(void **pVtbl);   /* 0x01034A6C */
void swv_InitVtbl_Object3D(void **pVtbl);   /* 0x0103517C */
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
int32 swv_CloseApplet();   /* 0x010398A4 */
void swv_FreeAppData(AEEApplet *applet);   /* 0x010398E8 */
EngineState *swv_GetGlobal00();   /* 0x01039910 */
ISwerve *swv_GetSwerveObject();   /* 0x01039938 */
void *helper_GetAppInstance();   /* 0x01039960 */
SwerveGlobals *swv_GetGlobals();   /* 0x01039978 */
void **swv_GetVtblCache();   /* 0x0103999C */
int swv_NewSwerve(int16 nSize, IShell *pIShell, IModule *pIModule, ISwerve **ppObj);   /* 0x01039DF4 */
int32 swv_WrapObject(RootInterface *pNative, ISwerveObject **ppOut);   /* 0x01039FB4 */
void swv_RestoreSectionCaching();   /* 0x0103AE48 */
void swv_SetSectionWriteBack(const void *address);   /* 0x0103AED8 */
void swv_SetGlobal00(uint32 value);   /* 0x0103AF88 */
int32 swv_Create_Texture2D(void **ppObj);   /* 0x0103B200 */
void swv_InitVtbl_Texture2D(void **pVtbl);   /* 0x0103B32C */
int32 swv_Create_Transform(void **ppObj);   /* 0x0103B68C */
void swv_InitVtbl_Transform(void **pVtbl);   /* 0x0103B768 */
void swv_InitVtbl_Transformable(void **pVtbl);   /* 0x0103C170 */
int32 swv_Create_TriangleStripArray(void **ppObj);   /* 0x0103C81C */
void swv_InitVtbl_TriangleStripArray(void **pVtbl);   /* 0x0103C87C */
int32 swv_Create_VertexArray(void **ppObj);   /* 0x0103C9C4 */
void swv_InitVtbl_VertexArray(void **pVtbl);   /* 0x0103CA24 */
int32 swv_Create_VertexBuffer(void **ppObj);   /* 0x0103CC48 */
void swv_InitVtbl_VertexBuffer(void **pVtbl);   /* 0x0103CEB0 */
int32 swv_Create_World(void **ppObj);   /* 0x0103D18C */
void swv_InitVtbl_World(void **pVtbl);   /* 0x0103D2C4 */

#include "hand/cleanup_holder.hpp"
#include "hand/runtime.hpp"
}   /* namespace swv */

#endif /* SWV21BREW_HPP */
