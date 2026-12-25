// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "reflection/object.h"
#include "v8datamodel/Value.h"
#include "v8datamodel/TimerService.h"
#include "v8datamodel/Tool.h"
#include "util/Object.inl"
#include "CRenderSettings.h"
#include "v8kernel/SimBody.h"

namespace RBX
{
	namespace Reflection
	{
		FunctionDescriptor::FunctionDescriptor(ClassDescriptor& classDescriptor, const char* name, Security security)
		    : MemberDescriptor(classDescriptor, name, "Function"),
		      security(security)
		{
			classDescriptor.FunctionContainer::declare(this);
		}
	}
}

// ---- merged from EnumPropDescriptor.cpp ----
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

// ---- merged from EnumPropertyDescriptor.cpp ----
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
