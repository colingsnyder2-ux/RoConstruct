// InstanceGuidRegistry.h
// Shared declarations of InstanceGuidRegistry.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <boost/thread/once.hpp>
namespace RBX
{
	struct GuidRegistry;
	extern GuidRegistry* guidRegistry;
	extern boost::once_flag guidRegistryInitialized;
	void initializeGuidRegistry();
}
