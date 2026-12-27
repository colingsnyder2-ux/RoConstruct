// Handle.cpp
// Handle that holds a shared reference to an Instance, with ordering and empty tests.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8tree/Instance.h"

namespace RBX
{
	InstanceHandle::InstanceHandle(Instance* target) : target(shared_from(target)) {}

	void InstanceHandle::linkTo(boost::shared_ptr<Instance> target)
	{
		this->target = target;
	}

	bool InstanceHandle::operatorLess(const InstanceHandle& other) const
	{
		return this->target < other.target;
	}

	bool InstanceHandle::empty() const
	{
		return !target;
	}
}
