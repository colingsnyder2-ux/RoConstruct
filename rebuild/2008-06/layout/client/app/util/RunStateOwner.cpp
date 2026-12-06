// 00554870: forwarding thunk generated from its proven jump target (thunk_lane.py, no model)
#include "../../../../native-classes/RunService.cpp"

// INFERRED: 00554870 is a 5-byte jump to RBX::FactoryProduct<class RBX::RunService,class RBX::Instance,RBX::sRunService>::~FactoryProduct<class RBX::RunService,class RBX::Instance,RBX::sRunService>: the destructor of a derived class with nothing of its own to destroy; the class name is a placeholder.
struct __declspec(novtable) Thunk_00554870 : RBX::FactoryProduct<class RBX::RunService,class RBX::Instance,RBX::sRunService> { ~Thunk_00554870(); };
Thunk_00554870::~Thunk_00554870() {}

// INFERRED: callees are declared as real __thiscall member functions so the compiler
// emits plain thiscall sequences (no dummy edx). The member names stand in for the
// real symbols (drainTasks, Notifier::raise, findSignalInstance, signal1::operator()).
struct Heartbeat {
    const float time;
    const float step;
    Heartbeat(float t, float s) : time(t), step(s) {}
};

struct Signal {
    void raise(Heartbeat); // 0x554960
};

struct Listener {
    void emit(const float*, float); // 0x4937f0
};

struct Result {
    char pad[0x10];
    Listener listener;
};

struct Registry {
    Result* find(const void*); // 0x56b620
};

struct Primary { char pad[0x14]; };
struct Instance { char pad[0x11c]; };

struct RunService : Primary, Instance {
    char pad[0x88];
    double time;
    void tick(); // 0x5559a0 drainTasks
};

// INFERRED: the object at 0x973b40 is the SignalDescriptor global used for findSignalInstance.
extern "C" Registry g_00973b40;

extern "C" void __fastcall fn_00557150(RunService* self, int unusedEdx, float step)
{
    self->tick();
    reinterpret_cast<Signal*>(reinterpret_cast<char*>(self) + 0x130)->raise(Heartbeat((float)self->time, step));
    Result* r = g_00973b40.find(static_cast<Instance*>(self));
    if (r)
        r->listener.emit(&step, step);
}

#include "util/RunStateOwner.h"
#include "util/StandardOut.h"
#include <exception>

namespace RBX {
// 00556b00: constructor fields recovered from native initialization.





// 00554da0: enforce native state transitions and notify listeners.
}



// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class std::map<RBX::IRunView *,bool,std::less<RBX::IRunView *>,std::allocator<std::pair<RBX::IRunView * const,bool> > >;



// 004b40a0 ??0?$BoundFuncDesc@VRunService@RBX@@$$A6AXXZ$0A@@Reflection@RBX@@QAE@P8RunService@2@AEXXZPBDW4Security@Functio: explicit template instantiation (generic_templates.py, class form, byte-proved standalone)
#include <map>
#include <set>
#include <list>
#include <vector>
#include <string>
#include <algorithm>
#include <functional>
#include <memory>
#include <boost/shared_ptr.hpp>
#include <boost/weak_ptr.hpp>
#include <boost/function.hpp>
#include <boost/bind.hpp>
#include <boost/any.hpp>
#include "reflection/reflection.h"
#include "reflection/function.h"
#include "util/Object.h"

template class RBX::Reflection::BoundFuncDesc<RBX::RunService,void __cdecl(void),0>;

// INFERRED: RBX::RunService::sub_005550a0 (placeholder name for 005550a0 from the identity tier; body byte-proved against the native headers by the placeholder lane)

void RBX::RunService::sub_005550a0(double throttle)
{
    boost::mutex::scoped_lock lock(viewMutex);
    for (std::map<IRunView*, bool>::iterator it = views.begin(); it != views.end(); ++it)
        it->first->AdjustThrottle(throttle);
}

// 004b40a0: explicit instantiation of the class the body at 004b40a0 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/Metadata.h"
#include "Replicator.h"

template class RBX::Reflection::BoundFuncDesc<class RBX::Network::Replicator,void __cdecl(void),0>;

// INFERRED: the third stack argument is an object whose first virtual method
// is a __thiscall taking (outer object, arg1, arg2) and popping 12 bytes.
struct FnCallback_00554510 {
    virtual void invoke(void* outer, int a, int b) = 0;
};

// INFERRED: self is a secondary-base subobject located 0x130 bytes into the
// outer object. The function adjusts it back (null-safe) and forwards to the
// callback inside a try block. The catch handler body is not visible in the
// listing, so it is guessed as a swallow-all handler.
extern "C" void __fastcall fn_00554510(void* self, int unusedEdx, int arg1, int arg2, FnCallback_00554510* cb)
{
    try {
        void* outer = 0;
        if (self != 0)
            outer = (char*)self - 0x130;
        cb->invoke(outer, arg1, arg2);
    }
    catch (...) {
        // INFERRED: handler body not shown in the disassembly
    }
}

// 0058b020: explicit instantiation of the class the body at 0058b020 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "v8datamodel/ChangeHistoryService.h"

template class RBX::Reflection::BoundFuncDesc<class RBX::ChangeHistoryService,void __cdecl(void),0>;
