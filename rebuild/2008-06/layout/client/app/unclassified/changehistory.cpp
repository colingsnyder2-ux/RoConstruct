// =============================================================================
// AutoRecover_00588240.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00588240.cpp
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

#include <stdlib.h>

// The disassembly calls this through an import slot ([0x802890]).
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: checked (SECURE_SCL) tree const_iterator = { container*, node* }.
struct TreeIter {
    void* cont;
    char* ptr;
};

// INFERRED: destination output iterator passed and returned by value (two words).
struct DestIter {
    int a;
    int b;
};

extern "C" int __fastcall fn_00587710(void* self, int unusedEdx, int a1, int a2, int a3, int a4);
// INFERRED: _Tree::const_iterator::_Inc, __thiscall on the iterator
extern "C" void __fastcall fn_005b7250(void* self, int unusedEdx);

// INFERRED: checked std::copy / _Copy_opt over a map<InstanceHandle,int> range
// into an insert-style output iterator; returns the output pointer in eax.
extern "C" DestIter* fn_00588240(DestIter* out, TreeIter first, TreeIter last, DestIter dest)
{
    TreeIter it = first;
    for (;;) {
        if (!it.cont || it.cont != last.cont)
            _invalid_parameter_noinfo();
        if (it.ptr == last.ptr)
            break;
        if (!it.cont)
            _invalid_parameter_noinfo();
        char* head = *(char**)it.cont;
        if (it.ptr == *(char**)(head + 0x18))
            _invalid_parameter_noinfo();

        void* valp = it.ptr + 0xc;
        fn_00587710(&dest.b, 0, 0, (int)&dest.a, (int)&valp, 0);
        fn_005b7250(&it, 0);
    }
    out->a = dest.a;
    out->b = dest.b;
    return out;
}
