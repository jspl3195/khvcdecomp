/* libpng 1.2.0 pngrio.c: the read callback.    From swv21brew.mod, reconstructed from its machine code:
   the banner of each function gives its address    (see ../README.md). libpng 1.2.0 (C) 1998-2001 Glenn
   Randers-Pehrson and the libpng authors, the libpng licence (see libpng/README.md). */
#include "png.h"


/* 0x0103FFA4: was STRING_CALL_TO_NULL_READ_FUNCTION_OFFSET + pc */
static const char STRING_CALL_TO_NULL_READ_FUNCTION[] = "Call to NULL read function";
/* 0x0103FFF4: was STRING_IT_S_AN_ERROR_TO_SET_OFFSET + pc */
static const char STRING_IT_S_AN_ERROR_TO_SET[] =
  "It's an error to set both read_data_fn and write_data_fn in the ";
/* 0x0103FFC0: was STRING_SAME_STRUCTURE_DOT_RESETTING_WRITE_DATA_OFFSET + pc */
static const char STRING_SAME_STRUCTURE_DOT_RESETTING_WRITE_DATA[] =
  "same structure.  Resetting write_data_fn to NULL.";

/* ==== 0x01036B2C  (file offset 0x36B2C)  png_read_data =============================================== */
/* libpng 1.2.0's png_read_data(png_ptr, data, length) (pngrio.c): the png_struct's read_data_fn (+0x90, an
   absolute address) with png_ptr, data and length when it is set (a tail jump, r0 - r2 passed through),
   else png_error(png_ptr, "Call to NULL read function") (the message at 0x0103FFA4, pc + 0x9464 from the
   literal at 0x01036b44; a tail jump too; Ghidra had dropped the arguments and merged png_error in).
   Evidence: 0x01036b2c - 0x01036b44 (`ldr r3, [r0, #0x90]` / `cmp r3, #0x0`, `ldreq r1, [0x1036b44]` /
   `addeq r1, pc, r1` / `beq 0x01036088`, `bxne r3`). */
void png_read_data(uint8 *png_ptr,uint8 *data,uint32 length)

{
  void (*read_data_fn)(uint8 *,uint8 *,uint32) = *(void (**)(uint8 *,uint8 *,uint32))(png_ptr + 0x90);

  if (read_data_fn == NULL)
    png_error(png_ptr,STRING_CALL_TO_NULL_READ_FUNCTION);
  else
    (*read_data_fn)(png_ptr,data,length);
}

/* ==== 0x01037D48  (file offset 0x37D48)  png_set_read_fn ============================================= */
/* libpng 1.2.0's png_set_read_fn(png_ptr, io_ptr, read_data_fn) (pngrio.c, built with PNG_NO_STDIO, so a
   NULL read_data_fn is stored as it is): stores io_ptr (+0x94) and read_data_fn (+0x90); when a
   write_data_fn (+0x8c) is set, clears it and warns twice, the second png_warning being the binary's tail
   jump (Ghidra had pasted png_warning's code). Called by png_create_read_struct (NULL, NULL) and the
   engine's PNG loader swvLoader_DecodePng (its read callback swvPng_ReadFromMemory). Evidence: 0x01037d48
   - 0x01037d8c (`str r1, [r0, #0x94]` / `str r2, [r0, #0x90]`, `ldr r0, [r0, #0x8c]`, `str r0, [r4,
   #0x8c]` of 0, `bl png_warning`, `b png_warning`). */
void png_set_read_fn(uint8 *png_ptr,void *io_ptr,
                     void (*read_data_fn)(uint8 *png_ptr,uint8 *data,uint32 length))

{
  *(void **)(png_ptr + 0x94) = io_ptr;
  *(void (**)(uint8 *,uint8 *,uint32))(png_ptr + 0x90) = read_data_fn;

  /* It is an error to write to a read device */
  if (*(void **)(png_ptr + 0x8c) != NULL) {   /* write_data_fn */
    *(void **)(png_ptr + 0x8c) = NULL;
    png_warning(png_ptr,STRING_IT_S_AN_ERROR_TO_SET);
    /* a tail jump (b) to png_warning */
    png_warning(png_ptr,STRING_SAME_STRUCTURE_DOT_RESETTING_WRITE_DATA);
  }
}
