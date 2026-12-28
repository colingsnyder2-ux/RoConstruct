#pragma once
// The process-wide instance GUID registry and its one-time setup (Instance.cpp).
#include <boost/thread/once.hpp>
namespace RBX
{
	struct GuidRegistry;
	extern GuidRegistry* guidRegistry;
	extern boost::once_flag guidRegistryInitialized;
	void initializeGuidRegistry();
}
