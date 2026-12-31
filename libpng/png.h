/* libpng 1.2.0 png.h: the library's interface and its internal routines (PNG_INTERNAL), as linked into
   swv21brew.mod. Each prototype's comment gives the routine's address; the tables several files share
   follow. libpng 1.2.0 (C) 1998-2001 Glenn Randers-Pehrson and the libpng authors, the libpng licence (see
   libpng/README.md). */
#ifndef PNG_H
#define PNG_H
#include "pngconf.h"

int32 png_sig_cmp(const uint8 *sig,uint32 start,uint32 numToCheck);   /* 0x01037E48 libpng */
void *png_zalloc(void *png_ptr,uint32 items,uint32 size);   /* 0x01037EEC libpng 1.2.0, see png.c */
void png_zfree(void *png_ptr,void *ptr);   /* 0x01037F3C libpng 1.2.0, see png.c */
void png_reset_crc(uint8 *png_ptr);   /* 0x01037A70 libpng 1.2.0, see png.c */
/* 0x010353B4 libpng 1.2.0, see png.c */
void png_calculate_crc(uint8 *png_ptr,const uint8 *ptr,uint32 length);
uint8 *png_create_info_struct(uint8 *png_ptr);   /* 0x0103583C libpng 1.2.0, see png.c */
/* 0x01036A98 libpng 1.2.0, see png.c */
void png_info_init_3(uint8 **ptr_ptr,uint32 png_info_struct_size);
void png_info_destroy(uint8 *png_ptr,uint8 *info_ptr);   /* 0x01036A70 libpng 1.2.0, see png.c */
/* 0x0103619C libpng 1.2.0, see png.c */
void png_free_data(uint8 *png_ptr,uint8 *info_ptr,uint32 mask,int32 num);
void png_error(uint8 *png_ptr,const char *message);   /* 0x01036088 libpng */
void png_warning(uint8 *png_ptr,const char *message);   /* 0x01037EB0 libpng */
/* 0x010360B0 libpng 1.2.0, see pngerror.c */
void png_format_buffer(uint8 *png_ptr,char *buffer,const char *message);
void png_chunk_error(uint8 *png_ptr,const char *message);   /* 0x01035488 libpng 1.2.0, see pngerror.c */
void png_chunk_warning(uint8 *png_ptr,const char *message);   /* 0x010354B4 libpng 1.2.0, see pngerror.c */
/* 0x01037CF8 libpng 1.2.0, see pngerror.c */
void png_set_error_fn(uint8 *png_ptr,void *error_ptr,void (*error_fn)(uint8 *png_ptr,const char *message),
                      void (*warning_fn)(uint8 *png_ptr,const char *message));
/* 0x0103645C libpng 1.2.0, see pngget.c */
uint32 png_get_valid(uint8 *png_ptr,uint8 *info_ptr,uint32 flag);
/* 0x010362A0 libpng 1.2.0, see pngget.c */
uint32 png_get_IHDR(uint8 *png_ptr,uint8 *info_ptr,uint32 *width,uint32 *height,int32 *bit_depth,
                    int32 *color_type,int32 *interlace_type,int32 *compression_type,int32 *filter_type);
/* 0x01036370 libpng 1.2.0, see pngget.c */
uint32 png_get_PLTE(uint8 *png_ptr,uint8 *info_ptr,uint8 **palette,int32 *num_palette);
/* 0x010363A8 libpng 1.2.0, see pngget.c */
uint32 png_get_tRNS(uint8 *png_ptr,uint8 *info_ptr,uint8 **trans,int32 *num_trans,uint8 **trans_values);
void *png_create_struct(int32 type);   /* 0x01035A40 libpng 1.2.0, see pngmem.c */
void png_destroy_struct(void *struct_ptr);   /* 0x01035B08 libpng 1.2.0, see pngmem.c */
void *png_malloc(uint8 *png_ptr,uint32 size);   /* 0x01036AD0 libpng */
void png_free(uint8 *png_ptr,void *ptr);   /* 0x01036188 libpng 1.2.0, see pngmem.c */
void *png_memcpy_check(uint8 *png_ptr,void *s1,void *s2,uint32 length);   /* 0x01036B0C libpng */
void *png_memset_check(uint8 *png_ptr,void *s1,int32 value,uint32 length);   /* 0x01036B1C libpng */
/* 0x0103586C libpng 1.2.0, see pngread.c */
uint8 *png_create_read_struct(const char *user_png_ver,void *error_ptr,
                              void (*error_fn)(uint8 *png_ptr,const char *message),
                              void (*warn_fn)(uint8 *png_ptr,const char *message));
