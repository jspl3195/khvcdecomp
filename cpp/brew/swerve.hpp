/*
 * swerve.hpp - the Swerve engine (swv21brew.mod) as kh.mod sees it: the class ids, errors and the ISwerve /
 * ISwerveObject / IGraphics3D interfaces of swv_types.h, and the per-class object interfaces of kh_types.h
 * (the Swerve*Vtbl tables), each an abstract class deriving from its JSR-184 parent: the vtable pointer first
 * and one slot per method in declaration order, as the engine's swv_InitVtbl_* tables lay them out.
 */

#ifndef SWERVE_HPP
#define SWERVE_HPP

#include "brew.hpp"

/* ---- class ids for ISwerve::CreateObject (and QueryInterface) -----------------------------
 * The JSR-184 classes numbered in alphabetical order from 1, with one extra class at 24.
 * Evidence: swvObj_QueryInterface (0x01011fc4) accepts, for each object type, its own id plus
 * every base-class id, and that table reproduces the JSR-184 hierarchy exactly with these
 * numbers (e.g. Mesh 16 <- MorphingMesh 17 / SkinnedMesh 22; Group 9 <- World 31; IndexBuffer
 * 11 <- TriangleStripArray 28; every node also accepts Node 18 and Transformable 27; every
 * object accepts Object3D 19). ISwerve_CreateObject (0x0102479c) refuses exactly the abstract
 * classes 11, 18, 19, 27 (and 0). kh.mod's uses agree: id 8 is bound to the screen
 * (Graphics3D.bindTarget), id 21 is passed to a pick-style call, id 26 transforms vertex data.
 */
typedef enum SwerveClassId {
    SWV_ANIMATIONCONTROLLER = 1,
    SWV_ANIMATIONTRACK      = 2,
    SWV_APPEARANCE          = 3,
    SWV_BACKGROUND          = 4,
    SWV_CAMERA              = 5,
    SWV_COMPOSITINGMODE     = 6,
    SWV_FOG                 = 7,
    SWV_GRAPHICS3D          = 8,
    SWV_GROUP               = 9,
    SWV_IMAGE2D             = 10,
    SWV_INDEXBUFFER         = 11,   /* abstract: CreateObject refuses it */
    SWV_KEYFRAMESEQUENCE    = 12,
    SWV_LIGHT               = 13,
    SWV_LOADER              = 14,
    SWV_MATERIAL            = 15,
    SWV_MESH                = 16,
    SWV_MORPHINGMESH        = 17,
    SWV_NODE                = 18,   /* abstract */
    SWV_OBJECT3D            = 19,   /* abstract; every object accepts it in QueryInterface */
    SWV_POLYGONMODE         = 20,
    SWV_RAYINTERSECTION     = 21,
    SWV_SKINNEDMESH         = 22,
    SWV_SPRITE3D            = 23,
    SWV_DEPTHIMAGE          = 24,   /* an Image2D subclass (QI accepts 10 and 24) that is not a
                                       JSR-184 class: an RGB image with a 16-bit depth plane, its
                                       depth copied into the z-buffer by the Background clear
                                       (swv_types.h DepthImage). GUESS: the name, which is not
                                       Swerve's: by the class order its real one sorts between
                                       Sprite3D and Texture2D */
    SWV_TEXTURE2D           = 25,
    SWV_TRANSFORM           = 26,
    SWV_TRANSFORMABLE       = 27,   /* abstract */
    SWV_TRIANGLESTRIPARRAY  = 28,
    SWV_VERTEXARRAY         = 29,
    SWV_VERTEXBUFFER        = 30,
    SWV_WORLD               = 31,
    SWV_EXT100              = 100,  /* Swerve extension classes (not JSR-184): a SWVARC archive */
    SWV_EXT101              = 101   /* and one entry's stream (SwvExtObject; 0x0102d8ac / 0x0102d990) */
} SwerveClassId;

/* Internal object type, returned by a native object's virtual getType (vtable +4). Values 1-22
 * are the M3G file-format object types; 25-28 are Swerve's own. Used by swv_WrapObject
 * (0x01039fb4) to pick the BREW vtable, and by swvObj_QueryInterface. */
typedef enum SwerveObjectType {
    SWVT_ANIMATIONCONTROLLER = 1,  SWVT_ANIMATIONTRACK = 2,  SWVT_APPEARANCE = 3,
    SWVT_BACKGROUND = 4,           SWVT_CAMERA = 5,          SWVT_COMPOSITINGMODE = 6,
    SWVT_FOG = 7,                  SWVT_POLYGONMODE = 8,     SWVT_GROUP = 9,
    SWVT_IMAGE2D = 10,             SWVT_TRIANGLESTRIPARRAY = 11, SWVT_LIGHT = 12,
    SWVT_MATERIAL = 13,            SWVT_MESH = 14,           SWVT_MORPHINGMESH = 15,
    SWVT_SKINNEDMESH = 16,         SWVT_TEXTURE2D = 17,      SWVT_SPRITE3D = 18,
    SWVT_KEYFRAMESEQUENCE = 19,    SWVT_VERTEXARRAY = 20,    SWVT_VERTEXBUFFER = 21,
    SWVT_WORLD = 22,
    SWVT_UNUSED23 = 23,            /* refused by QueryInterface; the procedural image */
    SWVT_DEPTHIMAGE = 24,          SWVT_GRAPHICS3D = 25,     SWVT_RAYINTERSECTION = 26,
    SWVT_TRANSFORM = 27,           SWVT_LOADER = 28
} SwerveObjectType;

/* The engine's error codes: what swv_Throw (it does not return) is given, the JSR-184 exception each
 * stands for. The listing keeps the INTEGER_MINUS_* literals the code loads; the comments name these.
 * From the methods whose checks the spec lists (JSR-184 1.1): -1301 where it throws
 * IllegalArgumentException (Group.addChild, Texture2D.setImage, ...), -1302 NullPointerException
 * (a null argument), -1300 IllegalStateException (Node.align: a node aligned to its descendant), -1101
 * IndexOutOfBoundsException (Group.getChild, Object3D.getAnimationTrack, ...), -1000
 * ArithmeticException (Node.getTransformTo: a singular transformation), -1202 the Loader's
 * IOException for data not in a valid format (the M3G record readers' range checks). */
typedef enum SwerveError {
    SWVE_ARITHMETIC           = -1000,   /* ArithmeticException */
    SWVE_BAD_FLOAT            = -1001,   /* GUESS: name; a float argument that is a denormal, an infinity
                                            or a NaN (swv_CheckFloat); JSR-184 1.1 has no such check
                                            (GUESS: an ArithmeticException to the application) */
    SWVE_INDEX_OUT_OF_BOUNDS  = -1101,   /* IndexOutOfBoundsException */
    SWVE_READER_STATE         = -1103,   /* GUESS: the M3G reader used out of order (swvM3GReader_End /
                                            _Begin); no spec method maps to it */
    SWVE_END_OF_DATA          = -1200,   /* GUESS: a read past the end of the loader's buffer
                                            (swvM3G_ReadCount, swvM3GRecord_Append); an IOException to the
                                            application */
    SWVE_BAD_LENGTH           = -1201,   /* GUESS: name; an M3G section's lengths are not consistent
                                            (swvM3GReader_Feed); an IOException to the application */
    SWVE_BAD_FILE             = -1202,   /* IOException: the M3G data is not valid */
    SWVE_ILLEGAL_STATE        = -1300,   /* IllegalStateException */
    SWVE_ILLEGAL_ARGUMENT     = -1301,   /* IllegalArgumentException */
    SWVE_NULL_POINTER         = -1302    /* NullPointerException */
} SwerveError;

