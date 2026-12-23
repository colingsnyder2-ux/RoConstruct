// =============================================================================
// AuthoringSettings.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/AuthoringSettings.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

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
