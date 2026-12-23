// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#undef _RELEASEASSERT // the for_each 0044bc00 builds each Property without RBXASSERT(isMemberOf) (as MachineConfiguration2008.cpp 0044bff0)
#include <algorithm>
#include <G3D/format.h>
#include "v8datamodel/GlobalSettings.h"
#include "util/Log.h"
#include "reflection/reflection.h"
#include "v8tree/Instance.h"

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
