// Browser-only: the recovered source set has no unit for the out-of-line
// InstanceHandle constructor (native 00594e00) even though util/Handle.h
// declares it. XmlNameValuePair::setValue(InstanceHandle) needs it when a
// RefPropDescriptor writes a referent.
//
// The handle owns a shared_ptr, so use the instance's shared_from_this() to get
// the same control block the rest of the engine uses; a null target stays empty.
#include "util/Handle.h"
#include "v8tree/Instance.h"

namespace RBX
{
	InstanceHandle::InstanceHandle(Instance* target)
		: target(target ? target->shared_from_this() : boost::shared_ptr<Instance>())
	{
	}

	InstanceHandle::InstanceHandle(boost::shared_ptr<Instance> target)
		: target(target)
	{
	}

	bool InstanceHandle::operatorLess(const InstanceHandle& other) const
	{
		return target < other.target;
	}

	// Recovered 2008 body from ViewRenderLeftovers.cpp (0x004dc3d0).
	bool InstanceHandle::empty() const
	{
		return !target;
	}
}
