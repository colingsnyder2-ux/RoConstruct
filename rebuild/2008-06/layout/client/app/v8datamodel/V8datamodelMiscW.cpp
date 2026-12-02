// =============================================================================
// V8datamodelMiscW.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/V8datamodelMiscW.cpp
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

#undef _RELEASEASSERT
#include "v8datamodel/PartInstance.h"
#include <G3D/AABox.h>
#include <G3D/CollisionDetection.h>

namespace RBX {
Surface* PartInstance::getSurface(const G3D::Ray& source, int& faceIndex)
{
    const G3D::CoordinateFrame& frame = primitive.getCoordinateFrame();
    G3D::Ray ray = frame.toObjectSpace(source);
    const G3D::Vector3& size = primitive.getGridSize();
    float x = size.x * 0.5f;
    float y = size.y * 0.5f;
    float z = size.z * 0.5f;
    Extents bounds(G3D::Vector3(-x, -y, -z), G3D::Vector3(x, y, z));
    const G3D::Vector3& low = bounds.min();
    const G3D::Vector3& high = bounds.max();
    G3D::Vector3 point(0.0f, 0.0f, 0.0f);
    G3D::CollisionDetection::collisionLocationForMovingPointFixedAABox(
        ray.origin, ray.direction, G3D::AABox(low, high), point);
    for (int i = 0; i < 3; ++i) {
        if (point[i] == high[i]) {
            faceIndex = i;
            return &surfaces[static_cast<NormalId>(i)];
        }
        if (point[i] == low[i]) {
            faceIndex = i + 3;
            return &surfaces[static_cast<NormalId>(i + 3)];
        }
    }
    return NULL;
}
}

#include <stdlib.h>

// INFERRED: MSVCR90 import (called via indirect [0x802890]); not declared by the headers used here.
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: this is std::vector<T*>::resize(n, val) with MSVC 2008 checked iterators.
// Layout: +0 proxy/container, +0xc _Myfirst, +0x10 _Mylast.
struct VecIter {
    void* proxy;
    int*  ptr;
};

struct PtrVector {
    void* proxy;      // +0
    int   pad[2];     // +4, +8
    int*  first;      // +0xc
    int*  last;       // +0x10
};

extern "C" int __fastcall fn_004c7a90(void* self, int unusedEdx, int a1, int a2, int a3, int a4);
// INFERRED: iterator operator+(ptrdiff_t)
extern "C" VecIter* __fastcall fn_0064a900(VecIter* self, int unusedEdx, VecIter* ret, int n);
// INFERRED: vector::erase(first, last)
extern "C" void __fastcall fn_00445dc0(PtrVector* self, int unusedEdx, VecIter* ret, VecIter f, VecIter l);

extern "C" void __fastcall fn_004c7d20(PtrVector* self, int unusedEdx, unsigned int newSize, int val)
{
    int* first = self->first;
    int* last = self->last;
    unsigned int size = (unsigned int)(last - first);

    if (newSize > size) {
        if (first > last)
            _invalid_parameter_noinfo();
        fn_004c7a90(self, 0, (int)self->proxy, (int)last,
                    (int)(newSize - (unsigned int)(self->last - self->first)), (int)&val);
        return;
    }
    if (newSize < size) {
        if (first > last)
            _invalid_parameter_noinfo();
        void* proxy = self->proxy;
        int* b = self->first;
        if (b > self->last)
            _invalid_parameter_noinfo();
        VecIter it;
        it.proxy = self->proxy;
        it.ptr = b;
        VecIter tmp;
        VecIter* r = fn_0064a900(&it, 0, &tmp, (int)newSize);
        VecIter lastIt;
        lastIt.proxy = proxy;
        lastIt.ptr = last;
        VecIter out;
        fn_00445dc0(self, 0, &out, *r, lastIt);
    }
}
