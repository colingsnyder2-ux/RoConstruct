// =============================================================================
// NetworkMiscO.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/NetworkMiscO.cpp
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

// 00493590: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
// INFERRED: std::allocator<void> (signal path: caller 00493a90) over the byte-identical [('ctor', 'functionN', 'fb')]
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "reflection/signal.h"
#include "v8tree/Instance.h"

typedef RBX::Reflection::SignalDescImpl<2,void (std::basic_string<char,std::char_traits<char>,std::allocator<char> >,boost::shared_ptr<RBX::Instance>)>::GenericSlotAdapter F;
template boost::function2<void, std::basic_string<char,std::char_traits<char>,std::allocator<char> >, boost::shared_ptr<RBX::Instance>, std::allocator<void> >::function2(F, boost::enable_if_c<(boost::type_traits::ice_not<(boost::is_integral<F>::value)>::value), int>::type);

extern "C" int __fastcall fn_0048d9e0(void* self, int unusedEdx, int a1, int a2);

extern "C" void* _AddressOfReturnAddress(void);
#pragma intrinsic(_AddressOfReturnAddress)

// INFERRED: the original reads two stack dwords (object, const char*) and returns with
// a plain ret, so no callee-cleaned stack args. The required signature is
// (self, unusedEdx) with 0 stack args, so the two real args are read from the caller's
// stack right above the return address.
extern "C" void* __fastcall fn_0048e620(void* self, int unusedEdx)
{
    void** ra = (void**)_AddressOfReturnAddress();
    void* obj = ra[1];
    const char* s = (const char*)ra[2];

    volatile int dummy = 0; // INFERRED: dead local stored to [esp+4]
    (void)dummy;
    const char* p = s;
    while (*p++ != '\0') {
    }
    const char* end = s + (p - (s + 1));
    fn_0048d9e0(obj, 0, (int)s, (int)end);
    return obj;
}
