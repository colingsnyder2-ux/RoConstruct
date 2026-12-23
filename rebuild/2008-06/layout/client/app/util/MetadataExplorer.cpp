// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include "reflection/Metadata.h"
#include <algorithm>

namespace RBX
{
	namespace Reflection
	{
		namespace Metadata
		{
			int Class::getImageIndex() const {
				if (unknown_154 == -1)
					return dynamic_cast<const Class*>(getParent()) && dynamic_cast<const Class*>(getParent())->getImageIndex();
				return (std::max)(unknown_154, 0);
			}

		} // namespace Metadata
	} // namespace Reflection
} // namespace RBX

int RBX::Reflection::Metadata::Class::explorerOrder() const
{
	if (unknown_150)
		return unknown_150;
	if (dynamic_cast<Class*>(getParent())) {
		if (dynamic_cast<Class*>(getParent())->explorerOrder())
			return 1;
	}
	return 0;
}

namespace RBX
{
	template<typename C, typename B, const char* N>
	FactoryProduct<C, B, N>::FactoryProduct() {}
	template<typename C, typename B, const char* N>
	DescribedCreatable<C, B, N>::DescribedCreatable() {}
	template<> inline const Name& FactoryProduct<Reflection::Metadata::Class, Reflection::Metadata::Item, Reflection::Metadata::sClass>::getClassName() const
	{
		return Name::declare<Reflection::Metadata::sClass>();
	}
	namespace Reflection { namespace Metadata {
			Class::Class() : unknown_150(-1), unknown_154(0) {}
			bool Class::askAddChild(const Instance* child) const
			{
				return dynamic_cast<const Members*>(child) != NULL;
			}
}}}
