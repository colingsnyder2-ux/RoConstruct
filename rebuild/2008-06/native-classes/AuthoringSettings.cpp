#include "AuthoringSettings.h"
#include <boost/thread/recursive_mutex.hpp>
#include <G3D/format.h>
#include <stdexcept>

const char sAuthoringSettings[] = "Authoring";

// 0040a5c0 (50 B): TypedPropertyDescriptor<bool>::equalValues reads getValue(a) ([esp+4]) before getValue(b)
// (getset +0x18 slot 2 twice, then cmp bl, al / sete). The read-only in-class reflection/property.h body
// (getValue(b) == getValue(a)) reads b first (prove diff: [esp+8] first), so this unit specializes it inline,
// as TypedPropertyEqualValues.cpp does for its class types, before the BoundProp statics instantiate the vtable.
namespace RBX { namespace Reflection {
template<>
inline bool TypedPropertyDescriptor<bool>::equalValues(const DescribedBase* a, const DescribedBase* b) const
{
	return getValue(a) == getValue(b);
}
} }

namespace RBX {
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

// 0041fcf0 (AuthoringSettings instance): create the item on first use and parent it to the
// GlobalSettings service; the item's constructor publishes itself through sing.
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

// 0040a6c0 (complete) / 0040a7c0 (deleting).
template<typename Class, const char* ClassName>
GlobalSettingsItem<Class, ClassName>::~GlobalSettingsItem()
{
    sing = NULL;
}

} // namespace RBX

template AuthoringSettings& RBX::GlobalSettingsItem<AuthoringSettings, sAuthoringSettings>::singleton();

// 0040d140.
AuthoringSettings::AuthoringSettings() : showDepricatedObjects(false), showPreliminaryObjects(true) {}

// Bound bool properties, category "Browsing" (strings 0080cea4 / 0080cec8 / 0080cebc), flags 5 (STANDARD).
// Dynamic initializers 007ee950 (+0x131, object 0096cb90) and 007ee980 (+0x130, object 0096cbac) call the
// BoundProp<bool,1> constructor 0040ae60, which calls Described<AuthoringSettings>::classDescriptor 0040adf0 and
// the TypedPropertyDescriptor<bool> constructor 0040a290; that vtable carries equalValues 0040a5c0,
// getVariant 0040a660 and setVariant 0040aa70 in this unit.
// ShowPreliminaryObjects (007ee950, object 0096cb90) is already defined in InitStatics_AuthoringSettings.cpp;
// it is not duplicated here (a second static would register the property twice).
static RBX::Reflection::BoundProp<bool, 1> prop_ShowDepricatedObjects("ShowDepricatedObjects", "Browsing", &AuthoringSettings::showDepricatedObjects, RBX::Reflection::PropertyDescriptor::STANDARD);

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class boost::shared_ptr<RBX::GlobalSettings>;

// Name registrations emitted by this unit (bytes and sX relocation identity proven against the 2008-06 client).
template void RBX::Name::callDoDeclare<::sAuthoringSettings>();

