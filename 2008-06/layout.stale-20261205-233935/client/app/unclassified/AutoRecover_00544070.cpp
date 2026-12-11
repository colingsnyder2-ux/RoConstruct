// =============================================================================
// AutoRecover_00544070.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00544070.cpp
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

// INFERRED: this is std::_Tree::_Lrotate (red-black tree left rotation) from the MSVC 2008 STL.
// INFERRED: fn_0054c630 is _Right, fn_00541da0 is _Left, fn_0054c640 is _Parent,
// INFERRED: fn_00541d90 is _Isnil, and fn_005423f0 is _Root.
// INFERRED: the disassembly pushes one stack argument for fn_0054c630 and fn_00541da0, so they
// are declared with one argument each, as static cdecl accessors. This differs from the
// 3-argument and thiscall declarations suggested in the task.

extern "C" int* fn_0054c630(int node);
extern "C" int* fn_00541da0(int node);
extern "C" char* fn_00541d90(int node);
extern "C" int* fn_0054c640(int node);
extern "C" int* __fastcall fn_005423f0(void* self, int unusedEdx);

extern "C" void __fastcall fn_00544070(void* self, int unusedEdx, int wherenode)
{
    int pnode = *fn_0054c630(wherenode);

    *fn_0054c630(wherenode) = *fn_00541da0(pnode);

    if (*fn_00541d90(*fn_00541da0(pnode)) == 0)
        *fn_0054c640(*fn_00541da0(pnode)) = wherenode;

    *fn_0054c640(pnode) = *fn_0054c640(wherenode);

    if (wherenode == *fn_005423f0(self, 0))
        *fn_005423f0(self, 0) = pnode;
    else if (wherenode == *fn_00541da0(*fn_0054c640(wherenode)))
        *fn_00541da0(*fn_0054c640(wherenode)) = pnode;
    else
        *fn_0054c630(*fn_0054c640(wherenode)) = pnode;

    *fn_00541da0(pnode) = wherenode;
    *fn_0054c640(wherenode) = pnode;
}
