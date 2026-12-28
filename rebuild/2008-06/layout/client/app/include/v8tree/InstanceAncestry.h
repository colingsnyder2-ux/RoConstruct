// InstanceAncestry.h
// Ancestor and parenting tests of Instance. Shipped callers contain the first level of the recursion, so the bodies were in a header.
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
		const Instance* p = descendent->parent;
		if (p == this)
			return true;
		return isAncestorOf(p);
	}

	// Returns true if the child may be parented here: no cycle, and either side accepts.
	// INFERRED: inline, because the shipped copy (0041f340) sits among the document commands and calls contains(), which
	// the compiler inlines when both bodies are in Instance.cpp.
	inline bool Instance::canAddChild(const Instance* child) const
	{
		if (child->contains(this))
			return false;
		if (child->parent == this)
			return false;
		if (askAddChild(child))
			return true;
		if (child->askSetParent(this))
			return true;
		return false;
	}

	// Returns true if this instance may move under the given parent; no parent is always allowed.
	inline bool Instance::canSetParent(const Instance* newParent) const
	{
		return !newParent || newParent->canAddChild(this);
	}
}
