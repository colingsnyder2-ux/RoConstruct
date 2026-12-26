// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/ContentProvider.h"
#include "G3D/Vector2int16.h"
#include "v8datamodel/BrickColor.h"
#include "Network/Players.h"
#include "v8datamodel/Hopper.h"
#include "RefPropDescriptorMembers.impl.h"
#include "RefPropDescriptorRefIO.impl.h"
#include "humanoid/Humanoid2008.h"
#include "v8datamodel/Mouse.h"
#include "v8datamodel/Value.h"
#include "v8datamodel/Feature.h"
#include "v8datamodel/Rocket.h"
#include "v8datamodel/Workspace.h"
#include "CRenderSettings.h"
#include "v8kernel/SimBody.h"
#include "v8datamodel/TimerService.h"
#include "v8datamodel/Tool.h"
#include "util/Object.inl"
#include "util/Sound.h"

namespace RBX
{
	namespace Reflection
	{
		// 0056bf90: function-local static vector 00974b18 (guard 00974b30, vector ctor 004293d0, atexit 007fd1c0).
		std::vector<const EnumDescriptor*>& EnumDescriptor::allEnums()
		{
			static std::vector<const EnumDescriptor*> enums;
			return enums;
		}

		// 0056bff0 / 0056c020: out-of-line begin/end of allEnums() (checked const_iterator, called by CClassTreeView::OnInitialUpdate 00435eb0).
		std::vector<const EnumDescriptor*>::const_iterator EnumDescriptor::enumsBegin()
		{
			return allEnums().begin();
		}

		std::vector<const EnumDescriptor*>::const_iterator EnumDescriptor::enumsEnd()
		{
			return allEnums().end();
		}

		// 0056c520: function-local static map 00974b34 (guard 00974b54, _Tree ctor 00446110, atexit 007fd200).
		std::map<const Name*, const EnumDescriptor*>& EnumDescriptor::allEnumsByName()
		{
			static std::map<const Name*, const EnumDescriptor*> enums;
			return enums;
		}

		// 0056c590 (`ret 8`): Type(typeName, type, "token" 0082f650) 004897a0, vtable 0082f648, allItems / enumCount /
		// enumCountMSB zeroed, then allEnums().push_back (004213a0) and allEnumsByName()[&name] = this (005644a0).
		EnumDescriptor::EnumDescriptor(const char* typeName, const type_info& type)
		    : Type(typeName, type, "token"),
		      allItems(),
		      enumCount(0),
		      enumCountMSB(0)
		{
			allEnums().push_back(this);
			allEnumsByName()[&name] = this;
		}

		// 0056ca70: "Object" 00821634, type descriptor 00937010 (boost::shared_ptr<DescribedBase>)
		template<>
		const Type& Type::singleton<boost::shared_ptr<DescribedBase> >()
		{
			static Type type("Object", typeid(boost::shared_ptr<DescribedBase>));
			return type;
		}

		// 0056cae0: "Instance" 0082d92c, 00935980 (boost::shared_ptr<Instance>)
		template<>
		const Type& Type::singleton<boost::shared_ptr<Instance> >()
		{
			static Type type("Instance", typeid(boost::shared_ptr<Instance>));
			return type;
		}

		// 0056cb50: "Objects" 0082f6a0, 00938950 (boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >)
		template<>
		const Type& Type::singleton<boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > >()
		{
			static Type type("Objects", typeid(boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >));
			return type;
		}

		// 0056cbc0: "int" 00820df4, 0092bed0
		template<>
		const Type& Type::singleton<int>()
		{
			static Type type("int", typeid(int));
			return type;
		}

		// 0056cc30: "bool" 00820dec, 00929644
		template<>
		const Type& Type::singleton<bool>()
		{
			static Type type("bool", typeid(bool));
			return type;
		}

		// 0056cca0: "float" 00820e10, 0092bedc
		template<>
		const Type& Type::singleton<float>()
		{
			static Type type("float", typeid(float));
			return type;
		}

		// 0056cd10: "double" 0082f6a8, 0092bee8
		template<>
		const Type& Type::singleton<double>()
		{
			static Type type("double", typeid(double));
			return type;
		}

