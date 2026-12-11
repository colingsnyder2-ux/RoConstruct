// =============================================================================
// AutoRecover_00678950.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00678950.cpp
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

#include <algorithm>

// INFERRED: the original was built with fast floating point (fcom + test ah,5 / jp, value kept in a register).
#pragma float_control(precise, off)

// INFERRED: this is std::_Insertion_sort<float*>(first, last) from VS2008 <algorithm>,
// written out as a plain cdecl function. The memmove_s call is the inlined copy_backward.
extern "C" void fn_00678950(float* first, float* last)
{
    if (first != last) {
        for (float* next = first; ++next != last; ) {
            float* next1 = next;
            float val = *next;
            if (val < *first) {
                std::copy_backward(first, next, ++next1);
                *first = val;
            } else {
                for (float* first1 = next1; val < *--first1; next1 = first1)
                    *next1 = *first1;
                *next1 = val;
            }
        }
    }
}