/* JSR-184 AnimationTrack target properties (AnimationTrack +0x24; swvObject3D_AnimateValue, the native
 * Object3D.animate, tests CROP, MORPH_WEIGHTS and SCALE). The values: JSR-184 1.1, AnimationTrack
 * (Constant Field Values, ALPHA 256 .. VISIBILITY 276). */
typedef enum SwerveAnimTarget {
    SWV_ANIM_ALPHA = 0x100,           SWV_ANIM_AMBIENT_COLOR = 0x101,   SWV_ANIM_COLOR = 0x102,
    SWV_ANIM_CROP = 0x103,            SWV_ANIM_DENSITY = 0x104,         SWV_ANIM_DIFFUSE_COLOR = 0x105,
    SWV_ANIM_EMISSIVE_COLOR = 0x106,  SWV_ANIM_FAR_DISTANCE = 0x107,    SWV_ANIM_FIELD_OF_VIEW = 0x108,
    SWV_ANIM_INTENSITY = 0x109,       SWV_ANIM_MORPH_WEIGHTS = 0x10a,   SWV_ANIM_NEAR_DISTANCE = 0x10b,
    SWV_ANIM_ORIENTATION = 0x10c,     SWV_ANIM_PICKABILITY = 0x10d,     SWV_ANIM_SCALE = 0x10e,
    SWV_ANIM_SHININESS = 0x10f,       SWV_ANIM_SPECULAR_COLOR = 0x110,  SWV_ANIM_SPOT_ANGLE = 0x111,
    SWV_ANIM_SPOT_EXPONENT = 0x112,   SWV_ANIM_TRANSLATION = 0x113,     SWV_ANIM_VISIBILITY = 0x114
} SwerveAnimTarget;

/* The properties each class adds to those its base class can animate: its engine vtable +0x20,
 * IsAnimatable(property) (swvObject3D_IsAnimatable gives none; swvMaterial_IsAnimatable ..
 * swvSprite3D_IsAnimatable and swvCamera_IsAnimatable test their mask, then ask their base;
 * swvWorld_IsAnimatable only asks Node's). A property's bit is
 * 1 << (property - 0xff). The masks are the classes JSR-184 1.1, AnimationTrack's fields name for each
 * property (each mask, its hex value and its base class checked against them). */
#define SWV_ANIM_BIT(property)      ((uint32)1 << ((property) - 0xff))
/* 0x000300c6, Material; base Object3D */
#define SWV_ANIMATED_MATERIAL       (SWV_ANIM_BIT(SWV_ANIM_ALPHA) | \
                                     SWV_ANIM_BIT(SWV_ANIM_AMBIENT_COLOR) | \
                                     SWV_ANIM_BIT(SWV_ANIM_DIFFUSE_COLOR) | \
                                     SWV_ANIM_BIT(SWV_ANIM_EMISSIVE_COLOR) | \
                                     SWV_ANIM_BIT(SWV_ANIM_SHININESS) | \
                                     SWV_ANIM_BIT(SWV_ANIM_SPECULAR_COLOR))
/* 0x08, Texture2D; base Transformable */
#define SWV_ANIMATED_TEXTURE2D      (SWV_ANIM_BIT(SWV_ANIM_COLOR))
/* 0x1a, Background; base Object3D */
#define SWV_ANIMATED_BACKGROUND     (SWV_ANIM_BIT(SWV_ANIM_ALPHA) | SWV_ANIM_BIT(SWV_ANIM_COLOR) | \
                                     SWV_ANIM_BIT(SWV_ANIM_CROP))
/* 0x800, MorphingMesh; base Node */
#define SWV_ANIMATED_MORPHINGMESH   (SWV_ANIM_BIT(SWV_ANIM_MORPH_WEIGHTS))
/* 0x0a, VertexBuffer; base Object3D */
#define SWV_ANIMATED_VERTEXBUFFER   (SWV_ANIM_BIT(SWV_ANIM_ALPHA) | SWV_ANIM_BIT(SWV_ANIM_COLOR))
/* 0x0010a000, Transformable; base Object3D */
#define SWV_ANIMATED_TRANSFORMABLE  (SWV_ANIM_BIT(SWV_ANIM_ORIENTATION) | SWV_ANIM_BIT(SWV_ANIM_SCALE) | \
                                     SWV_ANIM_BIT(SWV_ANIM_TRANSLATION))
/* 0x00001128, Fog; base Object3D */
#define SWV_ANIMATED_FOG            (SWV_ANIM_BIT(SWV_ANIM_COLOR) | SWV_ANIM_BIT(SWV_ANIM_DENSITY) | \
                                     SWV_ANIM_BIT(SWV_ANIM_FAR_DISTANCE) | \
                                     SWV_ANIM_BIT(SWV_ANIM_NEAR_DISTANCE))
/* 0x00204002, Node; base Transformable */
#define SWV_ANIMATED_NODE           (SWV_ANIM_BIT(SWV_ANIM_ALPHA) | SWV_ANIM_BIT(SWV_ANIM_PICKABILITY) | \
                                     SWV_ANIM_BIT(SWV_ANIM_VISIBILITY))
/* 0x000c0408, Light; base Node */
#define SWV_ANIMATED_LIGHT          (SWV_ANIM_BIT(SWV_ANIM_COLOR) | SWV_ANIM_BIT(SWV_ANIM_INTENSITY) | \
                                     SWV_ANIM_BIT(SWV_ANIM_SPOT_ANGLE) | \
                                     SWV_ANIM_BIT(SWV_ANIM_SPOT_EXPONENT))
#define SWV_ANIMATED_SPRITE3D       (SWV_ANIM_BIT(SWV_ANIM_CROP))   /* 0x10, Sprite3D; base Node */
/* 0x00001300, Camera; base Node (swvCamera_IsAnimatable, hand-written: no Ghidra function) */
#define SWV_ANIMATED_CAMERA         (SWV_ANIM_BIT(SWV_ANIM_FAR_DISTANCE) | \
                                     SWV_ANIM_BIT(SWV_ANIM_FIELD_OF_VIEW) | \
                                     SWV_ANIM_BIT(SWV_ANIM_NEAR_DISTANCE))

/* JSR-184 Image2D formats (Image2D +0x40; swvImage2D_BytesPerPixel). The values are JSR-184's. */
typedef enum SwerveImageFormat {
    SWV_IMAGE_ALPHA = 0x60,           SWV_IMAGE_LUMINANCE = 0x61,       SWV_IMAGE_LUMINANCE_ALPHA = 0x62,
    SWV_IMAGE_RGB = 0x63,             SWV_IMAGE_RGBA = 0x64
} SwerveImageFormat;

/* ISwerve::GetVersion output. 0x01024a68 writes {2, 1, 0, 0x16c, 1} = 2.1.0.364, the version in
   swv21brew's MIF (dumps/mif_dump/14957.txt). GUESS: meaning of the last word. */
typedef struct SwerveVersion {
    uint32 major;      /* 2 */
    uint32 minor;      /* 1 */
    uint32 micro;      /* 0 */
    uint32 build;      /* 364 */
    uint32 field_10;   /* 1 */
} SwerveVersion;

/* ISwerve::GetPixelFormat output: what 0x01024a1c writes - an RGB565 descriptor. */
typedef struct SwervePixelFormat {
    uint32 nBitsPerPixel;  /* 16 */
    uint32 maskR;          /* 0xF800 */
    uint32 maskG;          /* 0x07E0 */
    uint32 maskB;          /* 0x001F */
    uint32 shiftR;         /* 11 */
    uint32 shiftG;         /* 5 */
    uint32 shiftB;         /* 0 */
    uint32 bitsR;          /* 5 */
    uint32 bitsG;          /* 6 */
    uint32 bitsB;          /* 5 */
} SwervePixelFormat;

/* ---- ISwerve: the object returned for AEECLSID_SWERVE ------------------------------------ */
typedef struct ISwerve ISwerve;
struct ISwerve {

