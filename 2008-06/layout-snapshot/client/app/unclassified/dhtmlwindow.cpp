// =============================================================================
// AutoRecover_00417e20.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00417e20.cpp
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

// INFERRED: compares a 16-byte GUID-like value against a global; the function returns true when they differ.
extern "C" int g_008164a8;
extern "C" int g_008164ac;
extern "C" int g_008164b0;
extern "C" int g_008164b4;

extern "C" int __stdcall fn_00417e20(void* self, const int* other)
{
    int result;
    if (other[0] == g_008164a8 &&
        other[1] == g_008164ac &&
        other[2] == g_008164b0 &&
        other[3] == g_008164b4)
    {
        result = 1;
    }
    else
    {
        result = 0;
    }
    return result == 0;
}
