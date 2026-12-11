// =============================================================================
// Http__HttpRecovery_007bca0b.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/Http__HttpRecovery_007bca0b.cpp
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

// util/http.cpp; it is MFC library code. Names/layout INFERRED from the body.
#include <mbctype.h>
struct Fn007bca0bModuleState {
    char pad0[0x14];
    unsigned char mbEnabled;
    char pad1[0x44 - 0x15];
    int codePage;
};
Fn007bca0bModuleState* __stdcall Fn007bca0bGetModuleState();   // 006a0926 AfxGetModuleState (static thunk, direct call)
int __stdcall Fn007bca0bSetCodePage(int enabled, int codePage)
{
    Fn007bca0bModuleState* state = Fn007bca0bGetModuleState();
    state->mbEnabled = enabled;
    state->codePage = codePage;
    if (!enabled)
        _setmbcp(_MB_CP_ANSI);
    return 1;
}
