// =============================================================================
// AutoRecover_005ee120.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005ee120.cpp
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

extern "C" char g_0083fd8c[];
extern "C" char g_00840034[];
extern "C" char g_0097b11c[];
// INFERRED: layout and helper roles taken from the byte-exact analog; types are guesses.

extern "C" void fn_00557330(void (*fn)(), long* flag);
extern "C" void* fn_005ed5c0();
extern "C" void* fn_0059c7f0();
extern "C" int fn_006a0920(int a1);

struct Local_005ee120;
extern "C" Local_005ee120* __fastcall fn_0056c650(Local_005ee120* self, int unusedEdx,
                                                   void* classDesc, void* type,
                                                   unsigned int a, unsigned int b,
                                                   unsigned int flags);

extern "C" void fn_005ed620();

struct Local_Binding_005ee120 {
    unsigned int vtable;
    unsigned int getter;
    unsigned int setter;
};

struct Local_005ee120 {
    unsigned int vtable;
    unsigned int data[5];
    void* descriptor;
    Local_Binding_005ee120* binding;
};

extern "C" Local_005ee120* __fastcall fn_005ee120(Local_005ee120* self, int unusedEdx,
                                                   unsigned int a, unsigned int b,
                                                   unsigned int getter, unsigned int setter,
                                                   unsigned int flags)
{
    fn_00557330(fn_005ed620, reinterpret_cast<long*>(g_0097b11c));
    void* type = fn_005ed5c0();
    void* cls = fn_0059c7f0();
    fn_0056c650(self, 0, cls, type, a, b, flags);
    self->descriptor = type;
    self->vtable = (unsigned)g_00840034;
    Local_Binding_005ee120* bind =
        reinterpret_cast<Local_Binding_005ee120*>(fn_006a0920(12));
    if (bind) {
        bind->vtable = (unsigned)g_0083fd8c;
        bind->getter = getter;
        bind->setter = setter;
    }
    self->binding = bind;
    return self;
}
