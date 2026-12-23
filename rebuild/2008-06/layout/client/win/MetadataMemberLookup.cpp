// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "reflection/Metadata.h"
#include "reflection/object.h"
#include "reflection/property.h"
#include "reflection/function.h"
#include "reflection/signal.h"

namespace RBX
{
	namespace Reflection
	{
		namespace Metadata
		{
			// The null check inside the helper is what keeps the caller's own test from being threaded.
			static __forceinline Instance* childOf(Instance* parent, const std::string& name)
			{
				if (parent)
					return parent->findFirstChildByName(name);
				return NULL;
			}

			RBX::Reflection::Metadata::Member* Reflection::lookup(
			    const RBX::Reflection::PropertyDescriptor& descriptor) const
			{
				Instance* item = classes ? childOf(classes, descriptor.owner.name.name) : NULL;
				if (item)
				{
					RBX::Reflection::Metadata::Properties* members =
					    item->findFirstChildOfType<RBX::Reflection::Metadata::Properties>();
					if (members)
						return static_cast<RBX::Reflection::Metadata::Member*>(childOf(members, descriptor.name.name));
				}
				return NULL;
			}

			RBX::Reflection::Metadata::Member* Reflection::lookup(
			    const RBX::Reflection::FunctionDescriptor& descriptor) const
			{
				Instance* item = classes ? childOf(classes, descriptor.owner.name.name) : NULL;
				if (item)
				{
					RBX::Reflection::Metadata::Functions* members =
					    item->findFirstChildOfType<RBX::Reflection::Metadata::Functions>();
					if (members)
						return static_cast<RBX::Reflection::Metadata::Member*>(childOf(members, descriptor.name.name));
				}
				return NULL;
			}

			RBX::Reflection::Metadata::Member* Reflection::lookup(
			    const RBX::Reflection::SignalDescriptor& descriptor) const
			{
				Instance* item = classes ? childOf(classes, descriptor.owner.name.name) : NULL;
				if (item)
				{
					RBX::Reflection::Metadata::Events* members =
					    item->findFirstChildOfType<RBX::Reflection::Metadata::Events>();
					if (members)
						return static_cast<RBX::Reflection::Metadata::Member*>(childOf(members, descriptor.name.name));
				}
				return NULL;
			}

		}
	}
}