		// 0056cd80
		template<>
		const Type& Type::singleton<ContentId>()
		{
			static Type type("Content", typeid(ContentId));
			return type;
		}

		// 0056cdf0: "string" 0082f6b8, 0092bef8
		template<>
		const Type& Type::singleton<std::string>()
		{
			static Type type("string", typeid(std::string));
			return type;
		}

		// 0056ce60: "Vector3" 0082f6c0, 00946364
		template<>
		const Type& Type::singleton<G3D::Vector3>()
		{
			static Type type("Vector3", typeid(G3D::Vector3));
			return type;
		}

		// 0056ced0: "Vector2int16" 0082f6c8, 00931034
		template<>
		const Type& Type::singleton<G3D::Vector2int16>()
		{
			static Type type("Vector2int16", typeid(G3D::Vector2int16));
			return type;
		}

		// 0056cf40: "Color3" 0082f6d8, 009463a4
		template<>
		const Type& Type::singleton<G3D::Color3>()
		{
			static Type type("Color3", typeid(G3D::Color3));
			return type;
		}

		// 0056cfb0: "Table" 0082f6e0, 0092bf60 (std::vector<Value>, the header's ValueCollection)
		template<>
		const Type& Type::singleton<ValueCollection>()
		{
			static Type type("Table", typeid(ValueCollection));
			return type;
		}

		// 0056d020: "Tuple" 0082f6e8, 00946340 (.?AUTuple@Reflection@RBX@@), untagged, atexit 007fd2e0.
		// TypeSingletonsBoot2008.cpp holds an INFERRED stand-in Type("Tuple", typeid(Tuple), "Complex") that says the exe has
		// none; this is the exe body. Guarded so the two never both define the specialization (proposal: drop the stand-in).
#ifdef APPUNIT564_DEFINES_TUPLE_SINGLETON
		template<>
		const Type& Type::singleton<Tuple>()
		{
			static Type type("Tuple", typeid(Tuple));
			return type;
		}
#endif

		// 0056d120: "BrickColor" 0082f710, 00935398, tag "int" 00820df4: the tagged Type(name, type, tag) 004897a0
		template<>
		const Type& Type::singleton<BrickColor>()
		{
			static Type type("BrickColor", typeid(BrickColor), "int");
			return type;
		}

		// 0056bee0
		XmlElement* PropertyDescriptor::write(const DescribedBase* instance, bool ignoreWriteProtection) const
		{
			if (!ignoreWriteProtection)
			{
				if (isReadOnly())
				{
					return NULL;
				}

				if (!canStreamWrite())
				{
					return NULL;
				}
			}

			XmlElement* element = new XmlElement(type.tag);

			element->addAttribute<const RBX::Name*>(name_name, &name);

			writeValue(instance, element);

			return element;
		}

		// 0056c650 ??0PropertyDescriptor@Reflection@RBX@@IAE@AAVClassDescriptor@12@ABVType@12@PBD2W4Functionality@012@@Z
		PropertyDescriptor::PropertyDescriptor(ClassDescriptor& classDescriptor, const Type& type, const char* name,
		    const char* category, Functionality flags)
		    : MemberDescriptor(classDescriptor, name, category),
		      bIsPublic(flags & UI),
		      bCanStreamWrite((flags & STREAMING) >> 2),
		      type(type)
		{
			classDescriptor.PropertyContainer::declare(this);
		}
	}
}

// body; the allItems vector and Type base destruction are inline in the target).

namespace RBX
{
	namespace Reflection
	{
		EnumDescriptor::~EnumDescriptor()
		{
			allEnums().erase(std::find(allEnums().begin(), allEnums().end(), this));
		}
	}
}

// 2008-06 native RBX::Reflection::EnumDescriptor members of the reflection type unit (0056bf90..0056c520 lies
// between the signal unit 0056a590..0056bd8f and the TypedPropertyDescriptor/Value rows of Inferred_0056f0b0.cpp).
// reflection/enumconverter.h (core, read-only) declares ~EnumDescriptor out of line; allEnums() 0056bf90 is the
// out-of-line private static accessor it calls three times.

// 00491480

namespace RBX
{
	namespace Reflection
	{
		std::string PropertyDescriptor::getStringValue(const DescribedBase* instance) const
		{
			hasStringValue();
			return std::string("");
		}

	}
}

