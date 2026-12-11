// =============================================================================
// AutoRecover_00407d40.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00407d40.cpp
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

// INFERRED: this looks like an IID comparison against a global GUID, where the first stack arg is the this-like pointer and the second is the GUID pointer.
extern "C" int g_008164c8;
extern "C" int g_008164cc;
extern "C" int g_008164d0;
extern "C" int g_008164d4;

extern "C" int __stdcall fn_00407d40(void* self, const int* other)
{
    int result;
    if (other[0] == g_008164c8 &&
        other[1] == g_008164cc &&
        other[2] == g_008164d0 &&
        other[3] == g_008164d4)
    {
        result = 1;
    }
    else
    {
        result = 0;
    }
    return result == 0;
}
