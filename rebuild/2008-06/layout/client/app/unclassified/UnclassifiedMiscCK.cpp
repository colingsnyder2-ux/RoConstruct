// 004b40a0: explicit instantiation of the class the body at 004b40a0 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "Replicator.h"

template class RBX::Reflection::BoundFuncDesc<class RBX::Network::Replicator,void __cdecl(void),0>;

#include <boost/thread/mutex.hpp>
#include <boost/thread/condition.hpp>
#include <boost/thread/xtime.hpp>

// INFERRED: the owning class is unknown, so the object is taken as a raw pointer.
// Layout from the disassembly: boost::mutex at +0x240, boost::condition at +0x264.
// INFERRED: the function is a thiscall taking a double timeout, with void return.
extern "C" void __fastcall fn_00554e10(char* self, int unusedEdx, double seconds)
{
    // clamp the timeout to >= 0
    double zero = 0.0;
    const double& t = (zero > seconds) ? zero : seconds;
    seconds = t;

    boost::xtime xt;
    boost::xtime_get(&xt, 1);
    // INFERRED: the scale is 1e9 (nanoseconds); it is added to the nsec field only, as in the disassembly.
    xt.nsec += (int)(seconds * 1000000000.0);

    boost::mutex::scoped_lock lock(*(boost::mutex*)(self + 0x240));
    ((boost::condition*)(self + 0x264))->timed_wait(lock, xt);
}

#include <set>

// Boost mutex lock helpers (private members called directly in the original).
extern "C" void __fastcall fn_00594ce0(void* mtx, int unusedEdx); // boost::mutex::do_lock
extern "C" void __fastcall fn_00594d00(void* mtx, int unusedEdx); // boost::mutex::do_unlock

// INFERRED: listener objects with a vtable; slot 1 takes a double.
struct StepListener
{
    virtual void slot0();
    virtual void step(double t);
};

// INFERRED: layout of the owning object; only the touched members are modelled.
struct StepOwner
{
    char pad0[0x280];
    char mutex[8];                       // boost::mutex at +0x280
    std::set<StepListener*> listeners;   // container at +0x288
};

namespace {
struct ScopedLock
{
    void* m;
    explicit ScopedLock(void* mtx) : m(mtx) { fn_00594ce0(m, 0); }
    ~ScopedLock() { fn_00594d00(m, 0); }
};
}

extern "C" void __fastcall fn_005550a0(StepOwner* self, int unusedEdx, double t)
{
    ScopedLock lock(self->mutex);
    for (std::set<StepListener*>::const_iterator it = self->listeners.begin();
         it != self->listeners.end(); ++it)
    {
        (*it)->step(t);
    }
}

// INFERRED: no class header was supplied, so the function is declared on a raw `self` pointer
// with the member offsets taken from the disassembly. Callees use the fn_<addr> convention.

struct Heartbeat {
    float time; // INFERRED: first pushed-last value = accumulated time
    float step; // INFERRED: second value = the incoming step argument
};

// Notifier<RunService, Heartbeat>::raise (this = self + 0x150)
extern "C" void __fastcall fn_005549e0(void* notifier, int unusedEdx, Heartbeat hb);
// SignalDescriptor::findSignalInstance (this = descriptor at 0x973bb8, arg = signal source at self + 0x14)
extern "C" void* __fastcall fn_0056b620(void* descriptor, int unusedEdx, const void* source);
// signal2<void, float, float>::operator() (this = signalInstance + 0x10)
// INFERRED: the first stack argument is a pointer to the caller's step argument (edx also holds it).
extern "C" void __fastcall fn_00556eb0(void* signal, int unusedEdx, const float* p, float a, float b);

extern "C" void __fastcall fn_005571b0(char* self, int unusedEdx, float step)
{
    double& total = *(double*)(self + 0x1b8);
    total += step;

    Heartbeat hb;
    hb.time = (float)total;
    hb.step = step;
    fn_005549e0(self + 0x150, 0, hb);

    void* inst = fn_0056b620((void*)0x973bb8, 0, self + 0x14);
    if (inst)
        fn_00556eb0((char*)inst + 0x10, 0, &step, step, step);
}

// 00557330 boost::call_once (boost 1.34 win32 once, named-mutex variant)
#include <windows.h>
#include <sstream>

namespace boost {

// INFERRED: signature from mangled name ?call_once@boost@@YAXP6AXXZAAJ@Z
void call_once(void (__cdecl* func)(void), long& flag)
{
    if (InterlockedCompareExchange(&flag, 1, 1) == 0) {
        std::ostringstream strm;
        strm << "2AC1A572DB6944B0A65C38C4140AF2F4" << std::hex << GetCurrentProcessId() << (const void*)&flag;
        HANDLE mutex = CreateMutexA(0, 0, strm.str().c_str());
        WaitForSingleObject(mutex, INFINITE);
        try {
            if (InterlockedCompareExchange(&flag, 1, 1) == 0) {
                func();
                InterlockedExchange(&flag, 1);
            }
        } catch (...) {
            ReleaseMutex(mutex);
            CloseHandle(mutex);
            throw;
        }
        ReleaseMutex(mutex);
        CloseHandle(mutex);
    }
}

}
