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
RunService::RunService()
    : framePeriod(1.0f / 30.0f), runState(RS_NORMAL),
      unknown0x1b8(0.0), unknown0x1c8(0.0), unknown0x1d0(0.0),
      unknown0x1d8(0.0), unknown0x1e0(0.0), invalidRunViewCount(0), stopRequested(false) {
    setName("Run Service");
    stopwatch.tick();
}

RunService::~RunService() {
    stopwatch.tock();
}

void RunService::enqueueTask(boost::function<void()> task) {
    boost::mutex::scoped_lock lock(unknownMutex0x2ac);
    unknownQueue0x2b4.push_back(task);
}

void RunService::drainTasks() {
    while (true) {
        boost::function<void()> item;
        {
            boost::mutex::scoped_lock lock(unknownMutex0x2ac);
            if (unknownQueue0x2b4.empty()) return;
            item = unknownQueue0x2b4.front();
            unknownQueue0x2b4.pop_front();
        }
        try {
            item();
        } catch (std::exception& e) {
            StandardOut::singleton()->print(MESSAGE_ERROR, "%s", e.what());
        }
    }
}

void RunService::onAncestorChanged(const AncestorChanged&) {
    if (!getParent()) {
        stopRequested = true;
        stateChangedCondition.notify_all();
    }
}

// 00554da0: enforce native state transitions and notify listeners.
void RunService::setRunState(RunState next) {
    if (next == RS_RUNNING) {
        if (runState != RS_NORMAL && runState != RS_PAUSED) return;
    } else if (next == RS_PAUSED) {
        if (runState != RS_RUNNING) return;
    } else if (next == RS_NORMAL) {
        unknown0x1b8 = 0.0;
    }
    RunState old = runState;
    if (old != next) {
        runState = next;
        Notifier<RunService, RunState>::raise(next);
        Notifier<RunService, RunTransition>::raise(RunTransition(old, next));
    }
}
}

// 005557c0: attach a view and mark it valid for pending-invalidation accounting.
void RBX::RunService::addRunView(IRunView* view) {
    boost::mutex::scoped_lock lock(viewMutex);
    views[view] = true;
}

