// =============================================================================
// AutoRecover_004e9ee0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004e9ee0.cpp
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

extern "C" char g_00826eb0[];   // INFERRED: unnamed global at 0x00826eb0 in the original
#include <string>

// INFERRED: the callee takes the std::string by const reference plus the output
// pointer; the disassembly pushes one stack arg (&local) with the string
// reference carried in the stack slot as the 3rd argument.
struct Local_004e9ee0 {
    int vtbl;
    int pad;
    int val[2];
};

extern "C" bool __cdecl fn_0060a2f0(int* out);

extern "C" Local_004e9ee0* __fastcall fn_004e9ee0(Local_004e9ee0* self, int unusedEdx, int a, int b, int c)
{
    int local[2];
    local[0] = a;
    local[1] = b;
    self->vtbl = 0;
    if (!fn_0060a2f0(local)) {
        int* p = (int*)((char*)self + 8);
        if (p) {
            p[0] = local[0];
            p[1] = local[1];
        }
        self->vtbl = ((int)&g_00826eb0);
        return self;
    }
    self->vtbl = 0;
    return self;
}
