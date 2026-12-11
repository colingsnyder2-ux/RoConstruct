// =============================================================================
// AutoRecover_0061b190.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0061b190.cpp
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

// INFERRED: partial, best-effort reconstruction. It is not byte-exact.
// INFERRED: the original receives lua_State* in ecx and the stack index in edi, an implicit register input.
// INFERRED: unusedEdx carries the lua stack index here, because edi cannot be expressed.
// INFERRED: the FunctionRef, shared_ptr, Vector3, CoordinateFrame, Color3, BrickColor, ContentId
#include <intrin.h>
#include <string>
#include <stdexcept>

#pragma intrinsic(_AddressOfReturnAddress)

struct lua_State;
struct TypeDesc { int pad[5]; const void* type; };   // type pointer at +0x14

extern "C" int lua_tointeger(lua_State*, int);
extern "C" int fn_00611fe0(int a1, int a2);
extern "C" int __fastcall fn_004ad240(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_004ad1e0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_004ad2a0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_004adcf0(void* self, int unusedEdx, int a1);
extern "C" const void* fn_0056cbc0(void);
extern "C" const void* fn_0056cc30(void);
extern "C" const void* fn_0056cca0(void);
extern "C" const void* fn_0056cd10(void);
extern "C" float fn_0061c830(lua_State* L, int idx);

extern "C" void __fastcall fn_0061b190(lua_State* self, int unusedEdx)
{
    // INFERRED: stack argument layout taken from the disassembly
    char* args = (char*)_AddressOfReturnAddress() + 4;
    TypeDesc* desc = *(TypeDesc**)args;
    void* prop = args + 4;
    lua_State* L = self;
    int idx = unusedEdx;

    if (desc->type == fn_0056cbc0()) {
        int v = lua_tointeger(L, idx);
        fn_004ad240(prop, 0, (int)&v);
        return;
    }
    if (desc->type == fn_0056cc30()) {
        bool b = fn_00611fe0((int)L, idx) != 0;
        fn_004ad1e0(prop, 0, (int)&b);
        return;
    }
    if (desc->type == fn_0056cca0()) {
        float f = fn_0061c830(L, idx);
        fn_004ad2a0(prop, 0, (int)&f);
        return;
    }
    if (desc->type == fn_0056cd10()) {
        double d = fn_0061c830(L, idx);
        fn_004adcf0(prop, 0, (int)&d);
        return;
    }
    throw std::runtime_error("Unable to set property");
}
