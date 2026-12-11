// =============================================================================
// AutoRecover_004e9f40.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004e9f40.cpp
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

struct S {
    int f(int a, int b, int c);
};

// StringConverter<CoordinateFrame>::convertToValue
extern "C" bool __cdecl fn_0060a2f0(int* p);

// INFERRED: the value stored at offset 0 is the address of an unknown global (likely a vtable)
extern "C" char g_00826eb8;

// INFERRED: unnamed target, so it is defined as the fixed-name extern "C" __fastcall function
extern "C" int __fastcall fn_004e9f40(S* self, int unusedEdx, int a, int b, int c)
{
    int local[2];
    local[0] = a;
    local[1] = b;
    *(int*)self = 0;
    if (!fn_0060a2f0(local)) {
        int* p = (int*)((char*)self + 8);
        if (p) {
            p[0] = local[0];
            p[1] = local[1];
        }
        *(int*)self = (int)&g_00826eb8;
        return (int)self;
    }
    *(int*)self = 0;
    return (int)self;
}
