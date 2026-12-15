// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /I{headers}-parent
// stg1: RefPropDescriptor<JointInstance,PartInstance> getVariant 00585420 / setVariant 005da5b0 (vftable 0x0083a4d0).
// Replaces the RefPropertyDescriptor base drafts that the identity registry's vote-name pointed at (33% / 19%): the
// original bodies are the template overrides instantiated for <JointInstance, PartInstance> (Part0/Part1 props):
// getVariant = Value(shared_ptr<Instance>(shared_from<PartInstance>(getset->getValue(instance)))), setVariant =
// setRefValue(instance, value.cast<shared_ptr<Instance>>().get()) (vtable +0x34).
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

template<typename Class, typename ReturnType>
void RefPropDescriptor<Class, ReturnType>::setVariant(DescribedBase* instance, const Value& value) const
{
	boost::shared_ptr<DescribedBase> sp = value.cast<boost::shared_ptr<DescribedBase> >();
	setRefValue(instance, sp.get());
}

// 00565960: shared by every RefPropDescriptor<X,Y> in the original vtables.
template<typename Class, typename ReturnType>
bool RefPropDescriptor<Class, ReturnType>::isWriteOnly() const
{
	return getset->isWriteOnly();
}

template bool RefPropDescriptor<JointInstance, PartInstance>::isWriteOnly() const;
template void RefPropDescriptor<JointInstance, PartInstance>::getVariant(const DescribedBase*, Value&) const;
template void RefPropDescriptor<JointInstance, PartInstance>::setVariant(DescribedBase*, const Value&) const;

}
}