    /* 0 +0x00 */ virtual uint32 AddRef() = 0;                                        /* 0x01024788 */
    /* 1 +0x04 */ virtual uint32 Release() = 0;                                       /* 0x01024978 */
    /* 2 +0x08 */ virtual void GetVersion(SwerveVersion *pVer) = 0;               /* 0x01024a68 */
    /* 3 +0x0c */ virtual void GetPixelFormat(SwervePixelFormat *pFmt) = 0;       /* 0x01024a1c */
    /* 4 +0x10 */ virtual int CreateObject(SwerveClassId cls, void **ppObj) = 0; /* 0x0102479c:
                         NULL ppObj -> EBADPARM (14); unknown/abstract class -> *ppObj = 0 */

    uint32   m_nRefs;        /* +0x04 */
    IShell  *m_pIShell;      /* +0x08 AddRef'd by swv_NewSwerve */
    IModule *m_pIModule;     /* +0x0c AddRef'd by swv_NewSwerve */
};

/* ---- generic Swerve object interface (every CreateObject result) --------------------------
 * The BREW-facing object is a small wrapper {vtbl, native object, refs} built by swv_WrapObject
 * (0x01039fb4). Slots 0-2 are shared by all classes; slots from 3 on are per class, filled at
 * run time by a per-type vtable builder (swv_InitVtbl_<Class>) and cached in the globals. */
typedef struct ISwerveObject ISwerveObject;
struct ISwerveObject {

    /* 0 +0x00 */ virtual uint32 AddRef() = 0;                                   /* 0x01011f8c */
    /* 1 +0x04 */ virtual uint32 Release() = 0;                                  /* 0x01012294 */
    /* 2 +0x08 */ virtual int QueryInterface(SwerveClassId cls, void **ppo) = 0; /* 0x01011fc4:
                         3 if the object is not of class cls or a subclass of it */

    void   *pNative;               /* +0x04 engine-side object (C++-style, vtable with getType at +4) */
    uint32  m_nRefs;               /* +0x08 */
};

/* Graphics3D interface (class 8). 23 slots (0x5c bytes, swv_InitVtbl_Graphics3D 0x0102fa30).
 * Slots not yet analysed are generic. */
typedef struct IGraphics3D IGraphics3D;
struct IGraphics3D {

    /*  0 +0x00 */ virtual uint32 AddRef() = 0;
    /*  1 +0x04 */ virtual uint32 Release() = 0;
    /*  2 +0x08 */ virtual int QueryInterface(SwerveClassId cls, void **ppo) = 0;
    /*  3 +0x0c */ virtual void GetTargetWidth(int32 *pWidth) = 0;
                   /* 0x0102FA18 swvGraphics3D_GetTargetWidth (GUESS: a Swerve extension,
                      no JSR-184 1.1 method): the clipped target's width (+0x3c) */
    /*  4 +0x10 */ virtual void GetTargetHeight(int32 *pHeight) = 0;
                   /* 0x0102F9D0 swvGraphics3D_GetTargetHeight (GUESS: a Swerve extension,
                      no JSR-184 1.1 method): the clipped target's height (+0x40) */
    /*  5 +0x14 */ virtual void GetTargetPitch(int32 *pPitch) = 0;
                   /* 0x0102F9E8 swvGraphics3D_GetTargetPitch (GUESS: a Swerve extension,
                      no JSR-184 1.1 method): the target's row stride in bytes (+0x1c) */
    /*  6 +0x18 */ virtual void GetTargetPixels(uint16 **ppPixels) = 0;
                   /* 0x0102FA00 swvGraphics3D_GetTargetPixels (GUESS: a Swerve extension,
                      no JSR-184 1.1 method): the clipped target's first pixel (+0x44; RGB565) or NULL */
    /*  7 +0x1c */ virtual int32 BindBitmap(int32 width, int32 height, int32 pitch, void *pixels) = 0;
    /*  8 +0x20 */ virtual int BindTarget(uint16 cx, uint16 cy, int nPitch, void *pBits, int x, int y, int dx, int dy) = 0;
                   /* 0x0102ff38 -> native 0x010202e4. GUESS: name (JSR-184 1.1, Graphics3D.bindTarget,
                      for a raw bitmap: the viewport clamped to 1 .. 1024 instead of -1301, no -1300
                      for a bound target; see swv_Graphics3D_bindTarget); kh.mod passes the screen
                      IDIB's cx, cy, nPitch, pBmp and its view rect */
    /*  9 +0x24 */ virtual int32 BindImage(ISwerveObject *image) = 0;
    /* 10 +0x28 */ virtual void SetTargetPixels(uint16 *pixels) = 0;
                   /* 0x01030210 swvGraphics3D_SetTargetPixels (GUESS: a Swerve extension, no JSR-184
                      method): the target's pixels, +0x20; r0 left junk */
    /* 11 +0x2c */ virtual int32 SetTargetHints(int32 depthBuffer, int32 hints) = 0;
    /* 12 +0x30 */ virtual int SetViewport(int32 x, int32 y, int32 width, int32 height) = 0;
                   /* 0x01030198 swvGraphics3D_SetViewport (JSR-184 1.1, Graphics3D.setViewport):
                      -1301 unless width and height are 1 .. 1024 */
    /* 13 +0x34 */ virtual int32 SetDepthRange(uint32 depthNear, uint32 depthFar) = 0;
    /* 14 +0x38 */ virtual int32 Clear(ISwerveObject *background) = 0;
    /* 15 +0x3c */ virtual int32 RenderSubmesh(ISwerveObject *vertices, ISwerveObject *triangles, ISwerveObject *appearance, ISwerveObject *transform, int32 scope) = 0;
    /* 16 +0x40 */ virtual int32 RenderNode(ISwerveObject *node, ISwerveObject *transform) = 0;
    /* 17 +0x44 */ virtual int Render(...) = 0;
                   /* 0x0102FCF8 swvGraphics3D_RenderWorld (JSR-184 1.1, Graphics3D.render(World));
                      kh_mod.c calls it by this name */
    /* 18 +0x48 */ virtual int32 SetCamera(ISwerveObject *camera, ISwerveObject *transform) = 0;
    /* 19 +0x4c */ virtual int32 SetLight(int32 index, ISwerveObject *light, ISwerveObject *transform) = 0;
    /* 20 +0x50 */ virtual int32 AddLight(ISwerveObject *light, ISwerveObject *transform, int32 *pIndex) = 0;
    /* 21 +0x54 */ virtual int32 ResetLights() = 0;
    /* 22 +0x58 */ virtual int GetProperty(uint32 index, int32 *pValue) = 0;
                   /* 0x0102f960 swvGraphics3D_GetProperty. GUESS: name (JSR-184
                      Graphics3D.getProperties, by index): -1301 above 11, else the value of
                      swvGraphics3D_Property: 0 - 3 false, 4 - 5 true, 6 256, 7 - 9 1024, 10 - 11 2
                      (GUESS the property names: 1.1's keys less maxViewportWidth / Height, so 6
                      maxLights, 7 - 9 the largest viewport, texture and sprite crop; kh.mod does not
                      call it) */
};

struct SwerveGlobals;   /* the engine's globals (swv21brew.h); kh.mod only keeps the pointer */
typedef IGraphics3D ISwerveTarget;   /* the name kh_mod.c uses for the Graphics3D interface (kh_types.h) */

/* ---- The Swerve object classes (one abstract class per Swerve*Vtbl table of kh_types.h; slots 0-2, AddRef,
 * Release and QueryInterface, are the shared ISwerveObjectVtbl). Each slot is listed with the swv21brew
 * function its swv_InitVtbl_* puts there. Named slots: GUESS names, the JSR-184 methods they implement
 * (from what the function does and how kh.mod calls it); slotN: not identified. */

