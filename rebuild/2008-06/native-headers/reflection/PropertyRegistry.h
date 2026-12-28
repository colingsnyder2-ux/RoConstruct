#pragma once
// Lazily built registries of class and property descriptors (Type.cpp).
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
