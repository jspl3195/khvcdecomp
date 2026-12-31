/*
 * runtime.hpp - hand-written pieces of the engine's C++ tree the listing has no type for (cpp/README.md,
 * "Run-time code"). swv21brew.hpp includes it inside namespace swv, after the classes.
 */
#ifndef SWV_HAND_RUNTIME_HPP
#define SWV_HAND_RUNTIME_HPP

/* a constructor that allocates its own object when called on NULL (cfront style, swv_New over helper_malloc):
   `new (swv::nothrow) X` is NULL when the helper's malloc fails, as the listing's callers test */
struct nothrow_t { };
static const nothrow_t nothrow = nothrow_t();

/* the BREW-side vtables of the extension objects (swv_types.hpp; the listing's SwvExtObject, here ExtObject): arrays of function
   addresses in the listing, filled by swv_Create_Ext100 / swv_Create_Ext101 */
struct Ext100Vtbl {   /* the SWVARC archive, class 100 (pVtblCache[0x1b]) */
    uint32 (*AddRef)(ExtObject *object);                       /* swvExt_AddRef */
    uint32 (*Release)(ExtObject *object);                      /* swvExt_Release */
    void (*EnumInit)(ExtObject *archive);                      /* swvArchive_EnumInit */
    int32 (*EnumNext)(ExtObject *archive, uint32 *size, char **name);   /* swvArchive_EnumNext */
    int32 (*Open)(ExtObject *archive, const char *path);       /* swvArchive_Open */
    int32 (*OpenEntry)(ExtObject *archive, const char *name, uint32 *size, ExtObject **ppEntry);   /* swvArchive_OpenEntry */
};
struct Ext101Vtbl {   /* one entry's stream, class 101 (pVtblCache[0x1c]) */
    uint32 (*AddRef)(ExtObject *object);
    uint32 (*Release)(ExtObject *object);
    int32 (*Read)(ExtObject *entry, void *buffer, uint32 count);   /* swvArchiveEntry_Read */
};
/* the Image2D wrapper's vtable (swv_InitVtbl_Image2D): the 18 Object3D slots, then its own two */
struct Image2DWrapperVtbl {
    const void *object3d[18];
    int32 (*InitFromPixels)(ISwerveObject *po, int32 format, int32 width, int32 height, int32 size, const uint8 *pixels);
    int32 (*InitFromPalette)(ISwerveObject *po, int32 format, int32 width, int32 height, int32 indexSize,
                             const uint8 *indices, int32 paletteSize, const uint8 *palette);
};
/* the Loader wrapper (swv_Create_Loader): an ISwerveObject with the load state behind it */
struct LoaderObject : ISwerveObject {
    ISwerveObject *image;    /* +0x0c the decoded image's wrapper (swvLoader_DecodePng, swvLoader_ReadImageStream) */
    int32 loaded;            /* +0x10 set once a buffer or a stream was read */
    void *stream;            /* +0x14 the IFileMgr (swvLoader_ReadFile) or the archive (swvLoader_ReadArchiveEntry) */
    int32 (*read)(ISwerveObject *po, const char *name, int32 size, uint8 *buffer, int32 *pLength);   /* +0x18 */
};

/* the C library's errno (set_errno, 0x01000918; the ARM library's, the same as kh.mod's 0x00100A38): the engine
   keeps it in its state block at +0x38 (swv_GetErrnoPtr, 0x0102CC60) */
inline int32 *set_errno(int32 value)
{
    int32 *pointer = &engineState()->errnoValue;
    *pointer = value;
    return pointer;
}

/* the ARM C library's abs (swv_abs, 0x01000A4C) */
inline int32 swv_abs(int32 x) { return x < 0 ? -x : x; }

}   /* namespace swv */

inline void *operator new(size_t size, const swv::nothrow_t &) throw() { return operator new(size); }

/* the float values C++98 has no literal for (the listing's FLOAT_NAN / FLOAT_INFINITY words) */
#define FLOAT_NAN Math::floatFromBits(0x7fffffffu)
#define FLOAT_INFINITY Math::floatFromBits(0x7f800000u)

/* the ARM compiler's shift helpers the listing kept as macros (common.h): a count of 32 or more gives 0 / the sign */
#define SHIFT_LEFT(x,n) (((n) & 0xff) < 32 ? (uint32)(x) << ((n) & 0xff) : 0)
#define SHIFT_RIGHT(x,n) (((n) & 0xff) < 32 ? (uint32)(x) >> ((n) & 0xff) : 0)
#define SHIFT_RIGHT_SIGNED(x,n) ((int32)(x) >> (((n) & 0xff) < 32 ? ((n) & 0xff) : 31))

namespace swv {
#endif /* SWV_HAND_RUNTIME_HPP */