/* every object class (swv_InitVtbl_Object3D fills them) */
struct ISwerveObject3D : public ISwerveObject {
    virtual void GetUserId(int32 *pUserId) = 0;                 /* +0x0c slot 3, 0x010350fc */
    virtual int32 SetUserId(int32 userId) = 0;                  /* +0x10 slot 4, 0x01035304 */
    virtual void GetAnimationTrackCount(int32 *pCount) = 0;     /* +0x14 slot 5, 0x01034f74 */
    virtual int32 GetAnimationTrack(int32 index,ISwerveObject **ppo) = 0;
                                                                         /* +0x18 slot 6, 0x01034f00 */
    virtual int32 AddAnimationTrack(ISwerveObject *track) = 0;  /* +0x1c slot 7, 0x01034d24 */
    virtual int32 RemoveAnimationTrack(ISwerveObject *track) = 0; /* +0x20 slot 8, 0x01035270 */
    virtual int32 Animate(int32 worldTime,int32 *pResult) = 0;  /* +0x24 slot 9, 0x01034da8 */
    virtual int32 Find(int32 userId,ISwerveObject **ppo) = 0;   /* +0x28 slot 10, 0x01034e8c */
    virtual int32 GetReferences(uint32 max,ISwerveObject **refs,uint32 *pCount) = 0;
                                                                         /* +0x2c slot 11, 0x01034f94 */
    virtual int32 GetUserParameter(int32 id,int32 size,void *buffer,int32 *pLength) = 0;
                                                                         /* +0x30 slot 12, 0x01035114 */
    virtual int32 SetUserParameter(int32 id,int32 length,const void *data) = 0;
                                                                         /* +0x34 slot 13, 0x01035318 */
    virtual void ClearUserParameters() = 0;                      /* +0x38 slot 14, 0x010352f4 */
    virtual void GetUserParameterId(int32 index,int32 *pId) = 0;
                                                                         /* +0x3c slot 15, 0x01035134 */
    virtual int32 GetUserParameterAt(int32 index,int32 size,void *buffer,int32 *pLength) = 0;
                                                                         /* +0x40 slot 16, 0x0103515c */
    virtual int32 Duplicate(void *ppo) = 0;                     /* +0x44 slot 17, 0x01034e14 */
};

/* Transformable: Node and Texture2D (swv_InitVtbl_Transformable) */
struct ISwerveTransformable : public ISwerveObject3D {
    virtual void GetTranslation(void *xyz) = 0;                 /* +0x48 slot 18, 0x0103c118 */
    virtual int32 SetTranslation(void *xyz) = 0;                /* +0x4c slot 19, 0x0103c6ec */
    virtual void GetScale(void *xyz) = 0;                       /* +0x50 slot 20, 0x0103c03c */
    virtual int32 SetScale(void *xyz) = 0;                      /* +0x54 slot 21, 0x0103c5e8 */
    virtual void GetOrientation(void *angleAxis) = 0;           /* +0x58 slot 22, 0x0103bfac */
    virtual int32 SetOrientation(void *angleAxis) = 0;          /* +0x5c slot 23, 0x0103c4e8 */
    virtual int32 Translate(void *xyz) = 0;                     /* +0x60 slot 24, 0x0103c784 */
    virtual int32 Scale(void *xyz) = 0;                         /* +0x64 slot 25, 0x0103c450 */
    virtual int32 PreRotate(void *angleAxis) = 0;               /* +0x68 slot 26, 0x0103c350 */
    virtual int32 PostRotate(void *angleAxis) = 0;              /* +0x6c slot 27, 0x0103c250 */
    virtual int32 GetTransform(ISwerveObject *transform) = 0;   /* +0x70 slot 28, 0x0103c094 */
    virtual int32 GetCompositeTransform(ISwerveObject *transform) = 0;
                                                                         /* +0x74 slot 29, 0x0103bf28 */
    virtual int32 SetTransform(ISwerveObject *transform) = 0;   /* +0x78 slot 30, 0x0103c680 */
};

/* Texture2D: its constructor and JSR-184 1.1's methods but getLevelFilter / getImageFilter (M3G 1.1) */
struct ISwerveTexture2D : public ISwerveTransformable {
    virtual int32 Init(ISwerveObject *image) = 0;               /* +0x7c slot 31, 0x0103b3ec */
    virtual int32 GetImage(ISwerveObject **ppo) = 0;            /* +0x80 slot 32, 0x0103b290 */
    virtual int32 SetImage(ISwerveObject *image) = 0;           /* +0x84 slot 33, 0x0103b57c */
    virtual void GetBlending(int32 *pFunc) = 0;                 /* +0x88 slot 34, 0x0103b278 */
    virtual int32 SetBlending(int32 func) = 0;                  /* +0x8c slot 35, 0x0103b480 */
    virtual void GetBlendColor(uint32 *pRGB) = 0;               /* +0x90 slot 36, 0x0103b260 */
    virtual void SetBlendColor(uint32 RGB) = 0;                 /* +0x94 slot 37, 0x0103b46c */
    virtual void GetWrappingS(int32 *pWrapS) = 0;               /* +0x98 slot 38, 0x0103b2fc */
    virtual void GetWrappingT(int32 *pWrapT) = 0;               /* +0x9c slot 39, 0x0103b314 */
    virtual int32 SetWrapping(int32 wrapS,int32 wrapT) = 0;     /* +0xa0 slot 40, 0x0103b600 */
    virtual int32 SetFiltering(int32 levelFilter,int32 imageFilter) = 0;
                                                                         /* +0xa4 slot 41, 0x0103b4f0 */
};

/* Node: Group, World, Mesh, Camera, Light, Sprite3D (swv_InitVtbl_Node) */
struct ISwerveNode : public ISwerveTransformable {
    virtual int32 GetParent(void *ppo) = 0;                     /* +0x7c slot 31, 0x01034934 */
    virtual void GetAlphaFactor(uint32 *pAlpha) = 0;            /* +0x80 slot 32, 0x0103491c */
    virtual int32 SetAlphaFactor(float alpha) = 0;             /* +0x84 slot 33, 0x01034c3c */
    virtual void IsRenderingEnabled(void *pEnabled) = 0;        /* +0x88 slot 34, 0x01034b5c */
    virtual void SetRenderingEnable(int32 enable) = 0;          /* +0x8c slot 35, 0x01034cf0 */
    virtual void IsPickingEnabled(void *pEnabled) = 0;          /* +0x90 slot 36, 0x01034b3c */
    virtual void SetPickingEnable(int32 enable) = 0;            /* +0x94 slot 37, 0x01034cd8 */
    virtual void GetScope(int32 *pScope) = 0;                   /* +0x98 slot 38, 0x010349a0 */
    virtual void SetScope(int32 scope) = 0;                     /* +0x9c slot 39, 0x01034d08 */
    virtual int32 GetTransformTo(void *target,void *transform,void *pResult) = 0;
                                                                         /* +0xa0 slot 40, 0x010349b8 */
    virtual int32 SetAlignment(void *zReference,int32 zTarget,void *yReference,int32 yTarget) = 0;
                                                                         /* +0xa4 slot 41, 0x01034b78 */
    virtual int32 Align(void *reference) = 0;                   /* +0xa8 slot 42, 0x010348b0 */
};

/* Group and World */
struct ISwerveGroup : public ISwerveNode {
    virtual void GetChildCount(int32 *pCount) = 0;              /* +0xac slot 43, 0x01030360 */
    virtual int32 GetChild(int32 index,ISwerveObject **ppo) = 0; /* +0xb0 slot 44, 0x010302ec */
    virtual int32 AddChild(void *child) = 0;                    /* +0xb4 slot 45, 0x01030220 */
    virtual int32 RemoveChild(void *child) = 0;                 /* +0xb8 slot 46, 0x010305b8 */
    virtual int32 Pick(int32 scope,void *origin,void *direction,void *ray,void *pHit) = 0;
                                                                         /* +0xbc slot 47, 0x010304c0 */
    virtual int32 PickCamera(int32 scope,uint32 x,uint32 y,void *camera,void *ray,void *pHit) = 0;
                                                                         /* +0xc0 slot 48, 0x010303f0 */
};

