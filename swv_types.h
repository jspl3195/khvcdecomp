/*
 * swv_types.h - public types of the Swerve 3D engine (swv21brew.mod, Superscape, v2.1.0.364),
 * as seen from kh.mod and from the engine's own BREW glue.
 *
 * Needs brew_types.h first (Ghidra: list brew_types.h before this file in Parse C Source).
 * No includes or macros, so Ghidra's C parser accepts it. Used by both programs.
 *
 * Swerve implements JSR-184 (Mobile 3D Graphics). Evidence for every name is given inline;
 * "GUESS:" marks a meaning the evidence suggests but does not prove.
 * Addresses are emulator addresses (Ghidra image base 0x01000000).
 */

#ifndef SWV_TYPES_H
#define SWV_TYPES_H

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
typedef struct ISwerveVtbl {
    /* 0 +0x00 */ uint32 (*AddRef)(ISwerve *po);                                        /* 0x01024788 */
    /* 1 +0x04 */ uint32 (*Release)(ISwerve *po);                                       /* 0x01024978 */
    /* 2 +0x08 */ void   (*GetVersion)(ISwerve *po, SwerveVersion *pVer);               /* 0x01024a68 */
    /* 3 +0x0c */ void   (*GetPixelFormat)(ISwerve *po, SwervePixelFormat *pFmt);       /* 0x01024a1c */
    /* 4 +0x10 */ int    (*CreateObject)(ISwerve *po, SwerveClassId cls, void **ppObj); /* 0x0102479c:
                         NULL ppObj -> EBADPARM (14); unknown/abstract class -> *ppObj = 0 */
} ISwerveVtbl;
struct ISwerve {
    const ISwerveVtbl *pvt;  /* +0x00 */
    uint32   m_nRefs;        /* +0x04 */
    IShell  *m_pIShell;      /* +0x08 AddRef'd by swv_NewSwerve */
    IModule *m_pIModule;     /* +0x0c AddRef'd by swv_NewSwerve */
};

/* ---- generic Swerve object interface (every CreateObject result) --------------------------
 * The BREW-facing object is a small wrapper {vtbl, native object, refs} built by swv_WrapObject
 * (0x01039fb4). Slots 0-2 are shared by all classes; slots from 3 on are per class, filled at
 * run time by a per-type vtable builder (swv_InitVtbl_<Class>) and cached in the globals. */
typedef struct ISwerveObject ISwerveObject;
typedef struct ISwerveObjectVtbl {
    /* 0 +0x00 */ uint32 (*AddRef)(ISwerveObject *po);                                   /* 0x01011f8c */
    /* 1 +0x04 */ uint32 (*Release)(ISwerveObject *po);                                  /* 0x01012294 */
    /* 2 +0x08 */ int    (*QueryInterface)(ISwerveObject *po, SwerveClassId cls, void **ppo); /* 0x01011fc4:
                         3 if the object is not of class cls or a subclass of it */
} ISwerveObjectVtbl;
struct ISwerveObject {
    const ISwerveObjectVtbl *pvt;  /* +0x00 */
    void   *pNative;               /* +0x04 engine-side object (C++-style, vtable with getType at +4) */
    uint32  m_nRefs;               /* +0x08 */
};

/* Graphics3D interface (class 8). 23 slots (0x5c bytes, swv_InitVtbl_Graphics3D 0x0102fa30).
 * Slots not yet analysed are generic. */
typedef struct IGraphics3D IGraphics3D;
typedef struct IGraphics3DVtbl {
    /*  0 +0x00 */ uint32 (*AddRef)(IGraphics3D *po);
    /*  1 +0x04 */ uint32 (*Release)(IGraphics3D *po);
    /*  2 +0x08 */ int (*QueryInterface)(IGraphics3D *po, SwerveClassId cls, void **ppo);
    /*  3 +0x0c */ void (*GetTargetWidth)(IGraphics3D *po, int32 *pWidth);
                   /* 0x0102FA18 swvGraphics3D_GetTargetWidth (GUESS: a Swerve extension,
                      no JSR-184 1.1 method): the clipped target's width (+0x3c) */
    /*  4 +0x10 */ void (*GetTargetHeight)(IGraphics3D *po, int32 *pHeight);
                   /* 0x0102F9D0 swvGraphics3D_GetTargetHeight (GUESS: a Swerve extension,
                      no JSR-184 1.1 method): the clipped target's height (+0x40) */
    /*  5 +0x14 */ void (*GetTargetPitch)(IGraphics3D *po, int32 *pPitch);
                   /* 0x0102F9E8 swvGraphics3D_GetTargetPitch (GUESS: a Swerve extension,
                      no JSR-184 1.1 method): the target's row stride in bytes (+0x1c) */
    /*  6 +0x18 */ void (*GetTargetPixels)(IGraphics3D *po, uint16 **ppPixels);
                   /* 0x0102FA00 swvGraphics3D_GetTargetPixels (GUESS: a Swerve extension,
                      no JSR-184 1.1 method): the clipped target's first pixel (+0x44; RGB565) or NULL */
    /*  7 +0x1c */ int32 (*BindBitmap)(IGraphics3D *po, int32 width, int32 height, int32 pitch, void *pixels);
    /*  8 +0x20 */ int (*BindTarget)(IGraphics3D *po, uint16 cx, uint16 cy, int nPitch, void *pBits,
                                     int x, int y, int dx, int dy);
                   /* 0x0102ff38 -> native 0x010202e4. GUESS: name (JSR-184 1.1, Graphics3D.bindTarget,
                      for a raw bitmap: the viewport clamped to 1 .. 1024 instead of -1301, no -1300
                      for a bound target; see swv_Graphics3D_bindTarget); kh.mod passes the screen
                      IDIB's cx, cy, nPitch, pBmp and its view rect */
    /*  9 +0x24 */ int32 (*BindImage)(IGraphics3D *po, ISwerveObject *image);
    /* 10 +0x28 */ void (*SetTargetPixels)(IGraphics3D *po, uint16 *pixels);
                   /* 0x01030210 swvGraphics3D_SetTargetPixels (GUESS: a Swerve extension, no JSR-184
                      method): the target's pixels, +0x20; r0 left junk */
    /* 11 +0x2c */ int32 (*SetTargetHints)(IGraphics3D *po, int32 depthBuffer, int32 hints);
    /* 12 +0x30 */ int (*SetViewport)(IGraphics3D *po, int32 x, int32 y, int32 width, int32 height);
                   /* 0x01030198 swvGraphics3D_SetViewport (JSR-184 1.1, Graphics3D.setViewport):
                      -1301 unless width and height are 1 .. 1024 */
    /* 13 +0x34 */ int32 (*SetDepthRange)(IGraphics3D *po, uint32 depthNear, uint32 depthFar);
    /* 14 +0x38 */ int32 (*Clear)(IGraphics3D *po, ISwerveObject *background);
    /* 15 +0x3c */ int32 (*RenderSubmesh)(IGraphics3D *po, ISwerveObject *vertices, ISwerveObject *triangles,
                                        ISwerveObject *appearance, ISwerveObject *transform, int32 scope);
    /* 16 +0x40 */ int32 (*RenderNode)(IGraphics3D *po, ISwerveObject *node, ISwerveObject *transform);
    /* 17 +0x44 */ int (*Render)(IGraphics3D *po, ...);
                   /* 0x0102FCF8 swvGraphics3D_RenderWorld (JSR-184 1.1, Graphics3D.render(World));
                      kh_mod.c calls it by this name */
    /* 18 +0x48 */ int32 (*SetCamera)(IGraphics3D *po, ISwerveObject *camera, ISwerveObject *transform);
    /* 19 +0x4c */ int32 (*SetLight)(IGraphics3D *po, int32 index, ISwerveObject *light,
                                   ISwerveObject *transform);
    /* 20 +0x50 */ int32 (*AddLight)(IGraphics3D *po, ISwerveObject *light, ISwerveObject *transform,
                                   int32 *pIndex);
    /* 21 +0x54 */ int32 (*ResetLights)(IGraphics3D *po);
    /* 22 +0x58 */ int (*GetProperty)(IGraphics3D *po, uint32 index, int32 *pValue);
                   /* 0x0102f960 swvGraphics3D_GetProperty. GUESS: name (JSR-184
                      Graphics3D.getProperties, by index): -1301 above 11, else the value of
                      swvGraphics3D_Property: 0 - 3 false, 4 - 5 true, 6 256, 7 - 9 1024, 10 - 11 2
                      (GUESS the property names: 1.1's keys less maxViewportWidth / Height, so 6
                      maxLights, 7 - 9 the largest viewport, texture and sprite crop; kh.mod does not
                      call it) */
} IGraphics3DVtbl;
struct IGraphics3D { const IGraphics3DVtbl *pvt; void *pNative; uint32 m_nRefs; };

/* ---- extension objects, classes 100 and 101 ------------------------------------------------
 * The objects swv_Create_Ext100 (0x0102d8ac, 0x18 bytes) and swv_Create_Ext101 (0x0102d990, 0x1c
 * bytes) build: BREW-style {vtable, refs, ...}, the vtables cached in pVtblCache[0x1b] (Ext100Vtbl,
 * 6 slots) and [0x1c] (Ext101Vtbl, 3 slots); slots 0 and 1 are the shared swvExt_AddRef (0x010041ec)
 * and swvExt_Release (0x01004200). Ext100 is a SWVARC archive (swvArchive_Open: the magic
 * "\xabSWVARC\xbb\r\n\x1a\n", a 0x21-byte header with an adler32, a directory of named entries) with
 * swvArchive_EnumInit / EnumNext / OpenEntry; Ext101 is one entry's stream (swvArchiveEntry_Read), a
 * region of the archive's IFile. No file of the game's data is such an archive. */
typedef struct SwvExtObject {
    const void *pvt;        /* +0x00 Ext100Vtbl / Ext101Vtbl (arrays of function addresses) */
    uint32   m_nRefs;       /* +0x04 1 after the constructor */
    IFile   *pFile;         /* +0x08 the archive file (an entry shares it); released by swvExt_Release */
    void    *pBuffer;       /* +0x0c archive: its directory; freed by swvExt_Release */
    uint32   field_10;      /* +0x10 archive: the data's start; entry: the region's start */
    uint32   field_14;      /* +0x14 archive: the listing's index; entry: the region's size */
    uint32   field_18;      /* +0x18 entry only (the archive ends at +0x18): the read position */
} SwvExtObject;

/* ---- SkinnedMesh skinning data ------------------------------------------------------------
 * Built once by swvSkin_BuildBoneSets (0x0101790c). A SkinnedMesh keeps its bone table at +0xc4
 * (count +0xc8: SwvSkinBone, one per M3G addTransform(bone, weight, firstVertex, numVertices)); at
 * +0xd0 a list (array +0xd4, count +0xd8) of SwvSkinBoneSet, the distinct sets of the (at most 2)
 * heaviest bones of its vertices, index 0 the no-bone template (an entry's address: swvSkin_BoneSetAt);
 * and at +0xe0 a list (array +0xe4, count +0xe8) of uint16, each vertex's bone-set index. +0xf0
 * becomes 1 once built.
 * Its bone entries: at +0xb4 (count +0xb8), 0x90 bytes each, one a bone node (swvSkinnedMesh_FindOrAddBone finds or adds
 * the bone's, its index the SwvSkinBone bone):
 *   +0x00             the bone node
 *   +0x04             the at-rest matrix (B of JSR-184 1.1, SkinnedMesh: this.getTransformTo(bone) at
 *                     addTransform, swvSkinnedMesh_AddTransformValue)
 *   +0x48             the current matrix: the bone's transform to the mesh times the at-rest one (M B;
 *                     swvSkinnedMesh_BoneMatrix makes it again when +0x8c is set)
 *   +0x8c             out of date (set by swvSkinnedMesh_MarkMovedBones when the bone node's transform
 *                     changed, node +0x3d bit 3; cleared by swvSkinnedMesh_BoneMatrix)
 * The mesh's out-of-date flags, set by swvSkinnedMesh_MarkMovedBones before each draw:
 *   +0xf4             the bone sets' matrices (swvSkinnedMesh_BoneSetMatrix makes them again, clears it)
 *   +0xf8             the skinned VertexBuffer (swvSkinnedMesh_SkinnedBuffer makes it again, clears it)
 * GUESS: the field names. */
