// =============================================================================
// AutoRecover_00761800.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00761800.cpp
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

#include <afxwin.h>

// INFERRED: the target is the compiler-generated scalar deleting destructor.
// It calls the CXTPDockingPaneSplitterContainer destructor (0x7616a0),
// then runs the global operator delete if bit 0 of the flags argument is set.
// The callee is declared with one fastcall argument so only ecx is loaded,
// which matches the __thiscall call in the disassembly.
struct Local_00761800;

extern "C" void __fastcall fn_007616a0(Local_00761800* self);

extern "C" Local_00761800* __fastcall fn_00761800(Local_00761800* self, int unusedEdx, unsigned int flags)
{
    fn_007616a0(self);
    if (flags & 1)
        operator delete((void*)self);
    return self;
}
