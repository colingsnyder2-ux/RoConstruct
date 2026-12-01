// =============================================================================
// AutoRecover_00684eb0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00684eb0.cpp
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
#include "G3D/BinaryInput.h"

namespace G3D
{
// INFERRED: not declared in the native headers; signature from mangled callee name
bool fileExists(const std::string& filename);
}

// INFERRED: ref-counted pointer return type (vtable 0x84d1d4, ptr, shared count)
struct RefPtrResult {
    void* ptr;
    int* count;
    virtual ~RefPtrResult() {}
};

extern "C" int fn_006a0920(int size);
extern "C" int __fastcall fn_00684b10(void* self, int unusedEdx, const std::string* name, G3D::BinaryInput* bi);

extern "C" RefPtrResult fn_00684eb0(const std::string& filename)
{
    RefPtrResult r;
    r.ptr = 0;
    r.count = 0;
    if (!G3D::fileExists(filename)) {
        return r;
    }
    G3D::BinaryInput bi(filename, G3D::G3D_LITTLE_ENDIAN, true);
    void* obj = (void*)fn_006a0920(0x218);
    void* res = 0;
    if (obj) {
        res = (void*)fn_00684b10(obj, 0, &filename, &bi);
    }
    r.ptr = res;
    int* c = (int*)fn_006a0920(4);
    if (c) {
        *c = 1;
    }
    r.count = c;
    return r;
}
