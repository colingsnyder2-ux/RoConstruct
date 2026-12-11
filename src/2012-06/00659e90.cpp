// from server: 100% by Xemicl
// roc-lang: c
// roc-cl: 21022
// roc-flags: /O2 /GS- /MD
typedef unsigned char  Byte;  
typedef unsigned int   uInt;  
typedef unsigned long  uLong; 
   typedef Byte   Bytef;
typedef char   charf;
typedef int    intf;
typedef uInt   uIntf;
typedef uLong  uLongf;
   typedef void const *voidpc;
   typedef void    *voidpf;
   typedef void       *voidp;
typedef voidpf (*alloc_func) (voidpf opaque, uInt items, uInt size);
typedef void   (*free_func)  (voidpf opaque, voidpf address);
struct internal_state;
typedef struct z_stream_s {
    Bytef    *next_in;  
    uInt     avail_in;  
    uLong    total_in;  
    Bytef    *next_out; 
    uInt     avail_out; 
    uLong    total_out; 
    char     *msg;      
    struct internal_state  *state; 
    alloc_func zalloc;  
    free_func  zfree;   
    voidpf     opaque;  
    int     data_type;  
    uLong   adler;      
    uLong   reserved;   
} z_stream;
typedef z_stream  *z_streamp;
typedef struct gz_header_s {
    int     text;       
    uLong   time;       
    int     xflags;     
    int     os;         
    Bytef   *extra;     
    uInt    extra_len;  
    uInt    extra_max;  
    Bytef   *name;      
    uInt    name_max;   
    Bytef   *comment;   
    uInt    comm_max;   
    int     hcrc;       
    int     done;       
} gz_header;
typedef gz_header  *gz_headerp;
extern const char *  zlibVersion (void);
extern int  deflate (z_streamp strm, int flush);
extern int  deflateEnd (z_streamp strm);
extern int __stdcall inflate (z_streamp strm, int flush);
extern int  inflateEnd (z_streamp strm);
extern int  deflateSetDictionary (z_streamp strm, const Bytef *dictionary, uInt dictLength);
extern int  deflateCopy (z_streamp dest, z_streamp source);
extern int  deflateReset (z_streamp strm);
extern int  deflateParams (z_streamp strm, int level, int strategy);
extern int  deflateTune (z_streamp strm, int good_length, int max_lazy, int nice_length, int max_chain);
extern uLong  deflateBound (z_streamp strm, uLong sourceLen);
extern int  deflatePrime (z_streamp strm, int bits, int value);
extern int  deflateSetHeader (z_streamp strm, gz_headerp head);
extern int  inflateSetDictionary (z_streamp strm, const Bytef *dictionary, uInt dictLength);
extern int  inflateSync (z_streamp strm);
extern int  inflateCopy (z_streamp dest, z_streamp source);
extern int __stdcall inflateReset (z_streamp strm);
extern int  inflatePrime (z_streamp strm, int bits, int value);
extern int  inflateGetHeader (z_streamp strm, gz_headerp head);
typedef unsigned (*in_func) (void  *, unsigned char  *  *);
typedef int (*out_func) (void  *, unsigned char  *, unsigned);
extern int  inflateBack (z_streamp strm, in_func in, void  *in_desc, out_func out, void  *out_desc);
extern int  inflateBackEnd (z_streamp strm);
extern uLong  zlibCompileFlags (void);
extern int  compress (Bytef *dest, uLongf *destLen, const Bytef *source, uLong sourceLen);
extern int  compress2 (Bytef *dest, uLongf *destLen, const Bytef *source, uLong sourceLen, int level);
extern uLong  compressBound (uLong sourceLen);
extern int  uncompress (Bytef *dest, uLongf *destLen, const Bytef *source, uLong sourceLen);
typedef voidp gzFile;
extern gzFile  gzopen  (const char *path, const char *mode);
extern gzFile  gzdopen  (int fd, const char *mode);
extern int  gzsetparams (gzFile file, int level, int strategy);
extern int     gzread  (gzFile file, voidp buf, unsigned len);
extern int     gzwrite (gzFile file, voidpc buf, unsigned len);
extern int    gzprintf (gzFile file, const char *format, ...);
extern int  gzputs (gzFile file, const char *s);
extern char *  gzgets (gzFile file, char *buf, int len);
extern int     gzputc (gzFile file, int c);
extern int     gzgetc (gzFile file);
extern int     gzungetc (int c, gzFile file);
extern int     gzflush (gzFile file, int flush);
extern long     gzseek (gzFile file, long offset, int whence);
extern int     gzrewind (gzFile file);
extern long     gztell (gzFile file);
extern int  gzeof (gzFile file);
extern int  gzdirect (gzFile file);
extern int     gzclose (gzFile file);
extern const char *  gzerror (gzFile file, int *errnum);
extern void  gzclearerr (gzFile file);
extern uLong  adler32 (uLong adler, const Bytef *buf, uInt len);
extern uLong  adler32_combine (uLong adler1, uLong adler2, long len2);
extern uLong  crc32   (uLong crc, const Bytef *buf, uInt len);
extern uLong  crc32_combine (uLong crc1, uLong crc2, long len2);
extern int  deflateInit_ (z_streamp strm, int level, const char *version, int stream_size);
extern int  inflateInit_ (z_streamp strm, const char *version, int stream_size);
extern int  deflateInit2_ (z_streamp strm, int level, int method, int windowBits, int memLevel, int strategy, const char *version, int stream_size);
extern int  inflateInit2_ (z_streamp strm, int windowBits, const char *version, int stream_size);
extern int  inflateBackInit_ (z_streamp strm, int windowBits, unsigned char  *window, const char *version, int stream_size);
    struct internal_state {int dummy;}; 
extern const char   *  zError           (int);
extern int             inflateSyncPoint (z_streamp z);
extern const uLongf *  get_crc_table    (void);
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <setjmp.h>
#include <time.h>
typedef unsigned long png_uint_32;
typedef long png_int_32;
typedef unsigned short png_uint_16;
typedef short png_int_16;
typedef unsigned char png_byte;
   typedef size_t png_size_t;
