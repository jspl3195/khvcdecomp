/* libpng 1.2.0 pngerror.c: png_error / png_warning and the chunk messages, here ending in the engine's
   longjmp.    From swv21brew.mod, reconstructed from its machine code: the banner of each function gives
   its address    (see ../README.md). libpng 1.2.0 (C) 1998-2001 Glenn Randers-Pehrson and the libpng
   authors, the libpng licence (see libpng/README.md). */
#include "png.h"


/* 0x01040038: was STRING_0123456789ABCDEF_OFFSET + pc */
static const char STRING_0123456789ABCDEF[] = "0123456789ABCDEF";

/* ==== 0x01035488  (file offset 0x35488)  png_chunk_error ============================================= */
/* libpng 1.2.0's png_chunk_error(png_ptr, message) (pngerror.c): formats the current chunk name and the
   message into an 82-byte buffer (png_format_buffer) and raises it with png_error. Evidence: 0x01035488
   - 0x010354b0 (`sub sp, sp, #0x54`, `bl png_format_buffer`, `bl png_error`). */
void png_chunk_error(uint8 *png_ptr,const char *message)

{
  char msg[18 + 64];

  png_format_buffer(png_ptr,msg,message);
  png_error(png_ptr,msg);
}

/* ==== 0x010354B4  (file offset 0x354B4)  png_chunk_warning =========================================== */
/* libpng 1.2.0's png_chunk_warning(png_ptr, message) (pngerror.c): formats the current chunk name and
   the message into an 82-byte buffer (png_format_buffer) and passes it to png_warning. Evidence:
   0x010354b4 - 0x010354dc (`sub sp, sp, #0x54`, `bl png_format_buffer`, `bl png_warning`). */
void png_chunk_warning(uint8 *png_ptr,const char *message)

{
  char msg[18 + 64];

  png_format_buffer(png_ptr,msg,message);
  png_warning(png_ptr,msg);
}

/* ==== 0x01036088  (file offset 0x36088)  png_error =================================================== */
/* libpng 1.2.0's png_error(png_ptr, message) (pngerror.c, built without PNG_ERROR_NUMBERS_SUPPORTED):
   calls the png_struct's error_fn (+0x80, an absolute address) with png_ptr and the message when it is
   set, then png_default_error's longjmp(png_ptr->jmpbuf, 1): swv_longjmp with the jmpbuf at +0 (a tail
   jump; Ghidra had merged it in, from rt_stack_postlongjmp on). Differs from the source: the default
   handler prints nothing (no stderr in this build). Does not return. Evidence: 0x01036088 - 0x010360ac
   (`ldr r2, [r0, #0x80]` / `cmp r2, #0x0` / `movne r0, r4` / `blxne r2` with r1 the message passed
   through, Ghidra had dropped it; `mov r0, r4` / `mov r1, #0x1` / `b 0x01000524`). */
void png_error(uint8 *png_ptr,const char *message)

{
  void (*error_fn)(uint8 *,const char *) = *(void (**)(uint8 *,const char *))(png_ptr + 0x80);

  if (error_fn != NULL)
    (*error_fn)(png_ptr,message);
  swv_longjmp((uint32 *)png_ptr,1);
}

/* ==== 0x010360B0  (file offset 0x360B0)  png_format_buffer =========================================== */
/* libpng 1.2.0's png_format_buffer(png_ptr, buffer, message) (pngerror.c, static there): writes the
   chunk name (png_struct +0x150), each byte that is not a letter (isnonalpha: below 41, above 122, or
   91 .. 96) as "[XX]" in hex from png_digit ("0123456789ABCDEF"), then ": " and the first 64 bytes of
   the message, cut at 63, or just a NUL without one. Called by png_chunk_error and png_chunk_warning.
   Evidence: 0x010360b0 - 0x01036150 (`ldrb [.., #0x150]`, `cmp #0x29` / `cmp #0x7a` / `sub #0x5b` /
   `cmp #6`, `mov #0x5b` / `mov #0x5d`, `mov #0x3a` / `mov #0x20`, `mov r2, #0x40` / `bl
   thunk_swv_memcpy`, `strb` of 0 at +0x3f). */
void png_format_buffer(uint8 *png_ptr,char *buffer,const char *message)

{
  const char *png_digit = STRING_0123456789ABCDEF;
  int32 iout = 0;
  int32 iin = 0;
  int32 c;

  while (iin < 4) {
    c = png_ptr[0x150 + iin++];   /* chunk_name */
    if (c < 41 || c > 122 || (c > 90 && c < 97)) {   /* isnonalpha(c) */
      buffer[iout++] = '[';
      buffer[iout++] = png_digit[(c & 0xf0) >> 4];
      buffer[iout++] = png_digit[c & 0x0f];
      buffer[iout++] = ']';
    }
    else {
      buffer[iout++] = (char)c;
    }
  }

  if (message == NULL)
    buffer[iout] = 0;
  else {
    buffer[iout++] = ':';
    buffer[iout++] = ' ';
    thunk_swv_memcpy(buffer + iout,message,64);
    buffer[iout + 63] = 0;
  }
}

/* ==== 0x01037CF8  (file offset 0x37CF8)  png_set_error_fn ============================================ */
/* libpng 1.2.0's png_set_error_fn(png_ptr, error_ptr, error_fn, warning_fn) (pngerror.c): stores
   error_ptr (+0x88), error_fn (+0x80) and warning_fn (+0x84). Called by png_create_read_struct.
   Evidence: 0x01037cf8 - 0x01037d04 (`str r2, [r0, #0x80]` / `str r3, [r0, #0x84]` / `str r1, [r0,
   #0x88]`). */
void png_set_error_fn(uint8 *png_ptr,void *error_ptr,void (*error_fn)(uint8 *png_ptr,const char *message),
                      void (*warning_fn)(uint8 *png_ptr,const char *message))

{
  *(void **)(png_ptr + 0x88) = error_ptr;
  *(void (**)(uint8 *,const char *))(png_ptr + 0x80) = error_fn;
  *(void (**)(uint8 *,const char *))(png_ptr + 0x84) = warning_fn;
}

/* ==== 0x01037EB0  (file offset 0x37EB0)  png_warning ================================================= */
/* libpng 1.2.0's png_warning(png_ptr, message) (pngerror.c, built without PNG_ERROR_NUMBERS_SUPPORTED, so
   the "#nnn" error-number prefix is always skipped: up to the first space, offset at most 14) and the rest
   of the message passed to the png_struct's warning_fn (+0x84, an absolute address; a tail jump); with
   none set it returns: differs from the source, whose png_default_warning is not in this build. The
   png_struct's other handlers: error_fn (+0x80, png_error), read_data_fn (+0x90, png_read_data). Evidence:
   0x01037eb0 - 0x01037ee8 (`cmp r3, #0x23` / `bne`, `ldrb r3, [r1, r2]` / `cmp r3, #0x20` / `addne r2, r2,
   #0x1` / `cmpne r2, #0xf` / `blt`, `ldr r3, [r0, #0x84]` / `addne r1, r1, r2` / `bxne r3`). */
void png_warning(uint8 *png_ptr,const char *message)

{
  void (*warning_fn)(uint8 *,const char *) = *(void (**)(uint8 *,const char *))(png_ptr + 0x84);
  int32 offset = 0;

  if (*message == '#') {
    for (offset = 1; offset < 15; offset++)
      if (message[offset] == ' ')
        break;
  }
  if (warning_fn != NULL)
    (*warning_fn)(png_ptr,message + offset);
}
