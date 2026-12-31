/* libpng 1.2.0 pngmem.c: the structure and memory allocation, over the BREW helper's malloc / free.
   From swv21brew.mod, reconstructed from its machine code: the banner of each function gives its address
   (see ../README.md). libpng 1.2.0 (C) 1998-2001 Glenn Randers-Pehrson and the libpng authors, the libpng
   licence (see libpng/README.md). */
#include "png.h"


/* 0x010411A4: was STRING_OUT_OF_MEMORY_OFFSET + pc */
static const char STRING_OUT_OF_MEMORY[] = "Out of Memory";

/* ==== 0x01035A40  (file offset 0x35A40)  png_create_struct =========================================== */
/* libpng 1.2.0's png_create_struct(type) (pngmem.c, without PNG_USER_MEM_SUPPORTED, so
   png_create_struct_2's body): PNG_STRUCT_INFO (2) a png_info (0x40 bytes), PNG_STRUCT_PNG (1) a
   png_struct (0x184), anything else NULL; allocated with the engine's malloc (farmalloc) and cleared.
   Called by png_create_read_struct, png_create_info_struct and png_info_init_3. Evidence: 0x01035a40 -
   0x01035a80 (`cmp r0, #2` / `moveq r4, #0x40`, `cmp r0, #1` / `mov r4, #0x184`, `bl helper_malloc`,
   `movne r2, r4` / `movne r1, #0` / `blne thunk_swv_memset`; Ghidra had dropped the memset's size). */
void *png_create_struct(int32 type)

{
  uint32 size;
  void *struct_ptr;

  if (type == 2)   /* PNG_STRUCT_INFO */
    size = 0x40;   /* sizeof(png_info) */
  else if (type == 1)   /* PNG_STRUCT_PNG */
    size = 0x184;   /* sizeof(png_struct) */
  else
    return NULL;

  if ((struct_ptr = helper_malloc(size)) != NULL)
    thunk_swv_memset(struct_ptr,0,size);
  return struct_ptr;
}

/* ==== 0x01035B08  (file offset 0x35B08)  png_destroy_struct ========================================== */
/* libpng 1.2.0's png_destroy_struct(struct_ptr) (pngmem.c, without PNG_USER_MEM_SUPPORTED): frees a
   png_struct or png_info with the engine's free (farfree) when it is not NULL; the call is the binary's
   tail jump (`bne helper_free`). Called by png_create_read_struct, png_destroy_read_struct and
   png_info_init_3. Evidence: 0x01035b08 - 0x01035b10 (`cmp r0, #0` / `bne 0x010398d0` / `bx lr`). */
void png_destroy_struct(void *struct_ptr)

{
  if (struct_ptr != NULL)
    helper_free(struct_ptr);   /* a tail jump (bne) */
}

/* ==== 0x01036188  (file offset 0x36188)  png_free ==================================================== */
/* libpng 1.2.0's png_free(png_ptr, ptr) (pngmem.c, without PNG_USER_MEM_SUPPORTED, so
   png_free_default's farfree): frees ptr with the engine's free unless png_ptr or ptr is NULL; the call
   is the binary's tail jump (`bne helper_free`). Evidence: 0x01036188 - 0x01036198 (`cmp r0, #0` /
   `cmpne r1, #0` / `movne r0, r1` / `bne 0x010398d0`). */
void png_free(uint8 *png_ptr,void *ptr)

{
  if (png_ptr == NULL || ptr == NULL)
    return;
  helper_free(ptr);   /* a tail jump (bne) */
}

/* ==== 0x01036AD0  (file offset 0x36AD0)  png_malloc ================================================== */
/* libpng 1.2.0's png_malloc(png_ptr, size) (pngmem.c, built without PNG_USER_MEM_SUPPORTED, so
   png_malloc_default's body): NULL when png_ptr or size is 0, else helper_malloc (the source's malloc),
   with png_error(png_ptr, "Out of Memory") when that fails (the string at 0x010411A4). Evidence:
   0x01036ad0 - 0x01036b04 (`movs r5, r0` / `cmpne r0, #0x0` / `moveq r0, #0x0`, `bl 0x01039598`, `ldreq
   r1, [0x1036b08]` / `addeq r1, pc, r1` / `bleq 0x01036088`). */
void *png_malloc(uint8 *png_ptr,uint32 size)

{
  void *ret = NULL;

  if (png_ptr != NULL && size != 0) {
    ret = helper_malloc(size);
    if (ret == NULL)
      png_error(png_ptr,STRING_OUT_OF_MEMORY);
  }
  return ret;
}

/* ==== 0x01036B0C  (file offset 0x36B0C)  png_memcpy_check ============================================ */
/* libpng 1.2.0's png_memcpy_check(png_ptr, s1, s2, length) (pngmem.c): memcpy(s1, s2, length) through
   thunk_swv_memcpy, returning s1; the source's size check (png_error "Overflow in png_memcpy_check.")
   compiles away on a 32-bit target. Evidence: 0x01036b0c - 0x01036b18 (`mov r0, r1` / `mov r1, r2` / `mov
   r2, r3` / `b 0x01039dec`, a tail jump to the thunk; Ghidra had merged it, swv_memcpy and rt_memcpy). */
void *png_memcpy_check(uint8 *png_ptr,void *s1,void *s2,uint32 length)

{
  void *result = (void *)thunk_swv_memcpy((undefined4)s1,(undefined4)s2,(undefined4)length);

  return result;
}

/* ==== 0x01036B1C  (file offset 0x36B1C)  png_memset_check ============================================ */
/* libpng 1.2.0's png_memset_check(png_ptr, s1, value, length) (pngmem.c): memset(s1, value, length)
   through thunk_swv_memset, its result returned (the binary: the arguments moved down a register and a
   tail jump to thunk_swv_memset; Ghidra had merged the thunk and swv_memset). The source's size check
   (png_error "Overflow in png_memset_check.") compiles away on a 32-bit target. Evidence: 0x01036b1c -
   0x01036b28 (`mov r0, r1` / `mov r1, r2` / `mov r2, r3` / `b 0x01039df0`). */
void *png_memset_check(uint8 *png_ptr,void *s1,int32 value,uint32 length)

{
  void *result = (void *)thunk_swv_memset((undefined4)s1,(uint)value,(undefined4)length);

  return result;
}
