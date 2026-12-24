// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "reflection/reflection.h"
#include "v8tree/Instance.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/Camera.h"
#include "humanoid/Humanoid2008.h"
#include "Network/Player.h"
#include "Network/Players.h"
#include "util/Object.h"
#include <boost/cast.hpp>
#include "v8datamodel/JointInstance.h"
#include "v8datamodel/Mouse.h"

namespace RBX
{
	namespace Reflection
	{
		template<typename Class, typename ReturnType>
		bool RefPropDescriptor<Class, ReturnType>::isWriteOnly() const
		{
			return getset->isWriteOnly();
		}

		template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::getVariant(const DescribedBase* instance, Value& value) const
		{
			boost::shared_ptr<DescribedBase> sp = shared_from(getset->getValue(instance));
			value = sp;
		}

		template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::setVariant(DescribedBase* instance, const Value& value) const
		{
			boost::shared_ptr<DescribedBase> sp = value.cast<boost::shared_ptr<DescribedBase> >();
			setRefValue(instance, sp.get());
		}

#define STG3_INST(X, Y)                                                                                                \
	template bool RefPropDescriptor<X, Y>::isWriteOnly() const;                                                        \
	template void RefPropDescriptor<X, Y>::getVariant(const DescribedBase*, Value&) const;                             \
	template void RefPropDescriptor<X, Y>::setVariant(DescribedBase*, const Value&) const;

		STG3_INST(Humanoid, PartInstance)
		STG3_INST(Camera, Instance)
		STG3_INST(Network::Players, Network::Player)
		STG3_INST(Network::Player, ModelInstance)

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

	}
}

namespace RBX
{
	namespace Reflection
	{

		template bool RefPropDescriptor<JointInstance, PartInstance>::isWriteOnly() const;
		template void RefPropDescriptor<JointInstance, PartInstance>::getVariant(const DescribedBase*, Value&) const;
		template void RefPropDescriptor<JointInstance, PartInstance>::setVariant(DescribedBase*, const Value&) const;

	}
}