typedef struct SwvSkinBone {
    int32    weight;        /* +0x00 swvSkin_VertexBones keeps the heaviest */
    uint16   firstVertex;   /* +0x04 the first vertex it moves */
    uint16   vertexCount;   /* +0x06 how many (0 is an error) */
    uint16   bone;          /* +0x08 GUESS: the bone node's index */
    uint16   pad_0a;        /* +0x0a */
} SwvSkinBone;

typedef struct SwvSkinBoneSet {
    uint16   bones[2];      /* +0x00 indices into the bone table; 0xffff: none */
    uint32   transform[17]; /* +0x04 16 float bits and a flags word (swv_Matrix4SetIdentity) */
    uint32   weightScale;   /* +0x48 float bits: 1 / the sum of the bones' weights */
} SwvSkinBoneSet;

/* ---- AnimationController, the native object (no struct yet) ------------------------------------
 * Its fields (GUESS: the names; JSR-184 1.1, AnimationController: setActiveInterval
 * swvAnimationController_SetActiveIntervalValue sets +0x1c / +0x20, setPosition
 * swvAnimationController_SetPositionValue +0x24 / +0x28, setSpeed swvAnimationController_SetSpeedValue
 * +0x2c, setWeight swvAnimationController_SetWeightValue +0x30; the BREW slots 18 - 26, kh_types.h
 * SwerveAnimationControllerVtbl):
 *   +0x1c / +0x20     the active interval's start and end (world times): active when they are
 *                     equal, else for start <= t < end (swvAnimationController_IsActive)
 *   +0x24             the reference sequence time (a float)
 *   +0x28             the reference world time
 *   +0x2c             the speed (a float; swvAnimationController_Speed)
 *   +0x30             the weight (a float)
 * The position at a world time is +0x24 + (worldTime - +0x28) * +0x2c (swvAnimationController_Position,
 * the spec's ts = tsref + s (tw - twref)); an AnimationTrack's sample gives its validity as 0x7fffffff
 * (for ever) when the controller is not active (swvAnimationTrack_Sample). */

/* ---- AnimationTrack (class 2), the native object (no struct yet) -----------------------------
 * Its fields (JSR-184 1.1, AnimationTrack; the BREW slots 18 - 22, kh_types.h
 * SwerveAnimationTrackVtbl):
 *   +0x1c             the keyframe sequence (its reference count taken; getKeyframeSequence,
 *                     swvAnimationTrack_GetKeyframeSequence)
 *   +0x20             the animation controller, or NULL (getController / setController,
 *                     swvAnimationTrack_SetControllerValue)
 *   +0x24             the target property (SwerveAnimTarget; swvAnimationTrack_GetTargetProperty) */

/* ---- Appearance (class 3), the native object (no struct yet) ----------------------------------
 * Its fields (M3G file format section 11.3, swvM3G_ReadAppearance; JSR-184 1.1, Appearance, the BREW
 * slots 18 - 29, kh_types.h SwerveAppearanceVtbl, swvAppearance_GetLayer .. swvAppearance_SetTexture);
 * the objects are kept by reference (swv_AssignReference), NULL for none:
 *   +0x1c             the rendering layer, -63 .. 63
 *   +0x20             the CompositingMode
 *   +0x24             the Fog
 *   +0x28             the PolygonMode
 *   +0x2c             the Material
 *   +0x30 / +0x34     the Texture2D of texture units 0 and 1 (the engine has two) */

/* ---- CompositingMode (class 6), the native object (no struct yet) ----------------------------
 * Its fields (M3G file format section 11.6, swvM3G_ReadCompositingMode; JSR-184 1.1, CompositingMode, the
 * BREW slots 18 - 32, kh_types.h SwerveCompositingModeVtbl, swvCompositingMode_GetAlphaThreshold ..
 * swvCompositingMode_SetDepthOffset):
 *   +0x1c / +0x20     the colour write and the alpha write enables (0 or 1)
 *   +0x24 / +0x28     the depth test and the depth write enables (0 or 1)
 *   +0x2c             the blending: ALPHA 0x40, ALPHA_ADD 0x41, MODULATE 0x42, MODULATE_X2 0x43,
 *                     REPLACE 0x44
 *   +0x30             the alpha threshold, a float 0.0 .. 1.0 (the file's byte / 255)
 *   +0x34 / +0x38     the depth offset factor and units (floats) */

/* ---- KeyframeSequence (class 12) --------------------------------------------------------------
 * The fields the keyframe code reads (swvKeyframeSequence_*); the Object3D part before +0x1c is not
 * identified yet. The values: JSR-184 1.1, KeyframeSequence (Constant Field Values): interpolation
 * LINEAR 0xb0 (176), SLERP 0xb1, SPLINE 0xb2,
 * SQUAD 0xb3, STEP 0xb4; repeat mode CONSTANT 0xc0 (192), LOOP 0xc1. A keyframe is
 * swvKeyframeSequence_KeyframeWords words of keyframes: its time (an int), then its components (float
 * bits; for SPLINE and SQUAD each with its two tangents). GUESS: the names of the fields not proven. */
typedef struct SwvKeyframeSequence {
    uint32   field_00[7];    /* +0x00 .. +0x1b not identified */
    int32    interpolation;  /* +0x1c 0xb0 .. 0xb4 */
    int32    repeatMode;     /* +0x20 0xc0 CONSTANT, 0xc1 LOOP (JSR-184 1.1,
                                KeyframeSequence.getRepeatMode, slot 21, 0x01032ad8) */
    uint32   duration;       /* +0x24 the duration as float bits (swv_fflt of +0x28); must be above 0 */
    int32    durationInt;    /* +0x28 the duration, an int: the M3G file's UInt32
                                (swvM3G_ReadKeyframeSequence) and what JSR-184 1.1,
                                KeyframeSequence.getDuration returns (slot 19, 0x01032ac0);
                                swvKeyframeSequence_Sample uses it - 1 */
    int32    validFirst;     /* +0x2c the valid range (setValidRange); first > last: it wraps, and the
                                wrapped keyframes 0 .. last are numbered keyframeCount + i
                                (swvKeyframeSequence_PreviousValid / NextValid) */
    int32    validLast;      /* +0x30 */
    int32    componentCount; /* +0x34 */
    int32    keyframeCount;  /* +0x38 */
    uint32   field_3c;       /* +0x3c the keyframes' engine word array: its vtable (0x01001ED4), +0x40
                                its items, +0x44 / +0x48 its count and capacity (swvArray_SetCount
                                sizes it; swvKeyframeSequence_Destroy tears it down) */
    int32   *keyframes;      /* +0x40 keyframeCount keyframes of swvKeyframeSequence_KeyframeWords words */
    uint32   field_44[2];    /* +0x44 / +0x48 the keyframe array's count and capacity (+0x3c) */
    int32    prepared;       /* +0x4c set by swvKeyframeSequence_Prepare */
} SwvKeyframeSequence;

/* ---- The engine dynamic array (no struct yet) ---------------------------------------------------
 * 0x10 bytes, made by swvArray_Construct, alone or inside a larger object (GUESS: the names):
 *   +0x00             the vtable: the base 0x01001EAC (+0 swvArray_Destroy, +4 swvArray_Reserve), then
 *                     the array's own class, which adds the element traits: +8 move (array, from, to,
 *                     count), +0xc allocate (array, capacity), +0x10 free (array, items)
 *   +0x04             the items
 *   +0x08             the count; -1 while swvArray_Reserve moves the items
 *   +0x0c             the capacity; the new buffer while swvArray_Reserve moves the items (every array
 *                     destructor frees it when +8 is -1, so a move that throws loses nothing)
 * Most array classes keep +4 swvArray_Reserve (callers pass the new capacity and the current count).
 * The word array (4-byte elements; swvWordArray_Construct), vtable 0x01001ED4: +0 swvWordArray_Destroy,
 * +8 swvWordArray_Move, +0xc swvWordArray_Allocate, +0x10 swvWordArray_Free; the KeyframeSequence's
 * keyframes (+0x3c), the M3G loader's vectorBias / vectorScale, the MorphingMesh's weights (+0xd4,
 * swvMorphingMesh_Construct).
 * The halfword array (2-byte elements; swvHalfwordArray_Construct), vtable 0x01001FC0: +0
 * swvHalfwordArray_Destroy, +8 swvHalfwordArray_Move, +0xc swvHalfwordArray_Allocate, +0x10
 * swvHalfwordArray_Free; the TriangleStripArray's two (+0x28, +0x38; its constructor
 * swvTriangleStripArray_Construct; GUESS: the indices and the strip lengths), the SkinnedMesh's +0xe0
 * (swvSkinnedMesh_New), the DepthImage's +0x48, the renderer's +0x9ac.
 * The byte array (1-byte elements; no constructor of its own, always built inline), vtable 0x01001FAC: +0
 * swvByteArray_Destroy, +8 swvByteArray_Move, +0xc swvByteArray_Allocate, +0x10 swvByteArray_Free; the
 * M3G Header's AuthoringField (+0x18), the M3G record stream's bytes (+4), and inside the objects of
 * swvImage2D_Destroy (+0x1c), swvVertexArray_Destroy (+0x28), swvVertexStage_Destroy (+0xd0), swvRenderer_Destroy
 * (+0x96c) and the External Reference's URI (+0xc).
 * The light array (4-byte elements), vtable 0x010024C4: +0 swvLightArray_Destroy, +8 swvLightArray_Move,
 * +0xc swvLightArray_Allocate, +0x10 swvLightArray_Free; the World's +0x90 (GUESS: its enabled Lights,
 * swvWorld_CollectLights fills it, swvWorld_Lights returns it).
 * The Vec3 array (12-byte x, y, z vectors: swvVec3_Construct, swvVec3_Destroy), vtable 0x010024DC: +0
 * swvVec3Array_Destroy, +8 swvVec3Array_Move, +0xc swvVec3Array_Allocate, +0x10 swvVec3Array_Free; the
 * SkinnedMesh's work buffer (+0x104) and the renderer's +0x97c
 * The other array classes, each with +0 <Class>_Destroy, +8 _Move, +0xc _Allocate, +0x10 _Free (GUESS: the
 * names): swvReferencedFlagArray 0x01001EC0 (the M3G reader's +0xb0), swvVertexStageEntryArray 0x010024F0
 * (0x50-byte entries, a vertex stage's +0xe0), swvReferenceArray 0x01002504 (swvObject3D_GetReferences),
 * swvClipVertexArray 0x01002518 (0x44 bytes, the renderer's +0x10c), swvAppearanceArray 0x0100252C and
 * swvIndexBufferArray 0x0100255C (the Mesh's +0x9c and +0x8c), swvCleanupObjectArray 0x01002540 (a cleanup
 * frame's +4), swvAnimationTrackArray 0x010025AC, swvRendererLightArray 0x010025C0 (0x90 bytes, the
 * renderer's +0x98c), swvCleanupFrameArray 0x010025D4 (the cleanup stack's +4), swvSkinBoneArray
 * 0x01002600, swvSkinBoneEntryArray 0x01002614 and swvSkinBoneSetArray 0x0100263C (the SkinnedMesh's
 * +0xc0, +0xb0 and +0xd0) and swvRenderList 0x01002650 (0x14-byte items, the renderer's +0x10). */

