#include "reflection/Metadata.h"
namespace RBX {
template<typename C, typename B, const char* N>
FactoryProduct<C, B, N>::FactoryProduct() {}
template<typename C, typename B, const char* N>
DescribedCreatable<C, B, N>::DescribedCreatable() {}
template<> const Name& FactoryProduct<Reflection::Metadata::Class, Reflection::Metadata::Item, Reflection::Metadata::sClass>::getClassName() const
{
    return Name::declare<Reflection::Metadata::sClass>();
}
namespace Reflection { namespace Metadata {
Class::Class() : explorerOrderIndex(-1), explorerImageIndex(0) {}
bool Class::askAddChild(const Instance* child) const
{
    return dynamic_cast<const Members*>(child) != NULL;
}
void Classes::addClass(const ClassDescriptor& descriptor)
{
    Class* found = static_cast<Class*>(findFirstChildByName(descriptor.name.toString()));
    if (found) {
        found->browsable = false;
        return;
    }
    boost::shared_ptr<Class> item = Creatable<Instance>::create<Class>();
    item->setName(descriptor.name.toString());
    item->browsable = false;
    item->setParent(this);
}
}}}
