// =============================================================================
// AutoRecover_005458a0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8kernel/AddrRange_00544000-00545fff.cpp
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

extern "C" void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: func_00402410 takes no stack args in the disassembly (ret 0 style, only ecx is set).
extern "C" int __fastcall fn_00402410(void* self, int unusedEdx);
extern "C" int fn_00541d90(int a1);
extern "C" int fn_00541da0(int a1);
// INFERRED: the caller pops the stack argument (add esp,4) and ecx is not set up,
// so these two are plain cdecl rather than __thiscall.
extern "C" int fn_0054c630(int a1);
extern "C" int fn_0054c640(int a1);
extern "C" int fn_005454d0(int a1);

// INFERRED: a checked tree iterator, with the node pointer at offset 4 (after the container proxy pointer).
struct TreeIter {
    int proxy;
    int ptr;
};

extern "C" void __fastcall fn_005458a0(TreeIter* self, int unusedEdx)
{
    if (!(unsigned char)fn_00402410(self, 0))
        _invalid_parameter_noinfo();

    if (*(char*)fn_00541d90(self->ptr) != 0) {
        self->ptr = *(int*)fn_00541da0(self->ptr);
        if (*(char*)fn_00541d90(self->ptr) != 0)
            _invalid_parameter_noinfo();
        return;
    }

    if (*(char*)fn_00541d90(*(int*)fn_0054c630(self->ptr)) == 0) {
        self->ptr = fn_005454d0(*(int*)fn_0054c630(self->ptr));
        return;
    }

    int node;
    for (;;) {
        node = *(int*)fn_0054c640(self->ptr);
        if (*(char*)fn_00541d90(node) == 0 &&
            self->ptr == *(int*)fn_0054c630(node)) {
            self->ptr = node;
            continue;
        }
        break;
    }
    if (*(char*)fn_00541d90(self->ptr) != 0) {
        _invalid_parameter_noinfo();
        return;
    }
    self->ptr = node;
}