typedef png_int_32 png_fixed_point;
typedef void             * png_voidp;
typedef png_byte         * png_bytep;
typedef png_uint_32      * png_uint_32p;
typedef png_int_32       * png_int_32p;
typedef png_uint_16      * png_uint_16p;
typedef png_int_16       * png_int_16p;
typedef const char   * png_const_charp;
typedef char             * png_charp;
typedef png_fixed_point  * png_fixed_point_p;
typedef FILE                * png_FILE_p;
typedef double           * png_doublep;
typedef png_byte         *  * png_bytepp;
typedef png_uint_32      *  * png_uint_32pp;
typedef png_int_32       *  * png_int_32pp;
typedef png_uint_16      *  * png_uint_16pp;
typedef png_int_16       *  * png_int_16pp;
typedef const char   *  * png_const_charpp;
typedef char             *  * png_charpp;
typedef png_fixed_point  *  * png_fixed_point_pp;
typedef double           *  * png_doublepp;
typedef char             *  *  * png_charppp;
typedef charf *         png_zcharp;
typedef charf *  *   png_zcharpp;
typedef z_stream  *  png_zstreamp;
typedef struct png_color_struct
{
   png_byte red;
   png_byte green;
   png_byte blue;
} png_color;
typedef png_color  * png_colorp;
typedef png_color  *  * png_colorpp;
typedef struct png_color_16_struct
{
   png_byte index;    
   png_uint_16 red;   
   png_uint_16 green;
   png_uint_16 blue;
   png_uint_16 gray;  
} png_color_16;
typedef png_color_16  * png_color_16p;
typedef png_color_16  *  * png_color_16pp;
typedef struct png_color_8_struct
{
   png_byte red;   
   png_byte green;
   png_byte blue;
   png_byte gray;  
   png_byte alpha; 
} png_color_8;
typedef png_color_8  * png_color_8p;
typedef png_color_8  *  * png_color_8pp;
typedef struct png_sPLT_entry_struct
{
   png_uint_16 red;
   png_uint_16 green;
   png_uint_16 blue;
   png_uint_16 alpha;
   png_uint_16 frequency;
} png_sPLT_entry;
typedef png_sPLT_entry  * png_sPLT_entryp;
typedef png_sPLT_entry  *  * png_sPLT_entrypp;
typedef struct png_sPLT_struct
{
   png_charp name;           
   png_byte depth;           
   png_sPLT_entryp entries;  
   png_int_32 nentries;      
} png_sPLT_t;
typedef png_sPLT_t  * png_sPLT_tp;
typedef png_sPLT_t  *  * png_sPLT_tpp;
typedef struct png_text_struct
{
   int  compression;       
   png_charp key;          
   png_charp text;         
   png_size_t text_length; 
} png_text;
typedef png_text  * png_textp;
typedef png_text  *  * png_textpp;
typedef struct png_time_struct
{
   png_uint_16 year; 
   png_byte month;   
   png_byte day;     
   png_byte hour;    
   png_byte minute;  
   png_byte second;  
} png_time;
typedef png_time  * png_timep;
typedef png_time  *  * png_timepp;
typedef struct png_unknown_chunk_t
{
    png_byte name[5];
    png_byte *data;
    png_size_t size;
    png_byte location; 
}
png_unknown_chunk;
typedef png_unknown_chunk  * png_unknown_chunkp;
typedef png_unknown_chunk  *  * png_unknown_chunkpp;
typedef struct png_info_struct
{
   png_uint_32 width;       
   png_uint_32 height;      
   png_uint_32 valid;       
   png_uint_32 rowbytes;    
   png_colorp palette;      
   png_uint_16 num_palette; 
   png_uint_16 num_trans;   
   png_byte bit_depth;      
   png_byte color_type;     
   png_byte compression_type; 
   png_byte filter_type;    
   png_byte interlace_type; 
   png_byte channels;       
   png_byte pixel_depth;    
   png_byte spare_byte;     
   png_byte signature[8];   
   float gamma; 
   png_byte srgb_intent; 
   int num_text; 
   int max_text; 
   png_textp text; 
   png_time mod_time;
   png_color_8 sig_bit; 
   png_bytep trans; 
   png_color_16 trans_values; 
   png_color_16 background;
   png_int_32 x_offset; 
   png_int_32 y_offset; 
   png_byte offset_unit_type; 
   png_uint_32 x_pixels_per_unit; 
   png_uint_32 y_pixels_per_unit; 
   png_byte phys_unit_type; 
   png_uint_16p hist;
   float x_white;
   float y_white;
   float x_red;
   float y_red;
   float x_green;
   float y_green;
   float x_blue;
   float y_blue;
   png_charp pcal_purpose;  
   png_int_32 pcal_X0;      
   png_int_32 pcal_X1;      
   png_charp pcal_units;    
   png_charpp pcal_params;  
   png_byte pcal_type;      
   png_byte pcal_nparams;   
   png_uint_32 free_me;     
   png_unknown_chunkp unknown_chunks;
   png_size_t unknown_chunks_num;
   png_charp iccp_name;     
   png_charp iccp_profile;  
   png_uint_32 iccp_proflen;  
   png_byte iccp_compression; 
   png_sPLT_tp splt_palettes;
   png_uint_32 splt_palettes_num;
   png_byte scal_unit;         
   double scal_pixel_width;    
   double scal_pixel_height;   
   png_charp scal_s_width;     
   png_charp scal_s_height;    
   png_bytepp row_pointers;        
   png_fixed_point int_gamma; 
   png_fixed_point int_x_white;
   png_fixed_point int_y_white;
   png_fixed_point int_x_red;
   png_fixed_point int_y_red;
   png_fixed_point int_x_green;
   png_fixed_point int_y_green;
   png_fixed_point int_x_blue;
   png_fixed_point int_y_blue;
} png_info;
typedef png_info  * png_infop;
typedef png_info  *  * png_infopp;
typedef struct png_row_info_struct
{
   png_uint_32 width; 
   png_uint_32 rowbytes; 
   png_byte color_type; 
   png_byte bit_depth; 
   png_byte channels; 
   png_byte pixel_depth; 
} png_row_info;
typedef png_row_info  * png_row_infop;
typedef png_row_info  *  * png_row_infopp;
typedef struct png_struct_def png_struct;
typedef png_struct  * png_structp;
typedef void (__cdecl *png_error_ptr) (png_structp, png_const_charp);
typedef void (__cdecl *png_rw_ptr) (png_structp, png_bytep, png_size_t);
typedef void (__cdecl *png_flush_ptr) (png_structp);
typedef void (__cdecl *png_read_status_ptr) (png_structp, png_uint_32, int);
typedef void (__cdecl *png_write_status_ptr) (png_structp, png_uint_32, int);
typedef void (__cdecl *png_progressive_info_ptr) (png_structp, png_infop);
typedef void (__cdecl *png_progressive_end_ptr) (png_structp, png_infop);
typedef void (__cdecl *png_progressive_row_ptr) (png_structp, png_bytep, png_uint_32, int);
typedef void (__cdecl *png_user_transform_ptr) (png_structp, png_row_infop, png_bytep);
typedef int (__cdecl *png_user_chunk_ptr) (png_structp, png_unknown_chunkp);
typedef void (__cdecl *png_unknown_chunk_ptr) (png_structp);
typedef png_voidp (*png_malloc_ptr) (png_structp, png_size_t);
typedef void (*png_free_ptr) (png_structp, png_voidp);
struct png_struct_def
{
   jmp_buf jmpbuf;            
   png_error_ptr error_fn;    
   png_error_ptr warning_fn;  
   png_voidp error_ptr;       
   png_rw_ptr write_data_fn;  
   png_rw_ptr read_data_fn;   
   png_voidp io_ptr;          
   png_user_transform_ptr read_user_transform_fn; 
   png_user_transform_ptr write_user_transform_fn; 
   png_voidp user_transform_ptr; 
   png_byte user_transform_depth;    
   png_byte user_transform_channels; 
   png_uint_32 mode;          
   png_uint_32 flags;         
   png_uint_32 transformations; 
   z_stream zstream;          
   png_bytep zbuf;            
   png_size_t zbuf_size;      
   int zlib_level;            
   int zlib_method;           
   int zlib_window_bits;      
   int zlib_mem_level;        
   int zlib_strategy;         
   png_uint_32 width;         
   png_uint_32 height;        
   png_uint_32 num_rows;      
   png_uint_32 usr_width;     
   png_uint_32 rowbytes;      
   png_uint_32 irowbytes;     
   png_uint_32 iwidth;        
   png_uint_32 row_number;    
   png_bytep prev_row;        
   png_bytep row_buf;         
   png_bytep sub_row;         
   png_bytep up_row;          
   png_bytep avg_row;         
   png_bytep paeth_row;       
   png_row_info row_info;     
   png_uint_32 idat_size;     
   png_uint_32 crc;           
   png_colorp palette;        
   png_uint_16 num_palette;   
   png_uint_16 num_trans;     
   png_byte chunk_name[5];    
   png_byte compression;      
   png_byte filter;           
   png_byte interlaced;       
   png_byte pass;             
   png_byte do_filter;        
   png_byte color_type;       
   png_byte bit_depth;        
   png_byte usr_bit_depth;    
   png_byte pixel_depth;      
   png_byte channels;         
   png_byte usr_channels;     
   png_byte sig_bytes;        
   png_uint_16 filler;           
   png_byte background_gamma_type;
   float background_gamma;
   png_color_16 background;   
   png_color_16 background_1; 
   png_flush_ptr output_flush_fn;
   png_uint_32 flush_dist;    
   png_uint_32 flush_rows;    
   int gamma_shift;      
   float gamma;          
   float screen_gamma;   
   png_bytep gamma_table;     
   png_bytep gamma_from_1;    
   png_bytep gamma_to_1;      
   png_uint_16pp gamma_16_table; 
   png_uint_16pp gamma_16_from_1; 
   png_uint_16pp gamma_16_to_1; 
   png_color_8 sig_bit;       
   png_color_8 shift;         
   png_bytep trans;           
   png_color_16 trans_values; 
   png_read_status_ptr read_row_fn;   
   png_write_status_ptr write_row_fn; 
   png_progressive_info_ptr info_fn; 
   png_progressive_row_ptr row_fn;   
   png_progressive_end_ptr end_fn;   
   png_bytep save_buffer_ptr;        
   png_bytep save_buffer;            
   png_bytep current_buffer_ptr;     
   png_bytep current_buffer;         
   png_uint_32 push_length;          
   png_uint_32 skip_length;          
   png_size_t save_buffer_size;      
   png_size_t save_buffer_max;       
   png_size_t buffer_size;           
   png_size_t current_buffer_size;   
   int process_mode;                 
   int cur_palette;                  
     png_size_t current_text_size;   
     png_size_t current_text_left;   
     png_charp current_text;         
     png_charp current_text_ptr;     
   png_bytep palette_lookup;         
   png_bytep dither_index;           
   png_uint_16p hist;                
   png_byte heuristic_method;        
   png_byte num_prev_filters;        
   png_bytep prev_filters;           
   png_uint_16p filter_weights;      
   png_uint_16p inv_filter_weights;  
   png_uint_16p filter_costs;        
   png_uint_16p inv_filter_costs;    
   png_charp time_buffer;            
   png_uint_32 free_me;       
   png_voidp user_chunk_ptr;
   png_user_chunk_ptr read_user_chunk_fn; 
   int num_chunk_list;
   png_bytep chunk_list;
   png_byte rgb_to_gray_status;
   png_uint_16 rgb_to_gray_red_coeff;
   png_uint_16 rgb_to_gray_green_coeff;
   png_uint_16 rgb_to_gray_blue_coeff;
   png_uint_32 mng_features_permitted;
   png_fixed_point int_gamma;
   png_byte filter_type;
   png_byte     mmx_bitdepth_threshold;
   png_uint_32  mmx_rowbytes_threshold;
   png_uint_32  asm_flags;
   png_voidp mem_ptr;                
   png_malloc_ptr malloc_fn;         
   png_free_ptr free_fn;             
   png_bytep big_row_buf;         
   png_bytep dither_sort;            
   png_bytep index_to_palette;       
   png_bytep palette_to_index;       
   png_byte compression_type;
   png_uint_32 user_width_max;
   png_uint_32 user_height_max;
   png_unknown_chunk unknown_chunk;
  png_uint_32 old_big_row_buf_size, old_prev_row_size;
  png_charp chunkdata;  
};
typedef png_structp version_1_2_32;
typedef png_struct  *  * png_structpp;
extern  png_uint_32 __cdecl png_access_version_number (void);
extern  void __cdecl png_set_sig_bytes (png_structp png_ptr, int num_bytes);
extern  int __cdecl png_sig_cmp (png_bytep sig, png_size_t start, png_size_t num_to_check);
extern  int __cdecl png_check_sig (png_bytep sig, int num);
extern  png_structp __cdecl png_create_read_struct
   (png_const_charp user_png_ver, png_voidp error_ptr, png_error_ptr error_fn, png_error_ptr warn_fn);
