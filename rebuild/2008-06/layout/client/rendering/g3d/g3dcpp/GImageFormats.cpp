// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /I{headers}/variants/bmp /I{headers}/variants/g3d-image-2008
// encodeBMP 0050aef0 EXACT (683 B) with scratch BinaryOutput.h (setLength throws std::exception); same behaviour as upstream.
#line 1 ".\\G3Dcpp\\GImage_bmp.cpp"
/**
  @file GImage_bmp.cpp
  @author Morgan McGuire, morgan@graphics3d.com
  @created 2002-05-27
  @edited  2006-05-10
 */
#include "G3D/platform.h"
#include "G3D/GImage.h"
#include "G3D/BinaryInput.h"
#include "G3D/BinaryOutput.h"
#include "G3D/Log.h"

namespace G3D {

#ifndef G3D_WIN32
/**
 This is used by the Windows bitmap I/O.
 */
static const int BI_RGB = 0;
#endif

void GImage::encodeBMP(
    BinaryOutput&       out) const {

    debugAssert(channels == 1 || channels == 3);
    out.setEndian(G3D_LITTLE_ENDIAN);

    uint8 red;
    uint8 green;
    uint8 blue;
    int pixelBufferSize = width * height * 3;
    int fileHeaderSize = 14;
    int infoHeaderSize = 40;
    int BMScanWidth;
    int BMPadding;

    // First write the BITMAPFILEHEADER
    //
    //  WORD    bfType;
    //  DWORD   bfSize;
    //  WORD    bfReserved1;
    //  WORD    bfReserved2;
    //  DWORD   bfOffBits;

    // Type
    out.writeUInt8('B');
    out.writeUInt8('M');

    // File size
    out.writeUInt32(fileHeaderSize + infoHeaderSize + pixelBufferSize);

    // Two reserved fields set to zero
    out.writeUInt16(0);
    out.writeUInt16(0);

	// The offset, in bytes, from the BITMAPFILEHEADER structure
    // to the bitmap bits.
    out.writeUInt32(infoHeaderSize + fileHeaderSize);

    // Now the BITMAPINFOHEADER
    //
    //  DWORD  biSize;
    //  LONG   biWidth;
    //  LONG   biHeight;
    //  WORD   biPlanes;
    //  WORD   biBitCount
    //  DWORD  biCompression;
    //  DWORD  biSizeImage;
    //  LONG   biXPelsPerMeter;
    //  LONG   biYPelsPerMeter;
    //  DWORD  biClrUsed;
    //  DWORD  biClrImportant;

    // Size of the info header
    out.writeUInt32(infoHeaderSize);

    // Width and height of the image
	out.writeUInt32(width);
    out.writeUInt32(height);

    // Planes ("must be set to 1")
    out.writeUInt16(1);

    // BitCount and CompressionType
    out.writeUInt16(24);
    out.writeUInt32(BI_RGB);

    // Image size ("may be zero for BI_RGB bitmaps")
    out.writeUInt32(0);

    // biXPelsPerMeter
    out.writeUInt32(0);
    // biYPelsPerMeter
    out.writeUInt32(0);

    // biClrUsed
    out.writeUInt32(0);

    // biClrImportant
    out.writeUInt32(0);

    BMScanWidth = width * 3;

    if (BMScanWidth & 3) {
        BMPadding = 4 - (BMScanWidth & 3);
    } else {
        BMPadding = 0;
    }

    int hStart = height - 1;
    int hEnd   = -1;
    int hDir   = -1;
    int dest;

    // Write the pixel data
    for (int h = hStart; h != hEnd; h += hDir) {
        dest = channels * h * width;
        for (int w = 0; w < width; ++w) {

            if (channels == 3) {
                red   = _byte[dest];
                green = _byte[dest + 1];
                blue  = _byte[dest + 2];
            } else {
                red   = _byte[dest];
                green = _byte[dest];
                blue  = _byte[dest];
            }

            out.writeUInt8(blue);
            out.writeUInt8(green);
            out.writeUInt8(red);

            dest += channels;
        }

        if (BMPadding) {
            out.skip(2);
        }
    }
}

void GImage::decodeBMP(
    BinaryInput&            input) {

    // The BMP decoding uses these flags.
    static const uint16 PICTURE_NONE               = 0x0000;
    static const uint16 PICTURE_BITMAP             = 0x1000;

    // Compression Flags
    static const uint16 PICTURE_UNCOMPRESSED       = 0x0100;
    static const uint16 PICTURE_MONOCHROME         = 0x0001;
    static const uint16 PICTURE_4BIT               = 0x0002;
    static const uint16 PICTURE_8BIT               = 0x0004;
    static const uint16 PICTURE_16BIT              = 0x0008;
    static const uint16 PICTURE_24BIT              = 0x0010;
    static const uint16 PICTURE_32BIT              = 0x0020;

    (void)PICTURE_16BIT;
    (void)PICTURE_32BIT;

    // This is a simple BMP loader that can handle uncompressed BMP files.
    // Verify this is a BMP file by looking for the BM tag.
    input.reset();
    std::string tag = input.readString(2);
    if (tag != "BM") {
        throw Error("Not a BMP file", input.getFilename());
    }

    channels = 3;
	// Skip to the BITMAPINFOHEADER's width and height
	input.skip(16);

    width  = input.readUInt32();
    height = input.readUInt32();

	// Skip to the bit count and compression type
	input.skip(2);

    uint16 bitCount        = input.readUInt16();
    uint32 compressionType = input.readUInt32();

    uint8 red;
    uint8 green;
    uint8 blue;
    uint8 blank;

	// Only uncompressed bitmaps are supported by this code
    if ((int32)compressionType != BI_RGB) {
        throw Error("BMP images must be uncompressed", input.getFilename());
    }

    uint8* palette = NULL;

	// Create the palette if needed
    if (bitCount <= 8) {

        // Skip to the palette color count in the header
        input.skip(12);

        int numColors = input.readUInt32();

        palette = (uint8*)System::malloc(numColors * 3);
        debugAssert(palette);

        // Skip past the end of the header to the palette info
        input.skip(4);

        int c;
        for(c = 0; c < numColors * 3; c += 3) {
            // Palette information in bitmaps is stored in BGR_ format.
            // That means it's blue-green-red-blank, for each entry.
            blue  = input.readUInt8();
            green = input.readUInt8();
            red   = input.readUInt8();
            blank = input.readUInt8();

            palette[c]     = red;
            palette[c + 1] = green;
            palette[c + 2] = blue;
        }
	}

    int hStart = 0;
    int hEnd   = 0;
    int hDir   = 0;

    if (height < 0) {
        height = -height;
        hStart = 0;
        hEnd   = height;
        hDir   = 1;
    } else {
        //height = height;
        hStart = height - 1;
        hEnd   = -1;
        hDir   = -1;
    }

    _byte = (uint8*)System::malloc(width * height * 3);
    debugAssert(_byte);

    int BMScanWidth;
    int BMPadding;
    uint8 BMGroup;
    uint8 BMPixel8;
    int currPixel;
    int dest;
    int flags = PICTURE_NONE;

    if (bitCount == 1) {
        // Note that this file is not necessarily grayscale, since it's possible
        // the palette is blue-and-white, or whatever. But of course most image
        // programs only write 1-bit images if they're black-and-white.
        flags = PICTURE_BITMAP | PICTURE_UNCOMPRESSED | PICTURE_MONOCHROME;

        // For bitmaps, each scanline is dword-aligned.
        BMScanWidth = (width + 7) >> 3;
        if (BMScanWidth & 3) {
            BMScanWidth += 4 - (BMScanWidth & 3);
        }

        // Powers of 2
        int pow2[8] = {0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80};

        for (int h = hStart; h != hEnd; h += hDir) {

            currPixel = 0;
            dest = 3 * h * width;

            for (int w = 0; w < BMScanWidth; ++w) {

                BMGroup = input.readUInt8();

                // Now we read the pixels. Usually there are eight pixels per byte,
                // since each pixel is represented by one bit, but if the width
                // is not a multiple of eight, the last byte will have some bits
                // set, with the others just being extra. Plus there's the
                // dword-alignment padding. So we keep checking to see if we've
                // already read "width" number of pixels.
                for (int i = 7; i >= 0; --i) {
                    if (currPixel < width) {
                        int src  = 3 * ((BMGroup & pow2[i]) >> i);

                        _byte[dest]     = palette[src];
                        _byte[dest + 1] = palette[src + 1];
                        _byte[dest + 2] = palette[src + 2];

                        ++currPixel;
                        dest += 3;
                    }
                }
            }
        }

	} else if (bitCount == 4) {

        flags = PICTURE_BITMAP | PICTURE_UNCOMPRESSED | PICTURE_4BIT;

        // For bitmaps, each scanline is dword-aligned.
        int BMScanWidth = (width+1) >> 1;
        if (BMScanWidth & 3) {
            BMScanWidth += 4 - (BMScanWidth & 3);
        }

        for (int h = hStart; h != hEnd; h += hDir) {

            currPixel = 0;
            dest = 3 * h * width;

            for (int w = 0; w < BMScanWidth; w++) {

                BMGroup = input.readUInt8();
                int src[2];
                src[0] = 3 * ((BMGroup & 0xF0) >> 4);
                src[1] = 3 * (BMGroup & 0x0F);

                // Now we read the pixels. Usually there are two pixels per byte,
                // since each pixel is represented by four bits, but if the width
                // is not a multiple of two, the last byte will have only four bits
                // set, with the others just being extra. Plus there's the
                // dword-alignment padding. So we keep checking to see if we've
                // already read "Width" number of pixels.

                for (int i = 0; i < 2; ++i) {
                    if (currPixel < width) {
                        int tsrc  = src[i];

                        _byte[dest]     = palette[tsrc];
                        _byte[dest + 1] = palette[tsrc + 1];
                        _byte[dest + 2] = palette[tsrc + 2];

                        ++currPixel;
                        dest += 3;
                    }
                }
            }
        }

	} else if (bitCount == 8) {

        flags = PICTURE_BITMAP | PICTURE_UNCOMPRESSED | PICTURE_8BIT;

        // For bitmaps, each scanline is dword-aligned.
        BMScanWidth = width;
        if (BMScanWidth & 3) {
            BMScanWidth += 4 - (BMScanWidth & 3);
        }

        for (int h = hStart; h != hEnd; h += hDir) {

            currPixel = 0;

            for (int w = 0; w < BMScanWidth; ++w) {

                BMPixel8 = input.readUInt8();

                if (currPixel < width) {
                    dest = 3 * ((h * width) + currPixel);
                    int src  = 3 * BMPixel8;

                    _byte[dest]     = palette[src];
                    _byte[dest + 1] = palette[src + 1];
                    _byte[dest + 2] = palette[src + 2];

                    ++currPixel;
                }
            }
        }

    } else if (bitCount == 16) {

        System::free(_byte);
        _byte = NULL;
        System::free(palette);
        palette = NULL;
    	throw Error("16-bit bitmaps not supported", input.getFilename());

	} else if (bitCount == 24) {
        input.skip(20);

        flags = PICTURE_BITMAP | PICTURE_UNCOMPRESSED | PICTURE_24BIT;

        // For bitmaps, each scanline is dword-aligned.
        BMScanWidth = width * 3;

        if (BMScanWidth & 3) {
            BMPadding = 4 - (BMScanWidth & 3);
        } else {
            BMPadding = 0;
        }

        for (int h = hStart; h != hEnd; h += hDir) {
            dest = 3 * h * width;
            for (int w = 0; w < width; ++w) {

                blue  = input.readUInt8();
                green = input.readUInt8();
                red   = input.readUInt8();

                _byte[dest]     = red;
                _byte[dest + 1] = green;
                _byte[dest + 2] = blue;

                dest += 3;
            }

            if (BMPadding) {
                input.skip(2);
            }
        }

	} else if (bitCount == 32) {

        System::free(_byte);
        _byte = NULL;
        System::free(palette);
        palette = NULL;
    	throw Error("32 bit bitmaps not supported", input.getFilename());

    } else {
        // We support all possible bit depths, so if the
        //     code gets here, it's not even a real bitmap.
        System::free(_byte);
        _byte = NULL;
        throw Error("Not a bitmap!", input.getFilename());
	}

    System::free(palette);
    palette = NULL;
}

void GImage::decodeICO(
    BinaryInput&            input) {

	// Header
	uint16 r = input.readUInt16();
	debugAssert(r == 0);
	r = input.readUInt16();
	debugAssert(r == 1);

	// Read the number of icons, although we'll only load the
	// first one.
	int count = input.readUInt16();

	channels = 4;

	debugAssert(count > 0);

    const uint8* headerBuffer = input.getCArray() + input.getPosition();
    int maxWidth = 0, maxHeight = 0;
    int maxHeaderNum = 0;
    for (int currentHeader = 0; currentHeader < count; ++currentHeader) {

        const uint8* curHeaderBuffer = headerBuffer + (currentHeader * 16);
        int tmpWidth = curHeaderBuffer[0];
        int tmpHeight = curHeaderBuffer[1];
        // Just in case there is a non-square icon, checking area
        if ((tmpWidth * tmpHeight) > (maxWidth * maxHeight)) {
            maxWidth = tmpWidth;
            maxHeight = tmpHeight;
            maxHeaderNum = currentHeader;
        }
    }

    input.skip(maxHeaderNum * 16);

	width = input.readUInt8();
	height = input.readUInt8();
	int numColors = input.readUInt8();

    _byte = (uint8*)System::malloc(width * height * channels);
    debugAssert(_byte);

	// Bit mask for packed bits
	int mask = 0;

	int bitsPerPixel = 8;

	switch (numColors) {
	case 2:
		mask      = 0x01;
		bitsPerPixel = 1;
		break;

	case 16:
		mask      = 0x0F;
		bitsPerPixel = 4;
		break;

	case 0:
		numColors = 256;
		mask      = 0xFF;
		bitsPerPixel = 8;
		break;
    default:
    	throw Error("Unsupported ICO color count.", input.getFilename());
	}

	input.skip(5);
	// Skip 'size' unused
        input.skip(4);

	int offset = input.readUInt32();

	// Skip over any other icon descriptions
    input.setPosition(offset);

	// Skip over bitmap header; it is redundant
	input.skip(40);

	Array<Color4uint8> palette;
    palette.resize(numColors, true);
	for (int c = 0; c < numColors; ++c) {
		palette[c].b = input.readUInt8();
		palette[c].g = input.readUInt8();
		palette[c].r = input.readUInt8();
		palette[c].a = input.readUInt8();
	}

	// The actual image and mask follow

	// The XOR Bitmap is stored as 1-bit, 4-bit or 8-bit uncompressed Bitmap
	// using the same encoding as BMP files. The AND Bitmap is stored in as
	// 1-bit uncompressed Bitmap.
	//
	// Pixels are stored bottom-up, left-to-right. Pixel lines are padded
	// with zeros to end on a 32bit (4byte) boundary. Every line will have the
	// same number of bytes. Color indices are zero based, meaning a pixel color
	// of 0 represents the first color table entry, a pixel color of 255 (if there
	// are that many) represents the 256th entry.
/*
	int bitsPerRow  = width * bitsPerPixel;
	int bytesPerRow = iCeil((double)bitsPerRow / 8);
	// Rows are padded to 32-bit boundaries
	bytesPerRow += bytesPerRow % 4;

	// Read the XOR values into the color channel
	for (int y = height - 1; y >= 0; --y) {
		int x = 0;
		// Read the row
		for (int i = 0; i < bytesPerRow; ++i) {
			uint8 byte = input.readUInt8();
			for (int j = 0; (j < 8) && (x < width); ++x, j += bitsPerPixel) {
				int bit = ((byte << j) >> (8 - bitsPerPixel)) & mask;
				pixel4(x, y) = colorTable[bit];
			}
		}
	}
*/
    int hStart = 0;
    int hEnd   = 0;
    int hDir   = 0;

    if (height < 0) {
        height = -height;
        hStart = 0;
        hEnd   = height;
        hDir   = 1;
    } else {
        //height = height;
        hStart = height - 1;
        hEnd   = -1;
        hDir   = -1;
    }

    int BMScanWidth;
    uint8 BMGroup;
    uint8 BMPixel8;
    int currPixel;
    int dest;

    if (bitsPerPixel == 1) {
        // Note that this file is not necessarily grayscale, since it's possible
        // the palette is blue-and-white, or whatever. But of course most image
        // programs only write 1-bit images if they're black-and-white.

        // For bitmaps, each scanline is dword-aligned.
        BMScanWidth = (width + 7) >> 3;
        if (BMScanWidth & 3) {
            BMScanWidth += 4 - (BMScanWidth & 3);
        }

        // Powers of 2
        int pow2[8] = {0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80};

        for (int h = hStart; h != hEnd; h += hDir) {

            currPixel = 0;
            dest = 3 * h * width;

            for (int w = 0; w < BMScanWidth; ++w) {

                BMGroup = input.readUInt8();

                // Now we read the pixels. Usually there are eight pixels per byte,
                // since each pixel is represented by one bit, but if the width
                // is not a multiple of eight, the last byte will have some bits
                // set, with the others just being extra. Plus there's the
                // dword-alignment padding. So we keep checking to see if we've
                // already read "width" number of pixels.
                for (int i = 7; i >= 0; --i) {
                    if (currPixel < width) {
                        int src  = ((BMGroup & pow2[i]) >> i);

                        _byte[dest]     = palette[src].r;
                        _byte[dest + 1] = palette[src].g;
                        _byte[dest + 2] = palette[src].b;

                        ++currPixel;
                        dest += 4;
                    }
                }
            }
        }

	} else if (bitsPerPixel == 4) {

        // For bitmaps, each scanline is dword-aligned.
        int BMScanWidth = (width+1) >> 1;
        if (BMScanWidth & 3) {
            BMScanWidth += 4 - (BMScanWidth & 3);
        }

        for (int h = hStart; h != hEnd; h += hDir) {

            currPixel = 0;
            dest = 4 * h * width;

            for (int w = 0; w < BMScanWidth; w++) {

                BMGroup = input.readUInt8();
                int src[2];
                src[0] = ((BMGroup & 0xF0) >> 4);
                src[1] = (BMGroup & 0x0F);

                // Now we read the pixels. Usually there are two pixels per byte,
                // since each pixel is represented by four bits, but if the width
                // is not a multiple of two, the last byte will have only four bits
                // set, with the others just being extra. Plus there's the
                // dword-alignment padding. So we keep checking to see if we've
                // already read "Width" number of pixels.

                for (int i = 0; i < 2; ++i) {
                    if (currPixel < width) {
                        int tsrc  = src[i];

                        _byte[dest]     = palette[tsrc].r;
                        _byte[dest + 1] = palette[tsrc].g;
                        _byte[dest + 2] = palette[tsrc].b;

                        ++currPixel;
                        dest += 4;
                    }
                }
            }
        }

	} else if (bitsPerPixel == 8) {

        // For bitmaps, each scanline is dword-aligned.
        BMScanWidth = width;
        if (BMScanWidth & 3) {
            BMScanWidth += 4 - (BMScanWidth & 3);
        }

        for (int h = hStart; h != hEnd; h += hDir) {

            currPixel = 0;

            for (int w = 0; w < BMScanWidth; ++w) {

                BMPixel8 = input.readUInt8();

                if (currPixel < width) {
                    dest = 4 * ((h * width) + currPixel);
                    int src  = BMPixel8;

                    _byte[dest]     = palette[src].r;
                    _byte[dest + 1] = palette[src].g;
                    _byte[dest + 2] = palette[src].b;

                    ++currPixel;
                }
            }
        }
    }

	// Read the mask into the alpha channel
	int bitsPerRow  = width;
	int bytesPerRow = iCeil((double)bitsPerRow / 8);

    // For bitmaps, each scanline is dword-aligned.
    //BMScanWidth = (width + 1) >> 1;
    if (bytesPerRow & 3) {
        bytesPerRow += 4 - (bytesPerRow & 3);
    }

    for (int y = height - 1; y >= 0; --y) {
		int x = 0;
		// Read the row
		for (int i = 0; i < bytesPerRow; ++i) {
			uint8 byte = input.readUInt8();
			for (int j = 0; (j < 8) && (x < width); ++x, ++j) {
				int bit = (byte >> (7 - j)) & 0x01;
				pixel4(x, y).a = (1 - bit) * 0xFF;
			}
		}
	}

}

}