/* ---- Object3D, the base of every native object (no struct yet) --------------------------------
 * The fields every class shares (GUESS: the names; swvObject3D_AnimationTrackCount,
 * swvObject3D_AnimationTrack, swvObject3D_CopyFrom):
 *   +0x00             the vtable (engine-relative offsets; +4 getType); the Object3D's own tables
 *                     0x01001E2C (+0 swvObject3D_Destroy, +4 swvM3G_ReadObject3D) and, at +4,
 *                     0x01001E34 (+4 swvObject3D_GetType); swvObject3D_Construct stores them
 *   +0x08             the reference count, 0 from the constructor: the +4 part's +4, which
 *                     swv_NativeRelease takes one from (destroying the object at 0); the M3G record
 *                     handlers swvM3GReader_ReadObject / swvM3GReader_ReadExternalReferenceObject add
 *                     one to each object the factory makes
 *   +0x0c             the user id (JSR-184 1.1, Object3D.getUserID / setUserID: swvObject3D_GetUserId and
 *                     swvObject3D_SetUserId, the slots 3 and 4; kept by a duplicate, swvObject3D_CopyFrom)
 *   +0x10             the animation track list, or NULL: a growable array, +4 the items (a word each),
 *                     +8 the count
 *   +0x14             the user parameters (M3G file format section 11.19), or NULL: an engine array
 *                     (vtable 0x01002628, slot +0 swvUserParameterArray_Destroy), +4 the items, +8
 *                     the count, of 12-byte entries (parameterID +0, the bytes +4, their length +8);
 *                     slots 12 - 16, swvObject3D_GetUserParameter and the others
 *   +0x18             -1 from the constructor (GUESS: unknown)
 * A bare Object3D is 0x1c bytes. The constructor's defaults are JSR-184 1.1, Object3D's ("user ID : 0,
 * user object : null, animation tracks : none").
 * Its engine vtable's +0x20 is IsAnimatable(property) (GUESS: the name; Object3D.addAnimationTrack,
 * swvObject3D_AddAnimationTrackValue, asks it): swvObject3D_IsAnimatable gives 0; each class's own tests
 * the properties it adds (SWV_ANIMATED_*) and then asks its base class's. Its engine vtable's +0x18 is
 * reference(index) (GUESS: the name; swvObject3D_References walks it from 0): an object it refers to, 0
 * for none, -2 when the next index is a list (+4 the items, +8 the count), -1 past the last. The base,
 * swvObject3D_Reference, gives the animation tracks; each class's own gives its references first and then
 * calls its base class's with index less their count (swvGroup_Reference, swvAnimationTrack_Reference,
 * swvTexture2D_Reference .. swvSprite3D_Reference). The BREW-facing ISwerveObject slots 3 - 17 they
 * implement: kh_types.h SwerveObject3DVtbl, filled by swv_InitVtbl_Object3D. */

/* ---- Transformable, the base of Node and Texture2D (no struct yet) -----------------------------
 * The native object's +0x1c is a flags byte the setters test (bit 2: swvTransformable_UnshareComponents first; bit 4: the
 * generic matrix not yet allocated), and +0x20 the component block (JSR-184 1.1, Transformable's
 * T R S M; GUESS: the names):
 *   +0x00 .. +0x08    the translation T (x, y, z floats; getTranslation / setTranslation / translate)
 *   +0x0c .. +0x14    the scale S (getScale / setScale / scale)
 *   +0x18 .. +0x24    the orientation R, a quaternion x, y, z, w (getOrientation / setOrientation /
 *                     preRotate / postRotate give and take an angle in degrees and an axis)
 *   +0x28             the generic matrix M (a float transform matrix, swv_types.h; getTransform /
 *                     setTransform)
 * Its BREW slots 18 - 30 (swv_InitVtbl_Transformable, kh_types.h SwerveTransformableVtbl):
 * swvTransformable_GetTranslation .. swvTransformable_SetTransform. */

/* ---- Node, the base of the scene-graph objects (no struct yet) ---------------------------------
 * The fields the alignment code reads (GUESS: the names; swvNode_AlignOne, the Node alignment, JSR-184
 * 1.1 Node.align):
 *   +0x20             the Transformable component block (swv_types.h Transformable; swv_Vec3Negate
 *                     negates its translation)
 *   +0x24             the alignment block, or NULL (no alignment):
 *                       +0x0 the z target (swvNode_AlignmentTargetZ; NONE without a block)
 *                       +0x4 the y target (swvNode_AlignmentTargetY; NONE without a block)
 *                       +0x8 the z reference (swvNode_AlignmentReferenceZ; NULL: the reference
 *                            given to Node.align, JSR-184 1.1 Node.setAlignment)
 *                       +0xc the y reference (swvNode_AlignmentReferenceY; NULL as for z)
 *                     A reference of -1: its node was destroyed (swvNode_ForgetAlignmentReference,
 *                     through the alignment reference trackers below); Node.align (swvNode_AlignOne) then
 *                     raises -1300 (GUESS: engine behaviour; 1.1 has no such case)
 *   +0x2c             the scope (JSR-184 1.1, Node.setScope; -1 from the constructor swvNode_Construct, as
 *                     the spec): swvNode_GetScope / swvNode_SetScope, the engine vtable +0x28 sets it;
 *                     a node is drawn when it shares a bit with the renderer's +0x108
 *                     (swvRenderer_CollectNode; -1 from the constructor, swvRenderer_BindCamera stores
 *                     the camera's +0x2c there) and picked when with the pick state's +0x38
 *                     (swvPicker_PickNode, swvMesh_Pick; swvGroup_PickRayValue stores the pick's scope
 *                     there)
 *   +0x30             the parent (NULL for a root; swvNode_Depth walks it, swvNode_TransformTo too,
 *                     swvNode_SameSceneGraph to the root, swvNode_HasAncestor / IsAncestorOf for an
 *                     ancestor)
 *   +0x34             the next sibling in its parent's child list (NULL: the last)
 *   +0x38             a Group's first child (swvGroup_ChildCount, swvGroup_NthChild, swvNode_AlignSubtree)
 *   +0x3c             the depth, a byte (0 for a root; 0xff: not cached or deeper than 254;
 *                     swvNode_Depth, swvNode_SetDepth)
 *   +0x3d             flags, a byte; bit 3 (0x8): the transform changed (swvNode_MarkTransformChanged sets it on a node
 *                     and its descendants; swvNode_WorldMatrix makes the node's matrix again and clears
 *                     it; swvSkinnedMesh_MarkMovedBones reads it for the bones); bit 4 (0x10): GUESS a
 *                     root of its own (swvNode_WorldMatrix gives it the identity, as one without a parent)
 *   +0x40 .. +0x83    the cached node-to-world matrix (a float transform matrix; its classification word
 *                     +0x80, 0x20 from the constructor; swvNode_WorldMatrix)
 *   +0x84             its scale bound (swv_Matrix4ScaleBound; swvNode_WorldScale)
 * The alignment targets (JSR-184 1.1, Node constants): NONE 0x90, ORIGIN 0x91, X_AXIS 0x92, Y_AXIS 0x93,
 * Z_AXIS 0x94; swvNode_SetAlignmentValue (Node.setAlignment) stores them, the range 0x90 - 0x94 is checked
 * by its callers (-1301 in the BREW wrapper swvNode_SetAlignment, -1202 in the M3G Node reader,
 * swvM3G_ReadByteInRange). */

/* ---- Node alignment reference trackers (no struct yet) -----------------------------------------
 * For each node used as an alignment reference the engine keeps a tracker of the nodes aligned to it,
 * so that the reference's destruction can be marked in their alignment blocks (GUESS: the names). The
 * tracker list, made on first use (swvAlignment_Trackers; the engine globals, swv_EngineState, +0x28):
 * 0x14 bytes, engine vtable 0x010023E0 (slot +0 swvAlignmentTrackerList_Destroy), at +4 an engine
 * dynamic array (vtable 0x01002664, slot +0 swvAlignmentTrackerArray_Destroy; +8 the trackers, +0xc
 * their count, +0x10 the capacity). A tracker: 0x18 bytes, engine vtable 0x01002890 (slot +0
 * swvAlignmentTracker_Destroy):
 *   +0x04             the reference node (a plain pointer: no reference count is taken)
 *   +0x08             an engine dynamic array (vtable 0x010023CC, slot +0
 *                     swvAlignmentNodeArray_Destroy) of the aligned nodes: +0xc the items, +0x10 the
 *                     count, +0x14 the capacity
 * swvNode_SetAlignmentValue unregisters the node (swvAlignment_Unregister: out of the trackers of its old
 * references, an emptied tracker destroyed), then registers it with the tracker of each new non-NULL
 * reference (swvAlignment_Register, swvAlignment_RegisterReference: found or made). The Node destructor
 * (swvNode_Destroy) unregisters the node and destroys the tracker of which it is the reference
 * (swvAlignment_ReferenceDestroyed): swvAlignmentTracker_Clear sets that reference to -1 in every node
 * aligned to it (swvNode_ForgetAlignmentReference), so Node.align refuses it later (-1300) instead of
 * reading a freed node. */

/* ---- The engine state (no struct yet) ---------------------------------------------------------
 * 0x3c bytes (helper_malloc in swv_EngineStartup), kept in the global swv_GetGlobal00 /
 * swv_SetGlobal00; swv_EngineState returns it checked (it throws without one). swv_EngineShutdown tears it
 * down (swvEngineState_Destroy last, deleting 1; it has no vtable). Known fields (GUESS: the names):
 *   +0x00             the type factory table (swvFactoryTable_Create; swvFactory_New reads it)
 *   +0x08             a 1-byte marker (swvEngineMarker_Construct; swvEngineState_InitErrorHandling)
 *   +0x0c / +0x10     the error frame list and the cleanup stack (below)
 *   +0x14             -1 at start-up
 *   +0x1c / +0x20     the shared default transform components and identity matrix (swv_EngineStartup)
 *   +0x24             the start-up's error code (the swv_setjmp result when it fails)
 *   +0x28             the alignment reference tracker list (swvAlignment_Trackers)
 *   +0x2c / +0x30     the pick state (swvPickState_Get) and the pick result record (swvPick_Record)
 *   +0x34 / +0x38     the soft-float status word (swv_GetFpStatusPtr) and errno (swv_GetErrnoPtr) */

/* ---- Error frames and the cleanup stack (no struct yet) ---------------------------------------
 * The engine's error handling (GUESS: the names; it works like a C++ try with a cleanup stack). Each
 * API entry runs inside an error frame: 136 bytes on its stack, the first 0x2c a jmp_buf (swv_setjmp),
 * +0x80 active, +0x84 armed. swv_TryPush pushes it on the error frame list (the engine state's,
 * swv_EngineState, +0xc; swv_ErrorFrames): the frames are the words from +0, +0x14 their count (swvErrorFrames_Push /
 * swvErrorFrames_Pop). swv_TryArm enters a new level of the cleanup stack (the engine state's +0x10,
 * swv_CleanupStack; made by swvCleanupStack_Create, destroyed by swvCleanupStack_Destroy):
 *   +0x00             engine vtable 0x010024D8 (slot +0 swvCleanupStack_Destroy)
 *   +0x04             an engine dynamic array (vtable 0x010025D4) of frames, one a level: +8 the items,
 *                     +0xc the count, +0x10 the capacity (a frame stays allocated once made)
 *   +0x14             the depth: the levels entered (swvCleanupStack_Enter / swvCleanupStack_Leave)
 *   +0x18             ready (cleared while swvCleanupStack_Enter grows the stack; swvCleanupStack_Unwind
 *                     does nothing until it is set)
 * A cleanup frame: 0x18 bytes, engine vtable 0x01002558 (swvCleanupFrame_Construct,
 * swvCleanupFrame_Destroy):
 *   +0x04             an engine dynamic array (vtable 0x01002540) of the objects held: +8 the items, +0xc
 *                     the count, +0x10 the capacity; the last slot is kept empty (swvCleanupFrame_Open
 *                     appends it), so that swvCleanupStack_Push stores an object before it appends the
 *                     next slot, the step that can run out of memory
 *   +0x14             open (swvCleanupFrame_Open)
 * A new object is pushed while it is set up (swvCleanupStack_Push) and popped once its owner has stored
 * it (swv_CleanupPop / swvCleanupStack_Pop). swv_TryPop leaves the level (swvCleanupStack_Leave: what it
 * still holds destroyed) and pops the error frame. An error (swv_Throw) is thrown to the last active
 * frame (swvErrorFrame_Throw): the frame popped, the cleanup stack unwound (each object still held
 * destroyed through its engine vtable +0) and swv_longjmp back to its swv_setjmp, whose caller maps the
 * code (swv_ErrorToResult). */

