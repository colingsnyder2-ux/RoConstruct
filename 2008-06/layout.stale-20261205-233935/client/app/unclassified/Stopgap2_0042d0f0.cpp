// =============================================================================
// Stopgap2_0042d0f0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Stopgap2_0042d0f0.cpp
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

// INFERRED: these are boost::detail::shared_count::shared_count(T* p, Creatable<Instance>::Deleter d) instantiations (0042d0f0 /
#include <new>
extern "C" {
void __fastcall fn_00405e30(void* deleter, int edx, void* p);   // Creatable<Instance>::Deleter::operator()
void __cdecl fn_005767e0(void* p);                              // checked_delete<map<...>>
}
#pragma comment(linker, "/alternatename:@fn_00405e30@12=??RDeleter@?$Creatable@VInstance@RBX@@@RBX@@QAEXPAVInstance@2@@Z")
struct SC { void* pi; };
struct Blk { void* vtbl; int use, weak; void* p; };
#define SC_DELETER(ADDR, VT) extern "C" char g_##VT[]; extern "C" SC* __fastcall fn_##ADDR(SC* self, int edx, void* p, void* d) {     self->pi = 0;     try {         Blk* b = (Blk*)::operator new(0x14);         if (b) { b->use = 1; b->weak = 1; b->vtbl = g_##VT; b->p = p; }         self->pi = b;     } catch (...) { fn_00405e30(&d, 0, p); throw; }     return self; }
SC_DELETER(0042d0f0, 008106dc)
SC_DELETER(004ac620, 008247a8)
SC_DELETER(00576630, 0082fdc0)
SC_DELETER(00576750, 0082fde8)
extern "C" char g_0082fdac[];
extern "C" SC* __fastcall fn_00576c80(SC* self, int edx, void* p) {
    self->pi = 0;
    try {
        Blk* b = (Blk*)::operator new(0x10);
        if (b) { b->use = 1; b->weak = 1; b->vtbl = g_0082fdac; b->p = p; }
        self->pi = b;
    } catch (...) { fn_005767e0(p); throw; }
    return self;
}
#pragma comment(linker, "/alternatename:_fn_0042d0f0=@fn_0042d0f0@16")
#pragma comment(linker, "/alternatename:@fn_0042d0f0@12=@fn_0042d0f0@16")
#pragma comment(linker, "/alternatename:@fn_0042d0f0@8=@fn_0042d0f0@16")
#pragma comment(linker, "/alternatename:_fn_004ac620=@fn_004ac620@16")
#pragma comment(linker, "/alternatename:@fn_004ac620@12=@fn_004ac620@16")
#pragma comment(linker, "/alternatename:@fn_004ac620@8=@fn_004ac620@16")
#pragma comment(linker, "/alternatename:_fn_00576630=@fn_00576630@16")
#pragma comment(linker, "/alternatename:@fn_00576630@12=@fn_00576630@16")
#pragma comment(linker, "/alternatename:@fn_00576630@8=@fn_00576630@16")
#pragma comment(linker, "/alternatename:_fn_00576750=@fn_00576750@16")
#pragma comment(linker, "/alternatename:@fn_00576750@12=@fn_00576750@16")
#pragma comment(linker, "/alternatename:@fn_00576750@8=@fn_00576750@16")
#pragma comment(linker, "/alternatename:_fn_00576c80=@fn_00576c80@12")
#pragma comment(linker, "/alternatename:@fn_00576c80@8=@fn_00576c80@12")
#pragma comment(linker, "/alternatename:@fn_00576c80@4=@fn_00576c80@12")
