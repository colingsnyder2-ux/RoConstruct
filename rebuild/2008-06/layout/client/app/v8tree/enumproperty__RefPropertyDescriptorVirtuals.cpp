// =============================================================================
// enumproperty__RefPropertyDescriptorVirtuals.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/enumproperty__RefPropertyDescriptorVirtuals.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "reflection/property.h"
#include "reflection/type.h"

namespace RBX
{
namespace Reflection
{

template<>
const Type& Type::singleton<DescribedBase*>()
{
    static Type type("Object", typeid(DescribedBase*));
    return type;
}

bool RefPropertyDescriptor::isWriteOnly() const
{
    return false;
}

void RefPropertyDescriptor::getVariant(const DescribedBase* instance, Value& value) const
{
    value = getRefValue(instance);
}

void RefPropertyDescriptor::setVariant(DescribedBase* instance, const Value& value) const
{
    setRefValue(instance, value.cast<DescribedBase*>());
}

}
}
