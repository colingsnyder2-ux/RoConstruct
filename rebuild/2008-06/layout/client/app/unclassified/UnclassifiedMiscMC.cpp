// =============================================================================
// AutoRecover_004ab7f0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004ab7f0.cpp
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

#include <stdio.h>

// INFERRED: 0x082450c is the FilePacketLogger vftable stored by the original
// deleting destructor; the byte check masks relocation operands.
extern "C" char g_082450c[];

// INFERRED: base destructor func_004baa40, thiscall with no stack arguments.
extern "C" void __fastcall fn_004baa40(void* self);

// INFERRED: compiler-generated vector deleting destructor, written out by hand
// so its body/flags match the original.
extern "C" void* __fastcall fn_004ab7f0(void* self, int unusedEdx, unsigned int flags)
{
    void* stream = *reinterpret_cast<void**>(reinterpret_cast<char*>(self) + 0x20c);
    *reinterpret_cast<void**>(self) = g_082450c;
    if (stream)
        fclose((FILE*)stream);
    fn_004baa40(self);
    if (flags & 1)
        ::operator delete(self);
    return self;
}
