// InstanceEvents.h
// Declares ChildAdded, ChildRemoved, DescendantAdded, and DescendantRemoving events.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "v8tree/Instance.h"

namespace RBX {
struct ChildAdded {
    boost::shared_ptr<Instance> child;
    ChildAdded(Instance* value) : child(shared_from(value)) {}
#ifndef ROC_CHILDADDED_IMPLICIT_COPY // Instance.cpp: raise() 005584c0 inlines the compiler's own copy
    ChildAdded(const ChildAdded&); // 004116f0
#endif
};
struct DescendantAdded {
    const boost::shared_ptr<Instance> instance;
    const boost::shared_ptr<Instance> parent;
    DescendantAdded(Instance* value, Instance* owner)
        : instance(shared_from(value)), parent(shared_from(owner)) {}
};

	struct ChildRemoved
	{
		boost::shared_ptr<Instance> child;

		ChildRemoved(Instance* value) : child(shared_from(value)) {}
#ifndef ROC_CHILDADDED_IMPLICIT_COPY
		ChildRemoved(const ChildRemoved&); // 004116f0
#endif
	};

struct DescendantRemoving {
    const boost::shared_ptr<Instance> instance;
    const boost::shared_ptr<Instance> parent;
    DescendantRemoving(const boost::shared_ptr<Instance>& value, const boost::shared_ptr<Instance>& owner)
        : instance(value), parent(owner) {}
};
}