extern  png_structp __cdecl png_create_write_struct
   (png_const_charp user_png_ver, png_voidp error_ptr, png_error_ptr error_fn, png_error_ptr warn_fn);
extern  png_uint_32 __cdecl png_get_compression_buffer_size
   (png_structp png_ptr);
extern  void __cdecl png_set_compression_buffer_size
   (png_structp png_ptr, png_uint_32 size);
extern  int __cdecl png_reset_zstream (png_structp png_ptr);
extern  png_structp __cdecl png_create_read_struct_2
   (png_const_charp user_png_ver, png_voidp error_ptr, png_error_ptr error_fn, png_error_ptr warn_fn, png_voidp mem_ptr, png_malloc_ptr malloc_fn, png_free_ptr free_fn);
extern  png_structp __cdecl png_create_write_struct_2
   (png_const_charp user_png_ver, png_voidp error_ptr, png_error_ptr error_fn, png_error_ptr warn_fn, png_voidp mem_ptr, png_malloc_ptr malloc_fn, png_free_ptr free_fn);
extern  void __cdecl png_write_chunk (png_structp png_ptr, png_bytep chunk_name, png_bytep data, png_size_t length);
extern  void __cdecl png_write_chunk_start (png_structp png_ptr, png_bytep chunk_name, png_uint_32 length);
extern  void __cdecl png_write_chunk_data (png_structp png_ptr, png_bytep data, png_size_t length);
extern  void __cdecl png_write_chunk_end (png_structp png_ptr);
extern  png_infop __cdecl png_create_info_struct
   (png_structp png_ptr);
extern  void __cdecl png_info_init (png_infop info_ptr);
extern  void __cdecl png_info_init_3 (png_infopp info_ptr, png_size_t png_info_struct_size);
extern  void __cdecl png_write_info_before_PLTE (png_structp png_ptr, png_infop info_ptr);
extern  void __cdecl png_write_info (png_structp png_ptr, png_infop info_ptr);
extern  void __cdecl png_read_info (png_structp png_ptr, png_infop info_ptr);
extern  png_charp __cdecl png_convert_to_rfc1123
   (png_structp png_ptr, png_timep ptime);
extern  void __cdecl png_convert_from_struct_tm (png_timep ptime, struct tm * ttime);
extern  void __cdecl png_convert_from_time_t (png_timep ptime, time_t ttime);
extern  void __cdecl png_set_expand (png_structp png_ptr);
extern  void __cdecl png_set_expand_gray_1_2_4_to_8 (png_structp png_ptr);
extern  void __cdecl png_set_palette_to_rgb (png_structp png_ptr);
extern  void __cdecl png_set_tRNS_to_alpha (png_structp png_ptr);
extern  void __cdecl png_set_gray_1_2_4_to_8 (png_structp png_ptr);
extern  void __cdecl png_set_bgr (png_structp png_ptr);
extern  void __cdecl png_set_gray_to_rgb (png_structp png_ptr);
extern  void __cdecl png_set_rgb_to_gray (png_structp png_ptr, int error_action, double red, double green );
extern  void __cdecl png_set_rgb_to_gray_fixed (png_structp png_ptr, int error_action, png_fixed_point red, png_fixed_point green );
extern  png_byte __cdecl png_get_rgb_to_gray_status (png_structp png_ptr);
extern  void __cdecl png_build_grayscale_palette (int bit_depth, png_colorp palette);
extern  void __cdecl png_set_strip_alpha (png_structp png_ptr);
extern  void __cdecl png_set_swap_alpha (png_structp png_ptr);
extern  void __cdecl png_set_invert_alpha (png_structp png_ptr);
extern  void __cdecl png_set_filler (png_structp png_ptr, png_uint_32 filler, int flags);
extern  void __cdecl png_set_add_alpha (png_structp png_ptr, png_uint_32 filler, int flags);
extern  void __cdecl png_set_swap (png_structp png_ptr);
extern  void __cdecl png_set_packing (png_structp png_ptr);
extern  void __cdecl png_set_packswap (png_structp png_ptr);
extern  void __cdecl png_set_shift (png_structp png_ptr, png_color_8p true_bits);
extern  int __cdecl png_set_interlace_handling (png_structp png_ptr);
extern  void __cdecl png_set_invert_mono (png_structp png_ptr);
extern  void __cdecl png_set_background (png_structp png_ptr, png_color_16p background_color, int background_gamma_code, int need_expand, double background_gamma);
extern  void __cdecl png_set_strip_16 (png_structp png_ptr);
extern  void __cdecl png_set_dither (png_structp png_ptr, png_colorp palette, int num_palette, int maximum_colors, png_uint_16p histogram, int full_dither);
extern  void __cdecl png_set_gamma (png_structp png_ptr, double screen_gamma, double default_file_gamma);
extern  void __cdecl png_permit_empty_plte (png_structp png_ptr, int empty_plte_permitted);
extern  void __cdecl png_set_flush (png_structp png_ptr, int nrows);
extern  void __cdecl png_write_flush (png_structp png_ptr);
extern  void __cdecl png_start_read_image (png_structp png_ptr);
extern  void __cdecl png_read_update_info (png_structp png_ptr, png_infop info_ptr);
extern  void __cdecl png_read_rows (png_structp png_ptr, png_bytepp row, png_bytepp display_row, png_uint_32 num_rows);
extern  void __cdecl png_read_row (png_structp png_ptr, png_bytep row, png_bytep display_row);
extern  void __cdecl png_read_image (png_structp png_ptr, png_bytepp image);
extern  void __cdecl png_write_row (png_structp png_ptr, png_bytep row);
extern  void __cdecl png_write_rows (png_structp png_ptr, png_bytepp row, png_uint_32 num_rows);
extern  void __cdecl png_write_image (png_structp png_ptr, png_bytepp image);
extern  void __cdecl png_write_end (png_structp png_ptr, png_infop info_ptr);
extern  void __cdecl png_read_end (png_structp png_ptr, png_infop info_ptr);
extern  void __cdecl png_destroy_info_struct (png_structp png_ptr, png_infopp info_ptr_ptr);
extern  void __cdecl png_destroy_read_struct (png_structpp png_ptr_ptr, png_infopp info_ptr_ptr, png_infopp end_info_ptr_ptr);
extern void png_read_destroy (png_structp png_ptr, png_infop info_ptr, png_infop end_info_ptr);
extern  void __cdecl png_destroy_write_struct
   (png_structpp png_ptr_ptr, png_infopp info_ptr_ptr);