void RBX::RunService::invalidateRunViews() {
    boost::mutex::scoped_lock guard(viewMutex);
    if (invalidRunViewCount != 0) return;
    invalidRunViewCount = views.size();
    if (invalidRunViewCount > 0) {
        for (std::map<IRunView*, bool>::iterator it = views.begin(); it != views.end(); ++it) {
            it->first->InvalidateRunView();
            it->second = false;
        }
        runViewsDoneCondition.notify_all();
    }
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class std::map<RBX::IRunView *,bool,std::less<RBX::IRunView *>,std::allocator<std::pair<RBX::IRunView * const,bool> > >;

namespace RBX {
void RunService::runViewValid(IRunView* view)
{
	boost::mutex::scoped_lock lock(viewMutex);
	if (invalidRunViewCount == 0)
		return;
	std::map<IRunView*, bool>::iterator it = views.find(view);
	if (it != views.end() && !it->second)
	{
		--invalidRunViewCount;
		it->second = true;
	}
	if (invalidRunViewCount == 0)
		runViewsDoneCondition.notify_all();
}
}

namespace RBX {
void RunService::removeRunView(RBX::IRunView* view)
{
    boost::mutex::scoped_lock lock(viewMutex);
    runViewValid(view);
    views.erase(view);
}
}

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

#include <intrin.h>

// INFERRED: boost-style sp_counted_base layout (vptr, use_count @+4, weak_count @+8)
struct SpCountedBase {
    virtual void dispose() = 0;   // vtable slot 1 (+4)
    virtual void destroy() = 0;   // vtable slot 2 (+8)
    volatile long use_count;
    volatile long weak_count;
};

// INFERRED: by-value shared_ptr-like parameter (px, pn); released by the callee
struct SpArg {
    void* px;
    SpCountedBase* pn;
    ~SpArg()
    {
        if (pn) {
            if (_InterlockedDecrement(&pn->use_count) == 0) {
                pn->dispose();
                if (_InterlockedDecrement(&pn->weak_count) == 0)
                    pn->destroy();
            }
        }
    }
};

namespace RBX { double getRealTime(); }

namespace G3D {
class Stopwatch {
    double data[12];   // 0x60 bytes
public:
    void tick();
    void tock();
};
}

extern bool g_flag_00946790;

extern "C" int __fastcall fn_00554880(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_00554ed0(void* self, int unusedEdx);
extern "C" int __fastcall fn_005550a0(void* self, int unusedEdx, double a1);
extern "C" int __fastcall fn_00554e10(void* self, int unusedEdx, double a1);

struct Obj_00555190 {
    char pad0[0x1c0];
    float f1c0;
    char pad1[0x1d8 - 0x1c4];
    double d1d8;
    double d1e0;
    G3D::Stopwatch watch;      // 0x1e8, size 0x60 -> next member at 0x248
    bool stop;                 // 0x248
};

extern "C" void __fastcall fn_00555190(Obj_00555190* self, int unusedEdx, SpArg arg)
{
    const double kScale = 0.5; // INFERRED: constant at 0x81e738 (value unknown)
    double a = 0.0;
    double t = RBX::getRealTime();

    for (;;) {
        if (g_flag_00946790) {
            double r = RBX::getRealTime() - self->f1c0;
            const double* p = (r > t) ? &r : &t;
            t = (double)self->f1c0 + *p;
        } else {
            t = RBX::getRealTime();
        }

        if (self->stop)
            break;

        if (arg.pn)
            _InterlockedIncrement(&arg.pn->use_count);
        fn_00554880(self, 0, (int)arg.px, (int)arg.pn);
        if (self->stop)
            break;

        fn_00554ed0(self, 0);
        if (self->stop)
            break;

        a = ((t - RBX::getRealTime()) + a) * kScale;
        fn_005550a0(self, 0, a);

        if (a > 0.0)
            fn_00554e10(self, 0, a);

        if (self->stop)
            break;

        self->watch.tock();
        self->watch.tick();
        self->d1d8 = self->d1e0;
        self->d1e0 = 0.0;
    }
}

// INFERRED: the target is the stock boost 1.34 signal2<void,float,float>::operator().
// Explicit instantiation emits it. The disassembly shows the usual call_notification,
// slot_call_iterator begin/end construction and combiner (last_value<void>) call.
#include <boost/signal.hpp>

typedef boost::function<void (float, float), std::allocator<void> > RbxFloat2Slot;

template class boost::signal2<void, float, float, boost::last_value<void>, int,
                              std::less<int>, RbxFloat2Slot>;

// 2008-06 native Reflection::BoundFuncDesc explicit instances for the RunService void(void) 0-argument descriptor
// (ctors 0041c3e0, 0058b020, 005c4f80).
// Explicit class instantiation emits the constructor, execute and call members; no hand-written bodies.

using namespace RBX;
using namespace RBX::Reflection;

template class BoundFuncDesc<RunService, void(void), 0>;

namespace RBX {
template<>
const Name& FactoryProduct<RunService, Instance, sRunService>::getClassName() const {
    return Name::declare<sRunService>();
}
}

// 00458590 ??$create@VProperties@Metadata@Reflection@RBX@@@?$Creatable@VInstance@RBX@@@RBX@@SA?AV?$shared_ptr@VProperties@Metadata@: explicit template instantiation (template_instances.py, byte-proved standalone)

template boost::shared_ptr<RBX::Reflection::Metadata::Properties> RBX::Creatable<RBX::Instance>::create<RBX::Reflection::Metadata::Properties>();

// 004b4170: explicit instantiation of the class the body at 004b4170 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "v8tree/Instance.h"

template class RBX::Reflection::BoundFuncDesc<class RBX::Network::Replicator,class boost::shared_ptr<class RBX::Instance> __cdecl(void),0>;