/* ---- VertexBuffer, the native object (no struct yet) -------------------------------------------
 * Its fields (GUESS: the names; the BREW slots, kh_types.h SwerveVertexBufferVtbl, and
 * swvVertexBuffer_Array):
 *   +0x1c             the vertex count: that of its arrays, which must all agree
 *                     (swvVertexBuffer_SetArray, swvVertexBuffer_HasOnlyArray; -1301), 0 once it has none
 *   +0x20             the default colour (ARGB)
 *   +0x24             the positions (a VertexArray; attribute 0)
 *   +0x28             the normals (attribute 2; corrected, was "the colours":
 *                     swvVertexBuffer_SetNormalsValue enforces JSR-184 1.1 VertexBuffer.setNormals' rule
 *                     on it)
 *   +0x2c             the colours (attribute 1; corrected, was "the normals":
 *                     swvVertexBuffer_SetColorsValue enforces VertexBuffer.setColors' rule)
 *   +0x30 / +0x34     the texture coordinates of units 0 / 1 (attributes 3, 4)
 *   +0x38 .. +0x44    the positions' bias (3 floats) and scale (swvVertexBuffer_SetPositionsValue)
 *   +0x48 .. +0x54    the normals' bias and scale (swvVertexBuffer_SetNormalsValue: to -1 .. 1)
 *   +0x58 .. +0x6c    the texture coordinates' bias, 3 floats a unit; +0x70 / +0x74 their scales
 * Made by swvVertexBuffer_Construct (0x78 bytes; the default colour 0xffffffff, opaque white, as JSR-184
 * 1.1 VertexBuffer(); corrected, was 0xff000000, the value it stores first). */

/* ---- Mesh, the native object (no struct yet) ----------------------------------------------------
 * Destroyed by swvMesh_Destroy (slot +0 of 0x010026B0; a SkinnedMesh by swvSkinnedMesh_Destroy, which
 * calls it). Its fields (GUESS: the names):
 *   +0x88             its own VertexBuffer (swvMesh_VertexBuffer)
 * Its engine vtable +0x2c gives the VertexBuffer to draw with (GUESS; swvMesh_GetVertexBuffer asks it).
 * A MorphingMesh's (swvMorphingMesh_MorphedBuffer, swvMorphingMesh_BlendAttribute): +0xac set when the
 * morphed buffer must be made again, +0xb0 the morphed VertexBuffer, +0xb4 the work buffer (an engine
 * dynamic array: +0xb8 its
 * items, 32-bit x.8 sums, swvMorphingMesh_AddWeighted; +0xbc their count; swvVertexArray_SetFixed stores
 * them), +0xc4 the morph targets (an engine word array, vtable 0x01002584, slot +0
 * swvMorphTargetArray_Destroy; made by the constructor swvMorphingMesh_Construct): +0xc8 the targets,
 * +0xcc their count; +0xd4 their weights: an engine dynamic array (swvArray_SetCount), +0xd8 the floats
 * (as uint32 bits), +0xdc their count (swvMorphingMesh_Weights; swvMorphingMesh_CopyFrom copies them).
 * A SkinnedMesh's (swvSkinnedMesh_SkinnedBuffer): +0xf8 set when the skinned buffer must be made again,
 * +0x100 the skinned VertexBuffer (its positions always 16-bit, the scale fitted to the largest skinned
 * magnitude, the bias 0), +0x104 the work buffer (an engine dynamic array: +0x108 its items, x, y, z
 * floats as uint32 bits a vertex; +0x10c their count); its bones and skinning data: SkinnedMesh skinning
 * data, above. */

/* ---- VertexArray (class 29), the native object (no struct yet) ------------------------------
 * The fields its readers use (GUESS: the names; swvVertexArray_GetComponent,
 * swvVertexArray_TransformVertex, swvVertexArray_TransformRange, swvTransform_TransformArrayValue):
 *   +0x1c             the vertex count
 *   +0x20             the components per vertex (the transforms take 2 or 3)
 *   +0x24             the bytes per component: 1 (signed bytes) or 2 (signed 16-bit words)
 *   +0x2c             the values, vertex after vertex
 *   +0x38             set by the setters (swvVertexArray_SetShortsValue, swvVertexArray_SetBytesValue,
 *                     swvVertexArray_SetFixed, swvVertexArray_SetComponent; GUESS: changed;
 *                     swvVertexArray_UpdateBounds clears it)
 *   +0x3c             the largest magnitude of the values (swvVertexArray_UpdateBounds)
 *   +0x40 .. +0x48    each component's maximum, +0x4c .. +0x54 its minimum (3 components only;
 *                     swvVertexArray_ScaledMax / swvVertexArray_ScaledMin) */

/* ---- PolygonMode (class 20), the native object (no struct yet) --------------------------------
 * +0x1c, its flags word (GUESS: the names, JSR-184 PolygonMode; swvPolygonMode_SetFlags and the
 * setters):
 *   0x007             culling: 1 CULL_BACK, 2 CULL_FRONT, 4 CULL_NONE (0xa0, 0xa1, 0xa2)
 *   0x018             winding: 8 WINDING_CCW, 0x10 WINDING_CW (0xa8, 0xa9)
 *   0x060             shading: 0x20 SHADE_FLAT, 0x40 SHADE_SMOOTH (0xa4, 0xa5)
 *   0x180             two-sided lighting: 0x80 off, 0x100 on
 *   0x200 / 0x400     local camera lighting / perspective correction (on when set)
 * The names of the last three (GUESS, but firm): the BREW-facing slots 18 - 27 are exactly JSR-184 1.1's
 * twelve PolygonMode methods less the two it adds ("Since M3G 1.1": isLocalCameraLightingEnabled and
 * isPerspectiveCorrectionEnabled), i.e. 1.0's ten (kh_types.h SwervePolygonModeVtbl: only two-sided
 * lighting has a getter, swvPolygonMode_TwoSidedLighting), and the M3G reader swvM3G_ReadPolygonMode reads
 * them in the file format's order (M3G file format 11.20: culling, shading, winding, then the three
 * flags). The values are JSR-184 1.1's (CULL_BACK 160 ... WINDING_CW 169). */

/* ---- Material (class 15), the native object (no struct yet) ------------------------------------
 * Its colours (GUESS: the names, JSR-184 Material; swvMaterial_Color, swvMaterial_SetColorValue), ARGB
 * words, by target (JSR-184 1.1, Material: AMBIENT 0x400, DIFFUSE 0x800, EMISSIVE 0x1000, SPECULAR
 * 0x2000; setColor takes an OR of them, and keeps the alpha of the diffuse colour only):
 *   +0x1c             the ambient colour (stored without its alpha)
 *   +0x20             the diffuse colour (the only one with its alpha)
 *   +0x24             the emissive colour (without its alpha)
 *   +0x28             the specular colour (without its alpha) */

/* ---- Image2D (class 10), the native object (no struct yet) -------------------------------------
 * The fields its accessors read (GUESS: the names; swvImage2D_AlphaStride, _ColourStride,
 * _AlphaPlane, _StorageFormat, _Width, _Height, _Palette, _Indices):
 *   +0x20             the data: the RGB565 pixels, then (at +0x3c) the alpha plane; for a palettised
 *                     image the palette (+0x2c) and the indices (+0x30) instead of the pixels
 *   +0x2c             the palette's offset in the data (RGB565, at most 256 entries), -1 when none; its
 *                     alpha is then the alpha plane, a byte an entry
 *   +0x30             the index plane's offset in the data (a byte a pixel), -1 when none
 *   +0x34             the width (swvImage2D_Width), also the row pitch in pixels (the colour rows are
 *                     twice it in bytes, the alpha rows it)
 *   +0x38             the height (swvImage2D_Height)
 *   +0x3c             the alpha plane's offset in the data, -1 when there is none
 *   +0x40             the JSR-184 format (SwerveImageFormat: ALPHA 0x60, LUMINANCE 0x61, LUMINANCE_ALPHA
 *                     0x62, RGB 0x63, RGBA 0x64; swvImage2D_BytesPerPixel gives the bytes a pixel,
 *                     swvImage2D_ConvertPixel turns one into the RGB565 colour and the alpha)
 *   +0x44             mutable (swvImage2D_InitEmptyValue sets it; swvImage2D_IsMutable;
 *                     swvGraphics3D_BindImageValue, Graphics3D.bindTarget of an Image2D, wants it)
 * The plain Image2D ends there (0x48 bytes: swvImage2D_Clone allocates that and copies it with swvImage2D_CopyFrom).
 * From +0x48 the fields depend on the kind of image (subclasses). The DepthImage (class 24, internal
 * type 24; GUESS: the name, Swerve's own class: an RGB image with a depth value a pixel):
 *   +0x48             the depth plane, a halfword array (+0x4c the items, +0x50 the count: width *
 *                     height); swvDepthImage_InitValue / swvDepthImage_SetValue fill it from a second
 *                     plane after the pixels (two bytes a pixel), swvDepthImage_InitEmptyValue with 0xffff
 *   +0x58 / +0x5c     the depth scale (at least 0) and offset (floats; slots 32 - 35): d * scale +
 *                     offset is a value's eye-space depth, 0 the far plane
 *   +0x60             the plane still holds those values: swvDepthImage_ConvertDepth turns them into
 *                     z-buffer values for the camera once and clears it; bound as a rendering target
 *                     (swvGraphics3D_BindImageValue) the plane is the Graphics3D's depth buffer (+0x90)
 *                     and it is cleared
 * The Background clear (swvRenderer_ClearBackground) copies a DepthImage background's converted plane
 * into the z-buffer, so a pre-rendered picture hides what is drawn behind it.
 * The procedural image (0x198 bytes: swvProceduralImage_New and swvProceduralImage_Clone allocate it,
 * swvProceduralImage_Construct its constructor, swvProceduralImage_Destroy its destructor, swvProceduralImage_CopyFrom
 * its copy, swvM3G_ReadProceduralImage its M3G reader; swvProceduralImage_Generate fills it when due,
 * from swvProceduralImage_Width / Height / Indices):
 *   +0x48             its random generator (swvRandom_Construct, 0xc bytes: +0 a vtable, set again to
 *                     0x010020a0 by the constructor; swvRandom_Next): +0x4c the seed (0x31417926),
 *                     +0x50 the state, reset from the seed before each fill (the same image every time)
 *   +0x54 / +0x58     the log2 of the width and the height (7 and 7, 128 x 128, from the constructor;
 *                     swvProceduralImage_Generate resizes the image, swvImage2D_Resize, when they
 *                     differ)
 *   +0x5c             the noise's roughness (0 .. 15): levels of the midpoint grid coarser than the
 *                     larger size >> it are plain noise, finer ones the mean of their corners plus
 *                     noise, halved each level
 *   +0x60             the turbulence (16.16): how far the noise moves each pixel's sample point
 *   +0x64             the pattern (0 .. 5): 2 bricks, 3 a checkerboard turned in its odd cells, 4
 *                     offset cells split in three (GUESS: hexagons), 5 rings; else plain cells
 *   +0x68 / +0x6c     the log2 of a cell's width and height
 *   +0x70, +0x88,     four array holders of 0x18 bytes (swvProceduralImage_ConstructArray; GUESS: their
 *   +0xa0, +0xb8      use: curves, swvProceduralImageArray_Evaluate): +0 the vtable 0x01001DF0 (slot
 *                     +0 swvProceduralImage_DestroyArray), +4 the curve's kind (GUESS: smooth when
 *                     set), at +8 an engine dynamic array of 8-byte elements (vtable 0x01002348;
 *                     16.16 (x, y) points), +0xc its items, +0x10 their count; +0x70 / +0x88 warp
 *                     the x by the y and the y by the x, +0xa0 / +0xb8 shape the two blend factors
 *   +0xe0, +0x120     two sets of 16 weights (16.16; the reader reads those its mask sets, else 0): a
 *                     pixel's 16 features (position, warped position, cell position and distances,
 *                     angle, noise, hashes) weighted into two blend factors
 *   +0x160 .. +0x18c  two colour pairs (swv_ColourFromRGB, three words each): the first factor blends
 *                     +0x16c to +0x160 and +0x184 to +0x178, the second the two results
 *   +0x190            set: no fill
 *   +0x194            the fill is due (1 from the constructor, the copy and the reader;
 *                     swvProceduralImage_Generate clears it after a fill; GUESS:
 *                     swvProceduralImage_SetPoint sets it when a parameter changes)
 * Its vtable (offsets from the table, like every engine vtable): +0x24 / +0x28 the width and height
 * (GUESS: getWidth / getHeight, swvProceduralImage_Width / GetHeight), +0x30 the pixels (swvImage2D_Pixels
 * calls it; the BREW-facing slot 25, swvImage2D_GetPixels, returns them). A Texture2D's image (its +0x2c;
 * swvTexture2D_SetImageValue, JSR-184 1.1 Texture2D.setImage, and the loader's swvM3G_ReadTexture2D) must
 * have a width and height that are powers of two (swv_IsPowerOfTwo) up to 1024 (the engine's maximum; the
 * spec leaves it to the implementation); the texture's +0x24 the blend colour, +0x28 the blending, +0x30 /
 * +0x34 the wrapping S / T, +0x38 the level filter, +0x3c the image filter (JSR-184's values). */

