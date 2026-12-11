// =============================================================================
// AutoRecover_00678880.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00678880.cpp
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

// INFERRED: this is the median-of-9 step of std::sort (_Median) over 4-byte
// elements. fn_00678720 is the three-element median (_Med3).
// The disassembly pushes exactly 3 stack args per call and the caller pops
// them, so I declare fn_00678720 as plain cdecl with 3 args instead of the
// suggested __fastcall form. ecx is only incidentally live at those calls.
extern "C" void fn_00678720(int* a, int* b, int* c);

extern "C" void fn_00678880(int* first, int* mid, int* last)
{
    int n = (int)(last - first);
    if (n > 40)
    {
        int step = (n + 1) / 8;
        fn_00678720(first, first + step, first + step * 2);
        fn_00678720(mid - step, mid, mid + step);
        fn_00678720(last - step * 2, last - step, last);
        fn_00678720(first + step, mid, last - step);
    }
    else
    {
        fn_00678720(first, mid, last);
    }
}
