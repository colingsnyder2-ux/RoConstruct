// =============================================================================
// AutoRecover_00552830.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00552830.cpp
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

// INFERRED: the second stack argument is used both as a RakNet::BitStream (GetWriteOffset)
// and as a DataStructures::List<RegisteredCommand> (Size). This is probably COMDAT-folded
// code, so the argument is treated as an opaque pointer.
extern "C" int __fastcall fn_0071f210(void* self, int unusedEdx);   // BitStream::GetWriteOffset
extern "C" unsigned int __fastcall fn_00442cd0(void* self, int unusedEdx); // List<RegisteredCommand>::Size
extern "C" int __fastcall fn_00552860(void* self, int unusedEdx, int a1, int a2, int a3);

extern "C" int __fastcall fn_00552830(void* self, int unusedEdx, int arg1, void* arg2)
{
    int writeOffset = fn_0071f210(arg2, 0);
    unsigned int size = fn_00442cd0(arg2, 0);
    return fn_00552860(self, 0, arg1, (int)size, writeOffset);
}
