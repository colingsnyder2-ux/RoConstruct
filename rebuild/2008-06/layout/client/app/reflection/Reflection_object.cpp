// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "reflection/reflection.h"
#include "reflection/object.h"
#include "reflection/Metadata.h"
#include "util/Name.h"
#include "reflection/property.h"
#include "Network/Replicator2008.h"
#include <boost/thread/once.hpp>

namespace RBX
{
	namespace Reflection
	{
		ClassDescriptor::ClassDescriptor()
			: Descriptor("<<<ROOT>>>"),
			PropertyContainer(NULL),
			SignalContainer(NULL),
			FunctionContainer(NULL),
			derivedClasses(),
			base(NULL)
		{
		}

		bool MemberDescriptor::isMemberOf(const ClassDescriptor& classDescriptor) const
		{
			const ClassDescriptor* p = &classDescriptor;
			do
			{
				if (p == &owner)
					return true;
				p = p->getBase();
			}
			while (p != &ClassDescriptor::rootDescriptor());

			return false;
		}

		bool MemberDescriptor::isMemberOf(const DescribedBase* instance) const
		{
			return isMemberOf(instance->getDescriptor());
		}
	}
}

// ROOT ctor 00570820 is in AppUnit570_2008Reflection.cpp. INFERRED: no address recorded yet for these three.

namespace RBX
{
	namespace Reflection
	{
		bool ClassDescriptor::operator==(const ClassDescriptor& other) const
		{
			return this == &other;
		}

		bool ClassDescriptor::operator!=(const ClassDescriptor& other) const
		{
			return this != &other;
		}
	}
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class std::_Vector_const_iterator<RBX::Reflection::FunctionDescriptor *,
    std::allocator<RBX::Reflection::FunctionDescriptor *> >;
template class std::_Vector_const_iterator<RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::FunctionDescriptor> *,
    std::allocator<RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::FunctionDescriptor> *> >;
template class std::_Vector_const_iterator<RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::PropertyDescriptor> *,
    std::allocator<RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::PropertyDescriptor> *> >;
template class std::_Vector_const_iterator<RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::SignalDescriptor> *,
    std::allocator<RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::SignalDescriptor> *> >;
template class std::_Vector_const_iterator<RBX::Reflection::SignalDescriptor *,
    std::allocator<RBX::Reflection::SignalDescriptor *> >;
template class std::_Vector_iterator<RBX::Reflection::FunctionDescriptor *,
    std::allocator<RBX::Reflection::FunctionDescriptor *> >;
template class std::_Vector_iterator<RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::FunctionDescriptor> *,
    std::allocator<RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::FunctionDescriptor> *> >;
template class std::_Vector_iterator<RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::PropertyDescriptor> *,
    std::allocator<RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::PropertyDescriptor> *> >;
template class std::_Vector_iterator<RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::SignalDescriptor> *,
    std::allocator<RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::SignalDescriptor> *> >;
template class std::_Vector_iterator<RBX::Reflection::PropertyDescriptor *,
    std::allocator<RBX::Reflection::PropertyDescriptor *> >;
template class std::_Vector_iterator<RBX::Reflection::SignalDescriptor *,
    std::allocator<RBX::Reflection::SignalDescriptor *> >;
template void RBX::Name::callDoDeclare<RBX::Reflection::Metadata::sClasses>();

namespace RBX
{
	namespace Reflection
	{
		bool ClassDescriptor::lockedDown = false;
	}
}

namespace RBX { namespace Reflection {
}}

namespace RBX {
namespace Reflection {
template void MemberDescriptorContainer<PropertyDescriptor>::mergeMembers(const MemberDescriptorContainer<PropertyDescriptor>*);
template void MemberDescriptorContainer<SignalDescriptor>::mergeMembers(const MemberDescriptorContainer<SignalDescriptor>*);
template void MemberDescriptorContainer<FunctionDescriptor>::mergeMembers(const MemberDescriptorContainer<FunctionDescriptor>*);
template MemberDescriptorContainer<PropertyDescriptor>::CollectionType::const_iterator MemberDescriptorContainer<PropertyDescriptor>::findDescriptor(const Name&) const;
}
}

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