extern void png_write_destroy (png_structp png_ptr);
extern  void __cdecl png_set_crc_action (png_structp png_ptr, int crit_action, int ancil_action);
extern  void __cdecl png_set_filter (png_structp png_ptr, int method, int filters);
extern  void __cdecl png_set_filter_heuristics (png_structp png_ptr, int heuristic_method, int num_weights, png_doublep filter_weights, png_doublep filter_costs);
extern  void __cdecl png_set_compression_level (png_structp png_ptr, int level);
extern  void __cdecl png_set_compression_mem_level
   (png_structp png_ptr, int mem_level);
extern  void __cdecl png_set_compression_strategy
   (png_structp png_ptr, int strategy);
extern  void __cdecl png_set_compression_window_bits
   (png_structp png_ptr, int window_bits);
extern  void __cdecl png_set_compression_method (png_structp png_ptr, int method);
extern  void __cdecl png_init_io (png_structp png_ptr, png_FILE_p fp);
extern  void __cdecl png_set_error_fn (png_structp png_ptr, png_voidp error_ptr, png_error_ptr error_fn, png_error_ptr warning_fn);
extern  png_voidp __cdecl png_get_error_ptr (png_structp png_ptr);
extern  void __cdecl png_set_write_fn (png_structp png_ptr, png_voidp io_ptr, png_rw_ptr write_data_fn, png_flush_ptr output_flush_fn);
extern  void __cdecl png_set_read_fn (png_structp png_ptr, png_voidp io_ptr, png_rw_ptr read_data_fn);
extern  png_voidp __cdecl png_get_io_ptr (png_structp png_ptr);
extern  void __cdecl png_set_read_status_fn (png_structp png_ptr, png_read_status_ptr read_row_fn);
extern  void __cdecl png_set_write_status_fn (png_structp png_ptr, png_write_status_ptr write_row_fn);
extern  void __cdecl png_set_mem_fn (png_structp png_ptr, png_voidp mem_ptr, png_malloc_ptr malloc_fn, png_free_ptr free_fn);
extern  png_voidp __cdecl png_get_mem_ptr (png_structp png_ptr);
extern  void __cdecl png_set_read_user_transform_fn (png_structp png_ptr, png_user_transform_ptr read_user_transform_fn);
extern  void __cdecl png_set_write_user_transform_fn (png_structp png_ptr, png_user_transform_ptr write_user_transform_fn);
extern  void __cdecl png_set_user_transform_info (png_structp png_ptr, png_voidp user_transform_ptr, int user_transform_depth, int user_transform_channels);
extern  png_voidp __cdecl png_get_user_transform_ptr
   (png_structp png_ptr);
extern  void __cdecl png_set_read_user_chunk_fn (png_structp png_ptr, png_voidp user_chunk_ptr, png_user_chunk_ptr read_user_chunk_fn);
extern  png_voidp __cdecl png_get_user_chunk_ptr (png_structp png_ptr);
extern  void __cdecl png_set_progressive_read_fn (png_structp png_ptr, png_voidp progressive_ptr, png_progressive_info_ptr info_fn, png_progressive_row_ptr row_fn, png_progressive_end_ptr end_fn);
extern  png_voidp __cdecl png_get_progressive_ptr
   (png_structp png_ptr);
