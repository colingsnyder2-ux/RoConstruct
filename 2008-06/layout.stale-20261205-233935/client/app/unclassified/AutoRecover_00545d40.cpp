// =============================================================================
// AutoRecover_00545d40.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00545d40.cpp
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

// INFERRED: the target is a free cdecl function that takes two checked vector
// iterators and a third value by value, and returns an iterator by value
// (hidden return pointer at [ebp+8]). It looks like an STL algorithm wrapper
// of the form "first = _Checked_assign_from_base(first, f(_Checked_base(first),
// _Checked_base(last), val))".
// The mangled callee names are truncated in the disassembly, so they use the
// fn_<address> convention.
// The disassembly's "add esp, 4" after each _Checked_base call suggests a
// calling convention this declaration does not reproduce exactly.

struct VecIter {
    int proxy;
    int ptr;
};

extern "C" int fn_005534c0(VecIter* it, int extra);
extern "C" int fn_005468c0(VecIter* dst, int* src);
extern "C" int fn_00546880(int a1);

extern "C" VecIter fn_00545d40(VecIter first, VecIter last, int val)
{
    int base = fn_005534c0(&last, val);
    int base2 = fn_005534c0(&first, base);
    int res = fn_00546880(base2);
    fn_005468c0(&first, &res);

    VecIter out;
    out.proxy = first.proxy;
    out.ptr = first.ptr;
    return out;
}
