// =============================================================================
// AutoRecover_00587710.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00587710.cpp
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

// INFERRED: all type shapes below are guessed from the disassembly alone.
// The names Obj, Local, Callback and Self are invented for this file.

struct Obj {
    virtual ~Obj() {}                 // slot 0: scalar deleting dtor (push 1)
    virtual void unused1() {}         // slot 1
    virtual Obj* clone() { return 0; } // slot 2 (call [vtbl+8])
};

struct Local {
    int a;
    int b;
    Obj* c;
    ~Local() { if (c) delete c; }
};

struct Callback {
    // INFERRED: first dword of *arg4 is a thiscall function pointer,
    // invoked with ecx = self->first and one stack argument (&Local).
    void (__thiscall *fn)(void* thisPtr, Local* arg);
};

struct Self {
    void* first;
};

extern "C" void __fastcall fn_00587710(Self* self, int unusedEdx, int arg1, int arg2,
                                       Local** arg3, Callback* arg4)
{
    Local tmp;
    Local* src = *arg3;
    tmp.a = src->a;
    tmp.b = src->b;
    tmp.c = src->c ? src->c->clone() : 0;
    arg4->fn(self->first, &tmp);
}