extern  void __cdecl png_process_data (png_structp png_ptr, png_infop info_ptr, png_bytep buffer, png_size_t buffer_size);
extern  void __cdecl png_progressive_combine_row (png_structp png_ptr, png_bytep old_row, png_bytep new_row);
extern  png_voidp __cdecl png_malloc (png_structp png_ptr, png_uint_32 size);
extern  png_voidp __cdecl png_malloc_warn (png_structp png_ptr, png_uint_32 size);
extern  void __cdecl png_free (png_structp png_ptr, png_voidp ptr);
extern  void __cdecl png_free_data (png_structp png_ptr, png_infop info_ptr, png_uint_32 free_me, int num);
extern  void __cdecl png_data_freer (png_structp png_ptr, png_infop info_ptr, int freer, png_uint_32 mask);
extern  png_voidp __cdecl png_malloc_default (png_structp png_ptr, png_uint_32 size);
extern  void __cdecl png_free_default (png_structp png_ptr, png_voidp ptr);
extern  png_voidp __cdecl png_memcpy_check (png_structp png_ptr, png_voidp s1, png_voidp s2, png_uint_32 size);
extern  png_voidp __cdecl png_memset_check (png_structp png_ptr, png_voidp s1, int value, png_uint_32 size);
extern  void __cdecl png_error (png_structp png_ptr, png_const_charp error_message);
extern  void __cdecl png_chunk_error (png_structp png_ptr, png_const_charp error_message);
extern  void __cdecl png_warning (png_structp png_ptr, png_const_charp warning_message);
extern  void __cdecl png_chunk_warning (png_structp png_ptr, png_const_charp warning_message);
extern  png_uint_32 __cdecl png_get_valid (png_structp png_ptr, png_infop info_ptr, png_uint_32 flag);
extern  png_uint_32 __cdecl png_get_rowbytes (png_structp png_ptr, png_infop info_ptr);
extern  png_bytepp __cdecl png_get_rows (png_structp png_ptr, png_infop info_ptr);
extern  void __cdecl png_set_rows (png_structp png_ptr, png_infop info_ptr, png_bytepp row_pointers);
extern  png_byte __cdecl png_get_channels (png_structp png_ptr, png_infop info_ptr);
extern  png_uint_32 __cdecl png_get_image_width (png_structp png_ptr, png_infop info_ptr);
extern  png_uint_32 __cdecl png_get_image_height (png_structp png_ptr, png_infop info_ptr);
extern  png_byte __cdecl png_get_bit_depth (png_structp png_ptr, png_infop info_ptr);
extern  png_byte __cdecl png_get_color_type (png_structp png_ptr, png_infop info_ptr);
extern  png_byte __cdecl png_get_filter_type (png_structp png_ptr, png_infop info_ptr);
extern  png_byte __cdecl png_get_interlace_type (png_structp png_ptr, png_infop info_ptr);
extern  png_byte __cdecl png_get_compression_type (png_structp png_ptr, png_infop info_ptr);
extern  png_uint_32 __cdecl png_get_pixels_per_meter (png_structp png_ptr, png_infop info_ptr);
extern  png_uint_32 __cdecl png_get_x_pixels_per_meter (png_structp png_ptr, png_infop info_ptr);
extern  png_uint_32 __cdecl png_get_y_pixels_per_meter (png_structp png_ptr, png_infop info_ptr);
extern  float __cdecl png_get_pixel_aspect_ratio (png_structp png_ptr, png_infop info_ptr);
extern  png_int_32 __cdecl png_get_x_offset_pixels (png_structp png_ptr, png_infop info_ptr);
extern  png_int_32 __cdecl png_get_y_offset_pixels (png_structp png_ptr, png_infop info_ptr);
extern  png_int_32 __cdecl png_get_x_offset_microns (png_structp png_ptr, png_infop info_ptr);
extern  png_int_32 __cdecl png_get_y_offset_microns (png_structp png_ptr, png_infop info_ptr);
extern  png_bytep __cdecl png_get_signature (png_structp png_ptr, png_infop info_ptr);
extern  png_uint_32 __cdecl png_get_bKGD (png_structp png_ptr, png_infop info_ptr, png_color_16p *background);
extern  void __cdecl png_set_bKGD (png_structp png_ptr, png_infop info_ptr, png_color_16p background);
extern  png_uint_32 __cdecl png_get_cHRM (png_structp png_ptr, png_infop info_ptr, double *white_x, double *white_y, double *red_x, double *red_y, double *green_x, double *green_y, double *blue_x, double *blue_y);
extern  png_uint_32 __cdecl png_get_cHRM_fixed (png_structp png_ptr, png_infop info_ptr, png_fixed_point *int_white_x, png_fixed_point *int_white_y, png_fixed_point *int_red_x, png_fixed_point *int_red_y, png_fixed_point *int_green_x, png_fixed_point *int_green_y, png_fixed_point *int_blue_x, png_fixed_point *int_blue_y);
extern  void __cdecl png_set_cHRM (png_structp png_ptr, png_infop info_ptr, double white_x, double white_y, double red_x, double red_y, double green_x, double green_y, double blue_x, double blue_y);
extern  void __cdecl png_set_cHRM_fixed (png_structp png_ptr, png_infop info_ptr, png_fixed_point int_white_x, png_fixed_point int_white_y, png_fixed_point int_red_x, png_fixed_point int_red_y, png_fixed_point int_green_x, png_fixed_point int_green_y, png_fixed_point int_blue_x, png_fixed_point int_blue_y);
extern  png_uint_32 __cdecl png_get_gAMA (png_structp png_ptr, png_infop info_ptr, double *file_gamma);
extern  png_uint_32 __cdecl png_get_gAMA_fixed (png_structp png_ptr, png_infop info_ptr, png_fixed_point *int_file_gamma);
extern  void __cdecl png_set_gAMA (png_structp png_ptr, png_infop info_ptr, double file_gamma);
extern  void __cdecl png_set_gAMA_fixed (png_structp png_ptr, png_infop info_ptr, png_fixed_point int_file_gamma);
extern  png_uint_32 __cdecl png_get_hIST (png_structp png_ptr, png_infop info_ptr, png_uint_16p *hist);
extern  void __cdecl png_set_hIST (png_structp png_ptr, png_infop info_ptr, png_uint_16p hist);
extern  png_uint_32 __cdecl png_get_IHDR (png_structp png_ptr, png_infop info_ptr, png_uint_32 *width, png_uint_32 *height, int *bit_depth, int *color_type, int *interlace_method, int *compression_method, int *filter_method);
extern  void __cdecl png_set_IHDR (png_structp png_ptr, png_infop info_ptr, png_uint_32 width, png_uint_32 height, int bit_depth, int color_type, int interlace_method, int compression_method, int filter_method);
extern  png_uint_32 __cdecl png_get_oFFs (png_structp png_ptr, png_infop info_ptr, png_int_32 *offset_x, png_int_32 *offset_y, int *unit_type);
extern  void __cdecl png_set_oFFs (png_structp png_ptr, png_infop info_ptr, png_int_32 offset_x, png_int_32 offset_y, int unit_type);
extern  png_uint_32 __cdecl png_get_pCAL (png_structp png_ptr, png_infop info_ptr, png_charp *purpose, png_int_32 *X0, png_int_32 *X1, int *type, int *nparams, png_charp *units, png_charpp *params);
extern  void __cdecl png_set_pCAL (png_structp png_ptr, png_infop info_ptr, png_charp purpose, png_int_32 X0, png_int_32 X1, int type, int nparams, png_charp units, png_charpp params);
extern  png_uint_32 __cdecl png_get_pHYs (png_structp png_ptr, png_infop info_ptr, png_uint_32 *res_x, png_uint_32 *res_y, int *unit_type);
extern  void __cdecl png_set_pHYs (png_structp png_ptr, png_infop info_ptr, png_uint_32 res_x, png_uint_32 res_y, int unit_type);
extern  png_uint_32 __cdecl png_get_PLTE (png_structp png_ptr, png_infop info_ptr, png_colorp *palette, int *num_palette);
extern  void __cdecl png_set_PLTE (png_structp png_ptr, png_infop info_ptr, png_colorp palette, int num_palette);
extern  png_uint_32 __cdecl png_get_sBIT (png_structp png_ptr, png_infop info_ptr, png_color_8p *sig_bit);
extern  void __cdecl png_set_sBIT (png_structp png_ptr, png_infop info_ptr, png_color_8p sig_bit);
extern  png_uint_32 __cdecl png_get_sRGB (png_structp png_ptr, png_infop info_ptr, int *intent);
extern  void __cdecl png_set_sRGB (png_structp png_ptr, png_infop info_ptr, int intent);
extern  void __cdecl png_set_sRGB_gAMA_and_cHRM (png_structp png_ptr, png_infop info_ptr, int intent);
extern  png_uint_32 __cdecl png_get_iCCP (png_structp png_ptr, png_infop info_ptr, png_charpp name, int *compression_type, png_charpp profile, png_uint_32 *proflen);
extern  void __cdecl png_set_iCCP (png_structp png_ptr, png_infop info_ptr, png_charp name, int compression_type, png_charp profile, png_uint_32 proflen);
extern  png_uint_32 __cdecl png_get_sPLT (png_structp png_ptr, png_infop info_ptr, png_sPLT_tpp entries);
extern  void __cdecl png_set_sPLT (png_structp png_ptr, png_infop info_ptr, png_sPLT_tp entries, int nentries);
extern  png_uint_32 __cdecl png_get_text (png_structp png_ptr, png_infop info_ptr, png_textp *text_ptr, int *num_text);
extern  void __cdecl png_set_text (png_structp png_ptr, png_infop info_ptr, png_textp text_ptr, int num_text);
extern  png_uint_32 __cdecl png_get_tIME (png_structp png_ptr, png_infop info_ptr, png_timep *mod_time);
extern  void __cdecl png_set_tIME (png_structp png_ptr, png_infop info_ptr, png_timep mod_time);
extern  png_uint_32 __cdecl png_get_tRNS (png_structp png_ptr, png_infop info_ptr, png_bytep *trans, int *num_trans, png_color_16p *trans_values);
extern  void __cdecl png_set_tRNS (png_structp png_ptr, png_infop info_ptr, png_bytep trans, int num_trans, png_color_16p trans_values);
extern  png_uint_32 __cdecl png_get_sCAL (png_structp png_ptr, png_infop info_ptr, int *unit, double *width, double *height);
extern  void __cdecl png_set_sCAL (png_structp png_ptr, png_infop info_ptr, int unit, double width, double height);
extern  void __cdecl png_set_keep_unknown_chunks (png_structp png_ptr, int keep, png_bytep chunk_list, int num_chunks);
extern  void __cdecl png_set_unknown_chunks (png_structp png_ptr, png_infop info_ptr, png_unknown_chunkp unknowns, int num_unknowns);
extern  void __cdecl png_set_unknown_chunk_location
   (png_structp png_ptr, png_infop info_ptr, int chunk, int location);
extern  png_uint_32 __cdecl png_get_unknown_chunks (png_structp png_ptr, png_infop info_ptr, png_unknown_chunkpp entries);
 int __cdecl png_handle_as_unknown (png_structp png_ptr, png_bytep chunk_name);
