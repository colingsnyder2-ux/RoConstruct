// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /I{headers}/variants/g3d-image-2008 /I{headers}/../../../tools/libs/g3d-6.09/source/png
#line 1 ".\\G3Dcpp\\GImage.cpp"
/**
  @file GImage.cpp
  @author Morgan McGuire, morgan@graphics3d.com
  @created 2002-05-27
  @edited  2006-02-10
 */
#include "G3D/platform.h"
#include "G3D/GImage.h"
#include "G3D/debug.h"
#include "G3D/stringutils.h"
#include "G3D/TextInput.h"
#include "G3D/TextOutput.h"
#include "G3D/BinaryInput.h"
#include "G3D/BinaryOutput.h"
#include "G3D/Log.h"

#include "png.h"
#include <sys/stat.h>
#include <assert.h>
#include <sys/types.h>
#include "G3D/Color4uint8.h"
#include <G3D/GImage.h>
#include <util/Name.h>
#include <string>

//////////////////////////////////////////////////////////////////////////////////////////////

namespace G3D {

//libpng required function signature
static void png_read_data(
    png_structp png_ptr,
    png_bytep data,
    png_size_t length) {

    debugAssert( png_ptr->io_ptr != NULL );
    debugAssert( length >= 0 );
    debugAssert( data != NULL );

    ((BinaryInput*)png_ptr->io_ptr)->readBytes(length, data);
}

//libpng required function signature
static void png_write_data(png_structp png_ptr,
    png_bytep data,
    png_size_t length) {

    debugAssert( png_ptr->io_ptr != NULL );
    debugAssert( data != NULL );

    ((BinaryOutput*)png_ptr->io_ptr)->writeBytes(data, length);
}

//libpng required function signature
static void png_flush_data(
    png_structp png_ptr) {
    (void)png_ptr;
    //Do nothing.
}

//libpng required function signature
static void png_error(
    png_structp png_ptr,
    png_const_charp error_msg) {
    
    (void)png_ptr;
    debugAssert( error_msg != NULL );
    throw GImage::Error(error_msg, "PNG"); 
}

//libpng required function signature
void png_warning(
    png_structp png_ptr,
    png_const_charp warning_msg) {

    (void)png_ptr;
    debugAssert( warning_msg != NULL );
    Log::common()->println(warning_msg);
}

void GImage::encodePNG(
    BinaryOutput&           out) const {

    debugAssert( channels == 1 || channels == 3 || channels == 4 );

    if (this->height > (int)(PNG_UINT_32_MAX/png_sizeof(png_bytep)))
        throw GImage::Error("Unsupported PNG height.", out.getFilename());

    out.setEndian(G3D_LITTLE_ENDIAN);

    png_structp png_ptr = png_create_write_struct(PNG_LIBPNG_VER_STRING, NULL, png_error, png_warning);
    if (!png_ptr)
        throw GImage::Error("Unable to initialize PNG encoder.", out.getFilename());

    png_infop info_ptr = png_create_info_struct(png_ptr);
    if (!info_ptr) {
        png_destroy_write_struct(&png_ptr, &info_ptr);
        throw GImage::Error("Unable to initialize PNG encoder.", out.getFilename());
    }

    //setup libpng write handler so can use BinaryOutput
    png_set_write_fn(png_ptr, (void*)&out, png_write_data, png_flush_data);

    if (channels == 3) {
        png_set_IHDR(png_ptr, info_ptr, this->width, this->height, 8, PNG_COLOR_TYPE_RGB,
            PNG_INTERLACE_NONE, PNG_COMPRESSION_TYPE_BASE, PNG_FILTER_TYPE_BASE);
    }
    else if (channels == 4) {
        png_set_IHDR(png_ptr, info_ptr, this->width, this->height, 8, PNG_COLOR_TYPE_RGBA,
            PNG_INTERLACE_NONE, PNG_COMPRESSION_TYPE_BASE, PNG_FILTER_TYPE_BASE);
    }
    else if (channels == 1) {
        png_set_IHDR(png_ptr, info_ptr, this->width, this->height, 8, PNG_COLOR_TYPE_GRAY,
            PNG_INTERLACE_NONE, PNG_COMPRESSION_TYPE_BASE, PNG_FILTER_TYPE_BASE);
    }
    else {
        png_destroy_write_struct(&png_ptr, &info_ptr);
        throw GImage::Error("Unsupported number of channels for PNG.", out.getFilename());
    }

    png_color_8_struct sig_bit;
    sig_bit.red = 8;
    sig_bit.green = 8;
    sig_bit.blue = 8;
    if (channels == 4)
        sig_bit.alpha = 8;
    else
        sig_bit.alpha = 0;
    png_set_sBIT(png_ptr, info_ptr, &sig_bit);

    //write the png header
    png_write_info(png_ptr, info_ptr);

    png_bytepp row_pointers = new png_bytep[this->height];

    for (int i=0; i < this->height; ++i) {
        row_pointers[i] = (png_bytep)&this->_byte[(this->width * this->channels * i)];
    }

    png_write_image(png_ptr, row_pointers);

    png_write_end(png_ptr, info_ptr);

    delete[] row_pointers;

    png_destroy_write_struct(&png_ptr, &info_ptr);
}

void GImage::decodePNG(
    BinaryInput&        input) {

    png_structp png_ptr = png_create_read_struct(PNG_LIBPNG_VER_STRING, NULL, png_error, png_warning);
    if (!png_ptr)
        throw GImage::Error("Unable to initialize PNG decoder.", input.getFilename());

    png_infop info_ptr = png_create_info_struct(png_ptr);
    if (!info_ptr) {
        png_destroy_read_struct(&png_ptr, (png_infopp)NULL, (png_infopp)NULL);
        throw GImage::Error("Unable to initialize PNG decoder.", input.getFilename());
    }

    png_infop end_info = png_create_info_struct(png_ptr);
    if (!end_info) {
        png_destroy_read_struct(&png_ptr, &info_ptr, (png_infopp)NULL);
        throw GImage::Error("Unable to initialize PNG decoder.", input.getFilename());
    }

    //now that the libpng structures are setup, change the error handlers and read routines
    //to use G3D functions so that BinaryInput can be used.

    png_set_read_fn(png_ptr, (png_voidp)&input, png_read_data);
    
    //read in sequentially so that three copies of the file are not in memory at once
    png_read_info(png_ptr, info_ptr);

    uint32 png_width, png_height;
    int bit_depth, color_type, interlace_type;
    //this will validate the data it extracts from info_ptr
    png_get_IHDR(png_ptr, info_ptr, (png_uint_32*)&png_width, (png_uint_32*)&png_height, &bit_depth, &color_type,
       &interlace_type, int_p_NULL, int_p_NULL);

    if (color_type == PNG_COLOR_TYPE_GRAY_ALPHA) {
        png_destroy_read_struct(&png_ptr, &info_ptr, &end_info);
        throw GImage::Error("Unsupported PNG color type - PNG_COLOR_TYPE_GRAY_ALPHA.", input.getFilename());
    }

    this->width = png_width;
    this->height = png_height;

    //swap bytes of 16 bit files to least significant byte first
    png_set_swap(png_ptr);

    png_set_strip_16(png_ptr);

    //Expand paletted colors into true RGB triplets
    if (color_type == PNG_COLOR_TYPE_PALETTE) {
        png_set_palette_to_rgb(png_ptr);
    }

    //Expand grayscale images to the full 8 bits from 1, 2, or 4 bits/pixel
    if (color_type == PNG_COLOR_TYPE_GRAY && bit_depth < 8) {
        png_set_gray_1_2_4_to_8(png_ptr);
    }

    //Expand paletted or RGB images with transparency to full alpha channels
    //so the data will be available as RGBA quartets.
    if (png_get_valid(png_ptr, info_ptr, PNG_INFO_tRNS)) {
        png_set_tRNS_to_alpha(png_ptr);
    }

    // Fix sub-8 bit_depth to 8bit
    if (bit_depth < 8) {
        png_set_packing(png_ptr);
    }

    if (color_type == PNG_COLOR_TYPE_RGBA) {
        this->channels = 4;
        this->_byte = (uint8*)System::malloc(width * height * 4);
    } else if ((color_type == PNG_COLOR_TYPE_RGB) || 
               (color_type == PNG_COLOR_TYPE_PALETTE)) {
        this->channels = 3;
        this->_byte = (uint8*)System::malloc(width * height * 3);
    } else if (color_type == PNG_COLOR_TYPE_GRAY) {
        this->channels = 1;
        this->_byte = (uint8*)System::malloc(width * height);
    } else {
        throw GImage::Error("Unsupported PNG bit-depth or type.", input.getFilename());
    }

    //since we are reading row by row, required to handle interlacing
    uint32 number_passes = png_set_interlace_handling(png_ptr);

    png_read_update_info(png_ptr, info_ptr);

    for (uint32 pass = 0; pass < number_passes; ++pass) {
        for (uint32 y = 0; y < (uint32)height; ++y) {
            png_bytep rowPointer = &this->_byte[width * this->channels * y]; 
            png_read_rows(png_ptr, &rowPointer, png_bytepp_NULL, 1);
        }
    }

    png_read_end(png_ptr, info_ptr);

    png_destroy_read_struct(&png_ptr, &info_ptr, &end_info);
}

}

