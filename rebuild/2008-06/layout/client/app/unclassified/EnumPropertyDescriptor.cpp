// INFERRED: RBX::Reflection::EnumPropertyDescriptor::sub_004485b0 (placeholder name for 004485b0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "reflection/property.h"
#include "reflection/enumconverter.h"

namespace RBX { namespace Reflection {

void EnumPropertyDescriptor::sub_004485b0(const DescribedBase* instance, Value& value) const
{
	value = getEnumValue(instance);
}

}}

// INFERRED: RBX::Reflection::EnumPropertyDescriptor::sub_00448b10 (placeholder name for 00448b10 from the identity tier; body byte-proved against the native headers by the placeholder lane)

void RBX::Reflection::EnumPropertyDescriptor::sub_00448b10(RBX::Reflection::DescribedBase* instance, const RBX::Reflection::Value& value) const
{
    setEnumValue(instance, value.get<int>());
}
