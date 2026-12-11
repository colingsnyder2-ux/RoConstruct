// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
#include "util/NativeContentProvider.h"   // first: renames the donor util/ContentProvider.h class (PlayerCharacter.cpp pattern)
#include <boost/cast.hpp>
#include "reflection/reflection.h"
#include "v8tree/Instance.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/Camera.h"
#include "v8datamodel/JointInstance.h"
#include "v8datamodel/Mouse.h"
#include "humanoid/Humanoid.h"
#include "Network/Player.h"
#include "Network/Players.h"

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

		// 0049ab10: vtable 0082288c slot 13 (RTTI RefPropDescriptor<Network::Players, Network::Player>, Players::propLocalPlayer
		// 00970388); polymorphic_cast<Player*> 00492a90 (__RTDynamicCast to .?AVPlayer@Network@RBX@@ 00937460).
		template void RefPropDescriptor<Network::Players, Network::Player>::setRefValue(DescribedBase*, DescribedBase*) const;

		// 00491720: vtable 00821b50 slot 13 (RTTI RefPropDescriptor<Network::Player, ModelInstance>, Player prop_Character
		// 0096fe70); polymorphic_cast<ModelInstance*> 004914f0.
		template void RefPropDescriptor<Network::Player, ModelInstance>::setRefValue(DescribedBase*, DescribedBase*) const;

}
}
