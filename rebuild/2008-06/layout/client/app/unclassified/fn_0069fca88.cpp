// =============================================================================
// AutoRecover_0069fca8.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0069fca8.cpp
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

// INFERRED: the target is a bare import thunk (jmp through the IAT) to
// Ogre::MemoryDataStream::tell() const. It is declared here as a dllimport
// virtual member, and the qualified call below is non-virtual, so it binds to
// the mangled import ?tell@MemoryDataStream@Ogre@@UBEIXZ.
namespace Ogre
{
class MemoryDataStream {
public:
    virtual __declspec(dllimport) unsigned int tell() const;
};
}

// ecx = this passes straight through; edx is the dummy second argument.
extern "C" unsigned int __fastcall fn_0069fca8(Ogre::MemoryDataStream* self, int unusedEdx)
{
    return self->Ogre::MemoryDataStream::tell();
}
