// =============================================================================
// AutoRecover_006764b0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_006764b0.cpp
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

// INFERRED: the object layout is unknown; only the pointer at offset 4 is used.
struct Fn006764b0Inner;

struct Fn006764b0Obj {
    int field0;                 // INFERRED: unknown leading member
    Fn006764b0Inner* inner;     // [this + 4]
};

// INFERRED: the callee is a __thiscall member helper, so it is declared __fastcall with a dummy edx.
// The return type is also a guess.
extern "C" int __fastcall fn_00478cd0(Fn006764b0Inner* self, int unusedEdx);

// INFERRED: the target is really __thiscall (it uses ecx as this) and tail-calls fn_00478cd0 with this->inner.
extern "C" int __fastcall fn_006764b0(Fn006764b0Obj* self, int unusedEdx)
{
    return fn_00478cd0(self->inner, unusedEdx);
}