/* ---- Background (class 4), the native object (no struct yet) ---------------------------------
 * The fields the Background clear (swvRenderer_ClearBackground) reads (GUESS: the names, from JSR-184;
 * the BREW slots 18 - 33, kh_types.h SwerveBackgroundVtbl, swvBackground_GetColor ..
 * swvBackground_SetCrop, read and write them as JSR-184 1.1, Background says):
 *   +0x1c             the colour, ARGB (alpha >> 24 into the alpha buffer, the rest as RGB565)
 *   +0x20             the image (an Image2D, RGB or RGBA, or NULL; swvBackground_SetImageValue)
 *   +0x24 / +0x28     the x and y image modes: BORDER 0x20, REPEAT 0x21
 *   +0x2c .. +0x38    the crop rectangle: x, y, width, height (floats: setCrop converts the ints, the
 *                     getters round and clamp them back, swv_RoundToInt32Clamped)
 *   +0x3c / +0x40     the colour clear and the depth clear enables, as the clear uses them (+0x3c
 *                     gates the colour, +0x40 the depth). GUESS, a latent engine bug:
 *                     swvM3G_ReadBackground stores the M3G record's depthClearEnabled at +0x3c and
 *                     colorClearEnabled at +0x40 (M3G file format, Background: depth first), so a
 *                     loaded Background has the two swapped */

/* ---- Camera (class 5), the native object (no struct yet) ---------------------------------------
 * Its fields past the Node part (GUESS: the names; swvM3G_ReadCamera, M3G file format section 11.5):
 *   +0x88             the projection type: GENERIC 0x30, PARALLEL 0x31 (orthographic), PERSPECTIVE 0x32
 *   +0x8c             the matrix stale: set by setParallel / setPerspective, cleared by
 *                     swvCamera_UpdateProjection (which rebuilds +0x94) and setGeneric
 *   +0x90             set by every projection setter (GUESS: a projection set;
 *                     swvGraphics3D_BindCameraAndLights binds the camera only when it is set)
 *   +0x94 .. +0xd7    the projection matrix (16 floats) and its classification word (+0xd4)
 *   +0xd8             fovy (PERSPECTIVE, degrees)
 *   +0xdc             the height (PARALLEL)
 *   +0xe0             the aspect ratio
 *   +0xe4 / +0xe8     near and far
 * Engine setters swvCamera_SetParallelValue / SetPerspectiveValue / SetGenericValue; getters
 * swvCamera_GetProjectionParamsValue / GetProjectionTransformValue. Its BREW slots 43 - 47
 * (swv_InitVtbl_Camera): getProjection(float[]), getProjection(Transform), setGeneric, setParallel,
 * setPerspective. */

/* ---- Fog (class 7), the native object (no struct yet) ------------------------------------------
 * Its fields (GUESS: the names; swvM3G_ReadFog, M3G file format section 11.7):
 *   +0x1c             the colour (0x00RRGGBB; JSR-184 1.1, Fog.setColor ignores the high 8 bits)
 *   +0x20             the density (a float, EXPONENTIAL)
 *   +0x24 / +0x28     near and far (floats, LINEAR)
 *   +0x2c             the mode: EXPONENTIAL 0x50, LINEAR 0x51; 0x4f GUESS no fog (the renderer and
 *                     swvRaster_SetFog skip it; no spec value)
 * The constructor (swvFog_Construct) sets JSR-184 1.1, Fog()'s defaults: LINEAR, density 1.0, near 0.0,
 * far 1.0, colour 0. No setter marks the Fog changed (no such field; compare the Light's +0xa8). Its BREW
 * slots 18 - 26 (swv_InitVtbl_Fog): get / set of the colour, density and mode, get of near and far,
 * setLinear (swvFog_SetLinearValue); setMode takes only 0x50 / 0x51, so 0x4f is never set there. */

/* ---- Light (class 13), the native object (no struct yet) ----------------------------------------
 * 0xac bytes (swvLight_New); its fields (GUESS: the names; swvM3G_ReadLight, M3G file format section
 * 11.13):
 *   +0x88 .. +0x90    the attenuation: constant, linear, quadratic (floats)
 *   +0x94             the colour (0x00RRGGBB)
 *   +0x98             the intensity (a float)
 *   +0x9c / +0xa0     the spot angle (degrees, 0 .. 90) and the spot exponent (0 .. 128), floats
 *   +0xa4             the mode: AMBIENT 0x80, DIRECTIONAL 0x81, OMNI 0x82, SPOT 0x83
 *   +0xa8             set by every setter (swvLight_Set*Value, swvLight_SetColor,
 *                     swvLight_SetScopeValue; GUESS: changed)
 * The constructor sets JSR-184 1.1, Light()'s defaults: DIRECTIONAL, white (0xffffff), intensity 1.0,
 * attenuation 1, 0, 0, spot angle 45.0, exponent 0; and +0xa8. Its BREW slots 43 - 52
 * (swv_InitVtbl_Light): get / set of the mode, colour, intensity, spot angle, spot exponent; 53 - 56
 * the attenuation (swvLight_GetConstantAttenuation .. swvLight_SetAttenuation). */

/* ---- Sprite3D (class 23), the native object (no struct yet) ------------------------------------
 * Internal object type 18; the Node part first (swv_types.h Node). Its own fields (JSR-184 1.1,
 * Sprite3D; M3G file format section 11.23, swvM3G_ReadSprite3D):
 *   +0x88 / +0x8c     the crop rectangle's height and width (int32s; magnitude at most 1024,
 *                     swvSprite3D_SetCropValue; the CROP animation clamps them,
 *                     swvSprite3D_SetAnimatedValue)
 *   +0x90 / +0x94     the crop rectangle's x and y (int32s)
 *   +0x98             the image (an Image2D; swvSprite3D_SetImageValue also resets the crop to it)
 *   +0x9c             the appearance (or NULL; swvSprite3D_SetAppearanceValue)
 *   +0xa0             scaled (a word, 0 or 1; isScaled)
 * Its BREW slots 43 - 53 (swv_InitVtbl_Sprite3D, kh_types.h SwerveSprite3DVtbl): swvSprite3D_Init ..
 * swvSprite3D_SetCrop. */

/* ---- Texture2D (class 25), the native object (no struct yet) -----------------------------------
 * Internal object type 17; the Transformable part first. Its own fields (JSR-184 1.1, Texture2D; M3G
 * file format section 11.24, swvM3G_ReadTexture2D):
 *   +0x24             the blend colour (0x00RRGGBB; swvTexture2D_SetBlendColor keeps the high byte)
 *   +0x28             the blending (FUNC_ADD 0xe0, BLEND, DECAL, MODULATE, REPLACE 0xe4)
 *   +0x2c             the image (an Image2D or a DepthImage; swvTexture2D_SetImageValue)
 *   +0x30 / +0x34     the S and T wrapping (WRAP_CLAMP 0xf0, WRAP_REPEAT 0xf1)
 *   +0x38 / +0x3c     the level filter (FILTER_BASE_LEVEL 0xd0, LINEAR, NEAREST 0xd2) and the image
 *                     filter (FILTER_LINEAR 0xd1, FILTER_NEAREST 0xd2)
 * Its BREW slots 31 - 41 (swv_InitVtbl_Texture2D, kh_types.h SwerveTexture2DVtbl): swvTexture2D_Init ..
 * swvTexture2D_SetFiltering. */