namespace G3D {

Color4uint8 lerp(Color4uint8 a, Color4uint8 b, float t) {
    float s = 1.0f - t;
    return Color4uint8(
        (uint8)((int)(a.r * t) + b.r * s),
        (uint8)((int)(a.g * t) + b.g * s),
        (uint8)((int)(a.b * t) + b.b * s),
        (uint8)((int)(a.a * t) + b.a * s));
}

}

// ---- merged from GImage_pasteSubImage.cpp ----
using namespace G3D;
namespace G3D { void setPixel(GImage&,int,int,Color4uint8); }
extern bool compareFiles(const std::string&,const std::string&);
// Native cdecl calls have nine and six stack arguments, respectively.
extern bool rotatedPaste(GImage&,const GImage&,int,int,int,int,int,int,int);
extern void rotateRegion(GImage&,int,int,int,int,int);
static inline int box4(const unsigned char* a,const unsigned char* b,int ch){ return a[0]+a[ch]+b[0]+b[ch]; }
std::string migrateAtlas(std::string filename,const RBX::Name& mime,bool,float scale) {
	GImage original;
	std::string cache=filename+"0xdecafbad";
	if(compareFiles(cache,filename)) return cache;
	GImage::Format format=GImage::UNKNOWN;
	if(mime.toString().compare("image/png") == 0) format=GImage::PNG;
	if(mime.toString().compare("image/jpeg") == 0) format=GImage::JPEG;
	if(mime.toString().compare("image/tga") == 0) format=GImage::TGA;
	if(mime.toString().compare("image/bmp") == 0) format=GImage::BMP;
	if(format==GImage::UNKNOWN) format=GImage::resolveFormat(filename);
	if(format!=GImage::UNKNOWN) original=GImage(filename,format);
	if(format==GImage::UNKNOWN || original.width!=585 || original.height!=559) {

		original=GImage(8,8,4);
		Color4uint8 blank(0,0,0,0);
		for(int x=0;x<8;++x)
			for(int y=0;y<8;++y) setPixel(original,x,y,blank);
		original.save(cache+"blank",GImage::PNG);
		return cache+"blank";
	}

	GImage atlas(408,408,4);
	original.convertToRGBA();
	GImage::pasteSubImage(atlas,original,138,4,165,74,64,128);
	rotatedPaste(atlas,atlas,0,70,138,4,64,4,90);
	rotatedPaste(atlas,atlas,0,2,138,128,64,4,90);
	GImage::pasteSubImage(atlas,atlas,404,4,138,4,4,128);
	GImage::pasteSubImage(atlas,atlas,0,140,198,4,4,128);
	GImage::pasteSubImage(atlas,original,4,140,231,74,128,128);
	GImage::pasteSubImage(atlas,atlas,4,134,4,142,128,2);
	GImage::pasteSubImage(atlas,atlas,4,0,4,266,128,2);
	GImage::pasteSubImage(atlas,atlas,202,4,4,140,2,128);
	GImage::pasteSubImage(atlas,atlas,204,4,130,140,2,128);
	GImage::pasteSubImage(atlas,original,206,4,361,74,64,128);
	rotatedPaste(atlas,atlas,132,70,206,4,64,4,90);
	rotatedPaste(atlas,atlas,132,2,206,128,64,4,90);
	GImage::pasteSubImage(atlas,atlas,132,140,206,4,4,128);
	GImage::pasteSubImage(atlas,atlas,272,4,266,4,4,128);
	GImage::pasteSubImage(atlas,original,276,4,427,74,128,128);
	GImage strip2(128,2,4);
	GImage::pasteSubImage(strip2,atlas,0,0,276,4,128,2);
	GImage::flipRGBAVertical(strip2.byte(),strip2.byte(),128,2);
	GImage::pasteSubImage(atlas,strip2,4,68,0,0,128,2);
	rotatedPaste(atlas,atlas,4,66,276,130,128,2,180);
	GImage::pasteSubImage(atlas,atlas,270,4,276,4,2,128);
	GImage::pasteSubImage(atlas,atlas,136,4,402,4,2,128);
	GImage::pasteSubImage(atlas,original,4,70,231,8,128,64);
	GImage strip4(128,4,4);
	GImage::pasteSubImage(strip4,atlas,0,0,4,70,128,4);
	GImage::flipRGBAVertical(strip4.byte(),strip4.byte(),128,4);
	GImage::pasteSubImage(atlas,strip4,276,0,0,0,128,4);
	GImage::pasteSubImage(atlas,atlas,4,136,4,128,128,4);
	rotatedPaste(atlas,atlas,138,0,4,70,4,64,90);
	rotatedPaste(atlas,atlas,206,0,128,70,4,64,-90);
	GImage::pasteSubImage(atlas,original,4,2,231,204,128,64);
	GImage::pasteSubImage(atlas,atlas,4,268,4,2,128,4);
	rotatedPaste(atlas,atlas,276,132,4,62,128,4,180);
	rotatedPaste(atlas,atlas,138,132,4,2,4,64,-90);
	rotatedPaste(atlas,atlas,206,132,128,2,4,64,90);
	GImage::pasteSubImage(atlas,original,138,140,19,355,64,128);
	rotatedPaste(atlas,atlas,66,274,138,140,64,2,90);
	rotatedPaste(atlas,atlas,66,342,138,266,64,2,-90);
	GImage::pasteSubImage(atlas,atlas,406,140,138,140,2,128);
	GImage::pasteSubImage(atlas,atlas,204,140,200,140,2,128);
	GImage::pasteSubImage(atlas,original,206,140,85,355,64,128);
	rotatedPaste(atlas,atlas,2,272,206,140,64,2,180);
	rotatedPaste(atlas,atlas,2,406,206,266,64,2,180);
	GImage::pasteSubImage(atlas,atlas,202,140,206,140,2,128);
	GImage::pasteSubImage(atlas,atlas,272,140,268,140,2,128);
	GImage::pasteSubImage(atlas,original,274,140,151,355,64,128);
	rotatedPaste(atlas,atlas,0,274,274,140,64,2,-90);
	rotatedPaste(atlas,atlas,0,342,274,266,64,2,90);
	GImage::pasteSubImage(atlas,atlas,270,140,274,140,2,128);
	GImage::pasteSubImage(atlas,atlas,340,140,336,140,2,128);
	GImage::pasteSubImage(atlas,original,342,140,217,355,64,128);
	GImage::pasteSubImage(atlas,atlas,2,338,342,140,64,2);
	GImage::pasteSubImage(atlas,atlas,2,340,342,266,64,2);
	GImage::pasteSubImage(atlas,atlas,338,140,342,140,2,128);
	GImage::pasteSubImage(atlas,atlas,136,140,404,140,2,128);
	GImage::pasteSubImage(atlas,original,2,274,217,289,64,64);
	rotatedPaste(atlas,atlas,206,136,2,274,64,4,180);
	GImage::pasteSubImage(atlas,atlas,342,136,2,334,64,4);
	rotatedPaste(atlas,atlas,274,136,2,274,4,64,90);
	rotatedPaste(atlas,atlas,138,136,62,274,4,64,-90);
	GImage::pasteSubImage(atlas,original,2,342,217,485,64,64);
	GImage::pasteSubImage(atlas,atlas,342,268,2,342,64,4);
	rotatedPaste(atlas,atlas,206,268,2,402,64,4,180);
	rotatedPaste(atlas,atlas,274,268,2,342,4,64,-90);
	rotatedPaste(atlas,atlas,138,268,62,342,4,64,-90);
	GImage::pasteSubImage(atlas,original,138,276,308,355,64,128);
	GImage::pasteSubImage(atlas,atlas,70,338,138,276,64,2);
	GImage::pasteSubImage(atlas,atlas,70,340,138,402,64,2);
	GImage::pasteSubImage(atlas,atlas,406,276,138,276,2,128);
	GImage::pasteSubImage(atlas,atlas,204,276,200,276,2,128);
	GImage::pasteSubImage(atlas,original,206,276,374,355,64,128);
	rotatedPaste(atlas,atlas,134,274,206,276,64,2,90);
	rotatedPaste(atlas,atlas,134,342,206,402,64,2,-90);
	GImage::pasteSubImage(atlas,atlas,202,276,206,276,2,128);
	GImage::pasteSubImage(atlas,atlas,272,276,268,276,2,128);
	GImage::pasteSubImage(atlas,original,274,276,440,355,64,128);
	rotatedPaste(atlas,atlas,70,272,274,276,64,2,180);
	rotatedPaste(atlas,atlas,70,406,274,402,64,2,180);
	GImage::pasteSubImage(atlas,atlas,270,276,274,276,2,128);
	GImage::pasteSubImage(atlas,atlas,340,276,336,276,2,128);
	GImage::pasteSubImage(atlas,original,342,276,506,355,64,128);
	rotatedPaste(atlas,atlas,68,274,342,276,64,2,-90);
	rotatedPaste(atlas,atlas,68,342,342,402,64,2,-90);
	GImage::pasteSubImage(atlas,atlas,338,276,342,276,2,128);
	GImage::pasteSubImage(atlas,atlas,136,276,404,276,2,128);
	GImage::pasteSubImage(atlas,original,70,274,308,289,64,64);
	rotatedPaste(atlas,atlas,274,272,70,274,64,4,180);
	GImage::pasteSubImage(atlas,atlas,138,272,70,334,64,4);
	rotatedPaste(atlas,atlas,342,272,70,274,4,64,-90);
	rotatedPaste(atlas,atlas,206,272,130,274,4,64,-90);
	GImage::pasteSubImage(atlas,original,70,342,308,485,64,64);
	GImage::pasteSubImage(atlas,atlas,138,404,70,342,64,4);
	rotatedPaste(atlas,atlas,274,404,70,402,64,4,180);
	rotatedPaste(atlas,atlas,342,404,70,342,4,64,-90);
	rotatedPaste(atlas,atlas,206,404,130,342,4,64,90);
	rotateRegion(atlas,201,0,3,5,0);
	rotateRegion(atlas,136,0,3,5,-90);
	rotateRegion(atlas,136,131,3,5,180);
	rotateRegion(atlas,201,131,3,5,90);
	rotateRegion(atlas,131,136,5,5,0);
	rotateRegion(atlas,0,136,5,5,-90);
	rotateRegion(atlas,0,267,5,5,180);
	rotateRegion(atlas,131,267,5,5,90);
	rotateRegion(atlas,269,0,3,5,0);
	rotateRegion(atlas,204,0,3,5,-90);
	rotateRegion(atlas,204,131,3,5,180);
	rotateRegion(atlas,269,131,3,5,90);
	rotateRegion(atlas,403,0,5,5,0);
	rotateRegion(atlas,272,0,5,5,-90);
	rotateRegion(atlas,272,131,5,5,180);
	rotateRegion(atlas,403,131,5,5,90);
	rotateRegion(atlas,131,68,5,3,0);
	rotateRegion(atlas,0,68,5,3,-90);
	rotateRegion(atlas,0,133,5,3,180);
	rotateRegion(atlas,131,133,5,3,90);
	rotateRegion(atlas,131,0,5,3,0);
	rotateRegion(atlas,0,0,5,3,-90);
	rotateRegion(atlas,0,65,5,3,180);
	rotateRegion(atlas,131,65,5,3,90);
	rotateRegion(atlas,201,136,3,5,0);
	rotateRegion(atlas,136,136,3,5,-90);
	rotateRegion(atlas,136,267,3,5,180);
	rotateRegion(atlas,201,267,3,5,90);
	rotateRegion(atlas,269,136,3,5,0);
	rotateRegion(atlas,204,136,3,5,-90);
	rotateRegion(atlas,204,267,3,5,180);
	rotateRegion(atlas,269,267,3,5,90);
	rotateRegion(atlas,337,136,3,5,0);
	rotateRegion(atlas,272,136,3,5,-90);
	rotateRegion(atlas,272,267,3,5,180);
	rotateRegion(atlas,337,267,3,5,90);
	rotateRegion(atlas,405,136,3,5,0);
	rotateRegion(atlas,340,136,3,5,-90);
	rotateRegion(atlas,340,267,3,5,180);
	rotateRegion(atlas,405,267,3,5,90);
	rotateRegion(atlas,65,272,3,3,0);
	rotateRegion(atlas,0,272,3,3,-90);
	rotateRegion(atlas,0,337,3,3,180);
	rotateRegion(atlas,65,337,3,3,90);
	rotateRegion(atlas,65,340,3,3,0);
	rotateRegion(atlas,0,340,3,3,-90);
	rotateRegion(atlas,0,405,3,3,180);
	rotateRegion(atlas,65,405,3,3,90);
	rotateRegion(atlas,201,272,3,5,0);
	rotateRegion(atlas,136,272,3,5,-90);
	rotateRegion(atlas,136,403,3,5,180);
	rotateRegion(atlas,201,403,3,5,90);
	rotateRegion(atlas,269,272,3,5,0);
	rotateRegion(atlas,204,272,3,5,-90);
	rotateRegion(atlas,204,403,3,5,180);
	rotateRegion(atlas,269,403,3,5,90);
	rotateRegion(atlas,337,272,3,5,0);
	rotateRegion(atlas,272,272,3,5,-90);
	rotateRegion(atlas,272,403,3,5,180);
	rotateRegion(atlas,337,403,3,5,90);
	rotateRegion(atlas,405,272,3,5,0);
	rotateRegion(atlas,340,272,3,5,-90);
	rotateRegion(atlas,340,403,3,5,180);
	rotateRegion(atlas,405,403,3,5,90);
	rotateRegion(atlas,133,272,3,3,0);
	rotateRegion(atlas,68,272,3,3,-90);
	rotateRegion(atlas,68,337,3,3,180);
	rotateRegion(atlas,133,337,3,3,90);
	rotateRegion(atlas,133,340,3,3,0);
	rotateRegion(atlas,68,340,3,3,-90);
	rotateRegion(atlas,68,405,3,3,180);
	rotateRegion(atlas,133,405,3,3,90);
	if(scale!=1.0f) {
		GImage half(atlas.width/2,atlas.height/2,atlas.channels);
		int stride=atlas.width*atlas.channels;
		for(int y=0;y<half.height;++y)
			for(int x=0;x<half.width;++x)
			for(int c=0;c<half.channels;++c) {
			unsigned char* dest=half.byte()+(x+y*half.width)*half.channels+c;
			const unsigned char* src=atlas.byte()+(x+y*atlas.width)*2*atlas.channels+c;
			int sum;
			if(x*2+1>=atlas.width || y*2+1>=atlas.height)
				sum=src[0];
			else sum=box4(src,src+stride,atlas.channels);
			*dest=(sum+2)>>2;
		}
		half.save(cache,GImage::PNG);
	} else atlas.save(cache,GImage::PNG);
	return cache;

}
