// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "humanoid/Humanoid2008.h"
#include "v8datamodel/Mouse.h"
#include "v8datamodel/Value.h"
#include "Network/Players.h"
#include "v8datamodel/Feature.h"
#include "v8datamodel/Rocket.h"
#include "v8datamodel/Workspace.h"
#include <boost/cast.hpp>
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/ModelInstance.h"

namespace RBX
{
	namespace Reflection
	{
		template<typename Class, typename ReturnType>
		ReturnType* RefPropDescriptor<Class, ReturnType>::getValue(const DescribedBase* object) const
		{
			return getset->getValue(object);
		}

		template<typename Class, typename ReturnType>
		DescribedBase* RefPropDescriptor<Class, ReturnType>::getRefValue(const DescribedBase* object) const
		{
			return getValue(object);
		}

		template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::assignIDREF(
		    DescribedBase* instance, const InstanceHandle& handle) const
		{
			boost::shared_ptr<Instance> target = handle.getTarget();
			// INFERRED: static_cast (no pointer adjustment, no RTTI): every instance is identical-code folded with the
			getset->setValue(instance, static_cast<ReturnType*>(target.get()));
		}

#define INSTANTIATE(C, R)                                                                                              \
	template DescribedBase* RefPropDescriptor<C, R>::getRefValue(const DescribedBase*) const;                          \
	template void RefPropDescriptor<C, R>::assignIDREF(DescribedBase*, const InstanceHandle&) const;
		INSTANTIATE(AutoJoint, PartInstance)
		INSTANTIATE(Camera, Instance)
		INSTANTIATE(Humanoid, PartInstance)
		INSTANTIATE(ModelInstance, PartInstance)
		INSTANTIATE(Mouse, PartInstance)
		INSTANTIATE(ObjectValue, Instance)
		INSTANTIATE(Network::Player, ModelInstance)
		INSTANTIATE(Network::Players, Network::Player)
		INSTANTIATE(Rocket, PartInstance)
		INSTANTIATE(VelocityMotor, Hole)
		INSTANTIATE(Workspace, Camera)
#undef INSTANTIATE
	}
}

namespace RBX
{
	namespace Reflection
	{
		template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::setValue(DescribedBase* object, ReturnType* value) const
		{
			getset->setValue(object, value);
		}

		template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::setRefValue(DescribedBase* object, DescribedBase* value) const
		{
			ReturnType* typed = value ? boost::polymorphic_cast<ReturnType*>(value) : NULL;
			setValue(object, typed);
		}

		template void RefPropDescriptor<Humanoid, PartInstance>::setRefValue(DescribedBase*, DescribedBase*) const;
		template void RefPropDescriptor<Camera, Instance>::setRefValue(DescribedBase*, DescribedBase*) const;
		template void RefPropDescriptor<JointInstance, PartInstance>::setRefValue(DescribedBase*, DescribedBase*) const;
		template void RefPropDescriptor<ModelInstance, PartInstance>::setRefValue(DescribedBase*, DescribedBase*) const;
		template void RefPropDescriptor<Instance, Instance>::setRefValue(DescribedBase*, DescribedBase*) const;
		template void RefPropDescriptor<Mouse, PartInstance>::setRefValue(DescribedBase*, DescribedBase*) const;
		template void RefPropDescriptor<Network::Players, Network::Player>::setRefValue(
		    DescribedBase*, DescribedBase*) const;
		template void RefPropDescriptor<Network::Player, ModelInstance>::setRefValue(
		    DescribedBase*, DescribedBase*) const;
	}
}