/* World */
struct ISwerveWorld : public ISwerveGroup {
    virtual int32 GetActiveCamera(void *ppo) = 0;               /* +0xc4 slot 49, 0x0103d1ec */
    virtual int32 SetActiveCamera(void *camera) = 0;            /* +0xc8 slot 50, 0x0103d314 */
    virtual int32 GetBackground(void *ppo) = 0;                 /* +0xcc slot 51, 0x0103d258 */
    virtual int32 SetBackground(void *background) = 0;          /* +0xd0 slot 52, 0x0103d398 */
};

/* Mesh, SkinnedMesh, MorphingMesh */
struct ISwerveMesh : public ISwerveNode {
    virtual int32 Init(ISwerveObject *vertexBuffer,uint32 submeshCount,const void *indexBuffers,uint32 appearanceCount,const void *appearances) = 0;
                                                                         /* +0xac slot 43, 0x01033ec4 */
    virtual int32 InitSingle(ISwerveObject *vertexBuffer,ISwerveObject *indexBuffer,ISwerveObject *appearance) = 0;                      /* +0xb0 slot 44, 0x010340d0 */
    virtual int32 GetSubmeshCount(void *pCount) = 0;            /* +0xb4 slot 45, 0x01033db4 */
    virtual int32 GetVertexBuffer(void *ppo) = 0;               /* +0xb8 slot 46, 0x01033dcc */
    virtual int32 GetIndexBuffer(int32 index,void *ppo) = 0;    /* +0xbc slot 47, 0x01033d40 */
    virtual int32 GetAppearance(int32 index,void *ppo) = 0;     /* +0xc0 slot 48, 0x01033ccc */
    virtual int32 SetAppearance(int32 index,void *appearance) = 0; /* +0xc4 slot 49, 0x0103418c */
};

/* SkinnedMesh */
struct ISwerveSkinnedMesh : public ISwerveMesh {
    virtual int32 Init(ISwerveObject *vertexBuffer,uint32 submeshCount,const void *indexBuffers,uint32 appearanceCount,const void *appearances,ISwerveObject *skeleton) = 0;                              /* +0xc8 slot 50, 0x01038934 */
    virtual int32 InitSingle(ISwerveObject *vertexBuffer,ISwerveObject *indexBuffer,ISwerveObject *appearance,ISwerveObject *skeleton) = 0;
                                                                         /* +0xcc slot 51, 0x01038b54 */
    virtual int32 GetSkeleton(ISwerveObject **ppo) = 0;         /* +0xd0 slot 52, 0x01038878 */
    virtual int32 AddTransform(ISwerveObject *bone,int32 weight,int32 firstVertex,int32 numVertices) = 0;                            /* +0xd4 slot 53, 0x01038794 */
};

/* Camera */
struct ISwerveCamera : public ISwerveNode {
    virtual int32 GetProjection(int32 size,void *params,void *pType) = 0;
                                                                         /* +0xac slot 43, 0x0102e06c */
    virtual int32 GetProjectionTransform(ISwerveObject *transform,int32 *pType) = 0;
                                                                         /* +0xb0 slot 44, 0x0102e0dc */
    virtual int32 SetGeneric(ISwerveObject *transform) = 0;     /* +0xb4 slot 45, 0x0102e1b0 */
    virtual int32 SetParallel(uint32 height,uint32 aspect,uint32 nearZ,uint32 farZ) = 0;
                                                                         /* +0xb8 slot 46, 0x0102e234 */
    virtual int32 SetPerspective(float fovy,float aspect,float nearZ,float farZ) = 0;
                                                                         /* +0xbc slot 47, 0x0102e318 */
};

/* Sprite3D: JSR-184 1.1's eleven methods and its constructor */
struct ISwerveSprite3D : public ISwerveNode {
    virtual int32 Init(int32 scaled,ISwerveObject *image,ISwerveObject *appearance) = 0;
                                                                         /* +0xac slot 43, 0x01038e84 */
    virtual int32 GetAppearance(ISwerveObject **ppo) = 0;       /* +0xb0 slot 44, 0x01038c8c */
    virtual void SetAppearance(ISwerveObject *appearance) = 0;  /* +0xb4 slot 45, 0x01038f50 */
    virtual int32 GetImage(ISwerveObject **ppo) = 0;            /* +0xb8 slot 46, 0x01038d58 */
    virtual int32 SetImage(ISwerveObject *image) = 0;           /* +0xbc slot 47, 0x01038fe8 */
    virtual void GetCropHeight(int32 *pHeight) = 0;             /* +0xc0 slot 48, 0x01038cf8 */
    virtual void GetCropWidth(int32 *pWidth) = 0;               /* +0xc4 slot 49, 0x01038d10 */
    virtual void GetCropX(int32 *pX) = 0;                       /* +0xc8 slot 50, 0x01038d28 */
    virtual void GetCropY(int32 *pY) = 0;                       /* +0xcc slot 51, 0x01038d40 */
    virtual void IsScaled(uint8 *pScaled) = 0;                  /* +0xd0 slot 52, 0x01038f38 */
    virtual int32 SetCrop(int32 x,int32 y,int32 width,int32 height) = 0;
                                                                         /* +0xd4 slot 53, 0x01038f70 */
};

/* Background: JSR-184 1.1's sixteen methods */
struct ISwerveBackground : public ISwerveObject3D {
    virtual void GetColor(uint32 *pColor) = 0;                  /* +0x48 slot 18, 0x0102dadc */
    virtual void SetColor(uint32 argb) = 0;                     /* +0x4c slot 19, 0x0102dd80 */
    virtual int32 GetImage(ISwerveObject **ppImage) = 0;        /* +0x50 slot 20, 0x0102dba4 */
    virtual int32 SetImage(ISwerveObject *pImage) = 0;          /* +0x54 slot 21, 0x0102de80 */
    virtual void GetImageModeX(int32 *pMode) = 0;               /* +0x58 slot 22, 0x0102dc10 */
    virtual void GetImageModeY(int32 *pMode) = 0;               /* +0x5c slot 23, 0x0102dc28 */
    virtual void GetCropX(int32 *pCropX) = 0;                   /* +0x60 slot 24, 0x0102db4c */
    virtual void GetCropY(int32 *pCropY) = 0;                   /* +0x64 slot 25, 0x0102db78 */
    virtual void GetCropWidth(int32 *pCropWidth) = 0;           /* +0x68 slot 26, 0x0102db20 */
    virtual void GetCropHeight(int32 *pCropHeight) = 0;         /* +0x6c slot 27, 0x0102daf4 */
    virtual void IsColorClearEnabled(uint8 *pEnabled) = 0;      /* +0x70 slot 28, 0x0102dd50 */
    virtual void SetColorClearEnable(int32 enable) = 0;         /* +0x74 slot 29, 0x0102dd94 */
    virtual void IsDepthClearEnabled(uint8 *pEnabled) = 0;      /* +0x78 slot 30, 0x0102dd68 */
    virtual void SetDepthClearEnable(int32 enable) = 0;         /* +0x7c slot 31, 0x0102de64 */
    virtual int32 SetImageMode(int32 modeX,int32 modeY) = 0;    /* +0x80 slot 32, 0x0102deec */
    virtual int32 SetCrop(int32 cropX,int32 cropY,int32 width,int32 height) = 0;
                                                                         /* +0x84 slot 33, 0x0102ddb0 */
};

