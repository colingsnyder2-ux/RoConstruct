// =============================================================================
// AutoRecover_005443c0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005443c0.cpp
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

// INFERRED: this looks like a checked std::map/set (_Tree) iterator operator++.
extern "C" void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: the disassembly pushes no stack arg for this call, so the declared arg is dropped.
extern "C" int __fastcall fn_00402410(void* self, int unusedEdx);
extern "C" char* fn_00542e00(int node);
extern "C" int* fn_00541da0(int node);
extern "C" int fn_005450f0(int node);
// INFERRED: the call site pushes one arg and the caller pops it, so this is cdecl rather than thiscall.
extern "C" int* fn_0054c640(int node);

struct TreeIter {
    int container;  // INFERRED: unused here
    int ptr;
};

extern "C" void __fastcall fn_005443c0(TreeIter* self, int unusedEdx)
{
    if (!(unsigned char)fn_00402410(self, 0))
        _invalid_parameter_noinfo();

    if (*fn_00542e00(self->ptr) != 0) {
        // incrementing end(): invalid
        _invalid_parameter_noinfo();
        return;
    }

    int right = *fn_00541da0(self->ptr);
    if (*fn_00542e00(right) == 0) {
        self->ptr = fn_005450f0(*fn_00541da0(self->ptr));
        return;
    }

    int pnode = *fn_0054c640(self->ptr);
    while (*fn_00542e00(pnode) == 0 && self->ptr == *fn_00541da0(pnode)) {
        self->ptr = pnode;
        pnode = *fn_0054c640(self->ptr);
    }
    self->ptr = pnode;
}
