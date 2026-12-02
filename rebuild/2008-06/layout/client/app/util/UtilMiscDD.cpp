// =============================================================================
// UtilMiscDD.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/UtilMiscDD.cpp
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

#include "util/Sound.h"

// INFERRED: the vtable stores come from the compiler. The trailing call through the
// global at 0x973e8c (vtable slot 3, args this+0x14 and &bool) is read here as
// propArchivable.setValue(this, false), following the 2007 analog.
StockSound::StockSound()
{
	propArchivable.setValue(this, false);
}

#include <stdlib.h>

// INFERRED: func_0045ecc0 is the Script ctor (thiscall, one stack arg); returns this.
extern "C" void* __fastcall fn_0045ecc0(void* self, int unusedEdx, int arg);

// INFERRED: boost::shared_ptr<Script>::shared_ptr(Script*, Creatable<Instance>::Deleter)
// at 0x45c250; thiscall, ecx = shared_ptr out, stack = (ptr, empty-deleter dword).
extern "C" void* __fastcall fn_0045c250(void* self, int unusedEdx, void* ptr, int deleter);

// INFERRED: cdecl; arg0 = shared_ptr<Script>* out (returned), arg1 = Script ctor arg.
// Equivalent to Creatable<Instance>::create<Script>(arg).
extern "C" void* fn_0045f020(void* out, int arg)
{
    void* mem = malloc(0x178);
    void* s = 0;
    if (mem)
        s = fn_0045ecc0(mem, 0, arg);
    fn_0045c250(out, 0, s, 0);
    return out;
}
