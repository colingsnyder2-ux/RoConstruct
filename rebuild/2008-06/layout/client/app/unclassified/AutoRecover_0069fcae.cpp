// =============================================================================
// AutoRecover_0069fcae.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0069fcae.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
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