#line 1 ".\\G3Dcpp\\GImage_jpeg.cpp"
/**
  @file GImage_jpeg.cpp
  @author Morgan McGuire, morgan@graphics3d.com
  @created 2002-05-27
  @edited  2006-05-10
 */
#include "G3D/platform.h"
#include "G3D/GImage.h"
#include "G3D/BinaryInput.h"
#include "G3D/BinaryOutput.h"
 /**
 Pick up libjpeg headers locally on Windows, but from the system on all other platforms.
*/
extern "C" {
#ifdef G3D_WIN32
	#include "../IJG/jconfig.h"
	#include "../IJG/cdjpeg.h"
#else
	#include <jconfig.h>
	#include <jpeglib.h>

#endif
}

namespace G3D
{

static void jpegErrorExit(j_common_ptr cinfo) {
	(*cinfo->err->output_message)(cinfo);
	jpeg_destroy(cinfo);
	char message[JMSG_LENGTH_MAX];
	(*cinfo->err->format_message)(cinfo, message);
	throw std::runtime_error(message);
}

const int jpegQuality = 96;

/**
 The IJG library needs special setup for compress/decompressing
 from memory.  These classes provide them.

 The format of this class is defined by the IJG library; do not
 change it.
 */
class memory_destination_mgr {
public:
	struct jpeg_destination_mgr pub;
	JOCTET*                     buffer;
	int                         size;
	int                         count;
};

typedef memory_destination_mgr* mem_dest_ptr;

/**
 Signature dictated by IJG.
 */
static void init_destination (
	j_compress_ptr              cinfo) {

	mem_dest_ptr dest = (mem_dest_ptr) cinfo->dest;

	dest->pub.next_output_byte = dest->buffer;
	dest->pub.free_in_buffer = dest->size;
	dest->count=0;
}

/**
 Signature dictated by IJG.
 */
static boolean empty_output_buffer (
	j_compress_ptr              cinfo) {

	mem_dest_ptr dest = (mem_dest_ptr) cinfo->dest;

	dest->pub.next_output_byte = dest->buffer;
	dest->pub.free_in_buffer = dest->size;

	return TRUE;
}

/**
 Signature dictated by IJG.
 */
static void term_destination (
	j_compress_ptr              cinfo) {

	mem_dest_ptr dest = (mem_dest_ptr) cinfo->dest;
	dest->count = dest->size - dest->pub.free_in_buffer;
}

/**
 Signature dictated by IJG.
 */
static void jpeg_memory_dest (
	j_compress_ptr              cinfo,
	JOCTET*                     buffer,
	int                         size) {

	mem_dest_ptr dest;

	if (cinfo->dest == NULL) {
		// First time for this JPEG object; call the
		// IJG allocator to get space.
		cinfo->dest = (struct jpeg_destination_mgr*)
			(*cinfo->mem->alloc_small) ((j_common_ptr) cinfo,
										JPOOL_PERMANENT,
                       				    sizeof(memory_destination_mgr));
	}

	dest                            = (mem_dest_ptr) cinfo->dest;
	dest->size                      = size;
	dest->buffer                    = buffer;
	dest->pub.init_destination      = init_destination;
	dest->pub.empty_output_buffer   = empty_output_buffer;
	dest->pub.term_destination      = term_destination;
}

////////////////////////////////////////////////////////////////////////////////////////

#define INPUT_BUF_SIZE  4096

/**
 Structure dictated by IJG.
 */
class memory_source_mgr {
public:
	struct jpeg_source_mgr  pub;
	int                     source_size;
	unsigned char*          source_data;
	boolean                 start_of_data;
	JOCTET*                 buffer;
};

typedef memory_source_mgr* mem_src_ptr;

/**
 Signature dictated by IJG.
 */
static void init_source(
	j_decompress_ptr        cinfo) {

	mem_src_ptr src = (mem_src_ptr) cinfo->src;

	src->start_of_data = TRUE;
}

/**
 Signature dictated by IJG.
 */
static boolean fill_input_buffer(
	j_decompress_ptr        cinfo) {

	mem_src_ptr src = (mem_src_ptr) cinfo->src;

	size_t bytes_read = 0;

	if (src->source_size > INPUT_BUF_SIZE)
		bytes_read = INPUT_BUF_SIZE;
	else
		bytes_read = src->source_size;

	memcpy (src->buffer, src->source_data, bytes_read);

	src->source_data += bytes_read;
	src->source_size -= bytes_read;

	src->pub.next_input_byte = src->buffer;
	src->pub.bytes_in_buffer = bytes_read;
	src->start_of_data = FALSE;

	return TRUE;
}

/**
 Signature dictated by IJG.
 */
static void skip_input_data(
	j_decompress_ptr        cinfo,
	long                    num_bytes) {

	mem_src_ptr src = (mem_src_ptr)cinfo->src;

	if (num_bytes > 0) {
		while (num_bytes > (long) src->pub.bytes_in_buffer) {
			num_bytes -= (long) src->pub.bytes_in_buffer;
			boolean s = fill_input_buffer(cinfo);
			debugAssert(s); (void)s;
		}

		src->pub.next_input_byte += (size_t) num_bytes;
		src->pub.bytes_in_buffer -= (size_t) num_bytes;
	}
}

/**
 Signature dictated by IJG.
 */
static void term_source (
	j_decompress_ptr        cinfo) {
	(void)cinfo;
	// Intentionally empty
}

/**
 Signature dictated by IJG.
 */
static void jpeg_memory_src (
	j_decompress_ptr        cinfo,
	JOCTET*                 buffer,
	int                     size) {

	mem_src_ptr src;

	if (cinfo->src == NULL) {
		// First time for this JPEG object
		cinfo->src = (struct jpeg_source_mgr*)
			(*cinfo->mem->alloc_small)(
				(j_common_ptr) cinfo,
				JPOOL_PERMANENT,
				sizeof(memory_source_mgr));

		src = (mem_src_ptr)cinfo->src;

		src->buffer = (JOCTET*)
			(*cinfo->mem->alloc_small)(
				(j_common_ptr) cinfo,
				JPOOL_PERMANENT,
				INPUT_BUF_SIZE * sizeof(JOCTET));
	}

	src = (mem_src_ptr)cinfo->src;
	src->pub.init_source        = init_source;
	src->pub.fill_input_buffer  = fill_input_buffer;
	src->pub.skip_input_data    = skip_input_data;

	// use default method
	src->pub.resync_to_restart  = jpeg_resync_to_restart;
	src->pub.term_source        = term_source;
	src->source_data            = buffer;
	src->source_size            = size;

	// forces fill_input_buffer on first read
	src->pub.bytes_in_buffer    = 0;

	// until buffer loaded
	src->pub.next_input_byte = NULL;
}

void GImage::encodeJPEG(
	BinaryOutput&           out) const {

	if (channels != 3) {
		// Convert to three channel
		GImage tmp = *this;
		tmp.convertToRGB();
		tmp.encodeJPEG(out);
		return;
	}

	debugAssert(channels == 3);
	out.setEndian(G3D_LITTLE_ENDIAN);

	// Allocate and initialize a compression object
	jpeg_compress_struct    cinfo;
	jpeg_error_mgr          jerr;

	cinfo.err = jpeg_std_error(&jerr);
	jerr.error_exit = jpegErrorExit;
	jpeg_create_compress(&cinfo);

	// Specify the destination for the compressed data.
	// (Overestimate the size)
	int buffer_size = width * height * 3 + 200;
	JOCTET* compressed_data = (JOCTET*)System::malloc(buffer_size);
	jpeg_memory_dest(&cinfo, compressed_data, buffer_size);

	cinfo.image_width       = width;
	cinfo.image_height      = height;

	// # of color components per pixel
	cinfo.input_components  = 3;

	// colorspace of input image
	cinfo.in_color_space    = JCS_RGB;
	cinfo.input_gamma       = 1.0;

	// Set parameters for compression, including image size & colorspace
	jpeg_set_defaults(&cinfo);
	jpeg_set_quality(&cinfo, jpegQuality, false);
	cinfo.smoothing_factor = 0;
	cinfo.optimize_coding = TRUE;
//    cinfo.dct_method = JDCT_FLOAT;
	cinfo.dct_method = JDCT_ISLOW;
	cinfo.jpeg_color_space = JCS_YCbCr;

	// Initialize the compressor
	jpeg_start_compress(&cinfo, TRUE);

	// Iterate over all scanlines from top to bottom
	// pointer to a single row
	JSAMPROW row_pointer[1];

	// JSAMPLEs per row in image_buffer
	int row_stride = cinfo.image_width * 3;
	while (cinfo.next_scanline < cinfo.image_height) {
	    row_pointer[0] = &(_byte[cinfo.next_scanline * row_stride]);
	    jpeg_write_scanlines(&cinfo, row_pointer, 1);
	}

	// Shut down the compressor
	jpeg_finish_compress(&cinfo);

	// Figure out how big the result was.
	int outLength = ((mem_dest_ptr)cinfo.dest)->count;

	//	Release the JPEG compression object
	jpeg_destroy_compress(&cinfo);

	// Copy into an appropriately sized output buffer.
	out.writeBytes(compressed_data, outLength);

	// Free the conservative buffer.
	System::free(compressed_data);
	compressed_data = NULL;
}

void GImage::decodeJPEG(
	BinaryInput&                input) {

	struct jpeg_decompress_struct   cinfo;
	struct jpeg_error_mgr           jerr;
	int                             loc = 0;

	channels = 3;
	// We have to set up the error handler, in case initialization fails.
	cinfo.err = jpeg_std_error(&jerr);
	jerr.error_exit = jpegErrorExit;

	// Initialize the JPEG decompression object.
	jpeg_create_decompress(&cinfo);

	// Specify data source (eg, a file, for us, memory)
	jpeg_memory_src(&cinfo, const_cast<uint8*>(input.getCArray()), input.size());

	// Read the parameters with jpeg_read_header()
	jpeg_read_header(&cinfo, TRUE);

	// Set parameters for decompression
	// (We do nothing here since the defaults are fine)

	// Start decompressor
	jpeg_start_decompress(&cinfo);

	// Get and set the values of interest to this object
	this->width     = cinfo.output_width;
	this->height    = cinfo.output_height;

	// Prepare the pointer object for the pixel data
	_byte = (uint8*)System::malloc(width * height * 3);

 	// JSAMPLEs per row in output buffer
	int bpp         = cinfo.output_components;
	int row_stride  = cinfo.output_width * bpp;

	// Make a one-row-high sample array that will go away when done with image
	JSAMPARRAY temp = (*cinfo.mem->alloc_sarray)
		((j_common_ptr) &cinfo, JPOOL_IMAGE, row_stride, 1);

	// Read data on a scanline by scanline basis
	while (cinfo.output_scanline < cinfo.output_height) {

		// We may need to adjust the output based on the
		// number of channels it has.
		switch (bpp) {
	    case 1:
			// Grayscale; decompress to temp.
    		jpeg_read_scanlines(&cinfo, temp, 1);

			// Expand to three channels
			{
				uint8* scan     = &(_byte[loc * 3]);
				uint8* endScan  = scan + (width * 3);
				uint8* t        = *temp;

				while (scan < endScan) {
					uint8 value = t[0];

					// Spread the value 3x.
					scan[0] = value;
					scan[1] = value;
					scan[2] = value;

					scan    += 3;
					t       += 1;
				}
			}
		    break;

	    case 3:
			// Read directly into the array
			{
				// Need one extra level of indirection.
				uint8*     scan = _byte + loc;
				JSAMPARRAY ptr  = &scan;
    		    jpeg_read_scanlines(&cinfo, ptr, 1);
			}
		    break;

	    case 4:
			// RGBA; decompress to temp.
    		jpeg_read_scanlines(&cinfo, temp, 1);

			// Drop the 3rd channel
			{
				uint8* scan     = &(_byte[loc * 3]);
				uint8* endScan  = scan + width * 3;
				uint8* t        = *temp;

				while (scan < endScan) {
					scan[0] = t[0];
					scan[1] = t[1];
					scan[2] = t[2];

					scan    += 3;
					t       += 4;
				}
			}
		    break;

	    default:
		    throw Error("Unexpected number6 of channels.", input.getFilename());
	    }

		loc += row_stride;
	}

	// Finish decompression
	jpeg_finish_decompress(&cinfo);

	// Release JPEG decompression object
	jpeg_destroy_decompress(&cinfo);
}

}
