// Browser-only instantiations for RefPropDescriptor specializations that the
// recovered units construct but never define a key virtual for. Without them the
// link reports equalValues / isReadOnly / readValue / writeValue undefined for
// each specialization, because the key function (isReadOnly) lives in no TU.
//
// Bodies are the recovered out-of-class definitions from
// native-classes/RefPropDescriptorMembers.cpp and RefPropDescriptorRefIO.cpp.
// writeValue calls XmlNameValuePair::setValue(InstanceHandle) directly instead
// of the native build's Local_RefIO_Handle reinterpret_cast (that alias only
// exists to reproduce original code generation on MSVC).
#include "v8datamodel/MergeBinder2008.h"
#include "v8tree/Instance.h"
#include "util/Name.h"
#include "v8xml/XmlElement.h"
#include "v8datamodel/Camera.h"
#include "humanoid/Humanoid.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/JointInstance.h"
#include "v8datamodel/Rocket.h"
#include "v8datamodel/Mouse.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Value.h"
#include "v8datamodel/Feature.h"
#include "Network/Players.h"

namespace RBX
{
	namespace Reflection
	{
		template<typename Class, typename ReturnType>
		ReturnType* RefPropDescriptor<Class, ReturnType>::getValue(const DescribedBase* instance) const
		{
			return getset->getValue(instance);
		}

		template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::setValue(DescribedBase* instance, ReturnType* value) const
		{
			getset->setValue(instance, value);
		}

		template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::setRefValue(DescribedBase* instance, DescribedBase* value) const
		{
			setValue(instance, dynamic_cast<ReturnType*>(value));
		}

		template<typename Class, typename ReturnType>
		DescribedBase* RefPropDescriptor<Class, ReturnType>::getRefValue(const DescribedBase* instance) const
		{
			return getValue(instance);
		}

		template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::assignIDREF(DescribedBase* instance, const InstanceHandle& handle) const
		{
			boost::shared_ptr<Instance> target = handle.getTarget();
			getset->setValue(instance, static_cast<ReturnType*>(target.get()));
		}

		template<typename Class, typename ReturnType>
		bool RefPropDescriptor<Class, ReturnType>::isReadOnly() const
		{
			return getset->isReadOnly();
		}

		template<typename Class, typename ReturnType>
		bool RefPropDescriptor<Class, ReturnType>::equalValues(const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}

		template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			binder.announceIDREF(element, instance, this);
		}

		template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::writeValue(const DescribedBase* instance, XmlElement* element) const
		{
			element->setValue(InstanceHandle(getset->getValue(instance)));
		}

		// Referenced by v8datamodel/Camera.cpp, AppUnit5A0_2008Workspace.cpp,
		// AppUnit57C_2008ModelInstance.cpp, Humanoid2008Parts.cpp and NetworkPlayers.cpp.
		template bool RefPropDescriptor<Camera, Instance>::isReadOnly() const;
		template bool RefPropDescriptor<Camera, Instance>::equalValues(const DescribedBase*, const DescribedBase*) const;
		template void RefPropDescriptor<Camera, Instance>::readValue(DescribedBase*, const XmlElement*, IReferenceBinder&) const;
		template void RefPropDescriptor<Camera, Instance>::writeValue(const DescribedBase*, XmlElement*) const;

		template bool RefPropDescriptor<Humanoid, PartInstance>::isReadOnly() const;
		template bool RefPropDescriptor<Humanoid, PartInstance>::equalValues(const DescribedBase*, const DescribedBase*) const;
		template void RefPropDescriptor<Humanoid, PartInstance>::readValue(DescribedBase*, const XmlElement*, IReferenceBinder&) const;
		template void RefPropDescriptor<Humanoid, PartInstance>::writeValue(const DescribedBase*, XmlElement*) const;

		template bool RefPropDescriptor<Instance, Instance>::isReadOnly() const;
		template bool RefPropDescriptor<Instance, Instance>::equalValues(const DescribedBase*, const DescribedBase*) const;
		template void RefPropDescriptor<Instance, Instance>::readValue(DescribedBase*, const XmlElement*, IReferenceBinder&) const;

		template bool RefPropDescriptor<ModelInstance, PartInstance>::isReadOnly() const;
		template bool RefPropDescriptor<ModelInstance, PartInstance>::equalValues(const DescribedBase*, const DescribedBase*) const;
		template void RefPropDescriptor<ModelInstance, PartInstance>::readValue(DescribedBase*, const XmlElement*, IReferenceBinder&) const;
		template void RefPropDescriptor<ModelInstance, PartInstance>::writeValue(const DescribedBase*, XmlElement*) const;

		template bool RefPropDescriptor<Network::Players, Network::Player>::isReadOnly() const;
		template bool RefPropDescriptor<Network::Players, Network::Player>::equalValues(const DescribedBase*, const DescribedBase*) const;
		template void RefPropDescriptor<Network::Players, Network::Player>::readValue(DescribedBase*, const XmlElement*, IReferenceBinder&) const;
		template void RefPropDescriptor<Network::Players, Network::Player>::writeValue(const DescribedBase*, XmlElement*) const;

		template bool RefPropDescriptor<AutoJoint, PartInstance>::isReadOnly() const;
		template bool RefPropDescriptor<AutoJoint, PartInstance>::equalValues(const DescribedBase*, const DescribedBase*) const;
		template void RefPropDescriptor<AutoJoint, PartInstance>::readValue(DescribedBase*, const XmlElement*, IReferenceBinder&) const;
		template void RefPropDescriptor<AutoJoint, PartInstance>::writeValue(const DescribedBase*, XmlElement*) const;