#pragma float_control(precise, on, push)
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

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
#pragma float_control(pop)

#pragma float_control(precise, on, push)
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

namespace RBX
{
	namespace Reflection
	{
		void EnumPropertyDescriptor::sub_004485b0(const DescribedBase* instance, Value& value) const
		{
			value = getEnumValue(instance);
		}

	}
}

namespace RBX
{
	template<> std::string StringConverter<G3D::Vector2int16>::convertToString(const G3D::Vector2int16& value) {
		char buf[64]; std::sprintf(buf, "%d, %d", (int)value.x, (int)value.y); return buf;
	}
}

namespace RBX { namespace Reflection {
		// INFERRED: header-inline in the exe (no address); returns the member.
		const SignatureDescriptor& SignalDescriptor::getSignature() const { return signature; }

		bool PropertyDescriptor::isPublic() const { return bIsPublic; }

		bool EnumPropertyDescriptor::isWriteOnly() const { return false; }
		void EnumPropertyDescriptor::getVariant(const DescribedBase* instance, Value& value) const { value = getEnumValue(instance); }
		void EnumPropertyDescriptor::setVariant(DescribedBase* instance, const Value& value) const { setEnumValue(instance, value.get<int>()); }

		// Type descriptor of an enum property is the enum's own descriptor.
#define RBX_ENUM_TPD(E) \
template<> const Type& Type::singleton<E>() { return EnumDesc<E>::singleton(); } \
template<> bool TypedPropertyDescriptor<E>::isWriteOnly() const { return getset->isWriteOnly(); } \
template<> void TypedPropertyDescriptor<E>::getVariant(const DescribedBase* instance, Value& value) const { value = (int)getset->getValue(instance); } \
template<> void TypedPropertyDescriptor<E>::setVariant(DescribedBase* instance, const Value& value) const { getset->setValue(instance, (E)value.get<int>()); } \
template<> std::string TypedPropertyDescriptor<E>::getStringValue(const DescribedBase* instance) const { return EnumDesc<E>::singleton().convertToString(getValue(instance)); } \
template<> bool TypedPropertyDescriptor<E>::setStringValue(DescribedBase* instance, const std::string& text) const \
{ E v; if (EnumDesc<E>::singleton().convertToValue(text, v)) { getset->setValue(instance, v); return true; } return false; } \
template<> void TypedPropertyDescriptor<E>::writeValue(const DescribedBase* instance, XmlElement* element) const { element->setValue((int)getValue(instance)); } \
template<> void TypedPropertyDescriptor<E>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const \
{ if (!element->isXsiNil()) { int v; if (element->getValue(v)) getset->setValue(instance, (E)v); } }

		RBX_ENUM_TPD(CRenderSettings::AASamples)
		RBX_ENUM_TPD(CRenderSettings::AntialiasingMode)
		RBX_ENUM_TPD(CRenderSettings::BevelMode)
		RBX_ENUM_TPD(CRenderSettings::FrameRateManagerMode)
		RBX_ENUM_TPD(CRenderSettings::GraphicsMode)
		RBX_ENUM_TPD(CRenderSettings::ShadowMode)

		template<class T> bool TypedPropertyDescriptor<T>::isWriteOnly() const { return getset->isWriteOnly(); }
		template bool TypedPropertyDescriptor<std::string>::isWriteOnly() const;
		template bool TypedPropertyDescriptor<G3D::Vector2int16>::isWriteOnly() const;

		// Explicit instantiations: they give this file the same symbols as the original object,
		// where other files used them. Likely removable once the whole client links and those users exist.
		template bool EnumPropDescriptor<CRenderSettings, CRenderSettings::AASamples>::hasStringValue() const;
		template bool EnumPropDescriptor<CRenderSettings, CRenderSettings::AntialiasingMode>::hasStringValue() const;
		template bool EnumPropDescriptor<CRenderSettings, CRenderSettings::BevelMode>::hasStringValue() const;
		template bool EnumPropDescriptor<CRenderSettings, CRenderSettings::FrameRateManagerMode>::hasStringValue() const;
		template bool EnumPropDescriptor<CRenderSettings, CRenderSettings::GraphicsMode>::hasStringValue() const;
		template bool EnumPropDescriptor<CRenderSettings, CRenderSettings::ShadowMode>::hasStringValue() const;

}}

