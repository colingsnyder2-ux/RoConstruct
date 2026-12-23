// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// the INFERRED base constructors they call: DescriptorDictionaryBase<ClassDescriptor> 004a8470 (263 B) and
#include "Network/Replicator2008.h"
#include "reflection/object.h"
#include "reflection/property.h"
#include <boost/thread/once.hpp>

namespace RBX
{
	namespace Reflection
	{
		// INFERRED: 0056ff60, the registry of all ClassDescriptors (accessor called for begin and again for end).
		std::vector<ClassDescriptor*>& allClassDescriptors();
		// INFERRED: 004a7d00 once-init + 004a7ca0 accessor of the Descriptor registry (as AutoRecover_0056c170.cpp: global list
		void initPropertyRegistry();                                             // 004a7d00
		std::vector<PropertyDescriptor*>& allPropertyDescriptors();        // 004a7ca0
		extern boost::once_flag propertyRegistryOnce;                            // 00971004
	}

	namespace Network
	{
		static std::vector<Reflection::ClassDescriptor*>& registry(const Reflection::ClassDescriptor*)
		{
			return Reflection::allClassDescriptors();
		}
		static std::vector<Reflection::PropertyDescriptor*>& registry(const Reflection::PropertyDescriptor*)
		{
			boost::call_once(&Reflection::initPropertyRegistry, Reflection::propertyRegistryOnce);
			return Reflection::allPropertyDescriptors();
		}

		template<class Descriptor>
		DescriptorDictionaryBase<Descriptor>::DescriptorDictionaryBase()
		{
			typename std::vector<Descriptor*>::const_iterator iter = registry((const Descriptor*)0).begin();
			typename std::vector<Descriptor*>::const_iterator end = registry((const Descriptor*)0).end();
			for (; iter != end; iter++)
			{
				const Descriptor* key = *iter;
				dictionary[key] = (int)dictionary.size();
				unsigned int n = dictionary.size();
				int b = -1;
				if (n > 0)
				{
					do
					{
						n >>= 1;
						b++;
					}
					while (n > 0);
				}
				bits = b + 1;
			}
		}

		template DescriptorDictionaryBase<Reflection::ClassDescriptor>::DescriptorDictionaryBase();
		template DescriptorDictionaryBase<Reflection::PropertyDescriptor>::DescriptorDictionaryBase();

		template<class Descriptor>
		DescriptorDictionary<Descriptor>::DescriptorDictionary()
		{
		}

		template DescriptorDictionary<Reflection::ClassDescriptor>::DescriptorDictionary();
		template DescriptorDictionary<Reflection::PropertyDescriptor>::DescriptorDictionary();
	}
}
