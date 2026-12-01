// =============================================================================
// replicator.changepropertyitem__ReplicatorOnPropertyChanged_004b0540.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/replicator.changepropertyitem__ReplicatorOnPropertyChanged_004b0540.cpp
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

#undef _RELEASEASSERT // the release binary has no RBXASSERT(descriptor->isMemberOf) code here
#define NATIVE_REPLICATOR_NO_STATS_ITEM
#include "Network/Replicator2008.h"
#include "Network/Player.h"
#include "Network/Players.h"
#include "util/Profiling.h"
#include "v8datamodel/ModelInstance.h"
#include "reflection/property.h"

namespace RBX
{
	namespace Network
	{
		void Replicator::onPropertyChanged(boost::shared_ptr<Instance> instance, const Reflection::PropertyDescriptor* descriptor)
		{
			Profiling::Mark mark(*profileReplication, false);
			Profiling::Mark mark2(*profileDataListening, false);

			if (instance.get() == removingInstance)
				return;

			{
				bool isDeserializeProperty = false;

				// INFERRED: Property::operator== is inline in the 2008 build (descriptor, then instance compare); the native
				// property.h declares it out of line, so the two compares are spelled here.
				if (deserializeProperty)
				{
					Reflection::DescribedBase* object = instance.get();
					if (descriptor == &deserializeProperty->getDescriptor() && object == deserializeProperty->getInstance())
						isDeserializeProperty = true;
				}

				if (!isDeserializeProperty && !isSerializePending(instance.get()))
				{
					if (descriptor == &Instance::propParent)
					{
						onParentChanged(instance);
					}
					else if (descriptor->canStreamWrite())
					{
						Player* targetPlayer = findTargetPlayer();

						if (targetPlayer && targetPlayer->getCharacter() && instance->isDescendentOf(targetPlayer->getCharacter()))
							pendingItems.push_front(boost::shared_ptr<Item>(new ChangePropertyItem(*this, instance, *descriptor)));
						else
							pendingItems.push_back(boost::shared_ptr<Item>(new ChangePropertyItem(*this, instance, *descriptor)));
					}
				}
			}
		}
	}
}
