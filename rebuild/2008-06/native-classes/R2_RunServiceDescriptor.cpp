// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/_scratch_q3 /I{headers}
// R2: Described<RunService, sRunService, FactoryProduct<RunService, Instance, sRunService>>::classDescriptor() 00556430 (same shape as Z3_CameraDescriptor.cpp).
#include "util/RunStateOwner.h"
#include "reflection/reflection.h"
namespace RBX {
static Reflection::BoundFuncDesc<RunService, void(), 0> runFunction(&RunService::run, "Run", Reflection::FunctionDescriptor::NeedTrustedCaller);
static Reflection::BoundFuncDesc<RunService, void(), 0> pauseFunction(&RunService::pause, "Pause", Reflection::FunctionDescriptor::NeedTrustedCaller);
static Reflection::BoundFuncDesc<RunService, void(), 0> resetFunction(&RunService::reset, "Reset", Reflection::FunctionDescriptor::NeedTrustedCaller);
// INFERRED: 0x7f2830 is the RunStateOwner.cpp initializer of the single exported RunService::event_Heartbeat (object 00973b40, ctor 00556960,
// signal1<void(float)>). Defined here, beside event_Stepped and the real RunService::classDescriptor, so raiseHeartbeat (Q3_RaiseHeartbeat.obj)
// fires the same object Lua connects to. The file-local copy in UnclassifiedMiscCB.cpp was removed. _scratch_q3 header declares the member.
Reflection::SignalDesc<RunService, void(float)> RunService::event_Heartbeat("Heartbeat", "interval");
Reflection::SignalDesc<RunService, void(float, float)> RunService::event_Stepped("Stepped", "time", "step");
namespace Reflection {
template ClassDescriptor& Described<RunService, sRunService, FactoryProduct<RunService, Instance, sRunService> >::classDescriptor();
} }