		template bool RefPropDescriptor<Rocket, PartInstance>::isReadOnly() const;
		template bool RefPropDescriptor<Rocket, PartInstance>::equalValues(const DescribedBase*, const DescribedBase*) const;
		template void RefPropDescriptor<Rocket, PartInstance>::readValue(DescribedBase*, const XmlElement*, IReferenceBinder&) const;
		template void RefPropDescriptor<Rocket, PartInstance>::writeValue(const DescribedBase*, XmlElement*) const;

		template PartInstance* RefPropDescriptor<AutoJoint, PartInstance>::getValue(const DescribedBase*) const;
		template void RefPropDescriptor<AutoJoint, PartInstance>::setValue(DescribedBase*, PartInstance*) const;
		template void RefPropDescriptor<AutoJoint, PartInstance>::setRefValue(DescribedBase*, DescribedBase*) const;

		template PartInstance* RefPropDescriptor<Rocket, PartInstance>::getValue(const DescribedBase*) const;
		template void RefPropDescriptor<Rocket, PartInstance>::setValue(DescribedBase*, PartInstance*) const;
		template void RefPropDescriptor<Rocket, PartInstance>::setRefValue(DescribedBase*, DescribedBase*) const;

		template bool RefPropDescriptor<Mouse, PartInstance>::isReadOnly() const;
		template bool RefPropDescriptor<Mouse, PartInstance>::equalValues(const DescribedBase*, const DescribedBase*) const;
		template void RefPropDescriptor<Mouse, PartInstance>::readValue(DescribedBase*, const XmlElement*, IReferenceBinder&) const;
		template void RefPropDescriptor<Mouse, PartInstance>::writeValue(const DescribedBase*, XmlElement*) const;

		template bool RefPropDescriptor<Workspace, Camera>::isReadOnly() const;
		template bool RefPropDescriptor<Workspace, Camera>::equalValues(const DescribedBase*, const DescribedBase*) const;
		template void RefPropDescriptor<Workspace, Camera>::readValue(DescribedBase*, const XmlElement*, IReferenceBinder&) const;
		template void RefPropDescriptor<Workspace, Camera>::writeValue(const DescribedBase*, XmlElement*) const;
		template void RefPropDescriptor<Workspace, Camera>::setRefValue(DescribedBase*, DescribedBase*) const;

		template bool RefPropDescriptor<Network::Player, ModelInstance>::isReadOnly() const;
		template bool RefPropDescriptor<Network::Player, ModelInstance>::equalValues(const DescribedBase*, const DescribedBase*) const;
		template void RefPropDescriptor<Network::Player, ModelInstance>::readValue(DescribedBase*, const XmlElement*, IReferenceBinder&) const;
		template void RefPropDescriptor<Network::Player, ModelInstance>::writeValue(const DescribedBase*, XmlElement*) const;

		template bool RefPropDescriptor<ObjectValue, Instance>::isReadOnly() const;
		template bool RefPropDescriptor<ObjectValue, Instance>::equalValues(const DescribedBase*, const DescribedBase*) const;
		template void RefPropDescriptor<ObjectValue, Instance>::readValue(DescribedBase*, const XmlElement*, IReferenceBinder&) const;
		template void RefPropDescriptor<ObjectValue, Instance>::writeValue(const DescribedBase*, XmlElement*) const;
		template void RefPropDescriptor<ObjectValue, Instance>::setRefValue(DescribedBase*, DescribedBase*) const;

		template bool RefPropDescriptor<JointInstance, PartInstance>::isReadOnly() const;
		template bool RefPropDescriptor<JointInstance, PartInstance>::equalValues(const DescribedBase*, const DescribedBase*) const;
		template DescribedBase* RefPropDescriptor<JointInstance, PartInstance>::getRefValue(const DescribedBase*) const;
		template void RefPropDescriptor<JointInstance, PartInstance>::assignIDREF(DescribedBase*, const InstanceHandle&) const;
		template void RefPropDescriptor<JointInstance, PartInstance>::readValue(DescribedBase*, const XmlElement*, IReferenceBinder&) const;
		template void RefPropDescriptor<JointInstance, PartInstance>::writeValue(const DescribedBase*, XmlElement*) const;
		template PartInstance* RefPropDescriptor<JointInstance, PartInstance>::getValue(const DescribedBase*) const;
		template void RefPropDescriptor<JointInstance, PartInstance>::setValue(DescribedBase*, PartInstance*) const;
		template void RefPropDescriptor<JointInstance, PartInstance>::setRefValue(DescribedBase*, DescribedBase*) const;

		template bool RefPropDescriptor<VelocityMotor, Hole>::isReadOnly() const;
		template bool RefPropDescriptor<VelocityMotor, Hole>::equalValues(const DescribedBase*, const DescribedBase*) const;
		template void RefPropDescriptor<VelocityMotor, Hole>::readValue(DescribedBase*, const XmlElement*, IReferenceBinder&) const;
		template void RefPropDescriptor<VelocityMotor, Hole>::writeValue(const DescribedBase*, XmlElement*) const;
		template void RefPropDescriptor<VelocityMotor, Hole>::setRefValue(DescribedBase*, DescribedBase*) const;
	}
}
