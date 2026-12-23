// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "reflection/Metadata.h"

namespace RBX
{
	namespace Reflection
	{
		namespace Metadata
		{
			void Classes::addClass(const RBX::Reflection::ClassDescriptor& descriptor)
			{
				Instance* existing;
				{
					const std::string& key = descriptor.name.name;
					existing = findFirstChildByName(key);
				}
				if (existing) {
					static_cast<Item*>(existing)->unknown_130 = false;
					return;
				}

				boost::shared_ptr<Class> c = Creatable<Instance>::create<Class>();
				c.get()->setName(descriptor.name.name);
				c.get()->unknown_130 = false;
				c.get()->setParent(this);
			}
		}
	}
}

namespace RBX
{
	namespace Reflection
	{
		namespace Metadata
		{
			RBX::Reflection::Metadata::Class* Classes::lookup(const RBX::Reflection::ClassDescriptor& descriptor, bool recursive) const
			{
				Instance* result = findFirstChildByName(descriptor.name.toString());
				if (result)
					return static_cast<Class*>(result);

				if (recursive && descriptor.getBase())
					return lookup(*descriptor.getBase(), true);

				return 0;
			}
		}
	}
}

namespace RBX
{
	template<typename Class, typename DerivedClass, const char* ClassName>
	FactoryProduct<Class, DerivedClass, ClassName>::FactoryProduct() {}
	template<typename Class, typename DerivedClass, const char* ClassName>
	DescribedCreatable<Class, DerivedClass, ClassName>::DescribedCreatable() {}
	template<> const Name& FactoryProduct<Metadata::Reflection, Instance, Metadata::sReflection>::getClassName() const
	{
		return Name::declare<Metadata::sReflection>();
	}
	namespace Reflection
	{
		namespace Metadata
		{
			char sReflection[] = "ReflectionMetadata";
			Reflection::Reflection() : classes(NULL) {}
			Reflection::~Reflection() {}
			bool Reflection::askAddChild(const Instance* child) const
			{
				return dynamic_cast<const RBX::Reflection::Metadata::Classes*>(child) != NULL;
			}
}}}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template void RBX::Name::callDoDeclare<RBX::Metadata::sReflection>();
