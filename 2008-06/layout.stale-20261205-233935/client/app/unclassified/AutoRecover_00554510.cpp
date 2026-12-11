// =============================================================================
// AutoRecover_00554510.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00554510.cpp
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

// INFERRED: the third stack argument is an object whose first virtual method
// is a __thiscall taking (outer object, arg1, arg2) and popping 12 bytes.
struct FnCallback_00554510 {
    virtual void invoke(void* outer, int a, int b) = 0;
};

// INFERRED: self is a secondary-base subobject located 0x130 bytes into the
// outer object. The function adjusts it back (null-safe) and forwards to the
// callback inside a try block. The catch handler body is not visible in the
// listing, so it is guessed as a swallow-all handler.
extern "C" void __fastcall fn_00554510(void* self, int unusedEdx, int arg1, int arg2, FnCallback_00554510* cb)
{
    try {
        void* outer = 0;
        if (self != 0)
            outer = (char*)self - 0x130;
        cb->invoke(outer, arg1, arg2);
    }
    catch (...) {
        // INFERRED: handler body not shown in the disassembly
    }
}
