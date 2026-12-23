// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "PropertyGridItems2008.h"
#include "v8tree/Instance.h"
#include "DataModelLockInline.h"

template<>
void XItem<float, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<float> >::writeValue(
    RBX::Instance* instance, const float& value)
{
	RBX::DataModel::Lock lock(grid->dataModel);
	descriptor->setValue(instance, value);
}

template class XItem<float, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<float> >;
