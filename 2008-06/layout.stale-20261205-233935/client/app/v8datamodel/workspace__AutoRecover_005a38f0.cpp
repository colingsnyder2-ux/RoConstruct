// =============================================================================
// workspace__AutoRecover_005a38f0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/workspace__AutoRecover_005a38f0.cpp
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

#include <string>
#include <cstddef>
// INFERRED: the temporary returned by slot 14 is 0x20 bytes (frame sub esp,0x20) yet destroyed by the plain
// std::string dtor import: a std::string-derived class with one extra dword (a plain std::string temp is 0x1c).
struct S32 : std::string { int x; }; // INFERRED: extra dword, evidence = frame size, byte-exact

// INFERRED: all class layouts and names below are guesses derived from the disassembly offsets.

struct NameSource {
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void v7() {}
    virtual void v8() {}
    virtual void v9() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void v12() {}
    virtual void v13() {}
    // slot 14 (+0x38): returns a std::string by value
    virtual S32 getName() const;
};

struct Receiver {
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    // slot 7 (+0x1c)
    virtual void handle(int arg, const std::string& name);
};

struct ContextObj {
    char pad[0x130];
    Receiver* receiver; // +0x130
};

struct TargetClass {
    char pad[0x3b0];
    NameSource* source; // +0x3b0
};

// the callee is called with only `this` on the stack
extern "C" ContextObj* fn_005a3330(TargetClass* self);

extern "C" void __fastcall fn_005a38f0(TargetClass* self, int unusedEdx, int arg1)
{
    ContextObj* ctx = fn_005a3330(self);
    Receiver* r = ctx->receiver;
    if (r) {
        r->handle(arg1, self->source->getName());
    }
}
