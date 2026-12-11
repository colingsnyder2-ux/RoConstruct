// =============================================================================
// AutoRecover_00596700.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00596700.cpp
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

// INFERRED: boost::function-style 32-byte callable (vtable-like manager ptr + 8 + 24 byte buffer), shape from copy/destroy code.
struct FnObj {
    struct VT { void (__cdecl *manage)(void* src, void* dst, int op); };
    VT* vt;
    int pad;
    char buf[24];
    FnObj() : vt(0) {}
    FnObj(const FnObj& o) {
        vt = 0;
        if (o.vt) {
            vt = o.vt;
            o.vt->manage((void*)o.buf, buf, 0);
        }
    }
    ~FnObj() {
        if (vt) {
            if (vt->manage) vt->manage(buf, buf, 1);
            vt = 0;
        }
    }
};

struct Target;

extern "C" Target* __fastcall fn_005964f0(Target* self, int unusedEdx, FnObj f, std::string s, int a16);

extern "C" Target* __fastcall fn_00596700(Target* self, int unusedEdx, FnObj f, std::string s, int a16)
{
    fn_005964f0(self, 0, f, s, a16);
    return self;
}
