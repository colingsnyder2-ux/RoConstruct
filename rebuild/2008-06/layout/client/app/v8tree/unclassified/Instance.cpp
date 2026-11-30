// 2008-06 native RBX::Instance::findChildIndex 00558ac0 (inactive). Called on the parent by LocalBackpackItem::render2d
// 005fb900 and BackpackItem render 005d05d0: the index of `child` in the children vector (+0x108), found by comparing
// shared_ptr<Instance> (the child's shared_from_this, enable_shared_from_this base +0xe4).
#include "v8tree/Instance.h"
#include <algorithm>

namespace RBX
{
	int Instance::findChildIndex(const Instance* child) const
	{
		const std::vector<boost::shared_ptr<Instance> >& all = *children;
		std::vector<boost::shared_ptr<Instance> >::const_iterator it = std::find(all.begin(), all.end(), const_cast<Instance*>(child)->shared_from_this());
		return it - all.begin();
	}
}

// 2008-06 native (inactive): Instance::isAncestorOf 004c9c50, signalDescendentAdded 00558220 and signalDescendentRemoving
// 00558370. Same shape as the 2007 donor Instance.cpp:343/364 (read for evidence only): walk from the new/old parent up to the
// first ancestor that is also an ancestor of the other parent, notifying each, then recurse into the children.

namespace RBX
{
	bool Instance::isAncestorOf(const Instance* descendent) const
	{
		if (descendent)
		{
			do
			{
				descendent = descendent->parent;
				if (descendent == this)
					return true;
			} while (descendent);
		}
		return false;
	}

	void Instance::signalDescendentAdded(Instance* instance, Instance* beginParent, Instance* oldParent)
	{
		for (Instance* p = beginParent; p != NULL; p = p->parent)
		{
			if (p == oldParent || p->isAncestorOf(oldParent))
				break;
			p->onDescendentAdded(instance);
		}

		boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > c = instance->children.read();
		if (c)
		{
			for (std::vector<boost::shared_ptr<Instance> >::const_iterator iter = c->begin(); iter != c->end(); iter++)
				signalDescendentAdded((*iter).get(), beginParent, oldParent);
		}
	}

	void Instance::signalDescendentRemoving(const boost::shared_ptr<Instance>& instance, Instance* beginParent, Instance* newParent)
	{
		for (Instance* p = beginParent; p != NULL; p = p->parent)
		{
			if (p == newParent || p->isAncestorOf(newParent))
				break;
			p->onDescendentRemoving(instance);
		}

		boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > c = instance->children.read();
		if (c)
		{
			for (std::vector<boost::shared_ptr<Instance> >::const_iterator iter = c->begin(); iter != c->end(); iter++)
				signalDescendentRemoving(*iter, beginParent, newParent);
		}
	}
}
