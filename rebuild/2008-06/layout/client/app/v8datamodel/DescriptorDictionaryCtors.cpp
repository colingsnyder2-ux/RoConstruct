// =============================================================================
// DescriptorDictionaryCtors.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/DescriptorDictionaryCtors.cpp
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
