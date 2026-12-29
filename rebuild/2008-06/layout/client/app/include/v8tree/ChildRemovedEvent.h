// ChildRemovedEvent.h
// Declares ChildRemoved.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#ifndef RBX_CHILD_REMOVED_DEFINED
#define RBX_CHILD_REMOVED_DEFINED
namespace RBX
{
	struct ChildRemoved
	{
		boost::shared_ptr<Instance> child;

		ChildRemoved(Instance* value) : child(shared_from(value)) {}
	};
}
#endif
