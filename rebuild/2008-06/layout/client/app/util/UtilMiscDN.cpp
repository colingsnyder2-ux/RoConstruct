// =============================================================================
// UtilMiscDN.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/UtilMiscDN.cpp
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

// INFERRED: sub_0063a3f0 (placeholder name for 0063a3f0 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "v8datamodel/Clothing.h"
#include "v8tree/Instance.h"
#include "util/Object.h"
#include "boost/shared_ptr.hpp"
#include "util/Name.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_0063a3f0()
{
	return Creatable<Instance>::create<Skin>();
}

}

#include <new>

// INFERRED: boost::any::holder<boost::function<void(shared_ptr<Instance>)>>::clone();
// operator new = fn_006a0920 (cdecl, only the size is passed); copy ctor body = fn_00633ba0.
extern "C" int fn_006a0920(int a1);
extern "C" int __fastcall fn_00633ba0(void* self, int unusedEdx, int a1);

struct Local_00633c10
{
    int vtbl;
    int held[9];

    // INFERRED: the original new-expression has an EH frame, so operator new/delete are class-scope.
    static void* operator new(unsigned int size) { return (void*)fn_006a0920((int)size); }
    static void operator delete(void*) {}

    Local_00633c10(char* src) { fn_00633ba0(this, 0, (int)src); }
};

extern "C" Local_00633c10* __fastcall fn_00633c10(char* self, int unusedEdx)
{
    return new Local_00633c10(self + 8);
}
