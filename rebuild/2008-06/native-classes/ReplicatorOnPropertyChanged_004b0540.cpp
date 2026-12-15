// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/mark-outofline /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
#undef _RELEASEASSERT // the release binary has no RBXASSERT(descriptor->isMemberOf) code here
// 2008-06 native RBX::Network::Replicator::onPropertyChanged 004b0540 (inactive; unit Network/Replicator.cpp).
// Shape after the donor tools/rbxgs Client/Network/Replicator.cpp; 2008 differences read from the binary: the
// Instance::propParent test (00973d34) comes first and calls onParentChanged 004b01e0, only other descriptors are
// filtered by canStreamWrite (descriptor +0x10 bit 1); ChangePropertyItem is pushed front (004af080 path) when the
// NEAR MISS (parked after 3 hypotheses): best 652 of 690 bytes (early return form; the nested donor form is 594 B,
// donor Property== call form 705 B). Residuals: the target expands the by-value shared_ptr copy for onParentChanged
// inline (lock xadd) where this compile calls the out-of-line copy 004116f0, and it duplicates the release+epilogue on the
// removingInstance early-exit path (mine jumps to the shared tail). Mark ctor/dtor out of line via mark-outofline.
// instance is a descendent (00422ae0) of the target player's character (Player +0x170), else back (004af040).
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
