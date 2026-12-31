/* zlib 1.1.4 zutil.c: the default allocator zcalloc / zcfree (Jean-loup Gailly), here over the BREW
   helper's malloc / free.    From swv21brew.mod, reconstructed from its machine code: the banner of each
   function gives its address    (see ../README.md). zlib 1.1.4 (C) 1995-2002 Jean-loup Gailly and Mark
   Adler, the zlib licence (see zlib/README.md). */
#include "zutil.h"


/* ==== 0x0103D3B8  (file offset 0x3D3B8)  zcalloc ===================================================== */
/* zlib 1.1.4's zcalloc(opaque, items, size) (zutil.c, Jean-loup Gailly): the default zalloc
   inflateInit2_ installs when the caller leaves z->zalloc NULL (ZCALLOC_OFFSET). Here a plain
   helper_malloc(items * size), the memory not cleared: zutil.c's calloc(items, size) built against the
   engine's allocator (GUESS: a calloc macro over the BREW helper's malloc, or MY_ZCALLOC); opaque is
   not read. Evidence: 0x0103d3b8 - 0x0103d3bc (`mul r0, r2, r1` / `b 0x01039598`, a tail jump to
   helper_malloc; Ghidra had made it void and read it as an indirect jump). Verified against the binary
   under emulation (unicorn, helper_malloc stubbed): 10,000 cases, the size passed and the pointer
   returned the same, 0 mismatches. */
void *zcalloc(void *opaque,uint32 items,uint32 size)

{
  return helper_malloc(items * size);
}

/* ==== 0x0103D3C0  (file offset 0x3D3C0)  zcfree ====================================================== */
/* zlib 1.1.4's zcfree(opaque, ptr) (zutil.c, Jean-loup Gailly): the default zfree inflateInit2_
   installs when the caller leaves z->zfree NULL (ZCFREE_OFFSET): free(ptr), the engine's helper_free;
   opaque is not used (zutil.c's "if (opaque) return;" only keeps the compiler quiet, and the binary only
   saves r0 in r4 and restores it). Evidence: 0x0103d3c0 - 0x0103d3d0 (`push {r4, lr}` / `mov r4, r0` /
   `pop {r4, lr}`, `mov r0, r1` / `b 0x010398d0`, a tail jump to helper_free; Ghidra had read it as an
   indirect jump). Verified against the binary under emulation (unicorn, helper_free stubbed): 10,000
   cases, the pointer passed the same, 0 mismatches. */
void zcfree(void *opaque,void *ptr)

{
  helper_free(ptr);
}