/* ---- the M3G reader, the Loader's stream parser (no struct yet) ------------------------------------
 * 0xe8 bytes (swvM3GReader_New / swvM3GReader_Construct); its engine vtables 0x01002410 at +0 and
 * 0x01002438 at +4. Its slots: +0x00 swvM3GReader_Destroy, +0x04 swvM3GReader_Begin, +0x08
 * swvM3GReader_Feed, +0x0c swvM3GReader_End, +0x10 swvM3GReader_Fail, +0x14 swvM3GReader_State, +0x18
 * the record reader (swvM3GReader_ReadRecords), +0x20 swvM3GReader_CollectRoots, +0x24
 * swvM3GReader_HasExternalReferences. Its fields (GUESS: the names; the file format's parts, M3G file
 * format sections 5 - 7, from swvM3GReader_Feed and swvM3GReader_ReadRecords):
 *   +0x0c             the first error code (-1 while there is none; swvM3GReader_Fail)
 *   +0x10             the current section's reader (swvSection_CreateStored / swvSection_CreateZlib)
 *   +0x14             0 for an M3G file identifier, 1 for Swerve's own ("\xbbSWERVE\xab\r\n\x1a\n");
 *                     swvLoader_IsSwerveFile hands it to the Loader of a referenced file (allowSwerve)
 *   +0x18             swvM3GReader_Begin's argument (non-zero: Swerve's identifier and the types
 *                     23, 24 allowed)
 *   +0x1c             the header's TotalFileSize (section 10.1; -1 before it)
 *   +0x24             the parser's own state (1 the file identifier, 2 a section's compression byte, ...)
 *   +0x28             the section index (-1 before the first): 0 takes only the header object, 1 the
 *                     external references when the header has them (sections 4, 10.1, 10.2)
 *   +0x2c             the bytes read
 *   +0x30 / +0x34     the section's TotalSectionLength / UncompressedLength (sections 6.2, 6.3)
 *   +0x38 / +0x3c     the section's Checksum read / the Adler-32 computed (section 6.5)
 *   +0x40             the Objects' bytes still to read (TotalSectionLength - 13)
 *   +0x44             the object bytes the record reader took (must equal +0x34)
 *   +0x48 / +0x54     the two file identifiers (section 5; 12 bytes each): constant byte strings
 *                     (swvByteString_Construct: +0 the vtable, +4 the bytes, +8 the length 12), the
 *                     M3G one "\xabJSR184\xbb\r\n\x1a\n" (swvM3GIdentifier_Construct, vtable 0x01002260)
 *                     and Swerve's "\xbbSWERVE\xab\r\n\x1a\n" (swvSwerveIdentifier_Construct, 0x01002264)
 *   +0x64             the read's state: 0 new, 1 begun, 2 reading, 3 ended, 4 failed
 *   +0x70 .. +0x78    the record reader's state, ObjectType byte and Length (section 7)
 *   +0x7c             the record stream (0x24 bytes), below
 *   +0xa0             the object table (an engine word array, vtable 0x01002598, slot +0
 *                     swvM3GObjectTable_Destroy: one entry for each object, the Header's 0, from
 *                     index 1 on; section 10.1)
 *   +0xb0             the referenced flags beside it (an engine word array: 1 for the Header, 0 for an
 *                     object until an ObjectIndex names it, swvM3G_ReadObjectIndex; JSR-184 1.1, Loader: the root
 *                     level objects are "those objects that are not referenced by any other objects")
 *   +0xc0             the root-level objects' indices (an engine word array, swvM3GReader_CollectRoots)
 *   +0xd0             the External References' indices (an engine word array, count +0xd8; section
 *                     10.2: swvM3GReader_HasExternalReferences, swvM3GReader_LastExternalReferenceURI)
 *   +0xe0             the native Header object (swvM3GReader_ReadHeaderObject), below
 * The section reader (+0x10) is one of two subclasses of an abstract base (swvSection_Construct, vtable
 * 0x0100200C: +0 swvSection_Destroy, +4 / +8 the pure virtual trap), one for each CompressionScheme
 * (section 6.1): 0 swvSectionStored_Construct (vtable 0x010022D4), 1 swvSectionZlib_Construct
 * (0x010022E0, +8 the zlib stream).
 * The native Header object (M3G file format section 10.1; 0x28 bytes, swvM3GHeader_Construct, vtables
 * 0x010021AC: +0 swvM3GHeader_Destroy, +4 swvM3G_ReadHeader; and 0x010021B4 at +4):
 *   +0x08             the reference count, 0 (as the Object3D's +8)
 *   +0x0c             hasExternalReferences (Boolean): swvM3GReader_ReadRecords then reads section 1 as the
 *                     external references (section 10.2)
 *   +0x10             TotalFileSize, copied to the reader's +0x1c
 *   +0x14             ApproximateContentSize
 *   +0x18             AuthoringField, an engine byte array of the String's UTF-8 bytes (0x10 bytes)
 * VersionNumber is checked (1.0, else error -1202) and not kept.
 * The record stream (+0x7c; swvM3GRecord_Construct, vtable 0x01002554: +0 swvM3GRecord_Destroy) holds one
 * record's Data (section 7) for the record readers:
 *   +0x04             an engine byte array of the record's bytes (its count +0xc is the record's Length;
 *                     swvM3GRecord_Begin / swvM3GRecord_Reset size it)
 *   +0x14             the read position (swvM3GRecord_ReadByte takes a Byte; error -1200 past the Length)
 *   +0x18             the write position (swvM3GRecord_Append; error -1200 past the Length)
 *   +0x1c / +0x20     the reader's object table (+0xa0) and referenced flags (+0xb0), for the
 *                     ObjectIndex reads (swvM3G_ReadObjectIndex: 0 null, 1 the Header and indices not yet loaded
 *                     error -1202)
 * The native External Reference (section 10.2, ObjectType 255; 0x24 bytes, swvExternalReference_New /
 * swvExternalReference_Construct, vtables 0x0100272C: +0 swvExternalReference_Destroy, +4
 * swvM3G_ReadExternalReference; and 0x01002734 at +4: +4 swvExternalReference_GetType), no Object3D
 * part ("Superclass data: none"):
 *   +0x08             the reference count
 *   +0x0c             the URI, an engine byte array of the String's UTF-8 bytes (0x10 bytes)
 *   +0x1c             0 (GUESS: unknown)
 *   +0x20             the object the reference stands for (the root-level object of the file the URI
 *                     names, section 10.2), released by the destructor; NULL until then */

/* ---- the lighting colour ---------------------------------------------------------------------------
 * Three int32, red, green, blue, in 8.8 fixed point (0x100 is 1.0; no struct yet). Made from the RGB
 * bytes of an ARGB word by swv_ColourFromRGB (0xff gives 0x100), worked on by swv_ColourAdd,
 * swv_ColourModulate, swv_ColourScale (by a 16.16 factor) and swv_ColourClamp (to 0 .. 1.0), and
 * packed into an RGB565 pixel by swv_ColourToRGB565. */

/* ---- zlib's z_stream (zlib.h) -----------------------------------------------------------
 * zlib 1.1.4's stream, 0x38 bytes on a 32-bit target (libpng's zstream): the in and out buffers, the
 * last error message (msg, set by the inflater to its static strings), the inflater's state, and the
 * allocator zalloc / zfree called with opaque (ZALLOC / ZFREE). */
typedef struct z_stream {
    uint8   *next_in;        /* +0x00 next input byte */
    uint32   avail_in;       /* +0x04 number of bytes available at next_in */
    uint32   total_in;       /* +0x08 total number of input bytes read so far */
    uint8   *next_out;       /* +0x0c next output byte */
    uint32   avail_out;      /* +0x10 remaining free space at next_out */
    uint32   total_out;      /* +0x14 total number of bytes output so far */
    char    *msg;            /* +0x18 last error message, NULL if no error */
    void    *state;          /* +0x1c the inflater's internal state */
    void *(*zalloc)(void *opaque, uint32 items, uint32 size);   /* +0x20 */
    void (*zfree)(void *opaque, void *address);                 /* +0x24 */
    void    *opaque;         /* +0x28 passed to zalloc and zfree */
    int32    data_type;      /* +0x2c */
    uint32   adler;          /* +0x30 adler32 of the uncompressed data */
    uint32   reserved;       /* +0x34 */
} z_stream;

/* ---- zlib's inflate_huft (inftrees.h) -----------------------------------------------------
 * zlib 1.1.4's Huffman table entry, 8 bytes on a 32-bit target: built by huft_build. exop: the extra
 * bits or operation (0 a literal, 0x60 the end of block, 16 + 64 + extra bits a length or distance,
 * 128 + 64 an invalid code; in a link, the subtable's bits), bits: the bits of this code or subcode,
 * pad: zlib's union with a uInt, padding the entry to a power of two, base: the literal, the length or
 * distance base, or the subtable's offset. */
typedef struct inflate_huft {
    uint8    exop;           /* +0x00 */
    uint8    bits;           /* +0x01 */
    uint16   pad;            /* +0x02 */
    uint32   base;           /* +0x04 */
} inflate_huft;

/* ---- zlib's inflate_blocks_state (infutil.h) --------------------------------------------
 * zlib 1.1.4's blocks state, 0x40 bytes: mode (inflate_block_mode: TYPE 0, LENS, STORED, TABLE, BTREE,
 * DTREE, CODES 6, DRY, DONE, BAD 9), sub is zlib's union (left; trees: table, index, blens, bb, tb;
 * decode: codes), then the bit buffer, the tree space, the sliding window and the check function
 * (adler32 or NULL) with its value. */
typedef struct inflate_blocks_state {
    int32    mode;           /* +0x00 */
    uint32   sub[5];         /* +0x04 the submode's union */
    uint32   last;           /* +0x18 true if this block is the last block */
    uint32   bitk;           /* +0x1c bits in bit buffer */
    uint32   bitb;           /* +0x20 bit buffer */
    inflate_huft *hufts;     /* +0x24 single malloc for tree space */
    uint8   *window;         /* +0x28 sliding window */
    uint8   *end;            /* +0x2c one byte after sliding window */
    uint8   *read;           /* +0x30 window read pointer */
    uint8   *write;          /* +0x34 window write pointer */
    uint32 (*checkfn)(uint32 check, const uint8 *buf, uint32 len);   /* +0x38 */
    uint32   check;          /* +0x3c check on output */
} inflate_blocks_state;

/* ---- zlib's inflate_codes_state (infcodes.c) -------------------------------------------
 * zlib 1.1.4's codes state, 0x1c bytes: made by inflate_codes_new, freed by inflate_codes_free. sub
 * is zlib's union (code: the tree pointer and the bits needed; lit: the literal; copy: the extra bits
 * to get and the distance); pad is the compiler's padding before ltree. */
typedef struct inflate_codes_state {
    int32    mode;           /* +0x00 inflate_codes_mode, START 0 */
    uint32   len;            /* +0x04 */
    uint32   sub[2];         /* +0x08 the submode's union */
    uint8    lbits;          /* +0x10 ltree bits decoded per branch */
    uint8    dbits;          /* +0x11 dtree bits decoded per branch */
    uint8    pad[2];         /* +0x12 */
    inflate_huft *ltree;     /* +0x14 literal / length / end-of-block tree */
    inflate_huft *dtree;     /* +0x18 distance tree */
} inflate_codes_state;

/* ---- zlib's internal_state (inflate.c) ---------------------------------------------------
 * zlib 1.1.4's inflate state, 0x18 bytes (z_stream's state): mode (inflate_mode: METHOD 0, FLAG, DICT4,
 * DICT3, DICT2, DICT1, DICT0, BLOCKS 7, CHECK4, CHECK3, CHECK2, CHECK1, DONE 12, BAD 13), sub is zlib's
 * union (method: sub[0]; check: was sub[0], need sub[1]; marker: sub[0]), nowrap set for a raw stream
 * (no zlib header or Adler-32), the window bits and the blocks state. */
typedef struct internal_state {
    int32    mode;           /* +0x00 */
    uint32   sub[2];         /* +0x04 the submode's union */
    int32    nowrap;         /* +0x0c */
    uint32   wbits;          /* +0x10 log2(window size) (8..15) */
    inflate_blocks_state *blocks;   /* +0x14 */
} internal_state;

/* ---- the engine's inflater ('ZLIB') ---------------------------------------------------------------
 * 1036 bytes (helper_malloc), made by swvInflater_Open, fed by swvInflater_Feed, torn down by
 * swvInflater_Close; the zlib section reader keeps its pointer at +8. tag: FOUR_CHARACTER_TAG_ZLIB, the
 * only kind; sink: the object the inflated bytes go to (swvSink_Write, the sink's slot +0x18); stream:
 * zlib's z_stream (helper_malloc, 0x38 bytes); output: each inflate round's output. */
typedef struct SwvInflater {
    uint32    tag;            /* +0x000 */
    void     *sink;           /* +0x004 */
    z_stream *stream;         /* +0x008 */
    uint8     output[0x400];  /* +0x00c */
} SwvInflater;

/* ---- the PNG in memory (swvPng_ReadFromMemory's io_ptr) ---------------------------------------------
 * On swvLoader_DecodePng's stack: the next byte to read and the end of the PNG. */
typedef struct SwvPngMemoryReader {
    const uint8 *next;        /* +0x00 */
    const uint8 *end;         /* +0x04 */
} SwvPngMemoryReader;

/* ---- an integer rectangle ------------------------------------------------------------------
 * The engine's (BREW's AEERect has 16-bit fields): the Graphics3D's target, clip and viewport, cut by
 * swv_RectIntersect. GUESS: the names. */
typedef struct SwvRect {
    int32    x;              /* +0x00 */
    int32    y;              /* +0x04 */
    int32    width;          /* +0x08 */
    int32    height;         /* +0x0c */
} SwvRect;