extern  void __cdecl png_set_invalid (png_structp png_ptr, png_infop info_ptr, int mask);
extern  void __cdecl png_read_png (png_structp png_ptr, png_infop info_ptr, int transforms, png_voidp params);
extern  void __cdecl png_write_png (png_structp png_ptr, png_infop info_ptr, int transforms, png_voidp params);
extern  png_charp __cdecl png_get_copyright (png_structp png_ptr);
extern  png_charp __cdecl png_get_header_ver (png_structp png_ptr);
extern  png_charp __cdecl png_get_header_version (png_structp png_ptr);
extern  png_charp __cdecl png_get_libpng_ver (png_structp png_ptr);
extern  png_uint_32 __cdecl png_permit_mng_features (png_structp png_ptr, png_uint_32 mng_features_permitted);
extern  png_uint_32 __cdecl png_get_mmx_flagmask
   (int flag_select, int *compilerID);
extern  png_uint_32 __cdecl png_get_asm_flagmask
   (int flag_select);
extern  png_uint_32 __cdecl png_get_asm_flags
   (png_structp png_ptr);
extern  png_byte __cdecl png_get_mmx_bitdepth_threshold
   (png_structp png_ptr);
extern  png_uint_32 __cdecl png_get_mmx_rowbytes_threshold
   (png_structp png_ptr);
extern  void __cdecl png_set_asm_flags
   (png_structp png_ptr, png_uint_32 asm_flags);
extern  void __cdecl png_set_mmx_thresholds
   (png_structp png_ptr, png_byte mmx_bitdepth_threshold, png_uint_32 mmx_rowbytes_threshold);
extern  int __cdecl png_mmx_support (void);
extern  void __cdecl png_set_strip_error_numbers (png_structp png_ptr, png_uint_32 strip_mode);
extern  void __cdecl png_set_user_limits (png_structp png_ptr, png_uint_32 user_width_max, png_uint_32 user_height_max);
extern  png_uint_32 __cdecl png_get_user_width_max (png_structp png_ptr);
extern  png_uint_32 __cdecl png_get_user_height_max (png_structp png_ptr);
extern  png_uint_32 __cdecl png_get_uint_32 (png_bytep buf);
extern  png_uint_16 __cdecl png_get_uint_16 (png_bytep buf);
extern  png_int_32 __cdecl png_get_int_32 (png_bytep buf);
extern  png_uint_32 __cdecl png_get_uint_31
  (png_structp png_ptr, png_bytep buf);
extern  void __cdecl png_save_uint_32
   (png_bytep buf, png_uint_32 i);
extern  void __cdecl png_save_int_32
   (png_bytep buf, png_int_32 i);
extern  void __cdecl png_save_uint_16
   (png_bytep buf, unsigned int i);
extern  void __cdecl png_read_init (png_structp png_ptr);
extern  void __cdecl png_read_init_3 (png_structpp ptr_ptr, png_const_charp user_png_ver, png_size_t png_struct_size);
extern  void __cdecl png_read_init_2 (png_structp png_ptr, png_const_charp user_png_ver, png_size_t png_struct_size, png_size_t png_info_size);
extern  void __cdecl png_write_init (png_structp png_ptr);
extern  void __cdecl png_write_init_3 (png_structpp ptr_ptr, png_const_charp user_png_ver, png_size_t png_struct_size);
extern  void __cdecl png_write_init_2 (png_structp png_ptr, png_const_charp user_png_ver, png_size_t png_struct_size, png_size_t png_info_size);
 png_voidp png_create_struct (int type);
 void png_destroy_struct (png_voidp struct_ptr);
 png_voidp png_create_struct_2 (int type, png_malloc_ptr malloc_fn, png_voidp mem_ptr);
 void png_destroy_struct_2 (png_voidp struct_ptr, png_free_ptr free_fn, png_voidp mem_ptr);
 void png_info_destroy (png_structp png_ptr, png_infop info_ptr);
 voidpf png_zalloc (voidpf png_ptr, uInt items, uInt size);
 void png_zfree (voidpf png_ptr, voidpf ptr);
 void __cdecl png_default_read_data (png_structp png_ptr, png_bytep data, png_size_t length);
 void __cdecl png_push_fill_buffer (png_structp png_ptr, png_bytep buffer, png_size_t length);
 void __cdecl png_default_write_data (png_structp png_ptr, png_bytep data, png_size_t length);
 void __cdecl png_default_flush (png_structp png_ptr);
 void png_reset_crc (png_structp png_ptr);
 void png_write_data (png_structp png_ptr, png_bytep data, png_size_t length);
 void png_read_data (png_structp png_ptr, png_bytep data, png_size_t length);
 void png_crc_read (png_structp png_ptr, png_bytep buf, png_size_t length);
 void png_decompress_chunk (png_structp png_ptr, int comp_type, png_size_t chunklength, png_size_t prefix_length, png_size_t *data_length);
 int png_crc_finish (png_structp png_ptr, png_uint_32 skip);
 int png_crc_error (png_structp png_ptr);
 void png_calculate_crc (png_structp png_ptr, png_bytep ptr, png_size_t length);
 void png_flush (png_structp png_ptr);
 void png_write_sig (png_structp png_ptr);
 void png_write_IHDR (png_structp png_ptr, png_uint_32 width, png_uint_32 height, int bit_depth, int color_type, int compression_method, int filter_method, int interlace_method);
 void png_write_PLTE (png_structp png_ptr, png_colorp palette, png_uint_32 num_pal);
 void png_write_IDAT (png_structp png_ptr, png_bytep data, png_size_t length);
 void png_write_IEND (png_structp png_ptr);
 void png_write_gAMA (png_structp png_ptr, double file_gamma);
 void png_write_gAMA_fixed (png_structp png_ptr, png_fixed_point file_gamma);
 void png_write_sBIT (png_structp png_ptr, png_color_8p sbit, int color_type);
 void png_write_cHRM (png_structp png_ptr, double white_x, double white_y, double red_x, double red_y, double green_x, double green_y, double blue_x, double blue_y);
 void png_write_cHRM_fixed (png_structp png_ptr, png_fixed_point int_white_x, png_fixed_point int_white_y, png_fixed_point int_red_x, png_fixed_point int_red_y, png_fixed_point int_green_x, png_fixed_point int_green_y, png_fixed_point int_blue_x, png_fixed_point int_blue_y);
 void png_write_sRGB (png_structp png_ptr, int intent);
 void png_write_iCCP (png_structp png_ptr, png_charp name, int compression_type, png_charp profile, int proflen);
 void png_write_sPLT (png_structp png_ptr, png_sPLT_tp palette);
 void png_write_tRNS (png_structp png_ptr, png_bytep trans, png_color_16p values, int number, int color_type);
 void png_write_bKGD (png_structp png_ptr, png_color_16p values, int color_type);
 void png_write_hIST (png_structp png_ptr, png_uint_16p hist, int num_hist);
 png_size_t png_check_keyword (png_structp png_ptr, png_charp key, png_charpp new_key);
 void png_write_tEXt (png_structp png_ptr, png_charp key, png_charp text, png_size_t text_len);
 void png_write_zTXt (png_structp png_ptr, png_charp key, png_charp text, png_size_t text_len, int compression);
 int png_set_text_2 (png_structp png_ptr, png_infop info_ptr, png_textp text_ptr, int num_text);
 void png_write_oFFs (png_structp png_ptr, png_int_32 x_offset, png_int_32 y_offset, int unit_type);
 void png_write_pCAL (png_structp png_ptr, png_charp purpose, png_int_32 X0, png_int_32 X1, int type, int nparams, png_charp units, png_charpp params);
 void png_write_pHYs (png_structp png_ptr, png_uint_32 x_pixels_per_unit, png_uint_32 y_pixels_per_unit, int unit_type);
 void png_write_tIME (png_structp png_ptr, png_timep mod_time);
 void png_write_sCAL (png_structp png_ptr, int unit, double width, double height);
 void png_write_finish_row (png_structp png_ptr);
 void png_write_start_row (png_structp png_ptr);
 void png_build_gamma_table (png_structp png_ptr);
 void png_combine_row (png_structp png_ptr, png_bytep row, int mask);
 void png_do_read_interlace (png_structp png_ptr);
 void png_do_write_interlace (png_row_infop row_info, png_bytep row, int pass);
 void png_read_filter_row (png_structp png_ptr, png_row_infop row_info, png_bytep row, png_bytep prev_row, int filter);
 void png_write_find_filter (png_structp png_ptr, png_row_infop row_info);
 void png_write_filtered_row (png_structp png_ptr, png_bytep filtered_row);
 void png_read_finish_row (png_structp png_ptr);
 void png_read_start_row (png_structp png_ptr);
 void png_read_transform_info (png_structp png_ptr, png_infop info_ptr);
 void png_do_read_filler (png_row_infop row_info, png_bytep row, png_uint_32 filler, png_uint_32 flags);
 void png_do_read_swap_alpha (png_row_infop row_info, png_bytep row);
 void png_do_write_swap_alpha (png_row_infop row_info, png_bytep row);
 void png_do_read_invert_alpha (png_row_infop row_info, png_bytep row);
 void png_do_write_invert_alpha (png_row_infop row_info, png_bytep row);
 void png_do_strip_filler (png_row_infop row_info, png_bytep row, png_uint_32 flags);
 void png_do_swap (png_row_infop row_info, png_bytep row);
 void png_do_packswap (png_row_infop row_info, png_bytep row);
 int png_do_rgb_to_gray (png_structp png_ptr, png_row_infop row_info, png_bytep row);
 void png_do_gray_to_rgb (png_row_infop row_info, png_bytep row);
 void png_do_unpack (png_row_infop row_info, png_bytep row);
 void png_do_unshift (png_row_infop row_info, png_bytep row, png_color_8p sig_bits);
 void png_do_invert (png_row_infop row_info, png_bytep row);
 void png_do_chop (png_row_infop row_info, png_bytep row);
 void png_do_dither (png_row_infop row_info, png_bytep row, png_bytep palette_lookup, png_bytep dither_lookup);
 void png_do_bgr (png_row_infop row_info, png_bytep row);
 void png_do_pack (png_row_infop row_info, png_bytep row, png_uint_32 bit_depth);
 void png_do_shift (png_row_infop row_info, png_bytep row, png_color_8p bit_depth);
 void png_do_background (png_row_infop row_info, png_bytep row, png_color_16p trans_values, png_color_16p background, png_color_16p background_1, png_bytep gamma_table, png_bytep gamma_from_1, png_bytep gamma_to_1, png_uint_16pp gamma_16, png_uint_16pp gamma_16_from_1, png_uint_16pp gamma_16_to_1, int gamma_shift);
 void png_do_gamma (png_row_infop row_info, png_bytep row, png_bytep gamma_table, png_uint_16pp gamma_16_table, int gamma_shift);
 void png_do_expand_palette (png_row_infop row_info, png_bytep row, png_colorp palette, png_bytep trans, int num_trans);
 void png_do_expand (png_row_infop row_info, png_bytep row, png_color_16p trans_value);
 void png_handle_IHDR (png_structp png_ptr, png_infop info_ptr, png_uint_32 length);
 void png_handle_PLTE (png_structp png_ptr, png_infop info_ptr, png_uint_32 length);
 void png_handle_IEND (png_structp png_ptr, png_infop info_ptr, png_uint_32 length);
 void png_handle_bKGD (png_structp png_ptr, png_infop info_ptr, png_uint_32 length);
 void png_handle_cHRM (png_structp png_ptr, png_infop info_ptr, png_uint_32 length);
 void png_handle_gAMA (png_structp png_ptr, png_infop info_ptr, png_uint_32 length);
 void png_handle_hIST (png_structp png_ptr, png_infop info_ptr, png_uint_32 length);
