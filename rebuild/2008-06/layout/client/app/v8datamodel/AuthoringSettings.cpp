// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include "AuthoringSettings.h"
#include <boost/thread/recursive_mutex.hpp>
#include <G3D/format.h>
#include <stdexcept>

extern const char sAuthoringSettings[];

namespace RBX { namespace Reflection {
		template<>
		inline bool TypedPropertyDescriptor<bool>::equalValues(const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}
	} }

namespace RBX
{
	template<typename Class, typename DerivedClass, const char* ClassName>
	FactoryProduct<Class, DerivedClass, ClassName>::FactoryProduct() {}

	template<typename Class, typename DerivedClass, const char* ClassName>
	DescribedCreatable<Class, DerivedClass, ClassName>::DescribedCreatable() {}

	template<> GlobalSettingsItem<AuthoringSettings, sAuthoringSettings>*
		GlobalSettingsItem<AuthoringSettings, sAuthoringSettings>::sing = NULL;

	template<typename Class, const char* ClassName>
	GlobalSettingsItem<Class, ClassName>::GlobalSettingsItem()
	{
		this->setName(ClassName);
		if (sing) throw std::runtime_error(G3D::format("singleton %s already exists", ClassName));
		sing = this;
	}

	template<> const Name& FactoryProduct<AuthoringSettings, GlobalSettings::Item, sAuthoringSettings>::getClassName() const
	{
		return Name::declare<sAuthoringSettings>();
	}

	template<typename Class, const char* ClassName>
	Class& GlobalSettingsItem<Class, ClassName>::singleton()
	{
		boost::recursive_mutex::scoped_lock lock(GlobalSettings::mutex);
		if (!sing) {
			boost::shared_ptr<Class> item = Creatable<Instance>::create<Class>();
			item->setParent(GlobalSettings::singleton().get());
		}
		return *static_cast<Class*>(sing);
	}

	template<typename Class, const char* ClassName>
	GlobalSettingsItem<Class, ClassName>::~GlobalSettingsItem()
	{
		sing = NULL;
	}

} // namespace RBX

AuthoringSettings::AuthoringSettings() : showDepricatedObjects(false), showPreliminaryObjects(true) {}

static RBX::Reflection::BoundProp<bool, 1> prop_ShowDepricatedObjects(
	"ShowDepricatedObjects",
	"Browsing",
	&AuthoringSettings::showDepricatedObjects,
	RBX::Reflection::PropertyDescriptor::STANDARD);

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template AuthoringSettings& RBX::GlobalSettingsItem<AuthoringSettings, sAuthoringSettings>::singleton();
template class boost::shared_ptr<RBX::GlobalSettings>;
template void RBX::Name::callDoDeclare<::sAuthoringSettings>();
