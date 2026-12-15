// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 2008-06 native Instance::predelete() 0055b060 (private; static wrapper 0055b770 is in InstanceReadChild.cpp).
// Skeleton: donor tools/openrbx v8tree/Instance.cpp:518 (read for evidence), event order as InstanceSetParent2008.cpp.
#include "v8tree/Instance.h"
#include "v8tree/PropertyChanged.h"
#include "v8tree/InstanceEvents.h"
#include <algorithm>

namespace RBX
{
	struct ChildRemoved
	{
		boost::shared_ptr<Instance> child;
		ChildRemoved(Instance* value) : child(shared_from(value)) {}
	};

		void Instance::predelete()
	{
		while (children)
		{
			boost::shared_ptr<Instance> child;
			{
				boost::shared_ptr<std::vector<boost::shared_ptr<Instance> > > c = children.write();
				child = c->back();

				signalDescendentRemoving(child, this, NULL);
				onChildRemoving(child.get());
				child->parent = NULL;

				c->pop_back();
				if (c->size() == 0)
					children.reset();
			}

			event_childRemoved.fire(this, child);
			Notifier<Instance, ChildRemoved>::raise(ChildRemoved(child.get()));

			child->onAncestorChanged(AncestorChanged(child.get(), this, NULL));
			child->raisePropertyChanged(propParent);
		}
	}
























}