/* ---- the software rasteriser's context (no struct yet) --------------------------------------
 * 700 bytes, engine vtable 0x0100240C (slot +0 swvRaster_Destroy, its only one); constructor
 * swvRaster_Construct, made by the renderer factory swvRenderer_New and kept at the renderer's +8.
 * The fields the triangle code is known to use (GUESS: the names):
 *   +0x04             the span's y (its parity picks the dither row)
 *   +0x08 / +0x0c     the span's rows of the colour buffer (RGB565) and the z-buffer, 16 bits a pixel
 *   +0x10 / +0xdc     the span's first x and its end
 *   +0x1c / +0x4c     the depth at the first pixel (compared as >> 12) and its step per pixel
 *   +0x38 .. +0x40    the red, green, blue the Gouraud span routines interpolate (16.16, 1.0 = 0x10000)
 *   +0x44             the alpha (0xff00 = opaque; swv_SpanFillGouraudAlpha, swv_SpanFillGeneric)
 *   +0x48             the fog value (16 bits, from the vertices' fog bytes * 0x101; >> 3 the factor,
 *                     0 .. 0x1fff), with flag 0x200
 *   +0x68 .. +0x74    the steps per pixel of red, green, blue and alpha
 *   +0x148 .. +0x154  4 RGB565 pixels (a word each): the flat colour's 2x2 dither (swv_SetupFlatDither),
 *                     word (x & 1) + (y & 1) * 2 (swv_SpanFillFlatDithered)
 *   +0x158 / +0x18c   the image format of texture unit 0 / 1 (a unit is 0x34 bytes): the JSR-184
 *                     Image2D RGB 99, RGBA 100; 0x5f when the unit is unused (GUESS)
 *   +0x15c / +0x190   the texture blending of unit 0 / 1: the JSR-184 Texture2D FUNC_ADD 0xe0,
 *                     BLEND 0xe1, DECAL 0xe2, MODULATE 0xe3, REPLACE 0xe4
 *   +0x160 .. +0x168  unit 0's blend colour, red, green, blue, each the byte << 8 (swvRaster_SetTexture)
 *   +0x16c / +0x170   unit 0's image width and height log2 (-1 unless both are powers of two)
 *   +0x174 / +0x178   unit 0's image width and height (swvRaster_SetImageTexture)
 *   +0x17c            unit 0's wrap flags: 0x80 WRAP_CLAMP (0xf0) in S, 0x100 in T
 *   +0x180            unit 0's RGB565 pixels, or its palette when +0x188 is set
 *   +0x184            unit 0's alpha plane (NULL: none)
 *   +0x188            unit 0's palette indices (NULL: not palettised); swvRaster_DrawBackgroundImage
 *                     reads unit 0
 *   +0x1c0 / +0x1c4   the depth's steps per pixel in x and y (swv_RasterTriangleGradients), +0x1c8 ..
 *                     +0x1ec the colours', the fog's (+0x1e0) and the alpha's (+0x1e8) the same way
 *   +0x1f0 + 0x34 n   unit n's span subdivision (perspective), +0x1f4 .. +0x1fc its three q, +0x200 ..
 *                     +0x220 the steps of q, s q and t q
 *   +0x258            the flags: 1 colour write, 2 smooth shading (cleared when the three vertex
 *                     colours are equal), 4 textured, 8 GUESS: affine texturing (swvRaster_SetTexture
 *                     sets it unless the PolygonMode's perspective correction is on), 0x20 depth test,
 *                     0x40 depth write, 0x200 fog (swvRaster_SetFog: each pixel's colour moved toward
 *                     the fog colour by the factor), 0x800 alpha write (0x400 GUESS: colour clamping
 *                     needed); each triangle starts from the template +0x28c
 *   +0x25c            the alpha threshold (a pixel is drawn where alpha >> 8 >= it)
 *   +0x260 / +0x264   the 8-bit alpha buffer and its row stride (written with flag 0x800;
 *                     swvRaster_SetAlphaTarget, from the Graphics3D's +0x8c / +0x88: NULL for a
 *                     raw-bitmap target)
 *   +0x268            the blending: the JSR-184 CompositingMode ALPHA 0x40, ALPHA_ADD 0x41, MODULATE
 *                     0x42, MODULATE_X2 0x43, REPLACE 0x44
 *   +0x26c            the texture units in use (one past the last unit on; swvRaster_SetTexture)
 *   +0x270 .. +0x278  the fog colour, red, green, blue, each the byte << 8 (swvRaster_SetFog)
 *   +0x27c            the colour buffer (RGB565; swvRaster_SetTarget sets it, +0x280 .. +0x288,
 *                     +0x2a0 and +0x2a8; swvRaster_SetPixels sets it alone); a span's row (+0x08)
 *                     is +0x27c + +0x288 * y
 *   +0x280 / +0x284   the target's width and height (swv_FillRect clips to them)
 *   +0x288            the colour buffer's row stride, in bytes
 *   +0x28c            the flags template (as +0x258; swvRaster_SetFog sets and clears 0x200)
 *   +0x290 .. +0x298  the triangle's three vertices (swv_RasterTriangle); a vertex is 0x3c bytes, its
 *                     +0x0c / +0x10 / +0x14 the red, green, blue in 16.16 (1.0 = 0x10000),
 *                     +0x18 the alpha (a byte), +0x19 the fog byte (0xff all fog)
 *   +0x2a0            the 16-bit depth buffer, a row width * 2 bytes (swvRaster_SetTarget;
 *                     swv_RasterTriangleSetup points a span's +0x0c into it, swv_RasterQuadBlit reads it)
 *   +0x2a8            the depth buffer flag (swvRaster_SetTarget, swvRaster_SetDepthBufferEnabled;
 *                     swvRaster_SetCompositingMode does the depth test and write only when it is set)
 *   +0x2ac .. +0x2b4  the depth offset: on, factor, units (JSR-184 1.1, CompositingMode.setDepthOffset;
 *                     swv_RasterTriangleGradients moves the vertices' z by it)
 *   +0x2b8            the span routine swv_RasterTriangleSetup picked (swv_SpanFillGeneric,
 *                     swv_SpanFillFlatDithered, swv_SpanFillGouraud, swv_SpanFillGouraudAlpha,
 *                     swv_SpanFillTextured, swv_SpanFillTexturedGeneric, swv_SpanFillTexturedModulated, swv_SpanFillTexturedBlended) */

/* ---- the engine's static vtables ---------------------------------------------------------------
 * At 0x01001dac - 0x01002890 (the constructors store them; each word an offset from the table's start to
 * the method, some to this-adjusting thunks, sub r0, r0, #n / b, kept among the tables). Every class of
 * engine object, the scene objects too, has two, one after the other:
 *   the first, at the object's +0: +0x0 the destructor (the object, deleting), +0x4 the M3G record reader
 *   (the object, the stream: swvM3G_Read*; the abstract bases' 0x01000128, the pure virtual trap,
 *   raise_signal_and_exit with 12, GUESS SIGPVFN; the RayIntersection's empty, it has no record;
 *   the Graphics3D's is its getType, swvGraphics3D_GetType, called directly);
 *   the second, 8 bytes on, at the object's +4: +0x0 and +0x4 thunks (sub r0, r0, #4 / b) to the
 *   destructor and to getType (swv<Class>_GetType, 0x01026100 - 0x010261ec, the SwerveObjectType), then
 *   the class's other methods.
 * Two of the first table's later slots (offsets from its start, the object's +0 table):
 *   +0x1c SetAnimatedValue (object, property, components, values): sets an animated property from the
 *         values swvObject3D_AnimateValue blended, a class taking its own and passing the rest to its
 *         base's: Object3D swvObject3D_SetAnimatedValue (none) for Image2D, DepthImage, Appearance,
 *         ProceduralImage, PolygonMode, VertexArray, AnimationTrack, CompositingMode, KeyframeSequence,
 *         TriangleStripArray, AnimationController; Material swvMaterial_SetAnimatedValue; Texture2D
 *         swvTexture2D_SetAnimatedValue, Background swvBackground_SetAnimatedValue, MorphingMesh
 *         swvMorphingMesh_SetAnimatedValue, Transformable swvTransformable_SetAnimatedValue (no table of
 *         its own: Texture2D's and Node's pass to it), VertexBuffer swvVertexBuffer_SetAnimatedValue, Fog
 *         swvFog_SetAnimatedValue, Node swvNode_SetAnimatedValue (Mesh, SkinnedMesh, Group), Light
 *         swvLight_SetAnimatedValue, World swvWorld_SetAnimatedValue (a jump to Node's), Camera
 *         swvCamera_SetAnimatedValue, Sprite3D swvSprite3D_SetAnimatedValue
 *   +0x20 IsAnimatable (object, property), as SWV_ANIM_BIT's note above
 *   +0x28 SetScope (node, scope), the Node classes': swvNode_SetScopeValue, the Light's
 *         swvLight_SetScopeValue (it marks the Light changed too); swvNode_SetScope calls it
 * By type, each class's first table (its getType's thunk is at +0xc):
 *     1 AnimationController 0x0100248C  2 AnimationTrack 0x0100229C       3 Appearance 0x01001F74
 *     4 Background 0x01001FD4           5 Camera 0x01002810               6 CompositingMode 0x010022EC
 *     7 Fog 0x01002678                  8 PolygonMode 0x010020BC          9 Group 0x01002750
 *    10 Image2D 0x01001DAC             11 TriangleStripArray 0x01002454  12 Light 0x01002790
 *    13 Material 0x01001DF4            14 Mesh 0x010026B0                15 MorphingMesh 0x010021C4
 *    16 SkinnedMesh 0x0100212C         17 Texture2D 0x01001F10           18 Sprite3D 0x01002850
 *    19 KeyframeSequence 0x01002360    20 VertexArray 0x01002174         21 VertexBuffer 0x01002210
 *    22 World 0x010027D0               23 ProceduralImage 0x0100206C     24 DepthImage 0x01001E64
 *    25 Graphics3D 0x0100201C          26 RayIntersection 0x01002324     27 Transform 0x01001F50
 *    28 Loader 0x01002430             255 ExternalReference 0x0100272C
 * Base classes' second tables give getType 0 directly (swvObject3D_GetType). The containers (the dynamic
 * arrays and other small classes) have one small table (slot +4 swvArray_Reserve in most). An earlier
 * reading had cut the tables at the wrong starts (0x0100235C, one slot, run into the KeyframeSequence's
 * 0x01002360).
 * The renderer's (0x01002398; constructor swvRenderer_Construct, GUESS JSR-184 Graphics3D):
 *   +0x00 swvRenderer_Destroy                +0x1c swvRenderer_BindLights
 *   +0x04 swvRenderer_ResetVertexStages      +0x20 swvRenderer_RenderSubmesh
 *   +0x08 swvRenderer_BindGraphics3D         +0x24 swvRenderer_RenderNode
 *   +0x0c swvRenderer_SetTargetPixels        +0x28 swvRenderer_RenderWorld
 *   +0x10 swvRenderer_SetViewport            +0x2c swvRenderer_Kind (returns 2)
 *   +0x14 swvRenderer_ClearBackground        +0x30 swvRenderer_DrawSprite3D
 *   +0x18 swvRenderer_BindCamera
 * Its +0x04 is its Graphics3D native object (swvRenderer_BindGraphics3D); +0x08 its raster; +0x9ac
 * its depth buffer array (16-bit items +0x9b0, count +0x9b4; GUESS: unused when the Graphics3D has its
 * own, +0x90; swvRenderer_DepthBuffer picks one); +0xf0 / +0xf4 the viewport's width and height << 19
 * (swvRenderer_SetViewport; swvRenderer_WindowVertex / swvRenderer_RasterVertex scale by them to window
 * coordinates, 28.4).
 * For a draw (swvRenderer_RenderNode, swvRenderer_RenderSubmesh, swvRenderer_RenderWorld; GUESS: the
 * names): +0x0c the alpha factor (1.0 to start; swvRenderer_DrawRenderList sets each render list item's);
 * +0x10 the render list (swvRenderer_BuildRenderList; an engine dynamic array, items +0x14, 0x14 bytes
 * each: +4 the next item's index, +8 the submesh, +0xc the alpha factor, +0x10 the node); +0x24 the view
 * matrix (the camera's inverse) and +0x68 the projection times it (0x44-byte float matrices;
 * swvRenderer_BindCamera, the vtable +0x18, sets them, +0xac the projection and +0xad8 .. +0xae0 the
 * camera's world position); +0xfc / +0x100 the z scale and offset from the depth range; +0x104 1 when the
 * camera's projection is degenerate (PARALLEL or PERSPECTIVE, near equal to far: nothing is drawn); +0x108
 * the camera's scope; +0x36c the VertexBuffer drawn; +0x98c the light list (swvRenderer_BindLights: an
 * engine dynamic array of 0x90-byte entries, items +0x990, count +0x994, one per light that adds to the
 * draw); +0x9c0 the World drawn.
 * The Graphics3D native object (class 25, first table 0x0100201C: +0 swvGraphics3D_Destroy; constructor
 * swvGraphics3D_Construct; +0xa8 its renderer, made by swv_Graphics3D_New) has the target, clip and
 * viewport fields (an earlier reading gave them to the renderer; GUESS: the names; each rectangle an
 * SwvRect):
 *   +0x0c             the target's rectangle: 0, 0, its width and height (swv_Graphics3D_bindTarget,
 *                     swvGraphics3D_BindImageValue)
 *   +0x1c / +0x20     the target's row stride (bytes) and pixels (RGB565; swvGraphics3D_SetTargetPixels
 *                     sets +0x20 alone, and the raster gets +0x44 as it was: swvGraphics3D_SetClip makes
 *                     +0x44)
 *   +0x24             the clip (swvGraphics3D_SetClip)
 *   +0x34             the target cut to the clip (swv_RectIntersect); +0x44 the address of its first
 *                     pixel, 0 when it is empty
 *   +0x48             the viewport (swvGraphics3D_SetViewportValue: its width and height 1 .. 1024,
 *                     else -1301; JSR-184 1.1, Graphics3D.setViewport)
 *   +0x58 / +0x5c     the viewport's x, y less +0x34's; +0x60 / +0x64 its width and height
 *   +0x68             1 when the viewport is cut by the clipped target (+0x6c is not all of it)
 *   +0x6c             the clipped target cut to the viewport (swvGraphics3D_ClipViewport); +0x80 1
 *                     when not empty
 *   +0x7c             1 when +0x6c must be made again (swvGraphics3D_SetClip,
 *                     swvGraphics3D_SetViewportValue set it; swvGraphics3D_ClipViewport clears it)
 *   +0x84             an RGBA image target (swvGraphics3D_BindImageValue); +0x88 / +0x8c its alpha
 *                     plane's stride and the plane (swvRenderer_BindGraphics3D hands them to the raster,
 *                     swvRaster_SetAlphaTarget)
 *   +0x90             a DepthImage target's depth plane (its +0x4c; the image vtable +0x2c gives 0x18)
 *   +0x9c             the depth buffer flag; +0xa0 / +0xa4 the ANTIALIAS and DITHER hints, 0 or 1
 *                     (swvGraphics3D_SetTargetHintsValue)
 *   +0xac             the current camera (a native Camera; -1300 without one for the immediate render
 *                     calls, swvGraphics3D_RenderNodeValue, swvGraphics3D_RenderSubmeshValue)
 *   +0xf4             the current lights, an engine dynamic array of native Lights (vtable 0x010023F8,
 *                     slot +0 swvGraphics3DLightArray_Destroy; items +0xf8, count +0xfc, capacity
 *                     +0x100; swvGraphics3D_AddLightValue, swvGraphics3D_SetLightValue,
 *                     swvGraphics3D_ResetLightsValue)
 *   +0x104            their transforms, an engine dynamic array of float matrices (vtable 0x010023E4,
 *                     slot +0 swvGraphics3DLightTransformArray_Destroy, the element destructor
 *                     swv_Matrix4Destroy; 0x44 bytes each: items +0x108, count +0x10c, capacity
 *                     +0x110), in step with +0xf4; both made by the constructor swvGraphics3D_Construct
 * The M3G reader's 0x01002410 (10 slots) is the other long one.
 * 0x010027D8, the World's second table, is its two thunks only (an earlier reading took it for a long
 * one: its later words are the World's first table's, 0x010027D0, from +0x10). */

