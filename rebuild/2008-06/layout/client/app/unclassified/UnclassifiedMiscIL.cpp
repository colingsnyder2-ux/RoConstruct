// =============================================================================
// AutoRecover_005412b0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005412b0.cpp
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

// INFERRED: layout from disassembly; field +4 is a pointer to an object whose +8 slot holds a freshly built 8-byte node.
extern "C" void* __cdecl fn_006a0920(unsigned size);  // cdecl: push 8 / add esp,4 (really operator new)
extern "C" void __fastcall fn_004f0840(void* self, int unusedEdx);  // zeroPointer

struct Node;
extern "C" Node* __fastcall fn_005f1270(Node* self, int unusedEdx, int a, int b);  // CSize(int,int)

struct Node {
    int a, b;
    static void* operator new(unsigned size) { return fn_006a0920(size); }
};

struct Target {
    int unk0;
    struct Obj { int pad0, pad4; Node* slot; }* ptr;
};

extern "C" void __fastcall fn_005412b0(Target* self, int unusedEdx, Target::Obj* arg)
{
    fn_004f0840(self, 0);
    self->ptr = arg;
    if (self->ptr) {
        Node* n = new Node;
        Node* r = n ? fn_005f1270(n, 0, (int)self, (int)(self->ptr->slot)) : 0;
        self->ptr->slot = r;
    }
}
