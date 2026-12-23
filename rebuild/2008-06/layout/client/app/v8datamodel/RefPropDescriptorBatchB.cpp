// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "reflection/reflection.h"
#include "v8tree/Instance.h"
#include "util/Handle.h"
#include "v8datamodel/JointInstance.h"
#include "v8datamodel/Camera.h"
#include "humanoid/Humanoid2008.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/Mouse.h"
#include "v8datamodel/Value.h"
#include "Network/Player.h"
#include "Network/Players.h"
#include "v8datamodel/Feature.h"
#include "v8datamodel/Rocket.h"
#include "v8datamodel/Workspace.h"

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
