// =============================================================================
// AutoRecover_00546880.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00546880.cpp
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

// INFERRED: callee is std::_Iterator_base_aux::_Same_container (thiscall, 1 stack arg, bool return);
// declared with the fn_ convention. The element pointer is passed as "this" and the third
// argument is passed as the single stack argument.
extern "C" bool __fastcall fn_004d71d0(void* self, int unusedEdx, int arg);

// INFERRED: a find-if style loop over 4-byte elements; returns the first element for which the
// callee returns true, or `last`.
extern "C" int* fn_00546880(int* first, int* last, int val)
{
    while (first != last)
    {
        if (fn_004d71d0(first, 0, val))
            break;
        ++first;
    }
    return first;
}
