// PropertyRegistry.h
// Shared declarations of PropertyRegistry.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <vector>
#include <boost/thread/once.hpp>
namespace RBX
{
	namespace Reflection
	{
		class ClassDescriptor;
		class PropertyDescriptor;
		extern boost::once_flag propertyRegistryOnce;
		std::vector<ClassDescriptor*>& allClassDescriptors();
		std::vector<PropertyDescriptor*>& allPropertyDescriptors();
		void initPropertyRegistry();
	}
}
