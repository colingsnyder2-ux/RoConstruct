// =============================================================================
// AutoRecover_005442d0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005442d0.cpp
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

// INFERRED: this looks like std::allocator<ConvexClipper<float>::Face>::destroy(Face*),
// a thiscall member that forwards its one argument to std::_Destroy.
// The allocator class is unknown, so `self` is typed as void*.

namespace Wml
{
    template <class Real>
    class ConvexClipper {
    public:
        class Face;
    };
}

namespace std
{
    template <class T>
    void _Destroy(T* p);
}

typedef Wml::ConvexClipper<float>::Face ClipperFace;

extern "C" void __fastcall fn_005442d0(void* self, int unusedEdx, ClipperFace* p)
{
    std::_Destroy(p);
}
