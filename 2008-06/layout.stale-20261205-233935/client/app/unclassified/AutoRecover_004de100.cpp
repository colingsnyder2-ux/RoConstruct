// =============================================================================
// AutoRecover_004de100.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004de100.cpp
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

// INFERRED: std::vector<Ogre::Vector3>::insert(iterator, const Vector3&) with checked iterators.
struct Vec3 { float x, y, z; };

struct CheckedIter {
    void* container;
    Vec3* ptr;
};

struct Vec3Vector {
    void* proxy;
    int pad[2];
    Vec3* first;
    Vec3* last;
};

extern "C" void __fastcall fn_004ddbc0(Vec3Vector* self, int unusedEdx, void* a1, Vec3* a2, int count, const Vec3* val);

extern "C" CheckedIter* __fastcall fn_004de100(Vec3Vector* self, int unusedEdx,
                                               CheckedIter* ret, void* where0,
                                               Vec3* where1, const Vec3* val)
{
    int off;
    if (((self->last - self->first)) == 0)
        off = 0;
    else
        off = (int)(where1 - self->first);
    fn_004ddbc0(self, 0, where0, where1, 1, val);
    Vec3* p = self->first + off;
    ret->container = self->proxy;
    ret->ptr = p;
    return ret;
}
