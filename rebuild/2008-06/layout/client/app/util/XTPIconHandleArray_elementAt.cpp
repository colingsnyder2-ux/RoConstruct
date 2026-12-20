// =============================================================================
// XTPIconHandleArray_elementAt.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/XTPIconHandleArray_elementAt.cpp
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

// util/http.cpp, but it is a statically linked ATL/XTP array helper (CXTIconHandle range). Names INFERRED from the body.
#include <windows.h>
struct Fn007a60eaArray16 {
    short* data;
    int count;
    short* elementAt(int index);
};
short* Fn007a60eaArray16::elementAt(int index)
{
    if (index >= 0 && index < count)
        return &data[index];
    RaiseException(0xC000008C, EXCEPTION_NONCONTINUABLE, 0, 0);
    __assume(0);   // INFERRED: target ends right after the RaiseException call (no epilogue)
}
