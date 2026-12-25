// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "reflection/object.h"
#include "Network/NetworkSettings.h"
#include "v8datamodel/DebugSettings.h"
#include "v8datamodel/Feature.h"
#include "v8datamodel/SpecialShape.h"
#include "Network/Players.h"
#include "v8datamodel/Hopper.h"
#include "RefPropDescriptorMembers.impl.h"
#include "RefPropDescriptorRefIO.impl.h"
#include "humanoid/Humanoid2008.h"
#include "v8datamodel/Mouse.h"
#include "v8datamodel/Value.h"
#include "v8datamodel/Rocket.h"
#include "v8datamodel/Workspace.h"

namespace RBX
{
	namespace Reflection
	{
		SignalDescriptor::SignalDescriptor(ClassDescriptor& classDescriptor, const char* name)
		    : MemberDescriptor(classDescriptor, name, "Signals"),
		      signalCreatedHook(NULL),
		      signature()
		{
			classDescriptor.SignalContainer::declare(this);
		}

		SignalInstance* SignalDescriptor::findSignalInstance(const SignalSource* source) const
		{
			if (!source)
				return NULL;
			if (!source->signals)
				return NULL;
			std::map<const SignalDescriptor*, boost::shared_ptr<SignalInstance> >::const_iterator iter =
			    source->signals->find(this);
			if (iter == source->signals->end())
				return NULL;
			return iter->second.get();
		}

		boost::shared_ptr<SignalInstance> SignalDescriptor::getSignalInstance(SignalSource& source) const
		{
			if (!source.signals)
			{
				source.signals.reset(new std::map<const SignalDescriptor*, boost::shared_ptr<SignalInstance> >);
			}
			else
			{
				std::map<const SignalDescriptor*, boost::shared_ptr<SignalInstance> >::iterator iter =
				    source.signals->find(this);
				if (iter != source.signals->end())
					return iter->second;
			}
			boost::shared_ptr<SignalInstance> signalInstance(newSignalInstance(source));
			(*source.signals)[this] = signalInstance;
			if (signalCreatedHook)
				signalCreatedHook(&source);
			return signalInstance;
		}

		boost::shared_ptr<SignalInstance> Signal::getSignalInstance() const
		{
			return descriptor->getSignalInstance(*instance);
		}

		SignalInstance::~SignalInstance() {}

		SignalSource::~SignalSource() {}

		void SignalSource::disconnect_all_slots()
		{
			signals.reset();
		}
	}
}

template class std::_Tree<std::_Tmap_traits<const RBX::Reflection::SignalDescriptor*,
    boost::shared_ptr<RBX::Reflection::SignalInstance>, std::less<const RBX::Reflection::SignalDescriptor*>,
    std::allocator<std::pair<const RBX::Reflection::SignalDescriptor* const,
        boost::shared_ptr<RBX::Reflection::SignalInstance> > >,
    false> >;

