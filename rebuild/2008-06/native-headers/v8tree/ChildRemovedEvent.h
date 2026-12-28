#pragma once
// ChildRemoved: the event raised when an instance loses a child. Include after v8tree/Instance.h.
namespace RBX
{
	struct ChildRemoved
	{
		boost::shared_ptr<Instance> child;

		ChildRemoved(Instance* value) : child(shared_from(value)) {}
	};
}