/* Appearance: JSR-184 1.1's twelve methods, each getter then its setter */
struct ISwerveAppearance : public ISwerveObject3D {
    virtual void GetLayer(int32 *pLayer) = 0;                   /* +0x48 slot 18, 0x0102d504 */
    virtual int32 SetLayer(int32 layer) = 0;                    /* +0x4c slot 19, 0x0102d788 */
    virtual int32 GetMaterial(void *ppo) = 0;                   /* +0x50 slot 20, 0x0102d51c */
    virtual void SetMaterial(ISwerveObject *pMaterial) = 0;     /* +0x54 slot 21, 0x0102d7f8 */
    virtual int32 GetFog(ISwerveObject **ppFog) = 0;            /* +0x58 slot 22, 0x0102d498 */
    virtual void SetFog(ISwerveObject *pFog) = 0;               /* +0x5c slot 23, 0x0102d768 */
    virtual int32 GetCompositingMode(ISwerveObject **ppCompositingMode) = 0;
                                                                         /* +0x60 slot 24, 0x0102d42c */
    virtual void SetCompositingMode(ISwerveObject *pCompositingMode) = 0;
                                                                         /* +0x64 slot 25, 0x0102d748 */
    virtual int32 GetPolygonMode(ISwerveObject **ppPolygonMode) = 0;
                                                                         /* +0x68 slot 26, 0x0102d588 */
    virtual void SetPolygonMode(ISwerveObject *pPolygonMode) = 0;
                                                                         /* +0x6c slot 27, 0x0102d818 */
    virtual int32 GetTexture(uint32 index,ISwerveObject **ppTexture) = 0;
                                                                         /* +0x70 slot 28, 0x0102d5f4 */
    virtual int32 SetTexture(uint32 index,ISwerveObject *pTexture) = 0;
                                                                         /* +0x74 slot 29, 0x0102d838 */
};

/* CompositingMode: JSR-184 1.1's fifteen methods (the game does not call them) */
struct ISwerveCompositingMode : public ISwerveObject3D {
    virtual void GetAlphaThreshold(uint32 *pThreshold) = 0;     /* +0x48 slot 18, 0x0102e4ac */
    virtual int32 SetAlphaThreshold(uint32 threshold) = 0;      /* +0x4c slot 19, 0x0102e66c */
    virtual void GetBlending(int32 *pMode) = 0;                 /* +0x50 slot 20, 0x0102e4c4 */
    virtual int32 SetBlending(int32 blending) = 0;              /* +0x54 slot 21, 0x0102e724 */
    virtual void IsColorWriteEnabled(uint8 *pEnabled) = 0;      /* +0x58 slot 22, 0x0102e624 */
    virtual void SetColorWriteEnable(int32 enable) = 0;         /* +0x5c slot 23, 0x0102e794 */
    virtual void IsAlphaWriteEnabled(uint8 *pEnabled) = 0;      /* +0x60 slot 24, 0x0102e60c */
    virtual void SetAlphaWriteEnable(int32 enable) = 0;         /* +0x64 slot 25, 0x0102e708 */
    virtual void IsDepthWriteEnabled(uint8 *pEnabled) = 0;      /* +0x68 slot 26, 0x0102e654 */
    virtual void SetDepthWriteEnable(int32 enable) = 0;         /* +0x6c slot 27, 0x0102e844 */
    virtual void IsDepthTestEnabled(uint8 *pEnabled) = 0;       /* +0x70 slot 28, 0x0102e63c */
    virtual void SetDepthTestEnable(int32 enable) = 0;          /* +0x74 slot 29, 0x0102e828 */
    virtual void GetDepthOffsetFactor(uint32 *pFactor) = 0;     /* +0x78 slot 30, 0x0102e4dc */
    virtual void GetDepthOffsetUnits(uint32 *pUnits) = 0;       /* +0x7c slot 31, 0x0102e4f4 */
    virtual int32 SetDepthOffset(uint32 factor,uint32 units) = 0;
                                                                         /* +0x80 slot 32, 0x0102e7b0 */
};

/* Material (target: AMBIENT 0x400, DIFFUSE 0x800, EMISSIVE 0x1000, SPECULAR 0x2000) */
struct ISwerveMaterial : public ISwerveObject3D {
    virtual void GetShininess(uint32 *pShininess) = 0;          /* +0x48 slot 18, 0x01033aac */
    virtual int32 SetShininess(uint32 shininess) = 0;           /* +0x4c slot 19, 0x01033bb4 */
    virtual void IsVertexColorTrackingEnabled(uint8 *pEnabled) = 0;
                                                                         /* +0x50 slot 20, 0x01033b34 */
    virtual void SetVertexColorTrackingEnable(int32 enable) = 0;
                                                                         /* +0x54 slot 21, 0x01033c50 */
    virtual int32 GetColor(int32 target,void *pColor) = 0;      /* +0x58 slot 22, 0x01033a24 */
    virtual int32 SetColor(int32 target,uint32 argb) = 0;       /* +0x5c slot 23, 0x01033b4c */
};

struct ISwervePolygonMode : public ISwerveObject3D {
    virtual void GetCulling(int32 *pCulling) = 0;               /* +0x48 slot 18, 0x01037fa0 */
    virtual int32 SetCulling(int32 culling) = 0;                /* +0x4c slot 19, 0x010380d0 */
    virtual void GetShading(int32 *pShading) = 0;               /* +0x50 slot 20, 0x01037fc0 */
    virtual int32 SetShading(int32 shading) = 0;                /* +0x54 slot 21, 0x01038178 */
    virtual void GetWinding(int32 *pWinding) = 0;               /* +0x58 slot 22, 0x01037fe0 */
    virtual int32 SetWinding(int32 winding) = 0;                /* +0x5c slot 23, 0x01038208 */
    virtual void SetLocalCameraLightingEnable(int32 enable) = 0;
                                                                         /* +0x60 slot 24, 0x01038148 */
    virtual void SetPerspectiveCorrectionEnable(int32 enable) = 0;
                                                                         /* +0x64 slot 25, 0x01038160 */
    virtual void IsTwoSidedLightingEnabled(uint8 *pEnabled) = 0; /* +0x68 slot 26, 0x010380b0 */
    virtual void SetTwoSidedLightingEnable(int32 enable) = 0;   /* +0x6c slot 27, 0x010381f0 */
};

/* VertexBuffer: the eleven methods of JSR-184 1.1 VertexBuffer, as get / set pairs (all checked) */
struct ISwerveVertexBuffer : public ISwerveObject3D {
    /* slots 18 - 21: the colours / normals names corrected (were swapped): slot 19's native
       swvVertexBuffer_SetNormalsValue enforces JSR-184 1.1 VertexBuffer.setNormals' rule (+0x28), slot
       21's swvVertexBuffer_SetColorsValue setColors' (+0x2c) */
    virtual int32 GetNormals(ISwerveObject **ppo) = 0;          /* +0x48 slot 18, 0x0103cd2c */
    virtual int32 SetNormals(ISwerveObject *normals) = 0;       /* +0x4c slot 19, 0x0103cff0 */
    virtual int32 GetColors(ISwerveObject **ppo) = 0;           /* +0x50 slot 20, 0x0103cca8 */
    virtual int32 SetColors(ISwerveObject *colors) = 0;         /* +0x54 slot 21, 0x0103cf70 */
    virtual void GetDefaultColor(uint32 *pArgb) = 0;            /* +0x58 slot 22, 0x0103cd14 */
    virtual void SetDefaultColor(uint32 argb) = 0;              /* +0x5c slot 23, 0x0103cfdc */
    virtual int32 GetVertexCount(void *pCount) = 0;             /* +0x60 slot 24, 0x0103ce98 */
    virtual int32 GetPositions(int32 size,void *scaleBias,void *ppo) = 0;
                                                                         /* +0x64 slot 25, 0x0103cd98 */
    virtual int32 SetPositions() = 0;                                             /* +0x68 slot 26, 0x0103d05c */
    virtual int32 GetTexCoords() = 0;                                             /* +0x6c slot 27, 0x0103ce14 */
    virtual int32 SetTexCoords() = 0;                                             /* +0x70 slot 28, 0x0103d0f0 */
};

