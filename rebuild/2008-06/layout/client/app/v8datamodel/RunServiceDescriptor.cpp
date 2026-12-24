// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/RunStateOwner.h"
#include "reflection/reflection.h"

namespace RBX
{
	static Reflection::BoundFuncDesc<RunService, void(), 0> runFunction(
	    &RunService::run, "Run", Reflection::FunctionDescriptor::NeedTrustedCaller);
	static Reflection::BoundFuncDesc<RunService, void(), 0> pauseFunction(
	    &RunService::pause, "Pause", Reflection::FunctionDescriptor::NeedTrustedCaller);
	static Reflection::BoundFuncDesc<RunService, void(), 0> resetFunction(
	    &RunService::reset, "Reset", Reflection::FunctionDescriptor::NeedTrustedCaller);
	// INFERRED: 0x7f2830 is the RunStateOwner.cpp initializer of the single exported RunService::event_Heartbeat (object 00973b40, ctor 00556960,
	Reflection::SignalDesc<RunService, void(float)> RunService::event_Heartbeat("Heartbeat", "interval");
	Reflection::SignalDesc<RunService, void(float, float)> RunService::event_Stepped("Stepped", "time", "step");

	namespace Reflection
	{
		template ClassDescriptor& Described<RunService, sRunService,
		    FactoryProduct<RunService, Instance, sRunService> >::classDescriptor();
	}
}