// ---- merged from TreeMethods.cpp ----
namespace RBX { namespace Reflection {
#define RBX_ENUM_TPD(E) \
template<> bool TypedPropertyDescriptor<E>::isWriteOnly() const { return getset->isWriteOnly(); } \
template<> void TypedPropertyDescriptor<E>::getVariant(const DescribedBase* instance, Value& value) const { value = (int)getset->getValue(instance); } \
template<> void TypedPropertyDescriptor<E>::setVariant(DescribedBase* instance, const Value& value) const { getset->setValue(instance, (E)value.get<int>()); } \
template<> std::string TypedPropertyDescriptor<E>::getStringValue(const DescribedBase* instance) const { return EnumDesc<E>::singleton().convertToString(getValue(instance)); } \
template<> bool TypedPropertyDescriptor<E>::setStringValue(DescribedBase* instance, const std::string& text) const \
{ E v; if (EnumDesc<E>::singleton().convertToValue(text, v)) { getset->setValue(instance, v); return true; } return false; } \
template<> void TypedPropertyDescriptor<E>::writeValue(const DescribedBase* instance, XmlElement* element) const { element->setValue((int)getValue(instance)); } \
template<> void TypedPropertyDescriptor<E>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const \
{ if (!element->isXsiNil()) { int v; if (element->getValue(v)) getset->setValue(instance, (E)v); } }

#define RBX_PTR_TPD(P) \
template<> bool TypedPropertyDescriptor<P>::isWriteOnly() const { return getset->isWriteOnly(); } \
template<> void TypedPropertyDescriptor<P>::getVariant(const DescribedBase* instance, Value& value) const { value = getset->getValue(instance); } \
template<> void TypedPropertyDescriptor<P>::setVariant(DescribedBase* instance, const Value& value) const { getset->setValue(instance, value.get<P>()); } \
template<> std::string TypedPropertyDescriptor<P>::getStringValue(const DescribedBase*) const { return std::string(); } \
template<> bool TypedPropertyDescriptor<P>::setStringValue(DescribedBase*, const std::string&) const { return false; } \
template<> void TypedPropertyDescriptor<P>::readValue(DescribedBase*, const XmlElement*, IReferenceBinder&) const {} \
template<> void TypedPropertyDescriptor<P>::writeValue(const DescribedBase*, XmlElement*) const {}

RBX_ENUM_TPD(Controller::ControllerType)
RBX_ENUM_TPD(DebugSettings::ErrorReporting)
RBX_ENUM_TPD(Debugable::AssertAction)
RBX_ENUM_TPD(Feature::InOut)
RBX_ENUM_TPD(Feature::LeftRight)
RBX_ENUM_TPD(Feature::TopBottom)
RBX_ENUM_TPD(NetworkSettings::PhysicsReceiveMethod)
RBX_ENUM_TPD(NetworkSettings::PhysicsSendMethod)
RBX_ENUM_TPD(NormalId)
RBX_ENUM_TPD(SpecialShape::MeshType)

#undef RBX_ENUM_TPD
#undef RBX_PTR_TPD

// Type::singleton<T>: an enum property's Type is its EnumDesc (same as OneBuildReflectionInst.cpp's BinType); object
// pointers share the generic "Object" reference type (INFERRED, same shape as Type::singleton<ModelInstance*>).
#define RBX_ENUM_TYPE(E) template<> const Type& Type::singleton<E>() { return EnumDesc<E>::singleton(); }
#define RBX_PTR_TYPE(P) template<> const Type& Type::singleton<P>() { static Type type("Object", typeid(P)); return type; }
RBX_ENUM_TYPE(Controller::ControllerType)
RBX_ENUM_TYPE(DebugSettings::ErrorReporting)
RBX_ENUM_TYPE(Debugable::AssertAction)
RBX_ENUM_TYPE(Feature::InOut)
RBX_ENUM_TYPE(Feature::LeftRight)
RBX_ENUM_TYPE(Feature::TopBottom)
RBX_ENUM_TYPE(NetworkSettings::PhysicsReceiveMethod)
RBX_ENUM_TYPE(NetworkSettings::PhysicsSendMethod)
RBX_ENUM_TYPE(NormalId)
RBX_ENUM_TYPE(SpecialShape::MeshType)
RBX_PTR_TYPE(Hole*)
RBX_PTR_TYPE(Instance*)
RBX_PTR_TYPE(PartInstance*)
#undef RBX_ENUM_TYPE
#undef RBX_PTR_TYPE

}}

// ---- merged from RefPropDescriptorMethods.cpp ----
namespace RBX
{
	namespace Reflection
	{
		// INFERRED: ModelInstance* is a reference-typed value; the Type is the generic "Object" type of the reference family
		template<>
		const Type& Type::singleton<ModelInstance*>()
		{
			static Type type("Object", typeid(ModelInstance*));
			return type;
		}

		// Enum type descriptor of an enum property is the enum's own descriptor (same as NativeLinkReflectionBodies.cpp).
		template<>
		const Type& Type::singleton<HopperBin::BinType>()
		{
			return EnumDesc<HopperBin::BinType>::singleton();
		}

// Enum-valued, same bodies as the RBX_ENUM_TPD macro of NativeLinkReflectionBodies.cpp.
#define E HopperBin::BinType

		template<>
		bool TypedPropertyDescriptor<E>::isWriteOnly() const
		{
			return getset->isWriteOnly();
		}

		template<>
		void TypedPropertyDescriptor<E>::getVariant(const DescribedBase* instance, Value& value) const
		{
			value = (int)getset->getValue(instance);
		}

		template<>
		void TypedPropertyDescriptor<E>::setVariant(DescribedBase* instance, const Value& value) const
		{
			getset->setValue(instance, (E)value.get<int>());
		}

