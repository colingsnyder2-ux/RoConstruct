// =============================================================================
// AutoRecover_005102d0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005102d0.cpp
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

// INFERRED: no native headers were shown, so G3D is declared minimally here.
// The target is GImage::decode(BinaryInput&, Format). ecx = this is passed
// through unchanged to the decodeXXX callees, so it is a thiscall member
// despite the "stdcall, 2 args" hint.
namespace G3D
{

class BinaryInput {
public:
    std::string getFilename() const;
};

class GImage {
public:
    // INFERRED: the order is taken from the jump table at 0x510470.
    enum Format {
        JPEG = 0,
        BMP,
        TGA,
        PCX,
        ICO,
        PNG,
        PPM_ASCII,
        PPM
    };

    class Error {
    public:
        std::string reason;
        std::string filename;
        Error(const std::string& reason, const std::string& filename);
    };

    void decode(BinaryInput& input, Format format);

private:
    void decodeJPEG(BinaryInput& input);
    void decodeBMP(BinaryInput& input);
    void decodeTGA(BinaryInput& input);
    void decodePCX(BinaryInput& input);
    void decodeICO(BinaryInput& input);
    void decodePNG(BinaryInput& input);
    void decodePPMASCII(BinaryInput& input);
    void decodePPM(BinaryInput& input);
};

// INFERRED: 0x50cb40 is unnamed in the disassembly; the callee conventions
// give it as a __thiscall helper taking one stack arg, and it sits in the
// JPEG slot of the jump table. It is the target's own member, so it is
// bridged through the fixed fn_ name.
} // namespace G3D

extern "C" int __fastcall fn_0050cb40(void* self, int unusedEdx, int a1);

namespace G3D
{

void GImage::decodeJPEG(BinaryInput& input)
{
    fn_0050cb40(this, 0, (int)&input);
}

void GImage::decode(BinaryInput& input, Format format)
{
    switch (format) {
    case JPEG:
        decodeJPEG(input);
        break;
    case BMP:
        decodeBMP(input);
        break;
    case TGA:
        decodeTGA(input);
        break;
    case PCX:
        decodePCX(input);
        break;
    case ICO:
        decodeICO(input);
        break;
    case PNG:
        decodePNG(input);
        break;
    case PPM_ASCII:
        decodePPMASCII(input);
        break;
    case PPM:
        decodePPM(input);
        break;
    default:
        throw Error(std::string("invalid format"), input.getFilename());
    }
}

} // namespace G3D
