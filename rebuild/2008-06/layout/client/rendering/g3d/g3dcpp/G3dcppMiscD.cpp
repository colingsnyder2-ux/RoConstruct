// =============================================================================
// G3dcppMiscD.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/G3dcppMiscD.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// 2008-06 native GImage flip/convert rows at the 2008 binary's line numbers (inactive): upstream tools/libs/g3d-6.09/source/G3Dcpp/GImage.cpp bodies.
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

#include "../png/png.h"
#include <sys/stat.h>
#include <assert.h>
#include <sys/types.h>

//////////////////////////////////////////////////////////////////////////////////////////////

namespace G3D {

void GImage::flipRGBAVertical(
    const uint8*            in,
    uint8*                  out,
    int                     width,
    int                     height) {

    
    // Allocate a temp row so the operation
    // is still safe if in == out
    uint8* temp = (uint8*)System::malloc(width * 4);
#line 393
    alwaysAssertM(temp != NULL, "Out of memory");

    int oneRow = width * 4;

    // if height is an odd value, don't swap odd middle row
    for (int i = 0; i < height / 2; ++i) {
        int topOff = i * oneRow;
        int botOff = (height - i - 1) * oneRow;
        System::memcpy(temp,         in + topOff, oneRow);
        System::memcpy(out + topOff, in + botOff, oneRow);
        System::memcpy(out + botOff, temp,        oneRow);
    }

    System::free(temp);
}

////////////////////////////////////////////////////////////////////////////////////////

void GImage::convertToRGB() {
    switch(channels) {
    case 1:
        {            
            // Spread
            uint8* old = _byte;
            _byte = NULL;
            resize(width, height, 3);
            for (int i = width * height - 1; i >= 0; --i) {
                const uint8  s = old[i];
                Color3uint8& d = ((Color3uint8*)_byte)[i]; 
                d.r = d.g = d.b = s;
            }
            System::free(old);
        }
        break;

    case 3:
		return;

    case 4:
		// Strip alpha
        {            
            Color4uint8* old = (Color4uint8*)_byte;
            _byte = NULL;
            resize(width, height, 3);
            for (int i = width * height - 1; i >= 0; --i) {
                const Color4uint8   s = old[i];
                Color3uint8&        d = ((Color3uint8*)_byte)[i]; 
                d.r = s.r;
                d.g = s.g;
                d.b = s.b;
            }
            System::free(old);
        }
        break;

    default:
#line 3072
        alwaysAssertM(false, "Bad number of channels in input image");
    }
}

}

#include <string>
#include <exception>

// INFERRED: minimal libjpeg 6b decompress struct layout; only fields this function touches.
struct jpeg_decompress_struct_min {
    struct Err { void* pad[2]; } *err;   // +0x00
    struct Mem { void* a; void* b; unsigned char** (__cdecl *alloc_sarray)(void*, int, unsigned, unsigned); } *mem; // +0x04
    char pad0[0x58 - 8];
    unsigned output_height_dummy;         // +0x58 (image_height region)
    char pad1[0x68 - 0x5C];
    unsigned output_width;                // +0x68
    unsigned output_height;               // +0x6c
    unsigned output_components;           // +0x70 (placeholder)
    char pad2[0x1b0 - 0x74];
};

struct GImageMin { int vtbl_pad; unsigned char* _byte; int width; int height; int channels; };
struct BinaryInputMin;

extern "C" void* __cdecl fn_0051eb40(void* err);
extern "C" void  __cdecl fn_0051e280(void* cinfo, int version, int size);
extern "C" void  __cdecl fn_0050ad20(void* cinfo, unsigned char* data, int len);
extern "C" int   __cdecl fn_0051e700(void* cinfo, int require_image);
extern "C" int   __cdecl fn_0051e8f0(void* cinfo);
extern "C" void* __cdecl fn_00508530(unsigned size);
extern "C" unsigned __cdecl fn_0051e850(void* cinfo, unsigned char** rows, unsigned n);
extern "C" int   __cdecl fn_0051e630(void* cinfo);
extern "C" int   __cdecl fn_0051e380(int a1);
extern "C" std::string* __fastcall fn_0050aa30(BinaryInputMin* self, int unusedEdx, std::string* out);
extern "C" void  __fastcall fn_004728b0(void* self, int unusedEdx, const std::string* a, const std::string* b);

extern "C" void __fastcall fn_0050cb40(GImageMin* self, int unusedEdx, BinaryInputMin* input)
{
    // INFERRED: this is GImage::decodeJPEG; BinaryInput layout (length +0x34/+0x38, data +0x40) from disassembly.
    char* in = (char*)input;
    jpeg_decompress_struct_min cinfo;
    char errmgr[0x80];
    int row = 0;

    self->channels = 3;
    cinfo.err = (jpeg_decompress_struct_min::Err*)fn_0051eb40(errmgr);
    fn_0051e280(&cinfo, 62, 0x1b0);

    unsigned hi = *(unsigned*)(in + 0x34);
    int len = *(int*)(in + 0x38);
    if (hi != 0) {
        throw std::exception("Cannot getCArray for a huge file");
    }
    fn_0050ad20(&cinfo, *(unsigned char**)(in + 0x40), len);
    fn_0051e700(&cinfo, 1);
    fn_0051e8f0(&cinfo);

    self->width = cinfo.output_width;
    self->height = cinfo.output_height;
    self->_byte = (unsigned char*)fn_00508530(cinfo.output_height * cinfo.output_width * 3);

    int rowStride = cinfo.output_components * cinfo.output_height;
    unsigned char** buffer = cinfo.mem->alloc_sarray(&cinfo, 1, rowStride, 1);

    while (cinfo.output_width < cinfo.output_height) {
        switch (cinfo.output_components) {
        case 1: {
            fn_0051e850(&cinfo, buffer, 1);
            unsigned char* d = self->_byte + row * 3;
            unsigned char* e = d + self->width * 3;
            unsigned char* s = buffer[0];
            for (; d < e; d += 3, ++s) { d[0] = *s; d[1] = *s; d[2] = *s; }
            break;
        }
        case 3: {
            unsigned char* rows[1] = { self->_byte + row };
            fn_0051e850(&cinfo, rows, 1);
            break;
        }
        case 4: {
            fn_0051e850(&cinfo, buffer, 1);
            unsigned char* d = self->_byte + row * 3;
            unsigned char* e = d + self->width * 3;
            unsigned char* s = buffer[0];
            for (; d < e; d += 3, s += 4) { d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; }
            break;
        }
        default: {
            std::string msg("Unexpected number6 of channels.");
            std::string fname;
            fn_0050aa30(input, 0, &fname);
            char err[0x40];
            fn_004728b0(err, 0, &msg, &fname);
            throw err;
        }
        }
        row += rowStride;
    }

    fn_0051e630(&cinfo);
    fn_0051e380((int)&cinfo);
}
