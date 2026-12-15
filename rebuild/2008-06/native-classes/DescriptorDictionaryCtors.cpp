// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/_scratch_adorn /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// 2008-06 native RBX::Network::DescriptorDictionary<ClassDescriptor> 004b1570 / <PropertyDescriptor> 004b1620 (98 B each) and
// the INFERRED base constructors they call: DescriptorDictionaryBase<ClassDescriptor> 004a8470 (263 B) and
// <PropertyDescriptor> 004a8580 (299 B). Declarations: native-headers/_scratch_adorn/Network/Replicator2008.h.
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
		// guarded by call_once on 00971004); the property dictionary reads it through call_once each time.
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

		// 004a8470 / 004a8580: map operator[] 005644a0; index bit count at +0x20.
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

		// 004b1570 / 004b1620: base constructor, then the (checked) vector constructor.
		template<class Descriptor>
		DescriptorDictionary<Descriptor>::DescriptorDictionary()
		{
		}

		template DescriptorDictionary<Reflection::ClassDescriptor>::DescriptorDictionary();
		template DescriptorDictionary<Reflection::PropertyDescriptor>::DescriptorDictionary();
	}
}
