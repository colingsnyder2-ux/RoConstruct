// =============================================================================
// AutoRecover_0069fcae.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0069fcae.cpp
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

// INFERRED: no Ogre header is available, so a minimal local declaration of the
// imported class is used. It exists only to produce the import symbol
// ?eof@MemoryDataStream@Ogre@@UBE_NXZ (a virtual const member, __thiscall).
namespace Ogre
{
    class MemoryDataStream {
    public:
        __declspec(dllimport) virtual bool eof() const;
    };
}

// The target is a one-instruction import thunk: jmp dword ptr [__imp_...].
// The qualified call below is non-virtual, so it binds directly to the import.
// With /O2 the call is emitted as a tail jump, and ecx (this) passes through.
extern "C" bool __fastcall fn_0069fcae(Ogre::MemoryDataStream* self, int unusedEdx)
{
    return self->Ogre::MemoryDataStream::eof();
}
