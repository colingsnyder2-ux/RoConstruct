// =============================================================================
// AutoRecover_0048ae50.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0048ae50.cpp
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

// INFERRED: G3D-style Array<Vector4> append(const T&) with aliasing guard; layout {data,size,capacity}.

struct Vec4 { float x, y, z, w; };

struct Vec4Array {
    Vec4* data;
    int size;
    int capacity;
};

// INFERRED: __thiscall grow helper (resize to newSize, shrink flag 0), callee-clean, args (newSize, 0)
extern "C" void __fastcall fn_0048a7c0(Vec4Array* self, int unusedEdx, int newSize, int flag);

extern "C" void __fastcall fn_0048ae50(Vec4Array* self, int unusedEdx, const Vec4* v)
{
    if (self->size < self->capacity) {
        Vec4* slot = self->data + self->size;
        if (slot) {
            slot->x = v->x;
            slot->y = v->y;
            slot->z = v->z;
            slot->w = v->w;
        }
        ++self->size;
        return;
    }

    if (v >= self->data && v < self->data + self->size) {
        // value lives inside the buffer that is about to be reallocated: copy first
        Vec4 tmp = *v;
        fn_0048ae50(self, 0, &tmp);
        return;
    }

    fn_0048a7c0(self, 0, self->size + 1, 0);
    Vec4* last = self->data + (self->size - 1);
    last->x = v->x;
    last->y = v->y;
    last->z = v->z;
    last->w = v->w;
}
