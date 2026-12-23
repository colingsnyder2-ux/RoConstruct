// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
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