void png_read_info(uint8 *png_ptr,uint8 *info_ptr);   /* 0x010372A8 libpng 1.2.0, see pngread.c */
void png_read_row(uint8 *png_ptr,uint8 *row,uint8 *dsp_row);   /* 0x010374DC libpng 1.2.0, see pngread.c */
void png_read_image(uint8 *png_ptr,uint8 **image);   /* 0x01037248 libpng 1.2.0, see pngread.c */
void png_read_end(uint8 *png_ptr,uint8 *info_ptr);   /* 0x01036C24 libpng 1.2.0, see pngread.c */
/* 0x01036B48 libpng 1.2.0, see pngread.c */
void png_read_destroy(uint8 *png_ptr,uint8 *info_ptr,uint8 *end_info_ptr);
/* 0x01035A84 libpng 1.2.0, see pngread.c */
void png_destroy_read_struct(uint8 **png_ptr_ptr,uint8 **info_ptr_ptr,uint8 **end_info_ptr_ptr);
void png_read_data(uint8 *png_ptr,uint8 *data,uint32 length);   /* 0x01036B2C libpng */
/* 0x01037D48 libpng 1.2.0, see pngrio.c */
void png_set_read_fn(uint8 *png_ptr,void *io_ptr,
                     void (*read_data_fn)(uint8 *png_ptr,uint8 *data,uint32 length));
void png_init_read_transformations(uint8 *png_ptr);   /* 0x01036ACC libpng 1.2.0, see pngrtran.c */
void png_do_read_transformations(uint8 *png_ptr);   /* 0x01035E84 libpng 1.2.0, see pngrtran.c */
void png_do_unpack(uint8 *row_info,uint8 *row);   /* 0x01035F30 libpng 1.2.0, see pngrtran.c */
void png_do_chop(uint8 *row_info,uint8 *row);   /* 0x01035B14 libpng 1.2.0, see pngrtran.c */
uint32 png_get_uint_32(const uint8 *buf);   /* 0x01036438 libpng 1.2.0, see pngrutil.c */
uint16 png_get_uint_16(const uint8 *buf);   /* 0x01036424 libpng 1.2.0, see pngrutil.c */
void png_crc_read(uint8 *png_ptr,uint8 *buf,uint32 length);   /* 0x01035814 libpng 1.2.0, see pngrutil.c */
int32 png_crc_finish(uint8 *png_ptr,uint32 skip);   /* 0x01035774 libpng 1.2.0, see pngrutil.c */
int32 png_crc_error(uint8 *png_ptr);   /* 0x01035704 libpng 1.2.0, see pngrutil.c */
/* 0x01035404 libpng 1.2.0, see pngrutil.c */
void png_check_chunk_name(uint8 *png_ptr,const uint8 *chunk_name);
/* 0x010364D4 libpng 1.2.0, see pngrutil.c */
void png_handle_IHDR(uint8 *png_ptr,uint8 *info_ptr,uint32 length);
/* 0x01036610 libpng 1.2.0, see pngrutil.c */
void png_handle_PLTE(uint8 *png_ptr,uint8 *info_ptr,uint32 length);
/* 0x01036474 libpng 1.2.0, see pngrutil.c */
void png_handle_IEND(uint8 *png_ptr,uint8 *info_ptr,uint32 length);
/* 0x01036838 libpng 1.2.0, see pngrutil.c */
void png_handle_tRNS(uint8 *png_ptr,uint8 *info_ptr,uint32 length);
/* 0x010369F4 libpng 1.2.0, see pngrutil.c */
void png_handle_unknown(uint8 *png_ptr,uint8 *info_ptr,uint32 length);
void png_combine_row(uint8 *png_ptr,uint8 *row,int32 mask);   /* 0x010354E0 libpng */
void png_do_read_interlace(uint8 *png_ptr);   /* 0x01035B70 libpng 1.2.0, see pngrutil.c */
/* 0x01036DB4 libpng 1.2.0, see pngrutil.c */
void png_read_filter_row(uint8 *png_ptr,uint8 *row_info,uint8 *row,uint8 *prev_row,int32 filter);
void png_read_finish_row(uint8 *png_ptr);   /* 0x01036F6C libpng 1.2.0, see pngrutil.c */
void png_read_start_row(uint8 *png_ptr);   /* 0x01037904 libpng 1.2.0, see pngrutil.c */
/* 0x01037A90 libpng 1.2.0, see pngset.c */
void png_set_IHDR(uint8 *png_ptr,uint8 *info_ptr,uint32 width,uint32 height,int32 bit_depth,
                  int32 color_type,int32 interlace_type,int32 compression_type,int32 filter_type);
/* 0x01037C78 libpng 1.2.0, see pngset.c */
void png_set_PLTE(uint8 *png_ptr,uint8 *info_ptr,const uint8 *palette,int32 num_palette);
/* 0x01037DA8 libpng 1.2.0, see pngset.c */
void png_set_tRNS(uint8 *png_ptr,uint8 *info_ptr,const uint8 *trans,int32 num_trans,
                  const uint8 *trans_values);
void png_set_packing(uint8 *png_ptr);   /* 0x01037D28 libpng 1.2.0, see pngtrans.c */
void png_set_strip_16(uint8 *png_ptr);   /* 0x01037D98 libpng 1.2.0, see pngtrans.c */
int32 png_set_interlace_handling(uint8 *png_ptr);   /* 0x01037D08 libpng 1.2.0, see pngtrans.c */

/* 0x0103FEE7: was STRING_IDAT_OFFSET, STRING_IDAT_OFFSET_2, STRING_IDAT_OFFSET_3, STRING_IDAT_OFFSET_4,
   STRING_IDAT_OFFSET_5 + pc */
static const char STRING_IDAT[] = "IDAT";
#endif