/* TriangleStripArray (IndexBuffer adds no slots) */
struct ISwerveTriangleStripArray : public ISwerveObject3D {
    virtual int32 InitImplicit(int32 firstIndex,int32 stripCount,const int32 *stripLengths) = 0;
                                                                         /* +0x48 slot 18, 0x0103c944 */
    virtual int32 InitExplicit(int32 indexCount,const int32 *indices,int32 stripCount,const int32 *stripLengths) = 0;                    /* +0x4c slot 19, 0x0103c8ac */
};

/* AnimationTrack: JSR-184 1.1's constructor checks (Init) and four methods */
struct ISwerveAnimationTrack : public ISwerveObject3D {
    virtual int32 Init(ISwerveObject *pSequence,int32 property) = 0;
                                                                         /* +0x48 slot 18, 0x0102d310 */
    virtual int32 GetController(ISwerveObject **ppo) = 0;       /* +0x4c slot 19, 0x0102d1c0 */
    virtual void SetController(ISwerveObject *pController) = 0;  /* +0x50 slot 20, 0x0102d3ac */
    virtual int32 GetKeyframeSequence(ISwerveObject **ppo) = 0; /* +0x54 slot 21, 0x0102d22c */
    virtual void GetTargetProperty(int32 *pProperty) = 0;       /* +0x58 slot 22, 0x0102d298 */
};

/* KeyframeSequence */
struct ISwerveKeyframeSequence : public ISwerveObject3D {
    virtual int32 Init(int32 keyframeCount,int32 componentCount,int32 interpolation) = 0;
                                                                         /* +0x48 slot 18, 0x01032b70 */
    virtual void GetDuration(int32 *pDuration) = 0;             /* +0x4c slot 19, 0x01032ac0 */
    virtual int32 SetDuration(int32 duration) = 0;              /* +0x50 slot 20, 0x01032c10 */
    virtual void GetRepeatMode(int32 *pMode) = 0;               /* +0x54 slot 21, 0x01032ad8 */
    virtual int32 SetRepeatMode(int32 mode) = 0;                /* +0x58 slot 22, 0x01032d20 */
    virtual int32 SetKeyframe(int32 index,int32 time,int32 valueLength,const uint32 *value) = 0;
                                                                         /* +0x5c slot 23, 0x01032c84 */
    virtual int32 SetValidRange(int32 first,int32 last) = 0;    /* +0x60 slot 24, 0x01032d90 */
};

struct ISwerveAnimationController : public ISwerveObject3D {
    virtual void GetWeight(uint32 *pWeight) = 0;                /* +0x48 slot 18, 0x0102cecc */
    virtual int32 SetWeight(uint32 weight) = 0;                 /* +0x4c slot 19, 0x0102d0d4 */
    virtual void GetActiveIntervalStart(int32 *pStart) = 0;     /* +0x50 slot 20, 0x0102ce74 */
    virtual void GetActiveIntervalEnd(int32 *pEnd) = 0;         /* +0x54 slot 21, 0x0102ce5c */
    virtual void GetSpeed(uint32 *pSpeed) = 0;                  /* +0x58 slot 22, 0x0102ceac */
    virtual int32 SetActiveInterval(int32 start,int32 end) = 0; /* +0x5c slot 23, 0x0102cf84 */
    virtual void GetPosition(int32 worldTime,uint32 *pSequenceTime) = 0;
                                                                         /* +0x60 slot 24, 0x0102ce8c */
    virtual int32 SetPosition(float sequenceTime,int32 worldTime) = 0;
                                                                         /* +0x64 slot 25, 0x0102cfec */
    virtual int32 SetSpeed(uint32 speed,int32 worldTime) = 0;   /* +0x68 slot 26, 0x0102d060 */
};

/* Loader (not an Object3D) */
struct ISwerveLoader : public ISwerveObject {
    virtual int32 LoadBuffer(int32 length,const void *data) = 0; /* +0x0c slot 3, 0x01039a28 */
    virtual int32 Load(void *name) = 0;                         /* +0x10 slot 4, 0x01039aac */
    virtual int32 GetObjectCount(void *pCount) = 0;             /* +0x14 slot 5, 0x01039a10 */
    virtual int32 GetObject(int32 index,void *ppo) = 0;         /* +0x18 slot 6, 0x010399c4 */
};

/* RayIntersection (not an Object3D) */
struct ISwerveRayIntersection : public ISwerveObject {
    virtual int32 GetDistance(void *pDistance) = 0;             /* +0x0c slot 3, 0x01038340 */
    virtual int32 GetIntersected(ISwerveObject **ppo) = 0;      /* +0x10 slot 4, 0x01038358 */
    virtual void GetSubmeshIndex(int32 *pIndex) = 0;            /* +0x14 slot 5, 0x01038488 */
    virtual void GetNormalX(uint32 *pX) = 0;                    /* +0x18 slot 6, 0x010383c4 */
    virtual void GetNormalY(uint32 *pY) = 0;                    /* +0x1c slot 7, 0x010383dc */
    virtual void GetNormalZ(uint32 *pZ) = 0;                    /* +0x20 slot 8, 0x010383f4 */
    virtual int32 GetTextureS(uint32 index,uint32 *pCoord) = 0; /* +0x24 slot 9, 0x010384a0 */
    virtual int32 GetTextureT(uint32 index,uint32 *pCoord) = 0; /* +0x28 slot 10, 0x01038518 */
    virtual int32 GetRay(int32 length,uint32 *ray) = 0;         /* +0x2c slot 11, 0x0103840c */
};

/* Transform (not an Object3D) */
struct ISwerveTransform : public ISwerveObject {
    virtual int32 InitCopy(ISwerveObject *source) = 0;          /* +0x0c slot 3, 0x0103b84c */
    virtual int32 Get(int32 length,uint32 *matrix) = 0;         /* +0x10 slot 4, 0x0103b6ec */
    virtual int32 SetMatrix(int32 length,const uint32 *matrix) = 0; /* +0x14 slot 5, 0x0103bce8 */
    virtual int32 Set(ISwerveObject *source) = 0;               /* +0x18 slot 6, 0x0103bd64 */
    virtual void SetIdentity() = 0;                              /* +0x1c slot 7, 0x0103bcd8 */
    virtual int32 Invert() = 0;                                  /* +0x20 slot 8, 0x0103b8cc */
    virtual int32 PostMultiply(ISwerveObject *other) = 0;       /* +0x24 slot 9, 0x0103b924 */
    virtual int32 PostRotate(const uint32 *angleAxis) = 0;      /* +0x28 slot 10, 0x0103b9a8 */
    virtual int32 PostRotateQuat(const uint32 *quaternion) = 0; /* +0x2c slot 11, 0x0103baa8 */
    virtual int32 PostScale(const uint32 *scale) = 0;           /* +0x30 slot 12, 0x0103bba8 */
    virtual int32 PostTranslate(const uint32 *translation) = 0; /* +0x34 slot 13, 0x0103bc40 */
    virtual int32 TransformArray(void *vertexArray,int32 count,void *out,int32 w) = 0;
                                                                         /* +0x38 slot 14, 0x0103bde8 */
    virtual int32 TransformVector(int32 length,float *vectors) = 0; /* +0x3c slot 15, 0x0103be9c */
    virtual int32 Transpose() = 0;                               /* +0x40 slot 16, 0x0103bf18 */
};

