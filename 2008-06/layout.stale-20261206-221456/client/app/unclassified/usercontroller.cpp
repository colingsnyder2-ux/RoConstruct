// INFERRED: CWnd::Default is protected, and the flag at +0xa8 is a byte member of the
// CWnd-derived class. The class is unknown, so the target is a fixed-name extern "C" helper.
extern "C" long __fastcall fn_006a0c68(void* self);

struct Fn0045aff0Self {
    char pad[0xa8];
    unsigned char flag; // INFERRED: byte tested at +0xa8
};

extern "C" int __fastcall fn_0045aff0(Fn0045aff0Self* self, int unusedEdx, int arg1)
{
    if (self->flag != 0) {
        return fn_006a0c68(self);
    }
    return 1;
}

// INFERRED: operator new is really a 1-arg cdecl (only 0x28 is pushed).
extern "C" void* fn_006a0920(unsigned size);
extern "C" int __fastcall fn_00555f00(void* self, int unusedEdx, int a1);

// INFERRED: the real copy-constructor (fn_00555f00) is a true __thiscall member
// returning 'this'. It is declared here as a member so the compiler emits a
// plain thiscall (no edx setup) and reuses the returned eax as the result of
// the new-expression. The linker alias below ties it to the fn_ symbol.
#pragma comment(linker, "/alternatename:??0HolderClone@@QAE@PBX@Z=@fn_00555f00@12")

// INFERRED: layout of holder<boost::function<void(shared_ptr<Instance>)>>:
// vptr at 0, 'held' at +8, total size 0x28.
struct HolderClone
{
    char data[0x28];

    static void* operator new(unsigned size)
    {
        return fn_006a0920(size);
    }
    static void operator delete(void*) {}

    HolderClone(const void* heldSrc);   // defined elsewhere (fn_00555f00)
};

// holder::clone() const  ->  return new holder(held);
extern "C" HolderClone* __fastcall fn_00555f70(HolderClone* self, int unusedEdx)
{
    return new HolderClone((const char*)self + 8);
}

// 00638d40: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
// INFERRED: std::allocator<void> (signal path: caller 00639b00) over the byte-identical [('ctor', 'functionN', 'fb')]
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "reflection/signal.h"

typedef RBX::Reflection::SignalDescImpl<1,void (int)>::GenericSlotAdapter F;
template boost::function1<void, int, std::allocator<void> >::function1(F, boost::enable_if_c<(boost::type_traits::ice_not<(boost::is_integral<F>::value)>::value), int>::type);
