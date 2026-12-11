// =============================================================================
// class.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/boost_1_34_1/libs/python/src/object/class.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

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

namespace RBX
{
template<typename C, typename B, const char* N>
FactoryProduct<C, B, N>::FactoryProduct() {}
template<typename C, typename B, const char* N>
DescribedCreatable<C, B, N>::DescribedCreatable() {}
// dedup: RBX::FactoryProduct<class RBX::Reflection::Metadata::Class,class RBX::Reflection::Metadata::Item,&char * RBX::Reflection::Metadata::sClass>::getClassName defined in client_app_v8datamodel_V8datamodelMiscG.cpp.obj



namespace Reflection { namespace Metadata {
Class::Class() : unknown_150(-1), unknown_154(0) {}
bool Class::askAddChild(const Instance* child) const
{
    return dynamic_cast<const Members*>(child) != NULL;
}
void Classes::addClass(const ClassDescriptor& descriptor)
{
    Class* found = static_cast<Class*>(findFirstChildByName(descriptor.name.toString()));
    if (found) {
        found->unknown_130 = false;
        return;
    }
    boost::shared_ptr<Class> item = Creatable<Instance>::create<Class>();
    item->setName(descriptor.name.toString());
    item->unknown_130 = false;
    item->setParent(this);
}
}}}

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
