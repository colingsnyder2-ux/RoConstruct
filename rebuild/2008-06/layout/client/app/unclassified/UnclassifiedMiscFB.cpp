// =============================================================================
// AutoRecover_005527f0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005527f0.cpp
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

// INFERRED: the target is the default constructor of G3D::Array<const void*>.
// No header excerpt was available, so a minimal local declaration of the class is
// used. It only exists to produce the mangled name of the private init(int,int)
// callee, ?init@?$Array@PBX@G3D@@AAEXHH@Z. The real member layout is unknown and
// not needed here.
namespace G3D
{

template <class T>
class Array {
public:
    Array* construct_() {
        init(0, 0);
        return this;
    }

private:
    void init(int numElements, int maxElements);
};

}

extern "C" G3D::Array<const void*>* __fastcall fn_005527f0(G3D::Array<const void*>* self, int unusedEdx)
{
    return self->construct_();
}
