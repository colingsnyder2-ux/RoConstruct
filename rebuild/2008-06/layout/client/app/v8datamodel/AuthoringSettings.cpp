// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "AuthoringSettings.h"
#include <boost/thread/recursive_mutex.hpp>
#include <G3D/format.h>
#include <stdexcept>
#include "v8datamodel/GlobalSettings.inl"
#include "reflection/reflection.h"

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
