// 005c1330 ?create@Creator@?$FactoryProduct@VFlagStandService@RBX@@VInstance@2@$1?sFlagStandService@2@3QBDB@RBX@@UBE?AV?$shared_ptr: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "v8datamodel/FlagStandService.h"
#include "util/Object.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::FlagStandService, RBX::Instance, RBX::sFlagStandService>::Creator::create() const;

#include "v8datamodel/Sky.h"

// INFERRED: This definition generates the dynamic atexit destructor.
RBX::Reflection::BoundProp<RBX::TextureId, 1> RBX::Sky::prop_SkyRt(
    "SkyboxRt", "Appearance", &RBX::Sky::skyRt,
    RBX::Reflection::PropertyDescriptor::STANDARD);
