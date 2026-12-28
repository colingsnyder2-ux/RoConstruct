// AuthoringSettings.cpp
// Writes all global settings and their values to the log.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "AuthoringSettings.h"

extern const char sAuthoringSettings[] = "Authoring";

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
} // namespace RBX

AuthoringSettings::AuthoringSettings() : showDepricatedObjects(false), showPreliminaryObjects(true) {}

static RBX::Reflection::BoundProp<bool, 1> prop_ShowDepricatedObjects("ShowDepricatedObjects", "Browsing",
    &AuthoringSettings::showDepricatedObjects, RBX::Reflection::PropertyDescriptor::STANDARD);

// INFERRED: object name (not in the binary).
static RBX::Reflection::BoundProp<bool, 1> prop_ShowPreliminaryObjects("ShowPreliminaryObjects", "Browsing",
    &AuthoringSettings::showPreliminaryObjects, RBX::Reflection::PropertyDescriptor::STANDARD);

template<>
inline RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::PropertyDescriptor>::Iterator& RBX::Reflection::
    MemberDescriptorContainer<RBX::Reflection::PropertyDescriptor>::Iterator::operator++()
{
	++iter;
	return *this;
}
