// =============================================================================
// AutoRecover_00540950.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00540950.cpp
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

extern "C" int __fastcall fn_00541ca0(void* self, int unusedEdx);
extern "C" void __fastcall fn_00541240(void* self, int unusedEdx);

// INFERRED: models the base-class destructor call (unwind state 0 around the body).
struct BaseDtorGuard {
    void* p;
    explicit BaseDtorGuard(void* s) : p(s) {}
    ~BaseDtorGuard() { fn_00541240(p, 0); }
};

extern "C" void __fastcall fn_00540950(void* self, int unusedEdx)
{
    BaseDtorGuard guard(self);
    fn_00541ca0(self, 0);
}
