// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "AuthoringSettings.h"
#include <boost/thread/recursive_mutex.hpp>
#include <G3D/format.h>
#include <stdexcept>
#include "v8datamodel/GlobalSettings.inl"
#include "reflection/reflection.h"
#include <algorithm>
#include "v8datamodel/GlobalSettings.h"
#include "util/Log.h"
#include "v8tree/Instance.h"

extern const char sAuthoringSettings[];

namespace RBX
{
	namespace Reflection
	{
		template<>
		inline bool TypedPropertyDescriptor<bool>::equalValues(const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}
	}

	template<typename Class, typename DerivedClass, const char* ClassName>
	FactoryProduct<Class, DerivedClass, ClassName>::FactoryProduct()
	{
	}

	template<typename Class, typename DerivedClass, const char* ClassName>
	DescribedCreatable<Class, DerivedClass, ClassName>::DescribedCreatable()
	{
	}

	template<>
	GlobalSettingsItem<AuthoringSettings, sAuthoringSettings>*
	    GlobalSettingsItem<AuthoringSettings, sAuthoringSettings>::sing = NULL;

	template<>
	const Name& FactoryProduct<AuthoringSettings, GlobalSettings::Item, sAuthoringSettings>::getClassName() const
	{
		return Name::declare<sAuthoringSettings>();
	}

} // namespace RBX

AuthoringSettings::AuthoringSettings() : showDepricatedObjects(false), showPreliminaryObjects(true) {}

static RBX::Reflection::BoundProp<bool, 1> prop_ShowDepricatedObjects("ShowDepricatedObjects", "Browsing",
    &AuthoringSettings::showDepricatedObjects, RBX::Reflection::PropertyDescriptor::STANDARD);

template AuthoringSettings& RBX::GlobalSettingsItem<AuthoringSettings, sAuthoringSettings>::singleton();
template class boost::shared_ptr<RBX::GlobalSettings>;
template void RBX::Name::callDoDeclare< ::sAuthoringSettings>();

// INFERRED: object name (not in the binary).
static RBX::Reflection::BoundProp<bool, 1> prop_ShowPreliminaryObjects("ShowPreliminaryObjects", "Browsing",
    &AuthoringSettings::showPreliminaryObjects, RBX::Reflection::PropertyDescriptor::STANDARD); // 0096cb90

#undef _RELEASEASSERT // the for_each 0044bc00 builds each Property without RBXASSERT(isMemberOf) (as MachineConfiguration2008.cpp 0044bff0)

template<>
inline RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::PropertyDescriptor>::Iterator& RBX::Reflection::
    MemberDescriptorContainer<RBX::Reflection::PropertyDescriptor>::Iterator::operator++()
{
	++iter;
	return *this;
}

namespace
{
	void logProperty(RBX::Reflection::ConstProperty property)
	{
		if (property.getDescriptor().hasStringValue())
		{
			RBX::Log::current()->writeEntry(
			    RBX::Log::Information, G3D::format("\t\t%s.%s: %s", property.getDescriptor().category.c_str(),
			                               property.getDescriptor().name.c_str(), property.getStringValue().c_str())
			                               .c_str());
		}
	}

	void logChild(boost::shared_ptr<RBX::Instance> instance)
	{
		RBX::Log::current()->writeEntry(
		    RBX::Log::Information, G3D::format("\t%s", instance->getName().c_str()).c_str());
		std::for_each(instance->properties_begin(), instance->properties_end(), logProperty);
	}
}

void nativeLogGlobalSettings()
{
	RBX::Log::current()->writeEntry(
	    RBX::Log::Information, G3D::format("GlobalSettings ---------------------------------------").c_str());
	RBX::GlobalSettings::singleton()->visitChildren(logChild);
	RBX::Log::current()->writeEntry(
	    RBX::Log::Information, G3D::format("End GlobalSettings -----------------------------------").c_str());
}
