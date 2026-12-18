// =============================================================================
// AutoRecover_0050ad90.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/AddrRange_0050a000-0050bfff.cpp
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

#include <stddef.h>

// INFERRED: G3D::System declarations from the mangled callee names; the debugAssert(temp != NULL) expansion is omitted
namespace G3D
{
class System {
public:
    static void* malloc(size_t n);
    static void free(void* p);
    static void memcpy(void* dst, const void* src, size_t n);
};
}

// INFERRED: flip-image-vertical helper; the callers' arg order (src, dst, width, height) comes from the disassembly
extern "C" void fn_0050ad90(const unsigned char* in, unsigned char* out, int width, int height) {
    int rowBytes = width * 4;
    unsigned char* temp = (unsigned char*)G3D::System::malloc(rowBytes);

    int half = height / 2;
    if (half > 0) {
        unsigned char* top = out;
        unsigned char* bottom = out + (height - 1) * rowBytes;
        for (int i = half; i > 0; --i) {
            G3D::System::memcpy(temp, in + (top - out), rowBytes);
            G3D::System::memcpy(top, in + (bottom - out), rowBytes);
            G3D::System::memcpy(bottom, temp, rowBytes);
            bottom -= rowBytes;
            top += rowBytes;
        }
    }
    G3D::System::free(temp);
}