extern void png_handle_iCCP (png_structp png_ptr, png_infop info_ptr, png_uint_32 length);
 void png_handle_oFFs (png_structp png_ptr, png_infop info_ptr, png_uint_32 length);
 void png_handle_pCAL (png_structp png_ptr, png_infop info_ptr, png_uint_32 length);
 void png_handle_pHYs (png_structp png_ptr, png_infop info_ptr, png_uint_32 length);
 void png_handle_sBIT (png_structp png_ptr, png_infop info_ptr, png_uint_32 length);
 void png_handle_sCAL (png_structp png_ptr, png_infop info_ptr, png_uint_32 length);
extern void png_handle_sPLT (png_structp png_ptr, png_infop info_ptr, png_uint_32 length);
 void png_handle_sRGB (png_structp png_ptr, png_infop info_ptr, png_uint_32 length);
 void png_handle_tEXt (png_structp png_ptr, png_infop info_ptr, png_uint_32 length);
 void png_handle_tIME (png_structp png_ptr, png_infop info_ptr, png_uint_32 length);
 void png_handle_tRNS (png_structp png_ptr, png_infop info_ptr, png_uint_32 length);
 void png_handle_zTXt (png_structp png_ptr, png_infop info_ptr, png_uint_32 length);
 void png_handle_unknown (png_structp png_ptr, png_infop info_ptr, png_uint_32 length);
 void png_check_chunk_name (png_structp png_ptr, png_bytep chunk_name);
 void png_do_read_transformations (png_structp png_ptr);
 void png_do_write_transformations (png_structp png_ptr);
 void png_init_read_transformations (png_structp png_ptr);
 void png_push_read_chunk (png_structp png_ptr, png_infop info_ptr);
 void png_push_read_sig (png_structp png_ptr, png_infop info_ptr);
 void png_push_check_crc (png_structp png_ptr);
 void png_push_crc_skip (png_structp png_ptr, png_uint_32 length);
 void png_push_crc_finish (png_structp png_ptr);
 void png_push_save_buffer (png_structp png_ptr);
 void png_push_restore_buffer (png_structp png_ptr, png_bytep buffer, png_size_t buffer_length);
 void png_push_read_IDAT (png_structp png_ptr);
 void png_process_IDAT_data (png_structp png_ptr, png_bytep buffer, png_size_t buffer_length);
 void png_push_process_row (png_structp png_ptr);
 void png_push_handle_unknown (png_structp png_ptr, png_infop info_ptr, png_uint_32 length);
 void png_push_have_info (png_structp png_ptr, png_infop info_ptr);
 void png_push_have_end (png_structp png_ptr, png_infop info_ptr);
 void png_push_have_row (png_structp png_ptr, png_bytep row);
 void png_push_read_end (png_structp png_ptr, png_infop info_ptr);
 void png_process_some_data (png_structp png_ptr, png_infop info_ptr);
 void png_read_push_finish_row (png_structp png_ptr);
 void png_push_handle_tEXt (png_structp png_ptr, png_infop info_ptr, png_uint_32 length);
 void png_push_read_tEXt (png_structp png_ptr, png_infop info_ptr);
 void png_push_handle_zTXt (png_structp png_ptr, png_infop info_ptr, png_uint_32 length);
 void png_push_read_zTXt (png_structp png_ptr, png_infop info_ptr);
 void png_do_read_intrapixel (png_row_infop row_info, png_bytep row);
 void png_do_write_intrapixel (png_row_infop row_info, png_bytep row);
 void png_init_mmx_flags (png_structp png_ptr);
 png_uint_32 png_read_chunk_header (png_structp png_ptr);