		template<>
		std::string TypedPropertyDescriptor<E>::getStringValue(const DescribedBase* instance) const
		{
			return EnumDesc<E>::singleton().convertToString(getValue(instance));
		}

		template<>
		bool TypedPropertyDescriptor<E>::setStringValue(DescribedBase* instance, const std::string& text) const
		{
			E v;
			if (EnumDesc<E>::singleton().convertToValue(text, v))
			{
				getset->setValue(instance, v);
				return true;
			}
			return false;
		}

		template<>
		void TypedPropertyDescriptor<E>::writeValue(const DescribedBase* instance, XmlElement* element) const
		{
			element->setValue((int)getValue(instance));
		}

		template<>
		void TypedPropertyDescriptor<E>::readValue(
		    DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			if (!element->isXsiNil())
			{
				int v;
				if (element->getValue(v))
					getset->setValue(instance, (E)v);
			}
		}

#undef E

		template void RefPropDescriptor<Network::Players, Network::Player>::readValue(
		    DescribedBase*, const XmlElement*, IReferenceBinder&) const;
		template void RefPropDescriptor<Network::Players, Network::Player>::writeValue(
		    const DescribedBase*, XmlElement*) const;
		template bool RefPropDescriptor<Network::Players, Network::Player>::isReadOnly() const;
		template bool RefPropDescriptor<Network::Players, Network::Player>::equalValues(
		    const DescribedBase*, const DescribedBase*) const;
	}
}

namespace RBX
{
	namespace Reflection
	{
		template<>
		void RefPropDescriptor<Instance, Instance>::readValue(
		    DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			binder.announceIDREF(element, instance, this);
		}

	}
}

namespace RBX { namespace Reflection {
		template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::assignIDREF(DescribedBase* instance, const InstanceHandle& handle) const
		{
			boost::shared_ptr<Instance> target = handle.getTarget();
			getset->setValue(instance, static_cast<ReturnType*>(target.get()));
		}

#define RBX_REF_COMMON(C, R) \
	template bool RefPropDescriptor<C, R>::isReadOnly() const; \
	template bool RefPropDescriptor<C, R>::equalValues(const DescribedBase*, const DescribedBase*) const; \
	template void RefPropDescriptor<C, R>::readValue(DescribedBase*, const XmlElement*, IReferenceBinder&) const; \
	template void RefPropDescriptor<C, R>::writeValue(const DescribedBase*, XmlElement*) const;

		RBX_REF_COMMON(Camera, Instance)
		RBX_REF_COMMON(Humanoid, PartInstance)
		RBX_REF_COMMON(JointInstance, PartInstance)
		RBX_REF_COMMON(ModelInstance, PartInstance)
		RBX_REF_COMMON(Mouse, PartInstance)
		RBX_REF_COMMON(ObjectValue, Instance)
		RBX_REF_COMMON(Workspace, Camera)

		template DescribedBase* RefPropDescriptor<JointInstance, PartInstance>::getRefValue(const DescribedBase*) const;
		template void RefPropDescriptor<JointInstance, PartInstance>::assignIDREF(DescribedBase*, const InstanceHandle&) const;
		template void RefPropDescriptor<ObjectValue, Instance>::setRefValue(DescribedBase*, DescribedBase*) const;
		template void RefPropDescriptor<Workspace, Camera>::setRefValue(DescribedBase*, DescribedBase*) const;

		// Tier-2 startup rows (out/one-build/startup-priority.json): the property tables' vtables (Player/Rocket/VelocityMotor/AutoJoint
		// layout units, `template class` only) reference these virtuals; no unit defines the bodies.
#define RBX_REF_ALL(C, R) 	RBX_REF_COMMON(C, R) 	template void RefPropDescriptor<C, R>::setRefValue(DescribedBase*, DescribedBase*) const;
		RBX_REF_ALL(AutoJoint, PartInstance)
		RBX_REF_ALL(Rocket, PartInstance)
		RBX_REF_ALL(VelocityMotor, Hole)
		RBX_REF_ALL(Network::Player, ModelInstance)
		template bool RefPropDescriptor<Instance, Instance>::isReadOnly() const;
#undef RBX_REF_ALL

#undef RBX_REF_COMMON

}}
