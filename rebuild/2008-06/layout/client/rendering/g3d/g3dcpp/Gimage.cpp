// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /I{headers}/variants/g3d-image-2008 /I{headers}/../../../tools/libs/g3d-6.09/source/png
// 2008-06 native G3DGImage (inactive): upstream tools/libs/g3d-6.09/source/G3Dcpp/GImage.cpp, verbatim.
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

// 2008-06 native G3DGImage_ppm (inactive): upstream tools/libs/g3d-6.09/source/G3Dcpp/GImage_ppm.cpp, verbatim.
#line 1 ".\\G3Dcpp\\GImage_ppm.cpp"
/**
  @file GImage_ppm.cpp
  @author Morgan McGuire, morgan@graphics3d.com
  @created 2002-05-27
  @edited  2006-05-10
 */

namespace G3D {

void GImage::encodePPMASCII(
    BinaryOutput&       out) const {

    debugAssert(channels == 3);

    TextOutput::Options ppmOptions;
    ppmOptions.convertNewlines = false;
    ppmOptions.numColumns = 70;
    ppmOptions.wordWrap = TextOutput::Options::WRAP_WITHOUT_BREAKING;
    TextOutput ppm(ppmOptions);
    // Always write out a full-color ppm
    ppm.printf("P3\n%d %d\n255\n", width, height);
    
    const Color3uint8* c = this->pixel3();
    for (uint32 i = 0; i < (uint32)(width * height); ++i) {
        ppm.printf("%d %d %d%c", c[i].r, c[i].g, c[i].b, 
            ((i % ((width * 3) - 1)) == 0) ?
            '\n' : ' '); 
    }

    out.writeString(ppm.commitString());
}


void GImage::encodePPM(
    BinaryOutput&       out) const {

    // http://netpbm.sourceforge.net/doc/ppm.html
    debugAssert(channels == 3);

    std::string header = format("P6 %d %d 255 ", width, height);

    out.writeBytes(header.c_str(), header.size());

    out.writeBytes(this->pixel3(), width * height * 3);
}

void GImage::decodePPMASCII(
    BinaryInput&        input) {

    int ppmWidth;
    int ppmHeight;

    double maxColor;

    // Create a TextInput object to parse ascii format
    // Mixed binary/ascii formats will require more 

    const std::string inputStr = input.readString();

    TextInput::Options ppmOptions;
    ppmOptions.cppComments = false;
    ppmOptions.otherCommentCharacter = '#';
    ppmOptions.signedNumbers = true;
    ppmOptions.singleQuotedStrings = false;

    TextInput ppmInput(TextInput::FROM_STRING, inputStr, ppmOptions);

    //Skip first line in header P#
    std::string ppmType = ppmInput.readSymbol();

    ppmWidth = (int)ppmInput.readNumber();
    ppmHeight = (int)ppmInput.readNumber();

    // Everything but a PBM will have a max color value
    if (ppmType != "P2") {
        maxColor = ppmInput.readNumber();
    } else {
        maxColor = 255;
    }

    if ((ppmWidth < 0) ||
        (ppmHeight < 0) ||
        (maxColor <= 0)) {
        throw GImage::Error("Invalid PPM Header.", input.getFilename());
    }

    // I don't think it's proper to scale values less than 255
    if (maxColor <= 255.0) {
        maxColor = 255.0;
    }

    this->width = ppmWidth;
    this->height = ppmHeight;
    this->channels = 3;
    // always scale down to 1 byte per channel
    this->_byte = (uint8*)System::malloc(width * height * 3);

    // Read in the image data.  I am not validating if the values match the maxColor
    // requirements.  I only scale if needed to fit within the byte available.
    for (uint32 i = 0; i < (uint32)(width * height); ++i) {
        // read in color and scale to max pixel defined in header
        // A max color less than 255 might need to be left alone and not scaled.
        Color3uint8& curPixel = *(this->pixel3() + i);

        if (ppmType == "P3") {
            curPixel.r = (uint8)(ppmInput.readNumber() * (255.0 / maxColor));
            curPixel.g = (uint8)(ppmInput.readNumber() * (255.0 / maxColor));
            curPixel.b = (uint8)(ppmInput.readNumber() * (255.0 / maxColor));
        } else if (ppmType == "P2") {
            uint8 pixel = (uint8)(ppmInput.readNumber() * (255.0 / maxColor));
            curPixel.r = pixel;
            curPixel.g = pixel;
            curPixel.b = pixel;
        } else if (ppmType == "P1") {
            int pixel = (uint8)(ppmInput.readNumber() * maxColor);
            curPixel.r = pixel;
            curPixel.g = pixel;
            curPixel.b = pixel;
        }
    }
}

/** Consumes whitespace up to and including a number, but not the following character */
static int scanUInt(BinaryInput& input) {
    char c = input.readUInt8();
    while (isWhiteSpace(c)) {
        c = input.readUInt8();
    }

    std::string s;
    s += c;
    c = input.readUInt8();
    while (!isWhiteSpace(c)) {
        s += c;
        c = input.readUInt8();
    }

    // Back up one to avoid consuming the last character
    input.setPosition(input.getPosition() - 1);

    int x;
    sscanf(s.c_str(), "%d", &x);
    return x;
}

void GImage::decodePPM(
    BinaryInput&        input) {

    char head[2];
    int w, h;

    input.readBytes(head, 2);
    if (head[0] != 'P' || head[1] != '6') {
        throw GImage::Error("Invalid PPM Header.", input.getFilename());
    }

    w = scanUInt(input);
    h = scanUInt(input);

    // Skip the max color specifier
    scanUInt(input);

    if ((w < 0) ||
        (h < 0) ||
        (w > 100000) ||
        (h > 100000)) {
        throw GImage::Error("Invalid PPM size in header.", input.getFilename());
    }

    // Trailing whitespace
    input.readUInt8();

    resize(w, h, 3);

    input.readBytes(_byte, width * height * 3);
}

}

