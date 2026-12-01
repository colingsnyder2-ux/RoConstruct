// =============================================================================
// AutoRecover_0054aed0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0054aed0.cpp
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

// INFERRED: local non-colliding stand-ins for G3D::Vector3 and G3D::Array<Vector3>
// compiled with /Od /Ob0 /GS /EHs, matching G3D::Array::append's two-local copy branch.
struct Local_0054aed0_Vec3 {
    float x, y, z;
    Local_0054aed0_Vec3(const Local_0054aed0_Vec3&);
    Local_0054aed0_Vec3& operator=(const Local_0054aed0_Vec3&);
};

struct Local_0054aed0_Arr {
    Local_0054aed0_Vec3* data;
    int num;
    int numAllocated;

    bool inArray(const Local_0054aed0_Vec3* e);
    void resize(int n, bool shrinkIfNecessary);
};

typedef void (__thiscall *ThisFn_0054aed0)(Local_0054aed0_Arr*, const Local_0054aed0_Vec3*, const Local_0054aed0_Vec3*);

// INFERRED: G3D::Array<Vector3>::append(const Vector3&, const Vector3&)
extern "C" void __fastcall fn_0054aed0(Local_0054aed0_Arr* self, int,
                                       const Local_0054aed0_Vec3* a, const Local_0054aed0_Vec3* b)
{
    if (self->inArray(a) || self->inArray(b)) {
        Local_0054aed0_Vec3 t1 = *a;
        Local_0054aed0_Vec3 t2 = *b;
        ((ThisFn_0054aed0)(void*)fn_0054aed0)(self, &t1, &t2);
    } else if (self->num + 1 < self->numAllocated) {
        new (self->data + self->num) Local_0054aed0_Vec3(*a);
        new (self->data + self->num + 1) Local_0054aed0_Vec3(*b);
        self->num += 2;
    } else {
        self->resize(self->num + 2, false);
        self->data[self->num - 2] = *a;
        self->data[self->num - 1] = *b;
    }
}
