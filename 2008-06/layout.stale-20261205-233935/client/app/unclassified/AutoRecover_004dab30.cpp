// =============================================================================
// AutoRecover_004dab30.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004dab30.cpp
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

// INFERRED: no Ogre header was available, so a minimal stand-in class is declared here.
// INFERRED: the compiler-generated vector deleting destructor cannot be written as source,

namespace Ogre
{
    class __declspec(dllimport) MemoryDataStream {
    public:
        virtual ~MemoryDataStream();
    };
}

extern "C" void* __fastcall fn_004dab30(Ogre::MemoryDataStream* self, int unusedEdx, unsigned int flags)
{
    // Non-virtual call to the imported destructor (rgmain!??1MemoryDataStream@Ogre@@UAE@XZ).
    self->Ogre::MemoryDataStream::~MemoryDataStream();
    if (flags & 1)
        ::operator delete(self);
    return self;
}