/* ---- the engine's float transform matrix (no struct yet) ----------------------------------------
 * 0x44 bytes, 17 words: [0x00] .. [0x0f] 16 floats (uint32 bits), [0x10] the classification word.
 * Held by the native Transform (+0xc), the Camera (its projection, +0x94), the skin's bone sets and
 * swvGroup_PickCameraValue's transforms. [12] .. [14] are the translation and [3], [7], [11], [15] the
 * projective part, (0, 0, 0, 1) when the matrix is affine (swv_Matrix4TransformPoint: x' = [0] x + [4] y
 * + [8] z + [12]). swv_Matrix4Classify makes the word ("near": within about 1.5e-5):
 *   1     general: [3], [7], [11] not near 0 or [15] not near 1.0
 *   3     affine, with a translation
 *   7     affine, no translation; [1], [2], [4], [6], [8], [9] not all near 0
 *   0xf   no translation, those six near 0, [0], [5], [10] not all near 1.0 (a scale)
 *   0x13  a translation only (the rest the identity's)
 *   0x3f  the identity (swv_Matrix4SetIdentity sets it too)
 *   0x20  set by swv_Matrix4Invert (overwritten by its identity's) and swvGroup_PickCameraValue before
 *         swvNode_TransformTo fills the matrix; swv_Matrix4Transpose, swv_Matrix4Invert and
 *         swv_Matrix4TransformPoint treat it as 0x3f (GUESS: the identity bit alone)
 * GUESS: the bits mean 1 classified, 2 affine, 4 no translation, 8 diagonal, 0x10 unit, 0x20 identity.
 * Users: swv_Matrix4SetIdentity, swv_Matrix4Copy (allocating), swv_Matrix4Assign (the plain copy),
 * swv_Matrix4Equal (bit for bit, the word first), swv_Matrix4Invert, swv_Matrix4Transpose,
 * swv_Matrix4Classify, swv_Matrix4TransformPoint (a point by it, by the word). */

/* ---- the engine's fixed-point matrix (no struct yet) --------------------------------------------
 * 0x50 bytes, 20 words (GUESS: the names; swvVertexStage_TransformAll steps an array of them, one per
 * bone set, +0xe4 + set * 0x50):
 *   [0x00] .. [0x0f]  a 4x4 matrix by columns: x' = [0] x + [4] y + [8] z, y' from [1] / [5] / [9],
 *                     z' from [2] / [6] / [10], w' from [3] / [7] / [11]; [0xc] .. [0xf] the
 *                     translation column
 *   [0x10]            the right shift of the x', y', z' sums
 *   [0x11]            the right shift of w'
 *   [0x12]            the exponent the entries were scaled by (swvFixedMatrix_FromFloat makes them)
 *   [0x13]            not 0 when the fourth row is (0, 0, 0, 1): w' is [0xf] >> [0x11] alone
 * Users: swvVertexArray_TransformVertex (one vertex), swvVertexArray_TransformRange (a range),
 * swvFixedMatrix_TransformByte2 / swvFixedMatrix_TransformShort2 (2 components),
 * swvFixedMatrix_TransformByte3 / swvFixedMatrix_TransformShort3 (3, no w),
 * swvFixedMatrix_TransformBytes3 / swvFixedMatrix_TransformShorts3 (3, a run with w). */

/* ---- the renderer's clipping (no struct yet) ---------------------------------------------------
 * The renderer's (0x01002398) fields for drawing a triangle (GUESS: the names):
 *   +0x10c            the clip vertex array (an engine dynamic array: items +0x110, count +0x114)
 *   +0x11c            the raster vertices of the clipped polygon (0x3c bytes each;
 *                     swvRenderer_ClipTriangle)
 *   +0x340            the clip planes to test (bits 0 .. 5: x <= w, x >= -w, then y, then z)
 *   +0x344            not 0 when the VertexBuffer has a colour array (swvRenderer_DrawSubmesh)
 *   +0x358            the texture units in use (the texture coordinate sets per vertex)
 *   +0x374 / +0x378   the colour array's bytes and its stride, 3 (RGB) or 4 (RGBA; JSR-184 1.1,
 *                     VertexBuffer.setColors); swv_ColourFromBytes reads a vertex's red, green, blue
 *   +0x9c4            three renderer vertices, 0x5c bytes each: +0x00 .. +0x08 red, green, blue (8.8;
 *                     with a Material its emissive colour), +0x0c with a Material the diffuse (the vertex
 *                     colour when the Material tracks them, +0x2c), +0x18 with a Material its specular,
 *                     +0x38 a pointer to the transformed x, y, z, +0x40 w, +0x48 the alpha byte, +0x49
 *                     the fog byte, +0x58 1 once made
 * A clip vertex (0x44 bytes; swvRenderer_MakeClipVertex, swvRenderer_ClipPlane):
 *   +0x00 .. +0x0c    x, y, z, w
 *   +0x10             w scaled (swvRenderer_ClipTriangle's work)
 *   +0x14 .. +0x1c    red, green, blue (16.16)
 *   +0x20 / +0x21     the alpha and fog bytes
 *   +0x22             the texture coordinate sets (a byte)
 *   +0x24 / +0x34     the texture coordinate sets, four words each */

/* ---- RayIntersection (class 26), the native object (no struct yet) ----------------------------
 * 0x4c bytes (swvRayIntersection_New; swvPick_NewRecord makes the engine's shared pick record, kept in the
 * engine globals +0x30, swvPick_Record). Its tables: 0x01002324 at +0 (swvRayIntersection_Destroy;
 * swvM3G_ReadRayIntersection, empty: the M3G file format has no RayIntersection record) and 0x0100232C at
 * +4 (swvRayIntersection_GetType, 26); its base's 0x01002248 has the pure virtual trap for the reader.
 * The fields the Group.pick forms fill (JSR-184 1.1, RayIntersection; GUESS: the names):
 *   +0x0c             the intersected node (swvRayIntersection_SetIntersected sets it; the destructor
 *                     releases it; getIntersected)
 *   +0x10             the intersected submesh index (int32; getSubmeshIndex)
 *   +0x14             the distance (FLT_MAX before a pick; getDistance)
 *   +0x18 / +0x20     texture S and T, two units each (getTextureS / getTextureT, index 0 or 1)
 *   +0x28 .. +0x30    the surface normal's X, Y, Z (getNormalX / Y / Z)
 *   +0x34 / +0x40     the ray's origin and direction (swvRayIntersection_SetRay; RayIntersection.getRay)
 * The getters are the BREW slots 3 - 11 (swvRayIntersection_*, kh_types.h SwerveRayIntersectionVtbl).
 * The constructor clears the others and sets +0x30 and +0x48 to 1.0: the normal's and the direction's
 * Z, the spec's defaults (0 0 1). */

/* ---- engine globals ------------------------------------------------------------------------
 * Swerve has no writable statics either: swv_NewSwerve allocates this 0x24-byte block and
 * stores it in the *host applet* at GetAppInstance()+0x20 (KHApp.pSwerveGlobals). It also
 * replaces the applet's pFreeAppData (+0x1c) with its own clean-up (swv_FreeAppData), keeping
 * the old value here and restoring it in ISwerve_Release. */
typedef struct SwerveGlobals {
    uint32   field_00;        /* +0x00 read/written by swv_GetGlobal00 / swv_SetGlobal00 (0x01039910 /
                                 0x0103af88); meaning not identified */
    ISwerve *pSwerve;         /* +0x04 the ISwerve object (swv_GetSwerveObject 0x01039938) */
    void   **pVtblCache;      /* +0x08 0x74-byte array (29 entries): BREW vtables built per object type
                                 (swv_GetVtblCache 0x0103999c); freed in ISwerve_Release */
    void    *pfnSavedFreeAppData; /* +0x0c the applet's previous pFreeAppData */
    uint32   savedSectionDescriptors[5];
                              /* +0x10 .. +0x23 MMU first-level section descriptors as they were
                                 before swv_SetSectionWriteBack made them write-back (privileged mode
                                 only), 0 = free; put back by swv_RestoreSectionCaching */
} SwerveGlobals;

#endif /* SWV_TYPES_H */
