// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /I{headers}-parent
// stg3: RefPropDescriptor<X,Y> getVariant 00585420 / setVariant 005da5b0 / isWriteOnly 00565960 for the remaining native
// vtable TUs (Humanoid2008Parts <Humanoid,PartInstance>, Camera <Camera,Instance>, NetworkPlayers <Players,Player>,
// NetworkPlayer <Player,ModelInstance>). In the original exe every RefPropDescriptor<X,Y> vftable (13 of them) shares these
// three bodies (identical code), see Stg1RefPropJointPart.cpp for the evidence of each body.
#include "reflection/reflection.h"
#include "v8tree/Instance.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/Camera.h"
#include "humanoid/Humanoid2008.h"
#include "Network/Player.h"
#include "Network/Players.h"
#include "util/Object.h"

namespace RBX {
namespace Reflection {

template<typename Class, typename ReturnType>
bool RefPropDescriptor<Class, ReturnType>::isWriteOnly() const
{
	return getset->isWriteOnly();
}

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

#define STG3_INST(X, Y) \
	template bool RefPropDescriptor<X, Y>::isWriteOnly() const; \
	template void RefPropDescriptor<X, Y>::getVariant(const DescribedBase*, Value&) const; \
	template void RefPropDescriptor<X, Y>::setVariant(DescribedBase*, const Value&) const;

STG3_INST(Humanoid, PartInstance)
STG3_INST(Camera, Instance)
STG3_INST(Network::Players, Network::Player)
STG3_INST(Network::Player, ModelInstance)

}
}
