// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CSettingsPropGrid.h"
#include "v8tree/Instance.h"

void CSettingsPropGrid::addProperty(const RBX::Reflection::ClassDescriptor* descriptor,
                                    const RBX::Reflection::PropertyDescriptor* property)
{
    if (property->owner != RBX::Instance::classDescriptor())
        CPropGrid::addProperty(descriptor, property);
}