// 2008-06 native G3DGImage_tga (inactive): upstream tools/libs/g3d-6.09/source/G3Dcpp/GImage_tga.cpp, verbatim.
#line 1 ".\\G3Dcpp\\GImage_tga.cpp"
/**
  @file GImage_tga.cpp
  @author Morgan McGuire, morgan@graphics3d.com
  @created 2002-05-27
  @edited  2006-05-10
 */

namespace G3D {

void GImage::encodeTGA(
    BinaryOutput&       out) const {

    out.setEndian(G3D_LITTLE_ENDIAN);

    // ID length
    out.writeUInt8(0);

    // Color map Type
    out.writeUInt8(0);

    // Type
    out.writeUInt8(2);

    // Color map
    out.skip(5);

    // x, y offsets
    out.writeUInt16(0);
    out.writeUInt16(0);

    // Width & height
    out.writeUInt16(width);
    out.writeUInt16(height);

    // Color depth
    out.writeUInt8(8 * channels);

    // Image descriptor
    if (channels == 3) {
        // 0 alpha bits
        out.writeUInt8(0);
    }
    else {
        // 8 alpha bits
        out.writeUInt8(8);
    }

    // Image ID (zero length)

    if (channels == 3) {
        // Pixels are upside down in BGR format.
        for (int y = height - 1; y >= 0; y--) {
            for (int x = 0; x < width; x++) {
                uint8* p = &(_byte[3 * (y * width + x)]);
                out.writeUInt8(p[2]);
                out.writeUInt8(p[1]);
                out.writeUInt8(p[0]);
            }
        }
    } else {
        // Pixels are upside down in BGRA format.
        for (int y = height - 1; y >= 0; y--) {
            for (int x = 0; x < width; x++) {
                uint8* p = &(_byte[4 * (y * width + x)]);
                out.writeUInt8(p[2]);
                out.writeUInt8(p[1]);
                out.writeUInt8(p[0]);
                out.writeUInt8(p[3]);
            }
        }
    }

    // Write "TRUEVISION-XFILE " 18 bytes from the end 
    // (with null termination)
    out.writeString("TRUEVISION-XFILE ");
}


void GImage::decodeTGA(
    BinaryInput&        input) {

    // This is a simple TGA loader that can handle uncompressed
    // truecolor TGA files (TGA type 2). 
    // Verify this is a TGA file by looking for the TRUEVISION tag.
    input.setPosition(input.size() - 18);
    std::string tag = input.readString(16);
    if (tag != "TRUEVISION-XFILE") {
        throw Error("Not a TGA file", input.getFilename());
    }

    input.reset();

    int IDLength     = input.readUInt8();
    int colorMapType = input.readUInt8();
    int imageType    = input.readUInt8();

    (void)colorMapType;
	
    // 2 is the type supported by this routine.
    if (imageType != 2) {
        throw Error("TGA images must be type 2 (Uncompressed truecolor)", input.getFilename());
    }
	
    // Color map specification
    input.skip(5);

    // Image specification

    // Skip x and y offsets
    input.skip(4); 

    width = input.readInt16();
    height = input.readInt16();

    int colorDepth = input.readUInt8();

    if ((colorDepth != 24) && (colorDepth != 32)) {
        throw Error("TGA files must be 24 or 32 bit.", input.getFilename());
    }

    if (colorDepth == 32) {
        channels = 4;
    } else {
        channels = 3;
    }

    // Image descriptor contains overlay data as well
    // as data indicating where the origin is
    int imageDescriptor = input.readUInt8();
    (void)imageDescriptor;
	
    // Image ID
    input.skip(IDLength);

    _byte = (uint8*)System::malloc(width * height * channels);
    debugAssert(_byte);
	
    // Pixel data
    int x;
    int y;

    if (channels == 3) {
        for (y = height - 1; y >= 0; y--) {
          for (x = 0; x < width; x++) {
            int b = input.readUInt8();
            int g = input.readUInt8();
            int r = input.readUInt8();
		    
            int i = (x + y * width) * 3;
            _byte[i + 0] = r;
            _byte[i + 1] = g;
            _byte[i + 2] = b;
          }
        }
    } else {
        for (y = height - 1; y >= 0; y--) {
          for (x = 0; x < width; x++) {
            int b = input.readUInt8();
            int g = input.readUInt8();
            int r = input.readUInt8();
            int a = input.readUInt8();
		    
            int i = (x + y * width) * 4;
            _byte[i + 0] = r;
            _byte[i + 1] = g;
            _byte[i + 2] = b;
            _byte[i + 3] = a;
          }
        }
    }
}

}

// 2008-06 native 0050d3c0 (inactive), g3dcpp/gimage.cpp unit: per-channel lerp of two packed Color4uint8 values,
// result returned through a hidden pointer (Color4uint8 has constructors), a/b by value, t on the stack. The first term is
// truncated through _ftol (006a17f0), the sum through an inline fistp with the truncating control word.
// INFERRED: name, free-function form and the (a * t) + (b * (1 - t)) arithmetic come from the disassembly only; no
// upstream g3d-6.09 counterpart (Roblox edit).
#include "G3D/Color4uint8.h"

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
