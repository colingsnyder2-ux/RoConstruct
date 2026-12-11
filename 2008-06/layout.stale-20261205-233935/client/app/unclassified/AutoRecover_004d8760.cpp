// =============================================================================
// AutoRecover_004d8760.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004d8760.cpp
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

extern "C" char g_00826be8[];   // INFERRED: unnamed global at 0x00826be8 in the original
// INFERRED: the callee takes (const std::string&, CoordinateFrame&) style args; modeled as the analog's
// pointer-to-local with the two string-ish dwords stored in the local, matching the verified analog.
struct Local_004d8760 {
    int f(int a, int b, int c);
};

extern "C" bool __cdecl fn_0060a2f0(int* p);

extern "C" Local_004d8760* __fastcall fn_004d8760(Local_004d8760* self, int unusedEdx, int a, int b, int c)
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
        *(int*)self = ((int)&g_00826be8);
        return self;
    }
    *(int*)self = 0;
    return self;
}
