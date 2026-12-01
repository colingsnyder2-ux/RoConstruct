// =============================================================================
// AutoRecover_00483240.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00483240.cpp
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

// INFERRED: minimal local declaration of G3D::Win32Window. No header was
// provided, so only the virtual destructor is declared. This gives the
// mangled name ??1Win32Window@G3D@@UAE@XZ.
namespace G3D
{
class Win32Window {
public:
    virtual ~Win32Window();
};
}

// INFERRED: scalar deleting destructor. It calls the base destructor
// non-virtually, then deletes the object if bit 0 of flags is set.
extern "C" G3D::Win32Window* __fastcall fn_00483240(G3D::Win32Window* self, int unusedEdx, unsigned int flags)
{
    self->G3D::Win32Window::~Win32Window();
    if (flags & 1) {
        ::operator delete(static_cast<void*>(self));
    }
    return self;
}