namespace RBX
{
	SimBody::~SimBody() {}
}

namespace RBX { namespace Reflection {
		bool PropertyDescriptor::setStringValue(DescribedBase* instance, const std::string& text) const
		{
			hasStringValue();
			return false;
		}
	} }

namespace RBX
{
	namespace Reflection
	{
		template<class Class, typename Enum>
		bool EnumPropDescriptor<Class, Enum>::sub_00448c20(DescribedBase* instance, int intValue) const
		{
			if (enumDescPtr->isValue(intValue))
			{
				setValue(instance, static_cast<Enum>(intValue));
				return true;
			}
			return false;
		}

	}
}

extern "C" char g_005ed690[];
extern "C" char g_0097b120[];

// INFERRED: layout from analog; self+0x1c is a getset object with vtable slot 3 (setValue).
struct Local_005ee970_Desc
{
	bool __thiscall convertToValue(const void* name, int* out) const;
};

struct Local_005ee970_GetSet
{
	virtual void slot0();
	virtual void slot1();
	virtual void slot2();
	virtual void setValue(void* instance, const int* value);
};

struct Local_005ee970_Self
{
	char pad[0x1c];
	Local_005ee970_GetSet* getset;
};

extern "C" Local_005ee970_Desc* __cdecl fn_005ed630();

extern "C" bool __fastcall fn_005ee970(Local_005ee970_Self* self, int unusedEdx, void* instance, const void* name)
{
	boost::call_once(reinterpret_cast<void (*)()>((void*)(unsigned)g_005ed690),
	    *reinterpret_cast<long*>((void*)(unsigned)g_0097b120));
	Local_005ee970_Desc* desc = fn_005ed630();
	int value;
	if (desc->convertToValue(name, &value))
	{
		self->getset->setValue(instance, &value);
		return true;
	}
	return false;
}

// INFERRED: This definition generates the dynamic atexit destructor.
// Relocation targets remain unverified.
// removed: prop_SkyRt is initialized by its gated unit.

// 005c3da0 ??$create@VObjectValue@RBX@@@?$Creatable@VInstance@RBX@@@RBX@@SA?AV?$shared_ptr@VObjectValue@RBX@@@boost@@XZ: explicit template instantiation

// 00490580 ?create@Creator@?$FactoryProduct@VTimerService@RBX@@VInstance@2@$1?sTimerService@2@3PADA@RBX@@UBE?AV?$shared_ptr@VObject: explicit template instantiation

// 005fe440

typedef boost::_bi::bind_t<void, boost::_mfi::mf1<void, RBX::Tool, boost::shared_ptr<RBX::Instance> >,
    boost::_bi::list2<boost::_bi::value<RBX::Tool*>, boost::arg<1> > >
    F;

template boost::shared_ptr<RBX::ObjectValue> RBX::Creatable<RBX::Instance>::create<RBX::ObjectValue>();
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::TimerService, RBX::Instance,
    RBX::sTimerService>::Creator::create() const;
template boost::slot<boost::function<void(boost::shared_ptr<RBX::Instance>), std::allocator<void> > >::slot(const F&);
#pragma float_control(pop)

namespace RBX { namespace Reflection {
template<class T> void TypedPropertyDescriptor<T>::getVariant(const DescribedBase* instance, Value& value) const { value = getset->getValue(instance); }
template<class T> void TypedPropertyDescriptor<T>::setVariant(DescribedBase* instance, const Value& value) const { getset->setValue(instance, value.get<T>()); }
#define INSTANTIATE(T) template bool TypedPropertyDescriptor<T>::isWriteOnly() const; template void TypedPropertyDescriptor<T>::getVariant(const DescribedBase*,Value&) const; template void TypedPropertyDescriptor<T>::setVariant(DescribedBase*,const Value&) const;
INSTANTIATE(G3D::Vector2int16)
INSTANTIATE(G3D::Vector3)
INSTANTIATE(G3D::Color3)
INSTANTIATE(G3D::CoordinateFrame)
#undef INSTANTIATE
}}
