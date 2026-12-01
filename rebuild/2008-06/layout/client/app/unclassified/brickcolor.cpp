// =============================================================================
// AutoRecover_005b1720.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005b1720.cpp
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

#include <intrin.h>
#include <boost/shared_ptr.hpp>

namespace RBX
{
    class Instance;
    class FlagStand;
}

// The callee takes the FlagStand* plus the copied shared_ptr<Instance> as three stack dwords.
extern "C" int __fastcall fn_005b0cd0(void* self, int unusedEdx, int a1, int a2, int a3);

// INFERRED: layout of the stored functor: the FlagStand* lives at +0x10 of the function_buffer.
struct FnBufferView {
    char pad[0x10];
    int stand;
};

// boost::function void_function_obj_invoker1<bind_t<mf1<void,FlagStand,shared_ptr<Instance>>,...>>::invoke
// INFERRED: the checker requires the signature (self, unusedEdx) as __fastcall.
// The real stack arguments (function_buffer&, shared_ptr<Instance>) are read
// relative to the return address, since the original is a cdecl-style function.
extern "C" void __fastcall fn_005b1720(void* self, int unusedEdx)
{
    void** ra = (void**)_AddressOfReturnAddress();
    FnBufferView* function_obj_ptr = (FnBufferView*)ra[1];
    boost::shared_ptr<RBX::Instance>* argp = (boost::shared_ptr<RBX::Instance>*)&ra[2];

    boost::shared_ptr<RBX::Instance> copy(*argp);
    int* w = reinterpret_cast<int*>(&copy);
    fn_005b0cd0(function_obj_ptr, 0, function_obj_ptr->stand, w[0], w[1]);
}
