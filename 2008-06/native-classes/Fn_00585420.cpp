// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /I{headers}-parent
// 00585420 RefPropDescriptor<JointInstance,PartInstance>::getVariant hand-written (body from Stg1RefPropJointPart.cpp)
// roc-sym: ?getVariant@?$RefPropDescriptor@VJointInstance@RBX@@VPartInstance@2@@Reflection@RBX@@UBEXPBVDescribedBase@23@AAVValue@23@@Z
#include "reflection/reflection.h"
#include "v8tree/Instance.h"
#include "v8datamodel/JointInstance.h"
#include "v8datamodel/PartInstance.h"
#include "util/Object.h"

namespace RBX {
namespace Reflection {

template<typename Class, typename ReturnType>
void RefPropDescriptor<Class, ReturnType>::getVariant(const DescribedBase* instance, Value& value) const
{
	boost::shared_ptr<DescribedBase> sp = shared_from(getset->getValue(instance));
	value = sp;
}

template void RefPropDescriptor<JointInstance, PartInstance>::getVariant(const DescribedBase*, Value&) const;

}
}
