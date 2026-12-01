// =============================================================================
// AutoRecover_005eaef0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005eaef0.cpp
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

#include <string>
#include <stdexcept>
#include <new>

// INFERRED: the original takes the source file name in ESI and the reference
// image in EDI (a custom register convention). It cannot be expressed in plain
// C++, so both are passed as ordinary parameters here. The hidden return
// buffer is the first stack argument, and the function returns that pointer.

extern "C" int __fastcall fn_00510490(void* self, int unusedEdx, int a1, int a2);
extern "C" void __fastcall fn_0050e230(void* self, int unusedEdx); // G3D::GImage::~GImage

// INFERRED: minimal stand-in for G3D::GImage. The layout is taken from the
// disassembly: vtable at +0, data pointer at +4, then width, height, channels.
struct LocalGImage {
    void* vtbl;
    unsigned char* data;
    int width;
    int height;
    int channels;
    LocalGImage() : vtbl(0), data(0), width(0), height(0), channels(0) {}
    ~LocalGImage() { fn_0050e230(this, 0); }
};

// INFERRED: reference object whose width, height and channels sit at +8, +0xc and +0x10.
struct SkyboxRef {
    int pad0;
    int pad1;
    int width;
    int height;
    int channels;
};

extern "C" std::string* fn_005eaef0(std::string* out, const std::string* file, const SkyboxRef* ref)
{
    LocalGImage image;
    fn_00510490(&image, 0, (int)file, 8);

    if (image.width != ref->width)
        throw std::runtime_error(std::string("skybox images have different widths"));
    if (image.height != ref->height)
        throw std::runtime_error(std::string("skybox images have different heights"));
    if (image.channels != ref->channels)
        throw std::runtime_error(std::string("skybox images have different numbers of channels"));

    new (out) std::string(*file);
    return out;
}
