// =============================================================================
// Instance__InstanceSetParent2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/Instance__InstanceSetParent2008.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "v8tree/Instance.h"
#include "v8tree/PropertyChanged.h"
#include "v8tree/InstanceEvents.h"
#include <G3D/format.h>
#include <algorithm>
#include <stdexcept>

namespace RBX
{
	// ChildRemoved payload as the other native headers declare it (an aggregate holding the child); built from the instance here.
	struct ChildRemoved
	{
		boost::shared_ptr<Instance> child;
		ChildRemoved(Instance* value) : child(shared_from(value)) {}
	};

	void Instance::setParent(Instance* newParent)
	{
		Instance* const currentParent = parent;
		if (newParent == currentParent)
			return;

		if (newParent == this)
		{
			const std::string message = G3D::format("Attempt to set %s as its own parent", getFullName().c_str());
			throw std::runtime_error(message);
		}
		if (isAncestorOf(newParent))
		{
			const std::string message = G3D::format("Attempt to set parent of %s to %s results in circular reference",
				getFullName().c_str(), newParent->getFullName().c_str());
			throw std::runtime_error(message);
		}

		boost::shared_ptr<Instance> oldParent = shared_from(currentParent);
		boost::shared_ptr<Instance> self = this->shared_from_this();

		if (oldParent)
		{
			if (!oldParent->contains(newParent))
				signalDescendentRemoving(self, oldParent.get(), newParent);

			oldParent->onChildRemoving(this);

			boost::shared_ptr<std::vector<boost::shared_ptr<Instance> > >& c = oldParent->children.write();
			c->erase(std::find(c->begin(), c->end(), self));

			if (c->empty())
				oldParent->children.reset();

			parent = NULL;

			event_childRemoved.fire(oldParent.get(), self);
			oldParent->Notifier<Instance, ChildRemoved>::raise(ChildRemoved(this));

			oldParent->onChildRemoved(this);

			if (oldParent->numChildren() == 0)
				oldParent->onLastChildRemoved();
		}

		if (newParent)
			newParent->children.write()->push_back(self);

		parent = newParent;

		if (newParent)
		{
			newParent->onChildAdded(this);

			if (!newParent->contains(oldParent.get()))
				signalDescendentAdded(this, newParent, oldParent.get());

			newParent->Notifier<Instance, ChildAdded>::raise(ChildAdded(this));
			event_childAdded.fire(newParent, self);
		}

		onAncestorChanged(AncestorChanged(this, oldParent.get(), newParent));
		raisePropertyChanged(propParent);
	}
}
