// =============================================================================
// AutoRecover_0069fca2.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0069fca2.cpp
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

// INFERRED: 0x69fca2 is a linker import thunk, "jmp [IAT]" to rgmain!Ogre::MemoryDataStream::seek(unsigned).
struct OgreMemoryDataStream;

extern "C" __declspec(dllimport) void __fastcall ogre_MemoryDataStream_seek(OgreMemoryDataStream* self, int unusedEdx, unsigned int pos);

extern "C" void __fastcall fn_0069fca2(OgreMemoryDataStream* self, int unusedEdx, unsigned int pos)
{
    ogre_MemoryDataStream_seek(self, unusedEdx, pos);
}
