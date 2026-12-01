// 004b45b0: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
// INFERRED: std::allocator<void> (signal path: caller 004b5050) over the byte-identical [('ctor', 'functionN', 'fb')]
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "reflection/signal.h"

typedef RBX::Reflection::SignalDescImpl<0,void (void)>::GenericSlotAdapter F;
template boost::slot<boost::function<void (), std::allocator<void> > >::slot(const F&);      // emits the functionN constructor at 004b45b0 as its callee

// 004b3f30: explicit instantiation of the class the body at 004b3f30 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "Replicator.h"

template class RBX::Reflection::BoundFuncDesc<class RBX::Network::Replicator,class boost::shared_ptr<class RBX::Reflection::DescribedBase> __cdecl(void),0>;

#include <ostream>

// INFERRED: standalone instance of std::basic_ostream<char>::sentry::~sentry (MSVC 2008 STL).
extern "C" void __fastcall fn_0044a3d0(std::ostream::sentry* self, int unusedEdx)
{
    self->~sentry();
}

// INFERRED: the target is a bare thunk (single jmp to 0x00455ea0). Its signature is
// unknown, so both functions are declared with no parameters and the call compiles to a tail jump.
extern "C" void fn_00455ea0();

extern "C" void fn_00456400()
{
    fn_00455ea0();
}

// INFERRED: field layout comes from the disassembly offsets; the types are guesses.
// INFERRED: the by-value 8-byte argument has a user-defined copy constructor
// (this forces the sub esp,8 / saved-esp pattern seen in the original).
// INFERRED: the code after the virtual call is a catch(...) funclet, and the listener
// pointer at +0xc is cleared after the try/catch.

struct EightBytes {
    unsigned int a;
    unsigned int b;
    EightBytes() : a(0), b(0) {}
    EightBytes(const EightBytes& o) : a(o.a), b(o.b) {}
};

struct EventDataLike;

struct ListenerTarget {
    // INFERRED: virtual slot 2 (vtable + 8) is thiscall, takes (int, EightBytes by value).
    virtual void slot0();
    virtual void slot1();
    virtual void slot2(int arg, EightBytes pair);
};

struct EventDataLike {
    int             field0;
    int             field4;
    int             field8;
    ListenerTarget* listener;   // +0x0c
    EightBytes      pair;       // +0x10, +0x14
};

// MarshaledListener<Instance, DescendantAdded, ...>::remove(EventData*)
extern "C" void __fastcall fn_004574b0(ListenerTarget* self, int unusedEdx, EventDataLike* arg);

extern "C" void __fastcall fn_00464c60(EventDataLike* self, int unusedEdx)
{
    if (self->listener) {
        try {
            fn_004574b0(self->listener, 0, self);
            self->listener->slot2(self->field4, self->pair);
        } catch (...) {
        }
        self->listener = 0;
    }
}


extern const RBX::Name* g_00973cd4;

extern "C" void fn_007f2bf0()
{
    g_00973cd4 = &RBX::Name::declare("Parent", 3001);
}