png_uint_32 __cdecl
png_get_uint_31(png_structp png_ptr, png_bytep buf)
{
   png_uint_32 i = ((png_uint_32)(*buf) << 24) +
      ((png_uint_32)(*(buf + 1)) << 16) +
      ((png_uint_32)(*(buf + 2)) << 8) +
      (png_uint_32)(*(buf + 3));
   if (i > ((png_uint_32)0x7fffffffL))
     png_error(png_ptr, "PNG unsigned integer out of range.");
   return (i);
}
png_uint_32 __cdecl
png_get_uint_32(png_bytep buf)
{
   png_uint_32 i = ((png_uint_32)(*buf) << 24) +
      ((png_uint_32)(*(buf + 1)) << 16) +
      ((png_uint_32)(*(buf + 2)) << 8) +
      (png_uint_32)(*(buf + 3));
   return (i);
}
png_int_32 __cdecl
png_get_int_32(png_bytep buf)
{
   png_int_32 i = ((png_int_32)(*buf) << 24) +
      ((png_int_32)(*(buf + 1)) << 16) +
      ((png_int_32)(*(buf + 2)) << 8) +
      (png_int_32)(*(buf + 3));
   return (i);
}
png_uint_16 __cdecl
png_get_uint_16(png_bytep buf)
{
   png_uint_16 i = (png_uint_16)(((png_uint_16)(*buf) << 8) +
      (png_uint_16)(*(buf + 1)));
   return (i);
}
png_uint_32 
png_read_chunk_header(png_structp png_ptr)
{
   png_byte buf[8];
   png_uint_32 length;
   png_read_data(png_ptr, buf, 8);
   length = png_get_uint_31(png_ptr, buf);
   memcpy(png_ptr->chunk_name, buf + 4, 4);
   ;
   png_reset_crc(png_ptr);
   png_calculate_crc(png_ptr, png_ptr->chunk_name, 4);
   png_check_chunk_name(png_ptr, png_ptr->chunk_name);
   return length;
}
void 
png_crc_read(png_structp png_ptr, png_bytep buf, png_size_t length)
{
   if (png_ptr == ((void *)0)) return;
   png_read_data(png_ptr, buf, length);
   png_calculate_crc(png_ptr, buf, length);
}
int 
png_crc_finish(png_structp png_ptr, png_uint_32 skip)
{
   png_size_t i;
   png_size_t istop = png_ptr->zbuf_size;
   for (i = (png_size_t)skip; i > istop; i -= istop)
   {
      png_crc_read(png_ptr, png_ptr->zbuf, png_ptr->zbuf_size);
   }
   if (i)
   {
      png_crc_read(png_ptr, png_ptr->zbuf, i);
   }
   if (png_crc_error(png_ptr))
   {
      if (((png_ptr->chunk_name[0] & 0x20) &&                
           !(png_ptr->flags & 0x0200)) ||
          (!(png_ptr->chunk_name[0] & 0x20) &&             
          (png_ptr->flags & 0x0400)))
      {
         png_chunk_warning(png_ptr, "CRC error");
      }
      else
      {
         png_chunk_error(png_ptr, "CRC error");
      }
      return (1);
   }
   return (0);
}
int 
png_crc_error(png_structp png_ptr)
{
   png_byte crc_bytes[4];
   png_uint_32 crc;
   int need_crc = 1;
   if (png_ptr->chunk_name[0] & 0x20)                     
   {
      if ((png_ptr->flags & (0x0100 | 0x0200)) ==
          (0x0100 | 0x0200))
         need_crc = 0;
   }
   else                                                    
   {
      if (png_ptr->flags & 0x0800)
         need_crc = 0;
   }
   png_read_data(png_ptr, crc_bytes, 4);
   if (need_crc)
   {
      crc = png_get_uint_32(crc_bytes);
      return ((int)(crc != png_ptr->crc));
   }
   else
      return (0);
}
void 
png_decompress_chunk(png_structp png_ptr, int comp_type,
                              png_size_t chunklength,
                              png_size_t prefix_size, png_size_t *newlength)
{
   static const char msg[] = "Error decoding compressed text";
   png_charp text;
   png_size_t text_size;
   if (comp_type == 0)
   {
      int ret = 0;
      png_ptr->zstream.next_in = (png_bytep)(png_ptr->chunkdata + prefix_size);
      png_ptr->zstream.avail_in = (uInt)(chunklength - prefix_size);
      png_ptr->zstream.next_out = png_ptr->zbuf;
      png_ptr->zstream.avail_out = (uInt)png_ptr->zbuf_size;
      text_size = 0;
      text = ((void *)0);
      while (png_ptr->zstream.avail_in)
      {
         ret = inflate(&png_ptr->zstream, 1);
         if (ret != 0 && ret != 1)
         {
            if (png_ptr->zstream.msg != ((void *)0))
               png_warning(png_ptr, png_ptr->zstream.msg);
            else
               png_warning(png_ptr, msg);
            inflateReset(&png_ptr->zstream);
            png_ptr->zstream.avail_in = 0;
            if (text ==  ((void *)0))
            {
               text_size = prefix_size + sizeof(msg) + 1;
               text = (png_charp)png_malloc_warn(png_ptr, text_size);
               if (text ==  ((void *)0))
                 {
                    png_free(png_ptr, png_ptr->chunkdata);
                    png_ptr->chunkdata = ((void *)0);
                    png_error(png_ptr, "Not enough memory to decompress chunk");
                 }
               memcpy(text, png_ptr->chunkdata, prefix_size);
            }
            text[text_size - 1] = 0x00;
            text_size = (png_size_t)(chunklength -
              (text - png_ptr->chunkdata) - 1);
            if (text_size > sizeof(msg))
               text_size = sizeof(msg);
            memcpy(text + prefix_size, msg, text_size);
            break;
         }
         if (!png_ptr->zstream.avail_out || ret == 1)
         {
            if (text == ((void *)0))
            {
               text_size = prefix_size +
                   png_ptr->zbuf_size - png_ptr->zstream.avail_out;
               text = (png_charp)png_malloc_warn(png_ptr, text_size + 1);
               if (text ==  ((void *)0))
               {
                  png_free(png_ptr, png_ptr->chunkdata);
                  png_ptr->chunkdata = ((void *)0);
                  png_error(png_ptr,
                    "Not enough memory to decompress chunk.");
               }
               memcpy(text + prefix_size, png_ptr->zbuf,
                    text_size - prefix_size);
               memcpy(text, png_ptr->chunkdata, prefix_size);
               *(text + text_size) = 0x00;
            }
            else
            {
               png_charp tmp;
               tmp = text;
               text = (png_charp)png_malloc_warn(png_ptr,
                  (png_uint_32)(text_size +
                  png_ptr->zbuf_size - png_ptr->zstream.avail_out + 1));
               if (text == ((void *)0))
               {
                  png_free(png_ptr, tmp);
                  png_free(png_ptr, png_ptr->chunkdata);
                  png_ptr->chunkdata = ((void *)0);
                  png_error(png_ptr,
                    "Not enough memory to decompress chunk..");
               }
               memcpy(text, tmp, text_size);
               png_free(png_ptr, tmp);
               memcpy(text + text_size, png_ptr->zbuf,
                  (png_ptr->zbuf_size - png_ptr->zstream.avail_out));
               text_size += png_ptr->zbuf_size - png_ptr->zstream.avail_out;
               *(text + text_size) = 0x00;
            }
            if (ret == 1)
               break;
            else
            {
               png_ptr->zstream.next_out = png_ptr->zbuf;
               png_ptr->zstream.avail_out = (uInt)png_ptr->zbuf_size;
            }
         }
      }
      if (ret != 1)
      {
         char umsg[52];
         if (ret == (-5))
            _snprintf(umsg, 52,
                "Buffer error in compressed datastream in %s chunk",
                png_ptr->chunk_name);
         else if (ret == (-3))
            _snprintf(umsg, 52,
                "Data error in compressed datastream in %s chunk",
                png_ptr->chunk_name);
         else
            _snprintf(umsg, 52,
                "Incomplete compressed datastream in %s chunk",
                png_ptr->chunk_name);
         png_warning(png_ptr, umsg);
         text_size = prefix_size;
         if (text ==  ((void *)0))
         {
            text = (png_charp)png_malloc_warn(png_ptr, text_size+1);
            if (text == ((void *)0))
              {
                png_free(png_ptr, png_ptr->chunkdata);
                png_ptr->chunkdata = ((void *)0);
                png_error(png_ptr, "Not enough memory for text.");
              }
            memcpy(text, png_ptr->chunkdata, prefix_size);
         }
         *(text + text_size) = 0x00;
      }
      inflateReset(&png_ptr->zstream);
      png_ptr->zstream.avail_in = 0;
      png_free(png_ptr, png_ptr->chunkdata);
      png_ptr->chunkdata = text;
      *newlength=text_size;
   }
   else 
   {
      char umsg[50];
      _snprintf(umsg, 50, "Unknown zTXt compression type %d", comp_type);
      png_warning(png_ptr, umsg);
      *(png_ptr->chunkdata + prefix_size) = 0x00;
      *newlength = prefix_size;
   }
}
