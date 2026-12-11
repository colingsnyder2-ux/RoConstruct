// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// Ownerless candidate: 00443ab0 / 00443b00 / 00443b50 (73 bytes each).
// Owner PROVEN by decorated siblings 00443b00 (?lookup@Reflection@Metadata@RBX@@QBEPAVMember@213@ABVFunctionDescriptor@13@@Z)
// and 00443b50 (...SignalDescriptor...): RBX::Metadata::Reflection::lookup overloads.
// Combined TU: the recorder compiles MetadataClassesLookup.cpp + MetadataReflectionLookup.cpp before
// AppUnit440Metadata.cpp in one generated unit, so lookup(ClassDescriptor&,bool)/Classes::lookup inline.
#include "reflection/Metadata.h"
#include "reflection/reflection.h"

namespace RBX { namespace Reflection { namespace Metadata {
Class* Classes::lookup(const ClassDescriptor& descriptor, bool recursive) const
{
    Class* found = static_cast<Class*>(findFirstChildByName(descriptor.name.toString()));
    if (found) return found;
    if (recursive && descriptor.getBase()) return lookup(*descriptor.getBase(), true);
    return NULL;
}
}}}

namespace RBX { namespace Metadata {
RBX::Reflection::Metadata::Class* Reflection::lookup(const RBX::Reflection::ClassDescriptor& descriptor, bool recursive) const
{
    return classes ? classes->lookup(descriptor, recursive) : NULL;
}

RBX::Reflection::Metadata::Member* Reflection::lookup(const RBX::Reflection::PropertyDescriptor& descriptor) const
{
    if (RBX::Reflection::Metadata::Class* item = lookup(descriptor.owner, false))
        if (RBX::Reflection::Metadata::Properties* members = item->findFirstChildOfType<RBX::Reflection::Metadata::Properties>())
            return static_cast<RBX::Reflection::Metadata::Member*>(members->findFirstChildByName(descriptor.name.toString()));
    return NULL;
}

RBX::Reflection::Metadata::Member* Reflection::lookup(const RBX::Reflection::FunctionDescriptor& descriptor) const
{
    if (RBX::Reflection::Metadata::Class* item = lookup(descriptor.owner, false))
        if (RBX::Reflection::Metadata::Functions* members = item->findFirstChildOfType<RBX::Reflection::Metadata::Functions>())
            return static_cast<RBX::Reflection::Metadata::Member*>(members->findFirstChildByName(descriptor.name.toString()));
    return NULL;
}

RBX::Reflection::Metadata::Member* Reflection::lookup(const RBX::Reflection::SignalDescriptor& descriptor) const
{
    if (RBX::Reflection::Metadata::Class* item = lookup(descriptor.owner, false))
        if (RBX::Reflection::Metadata::Events* members = item->findFirstChildOfType<RBX::Reflection::Metadata::Events>())
            return static_cast<RBX::Reflection::Metadata::Member*>(members->findFirstChildByName(descriptor.name.toString()));
    return NULL;
}

}} // namespace RBX::Metadata

template RBX::Reflection::Metadata::Classes* RBX::Instance::findFirstChildOfType<RBX::Reflection::Metadata::Classes>() const;
template RBX::Reflection::Metadata::Properties* RBX::Instance::findFirstChildOfType<RBX::Reflection::Metadata::Properties>() const;
template RBX::Reflection::Metadata::Functions* RBX::Instance::findFirstChildOfType<RBX::Reflection::Metadata::Functions>() const;
template RBX::Reflection::Metadata::Events* RBX::Instance::findFirstChildOfType<RBX::Reflection::Metadata::Events>() const;
