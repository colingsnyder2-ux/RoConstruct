// InstanceAncestry.h
// Ancestor tests of Instance. Shipped callers contain the first level of the recursion, so the bodies were in a header.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "v8tree/Instance.h"

namespace RBX
{
	// Returns true if the given instance is above this one in the tree.
	inline bool Instance::isDescendentOf(const Instance* ancestor) const
	{
		if (ancestor == parent)
			return true;
		if (parent)
			return parent->isDescendentOf(ancestor);
		return false;
	}

	// Returns true if this instance is above the given one in the tree.
	inline bool Instance::isAncestorOf(const Instance* descendent) const
	{
		if (!descendent)
			return false;
		if (descendent->parent == this)
			return true;
		return isAncestorOf(descendent->parent);
	}
}
