// =============================================================================
// AutoRecover_00542990.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00542990.cpp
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

#include <stdlib.h>

// The CRT import is declared locally because the headers did not provide it.
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: the target is a checked-iterator dereference (_SECURE_SCL style),
// i.e. operator* / operator-> on a vector-like iterator.
// The iterator holds a pointer at +4.
struct CheckedIter {
    void* proxy;        // +0
    unsigned char* ptr; // +4
};

// INFERRED: the callee takes no stack args in the actual call (no pushes in the
// disassembly), so it is declared with none. It most likely returns a bool, such
// as a "has container" check.
extern "C" unsigned char __fastcall fn_00402410(void* self, int unusedEdx);

// INFERRED: returns a container-like pointer whose field at +0x10 is the end pointer.
struct ContainerLike {
    int pad[4];
    unsigned char* end; // +0x10
};
extern "C" ContainerLike* __fastcall fn_00402400(void* self, int unusedEdx);

extern "C" unsigned char* __fastcall fn_00542990(CheckedIter* self, int unusedEdx)
{
    if (!fn_00402410(self, 0))
        _invalid_parameter_noinfo();
    if (!(self->ptr < fn_00402400(self, 0)->end))
        _invalid_parameter_noinfo();
    return self->ptr;
}
