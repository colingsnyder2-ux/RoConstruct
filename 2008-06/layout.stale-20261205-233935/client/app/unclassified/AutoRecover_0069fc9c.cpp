// =============================================================================
// AutoRecover_0069fc9c.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0069fc9c.cpp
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

// INFERRED: the target is a one-instruction import thunk. It jumps to the
// imported Ogre::MemoryDataStream::skip(long), a __thiscall virtual in rgmain.
// No Ogre headers were provided, so I declare a minimal dllimport class
// locally to get the same import symbol.
namespace Ogre
{
    class __declspec(dllimport) MemoryDataStream {
    public:
        virtual void skip(long count);
    };
}

// INFERRED: __thiscall helper is declared __fastcall with a dummy edx argument,
// per the naming convention in the task rules.
extern "C" void __fastcall fn_0069fc9c(Ogre::MemoryDataStream* self, int unusedEdx, long count)
{
    // Qualified call is non-virtual, so it goes straight to the import.
    self->Ogre::MemoryDataStream::skip(count);
}
