// =============================================================================
// V8datamodelMiscEB.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/V8datamodelMiscEB.cpp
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

// 005e1780: explicit instantiation of the class the body at 005e1780 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "v8datamodel/Lighting2008.h"

template class RBX::Reflection::BoundFuncDesc<class RBX::Lighting,double __cdecl(void),0>;

// INFERRED: no headers were available, so the Lighting-like object is a local struct
// with padding to reproduce the member offsets used by the original code.

struct LightingLike {
    char pad0[0x14];
    char signalSource[0x130 - 0x14];    // this+0x14 (SignalSource)
    char lightingParams[0x268 - 0x130]; // this+0x130 (G3D::LightingParameters)
    long long timeMicro;                // this+0x268
};

// INFERRED: by-value one-dword structs are passed on the stack under __fastcall, which
// reproduces the thiscall callees (only ecx set, no edx) without a dummy edx argument.
struct StackPtr { void* p; };
struct StackInt { int v; };

extern char g_0097a91c[]; // property descriptor
extern char g_0097a88c[]; // signal descriptor

extern "C" void __fastcall fn_007b59b0(void* self, double t);                      // LightingParameters::setTime
extern "C" void __fastcall fn_0040db00(void* self, StackPtr desc);                 // Instance::raisePropertyChanged
extern "C" void* __fastcall fn_0056b620(void* self, StackPtr src);                 // SignalDescriptor::findSignalInstance
extern "C" void __fastcall fn_005e1f00(void* self, StackPtr arg, StackInt zero);   // signal1::operator()
extern "C" int fn_004651c0(int a1);
extern "C" void __fastcall fn_00555350(void* self);                                // RunService::invalidateRunViews

extern "C" void __fastcall fn_005e2570(LightingLike* self, int unusedEdx, const long long* arg)
{
    int secs = (int)(*arg / 1000000);
    secs = secs % 86400;

    if ((int)(self->timeMicro / 1000000) == secs)
        return;

    long long v;
    if (secs < 0)
        v = (long long)(-secs) * -1000000LL;
    else
        v = (long long)secs * 1000000LL;
    self->timeMicro = v;

    int t = (int)(v / 1000000);
    fn_007b59b0(self->lightingParams, (double)t);
    StackPtr d = { g_0097a91c };
    fn_0040db00(self, d);

    StackPtr s = { self->signalSource };
    void* sig = fn_0056b620(g_0097a88c, s);
    if (sig) {
        StackPtr a = { &t };
        StackInt z = { 0 };
        fn_005e1f00((char*)sig + 0x10, a, z);
    }

    int rs = fn_004651c0((int)self);
    if (rs) {
        fn_00555350((void*)rs);
    }
}
