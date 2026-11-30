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

// 2008-06 native ATL creators of the aggregatable CLuaFunction COM object (inactive; flags and include profile from
// LuaFunctionCreator2008.cpp, which holds CComCreator<CComObject<CLuaFunction>>::CreateInstance 004186d0).
//   * 004191d0 (registry placeholder func_004191d0, 193 B, ret 0xc): ATL CComCreator<CComAggObject<CLuaFunction>>::
//     CreateInstance: E_POINTER (0x80004003) for a null ppv, new 0x44 inside try/catch(...) (funclet 0041926b), the
//     CComAggObject<CLuaFunction> constructor 00418800 (vtable 0080ec9c, RTTI .?AV?$CComAggObject@VCLuaFunction@@@ATL@@),
//     then vtable slot 0 (_AtlInitialConstruct / FinalConstruct path inlined as in atlcom.h) and Release (slot 3, push 1:
//     the deleting destructor) on failure.
//   * 00419ac0 (registry placeholder func_00419ac0, 26 B): CComCreator2<CComCreator<CComObject<CLuaFunction>>,
//     CComCreator<CComAggObject<CLuaFunction>>>::CreateInstance, tail-jumping to 004186d0 for a null outer unknown
//     and to 004191d0 otherwise.
#include <afxwin.h>
#include "LuaFunctionCom2008.h"

template HRESULT WINAPI ATL::CComCreator<ATL::CComAggObject<CLuaFunction> >::CreateInstance(void*, REFIID, LPVOID*);
template HRESULT WINAPI ATL::CComCreator2<ATL::CComCreator<ATL::CComObject<CLuaFunction> >, ATL::CComCreator<ATL::CComAggObject<CLuaFunction> > >::CreateInstance(void*, REFIID, LPVOID*);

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
#include "util/RunStateOwner.h"
#include "reflection/function.h"
#include "util/Object.h"

template class RBX::Reflection::BoundFuncDesc<RBX::RunService,void __cdecl(void),0>;
