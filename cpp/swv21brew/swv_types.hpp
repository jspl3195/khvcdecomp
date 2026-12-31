/*
 * swv_types.hpp - the engine's shared types (from swv_types.h): the class ids, object types, error codes, animation
 * targets, the ISwerve / ISwerveObject / IGraphics3D vtables the engine fills at run time, the globals.
 */
#ifndef SWV_TYPES_HPP
#define SWV_TYPES_HPP
#include "../rt/rt.hpp"
#define COMMON_H   /* the C tree's common.h: its types come from brew.hpp (C++ has bool); what zlib / libpng need: */
typedef unsigned char byte;
typedef long long int64; typedef unsigned long long uint64;   /* the run-time division helpers' prototypes */
extern "C" {
#include "../../zlib/zlib.h"
}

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

typedef enum SwerveAnimTarget {
    SWV_ANIM_ALPHA = 0x100,           SWV_ANIM_AMBIENT_COLOR = 0x101,   SWV_ANIM_COLOR = 0x102,
    SWV_ANIM_CROP = 0x103,            SWV_ANIM_DENSITY = 0x104,         SWV_ANIM_DIFFUSE_COLOR = 0x105,
    SWV_ANIM_EMISSIVE_COLOR = 0x106,  SWV_ANIM_FAR_DISTANCE = 0x107,    SWV_ANIM_FIELD_OF_VIEW = 0x108,
    SWV_ANIM_INTENSITY = 0x109,       SWV_ANIM_MORPH_WEIGHTS = 0x10a,   SWV_ANIM_NEAR_DISTANCE = 0x10b,
    SWV_ANIM_ORIENTATION = 0x10c,     SWV_ANIM_PICKABILITY = 0x10d,     SWV_ANIM_SCALE = 0x10e,
    SWV_ANIM_SHININESS = 0x10f,       SWV_ANIM_SPECULAR_COLOR = 0x110,  SWV_ANIM_SPOT_ANGLE = 0x111,
    SWV_ANIM_SPOT_EXPONENT = 0x112,   SWV_ANIM_TRANSLATION = 0x113,     SWV_ANIM_VISIBILITY = 0x114
} SwerveAnimTarget;

typedef enum SwerveImageFormat {
    SWV_IMAGE_ALPHA = 0x60,           SWV_IMAGE_LUMINANCE = 0x61,       SWV_IMAGE_LUMINANCE_ALPHA = 0x62,
    SWV_IMAGE_RGB = 0x63,             SWV_IMAGE_RGBA = 0x64
} SwerveImageFormat;

typedef struct ISwerve ISwerve;
typedef struct ISwerveObject ISwerveObject;
typedef struct IGraphics3D IGraphics3D;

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

typedef struct ISwerveVtbl {
    /* 0 +0x00 */ uint32 (*AddRef)(ISwerve *po);                                        /* 0x01024788 */
    /* 1 +0x04 */ uint32 (*Release)(ISwerve *po);                                       /* 0x01024978 */
    /* 2 +0x08 */ void   (*GetVersion)(ISwerve *po, SwerveVersion *pVer);               /* 0x01024a68 */
    /* 3 +0x0c */ void   (*GetPixelFormat)(ISwerve *po, SwervePixelFormat *pFmt);       /* 0x01024a1c */
    /* 4 +0x10 */ int    (*CreateObject)(ISwerve *po, SwerveClassId cls, void **ppObj); /* 0x0102479c:
                         NULL ppObj -> EBADPARM (14); unknown/abstract class -> *ppObj = 0 */
} ISwerveVtbl;

typedef struct ISwerveObjectVtbl {
    /* 0 +0x00 */ uint32 (*AddRef)(ISwerveObject *po);                                   /* 0x01011f8c */
    /* 1 +0x04 */ uint32 (*Release)(ISwerveObject *po);                                  /* 0x01012294 */
    /* 2 +0x08 */ int    (*QueryInterface)(ISwerveObject *po, SwerveClassId cls, void **ppo); /* 0x01011fc4:
                         3 if the object is not of class cls or a subclass of it */
} ISwerveObjectVtbl;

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

typedef struct SwvSkinBone {
    int32    weight;        /* +0x00 swvSkin_VertexBones keeps the heaviest */
    uint16   firstVertex;   /* +0x04 the first vertex it moves */
    uint16   vertexCount;   /* +0x06 how many (0 is an error) */
    uint16   bone;          /* +0x08 GUESS: the bone node's index */
    uint16   pad_0a;        /* +0x0a */
} SwvSkinBone;

struct ISwerve {
    const ISwerveVtbl *pvt;  /* +0x00 */
    uint32   m_nRefs;        /* +0x04 */
    IShell  *m_pIShell;      /* +0x08 AddRef'd by swv_NewSwerve */
    IModule *m_pIModule;     /* +0x0c AddRef'd by swv_NewSwerve */
};

struct ISwerveObject {
    const ISwerveObjectVtbl *pvt;  /* +0x00 */
    void   *pNative;               /* +0x04 engine-side object (C++-style, vtable with getType at +4) */
    uint32  m_nRefs;               /* +0x08 */
};

struct IGraphics3D { const IGraphics3DVtbl *pvt; void *pNative; uint32 m_nRefs; };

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

#endif /* SWV_TYPES_HPP */
