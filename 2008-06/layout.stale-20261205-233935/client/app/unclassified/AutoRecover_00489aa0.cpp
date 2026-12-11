// =============================================================================
// AutoRecover_00489aa0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00489aa0.cpp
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

#include <new>

namespace G3D
{
class System {
public:
    static void* alignedMalloc(unsigned int bytes, unsigned int alignment);
    static void alignedFree(void* ptr);
};

// INFERRED: layout of G3D::Array<Vector4> (data, num, numAllocated), from [this+0/4/8] accesses
class Vector4 {
public:
    float x, y, z, w;
    Vector4(const Vector4& v) : x(v.x), y(v.y), z(v.z), w(v.w) {}
};

class Vector4Array {
public:
    Vector4* data;
    int num;
    int numAllocated;

    // INFERRED: G3D Array::realloc(oldNum): copy min(oldNum, numAllocated) elements, free old buffer
    void realloc(int oldNum);
};

void Vector4Array::realloc(int oldNum)
{
    Vector4* oldData = data;
    data = (Vector4*)System::alignedMalloc(numAllocated * sizeof(Vector4), 16);

    int n = (oldNum < numAllocated) ? oldNum : numAllocated;
    for (int i = 0; i < n; ++i) {
        ::new (data + i) Vector4(oldData[i]);
    }

    System::alignedFree(oldData);
}
}

extern "C" void __fastcall fn_00489aa0(G3D::Vector4Array* self, int unusedEdx, int oldNum)
{
    self->realloc(oldNum);
}
