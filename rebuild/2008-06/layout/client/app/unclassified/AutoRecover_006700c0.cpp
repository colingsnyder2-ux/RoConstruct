// =============================================================================
// AutoRecover_006700c0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_006700c0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <new>

namespace Ogre
{
// INFERRED: no class header was provided, so this is a minimal stand-in.
// The destructor is imported from rgmain, matching the call through [0x804c20].
class FileStreamDataStream {
public:
    __declspec(dllimport) virtual ~FileStreamDataStream();
};
}

// INFERRED: the compiler-generated deleting destructor can't be written as a
// class member, so it is defined here as an extern "C" __fastcall helper using
// the fn_<address> convention. Only the delete flag (bit 0) is handled, as in
// the disassembly.
extern "C" void* __fastcall fn_006700c0(Ogre::FileStreamDataStream* self, int unusedEdx, unsigned int flags)
{
    self->Ogre::FileStreamDataStream::~FileStreamDataStream();
    if (flags & 1)
        ::operator delete(self);
    return self;
}