/* Fog: JSR-184 1.1's nine methods (getColor .. setLinear; the floats as their bits) */
struct ISwerveFog : public ISwerveObject3D {
    virtual void GetColor(uint32 *pRGB) = 0;                    /* +0x48 slot 18, 0x0102ea40 */
    virtual void SetColor(uint32 RGB) = 0;                      /* +0x4c slot 19, 0x0102eb5c */
    virtual void GetDensity(uint32 *pDensity) = 0;              /* +0x50 slot 20, 0x0102ea5c */
    virtual int32 SetDensity(uint32 density) = 0;               /* +0x54 slot 21, 0x0102eb74 */
    virtual void GetMode(int32 *pMode) = 0;                     /* +0x58 slot 22, 0x0102ea8c */
    virtual int32 SetMode(int32 mode) = 0;                      /* +0x5c slot 23, 0x0102ec78 */
    virtual void GetNearDistance(uint32 *pNear) = 0;            /* +0x60 slot 24, 0x0102eaa4 */
    virtual void GetFarDistance(uint32 *pFar) = 0;              /* +0x64 slot 25, 0x0102ea74 */
    virtual int32 SetLinear(uint32 nearZ,uint32 farZ) = 0;      /* +0x68 slot 26, 0x0102ebf8 */
};

/* Image2D: its constructors and JSR-184 1.1's methods (DepthImage extends it) */
struct ISwerveImage2D : public ISwerveObject3D {
    virtual int32 InitFromPixels(int32 format,int32 width,int32 height,int32 size,const uint8 *pixels) = 0;
                                                                         /* +0x48 slot 18, 0x01030c54 */
    virtual int32 InitFromPalette(int32 format,int32 width,int32 height,int32 indexSize,const uint8 *indices,int32 paletteSize,const uint8 *palette) = 0;
                                                                         /* +0x4c slot 19, 0x01030dbc */
    virtual int32 InitEmpty(int32 format,int32 width,int32 height) = 0;
                                                                         /* +0x50 slot 20, 0x01030d14 */
    virtual int32 InitEmptyEx(int32 format,int32 width,int32 height,int32 immutable) = 0;
                                                                         /* +0x54 slot 21, 0x01030e98 */
    virtual void GetFormat(int32 *pFormat) = 0;                 /* +0x58 slot 22, 0x01030acc */
    virtual void GetWidth(int32 *pWidth) = 0;                   /* +0x5c slot 23, 0x01030b58 */
    virtual void GetHeight(int32 *pHeight) = 0;                 /* +0x60 slot 24, 0x01030ae4 */
    virtual void GetPixels(void **pPixels) = 0;                 /* +0x64 slot 25, 0x01030b38 */
    virtual void GetPalette(uint16 **pPalette) = 0;             /* +0x68 slot 26, 0x01030b10 */
    virtual void GetAlphaPlane(uint8 **pAlpha) = 0;             /* +0x6c slot 27, 0x01030aac */
    virtual void IsMutable(uint8 *pMutable) = 0;                /* +0x70 slot 28, 0x01030f48 */
    virtual int32 Set(int32 x,int32 y,int32 width,int32 height,int32 size,const uint8 *pixels) = 0;
                                                                         /* +0x74 slot 29, 0x01030f60 */
};

/* DepthImage (Swerve's own class; GUESS: names) */
struct ISwerveDepthImage : public ISwerveImage2D {
    virtual int32 Init(int32 width,int32 height,int32 length,const uint8 *data) = 0;
                                                                         /* +0x78 slot 30, 0x0103937c */
    virtual int32 InitEmpty(int32 width,int32 height) = 0;      /* +0x7c slot 31, 0x01039424 */
    virtual void GetDepthScale(uint32 *pScale) = 0;             /* +0x80 slot 32, 0x010392f4 */
    virtual int32 SetDepthScale(uint32 scale) = 0;              /* +0x84 slot 33, 0x01039510 */
    virtual void GetDepthOffset(uint32 *pOffset) = 0;           /* +0x88 slot 34, 0x010392dc */
    virtual int32 SetDepthOffset(uint32 offset) = 0;            /* +0x8c slot 35, 0x010394ac */
};

/* Light: JSR-184 1.1's fourteen methods (the floats as their bits) */
struct ISwerveLight : public ISwerveNode {
    virtual void GetMode(int32 *pMode) = 0;                     /* +0xac slot 43, 0x01032ebc */
    virtual int32 SetMode(int32 mode) = 0;                      /* +0xb0 slot 44, 0x01033174 */
    virtual void GetColor(uint32 *pRGB) = 0;                    /* +0xb4 slot 45, 0x01032e58 */
    virtual void SetColor(uint32 RGB) = 0;                      /* +0xb8 slot 46, 0x010330f8 */
    virtual void GetIntensity(uint32 *pIntensity) = 0;          /* +0xbc slot 47, 0x01032e8c */
    virtual int32 SetIntensity(uint32 intensity) = 0;           /* +0xc0 slot 48, 0x01033108 */
    virtual void GetSpotAngle(uint32 *pAngle) = 0;              /* +0xc4 slot 49, 0x01032eec */
    virtual int32 SetSpotAngle(uint32 angle) = 0;               /* +0xc8 slot 50, 0x010331ec */
    virtual void GetSpotExponent(uint32 *pExponent) = 0;        /* +0xcc slot 51, 0x01032f04 */
    virtual int32 SetSpotExponent(uint32 exponent) = 0;         /* +0xd0 slot 52, 0x01033294 */
    virtual void GetConstantAttenuation(uint32 *pConstant) = 0; /* +0xd4 slot 53, 0x01032e74 */
    virtual void GetLinearAttenuation(uint32 *pLinear) = 0;     /* +0xd8 slot 54, 0x01032ea4 */
    virtual void GetQuadraticAttenuation(uint32 *pQuadratic) = 0;
                                                                         /* +0xdc slot 55, 0x01032ed4 */
    virtual int32 SetAttenuation(uint32 constant,uint32 linear,uint32 quadratic) = 0;
                                                                         /* +0xe0 slot 56, 0x0103300c */
};

/* MorphingMesh: its constructors and JSR-184 1.1's methods */
struct ISwerveMorphingMesh : public ISwerveMesh {
    virtual int32 Init(ISwerveObject *vertexBuffer,uint32 targetCount,ISwerveObject **targets,uint32 submeshCount,ISwerveObject **indexBuffers,uint32 appearanceCount,ISwerveObject **appearances) = 0;
                                                                         /* +0xc8 slot 50, 0x010343f4 */
    virtual int32 InitSingle(ISwerveObject *vertexBuffer,uint32 targetCount,ISwerveObject **targets,ISwerveObject *indexBuffer,ISwerveObject *appearance) = 0;
                                                                         /* +0xcc slot 51, 0x010346bc */
    virtual void GetMorphTargetCount(int32 *pCount) = 0;        /* +0xd0 slot 52, 0x010342f0 */
    virtual int32 GetMorphTarget(int32 index,ISwerveObject **ppo) = 0;
                                                                         /* +0xd4 slot 53, 0x01034260 */
    virtual int32 GetWeights(int32 count,uint32 *weights) = 0;  /* +0xd8 slot 54, 0x01034308 */
    virtual int32 SetWeights(int32 count,const uint32 *weights) = 0;
                                                                         /* +0xdc slot 55, 0x01034834 */
};

/* VertexArray: its constructor and set(short[]) / set(byte[]) */
struct ISwerveVertexArray : public ISwerveObject3D {
    virtual int32 Init(int32 vertexCount,int32 componentCount,int32 componentSize) = 0;
                                                                         /* +0x48 slot 18, 0x0103ca64 */
    virtual int32 SetShorts(int32 firstVertex,int32 numVertices,int32 length,const int16 *values) = 0;
                                                                         /* +0x4c slot 19, 0x0103cb10 */
    virtual int32 SetBytes(int32 firstVertex,int32 numVertices,int32 length,const int8 *values) = 0;
                                                                         /* +0x50 slot 20, 0x0103cbac */
};


#endif /* SWERVE_HPP */
